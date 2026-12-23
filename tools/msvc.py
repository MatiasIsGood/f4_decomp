#!/usr/bin/env python3
"""Run the Microsoft Visual C++ x64 compilers this source is built with. On Windows they run directly, elsewhere under Wine.

  vs2012  Visual C++ 2012 Update 5 (cl 17.00.61030), the compiler of the game itself     F4_MSVC_ROOT       tools/get_vs2012.py
  vs2010  Visual C++ 2010 (cl 16.00.30319.01), for libpng, PCRE and expat                F4_MSVC2010_ROOT   tools/get_vs2010.py
  vs2008  Visual C++ 2008 SP1 (cl 15.00.30729.01), for NVIDIA's nvapi                    F4_MSVC2008_ROOT   tools/get_vs2008.py
  vs2005  Visual C++ 2005 SP1 (cl 14.00.50727.762), for the DirectX XAPO objects         F4_MSVC2005_ROOT   tools/get_vs2005.py

Each variable names the folder the script on its line unpacked from Microsoft's own free download; the compilers are Microsoft's and are not
in this repository. Outside Windows, F4_MSVC_PREFIX names the Wine prefix to use (created on first use).

usage: python3 tools/msvc.py [--compiler vs2012] <cl arguments>"""
import os, subprocess, sys, tempfile
from pathlib import Path

WINDOWS = os.name == 'nt'
#            variable             folder of Visual C++ in it                                cl.exe                      SDK headers
COMPILERS = {
    'vs2012': ('F4_MSVC_ROOT', 'Program Files/Microsoft Visual Studio 11.0', 'VC/bin/x86_amd64', ['Windows Kits/8.0/Include/shared', 'Windows Kits/8.0/Include/um']),
    'vs2010': ('F4_MSVC2010_ROOT', 'Program Files/Microsoft Visual Studio 10.0', 'VC/bin/x86_amd64', ['Program Files/Microsoft SDKs/Windows/v7.1/Include']),
    'vs2008': ('F4_MSVC2008_ROOT', 'Microsoft/Visual C++ for Python/9.0', 'VC/bin/x86_amd64', ['Microsoft/Visual C++ for Python/9.0/WinSDK/Include']),
    'vs2005': ('F4_MSVC2005_ROOT', '.', 'VC/Bin/x86_x64', []),
}


def native(path):
    """A path as the compiler sees it. Wine maps Z: to /."""
    return str(path) if WINDOWS else 'Z:' + str(Path(path).resolve()).replace('/', '\\')


def prepare(name='vs2012'):
    """(cl.exe, environment) for one compiler; stops with an explanation when it is not set up."""
    variable, folder, binary, sdk = COMPILERS[name]
    if not os.environ.get(variable):
        raise SystemExit('msvc.py: set %s to the folder tools/get_%s.py unpacked' % (variable, name))
    root = Path(os.environ[variable]); vs = root / folder; cl = vs / binary / 'cl.exe'
    if not cl.is_file():
        raise SystemExit('msvc.py: %s has no %s' % (variable, cl.relative_to(root)))
    env = os.environ.copy()
    env['INCLUDE'] = ';'.join(native(p) for p in [vs / 'VC/include'] + [root / s for s in sdk])
    if WINDOWS:
        env['PATH'] = os.pathsep.join([str(vs / 'Common7/IDE'), str(vs / 'VC/bin'), env.get('PATH', '')])
        return cl, env
    if not os.environ.get('F4_MSVC_PREFIX'):
        raise SystemExit('msvc.py: set F4_MSVC_PREFIX to a folder for the Wine prefix (created on first use)')
    env.update(WINEPREFIX=os.environ['F4_MSVC_PREFIX'], WINEDEBUG='-all', DBUS_SYSTEM_BUS_ADDRESS='unix:path=/nonexistent')
    # Wine's services keep the descriptors of the process that starts them, so start them apart from our output
    quiet = dict(env=env, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if not Path(env['WINEPREFIX']).exists():
        Path(env['WINEPREFIX']).mkdir(parents=True)
        subprocess.run(['wineboot', '-i'], start_new_session=True, **quiet)
    if subprocess.run(['wineserver', '-p600'], **quiet).returncode != 2:
        subprocess.run(['wine', 'cmd', '/c', 'exit'], start_new_session=True, **quiet)
    return cl, env


def run(cl, env, arguments, cwd=None, timeout=900, tries=2):
    """(exit code, output) of one compiler run; the arguments are passed on as they are. The slowest file takes minutes; a run that hangs is stopped
    after timeout seconds and started again."""
    for left in range(tries - 1, -1, -1):
        with tempfile.TemporaryFile() as out:   # not a pipe: Wine's services would hold it open
            try:
                code = subprocess.run(([] if WINDOWS else ['wine']) + [str(cl)] + arguments, env=env, cwd=cwd, stdin=subprocess.DEVNULL,
                                      stdout=out, stderr=subprocess.STDOUT, timeout=timeout).returncode
            except subprocess.TimeoutExpired:
                if left: continue
                return 1, 'stopped: no answer from the compiler in %d seconds, %d times\n' % (timeout, tries)
            out.seek(0)
            return code, out.read().decode('utf-8', 'replace')


if __name__ == '__main__':
    args = sys.argv[1:]; name = 'vs2012'
    if args[:1] == ['--compiler']:
        name, args = args[1], args[2:]
    if name not in COMPILERS or not args:
        raise SystemExit(__doc__)
    code, text = run(*prepare(name), args)
    sys.stdout.write(text)
    raise SystemExit(code)
