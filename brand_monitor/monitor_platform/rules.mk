SDK89 = $(LOCOBJ)\sdk89
SDK_PREP = "$(SYSTEMROOT)\System32\cscript.exe" //nologo "$(DEVICE_DIR)\prepare_cppinit.js"
$(DEVICE_OBJ): $(SDK89)\posapi.h $(SDK89)\posapi_s80.h "$(DEVICE_DIR)\limits-tail\limits.h"
$(SDK89)\posapi.h: "$(SDKDIRECTORY)\include\posapi.h" "$(DEVICE_DIR)\prepare_cppinit.js" $(LOCOBJ)\directories.stamp
	@if not exist "$(SDK89)" mkdir "$(SDK89)"
	$(SDK_PREP) "$(SDKDIRECTORY)\include\posapi.h" "$@" header
$(SDK89)\posapi_s80.h: "$(SDKDIRECTORY)\include\posapi_s80.h" "$(DEVICE_DIR)\prepare_cppinit.js" $(LOCOBJ)\directories.stamp
	@if not exist "$(SDK89)" mkdir "$(SDK89)"
	$(SDK_PREP) "$(SDKDIRECTORY)\include\posapi_s80.h" "$@" header

$(LOCOBJ)\init.o: "$(POSLIBDIR)\init_s80.s"
	$(ASM) "$(POSLIBDIR)\init_s80.s" -o "$(LOCOBJ)\init.o"
$(LOCOBJ)\CppInit.c: "$(GCCDIR)\lib\CppInit.c" "$(DEVICE_DIR)\prepare_cppinit.js"
	"$(SYSTEMROOT)\System32\cscript.exe" //nologo "$(DEVICE_DIR)\prepare_cppinit.js" "$(GCCDIR)\lib\CppInit.c" "$(LOCOBJ)\CppInit.c"
$(LOCOBJ)\CppInit.o: "$(LOCOBJ)\CppInit.c"
	$(GCC_PAL) -iquote "$(GCCDIR)\lib" "$(LOCOBJ)\CppInit.c" -o "$(LOCOBJ)\CppInit.o"
$(LOCOBJ)\Src\__head.o: "$(REPO)\src\pal\monitor\__head.c"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\__head.c" -o "$(LOCOBJ)\Src\__head.o"
$(LOCOBJ)\Src\pal\ui\pal_bitmap.o: "$(REPO)\src\pal\ui\pal_bitmap.c"
	$(GCC_PAL) "$(REPO)\src\pal\ui\pal_bitmap.c" -o "$(LOCOBJ)\Src\pal\ui\pal_bitmap.o"
$(LOCOBJ)\Src\pal\ui\pal_display.o: "$(REPO)\src\pal\ui\pal_display.c"
	$(GCC_PAL) "$(REPO)\src\pal\ui\pal_display.c" -o "$(LOCOBJ)\Src\pal\ui\pal_display.o"
$(LOCOBJ)\Src\pal\ui\pal_font.o: "$(REPO)\src\pal\ui\pal_font.c"
	$(GCC_PAL) "$(REPO)\src\pal\ui\pal_font.c" -o "$(LOCOBJ)\Src\pal\ui\pal_font.o"
$(LOCOBJ)\Src\pal\platform\pal_platform.o: "$(REPO)\src\pal\platform\pal_platform.c"
	$(GCC_PAL) "$(REPO)\src\pal\platform\pal_platform.c" -o "$(LOCOBJ)\Src\pal\platform\pal_platform.o"
$(LOCOBJ)\Src\pal\printer\pal_printer.o: "$(REPO)\src\pal\printer\pal_printer.c"
	$(GCC_PAL) "$(REPO)\src\pal\printer\pal_printer.c" -o "$(LOCOBJ)\Src\pal\printer\pal_printer.o"
$(LOCOBJ)\Src\pal\net\pal_ssl.o: "$(REPO)\src\pal\net\pal_ssl.c"
	$(GCC_PAL) "$(REPO)\src\pal\net\pal_ssl.c" -o "$(LOCOBJ)\Src\pal\net\pal_ssl.o"
$(LOCOBJ)\Src\pal\storage\pal_storage.o: "$(REPO)\src\pal\storage\pal_storage.c"
	$(GCC_PAL) "$(REPO)\src\pal\storage\pal_storage.c" -o "$(LOCOBJ)\Src\pal\storage\pal_storage.o"
$(LOCOBJ)\Src\pal\net\pal_wifi.o: "$(REPO)\src\pal\net\pal_wifi.c"
	$(GCC_PAL) "$(REPO)\src\pal\net\pal_wifi.c" -o "$(LOCOBJ)\Src\pal\net\pal_wifi.o"
$(LOCOBJ)\Src\pal\net\pal_wireless.o: "$(REPO)\src\pal\net\pal_wireless.c" "$(REPO)\inc\pal\net\pal_wireless.h"
	$(GCC_PAL) "$(REPO)\src\pal\net\pal_wireless.c" -o "$(LOCOBJ)\Src\pal\net\pal_wireless.o"
$(LOCOBJ)\Src\pal\monitor\pal_clock.o: "$(REPO)\src\pal\monitor\pal_clock.c"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_clock.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_clock.o"
$(LOCOBJ)\Src\pal\monitor\pal_keyboard.o: "$(REPO)\src\pal\monitor\pal_keyboard.c"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_keyboard.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_keyboard.o"
$(LOCOBJ)\Src\pal\monitor\pal_magcard.o: "$(REPO)\src\pal\monitor\pal_magcard.c"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_magcard.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_magcard.o"
$(LOCOBJ)\Src\pal\monitor\pal_monotonic.o: "$(REPO)\src\pal\monitor\pal_monotonic.c"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_monotonic.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_monotonic.o"
$(LOCOBJ)\Src\pal\monitor\pal_serial.o: "$(REPO)\src\pal\monitor\pal_serial.c"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_serial.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_serial.o"
$(LOCOBJ)\Src\pal\monitor\pal_system.o: "$(REPO)\src\pal\monitor\pal_system.c" "$(REPO)\inc\pal\monitor\pal_system.h" "$(REPO)\inc\hps\memory\hps_memory.h"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_system.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_system.o"
$(LOCOBJ)\Src\pal\monitor\pal_timer.o: "$(REPO)\src\pal\monitor\pal_timer.c"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_timer.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_timer.o"
$(LOCOBJ)\Src\pal\posix\pal_posix_sync.o: "$(REPO)\src\pal\posix\pal_posix_sync.c"
	$(GCC_PAL) "$(REPO)\src\pal\posix\pal_posix_sync.c" -o "$(LOCOBJ)\Src\pal\posix\pal_posix_sync.o"
$(LOCOBJ)\Src\pal\win32\pal_win32_sync.o: "$(REPO)\src\pal\win32\pal_win32_sync.c"
	$(GCC_PAL) "$(REPO)\src\pal\win32\pal_win32_sync.c" -o "$(LOCOBJ)\Src\pal\win32\pal_win32_sync.o"
$(LOCOBJ)\Src\pal\storage\direction_of_move_in_file.o: "$(REPO)\src\pal\storage\direction_of_move_in_file.c" "$(REPO)\inc\pal\storage\direction_of_move_in_file.h"
	$(GCC_PAL) "$(REPO)\src\pal\storage\direction_of_move_in_file.c" -o "$(LOCOBJ)\Src\pal\storage\direction_of_move_in_file.o"

$(LOCOBJ)\Src\pal\storage\file_seek.o: "$(REPO)\src\pal\storage\file_seek.c" "$(REPO)\inc\pal\storage\file_seek.h"
	$(GCC_PAL) "$(REPO)\src\pal\storage\file_seek.c" -o "$(LOCOBJ)\Src\pal\storage\file_seek.o"

$(LOCOBJ)\Src\pal\ui\font_size.o: "$(REPO)\src\pal\ui\font_size.c" "$(REPO)\inc\pal\ui\font_size.h"
	$(GCC_PAL) "$(REPO)\src\pal\ui\font_size.c" -o "$(LOCOBJ)\Src\pal\ui\font_size.o"

$(LOCOBJ)\Src\pal\ui\font_target.o: "$(REPO)\src\pal\ui\font_target.c" "$(REPO)\inc\pal\ui\font_target.h"
	$(GCC_PAL) "$(REPO)\src\pal\ui\font_target.c" -o "$(LOCOBJ)\Src\pal\ui\font_target.o"

$(LOCOBJ)\Src\pal\printer\print_type.o: "$(REPO)\src\pal\printer\print_type.c" "$(REPO)\inc\pal\printer\print_type.h"
	$(GCC_PAL) "$(REPO)\src\pal\printer\print_type.c" -o "$(LOCOBJ)\Src\pal\printer\print_type.o"

$(LOCOBJ)\Src\pal\storage\storage_ops.o: "$(REPO)\src\pal\storage\storage_ops.c" "$(REPO)\inc\pal\storage\storage_ops.h"
	$(GCC_PAL) "$(REPO)\src\pal\storage\storage_ops.c" -o "$(LOCOBJ)\Src\pal\storage\storage_ops.o"

$(LOCOBJ)\Src\pal\card\pal_picc.o: "$(REPO)\src\pal\card\pal_picc.c" "$(REPO)\inc\pal\card\pal_picc.h"
	$(GCC_PAL) "$(REPO)\src\pal\card\pal_picc.c" -o "$(LOCOBJ)\Src\pal\card\pal_picc.o"

$(LOCOBJ)\Src\pal\monitor\pal_app_entry.o: "$(REPO)\src\pal\monitor\pal_app_entry.c"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_app_entry.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_app_entry.o"

$(LOCOBJ)\Src\pal\net\pal_network_io.o: "$(REPO)\src\pal\net\pal_network_io.c" "$(REPO)\inc\pal\net\pal_network_io.h"
	$(GCC_PAL) "$(REPO)\src\pal\net\pal_network_io.c" -o "$(LOCOBJ)\Src\pal\net\pal_network_io.o"

$(LOCOBJ)\Src\pal\net\pal_tms.o: "$(REPO)\src\pal\net\pal_tms.c" "$(REPO)\inc\pal\net\pal_tms.h"
	$(GCC_PAL) "$(REPO)\src\pal\net\pal_tms.c" -o "$(LOCOBJ)\Src\pal\net\pal_tms.o"

$(LOCOBJ)\Src\pal\ui\pal_screen_io.o: "$(REPO)\src\pal\ui\pal_screen_io.c" "$(REPO)\inc\pal\ui\pal_screen_io.h"
	$(GCC_PAL) "$(REPO)\src\pal\ui\pal_screen_io.c" -o "$(LOCOBJ)\Src\pal\ui\pal_screen_io.o"


$(LOCOBJ)\Src\pal\monitor\pal_model.o: "$(REPO)\src\pal\monitor\pal_model.c" "$(REPO)\inc\pal\device\pal_model.h"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_model.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_model.o"

$(LOCOBJ)\Src\pal\monitor\pal_terminal_capabilities.o: "$(REPO)\src\pal\monitor\pal_terminal_capabilities.c" "$(REPO)\inc\pal\device\pal_terminal_capabilities.h"
	$(GCC_PAL) "$(REPO)\src\pal\monitor\pal_terminal_capabilities.c" -o "$(LOCOBJ)\Src\pal\monitor\pal_terminal_capabilities.o"
