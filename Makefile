TITLE := Frost Loader
VERSION := 01.00
TITLE_ID := FRST00001
CONTENT_ID := IV0000-FRST00001_00-FROSTLOADER00001
TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
CC := clang
LD := ld.lld
PKG := $(TOOLCHAIN)/bin/linux
CFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -O2 -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include
CORE_LIBS := -lc -lkernel -lSceLibcInternal -lSDL2
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib $(CORE_LIBS) $(TOOLCHAIN)/lib/crt1.o
all: eboot.bin $(CONTENT_ID).pkg
build:
	mkdir -p build
build/main.o: src/main.c | build
	$(CC) $(CFLAGS) -o $@ $<
eboot.bin: build/main.o
	$(LD) $< -o build/frost.elf $(LDFLAGS)
	$(PKG)/create-fself -in=build/frost.elf -out=build/frost.oelf --eboot eboot.bin --paid 0x3100000000000001
sce_sys/param.sfo:
	$(PKG)/PkgTool.Core sfo_new $@
	$(PKG)/PkgTool.Core sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
	$(PKG)/PkgTool.Core sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(VERSION)'
	$(PKG)/PkgTool.Core sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value gd
	$(PKG)/PkgTool.Core sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(CONTENT_ID)'
	$(PKG)/PkgTool.Core sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value '$(TITLE)'
	$(PKG)/PkgTool.Core sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(TITLE_ID)'
	$(PKG)/PkgTool.Core sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '$(VERSION)'
$(CONTENT_ID).pkg: sce_sys/param.sfo
	@echo 'PKG assembly requires the project packaging helper and icon resources.'
	@echo 'The GitHub workflow supplies these from the OpenOrbis sample template.'
clean:
	rm -rf build eboot.bin *.pkg sce_sys/param.sfo
.PHONY: all clean
