#!/usr/bin/env python3
"""Visual C++ 2010 compilers (cl 16.00.30319.01) from Microsoft's Windows SDK 7.1 ISO (GRMSDKX_EN_DVD.iso, SHA-1
9203529f5f70d556a60c37f118a95214e6d10b5a), unpacked with the same MSI reader as get_vs2012.py (29 Nov 2026: the VS2010
route for libpng 1.5.13, PCRE 8.21 and expat 2.1.0). Nothing is installed or run on Windows.
usage: get_vs2010.py GRMSDKX_EN_DVD.iso OUT"""
import os, shutil, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from msi_read import run7
from get_vs2012 import unpack_msi
iso, out = sys.argv[1], os.path.abspath(sys.argv[2]); os.makedirs(out, exist_ok=True)
with tempfile.TemporaryDirectory() as t:
    for folder in ('Setup/vc_stdx86', 'Setup/vc_stdamd64', 'Setup/WinSDKBuild_amd64'):   # the last one: the SDK's own headers (Windows.h)
        dst = os.path.join(t, 'img'); run7('x', '-y', '-o' + dst, iso, folder)
        pd = os.path.join(dst, *folder.split('/'))
        for m in [m for m in os.listdir(pd) if m.lower().endswith('.msi')]:
            print('%-30s %6d files' % (m, unpack_msi(os.path.join(pd, m), pd, out, t)))
        shutil.rmtree(dst, ignore_errors=True)
# 1 Dec 2026 (xwcg): the cross compiler loads the PDB and object writers and the CRT from its own folder (or PATH), so copy
# them next to it; without them x86_amd64\cl.exe exits 0xC0000135 on Windows
vs = os.path.join(out, 'Program Files', 'Microsoft Visual Studio 10.0')
for b in ('VC/bin', 'VC/bin/x86_amd64'):
    d = os.path.join(vs, *b.split('/'))
    for src in [os.path.join(vs, 'Common7', 'IDE', f) for f in ('mspdb100.dll', 'mspdbcore.dll', 'msobj100.dll', 'mspdbsrv.exe')] + [os.path.join(out, 'Win', 'System', 'msvcr100.dll')]:
        if os.path.exists(src) and os.path.isdir(d): shutil.copyfile(src, os.path.join(d, os.path.basename(src)))
print('runtime DLLs copied next to cl.exe')
