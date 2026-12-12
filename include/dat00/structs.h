#ifndef DAT00_STRUCTS_H
#define DAT00_STRUCTS_H

/* Types for the game program (ACE2.DAT entry 0), each as it was written in the
   unit that first needed it; see docs/dat00.md. WordByte comes from the boot
   module's structs.h. */

#include "../structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "psyq/libcd.h"
#include "psyq/libspu.h"
#include "psyq/libetc.h"
#include "psyq/libgte.h"
#include "psyq/libapi.h"
#include "psyq/libpress.h"

typedef struct { int w[4]; } V16;

typedef struct { int w[8]; } Blk32;

typedef struct { unsigned char a, b, c, d; } S4;

typedef struct { unsigned char a, n, d[1]; } S2D;

typedef struct { char a; unsigned char n; unsigned char d[1]; } S2C;

typedef struct { int f[9]; } S36;

/* A map object kind (the table flt_map_obj_kinds, 12 bytes each, indexed by
   MapObjPlace.kind), copied into a map object by flt_init_map_objs and
   evt_set_map_obj: the model, the box's extents across and its height (each
   halved plus 0x14 in the object), and two of the object's angles. */
typedef struct {
    unsigned short model;       /* index in map_models; 0 stands for 0x100 and an object not drawn */
    unsigned short size_x;
    unsigned short height;
    unsigned short size_z;
    short rot_x, rot_y;
} MapObjKind;

typedef struct { unsigned int tag; unsigned int w; } Ent8;

/* The HUD's state and its message and small-text packets (hud_data, 0xB38
   bytes from hud_init_state); the two-element arrays are per frame. */
typedef struct {
    int flags;                  /* built each frame by hud_frame */
    int event_flags;
    POLY_GT4 *banner[2];        /* hud_banner_draw letters */
    int alt_readout, speed_readout, f18, f1C, f20;
    int fuel;                   /* left of fuel_frames, 0x1000 full */
    int clock_min, time_left_sec, clock_base_frames, time_end_frames;
    int fuel_frames;            /* frames: hud_init_state's count times 30 */
    int hp;                     /* player hp per hp_max, 0x1000 full */
    int hp_max;
    short f44, f46, f48, range_bar_dx, f4C, f4E;
    short circle_r;             /* radius of hud_circle */
    short f52, f54;
    short pad56;
    int ils_lateral, ils_vertical, runway_dist, runway_x, runway_y, runway_z;
    char pad70[4];
    int seeker_half;            /* seeker window half-size */
    int f78;
    int radar_clear, radar_visible, jam_timer, jam_noise;
    int alt_warn_low, alt_warn_high;     /* altitude warning bounds against hud_alt_agl */
    int radar_mode, radar_tgt, radar_lock, radar_sel;   /* hud_draw_radar's arguments */
    int gun_range;
    int fA8, fAC;               /* lock ranges for the two target classes */
    int msl_icon_n;
    int n;                      /* small-text sprites used this frame */
    SPRT *text[2];              /* 100 small-text sprites each */
    TILE msg_bg[2];             /* radio message box */
    SPRT msg_spr[2];
    DR_TPAGE msg_tpage[2][2];
    DR_TPAGE text_tpage[2];
    SPRT msg[2][64];            /* message glyphs (hud_msg_draw_text) */
} HudData;





/* A camera move: from, to and a frame count (the two of menu_cam). */
typedef struct { V16 from; V16 to; int count; } CamMove;


typedef struct { char pad[0xC]; unsigned char a, b; unsigned short c; } S97;

typedef struct { int w[8]; } S32;

/* A menu window (0x2C bytes; win_recs holds win_count of them, win_update
   steps each): a box with a line of text, moved and sized by its open and
   close animations from the from_ rectangle to the to_ one. */
typedef struct {
    char style;         /* 0 outlined (win_draw_outlined), else solid */
    char mode;          /* brightness: 0 fading, 1 full, 2 pulsing; 3 and up no box */
    char state;         /* 0 off, 1 shown, 2 to 5 animating (win_update) */
    char bright;        /* brightness step, 0 to 0xF */
    short x, y, w, h;
    short step;         /* animation step, 0 to 12 */
    short clut;         /* text colour in mode 1 */
    char text_dx;       /* text offset from x, y */
    char text_dy;
    char font;          /* menu_font while drawing, when font_on is 1 */
    char font_on;
    short text_mode;    /* 0 typed out, 1 whole, 2 one character, negative none */
    short text_pos;     /* characters typed so far */
    short to_x;         /* animation target */
    short to_y;
    short to_w, to_h;
    short from_x;       /* animation start */
    short from_y, from_w, from_h;
    char *text;          /* the text's address */
} Win;

/* Three angles of an actor (pitch, yaw, roll) and a fourth word. */
typedef struct { int pitch, yaw, roll, pad; } Angles;

/* The camera view (cam_view, 0x44 bytes): the view matrix the GTE is loaded
   with, the eye, the point looked at and the roll about the line of sight.
   cam_look_at builds the rotation from the last three and cam_set_eye the
   translation from the eye; cam_apply does both. */
typedef struct {
    MATRIX m;           /* view rotation and translation */
    VECTOR eye;
    VECTOR at;
    int roll;
} CamView;

/* The motion state at 0x24 of an actor and of the player's record, which
   obj_move, obj_velocity_from_angles and the player's attitude code take by
   pointer: position, attitude, speed and velocity. */
typedef struct {
    VECTOR pos;         /* position */
    Angles rot;         /* attitude */
    Angles rot_rate;    /* attitude rates */
    int speed;
    VECTOR vel;         /* velocity; the offset from the parent while placing an attached actor */
    Angles path;        /* ? direction of travel, which the velocity follows */
    Angles path_rate;   /* ? */
} Motion;

/* An actor of the game program (0x174 bytes; obj_table points to each,
   entry 0 being the player's record, PS, which shares the first 0x88
   bytes): flags at 0, the motion state at 0x24, the state stack at 0xA8
   and the step words at 0xE4. From 0x88 on the two differ (0xD0 is reload
   here, a matrix in PS). */
typedef struct {
    int flags;
    int lod_slot;       /* its entry in obj_model_lods */
    int model;
    int plr_dist;       /* distance to the player */
    int slot;           /* own index in obj_table */
    int missiles_out;
    int hp;
    int ground_y;       /* map_ground_height under the position */
    int target;         /* index in obj_table of the target, -1 for none */
    Motion m;
    unsigned char c88;  /* AI mode (ai_update): 0 no AI; 2 AI; 1 and 3 AI, but
                           asleep (flag 0x200 cleared) beyond 0xFFFF and
                           0x88B8 from the player */
    unsigned char mode; /* 0 start, 1 dying, 2 by ai_kind, 3 scripted */
    char c8A;
    unsigned char ai_kind;
    short tgt;          /* index in tgt_records */
    short s8E;
    short s90;
    short weapon;       /* index in ai_surface_specs */
    short spec;         /* index in ai_ac_specs */
    short evt;          /* event run by evt_run */
    short s98;
    short mnv_seq;
    short s9C;
    short parent;       /* index in obj_table of the actor it is attached to */
    int flags2;
    int bank_yaw_rate;
    short a[6];         /* state stack */
    int state_timer;
    int script;         /* index in ai_script_nodes */
    char padBC[4];
    unsigned int script_time; /* time in the current ai_script_nodes entry */
    int engage_target;
    int tailed_time;
    int gun_timer;
    int reload;
    int missiles_left;
    int mnv_node;
    int mnv_seq_pos;
    int mnv_delay;
    short st[4];        /* step words */
    int step_timer;
    int step_flags;
    int fF4;
    int home_pos[4];    /* a point (ai_loiter_at) */
    int speed_scale_fx;
    int base_speed;
    int accel;
    int turned_pitch, turned_yaw, turned_roll;
    int f120, f124;
    int climbed;
    int spin_rate, f130;
    Angles goal;        /* attitude to reach; also a saved attitude and a bearing's angles */
    int goal_dx;
    int goal_dy;
    int goal_dz;
    char pad150[4];
    int hold_count;
    int set_speed;
    int map_obj;        /* index in map_objs, -1 for none */
    int map_obj_kind;
    int map_ofs_x, map_ofs_y, map_ofs_z;
    char pad170[4];
} Actor;

/* One 8-byte entry of the font table: texture coordinates, size and a vertical offset. */
typedef struct { unsigned char u, v; unsigned short w, h, yo; } Glyph;

typedef struct { int w[25]; } Blk100;

/* The player's record (plr_actor, obj_table[0]; 0x3F8 bytes): the first
   0x88 bytes as in Actor, then the attitude matrices, the flight controls,
   the model's parts and the engine exhaust. flt_init_player sets it up. */
typedef struct {
    int flags;
    int lod_slot;       /* its entry in obj_model_lods */
    int model;          /* aircraft, index in plr_ac_specs */
    int plr_dist;
    int slot;
    int missiles_out;   /* its missiles in flight, as Actor's: wpn_spawn_missile counts one up
                           through the Actor layout, flt_update down when it ends */
    int hp;
    int ground_y;
    int target;
    Motion m;
    S36 imat;           /* attitude matrix from m.rot (int) */
    S36 path_imat;      /* matrix from m.path (int) */
    MATRIX mat;         /* attitude matrix from m.rot */
    MATRIX path_mat;    /* matrix from m.path, giving the velocity */
    int plr_flags;      /* bit 0 stalled, bit 1 levelling off */
    int ac_flags;       /* plr_ac_flags_tbl for the aircraft */
    int throttle;       /* speed << 9, stepped by plr_throttle */
    int ctl_roll;       /* control rates, from the pad (plr_steer_*) */
    int ctl_pitch;
    int ctl_yaw;
    int yaw_hold;       /* frames the yaw control is at its limit */
    int gun_ammo;
    int gun_accum;
    int missile_rails;
    int missiles;
    int brake;          /* ? up while braking (plr_thrust_*) */
    int f140;           /* ? */
    unsigned char *parts[12]; /* model parts, drawn by obj_draw_all */
    int part_ofs[12][3];      /* their offsets */
    int part_rot[4][3];       /* rest angles of parts 3, 4, 5 and 6 (obj_draw_all) */
    int roll_defl, pitch_defl, yaw_defl; /* drawing angles, from the control rates */
    int burner;         /* ? up while accelerating; shortens the exhaust */
    int nozzle[2][2];   /* exhaust centre of each engine */
    int nozzle_pts[2][4][2]; /* exhaust corners of each engine */
    int nozzle_z;
    int engines;        /* number of exhausts drawn, 0 to 2 */
    int exhaust_rgb[2]; /* exhaust colours, alternating by frame */
    unsigned short shadow_u, shadow_v; /* ground shadow texture */
    int roll_ret[3];    /* roll return rate by height band */
    int throttle_max;
    POLY_F3 exhaust[2][2][4]; /* per frame buffer and engine */
} PS;

/* The head of the player's aircraft model data (sys_parts[0]), which
   flt_init_player reads: the engine exhaust, a part's offset, the light, the
   shadow texture and the offsets of the twelve parts; each part's offset and
   rotation follow. */
typedef struct {
    int f0;
    int exhaust_rgb[2];         /* the first also holds flags: engines in bits 24-27, 0x10000000 the nozzle shape */
    unsigned short part0_y, part0_z; /* halved offset of part 0 */
    unsigned short nozzle_x;    /* half the spacing of the two nozzles */
    unsigned short nozzle_y;
    unsigned short nozzle_z;
    unsigned short nozzle_w, nozzle_h; /* half-size of an exhaust */
    char light_a[6];            /* flt_init_light's two arguments, which it does not read: three shorts */
    char light_b[6];            /* each, its constants: the direction 0x1000, -0x1000, 0x1000 and 0x44C thrice */
    unsigned short shadow_u, shadow_v;
    unsigned short parts[12];   /* offsets of the parts in this data, 0 for none */
} PlrModelHead;

/* The flight camera (cam_obj, 0xEC bytes), laid out as the player's record
   PS from 0x24: a motion state and the matrices built from its angles.
   cam_follow, cam_circle and the mission sequences set it; the map and sky
   drawers view the scene from it. */
typedef struct {
    Motion m;           /* m.vel: the point cam_circle circles */
    S36 imat;           /* matrix from m.rot (int) */
    S36 path_imat;
    MATRIX mat;         /* view matrix from m.rot */
    MATRIX path_mat;
} CamObj;

typedef struct {
    int flag;
    char *p[12];
} Reloc;

typedef struct { int v[4]; } V4;

typedef struct {
    int w[9];
} Head;

typedef struct {
    int x[4];
} Tail;

typedef struct {
    Head head;
    Tail tail;
    char pad[0x144];
} Big;

typedef struct {
    Head head;
    char pad[0x7C];
    int fieldA0;
} InStruct;

/* A kanji glyph cache (font_kanji_cache holds two, 16x16 and 12x12 cells),
   set up by font_init_kanji_cache and sent to VRAM by font_kanji_upload. */
typedef struct {
    int w, h;                   /* glyph cell size */
    int page;                   /* texture page number minus 0x15 */
    int x, y;                   /* where the cells start in the page */
    u32 slot[256];              /* bit 31: glyph to upload */
    char *pixels;               /* the glyphs, glyph_size bytes each */
    int glyph_size;
} KanjiCache;

/* A glyph-set record of font_glyph_sets (0x1C bytes): the cell size of a
   font's glyph sheet, where it lies in its texture page, the page and the
   CLUT. */
typedef struct {
    int cell_w, cell_h;
    int row_w;                  /* width of a row of glyphs in the sheet */
    int u, v;                   /* the sheet's origin in the page */
    int page;                   /* texture page number minus 0x15 */
    int clut;
} FontGlyphSet;

/* An entry of font_table (0x18 bytes, four fonts; font_init): the cell
   size, the glyph sheets and, for a font with kanji, its cache. */
typedef struct {
    int cell_w;                 /* width of a one-byte character */
    int wide_w;                 /* width of a two-byte character */
    int cell_h;
    FontGlyphSet *set;
    FontGlyphSet *alt_set;      /* the kana sheet, 0 for none */
    KanjiCache *kanji;          /* 0 for none */
} FontEntry;

/* FAKE(expr): FONT_ALT(src, m): member m of a font's kana sheet, read
   whether or not the font has one. No font of this game has (font_init sets
   every alt_set to 0), so every such read is through a null pointer: on the
   console it reads low memory and nothing faults. The values only reach
   code that tests alt_set first (font_put_kana and the text printers) and
   two functions nothing calls, so a host takes 0 for a font with no sheet. */
#ifdef PSX_BUILD
#define FONT_ALT(src, m) ((src)->alt_set->m)
#else
#define FONT_ALT(src, m) ((src)->alt_set != 0 ? (src)->alt_set->m : 0)
#endif

typedef struct {
    u32 unk0;       
    u32 flags;
    u32 idx;
    u8  pad[0x30];  
    u32 *ptr;       
} T0;

typedef struct { short x; short z; } Vec2s;



typedef struct { short x, y; } Pair2;

typedef struct {
    unsigned short outx;   
    unsigned short outy;   
    unsigned short pad0;   
    unsigned short pad1;   
    unsigned short in0;    
    unsigned short in1;    
    unsigned short in2;    
    unsigned short pad2;   
    int pad3[4];           
    int r30;               
    int r34;               
} PlaceNameProj;

typedef struct {
    int dx, dy, dz;
    int pad0;
    short m[9];
    short pad1[7];
} Locals;

typedef struct { int w[8]; } T20;

typedef struct {
    int relocated;
    int banner_strings;
    int msg_strings;
    int msg_table;
    int unk10;
    int glyphs;
} HudBlock;

typedef struct {
    int flags;
    int gun_range;
    int f2;
    int f3;
    int f4;
    int f5;
    int circle_r;
    int f7;
    int f8;
} HudInitArgs;

/* Where one point lies as seen from an actor's frame (vec_bearing,
   vec_bearing_noroll): elevation and azimuth angles, the bank that would
   bring it overhead, and the distance, negated when the point is on the frame's +z side. */
typedef struct {
    int pitch;
    int yaw;
    int roll;           /* ? bank towards it */
    int pad;
    int dist;
} Bearing;

/* The targeting record of an actor (0x58 bytes): tgt_records holds one per
   actor slot, reached by Actor.tgt (its slot), record 0 the player's. The
   tgt_ functions keep who it targets and who pursues it; the bearings are
   kept by the AI steps and by ai_update. */
typedef struct {
    int flags;          /* 1 target bearing current, 2 to_plr refreshed, 4 near the player */
    int target;         /* slot it targets, -1 for none */
    int lock_time;      /* time on that target */
    int pursuer;        /* slot that claimed it as its target, -1 for none */
    int pursuers;       /* how many actors target it */
    int hdg_diff;       /* the attitude difference to the target (tgt_angle_diff; the player's by tgt_update_player), not a bearing */
    unsigned int grade; /* 0 gun range, 1 missile range, 2-4 farther (tgt_update) */
    Bearing to_tgt;     /* to the target (or the object it follows) */
    Bearing to_point;   /* to the point it flies to */
    Bearing to_plr;     /* to the player, every 16 frames */
} TgtRecord;

/* The flight record of an AI aircraft type (0x34 bytes): ai_ac_specs holds
   them, reached by Actor.spec. Its class, speeds, the limits and rates the
   mnv_ steps turn with, its height band and its missile. */
typedef struct {
    int kind;               /* class, giving Actor.ai_kind (obj_init_aircraft) */
    unsigned int spd_min;
    unsigned int spd_cruise;
    unsigned int spd_max;
    int climb_max;          /* pitch for the largest height change (mnv_bank_steer) */
    int bank_max;           /* bank of a full turn (mnv_bank_steer) */
    unsigned int pitch_rate;
    int yaw_rate;           /* yaw rate per bank (mnv_bank_steer) */
    unsigned int roll_rate;
    int accel;              /* speed step */
    unsigned int alt_max;
    unsigned int alt_min;
    int missile;            /* index in ai_missile_kind_tbl */
} AiAcSpec;

/* The pilot record of an AI aircraft (0x1C bytes): ai_pilot_specs holds
   them, reached by Actor.weapon of an aircraft. The times its state machine
   runs on, the maneuver sequences it picks and its missile load. */
typedef struct {
    unsigned short pursued_max;     /* time with a pursuer before it evades */
    unsigned short evade_time;
    unsigned char seq4;             /* ? a maneuver sequence */
    unsigned char seq_break;        /* sequence flown after an attack's missiles are spent */
    unsigned short tailed_max;      /* time tailed before it breaks away */
    unsigned short break_time;
    unsigned char seq_far;          /* maneuver sequences by the player's distance */
    unsigned char seq_mid;
    unsigned char seq_near;
    unsigned char seq_shake;        /* sequence for shaking off a pursuer */
    unsigned char seq_missile_a;    /* ? sequences for evading a missile */
    unsigned char seq_missile_b;    /* ? */
    unsigned char f10;
    unsigned char missiles;         /* missiles carried */
    unsigned short reload_idle;     /* reload time set while it has no target */
    unsigned short reload;          /* reload time after a missile */
    unsigned short attack_time;     /* state time as the lead attacker */
    unsigned short support_time;    /* ? state time in the other attack role */
    unsigned char head_on;          /* chance in 255 of flying at the target instead of banking to it */
    unsigned char pad1B;
} AiPilotSpec;

/* The weapon record of a surface actor (0x24 bytes): ai_surface_specs holds
   them, reached by Actor.weapon of a surface actor. The weapon type, the
   limits a target must lie inside and two times. */
typedef struct {
    int kind;               /* 0-1 gun, 2-4 missile, 5 and up lofted missile */
    int f4, f8;
    int yaw_max;            /* largest bearing to the target */
    int pitch_min;          /* elevation band of the target */
    int pitch_max;
    int range;
    int burst;              /* gun: frames of each period it fires; else the reload time with no target */
    int period;             /* gun: period less one; else the reload time after a shot */
} AiSurfaceSpec;

/* A node of the maneuver table (mnv_nodes, 0x1C bytes), reached by
   Actor.mnv_seq and Actor.mnv_node: a maneuver (kind 0) that mnv_run_op
   runs, a sequence of nodes (kind 1) or a pick among nodes by the frame
   counter's low byte (kind 2). */
typedef union {
    struct {
        unsigned char kind;
        unsigned char op;           /* which mnv_ step runs it */
        unsigned short speed_scale; /* into Actor.speed_scale_fx */
        unsigned short delay;       /* frames, plus a random part up to delay_rand */
        unsigned short delay_rand;
        int arg[5];
    } m;
    struct {
        unsigned char kind;
        unsigned char n;
        unsigned char child[13];
        unsigned char thr[13];      /* kind 2: thresholds of the children */
    } s;
} MnvNode;

/* An entry of the mission's event table (evt_table, 12 bytes), run by
   evt_run: an action with up to two arguments, or a group of events. */
typedef union {
    struct {
        unsigned char group;        /* 0 an action */
        unsigned char kind;
        short pad2;
        int a, b;
    } act;
    struct {
        unsigned char group;        /* not 0 */
        unsigned char n;
        unsigned char evt[10];
    } grp;
} EvtEntry;

/* The flight record of a player aircraft (0x34 bytes; plr_ac_specs, by the
   aircraft index in word 2 of the player actor): hit points, the rates and
   limits of the three control axes, the top-speed loss and the
   acceleration. */
typedef struct {
    int hp;
    int roll_band;          /* ? low 4 bits pick how roll_ret is scaled by height */
    int roll_ret;           /* step back to 0 of the roll input */
    int roll_max;
    int pitch_ret;          /* step back to 0 of the pitch input */
    int pitch_acc;          /* ? */
    int pitch_max;
    int yaw_step;
    int yaw_max;
    int spd_loss;           /* ? taken from 0x200 to scale the top speed */
    int accel;              /* scales plr_accel_tab */
    int f2C;
    int hud_kind;           /* ? passed to hud_init */
} PlrAcSpec;

typedef struct {
    u8  b0;
    u8  b1;
    s16 h2;
    s16 h4;
    s16 h6;
    int w8;
    int wC;
    int w10;
} FltPoint;


typedef struct {
    int w[4];
} Quad;

typedef struct { int r, g, b; u16 a; } ClutRGB;

typedef struct { int w[9]; } Copy24;

typedef struct { int w[4]; } Copy16;

typedef struct {
    int w[4];
} Tmp599;

/* A menu line (menu_line_recs, 0x24 bytes each), stepped and drawn by
   menu_line_update: it slides over 16 frames from its start to its end
   points. */
typedef struct {
    u8 pad0[4];
    u8 layer;                   /* 0: ordering-table entry 0x7FF, 1: entry 2 */
    u8 r, g, b;                 /* colour / 16 */
    u16 x0, y0, x1, y1;         /* current end points */
    s16 step;                   /* frame of the slide, 1-16; 0 when still */
    s16 f12;
    s16 to_x0, to_y0, to_x1, to_y1;
    s16 from_x0, from_y0, from_x1, from_y1;
} MenuLine;


/* Model headers read by mdl_draw_ft (tag 0x5920: flat-coloured textured
   faces), mdl_draw_gt (0x5930: a colour a corner) and mdl_draw_lit (0x5940:
   lit by the GTE): the counts of triangles and quads, of vertices (under
   159) and, in the lit form, of normals, and the offsets from the header of
   the face records and of the normals. The vertices (SVECTOR, the fourth
   short 0) follow the header; in the lit form the normals (SVECTOR, length
   4096) follow the vertices; then the triangles' records and the quads'.
   The vertices are in units (4096 of a position's) in the far and middle
   models of the actors (0x5920) and in quarter units in the near ones
   (0x5930) and in the player's lit parts. nface is ntri + nquad (its low
   byte in MdlHead) in the flight's data; the drawing does not read it. */
typedef struct { u8 ntri, nquad; u16 tag; u8 nvert, nface; u16 faces; } MdlHead;
typedef struct { u8 ntri, nquad; u16 tag; u8 nvert, nnorm; u16 nface; u16 normals; u16 faces; } MdlHeadLit;

/* A model of the ground: a map cell's or a map object's (tag 0x5907;
   map_models, map_high_models). After the header come two lists of nvert
   vertices (SVECTOR, the fourth short 0): the far one, in units, and the
   near one, the same points in quarter units (four times the numbers, with
   the two more bits the far ones were rounded from). Then, at faces (always
   0x10 + nvert * 16 in the data), ntri MapFaceT and nquad MapFaceQ. A
   cell's model is about the cell's middle and may reach past its 2048
   units; up to 64 vertices, a map object's and the high pattern's under 32.
   level and height are heights in units for the collision
   (map_ground_height, map_tile_height), which the drawing does not read;
   nor does it read nface (ntri + nquad) and fC (? flags: 0 in a map
   object's, 0 or a few values in a cell's). */
typedef struct { s16 level, height; u8 ntri, nquad; u16 tag; u8 nvert, nface; u16 faces; int fC; } MapModel;

/* Face records of the model lists drawn by mdl_draw_*: idx holds the three
   or four vertex indices, one per byte (a quad's in the GPU's order:
   triangles 0 1 2 and 1 2 3; a face is seen from the side where 0 1 2 run
   clockwise). col is the packet's colour word(s): red, green and blue from
   the low byte up, 0x80 leaving the texture as it is, and the GPU's code in
   the top byte (0x24 and 0x2C a textured triangle and quad, 0x34 and 0x3C
   the shaded ones; none in the data is see-through). uv are the packet's
   texture words: u in the low byte and v in the next, and in the high half
   of the first the CLUT (its x / 16 in bits 0-5, its y from bit 6), of the
   second the texture page, of the others 0. The lit forms hold in nv the
   indices of the corners' normals, one per byte, where the others have col;
   their third texture word has bit 25 set, without which a lit quad is
   drawn untextured with nv as its colour word. */
typedef struct { u32 idx; int col; int uv[3]; } MdlFaceFT3;
typedef struct { u32 idx; int col; int uv[4]; } MdlFaceFT4;
typedef struct { u32 idx; int col[3]; int uv[3]; } MdlFaceGT3;
typedef struct { u32 idx; int col[4]; int uv[4]; } MdlFaceGT4;
typedef struct { u32 idx; int nv; int uv[3]; } MdlFaceLT3;
typedef struct { u32 idx; int nv; int uv[4]; } MdlFaceLT4;

/* Face record of the flat-shaded menu models (mmdl_draw_f3, mmdl_draw_f4):
   the vertex indices, one per byte, and the colour and GPU code word. */
typedef struct { u32 idx; int col; } MdlFaceF;

/* Face records of the ground's models (MapModel): idx, col and the texture
   words as in the records above (codes 0x24 and 0x2C). uv holds two sets of
   texture words: the first, and a second with the same CLUT and page for a
   half-size copy of the picture, which a far face with bit 30 of
   flags uses (map_draw_tris). flags:
   - bits 0-2: the level, 0 to 4: how many times a near face is cut up when
     its cell is nearest, once fewer for each cell of distance
     (map_draw_tris_near, map_draw_quads_near).
   - bits 4-7, 12-15, 20-23: a field an edge, shifted and read by
     map_subdiv_tri for which edges of a triangle to cut. The quads' records
     have them too; a quad is always cut in four.
   - the low byte, if not 0, also keeps a near face that faces away, to be
     cut; and a far quad with exactly 4 there is fanned in the fog
     (map_draw_quad_fan).
   - bit 30: the second set of texture words, far. The half-size copy is
     there so the far ground, read by the nearest texel, glitters less;
     where the nearest cells switch to the first set it is the visible
     texture "pop", about two cells from the aircraft. Measured on the USA
     disc: mission 2's mountains and mission 16's canyon have such faces
     (mission 16's water: 128x128 near at v 128..255, 64x64 far at v
     64..127 of texture page (448,0)); mission 12 has none, nor has
     mission 1's sea.
   - bits 28 and 29 are set in some triangles; the drawing does not read
     them. */
typedef struct { u32 idx; int col; int uv[2][3]; int flags; } MapFaceT;
typedef struct { u32 idx; int col; int uv[2][4]; int flags; } MapFaceQ;

/* One level of the face subdivision in map_subdiv_quad and map_subdiv_tri:
   the new points (edge midpoints, and the centre of a quad) and their packed
   texture coordinates. The next level's buffer follows. */
typedef struct { SVECTOR v[5]; u16 uv[6]; } SubQuad;
typedef struct { SVECTOR v[3]; u16 uv[4]; } SubTri;

/* The scratchpad (0x1F800000) while the 3D scene is drawn. The area below
   0x3B4 is laid out per pass: the map pass (map_draw_*) projects up to 64
   cell model vertices and subdivides near faces; the model pass (mdl_draw_*)
   projects up to 158 vertices with their depths as shorts; the object pass
   projects a few points at a time and reuses the subdivision fields. */
typedef struct {
    union {
        struct {
            int sxy[64];            /* 0x000 screen xy per vertex */
            int sub[9];             /* 0x100 screen xy of subdivision points */
            int sz[64];             /* 0x124 screen z per vertex */
            unsigned char *sub_last; /* 0x224 buffer of the last subdivision level */
            u32 *sub_ot;            /* 0x228 ordering table entry of the face */
            u32 sub_code;           /* 0x22C colour and code of the face */
            u32 sub_clut;           /* 0x230 */
            u32 sub_tpage;          /* 0x234 */
            SubQuad lv[4];          /* 0x238 subdivision level buffers */
            union {
                struct {
                    int x0, z0, x1, z1; /* 0x308 grid window */
                    int rows[23];   /* 0x318 cell mask per grid row */
                } box;
                int rot[8];         /* 0x308 sprite rotation matrix */
            } area;
            MATRIX cell_m;          /* 0x374 matrix with the cell's translation */
            MATRIX zero_m;          /* 0x394 matrix with no translation */
        } map;
        struct {
            int sxy[158];           /* 0x000 screen xy per vertex */
            short sz[158];          /* 0x278 screen z per vertex */
        } mdl;
        struct {
            int px[8];              /* 0x000 where the view's corner rays meet the two planes: x */
            int pz[8];              /* 0x020 and z (0x200: not met) */
            int ox[8];              /* 0x040 the five points of the visible area's outline: x */
            int oz[8];              /* 0x060 and z */
            int dx, dz;             /* 0x080 the outline edge being marked: its absolute deltas */
            int step_x, step_z;     /* 0x088 and steps (map_mark_line) */
        } find;                     /* map_find_rows, before the map pass; shares area and the matrices with it */
        struct {
            SVECTOR v[9];           /* 0x000 points to project */
            int sxy[9];             /* 0x048 */
            int sz[9];              /* 0x06C */
        } obj;
    } s;
    union {
        int z;                      /* 0x3B4 GTE depth or normal clip result */
        u32 *face;                  /* 0x3B4 face record for map_draw_quad_fan */
    } otz;
    u32 *ot;                        /* 0x3B8 */
    int dist;                       /* 0x3BC */
    int cx;                         /* 0x3C0 camera grid position */
    int cz;                         /* 0x3C4 */
    u32 clip_r;                     /* 0x3C8 vertices right of the screen */
    u32 clip_l;                     /* 0x3CC left */
    u32 clip_b;                     /* 0x3D0 below */
    union {
        u32 mask;                   /* 0x3D4 vertices above the screen */
        int *pos;                   /* 0x3D4 camera position (object pass) */
    } top;
    short sv[4];                    /* 0x3D8 */
    union {
        struct {
            int v[3];               /* 0x3E0 rotated cell offset */
            int pad;
            int dx, dz;             /* 0x3F0 cell offset from the camera */
            int col, row;           /* 0x3F8 cell in the map */
        } c;
        int m[8];                   /* 0x3E0 camera matrix */
    } view;
} Scratch3F24;

#define FLT_SCRATCH ((Scratch3F24 *)SCRATCHPAD(0))
/* A member of the scene scratchpad w points to, as a plain object (MEMBER_VAL). */
#define FLT_AT(w, m) MEMBER_VAL(w, Scratch3F24, m)

typedef struct {
    int v[4];
} Four;

typedef struct { int v[3]; } Three;


/* A replay record (24 bytes), read by demo_replay_load_frame: w0's low four
   bits are the kind. The first record of a frame is the player: w0 its
   flags, a/b/c its pitch/yaw/roll, x/y/z its position; its d & 0x3F is the
   frame's record count, and (d >> 8) & 3 the demo's view in sys_mode 5
   (demo_replay_view). */
typedef struct { int w0; int x, y, z; short a, b, c, d; } Rec24;

/* A map object (map_objs, 0x48 bytes each), set up by map_obj_init and
   flt_init_map_objs. */
typedef struct {
    int flags;                  /* 0x100 in use, 0x400 drawn, low byte the parent actor's slot;
                                   0x1000000 raised by the earth's curve, 0x10000000 turned by rot_* (map_draw_objs) */
    int x, y, z;
    int f10;
    int model;                  /* index in map_models */
    int cell_x, cell_z;         /* map cell of the position */
    int half_x, half_z;         /* half-extents of its box */
    int y_max, y_min;           /* its box's span in y */
    short rot_x, rot_y, rot_z;
    short pad36;
    V16 ofs;                    /* offset from the parent actor, when placed on one */
} MapObj;


typedef struct { u32 w[10]; } PrimWords;

/* A text state (0x4C bytes, one of font_states per display slot, DispSlot.rec):
   the cursor, the colour and the font with its glyph cell and texture
   origins copied out of its FontEntry. The first 0x4C bytes of the scratchpad
   hold the one in use; scratch_save_buf points at the record it came from. */
typedef struct {
    int x, y;               /* cursor */
    int home_x, home_y;     /* ? the cursor at the start of each frame */
    int color;              /* 0 to 7 */
    FontEntry *src;         /* 0x14 the font_table entry */
    int font_no;
    int clut;
    int cell_h;             /* 0x20 */
    int glyph_set;          /* 0x24 the set's texture page */
    int row_w;
    int u, v;               /* 0x2C the set's origin in its page */
    int cell_w;             /* 0x34 */
    int alt_glyph_set;      /* 0x38 the same four of the entry's second set */
    int alt_row_w;
    int alt_u, alt_v;
    int wide_w;             /* 0x48 */
} FontState;

/* The text state in use, at the start of the scratchpad. */
#define FONT_CUR ((FontState *)SCRATCHPAD(0))
/* A member of it as a plain object (SCRATCHPAD_VAL). */
#define FONT_VAL(m) SCRATCHPAD_VAL(FontState, m)
/* A member of the text state p points to, as a plain object (MEMBER_VAL). */
#define FONT_AT(p, m) MEMBER_VAL(p, FontState, m)

/* One text layer of a display slot (DispSlot.mode holds an array per draw
   buffer, indexed by the font's page): its sprites are chained on ot[0]
   behind the drawing-mode packet. */
typedef struct {
    int used;       /* set once a sprite is added this frame */
    DR_MODE dm;
    u32 ot[2];
    u32 *first;     /* the first sprite added this frame */
} FontTextList;

/* A display slot (0x6A8 bytes, eight at disp_slots; disp_init_slots): a
   screen area with its own drawing environments, ordering tables and text
   state, drawn by disp_slot_draw when flag 2 is set. Slots 4 and 5 are the
   debug windows. */
typedef struct {
    int id, flags;
    int order;          /* its index in dbg_win_list, -1 when not listed */
    int depth;          /* length of its ordering tables */
    int x, y, w, h;
    int r, g, b;
    int bg;             /* the drawing environments' isbg, r0, g0, b0 word */
    void (*fn)();
    intptr_t draw_fn;
    int f38;
    FontState *rec;
    DRAWENV env[2];
    DR_ENV drenv[2];
    u32 *ot[2];
    FontTextList *mode[2];
    TILE tile[2];
    POLY_FT4 ft[2];
    POLY_FT4 digit[2][11];
    u32 ot1[2];
    DRAWENV env2[2];
    DR_ENV drenv2[2];
} DispSlot;
/* The display slot at disp_cur_slot, as menu code reaches its ordering tables. */
typedef DispSlot Disp8008;

typedef struct {
    int flags;
    int x;
    int y;
    int off_x;
    int off_y;
    int accel_x;
    int accel_y;
    short arrive_time;
    short leave_time;
} DemoText;

typedef struct { char *f0; char *f4; } DK2;


typedef struct {
    int kind;
    int x, y;
    int fC, f10;
    int vel_x, vel_y;
    unsigned short start_time, end_time;
    char str[0x18];
} Item38;

typedef struct {
    int x, y, f8, fC, f10, f14;
    int x2, y2, f20, f24, f28;
    int x3, y3, f34, f38, f3C;
} MisRow;

typedef struct { unsigned short f0; unsigned char f2, f3; unsigned short start_frame; short f6; } Hdr;

typedef struct { int w[4]; } LBlk16;

typedef struct { short s[9]; } Mat;

typedef struct {
    short idx;
    short val;
    int w;
} RecSortie;

typedef struct {
    u32 flags;
    int pad0[3];
    int f10;
} SA;

typedef struct {
    int pad0[4];
    int v[3];
    int pad1[6];
    int pos_x;
    int pos_y;
    int pos_z;
} SB;

typedef struct {
    int f0, f4, f8, fC;
} SC;

/* A gun round (wpn_bullets holds 64), drawn as a line by obj_draw_lines. */
typedef struct {
    /* 0x00 */ u32 flags;       /* 0x100 in use */
    /* 0x04 */ int x, y, z;     /* world position */
    /* 0x10 */ int f10;
    /* 0x14 */ int vel_x, vel_y, vel_z; /* added to the position each step */
    /* 0x20 */ int f20;
    /* 0x24 */ int tail_x, tail_y, tail_z;  /* the line's other end, from the position */
    /* 0x30 */ int f30;
    /* 0x34 */ int age;         /* steps flown */
    /* 0x38 */ int life;        /* steps it flies */
    /* 0x3C */ int hit_steps;   /* ? steps during which it can hit an object */
    /* 0x40 */ LINE_F2 prims[2];    /* one per draw buffer */
} Bullet;

typedef struct { int w[4]; } Chunk16;

typedef struct {
    unsigned char flags;
    unsigned char index;
    unsigned char pad;
    unsigned char type;
    unsigned short a;
    unsigned short b;
    unsigned short c;
    unsigned short d;
} BriefModel;

typedef struct {
    int v[4];
    short rot[3];
    short pad1;
    short t[3];
    short pad2;
    int m[8];
} BriefModelWork;


/* A missile (wpn_missiles, 16 of 0x60 bytes each), set up by
   wpn_spawn_missile and flown by plr_update_shots: position, attitude,
   turn rate, speed and velocity laid out as the start of Motion, then the
   rest. */
typedef struct {
    VECTOR pos;
    Angles rot;             /* 0x10 */
    Angles rot_rate;        /* 0x20 */
    int speed;              /* 0x30 */
    VECTOR vel;             /* 0x34 */
    Actor *owner;           /* 0x44 its missiles_out counts this one */
    int flags;              /* 0x48 0x100 in use; the owner's side bits and slot */
    int damage;             /* 0x4C taken from the hit actor's hp (low 7 bits) */
    short age;              /* 0x50 frames flown */
    short life;             /* 0x52 frames it flies */
    int target;             /* 0x54 obj_table index, negative for none */
    int max_speed;          /* 0x58 */
    short guide_from;       /* 0x5C age from which it homes */
    short guide_until;      /* 0x5E age at which it stops homing */
} Missile;

/* A menu panel, one of the 0x24-byte records at menu_boxes: stepped and
   drawn by menu_box_step. States 1 and 5 move the box from the start
   rectangle (sx..sh) to the target one (tx..th) over 16 frames, 2 opens it,
   3 and 4 close it, 9 leaves it alone; 0 is at rest. Bit 2 of flags draws
   it with menu_box_draw_frame, else with menu_box_draw_crosshair, whose
   lines span the screen when kind is 1. */
typedef struct {
    u16 flags;              /* 0x00 bit 2: framed; bits 0-1: ordering-table entry */
    s16 kind;               /* 0x02 */
    u8 r, g, b;             /* 0x04 colour */
    u8 state;               /* 0x07 */
    s16 x, y;               /* 0x08 centre */
    s16 w, h;               /* 0x0C size */
    s16 timer;              /* 0x10 */
    s16 f12;
    s16 tx, ty, tw, th;     /* 0x14 target rectangle */
    s16 sx, sy, sw, sh;     /* 0x1C start rectangle */
} MenuBox;


typedef V16 Rec4;

/* A debris piece (fx_debris, 0xA8 bytes each), spawned by fx_spawn_debris
   and moved by fx_debris_update; from 0x30 on, the triangle it is drawn as
   (obj_draw_all) and a dot at its first corner. */
typedef struct FxDebris {
    u32 flags;
    int life;                   /* ? counts down by rate; the piece ends at 0 */
    int rate;
    int f0C;
    int x, y, z, f1C;
    int vx, vy, vz;
    u16 f2C, f2E;
    SVECTOR v[2][3];            /* 0x30 the triangle's corners, then the same four times larger */
    s16 angle1;                 /* 0x60 */
    s16 angle2;
    s16 f64, f66;
    POLY_F3 tri[2];             /* 0x68 per frame buffer */
    TILE_1 dot[2];              /* 0x90 per frame buffer */
} FxDebris;

typedef struct {
    short x;
    short y;
    short z;
    short dx;
    short dy;
    short dz;
    short duration;
    short orbit_angle;
} BriefPathKey;

typedef struct {
    short x, y;
    u16 num;
    u16 icon;
    u16 flags;
    u16 type;
} HudMarker;

/* A sprite effect (fx_sprites, smoke and the like), spawned by
   fx_spawn_smoke and its siblings, stepped by fx_sprite_update and drawn by
   obj_draw_sprites: v holds the quad's corner offsets, far and near. */
typedef struct {
    /* 0x00 */ int flags;       /* 0x100 in use, 0x400 drawn; low bits the kind: 1 smoke, 2 explosion,
                                   3 the shadow; 0x10000000 faces the screen (obj_draw_sprites) */
    /* 0x04 */ int x, y, z;     /* world position */
    /* 0x10 */ int grow;        /* added to radius each step */
    /* 0x14 */ int age;
    /* 0x18 */ int lifetime;
    /* 0x1C */ int age_step;
    /* 0x20 */ int code_rgb;
    /* 0x24 */ int fade;
    /* 0x28 */ int fade_step;
    /* 0x2C */ int frame_count;
    /* 0x30 */ int mode;
    /* 0x34 */ volatile int radius;
    /* 0x38 */ POLY_FT4 prims[2];   /* one per draw buffer */
    /* 0x88 */ SVECTOR v[8];
    /* 0xC8 */ int *frames;     /* four texture words per frame */
} FxSprite;

typedef struct {
    unsigned char flag;
    unsigned char cell;
    unsigned short x;
    unsigned short y;
    unsigned short z;
} BriefSprite;

typedef struct {
    u32 id;
    u32 flags;
    u32 unk8;    
    u32 unkC;
    int x;
    int y;
    int w;
    int h;
} DbgWin;


typedef struct {
    int d;
    short x, y;
    unsigned char kind, type, zc, ang;
} RadarBlip;

/* A map point (x, z) that hud_draw_radar turns into radar screen
   coordinates in place (pt, pt4). */
typedef struct { int x, y; } RadarPt;

/* Target list of hud_update_targets, at hud_target_nodes (doubly linked). */
typedef struct HudTargetNode {
    struct HudTargetNode *prev;
    struct HudTargetNode *next;
    int key;
    int idx;
    short sx, sy;
} HudTargetNode;

typedef struct { int w[5]; } HudTargetProj;
typedef struct { int w[7]; } HudWarnMsgs;


/* A gun flash of the cockpit view (plr_muzzle_flash holds two, 0xCC bytes
   each; plr_muzzle_flash_init): an animated screen quad per frame buffer. */
typedef struct {
    int flags;                  /* 0x100 shown */
    int pad04[4];
    int t;                      /* animation time, the frame in its high part */
    int t_end;                  /* 0 for no end */
    int t_step;
    int pad20[3];
    int n;                      /* frames */
    int pad30[2];
    POLY_FT4 prim[2];           /* per frame buffer */
    int pad88[16];
    int *uv;                    /* its row of plr_muzzle_flash_tbl: four texture words per frame */
} MuzzleFlash;

/* A rain streak (sky_rain, 0x9C bytes each): three lines, each from where
   its point was last frame to where it is now, relative to the camera. */
typedef struct {
    int vis[3];                 /* per line: 0 when the point wrapped round this frame */
    SVECTOR v[6];               /* per line: the point now, then last frame */
    LINE_F2 l[2][3];            /* per frame buffer */
} RainDrop;

/* Three stars (sky_stars, 100 bytes each) drawn as dots. */
typedef struct {
    int mask;                   /* twinkle: skipped when the frame count plus its index has none of these bits */
    SVECTOR v[3];
    TILE_1 t[2][3];             /* per frame buffer */
} SkyStar;

/* Six words pad_read initialises to zero and does not read; named by shape,
   its purpose is unknown. */
typedef struct { int w[6]; } Words6;


typedef struct {
    int page_count;
    int caption_count;
} BriefHead;

/* One word of the record stream at debrief_log_end. */
typedef struct {
    unsigned int x : 8;
    unsigned int z : 8;
    unsigned int last : 1;
    unsigned int kill : 1;
    int h : 9;
    unsigned int t : 5;
} DebriefLogEntry;

/* mnv_pick_by_frame's threshold table: n thresholds thr and the results
   res picked by them. */
typedef struct { unsigned char a, n, res[13], thr[1]; } MnvFramePick;

typedef struct { unsigned char r, g, b, cd; } Rgb4;


typedef struct { char pad[USA_FRG(0x12F8, 0x1838)]; int n; } N12F8; /* France and Germany: at 0x1838 */

typedef struct { u8 b0, b1; char pad2[0x38 - 2]; short x, y, z; } Rec40;

typedef struct {
    u8 mask;
    u8 pad1;
    u8 type;
    u8 pad3;
    u16 x;
    u16 pad6;
    u16 y;
    u16 padA;
} Blip;

/* An object's model set (obj_model_lods, indexed by an actor's lod_slot),
   filled by flt_init_objects: three models in the loaded model data and the
   squared distances, in units, inside which the nearer two are drawn (20000,
   3000 and 1000 squared; the first is not read). The far and the middle one
   are of tag 0x5920, in units; the near one of tag 0x5930, in quarter units,
   placed at four times its offset (obj_draw_all). */
typedef struct {
    int flags;                  /* 7; bit 1 the middle model is used, bit 2 the near one */
    unsigned char *lod_far;
    unsigned char *lod_mid;
    unsigned char *lod_near;    /* drawn shaded (mdl_draw_gt) */
    int dist2_far;
    int dist2_mid;
    int dist2_near;
} ModelLods;


typedef struct { int f[12]; } Obj803C;

typedef struct { int w[7]; } Blk28;

typedef struct { unsigned char r, g, b; } Rgb3;

/* A frame buffer's display record (sys_draw_ctxs, one per buffer): its display
   environment and a 0x4000-byte buffer disp_init allocates for it. */
typedef struct {
    DISPENV disp;
    void *buf;
} DispBuf;

/* The runway's rectangle on the map (land_rect): plr_land copies it from the
   mission's data and tests the touchdown against it. */
typedef struct { int x0, z0, x1, z1; } LandRect;

/* A point marked on the briefing map (0x40 bytes; the count and the records
   are in the block brief_data points to): which difficulty levels show it,
   its side, where its label goes, two texts and its place on the map. */
typedef struct {
    unsigned char levels;       /* bit per difficulty level that shows it */
    char side;                  /* 'T' target, 'E' enemy, 'G' guard, 'H' hold fire, 'F' friend; 0x55 not listed */
    unsigned char label_pos;    /* which corner of the point its label takes, 0 to 3 */
    unsigned char f3;
    char name[0x10];
    unsigned char f14;          /* ? 0x5A the ace, whose texts are filled in; 0x2D */
    char pad15[0x17];
    char value[8];
    unsigned char rank[4];      /* ? by difficulty level: 1 veteran, 2 ace, 3 top gun */
    short x, y, z;
    short pad3E;
} BriefPoint;

/* The block brief_data points to, as sup_init reads it. */
typedef struct { char pad[USA_FRG(0xC28, 0x1208)]; int wC28; } Blk7EFC_C28; /* France and Germany: at 0x1208 */

/* A wingman order of the support screen: Blk7EFC_C28's count of them follow
   its count word, at brief_data + 0xC2C (France and Germany 0x120C, where
   the record has no caption). */
typedef struct {
    short f0;
    short text;                   /* index into sup_order_texts */
#ifndef REGION_FRA_GER
    char caption[0x20];           /* Japan loads its glyphs (sup_load_captions) */
#endif
    unsigned char wingman_ac[2][2]; /* [ac_set != 0][sup_wingman]: the wingman's aircraft, through menu_ac_types */
} SupOrder;

/* Texture corners of one quad, in primitive layout (clut and tpage beside
   the first two corners). */
typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad2;
    u8 u3, v3;
    u16 pad3;
} UvQuad;

typedef struct { int p[4]; } PosCopy4;

/* A record of hud_banner_letters (hud_banner_draw): flags 0x10 = active, low nibble = kind
   of animation; `kind` indexes the BannerGlyph table hud_banner_glyphs. */
typedef struct { unsigned char flags, kind; short delay, life, age; unsigned short x, y; } BannerLetter;

/* One string of a banner cue (hud_banner_seqs, indexed by cue): a cue plays
   `count` entries from its own on. */
typedef struct {
    unsigned char text;         /* 16-byte string in hud_banner_strings */
    unsigned char count;        /* entries the cue starting here plays; 0 in the ones that follow */
    unsigned char kind;         /* animation, as hud_banner_add_text takes it */
    unsigned char prio;         /* a cue replaces a running one of lower priority */
    short x, y;
} BannerSeq;

/* Texture rectangle of a BannerLetter, 8 bytes each at hud_banner_glyphs. */
typedef struct { unsigned char u, v; unsigned short w, h, pad; } BannerGlyph;

/* One frame's half of the gauge packets (hud_gauge_prims, 0x3C0 apart),
   drawn by hud_draw_gauges. */
typedef struct {
    LINE_F3 l0, l1;
    LINE_F4 l2;
    LINE_F2 l3;
    SPRT s[26];
    POLY_G4 g;
    SPRT t[14];
    DR_TPAGE tp[3];
    char pad3B8[8];
} HudGaugePrims;


typedef struct { V16 v[4]; } V16x4;

typedef struct { V16 v[2]; } V16x2;

typedef struct { int n[6]; } Cnt6;

/* Scratchpad as brief_trail_draw uses it: projected screen points and depths
   of the two 64-point trails. */
typedef struct {
    DVECTOR xy[2][0x40];
    short z[2][0x40];
} BriefTrailScratch;

/* A drawing-offset (0xE5) packet in a slot the size of a DR_AREA. */
typedef struct { u32 tag; u32 code[2]; } RadarEnv2;

/* One frame's half of the radar packets (hud_radar_prims), drawn by
   hud_draw_radar; the radar has three ranges (its mode argument). */
typedef struct {
    SPRT frame[3][3];           /* per range */
    LINE_F3 fov[3];             /* per range */
    LINE_F4 arc[3][2];          /* per range */
    LINE_F3 box[2];
    TILE bg;
    DR_AREA area[2];            /* the full screen, then the radar square */
    RadarEnv2 ofs[2];
    DR_TPAGE tpage[4];
    TILE noise[0x23];           /* jammed: hud_data f7C clear and f88 set */
    SPRT blip[0x20];            /* blip kinds 1 and 2 */
    TILE dot[0x20];             /* blip kind 4 */
    TILE msl[0x10];             /* blip kind 8: wpn_missiles */
    SPRT mark[0x20];            /* blip kind 16 */
    LINE_F2 la;                 /* flt_phase 0x100 */
    LINE_F2 lb;                 /* hud_data f4 bit 8 */
    LINE_F3 lc;                 /* hud_data f4 bit 8 */
} RadarPrims;

typedef struct { short x, y; } XY16;

typedef struct { unsigned char c[30]; } Order30;

typedef struct { short v[4]; } Short4;

/* The menus' camera: the distance cam_orbit keeps and two moves, c[0] of
   the eye and c[1] of the point looked at. */
typedef struct { int f0; int dist; CamMove c[2]; } CamSet;

typedef struct { short s[96]; } S96;


typedef struct { DVECTOR xy[9][17]; short z[9][17]; } BriefMapScratch;

/* The tapes of the main HUD (hud_prims): the scale strip, five rows of
   scale numbers, the readout digits, frame lines and marks, and the drawing
   areas (the full screen, then three clip windows set per frame). The tapes
   differ in digits per row and readout length only. */
typedef struct {
    SPRT strip;
    SPRT num[5][3];
    SPRT digit[5];
    LINE_F3 frame[2];
    LINE_F2 mark[2];
    DR_AREA area;
    DR_AREA clip[3];
} HudAltTape;

typedef struct {
    SPRT strip;
    SPRT num[5][4];
    SPRT digit[4];
    LINE_F3 frame[2];
    LINE_F2 mark[2];
    DR_AREA area;
    DR_AREA clip[3];
} HudSpdTape;

typedef struct {
    SPRT strip;
    SPRT num[5][3];
    SPRT digit[3];
    LINE_F3 frame[2];
    LINE_F2 mark[2];
    DR_AREA area;
    DR_AREA clip[3];
} HudHdgTape;

/* One frame's half of the main HUD packets (hud_prims), drawn by
   hud_draw_main and hud_draw_alerts. */
typedef struct {
    HudAltTape alt;             /* altitude (alt_readout): 3-digit rows, 5-digit readout, vertical strip */
    HudSpdTape spd;             /* speed (speed_readout): 4-digit rows, 4-digit readout, vertical strip */
    HudHdgTape hdg;             /* heading: 3-digit rows, horizontal strip */
    SPRT ladder_num[14];        /* ? */
    LINE_F2 ladder_flat[2];     /* the ladder's flat rungs (0 and +-90 degrees), as a pair of lines; the other rungs are in ladder */
    LINE_F3 ladder[28];         /* ? linked in pairs */
    DR_AREA area;
    DR_AREA clip;
    LINE_F2 sight_wing[2];      /* the sight's two wing lines, left and right of the centre */
    LINE_F4 fAA4[16];
    DR_TPAGE alert_tpage[3];    /* before, between and after the alert rows */
    TILE alert_bg[10];          /* alert flag bits 0..9 */
    SPRT alert[10];             /* alert flag bits 0..9 */
    SPRT tape_label[4];         /* the tapes' label sprites: an altitude and a speed label, twice (hud_flags bit 29 picks the pair) */
    TILE fE34[10];
    POLY_FT4 fED4[2];
    POLY_F3 fF24[2];
    SPRT warn[7];               /* alert flag bits 13..19 */
} HudPrims;

/* One frame's half of the gunsight packets (hud_gunsight_prims), drawn by
   hud_draw_gunsight and hud_draw_range_bar. */
typedef struct {
    SPRT ring;                  /* lead ring, when a target is selected */
    SPRT ring_fill[4];          /* range segments inside the ring */
    SPRT lead;                  /* lead mark without a target */
    TILE bar[5];                /* range bar */
    LINE_F3 bar_line;           /* target range on the bar (hud_flags 0x1000) */
    POLY_F3 bar_arrow;          /* target range on the bar, otherwise */
    SPRT far_dot;               /* out of range (hud_flags 0x2000) */
    SPRT far_mark;              /* out of range, otherwise */
    SPRT label[3];              /* out of range, in range, flt_phase 0x100 */
} HudGunsightPrims;

/* One frame's half of the map display packets (hud_map_prims), drawn by
   hud_draw_map. */
typedef struct {
    POLY_FT4 map;               /* the map texture */
    LINE_F4 north;              /* ? rotated with the map */
    LINE_F3 frame[2];           /* fixed square around the map */
    LINE_F3 edge[2];            /* map edge, rotated */
    LINE_F3 bound[2];           /* area boundary, rotated */
    SPRT plr;                   /* the player at the centre */
    SPRT blip[0x22];            /* hud_map_blip_count entries */
    POLY_F3 tgt_arrow;          /* towards the nearest enemy, when far */
    TILE bg;
    DR_AREA area[2];            /* the full screen, then the map square */
    DR_TPAGE tpage[2];
} HudMapPrims;

/* Scratchpad points of hud_draw_map (at 0x1F800200), rotated with the map
   as one run of XY16 points: the map corners, the north mark, the area
   boundary, then hud_map_blip_count blips; the enemy arrow follows the 34
   blip slots. */
typedef struct {
    XY16 edge[4];
    XY16 north[4];
    XY16 bound[4];
    XY16 blip[0x22];
    XY16 arrow[3];
} HudMapScr;

/* One frame's half of the target display packets (hud_marker_prims): the
   target markers, their icons, labels and range, the seeker, the target
   arrow, the ring pointer and the lock-on marks. */
typedef struct {
    SPRT seeker[2];             /* hud_draw_seeker: with arg5, without */
    SPRT marker[14];            /* one per hud_markers record */
    SPRT icon[14];
    SPRT label[14];             /* type label */
    SPRT range[4];              /* the selected target's range digits */
    SPRT msg[4];                /* texts below the sight */
    POLY_F3 arrow[3];           /* hud_draw_target_arrow */
    char pad44C[0xC];
    LINE_F3 ring_ptr;           /* hud_draw_ring_pointer */
    LINE_F3 lock[2][8];         /* lock-on marks, two colour sets */
} HudMarkerPrims;

/* A mission placement record (flt_placements, 0x14 bytes each), applied to
   its actor by obj_init_placed; most fields go to the Actor field named
   alike. */
typedef struct {
    unsigned short parent;      /* placed relative to this actor when set */
    unsigned short f2;          /* selects Actor flags 0x4000/0x8000/0x8000000 */
    unsigned short s8E;
    unsigned short hp;
    unsigned char kind;         /* aircraft 0, 1, 4, 7; surface 2, 3, 5, 6, 8, 9 */
    unsigned char point;        /* flt_get_point index of the position */
    unsigned char fA;           /* flt_get_point index (aircraft) */
    unsigned char fB;
    unsigned char model;
    unsigned char fD;
    unsigned char weapon;
    unsigned char fF;
    unsigned char spec;
    unsigned char evt;
    unsigned char f12;
    unsigned char f13;
} Placement;

/* A map object placement (flt_map_obj_places, 12 bytes each), read by
   flt_init_map_objs. */
typedef struct {
    unsigned char flags;
    unsigned char kind;         /* index into the MapObjKind table flt_map_obj_kinds */
    unsigned char f2, f3;
    short x, y, z;
    short parent;               /* actor index, or 0 */
} MapObjPlace;

/* A sound effect (snd_table, 16 bytes each), read by snd_play. */
typedef struct {
    int addr;                   /* SPU address of the sample */
    int group;                  /* voices of one group of 16 and up replace each other */
    unsigned short note, sample_note;
    unsigned short adsr1, adsr2;
} SndEntry;

/* A model viewer file (viewer_load, read into viewer_buf): the number of
   entries, then the offset of each from the file's start: the image first,
   then the models. */
typedef struct {
    int count;
    int tim;
    int models[1];
} ViewerFile;

/* The stages of an actor's death (death_specs, 8 bytes each, picked by
   Actor.s9C; death_update runs them in turn). */
typedef struct {
    unsigned char blast;        /* first stage: the explosion (1 to 4) */
    unsigned char blast_size;   /* its size */
    unsigned char fall;         /* second stage: 1 falls, 2 tossed (death_toss) */
    unsigned char lod;          /* model slot to switch to, 0xFF none */
    unsigned char burn_fx;      /* last stage: death_burn's smoke and fire bits, 0 none */
    unsigned char burn_scale;   /* death_burn's scale */
    unsigned short burn_frames; /* how long it burns */
} DeathSpec;

/* A file table as filetab_read reads it from the disc: a word, the number
   of entries, then the entries (8 bytes each: the FileEnt word, then the
   file's sector offset, which filetab_read turns into a CdlLOC). */
typedef struct {
    int f0;
    int count;
    int ents[1][2];
} FileTabBlock;

/* A pack as loaded (sys_load_pack, sys_claim_heap_pack): its size, the number of
   sections, then each section's offset from the pack's start. */
typedef struct {
    int size;   /* ? sys_claim_heap_pack gives the heap back from its second section to here */
    int count;
    int offs[1];
} PackHdr;

/* A part that is a count and then that many offsets from its own start
   (sys_parts[5], one per map tile: the tile's 8x8 grid of cells). */
typedef struct {
    int count;
    int offs[1];
} OffsetList;

/* The replay's wingman model file (file 0x43, which sys_load_demo loads into
   sys_parts[1]): offsets from its start of the wingman's three models
   (demo_init_objects) and of its TIM (sys_load_demo). */
typedef struct {
    int f0;
    int f4;
    int lod_far;
    int lod_mid;
    int lod_near;
    int tim;
} WingmanFile;

/* A 4-byte block a single function copies whole. */
struct S4 { char b[4]; };

/* The mission's settings block (flt_mission_info, from the mission file). */
typedef struct {
    /* 0x00 */ int pad00[8];
    /* 0x20 */ int clock_min;       /* the clock at the start, in minutes */
    /* 0x24 */ int time_limit_sec;
    /* 0x28 */ int time_warn_sec;   /* ? seconds flown after which time_warn_mode applies; 0 never */
    /* 0x2C */ int pad2C;
    /* 0x30 */ int band_top;        /* ? hud_frame tests the player's word 10 against this pair */
    /* 0x34 */ int band_bottom;
    /* 0x38 */ int pad38[2];
    /* 0x40 */ u8 f40;
    /* 0x41 */ u8 time_warn_mode;
    /* 0x42 */ u8 wingman_count;
    /* 0x43 */ u8 wingman_first;    /* index in obj_table */
    /* 0x44 */ u8 ace_count;
    /* 0x45 */ u8 ace_first;
    /* 0x46 */ u8 goals_needed;     /* goal events that complete the mission */
    /* 0x47 */ u8 fails_needed;     /* fail events that fail it */
    /* 0x48 */ u8 radar_clear;
    /* 0x49 */ u8 attacker_max;
    /* 0x4A */ u8 attacker_cap[3];  /* at 10000, 20000 and 40000 */
} MissionInfo;

/* One draw buffer of the loading screen. */
typedef struct {
    /* 0x000 */ DRAWENV draw;
    /* 0x05C */ DISPENV disp;
    /* 0x070 */ SPRT sprites[16];
    /* 0x1B0 */ DR_MODE modes[2];
    /* 0x1C8 */ u_long ot[16];
    /* 0x208 */ TILE tiles[2];
} LoadScreen; /* 0x228 */

/* The scratchpad outside the 3D passes (Scratch3F24, MenuMdlScratch and the
   briefing's layouts overlay it while they run): the text state in use, the
   working vector, angles and matrices of the flight code, and the HUD's
   per-frame lists. */
typedef struct {
    FontState font;             /* 0x000 the text state in use (FONT_CUR) */
    char pad4C[0x34];
    VECTOR vec;                 /* 0x080 a position, or RotTrans's result */
    SVECTOR sv;                 /* 0x090 angles for RotMatrixYXZ, then the vector to rotate */
    MATRIX mat;                 /* 0x098 */
    MATRIX inv;                 /* 0x0B8 its transpose */
    long flag;                  /* 0x0D8 RotTrans's flag */
    int padDC;
    int prod[3][3];             /* 0x0E0 mat_mul's product */
    char pad104[0x7C];
    char text[0x80];            /* 0x180 ? characters of the string being laid out */
    union {
        HudTargetNode nodes[15]; /* 0x200 hud_target_nodes */
        RadarBlip blips[25];
        HudMapScr map;
        int w[75];
    } hud;
    HudMarker markers[14];      /* 0x32C hud_markers */
} GameScratch;

#define SCRATCH ((GameScratch *)SCRATCHPAD(0))
#define SCRATCH_VAL(m) SCRATCHPAD_VAL(GameScratch, m)
#define SCRATCH_PTR(m) SCRATCHPAD_PTR(GameScratch, m)

/* The scratchpad while a menu model is drawn (mmdl_draw_*): the projected
   vertices and their depths, over the text state, which mmdl_render_* save
   and restore around it. */
typedef struct {
    u32 sxy[159];               /* 0x000 screen xy per vertex */
    short sz[158];              /* 0x27C depth per vertex */
    int idx[4];                 /* 0x3B8 the face's vertex indices; the GTE's three depths while projecting (textured forms) */
    char pad3C8[0x10];
    u32 *ot;                    /* 0x3D8 the display slot's ordering table */
    char *prims;                /* 0x3DC the packet buffer */
    int otz;                    /* 0x3E0 the face's depth */
    int pad3E4;
    int far_z;                  /* 0x3E8 ? set to 30000 before each model */
    int sz3[3];                 /* 0x3EC the GTE's three depths while projecting (untextured forms) */
} MenuMdlScratch;

#define MMDL_SCRATCH ((MenuMdlScratch *)SCRATCHPAD(0))
#define MMDL_VAL(m) SCRATCHPAD_VAL(MenuMdlScratch, m)
#define MMDL_PTR(m) SCRATCHPAD_PTR(MenuMdlScratch, m)
/* A controller type's setup (pad_cfg_negcon, pad_cfg_joystick,
   pad_cfg_analog): the action of each key slot, the axis each of the four
   analog inputs drives (0xFF none) and, per input, its calibration
   (minimum, centre, maximum and a flag); the save record keeps the same
   three parts. */
typedef struct {
    u16 keys[0x20];
    u8 axes[4];
    u8 calib[4][4];
} PadCfg; /* 0x54 */

#endif /* DAT00_STRUCTS_H */
