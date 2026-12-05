/* moonshotai/kimi-k3.1-pro, round 2 of 5: size differs: retail 48, built 32 */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

extern void gte_SetRotMatrix(int *m);

void SetColorMatrix(int *m) {
    gte_SetRotMatrix(m);
}
