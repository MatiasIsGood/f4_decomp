#!/bin/bash
# Download one of the four compilers from Microsoft and unpack it with the script README.md names under "What you need".
#
# usage: compilers.sh NAME DEST [--from DIR]   -> DEST/NAME, for the variable of that compiler (NAME: vs2012, vs2010, vs2008 or vs2005);
#                                                 --from DIR takes the files from DIR when they are there (they are checked all the same)
#        compilers.sh --digest DIR             -> one SHA-256 over every file under DIR (paths and contents)
set -euo pipefail
digest() { (cd "$1" && find . -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum) | sha256sum | cut -c1-64; }
if [ "$1" = --digest ]; then digest "$2"; exit; fi
name=$1; out=$(realpath -m "$2")/$name; from=${4:-}; tools=$(cd "$(dirname "$0")/../../tools" && pwd)
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT; export PATH=/usr/bin:$PATH PYTHONDONTWRITEBYTECODE=1
get() {   # FILE SHA256 URL
  if [ -n "$from" ] && [ -f "$from/$1" ]; then ln -s "$(realpath "$from/$1")" "$work/$1"
  else curl -fsSL --retry 5 --retry-delay 10 -o "$work/$1" "$3"; fi
  echo "$2  $work/$1" | sha256sum -c --quiet
}
M=https://download.microsoft.com/download
case $name in
  vs2012)
    get VS2012.5.iso 405bad3d4249dd94b4fa309bb482ade9ce63d968b59cac9e2d63b0a24577285e $M/1/7/A/17A8493D-BB25-4811-8242-CCCB74EF982E/VS2012.5.iso
    get VS2012_WDX_ENU.iso d38e57b269aed44a41ce2b74b78dad3b92d2bc553fc4b71180080a8936ce2ffb $M/1/F/5/1F519CC5-0B90-4EA3-8159-33BFB97EF4D9/VS2012_WDX_ENU.iso
    python3 "$tools/get_vs2012.py" "$work/VS2012.5.iso" "$work/VS2012_WDX_ENU.iso" "$out";;
  vs2010)
    get GRMSDKX_EN_DVD.iso 9f495e52f33d68125277cbca3565ce57904af7d506758a14691fa6e2479ad65c $M/F/1/0/F10113F5-B750-4969-A255-274341AC6BCE/GRMSDKX_EN_DVD.iso
    python3 "$tools/get_vs2010.py" "$work/GRMSDKX_EN_DVD.iso" "$out";;
  # these two download the file themselves and check its hash and Microsoft's signature
  vs2008) python3 "$tools/get_vs2008.py" "$out" ${from:+--msi "$from/VCForPython27.msi"};;
  vs2005) python3 "$tools/get_vs2005.py" "$out" ${from:+--iso "$from/sdk_vista_feb2007.iso"};;
  *) echo "usage: compilers.sh vs2012|vs2010|vs2008|vs2005 DEST [--from DIR]"; exit 2;;
esac > "$work/log" 2>&1 || { tail -20 "$work/log"; exit 1; }
tail -1 "$work/log"; echo "$name: $(digest "$out")"
