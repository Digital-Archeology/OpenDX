#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'LICENSE.md').read_text(encoding='latin-1')
for pattern in ['LICENSE-MIT.txt (not yet supplied in this repository)']:
    assert pattern in s, pattern
for pattern in ['LICENSE-IBM.txt']:
    assert pattern not in s, pattern
