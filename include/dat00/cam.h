#ifndef DAT00_CAM_H
#define DAT00_CAM_H

/* The flight camera: its object, mode and target, and the circling and kill
   views. */

#include "structs.h"

int cam_circle_angle;
int cam_mode_saved;
int cam_target;
int cam_kill_time;
int cam_circle_height;
int cam_mode;
int cam_circle_radius;
extern CamObj cam_obj;
/* ALIAS: cam_obj as an array of words, for the accesses that only match that way */
PART_ASM_NAME(int, cam_obj_w, "cam_obj", &cam_obj);
/* ALIAS: fields of cam_obj under their own symbols (m.rot.pitch,
   m.path.pitch; the units that alone use m.pos.vy, m.pos.vz and m.vel.vx
   declare those), for the accesses that only match that way: through
   cam_obj's fields the compiler shares one address register among them,
   which retail does not */
PART_NAME(int, cam_obj_rot, &cam_obj.m.rot.pitch);
PART_NAME(int, cam_obj_path_pitch, &cam_obj.m.path.pitch);

#endif /* DAT00_CAM_H */
