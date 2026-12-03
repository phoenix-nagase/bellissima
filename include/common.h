#ifndef COMMON_H
#define COMMON_H

/* The split assembly uses splat's glabel/endlabel/nonmatching macros, so the
   asm included by INCLUDE_ASM needs macro.inc rather than labels.inc. */
#include "types.h"

#define INCLUDE_ASM_USE_MACRO_INC 1
#include "include_asm.h"

/* A function of another release that is still assembly there, inside
   #ifdef REGION_<TAG> (docs/regions.md). A name of its own keeps the stub
   counts, which read INCLUDE_ASM, to the USA build. The folder names the
   release's split; the Makefile points it at the release being built.
   (include_asm.h is splat's and rewritten by every split.) */
#define INCLUDE_REGION_ASM(FOLDER, NAME) INCLUDE_ASM(FOLDER, NAME)

/* REGION_EUROPE: the European releases, Europe (English), France and
   Germany. They share one build of the boot module and of dat01; France and
   Germany each have their own dat00 (docs/regions.md). */
#if defined(REGION_EUR) || defined(REGION_FRA) || defined(REGION_GER)
#define REGION_EUROPE 1
#endif

/* REGION_FRA_GER: France and Germany, translations of the European release
   with a dat00 each; they differ from each other in seven pieces of it. */
#if defined(REGION_FRA) || defined(REGION_GER)
#define REGION_FRA_GER 1
#endif

/* The European releases are PAL, 50 fields a second, where USA's is NTSC,
   60; timings counted in frames differ between them. NTSC_PAL(n, p) is the
   constant of the release being built. */
#if defined(REGION_EUROPE)
#define REGION_PAL 1
#define NTSC_PAL(n, p) (p)
#else
#define NTSC_PAL(n, p) (n)
#endif

/* USA_EUR(u, e): any other constant that differs between USA and the
   European releases. */
#if defined(REGION_EUROPE)
#define USA_EUR(u, e) (e)
#else
#define USA_EUR(u, e) (u)
#endif

/* USA_FRG(u, f): a constant that France and Germany change, u in the
   other releases and f in those two. */
#if defined(REGION_FRA_GER)
#define USA_FRG(u, f) (f)
#else
#define USA_FRG(u, f) (u)
#endif

/* USA_FRA_GER(u, f, g): a constant France and Germany each change. */
#if defined(REGION_FRA)
#define USA_FRA_GER(u, f, g) (f)
#elif defined(REGION_GER)
#define USA_FRA_GER(u, f, g) (g)
#else
#define USA_FRA_GER(u, f, g) (u)
#endif

#endif /* COMMON_H */
