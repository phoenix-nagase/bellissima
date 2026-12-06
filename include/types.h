#ifndef BELLISSIMA_TYPES_H
#define BELLISSIMA_TYPES_H

/* Fixed-width names, matching the spelling drafts from the assembly use so
   they compile here without rewriting. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

/* An integer that holds an address, for the few places that compute one
   with integer arithmetic. The console's is 32 bits; a host compiler's
   <stdint.h> has its own. (The build defines __GNUC__ as 2.) */
#if __GNUC__ == 2
typedef int intptr_t;
typedef unsigned int uintptr_t;
#else
#include <stdint.h>
#endif

/* The SDK's own spellings (sys/types.h), under the SDK's guards. */
#ifndef _UCHAR_T
#define _UCHAR_T
typedef unsigned char u_char;
#endif
#ifndef _USHORT_T
#define _USHORT_T
typedef unsigned short u_short;
#endif
#ifndef _UINT_T
#define _UINT_T
typedef unsigned int u_int;
#endif
#ifndef _ULONG_T
#define _ULONG_T
typedef unsigned long u_long;
#endif

#endif /* BELLISSIMA_TYPES_H */
