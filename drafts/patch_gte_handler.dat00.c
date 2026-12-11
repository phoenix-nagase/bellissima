#define PASTE(a, b) a##b
#define ENTRY PASTE(__as, m__)

ENTRY(
    ".text\n"
    ".set noreorder\n"
    ".globl patch_gte_handler\n"
    "patch_gte_handler:\n"
    "addiu $k0, $zero, 0x100\n"
    "lw $k0, 0x8($k0)\n"
    "nop\n"
    "lw $k0, 0x0($k0)\n"
    "nop\n"
    "addi $k0, $k0, 0x8\n"
    "sw $at, 0x4($k0)\n"
    "sw $v0, 0x8($k0)\n"
    "sw $v1, 0xC($k0)\n"
    "sw $ra, 0x7C($k0)\n"
    "mfc0 $v0, $13\n"
);
