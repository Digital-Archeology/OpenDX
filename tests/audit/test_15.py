#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/libdx/array.c').read_text(encoding='latin-1')
for pattern in ['itemsize > INT_MAX / shape[i]', 'start > INT_MAX - n', 'start + n > INT_MAX / a->size', 'n > INT_MAX / a->size']:
    assert pattern in s, pattern
for pattern in ['(start+n)*5/4']:
    assert pattern not in s, pattern
