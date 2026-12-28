# Monitor Sxx SDK profile. Terminal capabilities are detected at runtime.
POSLIBDIR = $(SDKDIRECTORY)\postype\Sxx
POSLIB = s80api
STARTUP = $(POSLIBDIR)\init_s80.s
SCRIPT = $(POSLIBDIR)\mldscript_s80
MODEL_DEFINE = -D_S80_POS
MODEL_HEADER = posapi_s80.h
BIN_TYPE = PAX-S80-MAPP
CPU = -msoft-float -mlittle-endian
