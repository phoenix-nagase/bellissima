/* deepseek/deepseek-v4.1-flash, round 2 of 8: 2 word(s) differ */
#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

unsigned int code_800A353C[57] __attribute__((section(".text"))) = {
    0x84880000, 0x84890002, 0x848A0004, 0x848B0006,
    0x848C0008, 0x848D000A, 0x48420000, 0x48431000,
    0x48462000, 0x48C80000, 0x48C91000, 0x48CA2000,
    0x488D5800, 0x488B4800, 0x488C5000, 0x00000000,
    0x4A000001, 0x480FC800, 0x4818D000, 0x4819D800,
    0x48CB0000, 0x48CC1000, 0x48CD2000, 0x00000000,
    0x4A000001, 0x488B0000, 0x488C0800, 0x488D1000,
    0x4808C800, 0x4809D000, 0x480AD800, 0x48C20000,
    0x48C31000, 0x48C62000, 0x03E03821, 0x0C028D20,
    0x00000000, 0xA4A80000, 0xA4A90002, 0xA4AA0004,
    0x48080000, 0x48090800, 0x480A1000, 0x0C028D20,
    0x00000000, 0xA4A80006, 0xA4A90008, 0xA4AA000A,
    0x01E04021, 0x03004821, 0x0C028D20, 0x03205021,
    0x00E0F821, 0xA4A8000C, 0xA4A9000E, 0x03E00008,
    0xA4AA0010
};

extern void MatrixNormal(short *, short *) __attribute__((alias("code_800A353C")));
