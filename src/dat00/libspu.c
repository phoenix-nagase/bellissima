#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "sdk_variables.h"
#include "dat00/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
extern volatile unsigned short _spu_RQ[];

/* As in src/libspu.c. */
#define va_arg(ap, T) (ap += sizeof(T), *(T *)(ap - sizeof(T)))

/* libspu's .data, 0x800B6730-0x800B6F04. */
/* The library's "Ps" stamp: the first bytes of this object's data. */
unsigned int spu_ps_stamp[2] = { 0x0C117350, 0x0037C5DA };
int _spu_EVdma = 0;
int _spu_keystat = 0;
int _spu_trans_mode = 0;
int _spu_rev_flag = 0;
int _spu_rev_reserve_wa = 0;
int _spu_rev_offsetaddr = 0;
unsigned int _spu_rev_attr_mask = 0; /* no symbol: nothing refers to these bytes */
int _spu_rev_attr_mode = 0;
unsigned short _spu_rev_attr_depth_left = 0;
unsigned short _spu_rev_attr_depth_right = 0;
int _spu_rev_attr_delay = 0;
int _spu_rev_attr_feedback = 0;
volatile int _spu_RQvoice = 0;
volatile int _spu_RQmask = 0;
unsigned short _spu_voice_centerNote[536] = {
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
};
/* ALIAS: the last of the 24 voices' centre notes, where _SpuInit's loop starts */
PART_NAME(unsigned short, D_800B679A, _spu_voice_centerNote + 23);
int _spu_env = 0;
int _spu_isCalled = 0;
volatile unsigned short *_spu_RXX = (volatile unsigned short *)0x1F801C00;
volatile unsigned int *_spu_madr = (volatile unsigned int *)0x1F8010C0;
volatile unsigned int *_spu_bcr = (volatile unsigned int *)0x1F8010C4;
volatile unsigned int *_spu_chcr = (volatile unsigned int *)0x1F8010C8;
volatile unsigned int *_spu_sys_pcr = (volatile unsigned int *)0x1F8010F0;
volatile unsigned int *_spu_delay = (volatile unsigned int *)0x1F801014;
unsigned short _spu_tsa = 0;
int _spu_transMode = 0;
int _spu_addrMode = 0;
int _spu_mem_mode = 2;
int _spu_mem_mode_plus = 3;
int _spu_mem_mode_unit = 8;
int _spu_mem_mode_unitM = 7;
int _spu_inTransfer = 1;
volatile int spu_dma_callback = 0;
volatile int _spu_IRQCallback = 0;
char spu_init_blank_block[16] = {
    7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7,
};
int _spu_dma_mode = 0;
int _spu_transfer_startaddr = 0;
volatile int _spu_transfer_time = 0;
int _spu_AllocBlockNum = 0;
int _spu_AllocLastNum = 0;
int _spu_memList = 0;
int _spu_rev_startaddr = 0xFFFE;
/* The rest of the reverb tables after the first start address (_spu_rev_startaddr): nine more start addresses, ten work-area sizes, and ten parameter sets of 17 words. */
unsigned int spu_rev_tables[189] = {
    0xFB28, 0xFC18, 0xF6F8, 0xF204, 0xEA44, 0xE128, 0xCFF8, 0xCFF8,
    0xF880, 2, 0x4D8, 0x3D8, 0x908, 0xDFC, 0x15BC, 0x1ED8,
    0x3008, 0x3008, 0x780, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0x005B007D, 0x54B86D80, 0xBED0,
    0xBA800000, 0x53005800, 0x033304D6, 0x022703F0, 0x01EF0374, 0x01B50334, 0, 0,
    0, 0, 0x013601B4, 0x005C00B8, 0x80008000, 0, 0x00250033, 0x4FA870F0,
    0x4410BCE0, 0x9C00C0F0, 0x4EC05280, 0x031B03E4, 0x02AF03A4, 0x02660372, 0x025D031C, 0x018E025C,
    0x0135022F, 0x00B701D2, 0x00B5018F, 0x008000B4, 0x0026004C, 0x80008000, 0, 0x007F00B1,
    0x4FA870F0, 0x4510BCE0, 0xB4C0BEF0, 0x4EC05280, 0x076B0904, 0x065F0824, 0x061607A2, 0x05ED076C,
    0x042E05EC, 0x0305050F, 0x02B70462, 0x0265042F, 0x01B20264, 0x00800100, 0x80008000, 0,
    0x00A900E3, 0x4FA86F60, 0x4510BCE0, 0xA680BEF0, 0x52C05680, 0x0B580DFB, 0x0A3C0D09, 0x09730BD9,
    0x08DA0B59, 0x05E908D9, 0x04B007EC, 0x03D206EF, 0x031D05EA, 0x0238031C, 0x00AA0154, 0x80008000,
    0, 0x013901A5, 0x50006000, 0xB8004C00, 0xC000BC00, 0x5C006000, 0x11BB15BA, 0x10BD14C2,
    0x0DC111BC, 0x0DC311C0, 0x09C10DC0, 0x07C10BC4, 0x06CD0A00, 0x05C109C2, 0x041A05C0, 0x013A0274,
    0x80008000, 0, 0x0231033D, 0x50007E00, 0xB000B400, 0xB0004C00, 0x54006000, 0x1A311ED6,
    0x183B1D14, 0x16B21BC2, 0x15EF1A32, 0x105515EE, 0x0F2D1334, 0x0C5D11F6, 0x0AE11056, 0x07A20AE0,
    0x02320464, 0x80008000, 0, 0x00010001, 0x7FFF7FFF, 0, 0x81000000, 0,
    0x0FFF1FFF, 0x00051005, 0, 0x00051005, 0, 0, 0, 0,
    0x10021004, 0x00020004, 0x80008000, 0, 0x00010001, 0x7FFF7FFF, 0, 0,
    0, 0x0FFF1FFF, 0x00051005, 0, 0x00051005, 0, 0, 0,
    0, 0x10021004, 0x00020004, 0x80008000, 0, 0x00130017, 0x4FA870F0, 0x4510BCE0,
    0x8500BEF0, 0x54C05F80, 0x02AF0371, 0x01DF02E5, 0x01D702B0, 0x026A0358, 0x011E01D6, 0x00B1012D,
    0x0059011F, 0x00E301A0, 0x00400058, 0x00140028, 0x80008000,
}; /* no symbol: nothing refers to these bytes */

/* Resets the SPU voice state: optionally sets the 24 voice words to 0xC000, restarts SpuStart and clears the transfer state. */
void _SpuInit(int arg) {
    int i;
    unsigned short *p;
    ResetCallback();
    _spu_init(arg);
    if (arg == 0) {
        unsigned short c = 0xC000;
        for (i = 0x17, p = D_800B679A; i >= 0; i--, p--) {
            *p = c;
        }
    }
    SpuStart();
    _spu_rev_flag = 0;
    _spu_rev_reserve_wa = 0;
    _spu_rev_attr_mode = 0;
    _spu_rev_attr_depth_left = 0;
    _spu_rev_attr_depth_right = 0;
    _spu_rev_attr_delay = 0;
    _spu_rev_attr_feedback = 0;
    _spu_rev_offsetaddr = _spu_rev_startaddr;
    _spu_FsetRXX(0xD1, _spu_rev_startaddr, 0);
    _spu_AllocBlockNum = 0;
    _spu_AllocLastNum = 0;
    _spu_memList = 0;
    _spu_trans_mode = 0;
    _spu_transMode = 0;
    _spu_keystat = 0;
    _spu_RQmask = 0;
    _spu_RQvoice = 0;
    _spu_env = 0;
}

/* One-shot setup: hooks _spu_FiDMA and opens an event stored in _spu_EVdma. */
void SpuStart(void) {
    if (_spu_isCalled == 0) {
        _spu_isCalled = 1;
        EnterCriticalSection();
        _SpuDataCallback((int)_spu_FiDMA);
        _spu_EVdma = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(_spu_EVdma);
        ExitCriticalSection();
    }
}

/* Resets the SPU and the library's state; with mode 0 also clears the
   voices, the reverb work area and the volumes. */
int _spu_init(int arg0) {
    unsigned int wait;
    int i;
    volatile unsigned short *p;

    *_spu_sys_pcr |= 0xB0000;

    _spu_transMode = 0;
    _spu_addrMode = 0;
    _spu_tsa = 0;
    _spu_RXX[0xC0] = 0;
    _spu_RXX[0xC1] = 0;
    _spu_RXX[0xD5] = 0;
    _spu_FwaitFs();

    _spu_RXX[0xC0] = 0;
    _spu_RXX[0xC1] = 0;
    if ((_spu_RXX[0xD7] & 0x7FF) != 0) {
        wait = 0;
        do {
            wait++;
            if (wait >= 0xF01) {
                printf("SPU:T/O [%s]\n", "wait (reset)");
                break;
            }
        } while ((_spu_RXX[0xD7] & 0x7FF) != 0);
    }

    _spu_mem_mode = 2;
    _spu_mem_mode_plus = 3;
    _spu_mem_mode_unit = 8;
    _spu_mem_mode_unitM = 7;
    _spu_RXX[0xD6] = 4;
    _spu_RXX[0xC2] = 0;
    _spu_RXX[0xC3] = 0;
    _spu_RXX[0xC6] = 0xFFFF;
    _spu_RXX[0xC7] = 0xFFFF;
    _spu_RXX[0xCC] = 0;
    _spu_RXX[0xCD] = 0;

    for (i = 0; i < 10; i++)
        _spu_RQ[i] = 0;

    if (arg0 == 0) {
        _spu_tsa = 0x200;
        _spu_RXX[0xC8] = 0;
        _spu_RXX[0xC9] = 0;
        _spu_RXX[0xCA] = 0;
        _spu_RXX[0xCB] = 0;
        _spu_RXX[0xD8] = 0;
        _spu_RXX[0xD9] = 0;
        _spu_RXX[0xDA] = 0;
        _spu_RXX[0xDB] = 0;
        _spu_writeByIO((int)spu_init_blank_block, 0x10);

        p = _spu_RXX;
        for (i = 0; i < 0x18; i++) {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0x3FFF;
            p[3] = 0x200;
            p[4] = 0;
            p[5] = 0;
            p += 8;
        }

        _spu_RXX[0xC4] = 0xFFFF;
        _spu_RXX[0xC5] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_RXX[0xC6] = 0xFFFF;
        _spu_RXX[0xC7] = 0xFF;
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }

    _spu_inTransfer = 1;
    _spu_RXX[0xD5] = 0xC000;
    spu_dma_callback = 0;
    _spu_IRQCallback = 0;
    return 0;
}

int _spu_writeByIO(int src, int size)
{
    unsigned short *p;
    unsigned short status;
    unsigned short s3;
    unsigned short ctrl;
    int i;
    int s0;
    unsigned int j;

    status = _spu_RXX[0xD7];
    _spu_RXX[0xD3] = _spu_tsa;
    s3 = status & 0x7FF;
    p = (unsigned short *)src;
    _spu_FwaitFs();

    while (size != 0) {
        if ((unsigned)size < 0x41)
            s0 = size;
        else
            s0 = 0x40;

        for (i = 0; i < s0; i += 2)
            _spu_RXX[0xD4] = *p++;

        ctrl = _spu_RXX[0xD5];
        ctrl = (ctrl & 0xFFCF) | 0x10;
        _spu_RXX[0xD5] = ctrl;
        _spu_FwaitFs();

        j = 0;
        if (_spu_RXX[0xD7] & 0x400) {
            do {
                j++;
                if (j >= 0xF01) {
                    printf("SPU:T/O [%s]\n", "wait (wrdy H -> L)");
                    break;
                }
            } while (_spu_RXX[0xD7] & 0x400);
        }

        _spu_FwaitFs();
        size -= s0;
        _spu_FwaitFs();
    }

    ctrl = _spu_RXX[0xD5];
    j = 0;
    ctrl = ctrl & 0xFFCF;
    _spu_RXX[0xD5] = ctrl;

    if ((_spu_RXX[0xD7] & 0x7FF) != s3) {
        do {
            j++;
            if (j >= 0xF01) {
                printf("SPU:T/O [%s]\n", "wait (dmaf clear/W)");
                break;
            }
        } while ((_spu_RXX[0xD7] & 0x7FF) != s3);
    }
}

/* Sound-chip interrupt handler: waits for the status bits to clear, then calls the spu_dma_callback callback or DeliverEvent. */
void _spu_FiDMA(void) {
    unsigned n;
    volatile unsigned short *r;
    if (_spu_dma_mode == 0) {
        _spu_FwaitFs();
        _spu_FwaitFs();
        _spu_FwaitFs();
    }
    r = _spu_RXX;
    r[0xD5] &= 0xFFCF;
    n = 0;
    if (r[0xD5] & 0x30) {
        do {
            n++;
        } while (n < 0xF01 && (r[0xD5] & 0x30));
    }
    if (spu_dma_callback) {
        ((void (*)(void)) spu_dma_callback)();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

/* Programs the SPU registers and DMA 4 for a transfer from a to the SPU, with size c. */
void _spu_r_(int a, int b, int c) {
    _spu_RXX[0xD3] = b;
    _spu_FwaitFs();
    _spu_FwaitFs();
    _spu_RXX[0xD5] |= 0x30;
    _spu_FwaitFs();
    _spu_FwaitFs();
    _spu_FsetDelayR();
    *_spu_madr = a;
    *_spu_bcr = (c << 16) | 0x10;
    _spu_dma_mode = 1;
    *_spu_chcr = 0x1000200;
}

/* Psy-Q _spu_t: SPU transfer control. Mode 2 sets the transfer address,
   1 and 0 switch the SPU to DMA write or read once the address has latched,
   3 starts DMA channel 4 for (address, size); returns -2 on a timeout. */
int _spu_t(int mode, ...)
{
    char *ap;
    unsigned int i;
    unsigned short f;
    unsigned int v;
    int t;
    int chcr;

    ap = (char *)&mode + 4;
    switch (mode) {
    case 2:
        v = va_arg(ap, unsigned int);
        _spu_RXX[0xD3] = _spu_tsa = v >> _spu_mem_mode_plus;
        break;
    case 1:
        _spu_dma_mode = 0;
        i = 0;
        while (_spu_RXX[0xD3] != _spu_tsa) {
            if (++i > 0xF00)
                return -2;
        }
        f = _spu_RXX[0xD5];
        f &= ~0x30;
        f |= 0x20;
        _spu_RXX[0xD5] = f;
        break;
    case 0:
        _spu_dma_mode = 1;
        i = 0;
        while (_spu_RXX[0xD3] != _spu_tsa) {
            if (++i > 0xF00)
                return -2;
        }
        f = _spu_RXX[0xD5];
        f |= 0x30;
        _spu_RXX[0xD5] = f;
        break;
    case 3:
        f = _spu_dma_mode == 1 ? 0x30 : 0x20;
        i = 0;
        while ((_spu_RXX[0xD5] & 0x30) != f) {
            if (++i > 0xF00)
                return -2;
        }
        if (_spu_dma_mode == 1)
            _spu_FsetDelayR();
        else
            _spu_FsetDelayW();
        v = va_arg(ap, unsigned int);
        _spu_transfer_startaddr = v;
        v = va_arg(ap, unsigned int);
        t = v >> 6;
        t += (v & 0x3F) != 0;
        _spu_transfer_time = t;
        *_spu_madr = _spu_transfer_startaddr;
        *_spu_bcr = (_spu_transfer_time << 16) | 0x10;
        chcr = 0x1000201;
        if (_spu_dma_mode == 1)
            chcr = 0x1000200;
        *_spu_chcr = chcr;
        break;
    }
    return 0;
}

/* Passes (a, b) to _spu_t in mode 3 after setting the transfer address, or to _spu_writeByIO when _spu_transMode is set; returns b. */
int _spu_write(int a, int b) {
    if (_spu_transMode == 0) {
        _spu_t(2, _spu_tsa << _spu_mem_mode_plus);
        _spu_t(1);
        _spu_t(3, a, b);
    } else {
        _spu_writeByIO(a, b);
    }
    return b;
}

int _spu_read(int a, int b) {
    _spu_t(2, _spu_tsa << _spu_mem_mode_plus);
    _spu_t(0);
    _spu_t(3, a, b);
    return b;
}

/* Writes v to SPU register i; with shr set it is first shifted right by _spu_mem_mode_plus. */
void _spu_FsetRXX(int i, unsigned int v, int shr) {
    if (shr == 0) {
        _spu_RXX[i] = v;
    } else {
        _spu_RXX[i] = v >> _spu_mem_mode_plus;
    }
}

/* Rounds an SPU address up to the transfer unit when one is set and scales
   it to the register's units: flag -2 returns the rounded address, -1 the
   scaled value, and a register index stores the scaled value there. */
int _spu_FsetRXXa(int flag, unsigned int addr)
{
    unsigned int v;

    if (_spu_mem_mode != 0 && addr % _spu_mem_mode_unit != 0) {
        addr += _spu_mem_mode_unit;
        addr &= ~_spu_mem_mode_unitM;
    }
    v = addr >> _spu_mem_mode_plus;
    switch (flag) {
    case -1:
        return v & 0xFFFF;
    case -2:
        return addr;
    }
    _spu_RXX[flag] = v;
    return addr;
}

/* Reads SPU register i; unless shift is -1 the value is shifted left by _spu_mem_mode_plus. */
unsigned int _spu_FgetRXXa(int i, int shift) {
    unsigned short v = _spu_RXX[i];
    if (shift == -1) {
        return v;
    }
    return v << _spu_mem_mode_plus;
}

/* Selects the transfer mode bits (0x30000 or 0x50000) in the DMA control word. */
void _spu_FsetPCR(int flag) {
    *_spu_sys_pcr &= 0xFFF8FFFF;
    if (flag) {
        *_spu_sys_pcr |= 0x30000;
    } else {
        *_spu_sys_pcr |= 0x50000;
    }
}

void _spu_FsetDelayW(void) {
    *_spu_delay = (*_spu_delay & 0xF0FFFFFF) | 0x20000000;
}

void _spu_FsetDelayR(void) {
    *_spu_delay = (*_spu_delay & 0xF0FFFFFF) | 0x22000000;
}

/* Busy-wait loop. */
void _spu_FwaitFs(void) {
    volatile int i;
    volatile int v = 13;
    for (i = 0; i < 240; i++) {
        v = v * 3;
    }
}

void _SpuDataCallback(int value) {
    DMACallback(4, value);
}

/* libspu: _SpuInit(0), the cold start. */
void SpuInit(void) {
    _SpuInit(0);
}

/* Undoes SpuStart: clears the hook and closes the event. */
void SpuQuit(void) {
    if (_spu_isCalled == 1) {
        _spu_isCalled = 0;
        EnterCriticalSection();
        spu_dma_callback = 0;
        _spu_IRQCallback = 0;
        _SpuDataCallback(0);
        CloseEvent(_spu_EVdma);
        DisableEvent(_spu_EVdma);
        ExitCriticalSection();
    }
}

INCLUDE_ASM("asm/usa/dat00/nonmatchings/libspu", DisableEvent); /* HASM: hand-written assembly */

int SpuReadDecodedData(SpuDecodedData *ptr, int mode)
{
    int size;

    switch (mode) {
    case 5:
        mode = 0;
        size = 0x20;
        break;
    case 6:
        ptr = (SpuDecodedData *)((u8 *)ptr + 0x800);
        mode = 0x100;
        size = 0x20;
        break;
    default:
        mode = 0;
        size = 0x40;
        break;
    }
    _spu_r_((int)ptr, mode, size);
    { unsigned v = _spu_RXX[0xD7] & 0x800; return v != 0; }
}

/* Psy-Q SpuSetKey: keys the voices in voice_bit on (on_off 1) or off (0),
   directly or, in the deferred mode, through the request words. */
void SpuSetKey(int on_off, unsigned int voice_bit)
{
    unsigned short v_lo;
    unsigned short v_hi;

    voice_bit &= 0xFFFFFF;
    v_lo = voice_bit;
    v_hi = voice_bit >> 16;
    switch (on_off) {
    case 1:
        if (_spu_env & 1) {
            _spu_RQ[0] = v_lo;
            _spu_RQ[1] = v_hi;
            _spu_RQmask |= 1;
            _spu_RQvoice |= voice_bit;
            if (_spu_RQ[2] & v_lo)
                _spu_RQ[2] &= ~v_lo;
            if (_spu_RQ[3] & v_hi)
                _spu_RQ[3] &= ~v_hi;
        } else {
            _spu_RXX[0xC4] = v_lo;
            _spu_RXX[0xC5] = v_hi;
            _spu_keystat |= voice_bit;
        }
        break;
    case 0:
        if (_spu_env & 1) {
            _spu_RQ[2] = v_lo;
            _spu_RQ[3] = v_hi;
            _spu_RQmask |= 1;
            _spu_RQvoice &= ~voice_bit;
            if (_spu_RQ[0] & v_lo)
                _spu_RQ[0] &= ~v_lo;
            if (_spu_RQ[1] & v_hi)
                _spu_RQ[1] &= ~v_hi;
        } else {
            _spu_RXX[0xC6] = v_lo;
            _spu_RXX[0xC7] = v_hi;
            _spu_keystat &= ~voice_bit;
        }
        break;
    }
}

void SpuSetKeyOnWithAttr(SpuVoiceAttr *arg)
{
    void *p;

    p = arg;
    SpuSetVoiceAttr(p);
    SpuSetKey(1, *(int *)p);
}

/* libspu SpuWrite: clamps size to 0x7EFF0 and starts the transfer; _spu_inTransfer
   (in transfer) is cleared when no transfer callback (spu_dma_callback) is set. */
unsigned int SpuWrite(unsigned char *a, unsigned int size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_write((int)a, size);
    if (spu_dma_callback == 0) {
        _spu_inTransfer = 0;
    }
    return size;
}

/* Sets the SPU transfer start address; returns it shifted, or 0 when out of range. */
unsigned int SpuSetTransferStartAddr(unsigned int addr) {
    if (addr - 0x1010 > 0x7EFE8) {
        return 0;
    }
    _spu_tsa = _spu_FsetRXXa(-1, addr);
    return _spu_tsa << _spu_mem_mode_plus;
}

/* Returns 1 if a transfer is already flagged done; otherwise polls, waiting
   when arg is 1, and returns no value. */
int SpuIsTransferCompleted(int arg)
{
    int result;

    if (_spu_trans_mode == 1 || _spu_inTransfer == 1)
        return 1;

    result = TestEvent(_spu_EVdma);
    if (arg == 1) {
        while (result == 0)
            result = TestEvent(_spu_EVdma);
        _spu_inTransfer = 1;
    } else if (result == 1) {
        _spu_inTransfer = result;
    }
}
