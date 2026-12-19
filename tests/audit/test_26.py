#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/dxexec/main.c').read_text(encoding='latin-1')
for pattern in ['calloc((size_t)argc + 1', 'i < argc; ++i', 'LocalFree(wargv)']:
    assert pattern in s, pattern
for pattern in ['DXAllocate (len  1)', 'i < argc; i)']:
    assert pattern not in s, pattern
