#ifndef COMMON_H
#define COMMON_H

/* The split assembly uses splat's glabel/endlabel/nonmatching macros, so the
   asm included by INCLUDE_ASM needs macro.inc rather than labels.inc. */
#include "types.h"

#define INCLUDE_ASM_USE_MACRO_INC 1
#include "include_asm.h"

#endif /* COMMON_H */
