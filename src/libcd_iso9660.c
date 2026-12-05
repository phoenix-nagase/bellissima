#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern int CdIntToPos(int, void *);
extern int CdRead(int, int, int);
extern int CdReadSync(int, int);
extern int strncmp(unsigned char *a, unsigned char *b, int n);
extern int strcmp(int a0, int a1);
extern char D_801E1B44[];
extern unsigned char D_801E3138[];
extern unsigned char D_801E31C4[];
extern char str_cd_newmedia_pvd_read_error[];
extern char str_cd001[];
extern char str_cd_newmedia_format_error[];
extern char fmt_cd_newmedia_pt_read_error[];
extern char str_cd_newmedia_searching[];
extern char fmt_cd_newmedia_dir_entry[];
extern char fmt_cd_newmedia_dir_count[];
extern int cd_read(int a, int b, int c);
extern void cd_iso_memcpy(unsigned char *dst, unsigned char *src, int n);
extern char fmt_cdsearch_path_level_error[];
extern char fmt_cdsearch_dir_not_found[];
extern char str_cdsearch_disc_error[];
extern char fmt_cdsearch_searching[];
extern char fmt_cdsearch_found[];
extern char fmt_cdsearch_not_found[];
extern int CD_debug;
extern int CD_nopen;
extern int cd_search_nopen;
extern unsigned char D_801E1540[];
extern void printf(char *fmt, ...);
extern int _cmp(int a, int b);
extern int CD_newmedia(void);
extern int CD_searchdir(int id, int name);
/* PROTO: CdSearchFile calls it without setting the argument register. */
extern int CD_cachefile();
extern char str_cd_cachefile_read_error[];
extern char str_cd_cachefile_searching[];
extern char fmt_cd_cachefile_entry[];
extern char fmt_cd_cachefile_file_count[];
extern int D_801E1B14[];

/* libcd_iso9660's .data, 0x801DD2CC-0x801DD2D4. */
int cd_cached_dir = 0;
int cd_search_nopen = -1;

void *CdSearchFile(void *fpp, unsigned char *name)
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
            printf(fmt_cdsearch_path_level_error, name, i);
        return 0;
    }

    if (dir[0] == 0) {
        if (CD_debug > 0)
            printf(fmt_cdsearch_dir_not_found, name);
        return 0;
    }

    *q = 0;
    if (CD_cachefile() == 0) {
        if (CD_debug > 0)
            printf(str_cdsearch_disc_error);
        return 0;
    }

    if (CD_debug >= 2)
        printf(fmt_cdsearch_searching, dir);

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
                printf(fmt_cdsearch_found, dir);
            *(CdlFILE *)fpp = *dp;
            return dp;
        }
        dp++;
        np += 0x18;
    }

    if (CD_debug > 0)
        printf(fmt_cdsearch_not_found, dir);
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

    ret = cd_read(1, 0x10, (int)D_801E3138);
    if (ret != 1) {
        if (CD_debug > 0)
            printf(str_cd_newmedia_pvd_read_error);
        return 0;
    }

    if (strncmp(D_801E3138 + 1, str_cd001, 5) != 0) {
        if (CD_debug > 0)
            printf(str_cd_newmedia_format_error);
        return 0;
    }

    lba = *(B4 *)D_801E31C4;
    if (cd_read(1, *(int *)&lba, (int)D_801E3138) != ret) {
        if (CD_debug > 0)
            printf(fmt_cd_newmedia_pt_read_error, *(int *)&lba);
        return 0;
    }

    if (CD_debug >= 2)
        printf(str_cd_newmedia_searching);

    p = D_801E3138;
    i = 0;
    if (p < D_801E3138 + 0x800) {
        while (1) {
            if (*p == 0)
                break;

            off = i * 44;
            *(B4 *)((unsigned char *)D_801E1B40 + off) = *(B4 *)(p + 2);

            name = (unsigned char *)D_801E1B40 + off + 4;
            tmp = p[6];

            *(int *)((unsigned char *)D_801E1B38 + off) = i + 1;
            *(int *)((unsigned char *)D_801E1B3C + off) = tmp;

            cd_iso_memcpy(name, p + 8, *p);
            name[*p] = 0;

            c = *p;
            step = c & 1;
            step += 8;
            p += c + step;

            if (CD_debug >= 2)
                printf(fmt_cd_newmedia_dir_entry,
                    *(int *)((unsigned char *)D_801E1B40 + off),
                    *(int *)((unsigned char *)D_801E1B38 + off),
                    *(int *)((unsigned char *)D_801E1B3C + off),
                    name);

            i++;
            if (i >= 0x80)
                break;
            if (p >= (unsigned char *)&D_801E3938)
                break;
        }
    }

    if (i < 0x80)
        *(int *)((unsigned char *)D_801E1B3C + i * 44) = 0;

    cd_cached_dir = 0;
    if (CD_debug >= 2)
        printf(fmt_cd_newmedia_dir_count, i);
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
    if (cd_read(1, D_801E1B14[dir * 11], (int)D_801E3138) != 1) {
        if (CD_debug > 0)
            printf(str_cd_cachefile_read_error);
        return -1;
    }
    if (CD_debug > 1)
        printf(str_cd_cachefile_searching);
    p = D_801E3138;
    i = 0;
    if (p < D_801E3138 + 0x800) {
        while (1) {
            if (*p == 0)
                break;
            lba = *(B4 *)(p + 2);
            CdIntToPos(*(int *)&lba, &D_801E1538[i].pos);
            *(B4 *)&D_801E1538[i].size = *(B4 *)(p + 10);
            switch (i) {
            case 0:
                __builtin_memcpy(D_801E1538[0].name, &str_dot, 2);
                break;
            case 1:
                __builtin_memcpy(D_801E1538[1].name, &str_dotdot, 3);
                break;
            default:
                cd_iso_memcpy((unsigned char *)D_801E1538[i].name, p + 33, p[32]);
                D_801E1538[i].name[p[32]] = 0;
                break;
            }
            if (CD_debug > 1)
                printf(fmt_cd_cachefile_entry, D_801E1538[i].pos.minute, D_801E1538[i].pos.second,
                       D_801E1538[i].pos.sector, D_801E1538[i].size, D_801E1538[i].name);
            p += *p;
            i++;
            if (i >= 64)
                break;
            if (p >= D_801E3138 + 0x800)
                break;
        }
    }
    cd_cached_dir = dir;
    if (i < 64)
        D_801E1538[i].name[0] = 0;
    if (CD_debug > 1)
        printf(fmt_cd_cachefile_file_count, i);
    return 1;
}

/* Reads a record via CdIntToPos, runs CdRead on it with size 0x80, and returns whether CdReadSync reports 0. */
int cd_read(int a, int b, int c) {
    int buf[2];
    CdIntToPos(b, buf);
    CdControl(2, (unsigned char *)buf, 0);
    CdRead(a, c, 0x80);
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
