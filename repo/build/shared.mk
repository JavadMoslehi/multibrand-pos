# GNU Make. Compile the shared layers only. No terminal SDK or firmware link.
CONFIG ?= Release
ifeq ($(CONFIG),Debug)
MODE := -DPOS_DEBUG_FOLLOWUP=1 -g
else ifeq ($(CONFIG),Release)
MODE := -DRELEASE=1 -Os
else
$(error CONFIG must be Debug or Release)
endif
OUT := out/$(CONFIG)
LAYERS := app hal hps service
SRC := $(foreach layer,$(LAYERS),$(wildcard $(REPO)/src/$(layer)/*.c $(REPO)/src/$(layer)/*/*.c))
OBJ := $(patsubst $(REPO)/src/%.c,$(OUT)/%.o,$(SRC))
ifeq ($(strip $(OBJ)),)
$(error No shared sources found under $(REPO)/src)
endif
.PHONY: shared clean
shared: $(OUT)/libshared.a
$(OUT)/libshared.a: $(OBJ) $(MAKEFILE_LIST)
	@rm -f "$@"
	$(AR) rcs "$@" $(OBJ)
$(OUT)/%.o: $(REPO)/src/%.c Makefile $(REPO)/build/shared.mk
	@mkdir -p "$(@D)"
	$(CC) $(CPPFLAGS) $(CFLAGS) $(MODE) -std=c89 -pedantic-errors -fcommon -I$(REPO)/inc -MMD -MP -c "$<" -o "$@"
clean:
	rm -rf out/Debug out/Release
-include $(OBJ:.o=.d)
