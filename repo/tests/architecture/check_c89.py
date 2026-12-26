"""Compile the SDK-independent NMAKE sources and partially link each configuration."""
from pathlib import Path
import os
import re
import subprocess
import tempfile

os.chdir(Path(__file__).resolve().parents[2])
monitor = Path("../brand_monitor/monitor_platform")
rules = "\n".join(p.read_text() for p in [monitor/"makefile", *monitor.glob("*.mk"), *Path(".").glob("*/*/*.mk")])
rules = rules.replace("$(REPO)", ".")
commands = re.findall(r'\$\((GCC(?:_\w+)?)\)[^\n]*?"\.\\([^"]+\.c)"', rules)
portable_pal = {"pal_model.c", "pal_terminal_capabilities.c"}
sources = [(cc, Path(name.replace(chr(92), "/"))) for cc, name in commands]
if not sources:
    raise RuntimeError("NMAKE C rules not found")
for mode in ("RELEASE", "POS_DEBUG_FOLLOWUP"):
    with tempfile.TemporaryDirectory() as tmp:
        objects = []
        for cc, src in sources:
            if cc == "GCC_PAL" and src.name not in portable_pal:
                continue
            obj = Path(tmp) / ("%d.o" % len(objects))
            flags = ["-std=c89", "-pedantic-errors", "-Iinc", "-fcommon", "-D" + mode + "=1"]
            if cc in ("GCC_HPS", "GCC_C89", "GCC_CORE"):
                flags.extend(["-Wall", "-Wextra", "-Werror"])
            if cc in ("GCC_HPS", "GCC_C89"):
                flags.extend(["-ffreestanding", "-fno-builtin"])
            subprocess.run([os.getenv("CC", "gcc"), *flags, "-c", src, "-o", obj], check=True)
            objects.append(obj)
        subprocess.run(["ld", "-r", *objects, "-o", Path(tmp) / "host.o"], check=True)
        print(mode, len(objects), "compiled and partially linked,", len(sources)-len(objects), "SDK units skipped")
