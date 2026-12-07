#ifndef VARIABLES_H
#define VARIABLES_H

#include "structs.h"
#include <psyq/kernel.h>
#include <psyq/libgpu.h>
#include <psyq/libcd.h>

/* The boot module's globals that more than one file reads. Each object is
   defined in the C file that owns it (the commons in commons.c); a type here
   is the width of the accesses seen. None is left: each unit declares what
   it alone reads, and the SDK libraries' shared state is in sdk_internal.h. */

#endif /* VARIABLES_H */
