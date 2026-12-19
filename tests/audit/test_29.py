#!/usr/bin/env python3
# Compile and exercise the actual empty-directory return statement.
from pathlib import Path
import os
import re
import shlex
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
source = (root / "src/uipp/dxuilib/EditorWindow.C").read_text(encoding="latin-1")
start = source.index("char* EditorWindow::createNetFileFromSelection(")
body = source[start:source.index("    if (tmpdir[tmpdirlen-1]", start)]
guard = re.search(r"^\s*if \(!tmpdirlen\) return [^;]+;", body, re.M)
assert guard, "missing empty-directory guard"
defines = (root / "src/uipp/base/defines.h").read_text(encoding="latin-1")
boolean = re.search(r"typedef unsigned char boolean;", defines).group()
false = re.search(r"^#define FALSE[^\n]+", defines, re.M).group()
nul = re.search(r"^#define\s+NUL\(type\)[^\n]+\n[^\n]+", defines, re.M).group()
with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp, "test.cc")
    path.write_text(boolean + "\n" + false + "\n" + nul + "\n"
                    "char* probe(int tmpdirlen) {" + guard.group()
                    + "\nstatic char nonempty; return &nonempty;}\n"
                    "int main() {return probe(0) != 0 || probe(1) == 0;}\n")
    exe = Path(tmp, "test")
    subprocess.run(shlex.split(os.environ.get("CXX", "c++"))
                   + ["-std=c++14", "-pedantic-errors", str(path), "-o", str(exe)],
                   check=True)
    subprocess.run([str(exe)], check=True)
