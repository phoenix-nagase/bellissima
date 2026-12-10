#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

void obj_shed_debris(u8 *obj) {
    int coords[4]; /* fx_spawn_debris copies a V16 */
    int t;
    unsigned int flags;
    int r;

    if (((Actor *)obj)->ai_kind < 5) {
        /* PERFRAME(every): a piece of debris on one step in 8 of the mode's
           count, each actor on its own step (its number added), placed with
           rand. */
        t = ((Actor *)obj)->tgt + sys_frame_count;
        if ((t & 7) == 0) {
            flags = 0x100;
            if ((t & 0x1F) == 0)
                flags = 0x200;
            r = rand();
            coords[0] = ((Actor *)obj)->m.pos.vx + ((r / 431) % 76 - 38) * 2048;
            r = rand();
            coords[1] = ((Actor *)obj)->m.pos.vy + ((r / 431) % 76 - 38) * 2048;
            r = rand();
            coords[2] = ((Actor *)obj)->m.pos.vz + ((r / 431) % 76 - 38) * 2048;
            fx_spawn_debris(coords, 0, 0, flags | 0x50000032);
        }
    }
}
