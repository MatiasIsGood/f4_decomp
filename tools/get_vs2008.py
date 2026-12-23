#!/usr/bin/env python3
"""Visual C++ 2008 SP1 compilers (cl 15.00.30729.01, x86_amd64) from Microsoft's "Visual C++ Compiler for Python 2.7"
(VCForPython27.msi, package 9.0.0.30729), for nvapi.lib's objects (nvlink_gen, nvSecureLoadLibrary; 2 Dec 2026, route
found by RedWatchWanderer). Microsoft has removed the installer from its download centre; the Internet Archive keeps the
original file. Before anything is unpacked the file must have SHA-1 7800D037BA962F288F9B952001106D35EF57BEFE and a valid
Microsoft Authenticode signature (Windows: Get-AuthenticodeSignature; elsewhere: osslsigncode, with Microsoft's root
certificate from microsoft.com/pki, thumbprint CDD4EEAE6000AC7F40C3802C171E30148030C072). Nothing is installed or run.
usage: get_vs2008.py OUT [--msi VCForPython27.msi]   (without --msi it downloads the Internet Archive copy)"""
import hashlib, os, shutil, subprocess, sys, tempfile, urllib.request
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from get_vs2012 import unpack_msi

URL = ('https://web.archive.org/web/20210106040224id_/https://download.microsoft.com/download/7/9/6/'
       '796EF2E4-801B-4FC4-AB28-B59FBF6D907B/VCForPython27.msi')
SHA1 = '7800d037ba962f288f9b952001106d35ef57befe'
ROOT_URL = 'http://www.microsoft.com/pki/certs/MicrosoftRootCert.crt'   # Microsoft Root Certificate Authority (2001)
ROOT_SHA1 = 'cdd4eeae6000ac7f40c3802c171e30148030c072'


def signed_by_microsoft(msi, t):
    if os.name == 'nt':
        ps = ("$s = Get-AuthenticodeSignature -LiteralPath '%s'; \"$($s.Status)|$($s.SignerCertificate.Subject)\"" % msi.replace("'", "''"))
        status, _, subject = subprocess.run(['powershell', '-NoProfile', '-Command', ps], capture_output=True, text=True).stdout.strip().partition('|')
        return status == 'Valid' and 'O=Microsoft Corporation' in subject, '%s, %s' % (status, subject)
    if not shutil.which('osslsigncode'):
        raise SystemExit('get_vs2008.py: install osslsigncode (brew install osslsigncode, apt install osslsigncode) to check '
                         "the installer's Microsoft signature, then run again")
    der = urllib.request.urlopen(ROOT_URL, timeout=60).read()
    if hashlib.sha1(der).hexdigest() != ROOT_SHA1:
        raise SystemExit('get_vs2008.py: the Microsoft root certificate from %s has an unexpected thumbprint' % ROOT_URL)
    pem = os.path.join(t, 'msroot.pem')
    b64 = __import__('base64').encodebytes(der).decode()
    open(pem, 'w').write('-----BEGIN CERTIFICATE-----\n%s-----END CERTIFICATE-----\n' % b64)
    r = subprocess.run(['osslsigncode', 'verify', '-CAfile', pem, '-TSA-CAfile', pem, '-in', msi], capture_output=True, text=True)
    out = r.stdout + r.stderr
    ok = r.returncode == 0 and 'Signature verification: ok' in out and 'CN=Microsoft Corporation' in out
    return ok, 'osslsigncode: %s' % ('Succeeded' if ok else out.strip().splitlines()[-1:])


def main():
    args = sys.argv[1:]
    if not args or args[0].startswith('-'):
        raise SystemExit(__doc__)
    out = os.path.abspath(args[0]); os.makedirs(out, exist_ok=True)
    with tempfile.TemporaryDirectory() as t:
        msi = os.path.abspath(args[args.index('--msi') + 1]) if '--msi' in args else os.path.join(t, 'VCForPython27.msi')
        if '--msi' not in args:
            print('downloading', URL)
            with urllib.request.urlopen(URL, timeout=600) as r, open(msi, 'wb') as f:
                shutil.copyfileobj(r, f)
        h = hashlib.sha1(open(msi, 'rb').read()).hexdigest()
        if h != SHA1:
            raise SystemExit('get_vs2008.py: %s has SHA-1 %s, not %s; not using it' % (msi, h, SHA1))
        ok, why = signed_by_microsoft(msi, t)
        if not ok:
            raise SystemExit('get_vs2008.py: the Microsoft signature did not verify (%s); not using it' % why)
        print('SHA-1 and Microsoft signature ok (%s)' % why)
        print('%d files' % unpack_msi(msi, os.path.dirname(msi), out, t))
    vs = os.path.join(out, 'Microsoft', 'Visual C++ for Python', '9.0')
    cl = os.path.join(vs, 'VC', 'bin', 'x86_amd64', 'cl.exe')
    if not os.path.isfile(cl):
        raise SystemExit('get_vs2008.py: no x86_amd64 cl.exe after unpacking')
    # the cross compiler loads the PDB and object writers from its own folder (or PATH): copy them next to it
    for f in ('mspdb80.dll', 'mspdbcore.dll', 'msobj80.dll', 'mspdbsrv.exe'):
        src, dst = os.path.join(vs, 'VC', 'bin', f), os.path.join(vs, 'VC', 'bin', 'x86_amd64', f)
        if os.path.exists(src) and not os.path.exists(dst): shutil.copyfile(src, dst)
    print('set F4_MSVC2008_ROOT=%s' % out)


if __name__ == '__main__':
    main()
