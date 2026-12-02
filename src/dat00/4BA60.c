#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

void func_80063A60(void) { D_800B7A28 = 1; }

void func_80063A70(void)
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
    D_800B7A2C = 0;
    envp = &env;
    retry = 4;
    while (1) {
        rect = D_800B7104[0];
        VSync(0);
        switch (D_800B7A2C) {
        case 0:
            if (func_80068DD4(2, 0, 0) == 0)
                func_80069450();
            D_800B7A2C = 1;
            break;
        case 1:
            if (func_80068DC8() == 0)
                D_800B7A2C = 2;
            break;
        case 2:
            DrawSync(0);
            VSync(0);
            SetDefDispEnv(envp, 0, 0, 0x140, 0xF0);
            PutDispEnv(envp);
            ClearImage(&rect, 1, 1, 1);
            DrawSync(0);
            /* FAKE(expr): D_800B7A28 is touched asynchronously; the volatile access
               keeps this store from being scheduled past the argument setup. */
            *(volatile int *)&D_800B7A28 = 0;
            if (func_80069490(1, s0, (int)func_80063A60) == 0) {
                printf(D_80018C40);
                D_800B7A2C = retry;
            } else {
                D_800B7A2C = 3;
            }
            break;
        case 3:
            if (D_800B7A28 != 0)
                D_800B7A2C = retry;
            break;
        case 4:
            func_80063A08();
            s0[8] = 0x801FFFF0;
            s0[9] = 0;
            FlushCache();
            EnterCriticalSection();
            Exec(s0, 1, 0);
            break;
        }
    }
}
