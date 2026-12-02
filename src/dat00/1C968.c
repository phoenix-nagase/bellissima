#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

/* Sets up entry D_800B7F70 of the table at D_800B8540 (its first 24-byte
   record fills the actor at D_800B803C and gives the record count), then
   hands each further record by kind (low four bits of its first word) to a
   slot of D_800BC790, D_800B8494, D_800B8760 or D_800B7DF4, or to
   func_80032394, func_800327F4, func_80031C9C; slots left over are cleared. */
void func_80034968(void)
{
    Actor *a = (Actor *)D_800B803C;
    int n0 = 1, n4 = 0, n3 = 0, n8 = 0;
    int i, n;
    Rec24 *r;

    if (D_800B7F70 >= D_800B835C || D_800B7F70 < 0)
        D_800B7F70 = 0;
    if (D_800B7F70 == D_800B7FC4)
        func_800352D0();
    D_800B7EA4 = 0;
    if (D_800B86CC != 0)
        func_8002B970();
    func_8003203C();
    func_80031AD8();
    D_800B7F60 = (Rec24 *)(D_800B8540 + D_800B7F70 * D_800B80F4 * 24);
    r = D_800B7F60;
    a->flags = r->w0;
    a->f34 = r->a;
    a->f38 = r->b;
    a->f3C = r->c;
    a->vx = r->x;
    a->vy = r->y;
    a->vz = r->z;
    func_80060080(&a->f34, (int *)((char *)a + 0x88), (short *)((char *)a + 0xD0));
    a->f1C = func_80026EA8(&a->vx);
    if (D_800B7D14 == 5)
        D_800B7E58 = ((unsigned short)r->d >> 8) & 3;
    n = (unsigned short)r->d & 0x3F;
    for (i = 1; i < n; i++) {
        r = &D_800B7F60[i];
        switch (r->w0 & 0xF) {
        case 0: {
            int *q = D_800BC790[n0];
            q[0] = r->w0;
            q[9] = r->x;
            q[10] = r->y;
            q[11] = r->z;
            q[13] = r->a;
            q[14] = r->b;
            q[15] = r->c;
            n0++;
            q[1] = r->d;
            break;
        }
        case 1:
            func_80032394(&r->x, r->a, r->b, *(int *)&r->c);
            break;
        case 2:
            func_800327F4(&r->x, r->a, r->b, *(int *)&r->c);
            break;
        case 4: {
            Rec96 *q = (Rec96 *)D_800B8494 + n4;
            q->w[0] = r->w0;
            q->w[1] = r->x;
            q->w[2] = r->y;
            q->w[3] = r->z;
            q->w[9] = r->a;
            n4++;
            q->w[10] = r->b;
            q->w[11] = r->c;
            break;
        }
        case 3: {
            Rec96 *q = (Rec96 *)D_800B8760 + n3;
            q->w[18] = r->w0;
            q->w[0] = r->x;
            q->w[1] = r->y;
            q->w[2] = r->z;
            q->w[4] = r->a;
            n3++;
            q->w[5] = r->b;
            q->w[6] = r->c;
            break;
        }
        case 8: {
            Rec72 *q;
            for (; n8 < 24; n8++) {
                if (!(((Rec72 *)D_800B7DF4)[n8].w0 & 0x4000000))
                    break;
            }
            q = (Rec72 *)D_800B7DF4 + n8;
            q->w0 = r->w0;
            q->w4 = r->x;
            q->w8 = r->y;
            q->wC = r->z;
            q->h30 = r->a;
            q->h32 = r->b;
            q->h34 = r->c;
            n8++;
            q->w14 = r->d;
            q->w18 = ((q->w4 >> 11) + 0x80000) >> 12;
            q->w1C = (0x81000 - (q->wC >> 11)) >> 12;
            break;
        }
        case 5:
            func_80031C9C(&r->x, r->a, r->b, *(int *)&r->c);
            break;
        }
    }
    for (; n0 < 64; n0++)
        *D_800BC790[n0] = 0;
    for (; n4 < 64; n4++)
        ((Rec96 *)D_800B8494)[n4].w[0] = 0;
    for (; n3 < 16; n3++)
        ((Rec96 *)D_800B8760)[n3].w[18] = 0;
    for (; n8 < D_800B8470; n8++) {
        Rec72 *q = (Rec72 *)D_800B7DF4 + n8;
        if ((q->w0 & 0x4000100) != 0x4000100)
            q->w0 = 0;
    }
}
