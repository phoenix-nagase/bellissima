#ifndef DAT01_FUNCTIONS_H
#define DAT01_FUNCTIONS_H

/* Prototypes of the dat01 program's functions, by address. */

#include "structs.h"

extern void __main(void);
extern void snd_cd_setup(int a0, int a1);
extern void snd_mute(void);
extern void mov_watchdog_cb(void);
extern void sys_init_files(void);
extern void sys_init_hw(void);
extern void sys_shutdown(void);
extern void mov_vram_save(int flag);
extern void snd_cd_enable(int a);
extern void mov_play(int a, unsigned int end, short mask);
extern void mov_set_dec_env(DecEnv *p, int a1, int a2, int a3, int a4);
extern void mov_init(int a, int b);
extern void mov_out_cb(void);
extern int mov_next_vlc(int *a0);
extern int mov_next(unsigned char *s1);
extern void mov_sync(DecEnv *self);
void mov_kick_cd(int);
extern void filetab_set(int *p);
extern int *filetab_entry(unsigned int type, unsigned int idx);
extern void cdld_init(void);
extern void cdld_sync_cb(unsigned char ev);
extern void cdld_vsync(void);
extern int cdld_start(CdldRequest *p);
extern int cdld_request_count(CdldRequest *p);
extern int cdld_stop(void);
extern int cdld_poll(void);
extern int cdld_set_channel(CdldRequest *r);
extern void cdvol_set_mono(short value);
extern void cdvol_set(short track);
extern int cdvol_fade(short a, short b);
extern void cdvol_mute(int a);
extern void cdq_update(void);
extern void cdvol_set_start(short level);
extern void cdld_ready_cb(unsigned char mode);
extern void cdq_sort(CdldRequest **v, int left, int right);
extern void pad_init(void);
extern void pad_stop(void);
extern void pad_decode(u16 *p, int i);
extern void pad_decode_all(void);
extern int SetPatchPad(void);
extern int RemovePatchPad(void);
extern int _Pad1(void);
extern int _IsVSync(void);
extern void InitPAD2(int, int, int, int);
extern void StartPAD2(void);
extern void StopPAD2(void);
extern void PAD_init2(int, int, int, int);
extern void SysEnqIntRP(int, void *);
extern void SysDeqIntRP(int, void *);
extern void DesablePAD(void);
extern void _patch_pad(void);
extern void SendPAD(void *a, int b, void *c, int d);
extern void _SendPAD(void *, int, void *, int);
extern void _send_pad(void *, int, void *, int);
extern int prnt(int fd, char *fmt0, int *argp);
extern unsigned char *memchr(unsigned char *s, int c, int n);
/* PROTO: defined with 4 arguments; callers pass 1 or 2 or 5. */
extern int printf();
/* PROTO: printf. An old-style definition; callers pass 1 to 5 arguments. */
extern int printf();
extern void putchar(unsigned char c);
extern int strlen(char *s);
extern int abs(int); /* a builtin: compiles to bgez/negu */
extern void puts(char *s);
extern void exit(int a) __attribute__((noreturn));
extern void MDEC_reset(int arg);
extern void MDEC_in(u32 *p, u32 x);
extern void MDEC_out(int pad, u32 val);
extern int MDEC_in_sync();  /* PROTO: defined with no parameters; one caller passes 2 arguments */
extern int MDEC_out_sync(void);
extern int MDEC_status(void);
extern int timeout(char *name);
extern int GetGraphType(void);
extern void checkRECT(const char *name, RECT *r);
extern void SetDrawEnv2(DR_ENV *out_arg, DRAWENV *s_arg);
extern unsigned int get_mode(int dfe, int dtd, unsigned int tpage);
extern unsigned int get_cs(short x, short y);
extern unsigned int get_ce(short x, short y);
extern unsigned int get_ofs(short x, short y);
extern int _otc(unsigned int *ot, int n);
extern unsigned int get_tw(RECT *tw);
extern int get_dx(DRAWENV *env);
extern void _cwc(unsigned long *p);
extern int _param(int value);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern int _exeque(void);
extern int _reset(int mode);
extern void set_alarm(void);
extern int get_alarm(void);
extern int _version(int flags);
extern void memset(unsigned char *p, int v, int n);
extern void GPU_cw(unsigned int val);
extern char *memcpy(char *dst, char *src, int n);
extern void def_cbsync(void);
extern void def_cbready(void);
extern void def_cbread(void);
extern void CdDataCallback(int value);
extern int getintr(void);
extern int CD_sync(int mode, unsigned char *result);
extern int CD_ready(int mode, unsigned char *result);
extern int CD_cw(unsigned char com, unsigned char *param, unsigned char *result, int mode);
extern int CD_vol(unsigned char *a);
extern void CD_flush(void);
extern int CD_initvol(void);
extern void CD_initintr(void);
extern int CD_init(void);
extern int CD_datasync(int mode);
/* PROTO: defined with 2 arguments; callers pass 0. */
extern int CD_getsector(int a0, int a1);
extern void callback(void);
extern int _cmp(int a, int b);
extern int CD_newmedia(void);
extern int CD_searchdir(int id, int name);
extern int CD_cachefile();  /* PROTO: defined with 1 argument; callers pass none */
extern int cd_read(int a, int b, int c);
extern void cd_iso_memcpy(unsigned char *dst, unsigned char *src, int n);
extern int strcmp(int, int);
extern int strncmp(unsigned char *a, unsigned char *b, int n);
extern void cb_read(unsigned char intr, unsigned char *result);
extern int cd_read_retry(int mode);
extern void StCdInterrupt2(void);
extern void data_ready_callback(void);
extern void init_ring_status(unsigned int a0, unsigned int a1);
/* PROTO: defined with 3 arguments; StCdInterrupt passes a fourth. */
extern void mem2mem();
/* Takes 6 arguments; StCdInterrupt passes a seventh. */
extern void dma_execute(); /* PROTO: second argument is passed as a pointer and as an int; types unknown */
extern void v_wait(int a0, int a1);
extern void ChangeClearRCnt(int, int);
extern void InterruptCallback(int a, int b);
extern void DMACallback(int a, int b);
extern void trapIntr(void);
extern void intr_memclr(int *p, int n);
extern void ResetEntryInt(void);
extern void HookEntryInt(int *);
extern int setjmp(int *);
extern void *startIntrVSync(void);
extern void trapIntrVSync(void);
extern void *setIntr(int index, void *func);
extern void setIntrVSync(int i, unsigned int v);
extern void intr_vsync_memclr(int *p, int n);
extern void *startIntrDMA(void);
extern void trapIntrDMA(void);
extern void *setIntrDMA(int index, void *func);
extern void intr_dma_memclr(int *p, int n);
extern void _SpuInit(int arg);
extern int _spu_init(int);
extern int _spu_writeByIO(int src, int size);
extern void _spu_FiDMA(void);
extern int _spu_t(int mode, ...);
extern void _spu_FsetRXX(int i, unsigned int v, int shr);
extern void _spu_FsetDelayW(void);
extern void _spu_FsetDelayR(void);
extern void _spu_FwaitFs(void);
extern void _SpuDataCallback(int);

#endif /* DAT01_FUNCTIONS_H */
