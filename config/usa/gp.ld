/* Small-data anchor and the variables reached through it.
 *
 * crt0 loads $gp with this value, and the assembler needs it to turn a
 * gp-relative reference into an offset. See docs/executable.md for how the
 * region was recovered.
 */
_gp = 0x801DEBF4;

/* The variables reached through it are defined by the split data itself, now
 * that splat is given the $gp value (gp_value in main.yaml). */
