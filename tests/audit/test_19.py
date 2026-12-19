#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/libdx/qmessage.c').read_text(encoding='latin-1')
for pattern in ['vsnprintf(buf, sizeof(buf), message, arg)', 'vsnprintf(buf+n, sizeof(buf)-n-1, message, arg)']:
    assert pattern in s, pattern
for pattern in ['vsprintf(']:
    assert pattern not in s, pattern
