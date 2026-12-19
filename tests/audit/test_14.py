#!/usr/bin/env python3
import os, shlex, subprocess, tempfile
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/libdx/stats.c').read_text(encoding='latin-1')
parts = []
for a,b in [('struct stats {', '/* to handle composite fields'), ('#define DET2D(a)', '#define DET3D(a)'), *([('static void add_moment', '#define scalar_stats')] if 'static void add_moment' in s else []), ('#define matr2D_stats', '#define matr3D_stats')]:
    start = s.index(a)
    parts.append(s[start:s.index(b,start)])
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)
    (p/'test.c').write_text('#include <assert.h>\ntypedef unsigned char ubyte;\ntypedef void *ICH;\nstatic int DXIsElementInvalidSequential(ICH p,int i){return 0;}\n' + '\n'.join(parts) + '\nmatr2D_stats(ubyte,0,255)\nint main(void){ubyte a[]={0,1,1,0}; struct stats s={0}; ubytem2D_stat(a,1,&s,0); assert(s.min==-1 && s.max==-1);return 0;}\n')
    subprocess.run([os.environ.get('CC','cc'),*shlex.split(os.environ.get('CFLAGS','')),'-std=gnu99','-Wall','-Wextra',str(p/'test.c'),'-o',str(p/'test'),*[]], check=True)
    subprocess.run([str(p/'test')], check=True)
