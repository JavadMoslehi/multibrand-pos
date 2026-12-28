# Monitor C build

Run Rebuild All for Debug and Release after changing compiler modes. All C
recipes in brand_monitor/build_system/common/toolchain.mk use -std=c89 -pedantic-errors.
The optional C99 and C++ compatibility tests do not select the firmware dialect.
The platform integer provider still relies on compiler support for widths
unavailable in ISO C90, including 64-bit values on 32-bit ARM.

From repo on Linux with GCC, binutils and Python 3, run

    python3 tests/architecture/check_c89.py
    sh tests/architecture/check.sh
    sh tests/architecture/check_core.sh
    sh tests/architecture/check_cstr_migration.sh
    sh tests/ui/check_rectangle.sh
    sh tests/ui/check_amount.sh
    sh tests/values/check.sh
    sh tests/run_venon.sh

The partial host link permits unresolved SDK references. The 30 vendor-dependent
PAL units and external CppInit.c require the PAX SDK for a full firmware build.

The Windows build uses cscript.exe (Windows Script Host with JScript and
ADODB.Stream) to remove line comments from the external CppInit.c in a
configuration-specific build copy. The SDK file is read only. The copy
is compiled with the same strict C89 flags as PAL. Clean deletes the copy.
Run sh tests/architecture/check_cppinit.sh with Node.js and GCC to test the
conversion logic on a host. This does not exercise Windows COM or the PAX SDK.

For PAX Monitor the same script generates posapi.h and posapi_s80.h in
the configuration's sdk89 directory. It removes line comments and trailing
enum commas without changing the installed SDK. Regenerate with Rebuild All.
The final limits-tail directory supplies integer limits from GCC predefined
macros if the toolchain wrapper's include_next cannot find a target header.
Run sh tests/architecture/check_sdk_headers.sh for the simulated SDK tests.
