#!/usr/bin/env python3
# Source-level regression checks (no UI or full executive required).
from pathlib import Path
root = Path(__file__).resolve().parents[2]
s = (root / 'src/uipp/dxui/Node.C').read_text(encoding='latin-1')
for pattern in ['fprintf(f,"%s",code)', 'fprintf(f,"%s",init_code)', 'fprintf(f,"%s",cleanup_code)']:
    assert pattern in s, pattern
for pattern in ['fprintf(f,code)', 'fprintf(f,init_code)', 'fprintf(f,cleanup_code)']:
    assert pattern not in s, pattern
