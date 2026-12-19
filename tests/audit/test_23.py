#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/uipp/base/InfoDialogManager.C').read_text(encoding='latin-1')
for pattern in ['vsnprintf(buffer, sizeof(buffer), fmt, ap)']:
    assert pattern in s, pattern
for pattern in ['vsprintf(']:
    assert pattern not in s, pattern
