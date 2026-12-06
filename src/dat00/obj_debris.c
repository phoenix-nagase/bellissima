#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

void obj_shed_debris(u8 *obj) {
    int coords[3];
    int t;
    unsigned int flags;
    int r;

    if (*(u8 *)(obj + 0x8B) < 5) {
        t = *(short *)(obj + 0x8C) + sys_frame_count;
        if ((t & 7) == 0) {
            flags = 0x100;
            if ((t & 0x1F) == 0)
                flags = 0x200;
            r = rand();
            coords[0] = *(int *)(obj + 0x24) + ((r / 431) % 76 - 38) * 2048;
            r = rand();
            coords[1] = *(int *)(obj + 0x28) + ((r / 431) % 76 - 38) * 2048;
            r = rand();
            coords[2] = *(int *)(obj + 0x2C) + ((r / 431) % 76 - 38) * 2048;
            fx_spawn_debris(coords, 0, 0, flags | 0x50000032);
        }
    }
}
