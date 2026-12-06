/* deepseek/deepseek-v4.1-flash, round 1 of 4: 5 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

extern void (*send_pad_func)(void *, int, void *, int);

void _SendPAD(void *a0, int a1, void *a2, int a3) {
    send_pad_func(a0, a1, a2, a3);
}
