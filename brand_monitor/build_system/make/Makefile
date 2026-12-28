# The first target stays the terminal image. No other build tool is needed.
!INCLUDE "target.mk"
!INCLUDE "$(SHARED)\objects.mk"
!INCLUDE "$(SWITCH_DIR)\target.mk"
OBJ = $(DEVICE_OBJ) $(COMMON_OBJ) $(SWITCH_OBJ)
!INCLUDE "link.mk"
!INCLUDE "rules.mk"

HPS_ISO8583_HEADERS = "$(REPO)\inc\hps\iso8583_engine\hps_iso8583.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_ascii_profile.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_content.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_ctx.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_dto.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_ecd_profile.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_engine.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_field.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_format.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_length.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_limits.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_mac.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_msg.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_pad.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_presence.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_profile.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_profiles.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_rule.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_transform.h" \
    "$(REPO)\inc\hps\iso8583_engine\hps_iso8583_unit.h" \
    "$(REPO)\src\hps\iso8583_engine\hps_iso8583_bitmap.h" \
    "$(REPO)\src\hps\iso8583_engine\hps_iso8583_field_codec.h" \
    "$(REPO)\src\hps\iso8583_engine\hps_iso8583_internal.h" \
    "$(REPO)\src\hps\iso8583_engine\hps_iso8583_mti.h" \
    "$(REPO)\src\hps\iso8583_engine\hps_iso8583_wire.h" \
    "$(REPO)\inc\hps\memory\hps_byte_buffer.h" \
    "$(REPO)\inc\hps\memory\hps_mempool.h" \
    "$(REPO)\inc\hps\enum\traits.h"

!INCLUDE "$(SHARED)\compile.mk"
!INCLUDE "$(SWITCH_DIR)\rules.mk"

clean:
	@if exist "$(LOCOBJ)\sdk89\$(MODEL_HEADER)" del /q "$(LOCOBJ)\sdk89\$(MODEL_HEADER)"
	@if exist "$(LOCOBJ)\sdk89\posapi.h" del /q "$(LOCOBJ)\sdk89\posapi.h"
	@if exist "$(LOCOBJ)\CppInit.c" del /q "$(LOCOBJ)\CppInit.c"
	@if exist "$(LOCOBJ)" for /R "$(LOCOBJ)" %F in (*.o) do @del /q "%F"
	@if exist "$(LOCOBJ)\directories.stamp" del /q "$(LOCOBJ)\directories.stamp"
	@if exist "$(LOCOBJ)\$(NAME).elf" del /q "$(LOCOBJ)\$(NAME).elf"
	@if exist "$(LOCOBJ)\$(NAME).dasm" del /q "$(LOCOBJ)\$(NAME).dasm"
	@if exist "$(LOCOBJ)\$(NAME).map" del /q "$(LOCOBJ)\$(NAME).map"
	@if exist "$(LOCOBJ)\$(NAME).sys" del /q "$(LOCOBJ)\$(NAME).sys"
	@if exist "$(LOCOBJ)\$(NAME)($(VERSION)).bin" del /q "$(LOCOBJ)\$(NAME)($(VERSION)).bin"
