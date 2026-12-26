#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
mkdir "$d/gcc" "$d/sdk" "$d/sdk89"
echo '#include_next <limits.h>' > "$d/gcc/limits.h"
printf '#include <limits.h>\n#include "posapi_s80.h"\n' > "$d/sdk/posapi.h"
cat > "$d/sdk/posapi_s80.h" <<'H'
typedef enum { FIRST = 1, SECOND, /* keep */ } A;
enum mode { THIRD = 3, FOURTH, // trailing
};
#define LABEL "enum { A, }"
H
cat > "$d/test.c" <<'C'
#include <posapi.h>
#if INT_MAX != __INT_MAX__ || UCHAR_MAX != 255 || CHAR_BIT != 8 || USHRT_MAX != 65535
#error Invalid limits
#endif
int main(void) {
    return SECOND != 2 || FOURTH != 4 || LABEL[8] != ',' ||
           UINT_MAX != (unsigned int)-1 || ULONG_MAX != (unsigned long)-1;
}
C
for h in posapi.h posapi_s80.h; do
    node -e 'var fs=require("fs"), prep=require("./../brand_monitor/monitor_platform/prepare_cppinit.js").header;fs.writeFileSync(process.argv[2],prep(fs.readFileSync(process.argv[1],"latin1")),"latin1")' "$d/sdk/$h" "$d/sdk89/$h"
done
taildir=../brand_monitor/monitor_platform/limits-tail
for mode in POS_DEBUG_FOLLOWUP RELEASE; do
    set -- -std=c89 -pedantic-errors -nostdinc -isystem "$d/gcc" "-D$mode=1" "$d/test.c"
    if gcc "$@" -idirafter "$d/sdk" -fsyntax-only 2>"$d/errors"; then exit 1; fi
    grep limits.h "$d/errors" >/dev/null
    if gcc "$@" -I"$d/sdk" -idirafter "$taildir" -fsyntax-only 2>"$d/errors"; then exit 1; fi
    grep 'comma' "$d/errors" >/dev/null
    gcc "$@" -idirafter "$d/sdk89" -idirafter "$d/sdk" -idirafter "$taildir" -o "$d/probe"
    "$d/probe"
    echo "PASS $mode include_next and SDK enums"
done
