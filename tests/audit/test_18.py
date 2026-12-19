#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/libdx/fileio.c').read_text(encoding='latin-1')
for pattern in ['strlen(name) >= sizeof(of[0].fname)', 'rw < 0 || rw > 2', 'close(fd);', 'for (i = 0; i < NSLOTS && of[i].fd != -1; ++i)']:
    assert pattern in s, pattern
for pattern in []:
    assert pattern not in s, pattern
