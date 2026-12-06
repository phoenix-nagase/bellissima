#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* sys_exec's .sbss, 0x800B7A28-0x800B7A30: its statics, in this order. */
static int sys_exec_load_done;
static int sys_exec_state;

/* sys_exec's .sdata, 0x800B7104-0x800B710C. */
RECT sys_exec_clear_rect[1] = {
    { 0, 0, 0x0140, 0x01E0 },
};

/* Completion callback sys_exec_load_and_run passes to cdq_load_entry. */
void sys_exec_load_done_cb(void) { sys_exec_load_done = 1; }

void sys_exec_load_and_run(void)
{
    int base;
    int *s0;
    RECT rect;
    DISPENV env;
    DISPENV *envp;
    int retry;

    base = D_800B81AC;
    s0 = (int *)(base + 0x78);
    *(struct S60 *)s0 = *(struct S60 *)(base + 0x3C);
    sys_exec_state = 0;
    envp = &env;
    retry = 4;
    while (1) {
        rect = sys_exec_clear_rect[0];
        VSync(0);
        switch (sys_exec_state) {
        case 0:
            if (cdq_stream_ctl(2, 0, 0) == 0)
                cdq_stop();
            sys_exec_state = 1;
            break;
        case 1:
            if (cdq_get_state() == 0)
                sys_exec_state = 2;
            break;
        case 2:
            DrawSync(0);
            VSync(0);
            SetDefDispEnv(envp, 0, 0, 0x140, 0xF0);
            PutDispEnv(envp);
            ClearImage(&rect, 1, 1, 1);
            DrawSync(0);
            /* FAKE(expr): sys_exec_load_done is touched asynchronously; the volatile access
               keeps this store from being scheduled past the argument setup. */
            *(volatile int *)&sys_exec_load_done = 0;
            if (cdq_load_entry(1, s0, (int)sys_exec_load_done_cb) == 0) {
                printf("FAIL REQCOMP\n");
                sys_exec_state = retry;
            } else {
                sys_exec_state = 3;
            }
            break;
        case 3:
            if (sys_exec_load_done != 0)
                sys_exec_state = retry;
            break;
        case 4:
            sys_shutdown();
            s0[8] = 0x801FFFF0;
            s0[9] = 0;
            FlushCache();
            EnterCriticalSection();
            Exec(s0, 1, 0);
            break;
        }
    }
}
