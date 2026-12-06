#ifndef PSYQ_LIBPRESS_H
#define PSYQ_LIBPRESS_H

#include "types.h"

/* Prototypes, as the SDK declares them. */
extern int DecDCTBufSize(u_int *bs);
extern void DecDCTReset(int mode);
extern void DecDCTin(u_int *buf, int mode);
extern int DecDCTinCallback(void (*func)());
extern int DecDCTinSync(int mode);
extern void DecDCTout(u_int *buf, int size);
extern int DecDCToutCallback(void (*func)());
extern int DecDCToutSync(int mode);
extern void DecDCTvlc(u_int *bs, u_int *buf);

#endif /* PSYQ_LIBPRESS_H */
