# Shared, ordered arguments. Use $(NAME) substitutions only in this file.
NAME = PaxMonitor
VERSION_BASE = 2.4.P001.013
DEBUG_DEFINE = -DPOS_DEBUG_FOLLOWUP=1
RELEASE_DEFINE = -DRELEASE=1
DEBUG_SUFFIX = D
RELEASE_SUFFIX = R
GCCDIR = $(SDKDIRECTORY)\build\gcc410
GCCBIN = $(GCCDIR)\bin
GCCLIB = -L. -L"$(GCCDIR)\lib"
CC_TOOL = $(GCCBIN)\arm-elf-gcc
LD_TOOL = $(GCCBIN)\arm-elf-ld
READ_TOOL = $(GCCBIN)\arm-elf-readelf
DUMP_TOOL = $(GCCBIN)\arm-elf-objdump
COREINC = -I"$(REPO)\inc" -isystem "$(GCCDIR)\lib\gcc\arm-elf\4.1.0\include" -isystem "$(GCCDIR)\include" -isystem "$(GCCDIR)\arm-elf\include"
PALINC = $(COREINC) -I"$(REPO)\src" -I"$(REPO)\src\pal\sdk" -idirafter "$(LOCOBJ)\sdk89" -idirafter "$(SDKDIRECTORY)\include" -idirafter "$(DEVICE_DIR)\limits-tail"
C89FLAGS = -std=c89 -pedantic-errors
ARCH = -Os $(CPU) -ffunction-sections
ASM = "$(CC_TOOL)" $(BUILD_DEFINE) $(ARCH) $(MODEL_DEFINE) $(PALINC) -c -Wall
GCC = "$(CC_TOOL)" $(BUILD_DEFINE) $(C89FLAGS) -fno-builtin $(ARCH) $(COREINC) -c
GCC_PAL = "$(CC_TOOL)" $(BUILD_DEFINE) $(C89FLAGS) -fno-builtin $(ARCH) $(MODEL_DEFINE) $(PALINC) -c
GCC_CORE = "$(CC_TOOL)" $(BUILD_DEFINE) $(C89FLAGS) $(ARCH) $(COREINC) -c -Wall -Wextra
GCC_C89 = $(GCC_CORE) -ffreestanding -fno-builtin
GCC_HPS = $(GCC_C89)
LINK = "$(LD_TOOL)" -T"$(SCRIPT)" -Map "$(LOCOBJ)\$(NAME).map" --gc-sections --cref -nostartfiles $(GCCLIB) -L"$(POSLIBDIR)"
LIBS = --start-group "$(SDKDIRECTORY)\lib\libpaxarfa.a" "$(SDKDIRECTORY)\lib\libssls80_Release.a" "$(SDKDIRECTORY)\lib\libBarcodePrint(V03)_20160425.a" -l$(POSLIB) -lc -lgcc --end-group
