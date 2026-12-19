#!/usr/bin/env python3
"""Exercise the actual C++ mode selection in both configure inputs."""
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
BEGIN = "# OpenDX C++ compatibility mode (begin)."
END = "# OpenDX C++ compatibility mode (end)."


def get_block(name):
    text = (ROOT / name).read_text(encoding="latin-1")
    return text.split(BEGIN, 1)[1].split(END, 1)[0]


block = get_block("configure")
assert block == get_block("configure.ac"), "configure and configure.ac differ"
cxx = shlex.split(os.environ.get("CXX", "c++"))
probe = "#define byte signed char\n#include <iostream>\nint main() {}\n"

with tempfile.TemporaryDirectory() as tmp:
    # A wrapper emulates compiler defaults independently of the installed
    # compiler's real default. Explicit user options may override it.
    wrapper = Path(tmp, "cxx")

    def select(default, flags="-O1", cppflags="", extra="", gxx="yes"):
        wrapper.write_text("#!/bin/sh\nexec " + shlex.join(cxx)
                           + " -std=" + default + ' "$@"\n')
        wrapper.chmod(0o755)
        env = dict(os.environ, CXX=shlex.quote(str(wrapper)) + extra,
                   CXXFLAGS=flags, CPPFLAGS=cppflags, GXX=gxx)
        result = subprocess.run(
            ["sh", "-c", "exec 5>/dev/null\n" + block
             + '\nprintf "%s\\n" "$CXXFLAGS"'],
            env=env, text=True, check=True, stdout=subprocess.PIPE,
        )
        # A successful selection prints a notice followed by CXXFLAGS.
        return result.stdout.splitlines()[-1]

    flags = select("gnu++17")
    assert flags == "-O1 -std=gnu++14", flags
    subprocess.run([str(wrapper), *shlex.split(flags), "-x", "c++",
                    "-fsyntax-only", "-"], input=probe, text=True, check=True)

    assert select("gnu++14") == "-O1"
    assert select("gnu++98") == "-O1"
    assert select("gnu++20", "-g -std=c++11") == "-g -std=c++11"
    assert select("gnu++17", "-g -std=gnu++17") == "-g -std=gnu++17"
    assert select("gnu++17", cppflags="-std=c++14") == "-O1"
    assert select("gnu++17", extra=" -std=c++14") == "-O1"
    assert select("gnu++17", "-O1 -ansi") == "-O1 -ansi"
    assert select("gnu++17", gxx="no") == "-O1"
