#ifndef APP_TERMINAL_MANAGEMENT_H
#define APP_TERMINAL_MANAGEMENT_H

#include <base/types.h>
#include <hps/base/hps_bool.h>


typedef struct terminal_management_s {
	u8 updating_mode;
	bool do_printing;
	/*-------------------------------*/
	bool force_disconnect;
	bool connect_to_management;
} terminal_management_t;

terminal_management_t terminal_management_value(u8 updating_mode, bool do_printing, bool force_disconnect, bool connect_to_management);

#define TERMINAL_MANAGEMENT_RVALUE(updating_mode, do_printing, force_disconnect, connect_to_management) \
	terminal_management_value(updating_mode, do_printing, force_disconnect, connect_to_management)



#endif
