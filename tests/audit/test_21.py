#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/exec/dxmods/_im_image.c').read_text(encoding='latin-1')
for pattern in ['isfinite(iargs->gamma)', 'nx > INT_MAX / pixelsize / ny', 'snprintf(gam, sizeof(gam)']:
    assert pattern in s, pattern
for pattern in ['char gam[7]']:
    assert pattern not in s, pattern
