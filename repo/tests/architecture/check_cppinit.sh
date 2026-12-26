#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
printf '// \265\367\323\303\r\n#ifdef _S80_POS // startup\r\n' > "$d/raw.c"
cat >> "$d/raw.c" <<'C'
/* inline // marker */ 
const char *url = "test://host";
int startup(void) { return url[5] == '/' ? 0 : 1; } // end
#endif // _S80_POS
int main(void) { return startup(); }
C
node -e 'var fs=require("fs"), strip=require("./../brand_monitor/monitor_platform/prepare_cppinit.js"); fs.writeFileSync(process.argv[2],strip(fs.readFileSync(process.argv[1],"latin1")),"latin1")' "$d/raw.c" "$d/CppInit.c"
for mode in POS_DEBUG_FOLLOWUP RELEASE; do
    set -- -std=c89 -pedantic-errors -D_S80_POS "-D$mode=1"
    if gcc "$@" -fsyntax-only "$d/raw.c" 2>/dev/null; then exit 1; fi
    gcc "$@" "$d/CppInit.c" -o "$d/probe"
    "$d/probe"
    echo "PASS $mode C89 startup"
done
