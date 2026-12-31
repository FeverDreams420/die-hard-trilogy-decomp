# Die Hard Trilogy decomp build. Run inside WSL from the repo root:
#   make split     run splat (regenerates asm/ and build/<exe>.ld)
#   make           assemble, link and rebuild each EXE into build/
#   make check     compare each rebuilt EXE with disc/ (OK or the first differing offset)
#   make nonmatching  build each EXE with -DNON_MATCHING into build/nm/ (see docs/non-matching.md)
#   make clean     delete build outputs (keeps asm/, the Ghidra project and the linker scripts)
#
# Each EXE has a config/<exe>.yaml. Add each new EXE to EXES and give it a FILE_<exe> line.

EXES   := boot dh1 dh2 dh3
# disc file name for each EXE
FILE_boot := BOOT.EXE
FILE_dh1  := DH1.EXE
FILE_dh2  := DH2.EXE
FILE_dh3  := DH3.EXE

# pipefail, so a cc1 error in the middle of the C pipeline fails the build
SHELL       := /bin/bash
.SHELLFLAGS := -o pipefail -c
# and delete the half-written .o, or the next make thinks it's up to date
.DELETE_ON_ERROR:

# Output folder. `make nonmatching` builds a second tree in build/nm with
# NON_MATCHING defined, so the main build/ objects stay the matching ones.
BUILD   ?= build

CROSS   := mipsel-linux-gnu-
AS      := $(CROSS)as
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy
PYTHON  := .venv/bin/python

ASFLAGS := -EL -march=r3000 -mtune=r3000 -msoft-float -no-pad-sections -Iinclude -G0
LDFLAGS := -EL --no-check-sections -nostdlib

# C pipeline, mirroring the original toolchain:
#   cpp -> cc1 (GCC) -> maspsx (makes GNU as behave like Sony's ASPSX) -> as
# Settings from the Phase 4 bake-off (docs/compiler-notes.md): GCC 2.5.7 with -O2 -G8
# matches 20 of 22 test leaves. ASPSX is 2.34 for DH1, 2.21 for DH2, DH3 and LOADER.
# A file or EXE can override a setting with a target-specific variable, for example:
#   build/src/loader/%.c.o: ASPSX_VER := 2.21
# Ubuntu's cpp, not tools/gcc-*/cpp: the old 32-bit cpp can't open files on
# /mnt/c ("Value too large for defined data type", large WSL inode numbers).
CPP      := cpp
CC1      := tools/gcc-2.5.7-psx/cc1
GFLAG    := -G8
CPPFLAGS := -nostdinc -Iinclude -Iasm -undef -Dmips -D__mips__ -D__OPTIMIZE__ -Dpsx -D__psx__ \
	-D_MIPSEL -D_LANGUAGE_C -DLANGUAGE_C $(EXTRA_CPPFLAGS)
CFLAGS    = -quiet -O2 $(GFLAG) -w -fpeephole -ffunction-cse -fpcc-struct-return \
	-fcommon -msoft-float
# -O1 lets GNU as fill branch delay slots, which ASPSX did for compiled code
CASFLAGS := $(ASFLAGS) -O1
# Builtins: the game code expands strcpy of a constant string inline (DH2
# 0x80044844 copies "GROUP" with lw/lh, DH1 0x800204F0 a 7-byte string);
# the other files keep -fno-builtin until one of them shows the same.
BUILTIN  := -fno-builtin
PSYQ_C   := %/gun.c %/psyq.c %/psyq_cd.c %/psyq_gpu.c
$(patsubst %,$(BUILD)/%.o,$(filter-out $(PSYQ_C) $(foreach e,dh2 dh3,$(addprefix src/$(e)/,map.c movie.c engine/exe_load.c)), \
	$(shell find src/dh1 src/dh2 src/dh3 -name '*.c'))): BUILTIN :=
ASPSX_VER := 2.34
# DH2 and DH3 expand symbol+register loads and stores as lui/addiu/addu/op 0(at)
# (for example lhu in 0x80065328 of DH2), the ASPSX 2.21 form; DH1 has only the
# 2.34 form (lui/addu/op %lo(at)).
$(BUILD)/src/dh2/%.c.o $(BUILD)/src/dh3/%.c.o: ASPSX_VER := 2.21
# The PsyQ libraries (gun.c at the start of each game's code; psyq.c, psyq_cd.c
# and psyq_gpu.c from crt0's start to the end) were built by Sony with GCC 2.6.3 -O2; see "PsyQ library
# settings" in docs/compiler-notes.md. -G0 is a guess: the library code doesn't use $gp.
PSYQ_O   := $(addprefix $(BUILD)/src/,$(addsuffix .o,$(PSYQ_C)))
$(PSYQ_O): CC1 := tools/gcc-2.6.3-psx/cc1
$(PSYQ_O): GFLAG := -G0
# Symbol loads in the library code use the 2.34 form (lui/op %lo) in all three EXEs.
$(PSYQ_O): ASPSX_VER := 2.34
# Small data (tools/sdata.py): compiler constants ($LC) are hidden from maspsx
# (the original reaches them with lui pairs); named small variables defined in
# C stay visible, so maspsx gives them $gp access. EXEs with a .sdata
# subsegment in their yaml (SDATA_SPLIT) keep both in .sdata; the others still
# have one .rodata segment for all data, so both go there.
SDATA_SPLIT := dh1 dh2 dh3
SDATA_MODE   = $(if $(filter $(word 2,$(subst /, ,$<)),$(SDATA_SPLIT)),split,rodata)
# DH1 and DH2 reach compiler constants through $gp too (see tools/sdata.py).
SDATA_LC_GP := dh1 dh2
SDATA_LC     = $(if $(filter $(word 2,$(subst /, ,$<)),$(SDATA_LC_GP)),lc-gp)
SDATA_TO_RODATA = $(PYTHON) tools/sdata.py pre $(SDATA_MODE) $(SDATA_LC)
SDATA_POST      = $(PYTHON) tools/sdata.py post $(SDATA_MODE)
# GCC puts ".align 3" before each jump table. In the original EXEs the tables
# are only word aligned in absolute terms (jtbl_8007ACA0 at 0 mod 8 is followed
# directly by jtbl_8007ACB4 at 4 mod 8), and one big C file can't reproduce the
# section base of each original source file anyway, so tools/jtbl_align.py
# drops it and keeps GCC's ".align 2". Any padding the original has belongs to
# the INCLUDE_RODATA symbol before the table, except after a function's own
# initializer data: JTBL_PAD_<exe> lists <func>=<bytes> of padding before its table
# (<func>=<before>+<after> also pads after it).
JTBL_PAD_dh1 := dieTask=4 canHurtPlayer=4 playerTask=4 dropItem=4+4 liftTask=0+4/0 itemsTask=0+4/0 bossInitTask=4 helicopterTask=4 resultsTask=4 patrolTask=0+4 drawLiftGroup=4+4 startSpawnGroup=4 \
	levelNameTask=4 spawnGroup=4 walkInTask=4 initLamp=4 continueGame=4 sprintf=0
JTBL_PAD_dh2 := updateCardMenu=4 runRouteOp=0+4/0/0/0/0 FntPrint=0 sprintf=0
JTBL_PAD_dh3 := createEnemyCar=4
JTBL_ALIGN = $(PYTHON) tools/jtbl_align.py $(JTBL_PAD_$(word 2,$(subst /, ,$<)))
MASPSX   = $(PYTHON) tools/maspsx/maspsx.py --expand-div --aspsx-version=$(ASPSX_VER) $(GFLAG)

# Each EXE's objects: its top-level asm files (header, data, asm segments) and its
# C files. The per-function files in asm/<exe>/nonmatchings/ are pulled into
# the C files by INCLUDE_ASM, so they are dependencies, not objects.
# Code that was assembly in the original is a hasm segment in the yaml: splat
# writes it to asm/<exe>/<name>.s, and src/<exe>/<name>.c, if there is one, is
# the C for the port, which only `make nonmatching` builds (docs/non-matching.md).
hasm_of = $(shell sed -nE 's/^ *- \[0x[0-9A-Fa-f]+, hasm, ([^]]+)\].*/\1/p' config/$(1).yaml)
hasm_c  = $(wildcard $(patsubst %,src/$(1)/%.c,$(call hasm_of,$(1))))
asm_of = $(shell find asm/$(1) -name '*.s' -not -path '*/nonmatchings/*' 2>/dev/null)
c_of   = $(filter-out $(if $(filter build,$(BUILD)),$(call hasm_c,$(1))),$(shell find src/$(1) -name '*.c' 2>/dev/null))
obj_of = $(patsubst %.s,$(BUILD)/%.s.o,$(call asm_of,$(1))) $(patsubst %.c,$(BUILD)/%.c.o,$(call c_of,$(1)))

.PHONY: all split check clean report upload-progress nonmatching
all: $(foreach e,$(EXES),build/$(FILE_$(e)))

# splat keeps a hasm file that is already there, so a renamed symbol would stay
# under its old name in it: remove those files first.
split:
	@rm -f $(foreach e,$(EXES),$(patsubst %,asm/$(e)/%.s,$(call hasm_of,$(e))))
	@for e in $(EXES); do $(PYTHON) -m splat split config/$$e.yaml && $(PYTHON) tools/sdata_split.py $$e && $(PYTHON) tools/assets.py $$e || exit 1; done

$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/src/%.c.o: src/%.c
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) $< | $(CC1) $(CFLAGS) $(BUILTIN) | $(SDATA_TO_RODATA) | $(JTBL_ALIGN) | $(MASPSX) | $(SDATA_POST) | $(AS) $(CASFLAGS) -o $@

# The EXE files are filled with zeros up to a whole 2048-byte CD sector.
define exe_rules
$(patsubst %.c,$(BUILD)/%.c.o,$(call c_of,$(1))): $(shell find asm/$(1)/nonmatchings -name '*.s' 2>/dev/null) \
	$(shell find include -name '*.h' -o -name '*.inc')

$(BUILD)/$(1).elf: $(call obj_of,$(1)) $(BUILD)/$(1).ld
	$(LD) $(LDFLAGS) -Map $(BUILD)/$(1).map -T $(BUILD)/$(1).ld \
		-T build/$(1).undefined_syms_auto.txt -T build/$(1).undefined_funcs_auto.txt \
		$(addprefix -T ,$(wildcard config/extra_syms.$(1).ld)) -o $$@

$(BUILD)/$(FILE_$(1)): $(BUILD)/$(1).elf
	$(OBJCOPY) -O binary $$< $$@
	truncate -s %2048 $$@
endef
$(foreach e,$(EXES),$(eval $(call exe_rules,$(e))))

# splat writes build/<exe>.ld with build/ object paths; the build/nm tree links
# with a copy that points at its own objects, and at the port's C in place of
# the hasm segments that have it.
ifneq ($(BUILD),build)
$(BUILD)/%.ld: build/%.ld
	@mkdir -p $(dir $@)
	sed -E 's#build/#$(BUILD)/#$(foreach c,$(call hasm_c,$*),; s#asm/$*/$(patsubst src/$*/%.c,%,$(c))\.s\.o#$(c).o#)' $< > $@
endif

# The C versions of not-yet-matching functions (#ifndef NON_MATCHING,
# INCLUDE_ASM, #else, the C, #endif) must keep compiling and linking. The
# result is not expected to match, and it doesn't run either: code after a
# longer function moves, while the EXE header and some data keep the original
# addresses. See docs/non-matching.md.
nonmatching:
	$(MAKE) BUILD=build/nm EXTRA_CPPFLAGS=-DNON_MATCHING $(foreach e,$(EXES),build/nm/$(FILE_$(e)))

# m2c context for an EXE (tools/match.sh m2c passes it): the types and globals
# of the headers in include/<exe>/ (DH1), or of the C files split off
# src/<exe>/<exe>.c, which still share one set of types, with prototypes from cc1 -aux-info for every function
# in the EXE's C files except the PsyQ ones. See tools/m2ctx.py.
define ctx_rule
build/ctx_$(1).c: tools/m2ctx.py $(shell find src/$(1) include -name '*.[ch]')
	@mkdir -p build
	@rm -f $$@.aux; for f in $(filter-out %/psyq.c %/psyq_cd.c %/psyq_gpu.c,$(shell find src/$(1) -name '*.c')); do \
		$(CPP) $(CPPFLAGS) $$$$f | $(CC1) -quiet -w -aux-info $$@.aux1 -o /dev/null && cat $$@.aux1 >> $$@.aux || exit 1; \
	done
	$(if $(wildcard src/$(1)/$(1).c),cat $(filter-out $(PSYQ_C) %/map.c %/movie.c %/engine/exe_load.c,$(shell find src/$(1) -name '*.c' | sort)),(cd include && find $(1) -name '*.h' | sort | sed 's/.*/#include "&"/')) \
		| $(CPP) -P $(CPPFLAGS) -DM2CTX -DNON_MATCHING -Iinclude - | $(PYTHON) tools/m2ctx.py - $$@.aux > $$@
	@rm -f $$@.aux $$@.aux1
endef
$(foreach e,dh1 dh2 dh3,$(eval $(call ctx_rule,$(e))))

check: all
	@status=0; for f in $(foreach e,$(EXES),$(FILE_$(e))); do \
		want=$$(grep "  $$f\$$" config/hashes.txt | cut -d' ' -f1); \
		got=$$(sha1sum build/$$f | cut -d' ' -f1); \
		if [ "$$want" = "$$got" ]; then echo "OK    $$f $$got"; \
		else echo "FAIL  $$f: $$(cmp build/$$f disc/$$f 2>&1 | head -1)"; status=1; fi; \
	done; exit $$status

# objdiff-format progress report, and its upload to bytematch.dev.
# The upload needs the project token, from BYTEMATCH_TOKEN or else from
# ~/.bytematch_token (keep it outside the repo, readable only by you), and a
# clean tree, so the report always belongs to the commit it is filed under.
# The token reaches curl on stdin, so it never appears in a command line.
BYTEMATCH_PROJECT ?= FeverDreams420/die-hard-trilogy-decomp
BYTEMATCH_VERSION ?= SLUS_001.19

report: all
	$(PYTHON) tools/progress.py --report build/report.json

upload-progress: check report
	@git diff --quiet HEAD -- src include asm config Makefile || \
		{ echo "Commit your changes first: the report is filed under HEAD"; exit 1; }
	@token="$${BYTEMATCH_TOKEN:-$$(cat ~/.bytematch_token 2>/dev/null)}"; \
	test -n "$$token" || { echo "No token: set BYTEMATCH_TOKEN or create ~/.bytematch_token"; exit 1; }; \
	printf 'Authorization: Bearer %s\n' "$$token" | curl --fail-with-body -sS -X POST \
		-H @- \
		-H "Content-Type: application/json" \
		--data-binary @build/report.json \
		--url-query "version=$(BYTEMATCH_VERSION)" \
		--url-query "commit=$$(git rev-parse HEAD)" \
		--url-query "commit_timestamp=$$(git log -1 --format=%cI)" \
		--url-query "commit_message=$$(git log -1 --format=%s)" \
		"https://bytematch.dev/api/v1/projects/$(BYTEMATCH_PROJECT)/reports"; echo

clean:
	rm -rf build/asm build/src $(foreach e,$(EXES),build/$(e).elf build/$(e).map build/$(FILE_$(e)))
