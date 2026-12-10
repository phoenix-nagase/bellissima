#ifndef STRUCTS_H
#define STRUCTS_H

#include "types.h"

/* Structures recovered from the code that touches them.
 *
 * These live in a header rather than beside the function that first needed
 * them, so that signatures mentioning them can appear in include/functions.h
 * and the drafting context can resolve them.
 *
 * Field names and widths come from the offsets and instruction widths of the
 * accesses seen so far, so a struct here describes what the code does with the
 * storage, not a declaration anyone wrote.
 */

/* A CD loader request, three words: the file-table entry to read (word 0
   holds the length in words in bits 0-27 and the type in bits 28-30, word 1
   the CD position), the mode (0 reads the file to dest, 1 plays it as an XA
   stream on the channel its type gives) and, for mode 0, the destination
   address. cdld_start copies the one it starts to cdld_request; the CD
   queue (cdq_) keeps a list of up to 60. */
typedef struct {
    unsigned int *entry;
    int mode;
    int dest;
} CdldRequest;

/* A pair of 16-bit coordinates. */
typedef struct {
    short x;
    short y;
} Point16;

/* The graphics library's table of driver routines, at 0x801DCDC0. Its first
   word is the library's own RCS stamp for sys.c; the fifteen after it are the
   routines it dispatches through, several of which are already converted —
   the status read, the transfer request and the control write among them. A
   pointer to the table follows it immediately, which is how the library
   reaches it. */
typedef struct {
    const char *version;
    int (*call[15])();
} GpuDriver;

/* Written as a whole word but read a byte at a time. Its neighbours either
   side are words and it is four-byte aligned, so the storage is a word and the
   byte read takes its low end; a union is how both views are expressed. */
typedef union {
    int word;
    unsigned char byte;
} WordByte;

/* Types each program defined for itself, kept once here for all three. */

typedef struct {
    unsigned char b[4];
} B4;

typedef struct {
    unsigned int len : 28;
    unsigned int type : 3;
} FileEnt;

/* A conversion's flags, sign character, field width and precision. */
typedef struct {
    unsigned int minus : 1;
    unsigned int plus : 1;
    unsigned int alt : 1;
    unsigned int zero : 1;
    unsigned int hasprec : 1;
    unsigned int h : 1;
    unsigned int l : 1;
    unsigned int L : 1;
    char sign;
    int width;
    int prec;
} FmtSpec;

typedef struct { char data[21]; } SaveTitle;

/* A root counter's registers (16 bytes per counter): the count at 0, then
   the mode and the target. */
typedef struct {
    u8 pad00[4];
    s16 mode;
    u8 pad06[2];
    volatile s16 target;
    u8 pad0A[6];
} RCntRegs;

/* The shared record (0x360 bytes), saved once per memory card file:
   progress over all games, the GAME CONFIG options and the key
   configuration. save_sys_rec points at the copy in play, GameState.sys. */
typedef struct {
    unsigned char missions[0x24];   /* per mission: bit 0 reached, bit 1 cleared */
    int best_time[3][0x21];         /* per level and mission, 0 none */
    int play_time;                  /* 0x1B0 total */
    int best_rank;                  /* 0x1B4 */
    unsigned char bonus_ac[0x10];   /* 0x1B8 rank grid aircraft earned (rank_owned) */
    int kills;                      /* 0x1C8 total */
    int losses;                     /* 0x1CC aircraft lost */
    short ac_flown[0x18];           /* 0x1D0 per aircraft type: flights, -2 locked */
    unsigned char last_slot;        /* 0x200 slot last written */
    unsigned char unlocks;          /* 0x201 bits from the endings  ? */
    unsigned char f202;
    unsigned char f203;
    short scr_x;                    /* 0x204 screen offset */
    short scr_y;
    unsigned short se_volume;       /* 0x208 snd_se_volume */
    unsigned short cd_volume;       /* 0x20A snd_cd_volume */
    int flags;                      /* 0x20C GameState.flags */
    unsigned char opt_mono;         /* 0x210 STEREO / MONO */
    unsigned char f211;             /* ON / OFF: flags 0x200 */
    unsigned char f212;             /* ON / OFF: flags 0x100 */
    unsigned char opt_per_mission;  /* PER MISSION / ALL: flags 0x800 */
    unsigned char opt_units;        /* 0x214 METERS / FEET */
    unsigned char opt_hud_dir;      /* 0x215 NESW / DEGREES */
    unsigned char menu_slot;        /* 0x216 save_menu_slot */
    char pad217;
    int pad_mode;                   /* 0x218 pad_mode_flags */
    int pad_opts;                   /* 0x21C pad_opt_flags */
    unsigned short keys_digital[0x20];  /* 0x220 pad_cfg_digital */
    unsigned short keys_negcon[0x20];   /* 0x260 pad_cfg_negcon */
    unsigned char axes_negcon[4];      /* 0x2A0 pad_cfg_negcon.axes */
    unsigned char calib_negcon[16];    /* 0x2A4 four rows of four */
    unsigned short keys_joystick[0x20]; /* 0x2B4 pad_cfg_joystick */
    unsigned char axes_joystick[4];    /* 0x2F4 pad_cfg_joystick.axes */
    unsigned char calib_joystick[16];
    unsigned short keys_analog[0x20];   /* 0x308 pad_cfg_analog */
    unsigned char axes_analog[4];      /* 0x348 pad_cfg_analog.axes */
    unsigned char calib_analog[16];
    int sum;                        /* 0x35C sum of the bytes before it */
} SaveSys;

/* A game slot record (0x21C bytes), one per saved game: the campaign's
   progress, money and aircraft. save_slot_rec points at the copy in play,
   GameState.slot. */
typedef struct {
    unsigned char level;            /* difficulty, GameState.level */
    unsigned char ac_set;           /* GameState.ac_set */
    unsigned char stage;            /* GameState.stage */
    unsigned char branch;           /* msel_branch */
    int alt_route;                  /* GameState.alt_route */
    int money;                      /* 0x08 at most 9999990 */
    int points;                     /* 0x0C rank_from_points */
    unsigned char bonus_ac[0x10];   /* 0x10 rank grid aircraft earned (rank_owned) */
    unsigned char ac_owned[0x10];   /* 0x20 per line-up entry, 1 owned */
    unsigned char ac_seen[0x10];    /* 0x30 ? */
    unsigned char ac_uses[0x10];    /* 0x40 times chosen, 0xFF none */
    short last_ac;                  /* 0x50 line-up entry last chosen */
    short losses;                   /* 0x52 aircraft lost */
    int aces_down;                  /* 0x54 ? GameState.aces_down */
    short wingman;                  /* 0x58 sup_wingman */
    unsigned char wingman_down[2];  /* 0x5A stage each wingman was downed */
    unsigned char stage_mission[0x16];  /* 0x5C mission played per stage */
    unsigned char f72[0x16];
    unsigned char f88[0x16];
    unsigned char f9E[0x16];
    unsigned char stage_kills[0x16][0xC];   /* 0xB4 debrief_kills per stage */
    int play_time;                  /* 0x1BC 0 for an empty slot */
    int stage_time[0x16];           /* 0x1C0 mission time per stage */
    int sum;                        /* 0x218 sum of the bytes before it */
} SaveSlot;

/* The memory card file's first 0x200 bytes, the card's own header (save_init
   fills it). */
typedef struct {
    char magic[2];                  /* "SC" */
    char icon_flag;                 /* 0x13 three icon frames, 0x11 one */
    char blocks;                    /* 1 */
    char title[0x40];               /* Shift-JIS */
    char pad44[0x1C];
    char clut[0x20];                /* 0x60 icon palette */
    char icon[3][0x80];             /* 0x80 icon frames */
} SaveHead;

/* The memory card file, as written by save_write_file: a 0x200-byte card
   header ("SC", icon), the shared record, eight slots and a second copy of
   the shared record and of the slot last written. */
typedef struct {
    SaveHead head;
    SaveSys sys;                    /* 0x200 */
    SaveSlot slot[8];               /* 0x560 */
    SaveSys sys_bak;                /* 0x1640 */
    SaveSlot slot_bak;              /* 0x19A0 */
} SaveFile;

/* The game state game_state points to (0x80010000, below the program; kept
   across a reset while its 32-byte signature holds, sys_init_state_block):
   what the menus chose for the mission, the GAME CONFIG settings, the
   flight's results and debrief log, the shared and slot records in play and
   the memory card file image. Stores through it do not hold back loads of
   other globals, as stores through a plain pointer would. */
typedef struct {
    char sig[0x20];                 /* game_state_sig */
    int level;                      /* 0x20 difficulty, 0-2 */
    int ac_set;                     /* 0x24 aircraft line-up (menu_set_ac_types) */
    int stage;                      /* 0x28 campaign stage, 0-20 */
    int alt_route;                  /* 0x2C ? 1 for missions 0x15, 0x18, 0x1B, 0x1D */
    int mission;                    /* 0x30 mission number, 0-32 */
    int aircraft;                   /* 0x34 the player's aircraft type */
    int wingman;                    /* 0x38 sup_wingman, -1 none */
    int wingman_ac;                 /* 0x3C the wingman's aircraft, -1 none */
    int wingman_order;              /* 0x40 ? */
    int aces_down;                  /* 0x44 ? SaveSlot.aces_down */
    unsigned char units;            /* 0x48 SaveSys.opt_units */
    unsigned char hud_dir;          /* 0x49 SaveSys.opt_hud_dir */
    char pad4A[2];
    int flags;                      /* 0x4C options; 0x400 free mission */
    int end_time;                   /* 0x50 mission time (sys_frame_count) */
    int end_hp;                     /* 0x54 hp at the end, -1 lost */
    int events;                     /* 0x58 mission event bits */
    int ok;                         /* 0x5C ? 1 at the start, 0 when failed */
    int expert_ctrl;                /* 1 with bit 0 of pad_mode_flags */
    /* Looks misnamed: bit 0 is set by default, so 1 is the usual case, and
       then plr_update_matrices builds the matrices from whole angles (the
       novice behaviour); at 0 the attitude is a matrix turned each step by
       mat_rotate_local. Unverified: check against the key config's CONTROL
       TYPE. */
    unsigned char log[0x800];       /* 0x64 debrief_log */
    unsigned char killers[0x40];    /* 0x864 debrief_log_killers */
    int ending;                     /* 0x8A4 1-3, set by menu_init */
    int demo_count;                 /* 0x8A8 ? title idle timeouts (title_top_update) */
    int sys_merged;                 /* 0x8AC set by save_sys_merge */
    int rank;                       /* 0x8B0 */
    SaveSys sys;                    /* 0x8B4 */
    SaveSlot slot;                  /* 0xC14 */
    SaveFile file;                  /* 0xE30 */
} GameState;

/* The boot module's own records. */

#include <psyq/libgpu.h>

/* The TIM file itself, which the SDK header does not declare: these two
   names are this project's, so they are here and not in psyq/libgpu.h. A
   block is its length in bytes, the frame-buffer rectangle and the data;
   the file is the id 0x10, the flags (pixel mode in bits 0-2, bit 3 set when
   a palette block comes first), then the blocks. Words of the file: u32,
   which a host's u_long may not be. */
typedef struct {
    u32 len;
    RECT rect;
    u32 data[1];
} TimBlock;

typedef struct {
    u32 id;
    u32 flags;
    TimBlock clut;              /* the pixel block follows it, len bytes on */
} TimHead;

/* A drawing and a display environment: the boot module allocates two, so
   that one can be drawn into while the other is displayed. */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} GpuBuffer;

/* The title, per buffer: three sprites each with a texture-page packet (USA
   links only the first pair), two sprites each with a texture-page packet,
   two full-screen tiles, then six more sprites each with a texture-page
   packet. */
typedef struct {
    SPRT sprt[3];
    DR_TPAGE mode[3];
    SPRT b[2];
    DR_TPAGE c[2];
    TILE d[2];
    SPRT fade[6];
    DR_TPAGE fmode[6];
} Title;

#endif /* STRUCTS_H */
