#!/usr/bin/env python3
import os, shlex, subprocess, tempfile
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/dxmods/select.c').read_text(encoding='latin-1')
parts = []
for a,b in [('static int int_compare', 'static int str_compare')]:
    start = s.index(a)
    parts.append(s[start:s.index(b,start)])
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)
    (p/'test.c').write_text('#include <assert.h>\n#include <limits.h>\n' + '\n'.join(parts) + '\nint main(void){int a=INT_MIN,b=INT_MAX;assert(int_compare(&a,&b)<0);assert(int_compare(&b,&a)>0);assert(int_compare(&b,&b)==0);return 0;}\n')
    subprocess.run([os.environ.get('CC','cc'),*shlex.split(os.environ.get('CFLAGS','')),'-std=gnu99','-Wall','-Wextra',str(p/'test.c'),'-o',str(p/'test'),*[]], check=True)
    subprocess.run([str(p/'test')], check=True)
