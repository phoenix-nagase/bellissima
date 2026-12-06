#ifndef PSYQ_LIBAPI_H
#define PSYQ_LIBAPI_H

#include "types.h"
#include "psyq/kernel.h"

/* Prototypes, as the SDK declares them. */
extern void ChangeClearPAD(int);
extern int ChangeTh(int);
extern int CloseEvent(unsigned int event);
extern void DeliverEvent(unsigned int ev1, int ev2);
extern int DisableEvent(unsigned int event);
extern int EnableEvent(unsigned int event);
extern void EnablePAD(void);
extern int EnterCriticalSection(void);
extern int Exec(struct EXEC *, int, char **);
extern void ExitCriticalSection(void);
extern void FlushCache(void);
extern int GetRCnt(int spec);
extern void InitCARD(int val);
extern int InitPAD(char *, int, char *, int);
extern int Krom2RawAdd(unsigned int);
extern int OpenEvent(unsigned int desc, int spec, int mode, long (*func)());
extern int ResetRCnt(int spec);
extern void ReturnFromException(void);
extern void SendPAD(char *, int, char *, int);
extern int SetRCnt(int spec, unsigned short target, int mode);
extern int StartCARD(void);
extern int StartPAD(void);
extern int StartRCnt(int spec);
extern int StopCARD(void);
extern void StopPAD(void);
extern int StopRCnt(int spec);
extern void SystemError(char, int);
extern int TestEvent(unsigned int event);
extern void _96_remove(void);
extern void _bu_init(void);
extern int _card_clear(int chan);
extern int _card_info(int chan);
extern int _card_load(int chan);
extern int _card_write(int chan, int block, unsigned char *buf);
extern void _new_card(void);
extern int close(int);
extern struct DIRENTRY *firstfile(char *, struct DIRENTRY *);
extern int format(char *);
extern struct DIRENTRY *nextfile(struct DIRENTRY *);
extern int open(char *, unsigned int);
extern int read(int, void *, int);
extern int write(int, void *, int);

#endif /* PSYQ_LIBAPI_H */
