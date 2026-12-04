#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

extern int get_tmd_addr(int a, int b, int *p, int *q, int *r);
extern void callback(void);
extern unsigned char fmt_gpu_dump_clut[];
extern unsigned int get_ofs(short x, short y);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern void CD_vol(void);
extern int CD_getsector(void);
extern int strncmp(int a, int b, int c);
extern void SysDeqIntRP(int arg, void *p);
extern void _SpuInit(int arg);
extern unsigned char D_801E3940[];
extern void memcpy(int arg, void *src, int size);
extern unsigned char gpu_env_drawenv[];
extern int filetab_entry(int, int);
extern void cdld_request_count(int *record);
extern char *CD_comstr[];
extern char *CD_intstr[];
extern char str_cd_none[];
extern void StartCARD2(void);
extern void _card_write(int, int, int);
extern void _new_card(void);
extern int VSync(int arg);
extern void EnablePAD(void);
extern void StartPAD2(void);
extern void DrawOTag(void *table);
extern void PAD_dr(void);
extern void InitPAD2(int, int, int, int);
extern void SetPatchPad(void);
extern void _patch_pad(void);
extern void ChangeClearPAD(int);
extern void ExitCriticalSection(void);
extern void EnterCriticalSection(void);
extern void PAD_init2(int, int, int, int);
extern void StopCARD2(void);
extern void _patch_card2(void);
extern void _ExitCard(void);
extern void DeliverEvent(unsigned int, int);
extern void StopPAD2(void);
extern void DesablePAD(void);
extern void CD_flush(void);
extern int CD_sync(int mode, unsigned char *result);
extern int CD_ready(int mode, unsigned char *result);
extern int CD_datasync(int mode);
extern unsigned int get_tw(int arg);

extern void printf(char *fmt, ...);
extern void puts(char *s);
extern unsigned char D_801E1510[];
extern unsigned char D_801E1518[];
extern unsigned char D_801E1520[];

/* Copies the eight result bytes, if there is somewhere to put them. */
#define COPY8(dst, src)                             \
    {                                               \
        unsigned char *d = (dst);                   \
        unsigned char *s = (unsigned char *) (src); \
        int n;                                      \
        if (d) {                                    \
            n = 8;                                  \
            while (n--) {                           \
                *d++ = *s++;                        \
            }                                       \
        }                                           \
    }

/* The CD-ROM interrupt handler's reader (the SDK's getintr): acknowledges the
   pending interrupt, reads up to eight result bytes, updates the drive status
   and the three status bytes in cd_intr_status, copies the result to the sync,
   ready or end-of-data buffers and returns which callbacks are due: 1 an
   acknowledge with more to come, 2 sync, 4 ready, 6 both; 0 when nothing
   was pending. */
int getintr(void) {
    volatile unsigned char intr;
    volatile unsigned char res[8];
    int i;
    int j;
    int err;

    *cd_reg0 = 1;
    intr = *cd_reg3 & 7;
    err = 0;
    if (intr == 0) {
        return 0;
    }
    while (intr != (*cd_reg3 & 7)) {
        intr = *cd_reg3 & 7;
    }
    for (i = 0; i < 8; i++) {
        if ((*cd_reg0 & 0x20) == 0) {
            break;
        }
        res[i] = *cd_reg1;
    }
    for (j = i; j < 8; j++) {
        res[j] = 0;
    }
    *cd_reg0 = 1;
    *cd_reg3 = 7;
    *cd_reg2 = 7;
    if (intr != 3 || cd_com_ack_status_tbl[CD_com] != 0) {
        if (!(CD_status.word & 0x10) && (res[0] & 0x10)) {
            CD_nopen++;
        }
        CD_status.word = res[0];
        CD_status1 = res[1];
        err = CD_status.word & 0x1D;
    }
    if (intr == 5) {
        if (CD_debug > 0) {
            printf("DiskError: ");
        }
        if (CD_debug > 0) {
            printf("com=%s,code=(%02x:%02x)\n", CD_comstr[CD_com],
                          CD_status.word, CD_status1);
        }
    }
    switch (intr) {
    case 3:
        if (err) {
            cd_intr_status[0] = 5;
            COPY8(D_801E1510, res);
            return 2;
        }
        if (cd_com_complete_tbl[CD_com]) {
            cd_intr_status[0] = 3;
            COPY8(D_801E1510, res);
            return 1;
        }
        cd_intr_status[0] = 2;
        COPY8(D_801E1510, res);
        return 2;
    case 2:
        cd_intr_status[0] = err ? 5 : 2;
        COPY8(D_801E1510, res);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        cd_intr_status[1] = err ? 5 : 1;
        COPY8(D_801E1518, res);
        *cd_reg0 = 0;
        *cd_reg3 = 0;
        return 4;
    case 4:
        cd_intr_status[1] = cd_intr_status[2] = 4;
        COPY8(D_801E1520, res);
        COPY8(D_801E1518, res);
        return 4;
    case 5:
        cd_intr_status[0] = cd_intr_status[1] = 5;
        COPY8(D_801E1510, res);
        COPY8(D_801E1518, res);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", intr);
        return 0;
    }
}
