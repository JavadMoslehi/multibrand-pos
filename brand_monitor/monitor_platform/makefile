!IFNDEF POS_DEVICE
POS_DEVICE = pax_monitor
!ENDIF
!IFNDEF POS_SWITCH
POS_SWITCH = ecd
!ENDIF
REPO = ..\..\repo
DEVICE_DIR = .
SWITCH_DIR = $(REPO)\switches\$(POS_SWITCH)
VERSION_APN     =   2.4
VERSION_SEPARATOR_1 = .
VERSION_GENERAL	=   P001
VERSION_SEPARATOR_2 = .
VERSION_SUB     =   013
VERSION_SEPARATOR_3 = .
!IF "$(POS_CONFIGURATION)" == ""
POS_CONFIGURATION = Release
!ENDIF
!IF "$(POS_CONFIGURATION)" == "Release"
BUILD_DEFINE = -DRELEASE=1
VERSION_TYPE = R
!ELSEIF "$(POS_CONFIGURATION)" == "Debug"
BUILD_DEFINE = -DPOS_DEBUG_FOLLOWUP=1
VERSION_TYPE = D
!ELSE
!ERROR Expected POS_CONFIGURATION=Release or Debug
!ENDIF
VERSION = $(VERSION_APN)$(VERSION_SEPARATOR_1)$(VERSION_GENERAL)$(VERSION_SEPARATOR_2)$(VERSION_SUB)$(VERSION_SEPARATOR_3)$(VERSION_TYPE)
!INCLUDE "$(DEVICE_DIR)\target.mk"
!INCLUDE "$(SWITCH_DIR)\target.mk"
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

COMMON_OBJ = $(LOCOBJ)\Src\app\config\business_setting.o \
    $(LOCOBJ)\Src\app\config\terminal_configuration_server.o \
    $(LOCOBJ)\Src\app\config\terminal_display_options.o \
    $(LOCOBJ)\Src\app\config\terminal_options.o \
    $(LOCOBJ)\Src\app\config\terminal_receipts_options.o \
    $(LOCOBJ)\Src\app\config\terminal_sales_options.o \
    $(LOCOBJ)\Src\app\config\terminal_tms_server.o \
    $(LOCOBJ)\Src\app\config\turning_ratings_setting.o \
    $(LOCOBJ)\Src\app\merchant\merchant.o \
    $(LOCOBJ)\Src\app\time\date_time.o \
    $(LOCOBJ)\Src\app\time\interval_date_time.o \
    $(LOCOBJ)\Src\hal\device\device.o \
    $(LOCOBJ)\Src\hal\device\lcd_information.o \
    $(LOCOBJ)\Src\hal\net\net_endpoint.o \
    $(LOCOBJ)\Src\hal\net\wl_status.o \
    $(LOCOBJ)\Src\hps\container\hps_bytes_view.o \
    $(LOCOBJ)\Src\hps\container\hps_str_view.o \
    $(LOCOBJ)\Src\hps\geometry\size.o \
    $(LOCOBJ)\Src\hps\geometry\rectangle.o \
    $(LOCOBJ)\Src\hps\i18n\hps_i18n_language.o \
    $(LOCOBJ)\Src\hps\memory\hps_mempool_stats.o \
    $(LOCOBJ)\Src\hps\net\hps_net_endpoint.o \
    $(LOCOBJ)\Src\hps\time\hps_timer_snapshot.o \
    $(LOCOBJ)\Src\hps\ui\hps_input_spec.o \
    $(LOCOBJ)\Src\app\ui\wifi_setup.o \
    $(LOCOBJ)\Src\service\mobile_link.o \
    $(LOCOBJ)\Src\app\menu\menu_render.o \
    $(LOCOBJ)\Src\app\menu\raster_view.o \
    $(LOCOBJ)\Src\service\network_session.o \
    $(LOCOBJ)\Src\service\card_data.o \
    $(LOCOBJ)\Src\app\startup\app_main.o \
    $(LOCOBJ)\Src\app\menu\app_menu.o \
    $(LOCOBJ)\Src\app\ui\app_ui.o \
    $(LOCOBJ)\Src\app\customer\customer_venon.o \
    $(LOCOBJ)\Src\app\customer\customer.o \
    $(LOCOBJ)\Src\app\log\debug.o \
    $(LOCOBJ)\Src\app\startup\event_management.o \
    $(LOCOBJ)\Src\app\i18n\language.o \
    $(LOCOBJ)\Src\app\i18n\text.o \
    $(LOCOBJ)\Src\app\terminal\terminal.o \
    $(LOCOBJ)\Src\app\tx\transaction.o \
    $(LOCOBJ)\Src\app\tx\transaction_debug.o \
    $(LOCOBJ)\Src\app\tx\venon.o \
    $(LOCOBJ)\Src\app\tx\transaction_storage.o \
    $(LOCOBJ)\Src\app\ui\utility.o \
    $(LOCOBJ)\Src\app\config\terminal_config.o \
    $(LOCOBJ)\Src\app\crypto\des_block.o \
    $(LOCOBJ)\Src\app\crypto\des.o \
    $(LOCOBJ)\Src\app\emv\emv.o \
    $(LOCOBJ)\Src\app\emv\kahroba.o \
    $(LOCOBJ)\Src\hal\platform\hal.o \
    $(LOCOBJ)\Src\service\transaction_flow.o \
    $(LOCOBJ)\Src\service\payment_exchange.o \
    $(LOCOBJ)\Src\hal\device\hal_debug.o \
    $(LOCOBJ)\Src\hal\net\hal_network_io.o \
    $(LOCOBJ)\Src\hal\net\hal_net.o \
    $(LOCOBJ)\Src\hal\card\hal_command_apdu.o \
    $(LOCOBJ)\Src\hal\card\hal_iso14443.o \
    $(LOCOBJ)\Src\hal\card\hal_iso7816.o \
    $(LOCOBJ)\Src\hal\card\hal_magcard_reader.o \
    $(LOCOBJ)\Src\hal\card\hal_picc_reader.o \
    $(LOCOBJ)\Src\hal\card\hal_response_apdu.o \
    $(LOCOBJ)\Src\hal\device\hal_battery.o \
    $(LOCOBJ)\Src\hal\device\hal_hw_spec.o \
    $(LOCOBJ)\Src\hal\device\hal_keyboard.o \
    $(LOCOBJ)\Src\hal\device\hal_lcd.o \
    $(LOCOBJ)\Src\hal\ui\hal_raster.o \
    $(LOCOBJ)\Src\hal\device\hal_timer.o \
    $(LOCOBJ)\Src\hps\encoding\hps_hex.o \
    $(LOCOBJ)\Src\hps\encoding\hps_number_text.o \
    $(LOCOBJ)\Src\hps\encoding\hps_bcd.o \
    $(LOCOBJ)\Src\hps\container\hps_bitmap.o \
    $(LOCOBJ)\Src\hps\container\hps_fixed_vec.o \
    $(LOCOBJ)\Src\hps\geometry\coordinate.o \
    $(LOCOBJ)\Src\hps\string\hps_fixed_str.o \
    $(LOCOBJ)\Src\hps\base\hps_policy.o \
    $(LOCOBJ)\Src\hps\time\hps_datetime.o \
    $(LOCOBJ)\Src\hps\log\hps_log.o \
    $(LOCOBJ)\Src\hps\memory\hps_bits.o \
    $(LOCOBJ)\Src\hps\encoding\hps_binary.o \
    $(LOCOBJ)\Src\hps\memory\hps_sequence.o \
    $(LOCOBJ)\Src\hps\string\hps_string.o \
    $(LOCOBJ)\Src\hps\memory\hps_byte_buffer.o \
    $(LOCOBJ)\Src\hps\memory\hps_mem.o \
    $(LOCOBJ)\Src\hps\memory\hps_region.o \
    $(LOCOBJ)\Src\hps\memory\hps_mempool.o \
    $(LOCOBJ)\Src\hps\ui\hps_menu.o \
    $(LOCOBJ)\Src\hps\i18n\hps_i18n.o \
    $(LOCOBJ)\Src\hps\barcode\hps_barcode.o \
    $(LOCOBJ)\Src\hps\time\hps_monotonic.o \
    $(LOCOBJ)\Src\hps\net\hps_net.o \
    $(LOCOBJ)\Src\hps\ui\hps_rgb_color.o \
    $(LOCOBJ)\Src\hps\sync\hps_sync.o \
    $(LOCOBJ)\Src\hps\time\hps_timeout.o \
    $(LOCOBJ)\Src\hps\time\hps_timer.o \
    $(LOCOBJ)\hps_cache.o \
    $(LOCOBJ)\hps_cache_result.o \
    $(LOCOBJ)\hps_memory_store.o \
    $(LOCOBJ)\hps_hash_map.o \
    $(LOCOBJ)\hps_hash_map_result.o \
    $(LOCOBJ)\hps_cstr.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_ascii_profile.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_bcd.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_bitmap.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_content.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_dto.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_ecd_profile.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_engine.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_field_codec.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_field_content.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_format.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_length.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_mac.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_msg.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_mti.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_pad.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_prefix.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_presence.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_profile.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_rule.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_unit.o \
    $(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_wire.o \
    $(LOCOBJ)\Src\app\iso8583\iso_transaction_mapper.o \
    $(LOCOBJ)\Src\app\iso8583\iso_dto.o \
    $(LOCOBJ)\Src\app\merchant\business_id.o \
    $(LOCOBJ)\Src\app\protocol\iso8583_message.o \
    $(LOCOBJ)\Src\app\protocol\messaging.o \
    $(LOCOBJ)\Src\app\protocol\tms.o \
    $(LOCOBJ)\Src\app\protocol\tms_comm_params.o \
    $(LOCOBJ)\Src\app\receipt\receipt.o \
    $(LOCOBJ)\Src\app\terminal\terminal_management.o \
    $(LOCOBJ)\Src\app\terminal\followup_queue.o \
    $(LOCOBJ)\Src\app\terminal\terminal_queue.o \
    $(LOCOBJ)\Src\app\terminal\terminal_reports.o \
    $(LOCOBJ)\Src\app\terminal\terminal_shifts.o \
    $(LOCOBJ)\Src\app\tlv\ber_tlv_debug.o \
    $(LOCOBJ)\Src\hps\tlv\ber_tlv.o \
    $(LOCOBJ)\Src\app\tx\transaction_record.o \
    $(LOCOBJ)\Src\app\i18n\app_lang.o \
    $(LOCOBJ)\Src\app\config\terminal_purchase_mode.o \
    $(LOCOBJ)\Src\app\customer\customer_result.o \
    $(LOCOBJ)\Src\app\menu\menu_result.o \
    $(LOCOBJ)\Src\app\customer\picc_test.o \
    $(LOCOBJ)\Src\app\protocol\iso8583_message_traits.o \
    $(LOCOBJ)\Src\app\protocol\tms_traits.o \
    $(LOCOBJ)\Src\app\tx\service_type.o \
    $(LOCOBJ)\Src\app\tx\simcard_operator.o \
    $(LOCOBJ)\Src\app\ui\text_alignment.o \
    $(LOCOBJ)\Src\app\time\time_type.o \
    $(LOCOBJ)\Src\app\tx\topup_type.o \
    $(LOCOBJ)\Src\app\tx\tx_op_type.o \
    $(LOCOBJ)\Src\app\tx\tx_status.o \
    $(LOCOBJ)\Src\app\ui\utility_traits.o \
    $(LOCOBJ)\Src\app\time\week_day.o \
    $(LOCOBJ)\Src\hal\card\response_of_picc.o \
    $(LOCOBJ)\Src\hal\net\connection_type.o \
    $(LOCOBJ)\Src\hal\device\hal_battery_traits.o \
    $(LOCOBJ)\Src\hal\device\hardware_specification.o \
    $(LOCOBJ)\Src\hal\device\terminal_model.o \
    $(LOCOBJ)\Src\hal\net\net_transport_proto.o \
    $(LOCOBJ)\Src\hps\base\hps_status.o \
    $(LOCOBJ)\Src\hps\base\hps_object_text.o \
    $(LOCOBJ)\Src\hps\container\map.o \
    $(LOCOBJ)\Src\hps\encoding\hps_bcd_traits.o \
    $(LOCOBJ)\Src\hps\memory\hps_allocator.o \
    $(LOCOBJ)\Src\hps\memory\hps_arena.o \
    $(LOCOBJ)\Src\hps\memory\hps_pool.o \
    $(LOCOBJ)\Src\hps\memory\hps_slab_pool.o \
    $(LOCOBJ)\Src\hps\net\hps_net_frame.o \
    $(LOCOBJ)\Src\hps\net\hps_net_media.o \
    $(LOCOBJ)\Src\hps\net\hps_net_proto.o \
    $(LOCOBJ)\Src\hps\net\hps_net_status.o \
    $(LOCOBJ)\Src\hps\sync\hps_lock_mode.o \
    $(LOCOBJ)\Src\hps\time\hps_clock_ops.o \
    $(LOCOBJ)\Src\hps\time\hps_interval_datetime.o \
    $(LOCOBJ)\Src\hps\time\hps_timer_state.o \
    $(LOCOBJ)\Src\hps\time\hps_weekday.o \
    $(LOCOBJ)\Src\hps\ui\hps_input_mode.o \
    $(LOCOBJ)\Src\hps\ui\hps_key.o \
    $(LOCOBJ)\Src\hps\ui\hps_menu_result.o \
    $(LOCOBJ)\Src\hps\ui\hps_rgb_color_traits.o

OBJ = $(DEVICE_OBJ) $(COMMON_OBJ) $(SWITCH_OBJ)
!INCLUDE "$(DEVICE_DIR)\link.mk"

$(OBJ): $(LOCOBJ)\directories.stamp "$(REPO)\inc\app\tx\venon.h" "$(REPO)\inc\build\venon_config.h"
$(LOCOBJ)\Src\service\mobile_link.o $(LOCOBJ)\Src\service\network_session.o: "$(REPO)\inc\hal\net\hal_network_io.h"
$(LOCOBJ)\Src\hal\device\hal_lcd.o $(LOCOBJ)\Src\app\config\terminal_config.o: "$(REPO)\inc\hal\platform\hal_settings.h"
$(LOCOBJ)\Src\app\config\terminal_config.o $(LOCOBJ)\Src\app\terminal\terminal_management.o $(LOCOBJ)\Src\app\ui\app_ui.o $(LOCOBJ)\Src\app\receipt\receipt.o: "$(REPO)\inc\service\payment_switch.h"
$(SWITCH_OBJ): "$(REPO)\inc\service\payment_switch.h"

$(LOCOBJ)\directories.stamp: .\makefile "$(DEVICE_DIR)\target.mk" "$(SWITCH_DIR)\target.mk" "$(DEVICE_DIR)\link.mk" "$(DEVICE_DIR)\rules.mk" "$(SWITCH_DIR)\rules.mk"
	@if not exist "$(LOCOBJ)\Src\app" mkdir "$(LOCOBJ)\Src\app"
	@if not exist "$(LOCOBJ)\Src\service" mkdir "$(LOCOBJ)\Src\service"
	@if not exist "$(LOCOBJ)\Src\app\config" mkdir "$(LOCOBJ)\Src\app\config"
	@if not exist "$(LOCOBJ)\Src\app\crypto" mkdir "$(LOCOBJ)\Src\app\crypto"
	@if not exist "$(LOCOBJ)\Src\app\ecd" mkdir "$(LOCOBJ)\Src\app\ecd"
	@if not exist "$(LOCOBJ)\Src\app\emv" mkdir "$(LOCOBJ)\Src\app\emv"
	@if not exist "$(LOCOBJ)\Src\hal\card" mkdir "$(LOCOBJ)\Src\hal\card"
	@if not exist "$(LOCOBJ)\Src\hal\device" mkdir "$(LOCOBJ)\Src\hal\device"
	@if not exist "$(LOCOBJ)\Src\hal\ui" mkdir "$(LOCOBJ)\Src\hal\ui"
	@if not exist "$(LOCOBJ)\Src\hps" mkdir "$(LOCOBJ)\Src\hps"
	@if not exist "$(LOCOBJ)\Src\hps\container" mkdir "$(LOCOBJ)\Src\hps\container"
	@if not exist "$(LOCOBJ)\Src\hps\geometry" mkdir "$(LOCOBJ)\Src\hps\geometry"
	@if not exist "$(LOCOBJ)\Src\hps\string" mkdir "$(LOCOBJ)\Src\hps\string"
	@if not exist "$(LOCOBJ)\Src\hps\base" mkdir "$(LOCOBJ)\Src\hps\base"
	@if not exist "$(LOCOBJ)\Src\hps\encoding" mkdir "$(LOCOBJ)\Src\hps\encoding"
	@if not exist "$(LOCOBJ)\Src\hps\log" mkdir "$(LOCOBJ)\Src\hps\log"
	@if not exist "$(LOCOBJ)\Src\hps\memory" mkdir "$(LOCOBJ)\Src\hps\memory"
	@if not exist "$(LOCOBJ)\Src\hps\net" mkdir "$(LOCOBJ)\Src\hps\net"
	@if not exist "$(LOCOBJ)\Src\hps\sync" mkdir "$(LOCOBJ)\Src\hps\sync"
	@if not exist "$(LOCOBJ)\Src\hps\time" mkdir "$(LOCOBJ)\Src\hps\time"
	@if not exist "$(LOCOBJ)\Src\hps\ui" mkdir "$(LOCOBJ)\Src\hps\ui"
	@if not exist "$(LOCOBJ)\Src\hps\i18n" mkdir "$(LOCOBJ)\Src\hps\i18n"
	@if not exist "$(LOCOBJ)\Src\hps\barcode" mkdir "$(LOCOBJ)\Src\hps\barcode"
	@if not exist "$(LOCOBJ)\Src\hps\iso8583_engine" mkdir "$(LOCOBJ)\Src\hps\iso8583_engine"
	@if not exist "$(LOCOBJ)\Src\hps\tlv" mkdir "$(LOCOBJ)\Src\hps\tlv"
	@if not exist "$(LOCOBJ)\Src\app\iso8583" mkdir "$(LOCOBJ)\Src\app\iso8583"
	@if not exist "$(LOCOBJ)\Src\app\merchant" mkdir "$(LOCOBJ)\Src\app\merchant"
	@if not exist "$(LOCOBJ)\Src\pal\monitor" mkdir "$(LOCOBJ)\Src\pal\monitor"
	@if not exist "$(LOCOBJ)\Src\pal\posix" mkdir "$(LOCOBJ)\Src\pal\posix"
	@if not exist "$(LOCOBJ)\Src\pal\win32" mkdir "$(LOCOBJ)\Src\pal\win32"
	@if not exist "$(LOCOBJ)\Src\app\protocol" mkdir "$(LOCOBJ)\Src\app\protocol"
	@if not exist "$(LOCOBJ)\Src\app\receipt" mkdir "$(LOCOBJ)\Src\app\receipt"
	@if not exist "$(LOCOBJ)\Src\app\terminal" mkdir "$(LOCOBJ)\Src\app\terminal"
	@if not exist "$(LOCOBJ)\Src\app\tlv" mkdir "$(LOCOBJ)\Src\app\tlv"
	@if not exist "$(LOCOBJ)\Src\app\tx" mkdir "$(LOCOBJ)\Src\app\tx"
	@if not exist "$(LOCOBJ)\Src\hal" mkdir "$(LOCOBJ)\Src\hal"
	@if not exist "$(LOCOBJ)\Src\pal" mkdir "$(LOCOBJ)\Src\pal"
	@if not exist "$(LOCOBJ)\Src\app\customer" mkdir "$(LOCOBJ)\Src\app\customer"
	@if not exist "$(LOCOBJ)\Src\app\i18n" mkdir "$(LOCOBJ)\Src\app\i18n"
	@if not exist "$(LOCOBJ)\Src\app\log" mkdir "$(LOCOBJ)\Src\app\log"
	@if not exist "$(LOCOBJ)\Src\app\menu" mkdir "$(LOCOBJ)\Src\app\menu"
	@if not exist "$(LOCOBJ)\Src\app\startup" mkdir "$(LOCOBJ)\Src\app\startup"
	@if not exist "$(LOCOBJ)\Src\app\time" mkdir "$(LOCOBJ)\Src\app\time"
	@if not exist "$(LOCOBJ)\Src\app\ui" mkdir "$(LOCOBJ)\Src\app\ui"
	@if not exist "$(LOCOBJ)\Src\hal\net" mkdir "$(LOCOBJ)\Src\hal\net"
	@if not exist "$(LOCOBJ)\Src\hal\platform" mkdir "$(LOCOBJ)\Src\hal\platform"
	@if not exist "$(LOCOBJ)\Src\pal\net" mkdir "$(LOCOBJ)\Src\pal\net"
	@if not exist "$(LOCOBJ)\Src\pal\platform" mkdir "$(LOCOBJ)\Src\pal\platform"
	@if not exist "$(LOCOBJ)\Src\pal\printer" mkdir "$(LOCOBJ)\Src\pal\printer"
	@if not exist "$(LOCOBJ)\Src\pal\storage" mkdir "$(LOCOBJ)\Src\pal\storage"
	@if not exist "$(LOCOBJ)\Src\pal\ui" mkdir "$(LOCOBJ)\Src\pal\ui"
	@if not exist "$(LOCOBJ)\Src\pal\card" mkdir "$(LOCOBJ)\Src\pal\card"
	@type nul > "$@"

!INCLUDE "$(DEVICE_DIR)\rules.mk"
!INCLUDE "$(SWITCH_DIR)\rules.mk"

$(LOCOBJ)\Src\app\ui\wifi_setup.o: "$(REPO)\src\app\ui\wifi_setup.c" "$(REPO)\inc\hal\net\wifi_ui.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\ui\wifi_setup.c" -o "$(LOCOBJ)\Src\app\ui\wifi_setup.o"


$(LOCOBJ)\Src\service\mobile_link.o: "$(REPO)\src\service\mobile_link.c" "$(REPO)\inc\service\mobile_link.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\service\mobile_link.c" -o "$(LOCOBJ)\Src\service\mobile_link.o"


$(LOCOBJ)\Src\app\menu\menu_render.o: "$(REPO)\src\app\menu\menu_render.c" "$(REPO)\inc\app\menu\menu.h"
	$(GCC) "$(REPO)\src\app\menu\menu_render.c" -o "$(LOCOBJ)\Src\app\menu\menu_render.o"
$(LOCOBJ)\Src\app\menu\raster_view.o: "$(REPO)\src\app\menu\raster_view.c" "$(REPO)\inc\app\menu\raster_view.h"
	$(GCC) "$(REPO)\src\app\menu\raster_view.c" -o "$(LOCOBJ)\Src\app\menu\raster_view.o"


$(LOCOBJ)\Src\service\network_session.o: "$(REPO)\src\service\network_session.c" "$(REPO)\inc\service\network_session.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\service\network_session.c" -o "$(LOCOBJ)\Src\service\network_session.o"


$(LOCOBJ)\Src\service\card_data.o: "$(REPO)\src\service\card_data.c" "$(REPO)\inc\service\card_data.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\service\card_data.c" -o "$(LOCOBJ)\Src\service\card_data.o"


$(LOCOBJ)\Src\app\startup\app_main.o: "$(REPO)\src\app\startup\app_main.c"
	$(GCC) "$(REPO)\src\app\startup\app_main.c" -o "$(LOCOBJ)\Src\app\startup\app_main.o"
$(LOCOBJ)\Src\app\menu\app_menu.o: "$(REPO)\src\app\menu\app_menu.c" "$(REPO)\inc\app\terminal\terminal.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h" "$(REPO)\inc\service\payment_switch.h"
	$(GCC) "$(REPO)\src\app\menu\app_menu.c" -o "$(LOCOBJ)\Src\app\menu\app_menu.o"
$(LOCOBJ)\Src\app\ui\app_ui.o: "$(REPO)\src\app\ui\app_ui.c" "$(REPO)\inc\app\ui\ui_dialog_lines.h" "$(REPO)\inc\app\terminal\terminal.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\ui\app_ui.c" -o "$(LOCOBJ)\Src\app\ui\app_ui.o"
$(LOCOBJ)\Src\app\customer\customer_venon.o: "$(REPO)\src\app\customer\customer_venon.c" "$(REPO)\inc\app\customer\customer_flow.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\customer\customer_venon.c" -o "$(LOCOBJ)\Src\app\customer\customer_venon.o"
$(LOCOBJ)\Src\app\customer\customer.o: "$(REPO)\src\app\customer\customer.c" "$(REPO)\inc\app\customer\customer_flow.h" "$(REPO)\inc\hps\encoding\hps_hex.h" "$(REPO)\inc\app\tx\transaction_debug.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\customer\customer.c" -o "$(LOCOBJ)\Src\app\customer\customer.o"
$(LOCOBJ)\Src\app\log\debug.o: "$(REPO)\src\app\log\debug.c"
	$(GCC_C89) "$(REPO)\src\app\log\debug.c" -o "$(LOCOBJ)\Src\app\log\debug.o"
$(LOCOBJ)\Src\app\startup\event_management.o: "$(REPO)\src\app\startup\event_management.c" "$(REPO)\inc\app\terminal\terminal.h" "$(REPO)\inc\pal\device\pal_timer.h" "$(REPO)\inc\app\config\terminal_config.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\startup\event_management.c" -o "$(LOCOBJ)\Src\app\startup\event_management.o"
$(LOCOBJ)\Src\app\i18n\text.o: "$(REPO)\src\app\i18n\text.c" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\i18n\text.c" -o "$(LOCOBJ)\Src\app\i18n\text.o"

$(LOCOBJ)\Src\app\i18n\language.o: "$(REPO)\src\app\i18n\language.c"
	$(GCC) "$(REPO)\src\app\i18n\language.c" -o "$(LOCOBJ)\Src\app\i18n\language.o"
$(LOCOBJ)\Src\app\terminal\terminal.o: "$(REPO)\src\app\terminal\terminal.c" "$(REPO)\inc\app\terminal\terminal.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\terminal\terminal.c" -o "$(LOCOBJ)\Src\app\terminal\terminal.o"
$(LOCOBJ)\Src\app\tx\transaction.o: "$(REPO)\src\app\tx\transaction.c" "$(REPO)\inc\app\tx\transaction_debug.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\tx\transaction.c" -o "$(LOCOBJ)\Src\app\tx\transaction.o"
$(LOCOBJ)\Src\app\tx\transaction_debug.o: "$(REPO)\src\app\tx\transaction_debug.c" "$(REPO)\inc\app\tx\transaction_debug.h"
	$(GCC_C89) "$(REPO)\src\app\tx\transaction_debug.c" -o "$(LOCOBJ)\Src\app\tx\transaction_debug.o"
$(LOCOBJ)\Src\app\tx\venon.o: "$(REPO)\src\app\tx\venon.c" "$(REPO)\inc\app\tx\venon.h"
	$(GCC_C89) "$(REPO)\src\app\tx\venon.c" -o "$(LOCOBJ)\Src\app\tx\venon.o"

$(LOCOBJ)\Src\app\tx\transaction_storage.o: "$(REPO)\src\app\tx\transaction_storage.c" "$(REPO)\inc\app\tx\transaction_storage.h"
	$(GCC_C89) "$(REPO)\src\app\tx\transaction_storage.c" -o "$(LOCOBJ)\Src\app\tx\transaction_storage.o"
$(LOCOBJ)\Src\app\ui\utility.o: "$(REPO)\src\app\ui\utility.c" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\ui\utility.c" -o "$(LOCOBJ)\Src\app\ui\utility.o"
$(LOCOBJ)\Src\app\config\terminal_config.o: "$(REPO)\src\app\config\terminal_config.c" "$(REPO)\inc\service\payment_switch.h" "$(REPO)\inc\app\config\terminal_config.h" "$(REPO)\inc\hps\base\hps_policy.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\config\terminal_config.c" -o "$(LOCOBJ)\Src\app\config\terminal_config.o"
$(LOCOBJ)\Src\app\crypto\des_block.o: "$(REPO)\src\app\crypto\des_block.c" "$(REPO)\inc\app\crypto\des_block.h" "$(REPO)\inc\hps\memory\hps_memory.h"
	$(GCC_CORE) -ffreestanding -fno-builtin "$(REPO)\src\app\crypto\des_block.c" -o "$(LOCOBJ)\Src\app\crypto\des_block.o"
$(LOCOBJ)\Src\app\crypto\des.o: "$(REPO)\src\app\crypto\des.c"
	$(GCC) "$(REPO)\src\app\crypto\des.c" -o "$(LOCOBJ)\Src\app\crypto\des.o"
$(LOCOBJ)\Src\app\emv\emv.o: "$(REPO)\src\app\emv\emv.c"
	$(GCC) "$(REPO)\src\app\emv\emv.c" -o "$(LOCOBJ)\Src\app\emv\emv.o"
$(LOCOBJ)\Src\app\emv\kahroba.o: "$(REPO)\src\app\emv\kahroba.c" "$(REPO)\inc\hps\encoding\hps_hex.h"
	$(GCC) "$(REPO)\src\app\emv\kahroba.c" -o "$(LOCOBJ)\Src\app\emv\kahroba.o"
$(LOCOBJ)\Src\hal\platform\hal.o: "$(REPO)\src\hal\platform\hal.c"
	$(GCC) "$(REPO)\src\hal\platform\hal.c" -o "$(LOCOBJ)\Src\hal\platform\hal.o"
$(LOCOBJ)\Src\service\transaction_flow.o: "$(REPO)\src\service\transaction_flow.c" "$(REPO)\inc\service\transaction_flow.h" "$(REPO)\inc\service\payment_switch.h"
	$(GCC) "$(REPO)\src\service\transaction_flow.c" -o "$(LOCOBJ)\Src\service\transaction_flow.o"

$(LOCOBJ)\Src\service\payment_exchange.o: "$(REPO)\src\service\payment_exchange.c" "$(REPO)\inc\hal\net\hal_network_io.h" "$(REPO)\inc\service\payment_switch.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\service\payment_exchange.c" -o "$(LOCOBJ)\Src\service\payment_exchange.o"
$(LOCOBJ)\Src\hal\device\hal_debug.o: "$(REPO)\src\hal\device\hal_debug.c" "$(REPO)\inc\hal\device\hal_debug.h"
	$(GCC) "$(REPO)\src\hal\device\hal_debug.c" -o "$(LOCOBJ)\Src\hal\device\hal_debug.o"
$(LOCOBJ)\Src\hal\net\hal_network_io.o: "$(REPO)\src\hal\net\hal_network_io.c" "$(REPO)\inc\hal\net\hal_network_io.h" "$(REPO)\inc\service\payment_switch.h"
	$(GCC) "$(REPO)\src\hal\net\hal_network_io.c" -o "$(LOCOBJ)\Src\hal\net\hal_network_io.o"
$(LOCOBJ)\Src\hal\net\hal_net.o: "$(REPO)\src\hal\net\hal_net.c" "$(REPO)\inc\hal\net\hal_network_io.h" "$(REPO)\inc\hal\platform\hal_settings.h"
	$(GCC) "$(REPO)\src\hal\net\hal_net.c" -o "$(LOCOBJ)\Src\hal\net\hal_net.o"
$(LOCOBJ)\Src\hal\card\hal_command_apdu.o: "$(REPO)\src\hal\card\hal_command_apdu.c"
	$(GCC) "$(REPO)\src\hal\card\hal_command_apdu.c" -o "$(LOCOBJ)\Src\hal\card\hal_command_apdu.o"
$(LOCOBJ)\Src\hal\card\hal_iso14443.o: "$(REPO)\src\hal\card\hal_iso14443.c"
	$(GCC) "$(REPO)\src\hal\card\hal_iso14443.c" -o "$(LOCOBJ)\Src\hal\card\hal_iso14443.o"
$(LOCOBJ)\Src\hal\card\hal_iso7816.o: "$(REPO)\src\hal\card\hal_iso7816.c"
	$(GCC) "$(REPO)\src\hal\card\hal_iso7816.c" -o "$(LOCOBJ)\Src\hal\card\hal_iso7816.o"
$(LOCOBJ)\Src\hal\card\hal_magcard_reader.o: "$(REPO)\src\hal\card\hal_magcard_reader.c"
	$(GCC) "$(REPO)\src\hal\card\hal_magcard_reader.c" -o "$(LOCOBJ)\Src\hal\card\hal_magcard_reader.o"
$(LOCOBJ)\Src\hal\card\hal_picc_reader.o: "$(REPO)\src\hal\card\hal_picc_reader.c"
	$(GCC) "$(REPO)\src\hal\card\hal_picc_reader.c" -o "$(LOCOBJ)\Src\hal\card\hal_picc_reader.o"
$(LOCOBJ)\Src\hal\card\hal_response_apdu.o: "$(REPO)\src\hal\card\hal_response_apdu.c"
	$(GCC) "$(REPO)\src\hal\card\hal_response_apdu.c" -o "$(LOCOBJ)\Src\hal\card\hal_response_apdu.o"
$(LOCOBJ)\Src\hal\device\hal_battery.o: "$(REPO)\src\hal\device\hal_battery.c"
	$(GCC) "$(REPO)\src\hal\device\hal_battery.c" -o "$(LOCOBJ)\Src\hal\device\hal_battery.o"
$(LOCOBJ)\Src\hal\device\hal_hw_spec.o: "$(REPO)\src\hal\device\hal_hw_spec.c"
	$(GCC) "$(REPO)\src\hal\device\hal_hw_spec.c" -o "$(LOCOBJ)\Src\hal\device\hal_hw_spec.o"
$(LOCOBJ)\Src\hal\device\hal_keyboard.o: "$(REPO)\src\hal\device\hal_keyboard.c"
	$(GCC) "$(REPO)\src\hal\device\hal_keyboard.c" -o "$(LOCOBJ)\Src\hal\device\hal_keyboard.o"
$(LOCOBJ)\Src\hal\device\hal_lcd.o: "$(REPO)\src\hal\device\hal_lcd.c"
	$(GCC) "$(REPO)\src\hal\device\hal_lcd.c" -o "$(LOCOBJ)\Src\hal\device\hal_lcd.o"
$(LOCOBJ)\Src\hal\ui\hal_raster.o: "$(REPO)\src\hal\ui\hal_raster.c" "$(REPO)\src\hal\ui\raster_font.h" "$(REPO)\inc\hal\ui\hal_raster.h"
	$(GCC) "$(REPO)\src\hal\ui\hal_raster.c" -o "$(LOCOBJ)\Src\hal\ui\hal_raster.o"
$(LOCOBJ)\Src\hal\device\hal_timer.o: "$(REPO)\src\hal\device\hal_timer.c"
	$(GCC) "$(REPO)\src\hal\device\hal_timer.c" -o "$(LOCOBJ)\Src\hal\device\hal_timer.o"
$(LOCOBJ)\Src\hps\encoding\hps_hex.o: "$(REPO)\src\hps\encoding\hps_hex.c" "$(REPO)\inc\hps\encoding\hps_hex.h"
	$(GCC_HPS) "$(REPO)\src\hps\encoding\hps_hex.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_hex.o"
$(LOCOBJ)\Src\hps\encoding\hps_number_text.o: "$(REPO)\src\hps\encoding\hps_number_text.c" "$(REPO)\inc\hps\encoding\hps_number_text.h"
	$(GCC_HPS) "$(REPO)\src\hps\encoding\hps_number_text.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_number_text.o"
$(LOCOBJ)\Src\hps\encoding\hps_bcd.o: "$(REPO)\src\hps\encoding\hps_bcd.c"
	$(GCC_HPS) "$(REPO)\src\hps\encoding\hps_bcd.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_bcd.o"
$(LOCOBJ)\Src\hps\container\hps_bitmap.o: "$(REPO)\src\hps\container\hps_bitmap.c" "$(REPO)\inc\hps\container\hps_bitmap.h"
	$(GCC_HPS) "$(REPO)\src\hps\container\hps_bitmap.c" -o "$(LOCOBJ)\Src\hps\container\hps_bitmap.o"
$(LOCOBJ)\Src\hps\container\hps_fixed_vec.o: "$(REPO)\src\hps\container\hps_fixed_vec.c"
	$(GCC_HPS) "$(REPO)\src\hps\container\hps_fixed_vec.c" -o "$(LOCOBJ)\Src\hps\container\hps_fixed_vec.o"
$(LOCOBJ)\Src\hps\geometry\coordinate.o: "$(REPO)\src\hps\geometry\coordinate.c"
	$(GCC_HPS) "$(REPO)\src\hps\geometry\coordinate.c" -o "$(LOCOBJ)\Src\hps\geometry\coordinate.o"
$(LOCOBJ)\Src\hps\string\hps_fixed_str.o: "$(REPO)\src\hps\string\hps_fixed_str.c"
	$(GCC_HPS) "$(REPO)\src\hps\string\hps_fixed_str.c" -o "$(LOCOBJ)\Src\hps\string\hps_fixed_str.o"
$(LOCOBJ)\Src\hps\base\hps_policy.o: "$(REPO)\src\hps\base\hps_policy.c"
	$(GCC_HPS) "$(REPO)\src\hps\base\hps_policy.c" -o "$(LOCOBJ)\Src\hps\base\hps_policy.o"
$(LOCOBJ)\Src\hps\time\hps_datetime.o: "$(REPO)\src\hps\time\hps_datetime.c"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_datetime.c" -o "$(LOCOBJ)\Src\hps\time\hps_datetime.o"
$(LOCOBJ)\Src\hps\log\hps_log.o: "$(REPO)\src\hps\log\hps_log.c"
	$(GCC_HPS) "$(REPO)\src\hps\log\hps_log.c" -o "$(LOCOBJ)\Src\hps\log\hps_log.o"
$(LOCOBJ)\Src\hps\memory\hps_bits.o: "$(REPO)\inc\hps\memory\hps_bits.h" "$(REPO)\src\hps\memory\hps_bits.c"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_bits.c" -o "$(LOCOBJ)\Src\hps\memory\hps_bits.o"

$(LOCOBJ)\Src\hps\encoding\hps_binary.o: "$(REPO)\inc\hps\encoding\hps_binary.h" "$(REPO)\src\hps\encoding\hps_binary.c"
	$(GCC_HPS) "$(REPO)\src\hps\encoding\hps_binary.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_binary.o"

$(LOCOBJ)\Src\hps\memory\hps_sequence.o: "$(REPO)\inc\hps\memory\hps_sequence.h" "$(REPO)\inc\hps\memory\hps_memory_bytes.h" "$(REPO)\src\hps\memory\hps_sequence.c"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_sequence.c" -o "$(LOCOBJ)\Src\hps\memory\hps_sequence.o"

$(LOCOBJ)\Src\hps\string\hps_string.o: "$(REPO)\inc\hps\string\hps_string.h" "$(REPO)\inc\hps\string\ascii.h" "$(REPO)\inc\hps\memory\hps_sequence.h" "$(REPO)\inc\hps\memory\hps_memory_bytes.h" "$(REPO)\inc\hps\encoding\hps_number_text.h" "$(REPO)\inc\hps\encoding\hps_hex.h" "$(REPO)\src\hps\string\hps_string.c"
	$(GCC_HPS) "$(REPO)\src\hps\string\hps_string.c" -o "$(LOCOBJ)\Src\hps\string\hps_string.o"

$(LOCOBJ)\Src\hps\memory\hps_byte_buffer.o: "$(REPO)\src\hps\memory\hps_byte_buffer.c" "$(REPO)\inc\hps\memory\hps_byte_buffer.h" "$(REPO)\inc\hps\memory\hps_memory.h"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_byte_buffer.c" -o "$(LOCOBJ)\Src\hps\memory\hps_byte_buffer.o"
$(LOCOBJ)\Src\hps\memory\hps_mem.o: "$(REPO)\src\hps\memory\hps_mem.c"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_mem.c" -o "$(LOCOBJ)\Src\hps\memory\hps_mem.o"
$(LOCOBJ)\Src\hps\memory\hps_region.o: "$(REPO)\src\hps\memory\hps_region.c"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_region.c" -o "$(LOCOBJ)\Src\hps\memory\hps_region.o"
$(LOCOBJ)\Src\hps\memory\hps_mempool.o: "$(REPO)\src\hps\memory\hps_mempool.c"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_mempool.c" -o "$(LOCOBJ)\Src\hps\memory\hps_mempool.o"
$(LOCOBJ)\Src\hps\ui\hps_menu.o: "$(REPO)\src\hps\ui\hps_menu.c"
	$(GCC_HPS) "$(REPO)\src\hps\ui\hps_menu.c" -o "$(LOCOBJ)\Src\hps\ui\hps_menu.o"
$(LOCOBJ)\Src\hps\i18n\hps_i18n.o: "$(REPO)\src\hps\i18n\hps_i18n.c" "$(REPO)\inc\hps\i18n\hps_i18n.h"
	$(GCC_HPS) "$(REPO)\src\hps\i18n\hps_i18n.c" -o "$(LOCOBJ)\Src\hps\i18n\hps_i18n.o"
$(LOCOBJ)\Src\hps\barcode\hps_barcode.o: "$(REPO)\src\hps\barcode\hps_barcode.c" "$(REPO)\inc\hps\barcode\hps_barcode.h"
	$(GCC_HPS) "$(REPO)\src\hps\barcode\hps_barcode.c" -o "$(LOCOBJ)\Src\hps\barcode\hps_barcode.o"
$(LOCOBJ)\Src\hps\time\hps_monotonic.o: "$(REPO)\src\hps\time\hps_monotonic.c"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_monotonic.c" -o "$(LOCOBJ)\Src\hps\time\hps_monotonic.o"
$(LOCOBJ)\Src\hps\net\hps_net.o: "$(REPO)\src\hps\net\hps_net.c"
	$(GCC_HPS) "$(REPO)\src\hps\net\hps_net.c" -o "$(LOCOBJ)\Src\hps\net\hps_net.o"
$(LOCOBJ)\Src\hps\ui\hps_rgb_color.o: "$(REPO)\src\hps\ui\hps_rgb_color.c"
	$(GCC_HPS) "$(REPO)\src\hps\ui\hps_rgb_color.c" -o "$(LOCOBJ)\Src\hps\ui\hps_rgb_color.o"
$(LOCOBJ)\Src\hps\sync\hps_sync.o: "$(REPO)\src\hps\sync\hps_sync.c"
	$(GCC_HPS) "$(REPO)\src\hps\sync\hps_sync.c" -o "$(LOCOBJ)\Src\hps\sync\hps_sync.o"
$(LOCOBJ)\Src\hps\time\hps_timeout.o: "$(REPO)\src\hps\time\hps_timeout.c"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_timeout.c" -o "$(LOCOBJ)\Src\hps\time\hps_timeout.o"
$(LOCOBJ)\Src\hps\time\hps_timer.o: "$(REPO)\src\hps\time\hps_timer.c"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_timer.c" -o "$(LOCOBJ)\Src\hps\time\hps_timer.o"
$(LOCOBJ)\hps_cache.o: "$(REPO)\src\hps\cache\cache.c"
	$(GCC_HPS) "$(REPO)\src\hps\cache\cache.c" -o "$(LOCOBJ)\hps_cache.o"
$(LOCOBJ)\hps_cache_result.o: "$(REPO)\src\hps\cache\cache_result.c"
	$(GCC_HPS) "$(REPO)\src\hps\cache\cache_result.c" -o "$(LOCOBJ)\hps_cache_result.o"
$(LOCOBJ)\hps_memory_store.o: "$(REPO)\src\hps\cache\memory_store.c"
	$(GCC_HPS) "$(REPO)\src\hps\cache\memory_store.c" -o "$(LOCOBJ)\hps_memory_store.o"
$(LOCOBJ)\hps_hash_map.o: "$(REPO)\src\hps\container\hash_map.c"
	$(GCC_HPS) "$(REPO)\src\hps\container\hash_map.c" -o "$(LOCOBJ)\hps_hash_map.o"
$(LOCOBJ)\hps_hash_map_result.o: "$(REPO)\src\hps\container\hash_map_result.c"
	$(GCC_HPS) "$(REPO)\src\hps\container\hash_map_result.c" -o "$(LOCOBJ)\hps_hash_map_result.o"
$(LOCOBJ)\hps_cstr.o: "$(REPO)\src\hps\string\cstr.c"
	$(GCC_HPS) "$(REPO)\src\hps\string\cstr.c" -o "$(LOCOBJ)\hps_cstr.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_ascii_profile.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_ascii_profile.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_ascii_profile.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_ascii_profile.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_bcd.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_bcd.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_bcd.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_bcd.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_bitmap.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_bitmap.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_bitmap.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_bitmap.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_content.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_content.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_content.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_content.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_dto.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_dto.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_dto.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_dto.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_ecd_profile.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_ecd_profile.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_ecd_profile.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_ecd_profile.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_engine.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_engine.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_engine.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_engine.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_field_codec.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_field_codec.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_field_codec.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_field_codec.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_field_content.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_field_content.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_field_content.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_field_content.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_format.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_format.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_format.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_format.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_length.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_length.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_length.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_length.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_mac.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_mac.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_mac.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_mac.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_msg.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_msg.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_msg.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_msg.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_mti.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_mti.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_mti.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_mti.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_pad.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_pad.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_pad.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_pad.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_prefix.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_prefix.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_prefix.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_prefix.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_presence.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_presence.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_presence.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_presence.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_profile.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_profile.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_profile.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_profile.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_rule.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_rule.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_rule.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_rule.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_unit.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_unit.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_unit.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_unit.o"
$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_wire.o: "$(REPO)\src\hps\iso8583_engine\hps_iso8583_wire.c" $(HPS_ISO8583_HEADERS)
	$(GCC_HPS) "$(REPO)\src\hps\iso8583_engine\hps_iso8583_wire.c" -o "$(LOCOBJ)\Src\hps\iso8583_engine\hps_iso8583_wire.o"
$(LOCOBJ)\Src\app\iso8583\iso_transaction_mapper.o: "$(REPO)\src\app\iso8583\iso_transaction_mapper.c" "$(REPO)\inc\app\iso8583\iso_dto.h" "$(REPO)\inc\app\iso8583\iso_transaction_mapper.h"
	$(GCC_CORE) "$(REPO)\src\app\iso8583\iso_transaction_mapper.c" -o "$(LOCOBJ)\Src\app\iso8583\iso_transaction_mapper.o"
$(LOCOBJ)\Src\app\iso8583\iso_dto.o: "$(REPO)\src\app\iso8583\iso_dto.c" "$(REPO)\inc\app\iso8583\iso_dto.h" "$(REPO)\inc\app\iso8583\iso_transaction_mapper.h"
	$(GCC_CORE) "$(REPO)\src\app\iso8583\iso_dto.c" -o "$(LOCOBJ)\Src\app\iso8583\iso_dto.o"
$(LOCOBJ)\Src\app\merchant\business_id.o: "$(REPO)\src\app\merchant\business_id.c"
	$(GCC) "$(REPO)\src\app\merchant\business_id.c" -o "$(LOCOBJ)\Src\app\merchant\business_id.o"
$(LOCOBJ)\Src\app\protocol\iso8583_message.o: "$(REPO)\src\app\protocol\iso8583_message.c" "$(REPO)\inc\app\protocol\iso8583_message.h" "$(REPO)\inc\service\payment_switch.h"
	$(GCC) "$(REPO)\src\app\protocol\iso8583_message.c" -o "$(LOCOBJ)\Src\app\protocol\iso8583_message.o"
$(LOCOBJ)\Src\app\protocol\messaging.o: "$(REPO)\src\app\protocol\messaging.c" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\protocol\messaging.c" -o "$(LOCOBJ)\Src\app\protocol\messaging.o"
$(LOCOBJ)\Src\app\protocol\tms.o: "$(REPO)\src\app\protocol\tms.c" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\protocol\tms.c" -o "$(LOCOBJ)\Src\app\protocol\tms.o"
$(LOCOBJ)\Src\app\protocol\tms_comm_params.o: "$(REPO)\src\app\protocol\tms_comm_params.c"
	$(GCC) "$(REPO)\src\app\protocol\tms_comm_params.c" -o "$(LOCOBJ)\Src\app\protocol\tms_comm_params.o"
$(LOCOBJ)\Src\app\receipt\receipt.o: "$(REPO)\src\app\receipt\receipt.c" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\receipt\receipt.c" -o "$(LOCOBJ)\Src\app\receipt\receipt.o"
$(LOCOBJ)\Src\app\terminal\terminal_management.o: "$(REPO)\src\app\terminal\terminal_management.c" "$(REPO)\inc\hps\encoding\hps_hex.h" "$(REPO)\inc\app\config\terminal_config.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\terminal\terminal_management.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_management.o"
$(LOCOBJ)\Src\app\terminal\followup_queue.o: "$(REPO)\src\app\terminal\followup_queue.c" "$(REPO)\inc\service\payment_switch.h"
	$(GCC) "$(REPO)\src\app\terminal\followup_queue.c" -o "$(LOCOBJ)\Src\app\terminal\followup_queue.o"
$(LOCOBJ)\Src\app\terminal\terminal_queue.o: "$(REPO)\src\app\terminal\terminal_queue.c" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\terminal\terminal_queue.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_queue.o"
$(LOCOBJ)\Src\app\terminal\terminal_reports.o: "$(REPO)\src\app\terminal\terminal_reports.c" "$(REPO)\inc\app\tx\transaction_debug.h" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\terminal\terminal_reports.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_reports.o"
$(LOCOBJ)\Src\app\terminal\terminal_shifts.o: "$(REPO)\src\app\terminal\terminal_shifts.c" "$(REPO)\inc\app\i18n\text.h" "$(REPO)\inc\app\i18n\text_catalog.h"
	$(GCC) "$(REPO)\src\app\terminal\terminal_shifts.c" -o "$(LOCOBJ)\Src\app\terminal\terminal_shifts.o"
$(LOCOBJ)\Src\app\tlv\ber_tlv_debug.o: "$(REPO)\src\app\tlv\ber_tlv_debug.c"
	$(GCC_C89) "$(REPO)\src\app\tlv\ber_tlv_debug.c" -o "$(LOCOBJ)\Src\app\tlv\ber_tlv_debug.o"
$(LOCOBJ)\Src\hps\tlv\ber_tlv.o: "$(REPO)\src\hps\tlv\ber_tlv.c"
	$(GCC_HPS) "$(REPO)\src\hps\tlv\ber_tlv.c" -o "$(LOCOBJ)\Src\hps\tlv\ber_tlv.o"
$(LOCOBJ)\Src\app\tx\transaction_record.o: "$(REPO)\src\app\tx\transaction_record.c"
	$(GCC_CORE) "$(REPO)\src\app\tx\transaction_record.c" -o "$(LOCOBJ)\Src\app\tx\transaction_record.o"

$(LOCOBJ)\Src\app\i18n\app_lang.o: "$(REPO)\src\app\i18n\app_lang.c" "$(REPO)\inc\app\i18n\app_lang.h"
	$(GCC) "$(REPO)\src\app\i18n\app_lang.c" -o "$(LOCOBJ)\Src\app\i18n\app_lang.o"

$(LOCOBJ)\Src\app\config\terminal_purchase_mode.o: "$(REPO)\src\app\config\terminal_purchase_mode.c" "$(REPO)\inc\app\config\terminal_purchase_mode.h"
	$(GCC) "$(REPO)\src\app\config\terminal_purchase_mode.c" -o "$(LOCOBJ)\Src\app\config\terminal_purchase_mode.o"

$(LOCOBJ)\Src\app\customer\customer_result.o: "$(REPO)\src\app\customer\customer_result.c" "$(REPO)\inc\app\customer\customer_result.h"
	$(GCC) "$(REPO)\src\app\customer\customer_result.c" -o "$(LOCOBJ)\Src\app\customer\customer_result.o"

$(LOCOBJ)\Src\app\menu\menu_result.o: "$(REPO)\src\app\menu\menu_result.c" "$(REPO)\inc\app\menu\menu_result.h"
	$(GCC) "$(REPO)\src\app\menu\menu_result.c" -o "$(LOCOBJ)\Src\app\menu\menu_result.o"


$(LOCOBJ)\Src\app\customer\picc_test.o: "$(REPO)\src\app\customer\picc_test.c" "$(REPO)\inc\app\customer\picc_test.h"
	$(GCC) "$(REPO)\src\app\customer\picc_test.c" -o "$(LOCOBJ)\Src\app\customer\picc_test.o"

$(LOCOBJ)\Src\app\protocol\iso8583_message_traits.o: "$(REPO)\src\app\protocol\iso8583_message_traits.c" "$(REPO)\inc\app\protocol\iso8583_message.h"
	$(GCC) "$(REPO)\src\app\protocol\iso8583_message_traits.c" -o "$(LOCOBJ)\Src\app\protocol\iso8583_message_traits.o"

$(LOCOBJ)\Src\app\protocol\tms_traits.o: "$(REPO)\src\app\protocol\tms_traits.c" "$(REPO)\inc\app\protocol\tms.h"
	$(GCC) "$(REPO)\src\app\protocol\tms_traits.c" -o "$(LOCOBJ)\Src\app\protocol\tms_traits.o"

$(LOCOBJ)\Src\app\tx\service_type.o: "$(REPO)\src\app\tx\service_type.c" "$(REPO)\inc\app\tx\service_type.h"
	$(GCC) "$(REPO)\src\app\tx\service_type.c" -o "$(LOCOBJ)\Src\app\tx\service_type.o"

$(LOCOBJ)\Src\app\tx\simcard_operator.o: "$(REPO)\src\app\tx\simcard_operator.c" "$(REPO)\inc\app\tx\simcard_operator.h"
	$(GCC) "$(REPO)\src\app\tx\simcard_operator.c" -o "$(LOCOBJ)\Src\app\tx\simcard_operator.o"

$(LOCOBJ)\Src\app\ui\text_alignment.o: "$(REPO)\src\app\ui\text_alignment.c" "$(REPO)\inc\app\ui\text_alignment.h"
	$(GCC) "$(REPO)\src\app\ui\text_alignment.c" -o "$(LOCOBJ)\Src\app\ui\text_alignment.o"

$(LOCOBJ)\Src\app\time\time_type.o: "$(REPO)\src\app\time\time_type.c" "$(REPO)\inc\app\time\time_type.h"
	$(GCC) "$(REPO)\src\app\time\time_type.c" -o "$(LOCOBJ)\Src\app\time\time_type.o"

$(LOCOBJ)\Src\app\tx\topup_type.o: "$(REPO)\src\app\tx\topup_type.c" "$(REPO)\inc\app\tx\topup_type.h"
	$(GCC) "$(REPO)\src\app\tx\topup_type.c" -o "$(LOCOBJ)\Src\app\tx\topup_type.o"

$(LOCOBJ)\Src\app\tx\tx_op_type.o: "$(REPO)\src\app\tx\tx_op_type.c" "$(REPO)\inc\app\tx\tx_op_type.h"
	$(GCC) "$(REPO)\src\app\tx\tx_op_type.c" -o "$(LOCOBJ)\Src\app\tx\tx_op_type.o"

$(LOCOBJ)\Src\app\tx\tx_status.o: "$(REPO)\src\app\tx\tx_status.c" "$(REPO)\inc\app\tx\tx_status.h"
	$(GCC) "$(REPO)\src\app\tx\tx_status.c" -o "$(LOCOBJ)\Src\app\tx\tx_status.o"

$(LOCOBJ)\Src\app\ui\utility_traits.o: "$(REPO)\src\app\ui\utility_traits.c" "$(REPO)\inc\app\ui\utility.h"
	$(GCC) "$(REPO)\src\app\ui\utility_traits.c" -o "$(LOCOBJ)\Src\app\ui\utility_traits.o"

$(LOCOBJ)\Src\app\time\week_day.o: "$(REPO)\src\app\time\week_day.c" "$(REPO)\inc\app\time\week_day.h"
	$(GCC) "$(REPO)\src\app\time\week_day.c" -o "$(LOCOBJ)\Src\app\time\week_day.o"

$(LOCOBJ)\Src\hal\card\response_of_picc.o: "$(REPO)\src\hal\card\response_of_picc.c" "$(REPO)\inc\hal\card\response_of_picc.h"
	$(GCC) "$(REPO)\src\hal\card\response_of_picc.c" -o "$(LOCOBJ)\Src\hal\card\response_of_picc.o"

$(LOCOBJ)\Src\hal\net\connection_type.o: "$(REPO)\src\hal\net\connection_type.c" "$(REPO)\inc\hal\net\connection_type.h"
	$(GCC) "$(REPO)\src\hal\net\connection_type.c" -o "$(LOCOBJ)\Src\hal\net\connection_type.o"

$(LOCOBJ)\Src\hal\device\hal_battery_traits.o: "$(REPO)\src\hal\device\hal_battery_traits.c" "$(REPO)\inc\hal\device\hal_battery.h"
	$(GCC) "$(REPO)\src\hal\device\hal_battery_traits.c" -o "$(LOCOBJ)\Src\hal\device\hal_battery_traits.o"

$(LOCOBJ)\Src\hal\device\hardware_specification.o: "$(REPO)\src\hal\device\hardware_specification.c" "$(REPO)\inc\hal\device\hardware_specification.h"
	$(GCC) "$(REPO)\src\hal\device\hardware_specification.c" -o "$(LOCOBJ)\Src\hal\device\hardware_specification.o"

$(LOCOBJ)\Src\hal\device\terminal_model.o: "$(REPO)\src\hal\device\terminal_model.c" "$(REPO)\inc\hal\device\terminal_model.h"
	$(GCC) "$(REPO)\src\hal\device\terminal_model.c" -o "$(LOCOBJ)\Src\hal\device\terminal_model.o"

$(LOCOBJ)\Src\hal\net\net_transport_proto.o: "$(REPO)\src\hal\net\net_transport_proto.c" "$(REPO)\inc\hal\net\net_transport_proto.h"
	$(GCC) "$(REPO)\src\hal\net\net_transport_proto.c" -o "$(LOCOBJ)\Src\hal\net\net_transport_proto.o"

$(LOCOBJ)\Src\hps\base\hps_status.o: "$(REPO)\src\hps\base\hps_status.c" "$(REPO)\inc\hps\base\hps_status.h"
	$(GCC_HPS) "$(REPO)\src\hps\base\hps_status.c" -o "$(LOCOBJ)\Src\hps\base\hps_status.o"

$(LOCOBJ)\Src\hps\base\hps_object_text.o: "$(REPO)\src\hps\base\hps_object_text.c" "$(REPO)\inc\hps\base\hps_object_text.h"
	$(GCC_HPS) "$(REPO)\src\hps\base\hps_object_text.c" -o "$(LOCOBJ)\Src\hps\base\hps_object_text.o"

$(LOCOBJ)\Src\hps\container\map.o: "$(REPO)\src\hps\container\map.c" "$(REPO)\inc\hps\container\map.h"
	$(GCC_HPS) "$(REPO)\src\hps\container\map.c" -o "$(LOCOBJ)\Src\hps\container\map.o"

$(LOCOBJ)\Src\hps\encoding\hps_bcd_traits.o: "$(REPO)\src\hps\encoding\hps_bcd_traits.c" "$(REPO)\inc\hps\encoding\hps_bcd.h"
	$(GCC_HPS) "$(REPO)\src\hps\encoding\hps_bcd_traits.c" -o "$(LOCOBJ)\Src\hps\encoding\hps_bcd_traits.o"

$(LOCOBJ)\Src\hps\memory\hps_allocator.o: "$(REPO)\src\hps\memory\hps_allocator.c" "$(REPO)\inc\hps\memory\hps_allocator.h"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_allocator.c" -o "$(LOCOBJ)\Src\hps\memory\hps_allocator.o"

$(LOCOBJ)\Src\hps\memory\hps_arena.o: "$(REPO)\src\hps\memory\hps_arena.c" "$(REPO)\inc\hps\memory\hps_arena.h"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_arena.c" -o "$(LOCOBJ)\Src\hps\memory\hps_arena.o"

$(LOCOBJ)\Src\hps\memory\hps_pool.o: "$(REPO)\src\hps\memory\hps_pool.c" "$(REPO)\inc\hps\memory\hps_pool.h"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_pool.c" -o "$(LOCOBJ)\Src\hps\memory\hps_pool.o"

$(LOCOBJ)\Src\hps\memory\hps_slab_pool.o: "$(REPO)\src\hps\memory\hps_slab_pool.c" "$(REPO)\inc\hps\memory\hps_slab_pool.h"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_slab_pool.c" -o "$(LOCOBJ)\Src\hps\memory\hps_slab_pool.o"

$(LOCOBJ)\Src\hps\net\hps_net_frame.o: "$(REPO)\src\hps\net\hps_net_frame.c" "$(REPO)\inc\hps\net\hps_net_frame.h"
	$(GCC_HPS) "$(REPO)\src\hps\net\hps_net_frame.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_frame.o"

$(LOCOBJ)\Src\hps\net\hps_net_media.o: "$(REPO)\src\hps\net\hps_net_media.c" "$(REPO)\inc\hps\net\hps_net_media.h"
	$(GCC_HPS) "$(REPO)\src\hps\net\hps_net_media.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_media.o"

$(LOCOBJ)\Src\hps\net\hps_net_proto.o: "$(REPO)\src\hps\net\hps_net_proto.c" "$(REPO)\inc\hps\net\hps_net_proto.h"
	$(GCC_HPS) "$(REPO)\src\hps\net\hps_net_proto.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_proto.o"

$(LOCOBJ)\Src\hps\net\hps_net_status.o: "$(REPO)\src\hps\net\hps_net_status.c" "$(REPO)\inc\hps\net\hps_net_status.h"
	$(GCC_HPS) "$(REPO)\src\hps\net\hps_net_status.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_status.o"

$(LOCOBJ)\Src\hps\sync\hps_lock_mode.o: "$(REPO)\src\hps\sync\hps_lock_mode.c" "$(REPO)\inc\hps\sync\hps_lock_mode.h"
	$(GCC_HPS) "$(REPO)\src\hps\sync\hps_lock_mode.c" -o "$(LOCOBJ)\Src\hps\sync\hps_lock_mode.o"

$(LOCOBJ)\Src\hps\time\hps_clock_ops.o: "$(REPO)\src\hps\time\hps_clock_ops.c" "$(REPO)\inc\hps\time\hps_clock_ops.h"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_clock_ops.c" -o "$(LOCOBJ)\Src\hps\time\hps_clock_ops.o"

$(LOCOBJ)\Src\hps\time\hps_interval_datetime.o: "$(REPO)\src\hps\time\hps_interval_datetime.c" "$(REPO)\inc\hps\time\hps_interval_datetime.h"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_interval_datetime.c" -o "$(LOCOBJ)\Src\hps\time\hps_interval_datetime.o"

$(LOCOBJ)\Src\hps\time\hps_timer_state.o: "$(REPO)\src\hps\time\hps_timer_state.c" "$(REPO)\inc\hps\time\hps_timer_state.h"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_timer_state.c" -o "$(LOCOBJ)\Src\hps\time\hps_timer_state.o"

$(LOCOBJ)\Src\hps\time\hps_weekday.o: "$(REPO)\src\hps\time\hps_weekday.c" "$(REPO)\inc\hps\time\hps_weekday.h"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_weekday.c" -o "$(LOCOBJ)\Src\hps\time\hps_weekday.o"

$(LOCOBJ)\Src\hps\ui\hps_input_mode.o: "$(REPO)\src\hps\ui\hps_input_mode.c" "$(REPO)\inc\hps\ui\hps_input_mode.h"
	$(GCC_HPS) "$(REPO)\src\hps\ui\hps_input_mode.c" -o "$(LOCOBJ)\Src\hps\ui\hps_input_mode.o"

$(LOCOBJ)\Src\hps\ui\hps_key.o: "$(REPO)\src\hps\ui\hps_key.c" "$(REPO)\inc\hps\ui\hps_key.h"
	$(GCC_HPS) "$(REPO)\src\hps\ui\hps_key.c" -o "$(LOCOBJ)\Src\hps\ui\hps_key.o"

$(LOCOBJ)\Src\hps\ui\hps_menu_result.o: "$(REPO)\src\hps\ui\hps_menu_result.c" "$(REPO)\inc\hps\ui\hps_menu_result.h"
	$(GCC_HPS) "$(REPO)\src\hps\ui\hps_menu_result.c" -o "$(LOCOBJ)\Src\hps\ui\hps_menu_result.o"

$(LOCOBJ)\Src\hps\ui\hps_rgb_color_traits.o: "$(REPO)\src\hps\ui\hps_rgb_color_traits.c" "$(REPO)\inc\hps\ui\hps_rgb_color.h"
	$(GCC_HPS) "$(REPO)\src\hps\ui\hps_rgb_color_traits.c" -o "$(LOCOBJ)\Src\hps\ui\hps_rgb_color_traits.o"

clean:
	@if exist "$(LOCOBJ)\sdk89\posapi_s80.h" del /q "$(LOCOBJ)\sdk89\posapi_s80.h"
	@if exist "$(LOCOBJ)\sdk89\posapi.h" del /q "$(LOCOBJ)\sdk89\posapi.h"
	@if exist "$(LOCOBJ)\CppInit.c" del /q "$(LOCOBJ)\CppInit.c"
	@if exist "$(LOCOBJ)" for /R "$(LOCOBJ)" %F in (*.o) do @del /q "%F"
	@if exist "$(LOCOBJ)\directories.stamp" del /q "$(LOCOBJ)\directories.stamp"
	@if exist "$(LOCOBJ)\$(NAME).elf" del /q "$(LOCOBJ)\$(NAME).elf"
	@if exist "$(LOCOBJ)\$(NAME).dasm" del /q "$(LOCOBJ)\$(NAME).dasm"
	@if exist "$(LOCOBJ)\$(NAME).map" del /q "$(LOCOBJ)\$(NAME).map"
	@if exist "$(LOCOBJ)\$(NAME).sys" del /q "$(LOCOBJ)\$(NAME).sys"
	@if exist "$(LOCOBJ)\$(NAME)($(VERSION)).bin" del /q "$(LOCOBJ)\$(NAME)($(VERSION)).bin"

$(LOCOBJ)\Src\app\config\business_setting.o: "$(REPO)\src\app\config\business_setting.c" "$(REPO)\inc\app\config\business_setting.h"
	$(GCC) "$(REPO)\src\app\config\business_setting.c" -o "$(LOCOBJ)\Src\app\config\business_setting.o"
$(LOCOBJ)\Src\app\config\terminal_configuration_server.o: "$(REPO)\src\app\config\terminal_configuration_server.c" "$(REPO)\inc\app\config\terminal_configuration_server.h"
	$(GCC) "$(REPO)\src\app\config\terminal_configuration_server.c" -o "$(LOCOBJ)\Src\app\config\terminal_configuration_server.o"
$(LOCOBJ)\Src\app\config\terminal_display_options.o: "$(REPO)\src\app\config\terminal_display_options.c" "$(REPO)\inc\app\config\terminal_display_options.h"
	$(GCC) "$(REPO)\src\app\config\terminal_display_options.c" -o "$(LOCOBJ)\Src\app\config\terminal_display_options.o"
$(LOCOBJ)\Src\app\config\terminal_options.o: "$(REPO)\src\app\config\terminal_options.c" "$(REPO)\inc\app\config\terminal_options.h"
	$(GCC) "$(REPO)\src\app\config\terminal_options.c" -o "$(LOCOBJ)\Src\app\config\terminal_options.o"
$(LOCOBJ)\Src\app\config\terminal_receipts_options.o: "$(REPO)\src\app\config\terminal_receipts_options.c" "$(REPO)\inc\app\config\terminal_receipts_options.h"
	$(GCC) "$(REPO)\src\app\config\terminal_receipts_options.c" -o "$(LOCOBJ)\Src\app\config\terminal_receipts_options.o"
$(LOCOBJ)\Src\app\config\terminal_sales_options.o: "$(REPO)\src\app\config\terminal_sales_options.c" "$(REPO)\inc\app\config\terminal_sales_options.h"
	$(GCC) "$(REPO)\src\app\config\terminal_sales_options.c" -o "$(LOCOBJ)\Src\app\config\terminal_sales_options.o"
$(LOCOBJ)\Src\app\config\terminal_tms_server.o: "$(REPO)\src\app\config\terminal_tms_server.c" "$(REPO)\inc\app\config\terminal_tms_server.h"
	$(GCC) "$(REPO)\src\app\config\terminal_tms_server.c" -o "$(LOCOBJ)\Src\app\config\terminal_tms_server.o"
$(LOCOBJ)\Src\app\config\turning_ratings_setting.o: "$(REPO)\src\app\config\turning_ratings_setting.c" "$(REPO)\inc\app\config\turning_ratings_setting.h"
	$(GCC) "$(REPO)\src\app\config\turning_ratings_setting.c" -o "$(LOCOBJ)\Src\app\config\turning_ratings_setting.o"
$(LOCOBJ)\Src\app\merchant\merchant.o: "$(REPO)\src\app\merchant\merchant.c" "$(REPO)\inc\app\merchant\merchant.h"
	$(GCC) "$(REPO)\src\app\merchant\merchant.c" -o "$(LOCOBJ)\Src\app\merchant\merchant.o"
$(LOCOBJ)\Src\app\time\date_time.o: "$(REPO)\src\app\time\date_time.c" "$(REPO)\inc\app\time\date_time.h"
	$(GCC) "$(REPO)\src\app\time\date_time.c" -o "$(LOCOBJ)\Src\app\time\date_time.o"
$(LOCOBJ)\Src\app\time\interval_date_time.o: "$(REPO)\src\app\time\interval_date_time.c" "$(REPO)\inc\app\time\interval_date_time.h"
	$(GCC) "$(REPO)\src\app\time\interval_date_time.c" -o "$(LOCOBJ)\Src\app\time\interval_date_time.o"
$(LOCOBJ)\Src\hal\device\device.o: "$(REPO)\src\hal\device\device.c" "$(REPO)\inc\hal\device\device.h"
	$(GCC) "$(REPO)\src\hal\device\device.c" -o "$(LOCOBJ)\Src\hal\device\device.o"
$(LOCOBJ)\Src\hal\device\lcd_information.o: "$(REPO)\src\hal\device\lcd_information.c" "$(REPO)\inc\hal\device\lcd_information.h"
	$(GCC) "$(REPO)\src\hal\device\lcd_information.c" -o "$(LOCOBJ)\Src\hal\device\lcd_information.o"
$(LOCOBJ)\Src\hal\net\net_endpoint.o: "$(REPO)\src\hal\net\net_endpoint.c" "$(REPO)\inc\hal\net\net_endpoint.h"
	$(GCC) "$(REPO)\src\hal\net\net_endpoint.c" -o "$(LOCOBJ)\Src\hal\net\net_endpoint.o"
$(LOCOBJ)\Src\hal\net\wl_status.o: "$(REPO)\src\hal\net\wl_status.c" "$(REPO)\inc\hal\net\mobile_link.h"
	$(GCC) "$(REPO)\src\hal\net\wl_status.c" -o "$(LOCOBJ)\Src\hal\net\wl_status.o"
$(LOCOBJ)\Src\hps\container\hps_bytes_view.o: "$(REPO)\src\hps\container\hps_bytes_view.c" "$(REPO)\inc\hps\container\hps_bytes_view.h"
	$(GCC_HPS) "$(REPO)\src\hps\container\hps_bytes_view.c" -o "$(LOCOBJ)\Src\hps\container\hps_bytes_view.o"
$(LOCOBJ)\Src\hps\container\hps_str_view.o: "$(REPO)\src\hps\container\hps_str_view.c" "$(REPO)\inc\hps\container\hps_str_view.h"
	$(GCC_HPS) "$(REPO)\src\hps\container\hps_str_view.c" -o "$(LOCOBJ)\Src\hps\container\hps_str_view.o"
$(LOCOBJ)\Src\hps\geometry\size.o: "$(REPO)\src\hps\geometry\size.c" "$(REPO)\inc\hps\geometry\size.h"
	$(GCC_HPS) "$(REPO)\src\hps\geometry\size.c" -o "$(LOCOBJ)\Src\hps\geometry\size.o"

$(LOCOBJ)\Src\hps\geometry\rectangle.o: "$(REPO)\src\hps\geometry\rectangle.c" "$(REPO)\inc\hps\geometry\rectangle.h"
	$(GCC_HPS) "$(REPO)\src\hps\geometry\rectangle.c" -o "$(LOCOBJ)\Src\hps\geometry\rectangle.o"
$(LOCOBJ)\Src\hps\i18n\hps_i18n_language.o: "$(REPO)\src\hps\i18n\hps_i18n_language.c" "$(REPO)\inc\hps\i18n\hps_i18n.h"
	$(GCC_HPS) "$(REPO)\src\hps\i18n\hps_i18n_language.c" -o "$(LOCOBJ)\Src\hps\i18n\hps_i18n_language.o"
$(LOCOBJ)\Src\hps\memory\hps_mempool_stats.o: "$(REPO)\src\hps\memory\hps_mempool_stats.c" "$(REPO)\inc\hps\memory\hps_mempool_stats.h"
	$(GCC_HPS) "$(REPO)\src\hps\memory\hps_mempool_stats.c" -o "$(LOCOBJ)\Src\hps\memory\hps_mempool_stats.o"
$(LOCOBJ)\Src\hps\net\hps_net_endpoint.o: "$(REPO)\src\hps\net\hps_net_endpoint.c" "$(REPO)\inc\hps\net\hps_net_endpoint.h"
	$(GCC_HPS) "$(REPO)\src\hps\net\hps_net_endpoint.c" -o "$(LOCOBJ)\Src\hps\net\hps_net_endpoint.o"
$(LOCOBJ)\Src\hps\time\hps_timer_snapshot.o: "$(REPO)\src\hps\time\hps_timer_snapshot.c" "$(REPO)\inc\hps\time\hps_timer_snapshot.h"
	$(GCC_HPS) "$(REPO)\src\hps\time\hps_timer_snapshot.c" -o "$(LOCOBJ)\Src\hps\time\hps_timer_snapshot.o"
$(LOCOBJ)\Src\hps\ui\hps_input_spec.o: "$(REPO)\src\hps\ui\hps_input_spec.c" "$(REPO)\inc\hps\ui\hps_input_spec.h"
	$(GCC_HPS) "$(REPO)\src\hps\ui\hps_input_spec.c" -o "$(LOCOBJ)\Src\hps\ui\hps_input_spec.o"
