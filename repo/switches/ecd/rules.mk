$(LOCOBJ)\Src\app\ecd\ecd_iso8583_profile.o: "$(REPO)\src\app\ecd\ecd_iso8583_profile.c" "$(REPO)\inc\app\ecd\ecd_iso8583_profile.h" $(ISO8583_HEADERS)
	$(GCC_CORE) "$(REPO)\src\app\ecd\ecd_iso8583_profile.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_iso8583_profile.o"
$(LOCOBJ)\Src\app\ecd\ecd_switch_codec.o: "$(REPO)\src\app\ecd\ecd_switch_codec.c" "$(REPO)\inc\app\ecd\ecd_switch_codec.h" "$(REPO)\inc\app\ecd\ecd_iso8583_profile.h" $(ISO8583_HEADERS) "$(REPO)\inc\app\ecd\ecd_txn_dto_limits_e.h" "$(REPO)\inc\app\ecd\ecd_tlv.h" $(HPS_MSG_HEADERS) "$(REPO)\inc\service\payment_switch.h"
	$(GCC_CORE) "$(REPO)\src\app\ecd\ecd_switch_codec.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_switch_codec.o"
$(LOCOBJ)\Src\app\ecd\ecd_tlv.o: "$(REPO)\src\app\ecd\ecd_tlv.c" "$(REPO)\inc\app\ecd\ecd_txn_dto_limits_e.h" "$(REPO)\inc\app\ecd\ecd_tlv.h"
	$(GCC_CORE) "$(REPO)\src\app\ecd\ecd_tlv.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_tlv.o"
$(LOCOBJ)\Src\app\ecd\ecd_transaction_dto.o: "$(REPO)\src\app\ecd\ecd_transaction_dto.c" "$(REPO)\inc\app\ecd\ecd_txn_dto_limits_e.h" "$(REPO)\inc\app\ecd\ecd_tlv.h"
	$(GCC_CORE) "$(REPO)\src\app\ecd\ecd_transaction_dto.c" -o "$(LOCOBJ)\Src\app\ecd\ecd_transaction_dto.o"
$(LOCOBJ)\Src\app\protocol\monitor_ecd_bridge.o: "$(REPO)\src\app\protocol\monitor_ecd_bridge.c" "$(REPO)\inc\hps\memory\hps_byte_buffer.h" "$(REPO)\inc\app\crypto\des_block.h" "$(REPO)\inc\pal\monitor\pal_system.h" "$(REPO)\inc\app\protocol\monitor_ecd_bridge.h" "$(REPO)\inc\app\ecd\ecd_iso8583_profile.h" "$(REPO)\inc\app\config\terminal_config.h" "$(REPO)\inc\app\ecd\ecd_txn_dto_limits_e.h" "$(REPO)\inc\app\ecd\ecd_tlv.h" $(HPS_MSG_HEADERS) "$(REPO)\inc\service\payment_switch.h" "$(REPO)\inc\app\ecd\ecd_switch_codec.h"
	$(GCC) "$(REPO)\src\app\protocol\monitor_ecd_bridge.c" -o "$(LOCOBJ)\Src\app\protocol\monitor_ecd_bridge.o"
$(LOCOBJ)\Src\app\ecd\txn_op_type.o: "$(REPO)\src\app\ecd\txn_op_type.c" "$(REPO)\inc\app\ecd\txn_op_type.h"
	$(GCC) "$(REPO)\src\app\ecd\txn_op_type.c" -o "$(LOCOBJ)\Src\app\ecd\txn_op_type.o"

