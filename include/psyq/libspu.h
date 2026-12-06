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

/* A voice's attributes: which voices and which members are set, then the
   volume, pitch, waveform and envelope. */
typedef struct {
    unsigned int voice;
    unsigned int mask;
    SpuVolume volume;
    SpuVolume volmode;
    SpuVolume volumex;
    unsigned short pitch;
    unsigned short note;
    unsigned short sample_note;
    short envx;
    unsigned int addr;
    unsigned int loop_addr;
    int a_mode;
    int s_mode;
    int r_mode;
    unsigned short ar;
    unsigned short dr;
    unsigned short sr;
    unsigned short rr;
    unsigned short sl;
    unsigned short adsr1;
    unsigned short adsr2;
} SpuVoiceAttr;

/* The decoded-data capture buffers: CD left and right, voices 1 and 3. */
#define SPU_DECODEDDATA_SIZE 0x200
typedef struct {
    short cd_left[SPU_DECODEDDATA_SIZE];
    short cd_right[SPU_DECODEDDATA_SIZE];
    short voice1[SPU_DECODEDDATA_SIZE];
    short voice3[SPU_DECODEDDATA_SIZE];
} SpuDecodedData;

typedef void (*SpuTransferCallbackProc)(void);

#endif /* PSYQ_LIBSPU_H */
