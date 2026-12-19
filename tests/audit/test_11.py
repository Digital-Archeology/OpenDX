#!/usr/bin/env python3
import os, shlex, subprocess, tempfile
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/libdx/fileio.c').read_text(encoding='latin-1')
parts = []
for a,b in [('static Error seek_dataset', 'Error _dxffile_add')]:
    start = s.index(a)
    parts.append(s[start:s.index(b,start)])
with tempfile.TemporaryDirectory() as tmp:
    p = Path(tmp)
    (p/'test.c').write_text('#define _FILE_OFFSET_BITS 64\n#include <stdio.h>\n#include <unistd.h>\n#include <stdlib.h>\n#include <assert.h>\ntypedef int Error;\n#define ERROR 0\n#define OK 1\n#define ERROR_DATA_INVALID 1\n#define DXSetError(...) ((void)0)\n' + '\n'.join(parts) + '\nint main(void) {\n FILE *f=tmpfile(); assert(f);\n int fd=fileno(f); assert(write(fd,"first",5)==5);\n assert(seek_dataset(fd,2147483648LL,"test"));\n assert(write(fd,"later",5)==5);\n assert(lseek(fd,0,SEEK_END)==2147483653LL);\n assert(!seek_dataset(-1,0,"invalid")); fclose(f);\n return 0;\n}\n')
    subprocess.run([os.environ.get('CC','cc'),*shlex.split(os.environ.get('CFLAGS','')),'-std=gnu99','-Wall','-Wextra',str(p/'test.c'),'-o',str(p/'test'),*[]], check=True)
    subprocess.run([str(p/'test')], check=True)
