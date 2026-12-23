#!/usr/bin/env python3
"""Visual C++ 2005 SP1 compilers (cl 14.00.50727.762, x86_x64) from Microsoft's "Windows SDK Update for Windows Vista"
ISO (download centre id 14477), for the DirectX SDK XAPO objects the game links (xapobase.obj, oapmatrixmix.obj; 2 Dec
2026, owner yes, found by RedWatchWanderer's census). Before anything is unpacked, the ISO must have SHA-1
5d28463daaa755450d697c850dd622d1f8b580ae, WinSDKCompiler-x86.msi SHA-1 c73a5633f74905d184b2a3504b93a1021cc344fd, and the
MSI and the cross-compiler CAB must carry valid Microsoft Authenticode signatures (Windows: Get-AuthenticodeSignature;
elsewhere: osslsigncode, with Microsoft Root Authority from microsoft.com/pki, thumbprint
A43489159A520F0D93D032CCAF37E7FE20A8B419). The unpacked x86_x64 cl.exe must have SHA-1
2fadf46fab2b0ae13ae20d41332a886b75b722f5. Nothing is installed or run.
usage: get_vs2005.py OUT [--iso 6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso]   (without --iso it downloads it)"""
import base64, hashlib, os, shutil, subprocess, sys, tempfile, urllib.request
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from msi_read import run7
from get_vs2012 import unpack_msi

URL = ('https://download.microsoft.com/download/4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/'
       '6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso')
ISO_SHA1 = '5d28463daaa755450d697c850dd622d1f8b580ae'
MSI, MSI_SHA1 = 'WinSDKCompiler-x86.msi', 'c73a5633f74905d184b2a3504b93a1021cc344fd'
CAB = 'WinSDKCompiler-WinSDKCompiler_X64_VC8CppCrossCompiler-x86.0.cab'
CL_SHA1 = '2fadf46fab2b0ae13ae20d41332a886b75b722f5'
ROOT_URL = 'http://www.microsoft.com/pki/certs/MicrosoftRootAuthority.crt'   # Microsoft Root Authority (1997)
ROOT_SHA1 = 'a43489159a520f0d93d032ccaf37e7fe20a8b419'


def sha1(p):
    h = hashlib.sha1()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()


def signed_by_microsoft(path, pem):
    if os.name == 'nt':
        ps = ("$s = Get-AuthenticodeSignature -LiteralPath '%s'; \"$($s.Status)|$($s.SignerCertificate.Subject)\"" % path.replace("'", "''"))
        status, _, subject = subprocess.run(['powershell', '-NoProfile', '-Command', ps], capture_output=True, text=True).stdout.strip().partition('|')
        return status == 'Valid' and 'O=Microsoft Corporation' in subject, '%s, %s' % (status, subject)
    r = subprocess.run(['osslsigncode', 'verify', '-CAfile', pem, '-TSA-CAfile', pem, '-in', path], capture_output=True, text=True)
    out = r.stdout + r.stderr
    ok = r.returncode == 0 and 'Signature verification: ok' in out and 'CN=Microsoft Corporation' in out
    return ok, 'osslsigncode: %s' % ('Succeeded' if ok else out.strip().splitlines()[-1:])


def main():
    args = sys.argv[1:]
    if not args or args[0].startswith('-'):
        raise SystemExit(__doc__)
    out = os.path.abspath(args[0]); os.makedirs(out, exist_ok=True)
    with tempfile.TemporaryDirectory() as t:
        iso = os.path.abspath(args[args.index('--iso') + 1]) if '--iso' in args else os.path.join(t, 'sdk.iso')
        if '--iso' not in args:
            print('downloading', URL)
            with urllib.request.urlopen(URL, timeout=1800) as r, open(iso, 'wb') as f:
                shutil.copyfileobj(r, f)
        if sha1(iso) != ISO_SHA1:
            raise SystemExit('get_vs2005.py: %s is not the pinned ISO (SHA-1 %s); not using it' % (iso, ISO_SHA1))
        pem = None
        if os.name != 'nt':
            if not shutil.which('osslsigncode'):
                raise SystemExit('get_vs2005.py: install osslsigncode (brew install osslsigncode, apt install osslsigncode) to check '
                                 "the installer's Microsoft signatures, then run again")
            der = urllib.request.urlopen(ROOT_URL, timeout=60).read()
            if hashlib.sha1(der).hexdigest() != ROOT_SHA1:
                raise SystemExit('get_vs2005.py: the Microsoft root certificate from %s has an unexpected thumbprint' % ROOT_URL)
            pem = os.path.join(t, 'msroot.pem')
            open(pem, 'w').write('-----BEGIN CERTIFICATE-----\n%s-----END CERTIFICATE-----\n' % base64.encodebytes(der).decode())
        x = os.path.join(t, 'x'); run7('x', '-y', '-o' + x, iso, 'Setup/WinSDKCompiler-*')
        setup = os.path.join(x, 'Setup')
        for f in os.listdir(setup):
            if 'ia64' in f.lower(): os.remove(os.path.join(setup, f))
        if sha1(os.path.join(setup, MSI)) != MSI_SHA1:
            raise SystemExit('get_vs2005.py: %s is not the pinned file; not using it' % MSI)
        for f in (MSI, CAB):
            ok, why = signed_by_microsoft(os.path.join(setup, f), pem)
            if not ok:
                raise SystemExit('get_vs2005.py: the Microsoft signature of %s did not verify (%s); not using it' % (f, why))
            print('%s: Microsoft signature ok (%s)' % (f, why))
        print('%d files' % unpack_msi(os.path.join(setup, MSI), setup, out, t))
    cl = os.path.join(out, 'VC', 'Bin', 'x86_x64', 'cl.exe')
    if not os.path.isfile(cl) or sha1(cl) != CL_SHA1:
        raise SystemExit('get_vs2005.py: the unpacked x86_x64 cl.exe is missing or not the pinned file')
    # the cross compiler loads the PDB and object writers from its own folder (or PATH): copy them next to it
    for f in os.listdir(os.path.join(out, 'VC', 'Bin')):
        src = os.path.join(out, 'VC', 'Bin', f)
        if f.lower().endswith('.dll') and os.path.isfile(src) and not os.path.exists(os.path.join(os.path.dirname(cl), f)):
            shutil.copyfile(src, os.path.join(os.path.dirname(cl), f))
    print('set F4_MSVC2005_ROOT=%s' % out)


if __name__ == '__main__':
    main()
