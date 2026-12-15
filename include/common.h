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

/* REGION_JAPAN: the two Japanese releases, the first (REGION_JPN) and Rev 1
   (REGION_JPN1). They share dat01 with USA; the first differs from Rev 1 in
   nineteen pieces of dat00 and in where crt0 is linked (docs/regions.md). */
#if defined(REGION_JPN) || defined(REGION_JPN1)
#define REGION_JAPAN 1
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

/* PSX_BUILD: this is the matching build, GCC 2.7.2 for the console (the
   Makefile defines __GNUC__ as 2), not a host compiler's. The few forms
   below that only that compiler takes, or that depend on the console's
   layout, have a portable form for a host. */
#if __GNUC__ == 2
#define PSX_BUILD 1
#endif

/* RETURN_UNSET: a return with no value in a function that has a result
   type. The function is int so that the compiler keeps the result register
   live to its exit (the original most likely left the type out); its callers
   ignore the result on these paths. GCC 2.7.2 accepts a bare return there; a
   host compiler does not, and for it the result is 0. */
#ifdef PSX_BUILD
#define RETURN_UNSET return
#else
#define RETURN_UNSET return 0
#endif

/* FELL_OFF(v): the end of a function with a result type that the original
   leaves without a return, its caller then getting whatever the result
   register holds. A host compiler's result there is undefined and differs
   from platform to platform, so on a host the function returns v: the
   console's where its code fixes one (and a caller reads it), else 0. */
#ifdef PSX_BUILD
#define FELL_OFF(v)
#else
#define FELL_OFF(v) return (v)
#endif

/* UNSET_INIT(v): a host's first value for a local that the original may
   read before setting, or that a host compiler cannot prove set before it
   is read; written after the name (int k UNSET_INIT(0);). The console reads
   what its register or stack slot held from earlier code, a host's would
   differ from platform to platform: v is the console's where it is known
   and constant, else 0. */
#ifdef PSX_BUILD
#define UNSET_INIT(v)
#else
#define UNSET_INIT(v) = v
#endif

/* SCRATCHPAD(off): the address of byte off of the console's scratchpad, the
   1024 bytes of fast memory at 0x1F800000, as a char *. Every use of the
   scratchpad in the game's units goes through it, so a host build can
   define it as a buffer of its own before this header. */
#ifndef SCRATCHPAD
#define SCRATCHPAD(off) ((char *)(0x1F800000 + (off)))
#endif

/* OFFSET_OF(T, m) is the offset of member m in T (a member, or a path of
   members and indices). A host has the standard offsetof (MSVC's C compiler
   has no __builtin_offsetof). */
#ifdef PSX_BUILD
#define OFFSET_OF(T, m) ((int)&((T *)0)->m)
#else
#include <stddef.h>
#define OFFSET_OF(T, m) ((int)offsetof(T, m))
#endif

/* MEMBER_VAL(p, T, m): member m of the T that p points to, as an object of
   the member's own type at its offset from p. */
/* FAKE(expr): unlike p->m it is not a member access to the compiler, which orders loads and stores differently for the two; used where the code only matches that way */
#define MEMBER_VAL(p, T, m) (*(__typeof__(((T *)0)->m) *)((char *)(p) + OFFSET_OF(T, m)))

/* SCRATCHPAD_PTR(T, m): the address of member m of T, a struct that lays out
   the scratchpad from its start, as a pointer to the member's type;
   SCRATCHPAD_VAL(T, m) is the member itself, reached through that pointer. */
/* FAKE(expr): unlike ((T *)SCRATCHPAD(0))->m neither is a member access of T to the compiler, which then moves loads of other records' members across a store to the scratchpad and addresses the member from its own address; used where the code only matches that way */
#define SCRATCHPAD_PTR(T, m) ((__typeof__(((T *)0)->m) *)SCRATCHPAD(OFFSET_OF(T, m)))
#define SCRATCHPAD_VAL(T, m) (*SCRATCHPAD_PTR(T, m))

/* FIXED_RAM(addr): a fixed address in the console's main memory that the
   programs agree on (the state the boot program leaves below them at
   0x80010000, the file table, the boot program's load area), as a char *.
   A host build can map them by defining it before this header. */
#ifndef FIXED_RAM
#define FIXED_RAM(addr) ((char *)(addr))
#endif

/* HARD_REG(r): a local variable kept in the named register of the console's
   processor. A host compiler has no such register and gets a plain local. */
#ifdef PSX_BUILD
#define HARD_REG(r) __asm__(r)
#else
#define HARD_REG(r)
#endif

/* PART_NAME(type, name, target): `name`, used as an array of `type`, is a
   second name for part of another object: `target` is the address it stands
   for. In the matching build it is a symbol of its own that the link puts
   there (a program's commons.c, or with PART_ASM_NAME the declaration's
   assembler name `sym`), so the compiler does not know the two names are
   one object; the code only matches so. PART_ASM_NAME_N declares it with a
   size, n elements, where the code needs it seen as small data. A host compiler gets a constant
   pointer to the part, and no second object. Each use has an ALIAS tag. */
#ifdef PSX_BUILD
#define PART_NAME(type, name, target) extern type name[]
#define PART_ASM_NAME(type, name, sym, target) extern type name[] __asm__(sym)
#define PART_ASM_NAME_N(type, name, n, sym, target) extern type name[n] __asm__(sym)
#else
#define PART_ASM_NAME_N(type, name, n, sym, target) static type *const name = (type *)(target)
#define PART_NAME(type, name, target) static type *const name = (type *)(target)
#define PART_ASM_NAME(type, name, sym, target) static type *const name = (type *)(target)
#endif

/* setTagLen(p, n): a packet's length set and its link cleared. The game does
   both in one store of the packet's first word; where a packet's link is a
   host pointer the two are separate fields. */
#ifdef PSX_BUILD
#define setTagLen(p, n) ((p)->tag = (u_long)(n) << 24)
#else
#define setTagLen(p, n) (setlen(p, n), setaddr(p, 0))
#endif

/* USA_EUR(u, e): any other constant that differs between USA and the
   European releases. */
#if defined(REGION_EUROPE)
#define USA_EUR(u, e) (e)
#else
#define USA_EUR(u, e) (u)
#endif

/* USA_EUR_JPN(u, e): a constant the European and the Japanese releases
   share against USA's (the buttons that confirm and cancel, for one). */
#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
#define USA_EUR_JPN(u, e) (e)
#else
#define USA_EUR_JPN(u, e) (u)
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

/* USA_FRA_GER_JPN(u, f, g, j): a text in the four languages: u in USA and
   Europe (English), f in France, g in Germany, j in the Japanese releases. */
#if defined(REGION_FRA)
#define USA_FRA_GER_JPN(u, f, g, j) (f)
#elif defined(REGION_GER)
#define USA_FRA_GER_JPN(u, f, g, j) (g)
#elif defined(REGION_JAPAN)
#define USA_FRA_GER_JPN(u, f, g, j) (j)
#else
#define USA_FRA_GER_JPN(u, f, g, j) (u)
#endif

/* USA_JPN(u, j): a constant that differs between USA and the Japanese
   releases. */
#if defined(REGION_JAPAN)
#define USA_JPN(u, j) (j)
#else
#define USA_JPN(u, j) (u)
#endif

/* USA_JPN_JPN1(u, j, r): a constant the Japanese releases change apart:
   j in the first (jpn), r in Rev 1 (jpn1), u elsewhere. */
#if defined(REGION_JPN)
#define USA_JPN_JPN1(u, j, r) (j)
#elif defined(REGION_JPN1)
#define USA_JPN_JPN1(u, j, r) (r)
#else
#define USA_JPN_JPN1(u, j, r) (u)
#endif

#endif /* COMMON_H */
