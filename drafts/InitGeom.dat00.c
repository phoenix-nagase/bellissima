void InitGeom(void)
{
#define PASTE_(a, b) a##b
#define PASTE(a, b) PASTE_(a, b)
#define CODE PASTE(__as, m__)
    CODE __volatile__(
        ".set noreorder\n\t"
        ".set nomacro\n\t"
        "lui $at, %hi(gte_init_saved_ra)\n\t"
        "sw $ra, %lo(gte_init_saved_ra)($at)\n\t"
        "jal _patch_gte\n\t"
        "lui $ra, %hi(gte_init_saved_ra)\n\t"
        "lw $ra, %lo(gte_init_saved_ra)($ra)\n\t"
        "nop\n\t"
        "mfc0 $v0, $12\n\t"
        "lui $v1, 0x4000\n\t"
        "or $v0, $v0, $v1\n\t"
        "mtc0 $v0, $12\n\t"
        "nop\n\t"
        "addiu $t0, $zero, 0x155\n\t"
        "ctc2 $t0, $29\n\t"
        "nop\n\t"
        "addiu $t0, $zero, 0x100\n\t"
        "ctc2 $t0, $30\n\t"
        "nop\n\t"
        "addiu $t0, $zero, 0x3E8\n\t"
        "ctc2 $t0, $26\n\t"
        "nop\n\t"
        "addiu $t0, $zero, -0x1062\n\t"
        "ctc2 $t0, $27\n\t"
        "nop\n\t"
        "lui $t0, 0x140\n\t"
        "ctc2 $t0, $28\n\t"
        "nop\n\t"
        "ctc2 $zero, $24\n\t"
        "ctc2 $zero, $25\n\t"
        "nop\n\t"
    );
}
