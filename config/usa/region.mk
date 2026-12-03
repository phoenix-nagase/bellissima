# Per-release settings for the Makefile, Ace Combat 2 (USA), SLUS-00404.
# The boot file's name, its entry point and the region string of the PS-X EXE
# headers (tools/psxexe.py), and the entry points of the two programs in
# ACE2.DAT. Load addresses and the stack are the same in every release.
VERSION     := SLUS_004.04
ENTRY       := 0x801CB614
REGION_TAG  := SLUS
dat00_ENTRY := 0x8001BF2C
dat01_ENTRY := 0x80160CC4
