# Per-release settings for the Makefile, Ace Combat 2 (Japan) (Rev 1),
# SLPS-00830. See config/usa/region.mk. The first Japanese release has the
# same boot file name; tools/extract.py --region jpn1 tells them apart.
VERSION     := SLPS_008.30
ENTRY       := 0x801CCBC0
REGION_TAG  := SLPS
dat00_ENTRY := 0x8001CB50
dat01_ENTRY := 0x80160CC4
