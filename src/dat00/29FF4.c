#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

int func_80041FF4(int a) { a += 2000; if (a < 0x35E3) return 2; return a < 0x6BC6; }

int func_80042010(int i) { int *p; int v; if (i < 0) return 0; p = D_800BC790[i]; if (!(p[0] & 0x100)) return 0; v = p[3]; if (v < 0x35E3) return 2; return v < 0x6BC6; }
