"""The one place that knows how trtos C code is compiled and linked. Imported by trtos-image's build.py.
    from trtos_flags import cc, SHARED, PROGRAM, STATIC"""
import subprocess, sys

CC = ["clang", "--target=wasm32", "-O2", "-nostdlib", "-ffreestanding", "-matomics", "-mbulk-memory", "-Wall"]
MEM = ["-Wl,--import-memory", "-Wl,--shared-memory", "-Wl,--max-memory=16777216", "-Wl,--no-entry"]
SHARED = ["-fPIC", "-shared", *MEM]                                         # a library: lib<name>.so
PROGRAM = ["-fPIC", "-Wl,-pie", "-Wl,--experimental-pic", *MEM]             # a program that finds its libraries at run time
STATIC = MEM                                                                # one self-contained file

def cc(include_dirs, *args):   # wasm-ld warns on every shared library that the format is "not yet stable"; say nothing else is wrong
    cmd = CC + [x for d in include_dirs for x in ("-I", str(d))] + [str(a) for a in args]
    run = subprocess.run(cmd, capture_output=True, text=True)
    sys.stderr.write("".join(l + "\n" for l in run.stderr.splitlines() if "is not yet stable" not in l))
    if run.returncode: sys.exit(run.returncode)
