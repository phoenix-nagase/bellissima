/* z-ai/glm-5.3-flash, round 5 of 8: size differs: retail 60, built 8 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

typedef struct {
    void *ra;
    int pad0[9];
    void *gp;
    void *sp;
    void *fp;
    void *s0;
    void *s1;
    void *s2;
    void *s3;
    void *s4;
    void *s5;
    void *s6;
    void *s7;
} TaskRegs;

void longjmp(TaskRegs *t, int ret)
{
    register void *ra = t->ra;
    register void *gp = t->gp;
    register void *sp = t->sp;
    register void *fp = t->fp;
    register void *s0 = t->s0;
    register void *s1 = t->s1;
    register void *s2 = t->s2;
    register void *s3 = t->s3;
    register void *s4 = t->s4;
    register void *s5 = t->s5;
    register void *s6 = t->s6;
    register void *s7 = t->s7;
}
