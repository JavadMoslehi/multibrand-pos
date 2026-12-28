# The vendor linker consumes individual, specifically named .o files.
# plan.py resolves the GCC 4.1 binaries from this SDK instead of probing host cc.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(PAX_SDK "auto" CACHE STRING "PaxPayPro2014 root, or auto for SDKDIRECTORY")
set(POS_DEVICE "pax_monitor" CACHE STRING "Monitor device profile")
set(POS_SWITCH "ecd" CACHE STRING "Acquirer under repo/switches")
