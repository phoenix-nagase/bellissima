#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/demo.h"
#include "dat00/map.h"
#include "dat00/obj.h"
#include "dat00/plr.h"
#include "dat00/sys.h"
#include "dat00/functions.h"

/* Sets up entry demo_replay_frame of the table at replay_fx_buf (its first 24-byte
   record fills the actor at plr_actor and gives the record count), then
   hands each further record by kind (low four bits of its first word) to a
   slot of obj_table, wpn_bullets, wpn_missiles or map_objs, or to
   fx_spawn_smoke, fx_spawn_explosion, fx_spawn_debris; slots left over are cleared. */
void demo_replay_load_frame(void)
{
    PS *a = plr_actor;
    int n0 = 1, n4 = 0, n3 = 0, n8 = 0;
    int i, n;
    Rec24 *r;

    if (demo_replay_frame >= replay_frames || demo_replay_frame < 0)
        demo_replay_frame = 0;
    if (demo_replay_frame == replay_start)
        demo_replay_clear();
    replay_recording = 0;
    if (sky_rain_count != 0)
        sky_rain_update();
    fx_sprite_update();
    fx_debris_update();
    replay_fx_events = (Rec24 *)(replay_fx_buf + demo_replay_frame * replay_fx_per_frame * 24);
    r = replay_fx_events;
    a->flags = r->w0;
    a->m.rot.pitch = r->a;
    a->m.rot.yaw = r->b;
    a->m.rot.roll = r->c;
    a->m.pos.vx = r->x;
    a->m.pos.vy = r->y;
    a->m.pos.vz = r->z;
    mat_from_angles(&a->m.rot.pitch, a->imat.f, (short *)&a->mat);
    a->ground_y = map_ground_height(&a->m.pos.vx);
    if (sys_mode == 5)
        demo_replay_view = ((unsigned short)r->d >> 8) & 3;
    n = (unsigned short)r->d & 0x3F;
    for (i = 1; i < n; i++) {
        r = &replay_fx_events[i];
        switch (r->w0 & 0xF) {
        case 0: {
            int *q = (int *)obj_table[n0];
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
            fx_spawn_smoke(&r->x, r->a, r->b, *(int *)&r->c);
            break;
        case 2:
            fx_spawn_explosion(&r->x, r->a, r->b, *(int *)&r->c);
            break;
        case 4: {
            Bullet *q = (Bullet *)wpn_bullets + n4;
            q->flags = r->w0;
            q->x = r->x;
            q->y = r->y;
            q->z = r->z;
            q->tail_x = r->a;
            n4++;
            q->tail_y = r->b;
            q->tail_z = r->c;
            break;
        }
        case 3: {
            Missile *q = wpn_missiles + n3;
            q->flags = r->w0;
            q->pos.vx = r->x;
            q->pos.vy = r->y;
            q->pos.vz = r->z;
            q->rot.pitch = r->a;
            n3++;
            q->rot.yaw = r->b;
            q->rot.roll = r->c;
            break;
        }
        case 8: {
            MapObj *q;
            for (; n8 < 24; n8++) {
                if (!(map_objs[n8].flags & 0x4000000))
                    break;
            }
            q = map_objs + n8;
            q->flags = r->w0;
            q->x = r->x;
            q->y = r->y;
            q->z = r->z;
            q->rot_x = r->a;
            q->rot_y = r->b;
            q->rot_z = r->c;
            n8++;
            q->model = r->d;
            q->cell_x = ((q->x >> 11) + 0x80000) >> 12;
            q->cell_z = (0x81000 - (q->z >> 11)) >> 12;
            break;
        }
        case 5:
            fx_spawn_debris(&r->x, r->a, r->b, *(int *)&r->c);
            break;
        }
    }
    for (; n0 < 64; n0++)
        obj_table[n0]->flags = 0;
    for (; n4 < 64; n4++)
        ((Bullet *)wpn_bullets)[n4].flags = 0;
    for (; n3 < 16; n3++)
        wpn_missiles[n3].flags = 0;
    for (; n8 < map_obj_count; n8++) {
        MapObj *q = map_objs + n8;
        if ((q->flags & 0x4000100) != 0x4000100)
            q->flags = 0;
    }
}
