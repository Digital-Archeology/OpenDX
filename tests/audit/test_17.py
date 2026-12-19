#!/usr/bin/env python3
import os, shlex, subprocess, tempfile
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/uipp/dxl/query.c').read_text(encoding='latin-1')
parts = []
for a,b in [('static DXLError copy_quoted_value', 'DXLError\nDXLGetInputString')]:
    start = s.index(a)
    parts.append(s[start:s.index(b,start)])
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)
    (p/'test.c').write_text('#include <assert.h>\n#include <string.h>\ntypedef int DXLError;\n#define OK 1\n#define ERROR 0\n' + '\n'.join(parts) + '\nint main(void) {char b[32];\n assert(copy_quoted_value("\\"hello world\\"",sizeof(b),b)==OK);\n assert(!strcmp(b,"hello world"));\n assert(copy_quoted_value("\\"hello world\\"",3,b)==ERROR);\n assert(copy_quoted_value("\\"\\"",sizeof(b),b)==OK && !*b);\n return 0;}\n')
    subprocess.run([os.environ.get('CC','cc'),*shlex.split(os.environ.get('CFLAGS','')),'-std=gnu99','-Wall','-Wextra',str(p/'test.c'),'-o',str(p/'test'),*[]], check=True)
    subprocess.run([str(p/'test')], check=True)
