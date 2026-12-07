#ifndef DAT00_VARIABLES_H
#define DAT00_VARIABLES_H

/* Globals of the game program (ACE2.DAT entry 0). The declarations that more
   than one unit reads are in a header per subsystem, beside this one; a unit
   includes the ones it uses, and declares what it alone uses itself. Nothing
   is read by every unit, so this header declares nothing: it includes every
   subsystem header, for a file that wants them all (a tool's probe or a new
   unit before its includes are sorted out). No unit includes it, nor does
   commons.c (see there). See docs/dat00.md, "Declarations". */

#include "dat00/ai.h"
#include "dat00/cam.h"
#include "dat00/dbg.h"
#include "dat00/debrief.h"
#include "dat00/demo.h"
#include "dat00/disp.h"
#include "dat00/flt.h"
#include "dat00/font.h"
#include "dat00/hud.h"
#include "dat00/map.h"
#include "dat00/menu.h"
#include "dat00/msel.h"
#include "dat00/obj.h"
#include "dat00/opt.h"
#include "dat00/pad.h"
#include "dat00/plr.h"
#include "dat00/prim.h"
#include "dat00/save.h"
#include "dat00/snd.h"
#include "dat00/sys.h"
#include "dat00/tgt.h"
#include "dat00/title.h"

#endif /* DAT00_VARIABLES_H */
