#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* Sets the common sound attributes (the SDK's SpuSetCommonAttr): writes the
   master, CD and external volumes and the CD and external reverb and mix bits
   that attr->mask selects (all of them when the mask is zero) to the SPU
   registers. Volume modes 1 to 7 become the sweep bits 0x8000 to 0xE000 with
   the level clamped to 0..0x7F. */
void SpuSetCommonAttr(Dev2A0 *d) {
    SpuCommonAttr *attr = (SpuCommonAttr *) d;
    short volL;
    short volR;
    int mode;
    unsigned int mask;
    int all;
    unsigned short cnt;

    volL = 0;
    volR = 0;
    mask = attr->mask;
    all = mask == 0;
    if (all || (mask & 1)) {
        if (all || (mask & 4)) {
            switch (attr->mvolmode.left) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
                volL = attr->mvol.left;
                mode = 0;
                break;
            default:
                volL = attr->mvol.left;
                mode = 0;
                break;
            }
        } else {
            volL = attr->mvol.left;
            mode = 0;
        }
        if (mode != 0) {
            if (attr->mvol.left > 0x7F) {
                volL = 0x7F;
            } else if (attr->mvol.left < 0) {
                volL = 0;
            } else {
                volL = attr->mvol.left;
            }
        }
        D_801826E0[0xC0] = (volL & 0x7FFF) | mode;
    }
    if (all || (mask & 2)) {
        if (all || (mask & 8)) {
            switch (attr->mvolmode.right) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
                volR = attr->mvol.right;
                mode = 0;
                break;
            default:
                volR = attr->mvol.right;
                mode = 0;
                break;
            }
        } else {
            volR = attr->mvol.right;
            mode = 0;
        }
        if (mode != 0) {
            if (attr->mvol.right > 0x7F) {
                volR = 0x7F;
            } else if (attr->mvol.right < 0) {
                volR = 0;
            } else {
                volR = attr->mvol.right;
            }
        }
        D_801826E0[0xC1] = (volR & 0x7FFF) | mode;
    }
    if (all || (mask & 0x40)) {
        D_801826E0[0xD8] = attr->cd.volume.left;
    }
    if (all || (mask & 0x80)) {
        D_801826E0[0xD9] = attr->cd.volume.right;
    }
    if (all || (mask & 0x400)) {
        D_801826E0[0xDA] = attr->ext.volume.left;
    }
    if (all || (mask & 0x800)) {
        D_801826E0[0xDB] = attr->ext.volume.right;
    }
    if (all || (mask & 0x100)) {
        if (attr->cd.reverb == 0) {
            cnt = D_801826E0[0xD5];
            cnt &= ~4;
            D_801826E0[0xD5] = cnt;
        } else {
            cnt = D_801826E0[0xD5];
            cnt |= 4;
            D_801826E0[0xD5] = cnt;
        }
    }
    if (all || (mask & 0x200)) {
        if (attr->cd.mix == 0) {
            cnt = D_801826E0[0xD5];
            cnt &= ~1;
            D_801826E0[0xD5] = cnt;
        } else {
            cnt = D_801826E0[0xD5];
            cnt |= 1;
            D_801826E0[0xD5] = cnt;
        }
    }
    if (all || (mask & 0x1000)) {
        if (attr->ext.reverb == 0) {
            cnt = D_801826E0[0xD5];
            cnt &= ~8;
            D_801826E0[0xD5] = cnt;
        } else {
            cnt = D_801826E0[0xD5];
            cnt |= 8;
            D_801826E0[0xD5] = cnt;
        }
    }
    if (all || (mask & 0x2000)) {
        if (attr->ext.mix == 0) {
            cnt = D_801826E0[0xD5];
            cnt &= ~2;
            D_801826E0[0xD5] = cnt;
        } else {
            cnt = D_801826E0[0xD5];
            cnt |= 2;
            D_801826E0[0xD5] = cnt;
        }
    }
}
