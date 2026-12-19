#!/usr/bin/env python3
import os, shlex, subprocess, tempfile
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/libdx/stats.c').read_text(encoding='latin-1')
parts = []
for a,b in [('struct stats {', '/* to handle composite fields'), ('static void add_moment', '#define scalar_stats')]:
    start = s.index(a)
    parts.append(s[start:s.index(b,start)])
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)
    (p/'test.c').write_text('#include <assert.h>\n#include <math.h>\n' + '\n'.join(parts) + '\nint main(void){\n struct stats a={0}, b={0}, both={0};\n add_moment(&a,1e12); add_moment(&a,1e12+1);\n assert(fabs(a.sigma-0.5)<1e-12);\n add_moment(&b,1e12); add_moment(&both,1e12+1);\n merge_moments(&b,&both); assert(b.counts==2 && fabs(b.sigma-0.5)<1e-12);\n return 0;\n}\n')
    subprocess.run([os.environ.get('CC','cc'),*shlex.split(os.environ.get('CFLAGS','')),'-std=gnu99','-Wall','-Wextra',str(p/'test.c'),'-o',str(p/'test'),*['-lm']], check=True)
    subprocess.run([str(p/'test')], check=True)
