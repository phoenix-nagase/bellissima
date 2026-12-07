#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"
#include "sdk_variables.h"
#include "sdk_internal.h"

extern int strncmp(unsigned char *a, unsigned char *b, int n);
extern int strcmp(int a0, int a1);
extern int cd_read(int a, int b, int c);
extern void cd_iso_memcpy(unsigned char *dst, unsigned char *src, int n);
extern int CD_debug;
extern int CD_nopen;
extern int cd_search_nopen;
extern void printf(char *fmt, ...);
extern int _cmp(int a, int b);
extern int CD_newmedia(void);
extern int CD_searchdir(int id, int name);
/* PROTO: CdSearchFile calls it without setting the argument register. */
extern int CD_cachefile();

/* libcd_iso9660's .bss, 0x801E1538-0x801E3938: the file cache (64
   CdlFILEs), the directory cache (128 entries of 44 bytes) and the sector
   buffer. */
static CdlFILE cd_iso_files[64];
static int cd_iso_dirs[0x580];
static unsigned char cd_iso_load_buf[0x800];
/* ALIAS: the first cached file's name, under a name of its own */
PART_ASM_NAME(unsigned char, D_801E1540, "cd_iso_files+8", (unsigned char *)cd_iso_files + 8);
/* ALIAS: the directory cache's words 1 to 3, and word 2 of the entry before
   the first (an entry is 11 words; a directory number counts from 1) */
PART_ASM_NAME(int, D_801E1B3C, "cd_iso_dirs+4", cd_iso_dirs + 1);
PART_ASM_NAME(int, D_801E1B40, "cd_iso_dirs+8", cd_iso_dirs + 2);
PART_ASM_NAME(char, D_801E1B44, "cd_iso_dirs+12", (char *)(cd_iso_dirs + 3));
PART_ASM_NAME(int, D_801E1B14, "cd_iso_dirs-36", cd_iso_dirs - 9);
/* ALIAS: the sector buffer at 0x8C, where a primary volume descriptor has
   its path table's sector, and the buffer's end */
PART_ASM_NAME(unsigned char, D_801E31C4, "cd_iso_load_buf+140", cd_iso_load_buf + 140);
/* ALIAS: the end of cd_iso_load_buf (where libetc's pad_buf follows it) */
PART_ASM_NAME(unsigned char, cd_iso_load_buf_end, "cd_iso_load_buf+2048", cd_iso_load_buf + 0x800);

/* libcd_iso9660's .data, 0x801DD2CC-0x801DD2D4. */
int cd_cached_dir = 0;
int cd_search_nopen = -1;

CdlFILE *CdSearchFile(CdlFILE *fpp, char *name)
{
    unsigned char dir[32];
    unsigned char *p;
    unsigned char *q;
    unsigned char *np;
    unsigned char *base;
    CdlFILE *dp;
    int i;
    int lv;
    int off;

    if (cd_search_nopen != CD_nopen) {
        if (CD_newmedia() == 0)
            return 0;
        cd_search_nopen = CD_nopen;
    }

    lv = 1;
    if (name[0] != '\\')
        return 0;

    dir[0] = 0;
    p = name;

    for (i = 0; i < 8; i++) {
        q = dir;
        while (*p != '\\' && *p != 0)
            *q++ = *p++;
        if (*p == 0)
            break;
        p++;
        *q = 0;
        lv = CD_searchdir(lv, (int)dir);
        if (lv == -1) {
            dir[0] = 0;
            break;
        }
    }

    if (i >= 8) {
        if (CD_debug > 0)
            printf("%s: path level (%d) error\n", name, i);
        return 0;
    }

    if (dir[0] == 0) {
        if (CD_debug > 0)
            printf("%s: dir was not found\n", name);
        return 0;
    }

    *q = 0;
    if (CD_cachefile() == 0) {
        if (CD_debug > 0)
            printf("CdSearchFile: disc error\n");
        return 0;
    }

    if (CD_debug >= 2)
        printf("CdSearchFile: searching %s...\n", dir);

    i = 0;
    base = D_801E1540;
    dp = (CdlFILE *)(base - 8);
    np = base;
    off = 0;

    for (; i < 0x40; i++, off += 0x18) {
        if (D_801E1540[off] == 0)
            break;
        if (_cmp((int)np, (int)dir) != 0) {
            if (CD_debug >= 2)
                printf("%s:  found\n", dir);
            *(CdlFILE *)fpp = *dp;
            return dp;
        }
        dp++;
        np += 0x18;
    }

    if (CD_debug > 0)
        printf("%s: not found\n", dir);
    return 0;
}

/* Forwards its arguments and adds a third. */
int _cmp(int a, int b) {
    return strncmp((unsigned char *) a, (unsigned char *) b, 0xC) == 0;
}

int CD_newmedia(void)
{
    int ret;
    int i;
    int off;
    int tmp;
    int c;
    int step;
    unsigned char *p;
    unsigned char *name;
    B4 lba;

    ret = cd_read(1, 0x10, (int)cd_iso_load_buf);
    if (ret != 1) {
        if (CD_debug > 0)
            printf("CD_newmedia: Read error in cd_read(PVD)\n");
        return 0;
    }

    if (strncmp(cd_iso_load_buf + 1, "CD001", 5) != 0) {
        if (CD_debug > 0)
            printf("CD_newmedia: Disc format error in cd_read(PVD)\n");
        return 0;
    }

    lba = *(B4 *)D_801E31C4;
    if (cd_read(1, *(int *)&lba, (int)cd_iso_load_buf) != ret) {
        if (CD_debug > 0)
            printf("CD_newmedia: Read error (PT:%08x)\n", *(int *)&lba);
        return 0;
    }

    if (CD_debug >= 2)
        printf("CD_newmedia: sarching dir..\n");

    p = cd_iso_load_buf;
    i = 0;
    if (p < cd_iso_load_buf + 0x800) {
        while (1) {
            if (*p == 0)
                break;

            off = i * 44;
            *(B4 *)((unsigned char *)D_801E1B40 + off) = ((IsoPathRec *)p)->extent;

            name = (unsigned char *)D_801E1B40 + off + 4;
            tmp = p[6];

            *(int *)((unsigned char *)cd_iso_dirs + off) = i + 1;
            *(int *)((unsigned char *)D_801E1B3C + off) = tmp;

            cd_iso_memcpy(name, p + 8, *p);
            name[*p] = 0;

            c = *p;
            step = c & 1;
            step += 8;
            p += c + step;

            if (CD_debug >= 2)
                printf("\t%08x,%04x,%04x,%s\n",
                    *(int *)((unsigned char *)D_801E1B40 + off),
                    *(int *)((unsigned char *)cd_iso_dirs + off),
                    *(int *)((unsigned char *)D_801E1B3C + off),
                    name);

            i++;
            if (i >= 0x80)
                break;
            if (p >= cd_iso_load_buf_end)
                break;
        }
    }

    if (i < 0x80)
        *(int *)((unsigned char *)D_801E1B3C + i * 44) = 0;

    cd_cached_dir = 0;
    if (CD_debug >= 2)
        printf("CD_newmedia: %d dir entries found\n", i);
    return 1;
}

/* Searches the 0x80-entry table (0x2C bytes each) for an entry whose first word is id and whose name at +8 compares equal; returns its index plus 1, or -1. */
int CD_searchdir(int id, int name) {
    int i;
    int off;
    char *p;
    for (i = 0, p = D_801E1B44, off = 0; i < 0x80; i++, off += 0x2C) {
        int v = *(int *)((char *)D_801E1B3C + off);
        if (v == 0) break;
        if (v == id && strcmp(name, (int) p) == 0) return i + 1;
        p += 0x2C;
    }
    return -1;
}

/* Reads directory dir's sector into the file cache unless it is the one
   cached: a CdlFILE per record, "." and ".." for the first two. Returns 1,
   or -1 when the sector cannot be read. The two names are copied from
   their strings as GCC expands strcpy of a literal. */
int CD_cachefile(int dir)
{
    unsigned char *p;
    int i;
    B4 lba;

    if (dir == cd_cached_dir)
        return 1;
    if (cd_read(1, D_801E1B14[dir * 11], (int)cd_iso_load_buf) != 1) {
        if (CD_debug > 0)
            printf("CD_cachefile: dir not found\n");
        return -1;
    }
    if (CD_debug > 1)
        printf("CD_cachefile: searching...\n");
    p = cd_iso_load_buf;
    i = 0;
    if (p < cd_iso_load_buf + 0x800) {
        while (1) {
            if (*p == 0)
                break;
            lba = ((IsoDirRec *)p)->extent;
            CdIntToPos(*(int *)&lba, &cd_iso_files[i].pos);
            *(B4 *)&cd_iso_files[i].size = ((IsoDirRec *)p)->size;
            switch (i) {
            case 0:
                __builtin_memcpy(cd_iso_files[0].name, ".", 2);
                break;
            case 1:
                __builtin_memcpy(cd_iso_files[1].name, "..", 3);
                break;
            default:
                cd_iso_memcpy((unsigned char *)cd_iso_files[i].name, p + 33, p[32]);
                cd_iso_files[i].name[p[32]] = 0;
                break;
            }
            if (CD_debug > 1)
                printf("\t(%02x:%02x:%02x) %8d %s\n", cd_iso_files[i].pos.minute, cd_iso_files[i].pos.second,
                       cd_iso_files[i].pos.sector, cd_iso_files[i].size, cd_iso_files[i].name);
            p += *p;
            i++;
            if (i >= 64)
                break;
            if (p >= cd_iso_load_buf + 0x800)
                break;
        }
    }
    cd_cached_dir = dir;
    if (i < 64)
        cd_iso_files[i].name[0] = 0;
    if (CD_debug > 1)
        printf("CD_cachefile: %d files found\n", i);
    return 1;
}

/* Reads a record via CdIntToPos, runs CdRead on it with size 0x80, and returns whether CdReadSync reports 0. */
int cd_read(int a, int b, int c) {
    int buf[2];
    CdIntToPos(b, (CdlLOC *)buf);
    CdControl(2, (unsigned char *)buf, 0);
    CdRead(a, (u_long *)c, 0x80);
    return CdReadSync(0, 0) == 0;
}

/* Copies n bytes from src to dst, forward, no overlap handling. */
// name?: libcd's own byte copy (an SDK helper; its PsyQ name is not certain)
void cd_iso_memcpy(unsigned char *dst, unsigned char *src, int n) {
    while (n--) {
        *dst++ = *src++;
    }
}

/* Compares two strings; a null pointer sorts first. */
int strcmp(int a0, int a1) {
    unsigned char *a = (unsigned char *)a0;
    unsigned char *b = (unsigned char *)a1;
    if (a == 0 || b == 0) {
        if (a == b) return 0;
        if (a == 0) return -1;
        return 1;
    }
    while (*a == *b++) {
        if (*a++ == 0) return 0;
    }
    return *a - b[-1];
}

/* Compares up to n bytes of two strings (strncmp); a null pointer sorts first. */
int strncmp(unsigned char *a, unsigned char *b, int n) {
    if (a == 0 || b == 0) {
        if (a == b) return 0;
        if (a == 0) return -1;
        return 1;
    }
    n--;
    while (n >= 0) {
        if (*a != *b++) break;
        if (*a++ == 0) return 0;
        n--;
    }
    if (n < 0) return 0;
    return *a - b[-1];
}
