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
end = source.index("\n}", start)
body = source[start:end]
# Extract the actual guard immediately after the temporary directory lookup.
# Keep the search inside this function, not a later temporary-file helper.
guard = re.search(
    r"const char \*tmpdir\s*=\s*theDXApplication->getTmpDirectory\(\);"
    r"\s*(if\s*\([^;]+?\)\s*return\s+[^;]+;)",
    body,
)
assert guard, "missing temporary-directory guard"

with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp, "test.cc")
    path.write_text(
        "#include <cstddef>\n"
        "char* probe(const char* tmpdir) {\n"
        + guard.group(1)
        + "\nstatic char nonempty; return &nonempty;}\n"
        "int main() {\n"
        "    if (probe(nullptr) != nullptr) return 1;\n"
        '    if (probe("") != nullptr) return 2;\n'
        '    if (probe("/tmp") == nullptr) return 3;\n'
        "    return 0;\n"
        "}\n"
    )
    exe = Path(tmp, "test")
    subprocess.run(shlex.split(os.environ.get("CXX", "c++"))
                   + ["-std=c++14", "-pedantic-errors", str(path), "-o", str(exe)],
                   check=True)
    subprocess.run([str(exe)], check=True)
