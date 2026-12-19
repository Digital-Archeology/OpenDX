#!/usr/bin/env python3
import os, shlex, subprocess, tempfile
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/uipp/dxl/send.c').read_text(encoding='latin-1')
parts = []
for a,b in [('#define DXL_MAX_PAYLOAD', 'static int\n_dxl_ReadFromSocket')]:
    start = s.index(a)
    parts.append(s[start:s.index(b,start)])
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)
    (p/'test.c').write_text('#include <assert.h>\n#include <limits.h>\n#include <string.h>\n' + '\n'.join(parts) + '\nint main(void) {int id,n; size_t h; char t[8];\n assert(packet_header("|1|$dat|3|",10,&id,t,&n,&h)==1);\n assert(id==1 && n==3 && !strcmp(t,"$dat"));\n assert(packet_header("|1|$dat|",8,&id,t,&n,&h)==0);\n assert(packet_header("|1|$dat|-1|",11,&id,t,&n,&h)==-1);\n assert(packet_header("|1|$dat|999999999999|",21,&id,t,&n,&h)==-1);\n return 0;}\n')
    subprocess.run([os.environ.get('CC','cc'),*shlex.split(os.environ.get('CFLAGS','')),'-std=gnu99','-Wall','-Wextra',str(p/'test.c'),'-o',str(p/'test'),*[]], check=True)
    subprocess.run([str(p/'test')], check=True)
