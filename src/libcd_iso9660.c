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
static CdIsoDir cd_iso_dirs[128];
static unsigned char cd_iso_load_buf[0x800];

/* libcd_iso9660's .data, 0x801DD2CC-0x801DD2D4. */
int cd_cached_dir = 0;
int cd_search_nopen = -1;

CdlFILE *CdSearchFile(CdlFILE *fpp, char *name)
{
    unsigned char dir[32];
    unsigned char *p;
    unsigned char *q UNSET_INIT(0);
    int i;
    int lv;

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

    for (i = 0; i < 64; i++) {
        if (cd_iso_files[i].name[0] == 0)
            break;
        if (_cmp((int)cd_iso_files[i].name, (int)dir) != 0) {
            if (CD_debug >= 2)
                printf("%s:  found\n", dir);
            *fpp = cd_iso_files[i];
            return &cd_iso_files[i];
        }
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
    unsigned char *p;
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

    lba = *(B4 *)&cd_iso_load_buf[140];
    if (cd_read(1, *(int *)&lba, (int)cd_iso_load_buf) != ret) {
        if (CD_debug > 0)
            printf("CD_newmedia: Read error (PT:%08x)\n", *(int *)&lba);
        return 0;
    }

    if (CD_debug >= 2)
        printf("CD_newmedia: sarching dir..\n");

    p = cd_iso_load_buf;
    i = 0;
    while (p < cd_iso_load_buf + 0x800) {
        if (*p == 0)
            break;
        *(B4 *)&cd_iso_dirs[i].extent = ((IsoPathRec *)p)->extent;
        cd_iso_dirs[i].parent = p[6];
        cd_iso_dirs[i].id = i + 1;
        cd_iso_memcpy((unsigned char *)cd_iso_dirs[i].name, p + 8, *p);
        cd_iso_dirs[i].name[*p] = 0;
        p += *p + 8 + (*p & 1);
        if (CD_debug >= 2)
            printf("\t%08x,%04x,%04x,%s\n", cd_iso_dirs[i].extent, cd_iso_dirs[i].id,
                   cd_iso_dirs[i].parent, cd_iso_dirs[i].name);
        i++;
        if (i >= 0x80)
            break;
    }

    if (i < 0x80)
        cd_iso_dirs[i].parent = 0;

    cd_cached_dir = 0;
    if (CD_debug >= 2)
        printf("CD_newmedia: %d dir entries found\n", i);
    return 1;
}

/* Searches the directory cache for the entry whose parent is directory id
   and whose name is name; returns its number (its index plus 1), or -1. */
int CD_searchdir(int id, int name) {
    int i;
    for (i = 0; i < 128; i++) {
        if (cd_iso_dirs[i].parent == 0)
            break;
        if (cd_iso_dirs[i].parent == id && strcmp(name, (int)cd_iso_dirs[i].name) == 0)
            return i + 1;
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
    if (cd_read(1, (cd_iso_dirs + dir - 1)->extent, (int)cd_iso_load_buf) != 1) {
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
