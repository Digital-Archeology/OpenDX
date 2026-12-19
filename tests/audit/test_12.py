#!/usr/bin/env python3
import os, shlex, subprocess, tempfile
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/libdx/stats.c').read_text(encoding='latin-1')
parts = []
for a,b in [('static double determinant(double *a, int rank)\n{', '#define scalar_stats'), ('#define matrND_conv(type)', '#define type_det(type)')]:
    start = s.index(a)
    parts.append(s[start:s.index('\n}',start)+2] if a.startswith('static double determinant') else s[start:s.index(b,start)])
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)
    (p/'test.c').write_text('#include <stdlib.h>\n#include <assert.h>\ntypedef void *Pointer;\n#define DXAllocateLocal malloc\n#define DXFree free\n#define double_det determinant\n' + '\n'.join(parts) + '\nmatrND_conv(double)\nint main(void) {\n double a[50]={0}; float out[2]; int i;\n for(i=0;i<5;i++){a[i*5+i]=1; a[25+i*5+i]=2;}\n doublemND_conv(a,2,5,out); assert(out[0]==1 && out[1]==32);\n return 0;\n}\n')
    subprocess.run([os.environ.get('CC','cc'),*shlex.split(os.environ.get('CFLAGS','')),'-std=gnu99','-Wall','-Wextra',str(p/'test.c'),'-o',str(p/'test'),*[]], check=True)
    subprocess.run([str(p/'test')], check=True)
