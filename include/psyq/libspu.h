#ifndef PSYQ_LIBSPU_H
#define PSYQ_LIBSPU_H

/* libspu's attribute types. */

typedef struct {
    short left;
    short right;
} SpuVolume;

typedef struct {
    SpuVolume volume;
    int reverb;
    int mix;
} SpuExtAttr;

typedef struct {
    unsigned int mask;
    SpuVolume mvol;
    SpuVolume mvolmode;
    SpuVolume mvolx;
    SpuExtAttr cd;
    SpuExtAttr ext;
} SpuCommonAttr;

#endif /* PSYQ_LIBSPU_H */
