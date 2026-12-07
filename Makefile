# Matching decompilation of Ace Combat 2 (PlayStation)
#
# Bring your own disc dump:  make setup DISC=/path/to/"Ace Combat 2 (USA).bin"
# Then:                      make            # build and verify
#
# Release to build: usa (the default) or another with a config/<region>/
# (docs/regions.md). Its boot file name, entry points and header region string
# are in config/<region>/region.mk.
REGION      ?= usa
include config/$(REGION)/region.mk
LOAD_ADDR   := 0x801C8000
SP_ADDR     := 0x801FFFF0
# The release as a macro for #if in C: REGION_USA, REGION_EUR, ... The C
# written for USA is the default branch, so tools that compile a candidate
# without it get the USA code.
REGION_DEF  := -DREGION_$(shell echo $(REGION) | tr a-z A-Z)

PYTHON      := ./.venv/bin/python
CROSS       := mipsel-linux-gnu-
TOOLCHAIN   := tools/toolchain/gcc-2.7.2-psx
CPP         := $(TOOLCHAIN)/cpp
CC1         := $(TOOLCHAIN)/cc1
# The maspsx checkout, unmodified at the commit tools/get_toolchain.sh pins.
# tools/trycc.py and the tools built on it read the same variable from the
# environment, so MASPSX_DIR=... points the build and the tools at another copy.
MASPSX_DIR  ?= tools/maspsx
MASPSX      := $(PYTHON) $(MASPSX_DIR)/maspsx.py

# Namco shipped AC2 built by Psy-Q; ASPSX 2.34 matches the Dec 1996 libraries.
ASPSX_VER   := 2.34
# Small-data threshold. The module uses $gp-relative addressing, so the
# original build used a non-zero value; see docs/executable.md.
SDATA_G     ?= 0
# AC2 was assembled with li left for the assembler to expand: retail uses the
# addiu form, where maspsx's own expansion would emit ori.
# --use-comm-section keeps a common a common (`.comm`), so the linker resolves
# it to the variable's address in the split data or undefined_syms_auto; without
# it maspsx gives each unit a private copy in its own .sbss, which the link
# discards. Word alignment, as the split data defines these variables, keeps ld
# from warning that an 8-byte common wants 8. See docs/toolchain.md.
MASPSXFLAGS = --aspsx-version=$(ASPSX_VER) --dont-expand-li --use-comm-section \
              --max-comm-alignment=4 -G$(SDATA_G)
CC1FLAGS    = -quiet -O2 -G$(SDATA_G)
CPPFLAGS    := -lang-c -undef -D__GNUC__=2 -Iinclude -Ibuild/$(REGION) $(REGION_DEF)
# A syntax-only pass with the host compiler before the period one. cc1 2.7.2
# segfaults on an undeclared variable, a call with no prototype in scope or a
# conflicting declaration, naming a line but not the cause; clang names it.
# Set SYNTAX_CHECK= to skip. (Not LINT: make predefines that as `lint`.)
SYNTAX_CHECK = clang --target=mipsel-unknown-none-elf -std=gnu89 -fsyntax-only \
               -Iinclude -Ibuild/$(REGION) -D__GNUC__=2 $(REGION_DEF) -Wno-everything \
               -Werror=implicit-function-declaration -Werror=implicit-int \
               -Werror=incompatible-pointer-types -Werror=int-conversion
AS          := $(CROSS)as
LD          := $(CROSS)ld
OBJCOPY     := $(CROSS)objcopy

# -no-pad-sections keeps gas from rounding section sizes, which would shift
# everything after the first object and break the byte match.
# gas is always at -G0, as maspsx intends: maspsx alone decides which accesses
# are $gp-relative and writes them out as %gp_rel, by ASPSX's rule (small data
# defined or common in the same file; docs/toolchain.md). A non-zero -G here
# would let gas reach every small `.extern` through $gp, which ASPSX never did,
# and applied to the split data sections it reorganises them.
ASFLAGS      = -EL -march=r3000 -mabi=32 -I. -Iinclude -no-pad-sections -O0 -G0

CONFIG      := config/$(REGION)/main.yaml
LD_SCRIPT   := config/$(REGION)/main.ld
BUILD       := build/$(REGION)
TARGET      := disc/$(REGION)/main.text
ELF         := $(BUILD)/main.elf
IMAGE       := $(BUILD)/main.text
EXE         := $(BUILD)/$(VERSION)
UNDEF_LD    := $(BUILD)/undefined.ld
GP_LD       := config/$(REGION)/gp.ld

# Only top-level asm counts as a source; nonmatchings/ is pulled in by
# INCLUDE_ASM from the C files that replace it. The programs in ACE2.DAT have
# their own trees beside main/ and in src/<program>/, and their own links,
# below.
C_FILES     := $(shell find src -maxdepth 1 -name '*.c' 2>/dev/null | sort)
# Another release's split disassembles every function (tools/regionmap.py),
# which also writes out the data a C unit owns (its `.rodata`, `.data` or
# `.sdata` subsegment, as <unit>.<section>.s): the C supplies that.
OWNED_RODATA = $(foreach c,$(2),$(foreach s,rodata data sdata sbss bss,asm/$(REGION)/$(1)/data/$(basename $(notdir $(c))).$(s).s))
S_FILES     := $(filter-out $(call OWNED_RODATA,main,$(C_FILES)),\
               $(shell find asm/$(REGION)/main -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null | sort))
O_FILES     := $(addprefix $(BUILD)/,$(addsuffix .o,$(S_FILES) $(C_FILES)))

# A C object also depends on every project header and on the assembly its
# stubs include. Without this, editing a header or re-splitting leaves stale
# objects in place and the build reports a mismatch that is not real.
HEADERS     := $(shell find include -name '*.h' 2>/dev/null)
STUB_ASM    := $(shell find asm/$(REGION)/main -path '*/nonmatchings/*' -name '*.s' 2>/dev/null)
$(addprefix $(BUILD)/,$(addsuffix .o,$(C_FILES))): $(HEADERS) $(STUB_ASM)

# Binary objects a C file defines without their bytes in the source: the C
# includes assets/<name>.inc as the array's initialiser, and that list is
# written here from the image being matched, from the object's pinned address
# to the next one (tools/bininc.py).
ASSETS      := boot_image0 boot_image1
ASSET_INC   := $(ASSETS:%=$(BUILD)/assets/%.inc)
$(BUILD)/assets/%.inc: $(TARGET) config/$(REGION)/symbol_addrs.txt
	@mkdir -p $(dir $@)
	$(PYTHON) tools/bininc.py $(TARGET) $(LOAD_ADDR) config/$(REGION)/symbol_addrs.txt $* -o $@
$(BUILD)/src/boot.c.o: $(ASSET_INC)

.PHONY: all setup toolchain split build verify clean distclean diff progress
.DEFAULT_GOAL := all

# make 3.81 compares timestamps to the second: an object built in the second
# its source changed, or an image linked in the second an object did, looks
# up to date. Before a build that is verified, tools/stale.py removes the
# linked files and any such object, so the verdict is never a stale image's
# (the link runs every time, a few seconds). Not in a dry run (make -n),
# which must change nothing.
ifneq ($(filter all verify,$(or $(MAKECMDGOALS),all)),)
ifeq ($(findstring n,$(firstword -$(MAKEFLAGS))),)
STALE := $(shell $(PYTHON) tools/stale.py $(REGION))
endif
endif

all: verify

## setup: extract the files the build needs from your own disc dump
setup:
	@test -n "$(DISC)" || { echo "usage: make setup DISC=/path/to/disc.bin"; exit 1; }
	$(PYTHON) tools/extract.py "$(DISC)"

## toolchain: build the period compiler from source
toolchain:
	bash tools/get_toolchain.sh

## split: regenerate asm and the linker scripts from the target images
split: $(CONFIG)
	rm -rf asm/$(REGION)/main $(LD_SCRIPT)
	$(PYTHON) -m splat split $(CONFIG)
	@$(foreach p,$(PROGRAMS),echo "splitting $(p)" && \
	    rm -rf asm/$(REGION)/$(p) config/$(REGION)/$(p).ld && \
	    $(PYTHON) -m splat split config/$(REGION)/$(p).yaml >/dev/null &&) true
	@# Each object's .bss starts on a multiple of 8 in the original link; the
	@# generated script's SUBALIGN(4) cannot say so (docs/toolchain.md, "Linking").
	@# The cleared data ends on a multiple of 8 too (--end).
	$(PYTHON) tools/ldalign.py --align 8 --end $(LD_SCRIPT) $(foreach p,$(PROGRAMS),config/$(REGION)/$(p).ld)
	@# In dat00 each object's .sbss starts on a multiple of 8 too (docs/dat00.md,
	@# "Cleared data"); in the boot module and dat01 it does not. dat00's
	@# cleared data starts on one (--start); the boot module's and dat01's
	@# raw crt0 piece holds the padding before it.
	$(if $(filter dat00,$(PROGRAMS)),$(PYTHON) tools/ldalign.py --align 8 --section .sbss --start config/$(REGION)/dat00.ld)

# src/cd_loader.c and src/cd_queue.c are the two translation units that use
# $gp-relative addressing, so they alone were built with a non-zero small-data
# threshold. Not global: the
# threshold applied to the split data sections makes the assembler reorganise
# them.
$(BUILD)/src/cd_loader.c.o $(BUILD)/src/cd_queue.c.o: SDATA_G := 8
# Their twins in entry 1 of ACE2.DAT; its other units are -G0 (docs/dat01.md).
$(BUILD)/src/dat01/cd_loader.c.o $(BUILD)/src/dat01/cd_queue.c.o: SDATA_G := 8
# The game code of entry 0, all of it: every unit of dat00 but the ones named
# here, which are its SDK (-G0), from src/dat00/libapi.c on. Named this way round so that splitting a game
# unit needs no change here. See docs/dat00.md; tools/batch.py reads this line.
DAT00_G0 := libapi libc_printf libc_sprintf libgpu libcd_event libcd_sys libcd_bios libcd_iso9660 libcd_cdread libetc libspu libspu_common_attr libspu_voice
$(patsubst %.c,$(BUILD)/%.c.o,$(filter-out $(DAT00_G0:%=src/dat00/%.c),$(wildcard src/dat00/*.c))): SDATA_G := 8

# Each program's commons.c defines the commons in the original linker's order
# (FAKE(link); tools/docs/workflow.md, "Cleared data"): -fno-common makes cc1
# keep the section attribute of a definition without an initialiser, and
# -G8 sends its output through tools/ungpopt.py, which writes cc1's long
# `.section .bss,"aw",@progbits` as the short form gas expects.
COMMONS := $(wildcard src/commons.c src/*/commons.c)
$(COMMONS:%.c=$(BUILD)/%.c.o): SDATA_G := 8
$(COMMONS:%.c=$(BUILD)/%.c.o): CC1FLAGS += -fno-common

# Units whose C was assembled with the divide-by-zero check (bnez, break 7)
# after each divide: the ones holding the SDK's console formatter, and the CD/SPU
# units whose _spu_FsetRXXa divides, and dat00 libgpu.c for libgte ratan2. tools/trycc.py takes --expand-div for a
# candidate from one of them.
EXPAND_DIV := src/libc_printf.c src/libspu.c src/dat00/libc_printf.c src/dat00/libgpu.c src/dat00/libspu.c src/dat00/libspu_voice.c src/dat01/libc_printf.c src/dat01/libspu.c
$(EXPAND_DIV:%.c=$(BUILD)/%.c.o): MASPSXFLAGS += --expand-div

$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# C goes through the period toolchain: cpp -> cc1 -> maspsx -> gas.
# maspsx stands in for Sony's ASPSX: a nop after each branch cc1 left unfilled
# (modern gas would move an instruction in), its load-delay nops and its macro
# expansions; without it the output cannot match retail.
$(BUILD)/%.c.o: %.c
	@mkdir -p $(dir $@)
	@$(if $(SYNTAX_CHECK),$(SYNTAX_CHECK) $<)
	$(CPP) $(CPPFLAGS) $< $(BUILD)/$*.i
	@# The stubs name one release's assembly (asm/usa/... or asm/eur/...);
	@# another release includes its own split of the same function.
	@$(if $(filter-out usa,$(REGION)),sed -i.bak 's#"asm/[a-z0-9]*/#"asm/$(REGION)/#g' $(BUILD)/$*.i && rm -f $(BUILD)/$*.i.bak)
	$(CC1) $(CC1FLAGS) $(BUILD)/$*.i -o $(BUILD)/$*.s
	@# With a non-zero -G the compiler appends every function body to the end of
	@# its output, after the assembly stubs; put them back where they belong.
	@if [ "$(SDATA_G)" != 0 ]; then \
	    $(PYTHON) tools/ungpopt.py $(BUILD)/$*.s $(BUILD)/$*.s.tmp && \
	    mv $(BUILD)/$*.s.tmp $(BUILD)/$*.s; fi
	$(MASPSX) $(MASPSXFLAGS) < $(BUILD)/$*.s > $(BUILD)/$*.masm
	$(AS) $(ASFLAGS) -o $@ $(BUILD)/$*.masm

# Another release adds code_labels*.txt: USA names of labels inside functions
# at their addresses there (tools/regionmap.py).
$(UNDEF_LD): config/$(REGION)/undefined_funcs_auto.txt config/$(REGION)/undefined_syms_auto.txt \
             $(wildcard config/$(REGION)/code_labels.txt)
	@mkdir -p $(dir $@)
	cat $^ > $@

$(ELF): $(O_FILES) $(UNDEF_LD) $(GP_LD) $(LD_SCRIPT)
	$(LD) -EL --no-check-sections -T $(GP_LD) -T $(UNDEF_LD) -T $(LD_SCRIPT) \
	      -Map $(BUILD)/main.map -o $@ $(O_FILES)

# The cleared sections (.sbss, .bss) are not loaded, so the flat binary ends at
# the last initialised byte; the zeros that fill the image's last sector are
# written here, not taken from the target.
$(IMAGE): $(ELF)
	$(OBJCOPY) -O binary $< $@
	$(PYTHON) tools/padimage.py $@

$(EXE): $(IMAGE)
	$(PYTHON) tools/mkexe.py $< $@ --entry $(ENTRY) --addr $(LOAD_ADDR) \
	          --sp $(SP_ADDR) --region $(REGION_TAG)

# The two programs in ACE2.DAT, entries 0 and 1 (docs/disc.md). Each is a
# PS-X EXE of its own: its own split config, link and header. Their C is in
# src/dat00/ and src/dat01/, built as the boot module's is. They are built once `make setup` has extracted them, so an
# older extraction still builds the resident module on its own.
PROGRAMS    := $(foreach p,dat00 dat01,$(if $(wildcard disc/$(REGION)/$(p).text),$(p)))
dat00_ADDR  := 0x80018000
dat01_ADDR  := 0x80160000

define PROGRAM
$(1)_C := $$(shell find src/$(1) -name '*.c' 2>/dev/null | sort)
$(1)_O := $$(addprefix $(BUILD)/,$$(addsuffix .o,$$(filter-out $$(call OWNED_RODATA,$(1),$$($(1)_C)),\
              $$(shell find asm/$(REGION)/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null | sort)) \
              $$($(1)_C)))
$$(addprefix $(BUILD)/,$$(addsuffix .o,$$($(1)_C))): $(HEADERS) \
    $$(shell find asm/$(REGION)/$(1) -path '*/nonmatchings/*' -name '*.s' 2>/dev/null)

$(BUILD)/undefined.$(1).ld: config/$(REGION)/undefined_funcs_auto.$(1).txt config/$(REGION)/undefined_syms_auto.$(1).txt \
                           $(wildcard config/$(REGION)/code_labels.$(1).txt)
	@mkdir -p $$(dir $$@)
	cat $$^ > $$@

$(BUILD)/$(1).elf: $$($(1)_O) $(BUILD)/undefined.$(1).ld config/$(REGION)/$(1).ld
	$(LD) -EL --no-check-sections -T $(BUILD)/undefined.$(1).ld -T config/$(REGION)/$(1).ld \
	      -Map $(BUILD)/$(1).map -o $$@ $$($(1)_O)

$(BUILD)/$(1).text: $(BUILD)/$(1).elf
	$(OBJCOPY) -O binary $$< $$@
	$(PYTHON) tools/padimage.py $$@

$(BUILD)/$(1).exe: $(BUILD)/$(1).text
	$(PYTHON) tools/mkexe.py $$< $$@ --entry $$($(1)_ENTRY) --addr $$($(1)_ADDR) \
	          --sp $(SP_ADDR) --region $(REGION_TAG)
endef
$(foreach p,$(PROGRAMS),$(eval $(call PROGRAM,$(p))))
PROGRAM_EXES := $(foreach p,$(PROGRAMS),$(BUILD)/$(p).exe)

# Split output for a program is missing until `make split` has run since the
# program was extracted.
config/$(REGION)/dat%.ld config/$(REGION)/undefined_funcs_auto.dat%.txt config/$(REGION)/undefined_syms_auto.dat%.txt:
	@echo "$@ is missing: run make split" >&2; exit 1

build: $(EXE) $(PROGRAM_EXES)

## verify: confirm the rebuilt images are byte-identical to the retail ones
verify: $(EXE) $(PROGRAM_EXES)
	@$(PYTHON) tools/verify.py $(REGION)

## progress: report how much is real C rather than included assembly
progress:
	@$(PYTHON) tools/progress.py $(REGION)

## diff: show where the rebuilt image diverges
diff: $(IMAGE)
	@$(PYTHON) tools/verify.py $(REGION) --verbose

clean:
	rm -rf build

distclean: clean
	rm -rf asm disc config/*/main.ld config/*/dat??.ld config/*/undefined_*_auto*.txt
