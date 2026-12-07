#ifndef PSYQ_KERNEL_H
#define PSYQ_KERNEL_H

#include "types.h"

/* An executable's load and start parameters, as the BIOS Exec call takes
   them: where each section goes, and the stack to start on. 60 bytes, which is
   the stride the loader uses between the records it keeps for each overlay,
   and s_addr and s_size are at the offsets the exit path writes before Exec. */
struct EXEC {
    u32 pc0;        /* entry point */
    u32 gp0;
    u32 t_addr;     /* text */
    u32 t_size;
    u32 d_addr;     /* initialised data */
    u32 d_size;
    u32 b_addr;     /* bss, cleared by Exec */
    u32 b_size;
    u32 s_addr;     /* stack; 0 size keeps the caller's */
    u32 s_size;
    u32 sp, fp, gp, ret, base;  /* saved by Exec */
};

/* The header of a PS-X executable file: the first sector of the file, with
   the EXEC parameters at 0x10. */
struct XF_HDR {
    char key[8];
    u32 text;
    u32 data;
    struct EXEC exec;
    char title[60];
};

/* A memory-card directory entry, as the BIOS firstfile/nextfile calls fill it
   in. 40 bytes: the stride of the directory walk, with the size at 0x18. */
struct DIRENTRY {
    char name[20];
    int attr;
    int size;
    struct DIRENTRY *next;
    int head;
    char system[4];
};

#endif /* PSYQ_KERNEL_H */
