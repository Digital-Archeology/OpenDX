#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/dxmods/_im_image.c').read_text(encoding='latin-1')
for pattern in ['if (!resize_image)', 'append_cleanup:', 'image_cleanup:', 'ferror(newFrameFile)', 'return err ? OK : ERROR;']:
    assert pattern in s, pattern
for pattern in []:
    assert pattern not in s, pattern
