"""Read the shared Monitor definitions without invoking a build backend.

Only plain assignments, ordered object lists and one compiler recipe per object
are supported. Reject unknown syntax rather than dropping a translation unit.
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

COMMON = Path(__file__).resolve().parent
PLATFORM = COMMON.parents[1] / "monitor_platform"
REPO = COMMON.parents[2] / "repo"
PREP = PLATFORM / "prepare_cppinit.js"
MACRO = re.compile(r"\$\((\w+)\)")


def profile_files(device, switch):
    for name in (device, switch):
        if not re.fullmatch(r"[a-zA-Z0-9_-]+", name):
            raise ValueError("Invalid profile name: " + name)
    sw = REPO / "switches" / switch
    return [COMMON / "devices" / (device + ".mk"), COMMON / "toolchain.mk",
            COMMON / "objects.mk", sw / "target.mk", COMMON / "compile.mk", sw / "rules.mk"]


def read_definitions(paths):
    variables, recipes = {}, {}
    for file in paths:
        text = file.read_text(encoding="utf-8-sig").replace("\\\n", " ")
        target = None
        for line in text.splitlines():
            if not line.strip() or line.lstrip().startswith("#"):
                continue
            if line.startswith("\t"):
                if not target or target in recipes:
                    raise ValueError(f"{file}: unexpected recipe: {line}")
                recipes[target] = line.strip()
                target = None
            elif line.startswith("$(LOCOBJ)") and ":" in line:
                target = line.split(":", 1)[0]
            elif re.match(r"^\w+\s*=", line):
                key, value = line.split("=", 1)
                variables[key.strip()] = value.strip()
            else:
                raise ValueError(f"{file}: unsupported declaration: {line}")
    units, seen = [], set()
    for group in ("DEVICE_OBJ", "COMMON_OBJ", "SWITCH_OBJ"):
        for target in variables[group].split():
            command = recipes.pop(target, "")
            match = re.fullmatch(r'\$\((GCC\w*|ASM)\)(.*?) "([^"]+)" -o "([^"]+)"', command)
            if not match or match[4] != target:
                raise ValueError("Missing or invalid recipe for " + target)
            name = target.split("\\")[-1]
            if name.lower() in seen or not re.fullmatch(r"[\w.-]+\.o", name):
                raise ValueError("Ambiguous object name: " + name)
            seen.add(name.lower())
            units.append((name, match[1], match[3], match[2].strip()))
    if recipes:
        raise ValueError("Objects missing from link order: " + str(list(recipes)))
    return variables, units


def tool(directory, name):
    # Older Python on Windows skips PATHEXT for fully qualified names.
    if os.name == "nt" and os.path.dirname(name) and not Path(name).suffix:
        name += ".exe"
    search = os.environ.get("PATH", "")
    if directory:
        search = str(directory) + os.pathsep + search
    path = shutil.which(name, path=search)
    if not path:
        raise ValueError("Required tool not found: " + name)
    return Path(path).absolute().as_posix()


def emit(*fields):
    line = "|".join(str(f) for f in fields)
    if any(c in line for c in ";\r\n") or line.count("|") != len(fields)-1:
        raise ValueError("Unsupported delimiter in build path")
    print(line)


def prepare(src, dest):
    src, dest = Path(src), Path(dest)
    dest.parent.mkdir(parents=True, exist_ok=True)
    if os.name == "nt":
        command = [Path(os.environ["SystemRoot"]) / "System32/cscript.exe",
                   "//nologo", PREP, src, dest]
        if src.suffix == ".h":
            command.append("header")
    else:
        script = """const fs=require("fs"),f=require(process.argv[1]);
const input=fs.readFileSync(process.argv[2],"latin1");
fs.writeFileSync(process.argv[3],(process.argv[2].endsWith(".h")?f.header:f)(input),"latin1");"""
        command = ["node", "-e", script, PREP, src, dest]
    subprocess.run(command, check=True)


def run(args):
    watch = profile_files(args.device, args.switch)
    variables, units = read_definitions(watch)
    out = Path(args.out).resolve()
    host = args.kind == "host"
    sdk = args.sdk if args.sdk != "auto" else os.getenv("SDKDIRECTORY", r"C:\PaxPayPro2014")
    cfg = args.config.upper()
    variables["BUILD_DEFINE"] = variables[cfg + "_DEFINE"]
    # Substitute file-system paths after tokenising. A path with spaces is one argument.
    paths = dict(REPO=REPO.as_posix(), DEVICE_DIR=PLATFORM.as_posix(),
                 SDKDIRECTORY=Path(sdk).resolve().as_posix(), LOCOBJ=out.as_posix())

    def expand(value, depth=0):
        if depth > 12:
            raise ValueError("Recursive toolchain variable")
        def substitute(m):
            name = m[1]
            return m[0] if name in paths else expand(variables[name], depth+1)
        return MACRO.sub(substitute, value)

    def words(value):
        parts = expand(value).replace("\\", "/").replace('"', "").split()
        return [MACRO.sub(lambda m: paths[m[1]], word) for word in parts]

    def get(name):
        value, = words("$(" + name + ")")
        return value

    name = get("NAME")
    suffix = get("VERSION_BASE") + "." + get(cfg + "_SUFFIX")
    binary = f"{name}({suffix}).bin"
    if host:
        compiler = tool("", os.getenv("CC", "gcc"))
        linker = tool("", os.getenv("LD", "ld"))
        outputs = [name + "-host.o"]
    else:
        bindir = get("GCCBIN")
        compiler = tool(bindir, get("CC_TOOL"))
        linker = tool(bindir, get("LD_TOOL"))
        readelf = tool(bindir, get("READ_TOOL"))
        objdump = tool(bindir, get("DUMP_TOOL"))
        elftobin = tool(bindir, os.getenv("ELFTOBIN", "elftobin"))
        outputs = [name + ext for ext in (".elf", ".map", ".sys", ".dasm")] + [binary]
        libraries = words(variables["LIBS"])
        dependencies = [get("SCRIPT"), *[a for a in libraries if a.endswith(".a")]]
        for flag in words(variables["LINK"]):
            if flag.startswith("-L"):
                directory = out / flag[2:]
                archive = directory / ("lib" + get("POSLIB") + ".a")
                if archive.is_file():
                    dependencies.append(archive.as_posix())
                    break
        for file in dependencies:
            if not Path(file).is_file():
                raise ValueError("Missing Monitor SDK input: " + file)
        if args.action == "emit":
            emit("sdk", paths["SDKDIRECTORY"])
            for file in dependencies + [linker, readelf, objdump, elftobin]:
                emit("linkdep", file)
            for header in ("posapi.h", get("MODEL_HEADER")):
                emit("header", header, paths["SDKDIRECTORY"] + "/include/" + header)
            emit("startup", get("GCCDIR") + "/lib/CppInit.c")

    if args.action == "emit":
        for f in watch + [Path(__file__).resolve(), PREP]:
            emit("watch", f.as_posix())
        emit("outputs", *outputs)

    objects = []
    for obj, profile, source, extra in units:
        src, = words(source)
        if host:
            if profile == "ASM" or (profile == "GCC_PAL" and
                    obj not in ("pal_model.o", "pal_terminal_capabilities.o")):
                continue
            flags = [get("BUILD_DEFINE"), "-std=c89", "-pedantic-errors", "-fcommon",
                     "-I" + paths["REPO"] + "/inc", "-c"]
            if profile in ("GCC_C89", "GCC_HPS", "GCC_CORE"):
                flags.extend(["-Wall", "-Wextra", "-Werror"])
            if profile in ("GCC_HPS", "GCC_C89"):
                flags.extend(["-ffreestanding", "-fno-builtin"])
        else:
            flags = words(variables[profile] + " " + extra)[1:]
        if obj != "CppInit.o" and not Path(src).is_file():
            raise ValueError("Missing source: " + src)
        objects.append(obj)
        if args.action == "emit":
            emit("unit", obj, profile, src, compiler, *flags)
    if args.action != "finish":
        return

    def execute(argv, report=None):
        if report:
            with (out / report).open("wb") as stream:
                subprocess.run(argv, cwd=out, check=True, stdout=stream)
        else:
            subprocess.run(argv, cwd=out, check=True)

    # A converter returning success without writing must not leave a stale image.
    for artifact in outputs:
        (out / artifact).unlink(missing_ok=True)
    # Keep object basenames and order. The original linker script names startup objects.
    if host:
        execute([linker, "-r", "-o", outputs[0], *objects])
    else:
        os.environ["PATH"] = bindir + os.pathsep + os.environ.get("PATH", "")
        elf = outputs[0]
        execute([linker, *words(variables["LINK"])[1:], "-o", elf, *objects, *libraries])
        execute([readelf, "-a", elf], outputs[2])
        execute([objdump, "-D", "-S", elf], outputs[3])
        execute([elftobin, elf, binary, get("BIN_TYPE")])
    for f in outputs:
        if not (out / f).is_file() or not (out / f).stat().st_size:
            raise ValueError("Output not created: " + f)


if __name__ == "__main__":
    try:
        if sys.argv[1:2] == ["prepare"]:
            prepare(*sys.argv[2:])
        else:
            parser = argparse.ArgumentParser()
            parser.add_argument("action", choices=["emit", "finish"])
            parser.add_argument("config", choices=["Debug", "Release"])
            parser.add_argument("device")
            parser.add_argument("switch")
            parser.add_argument("out")
            parser.add_argument("sdk")
            parser.add_argument("kind", choices=["firmware", "host"])
            run(parser.parse_args())
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit("Monitor build: " + str(error))
