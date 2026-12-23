# zlib 1.2.7, unmodified (vendored for f4decomp, 3 Dec 2026)

These are the stock files of zlib 1.2.7 (Jean-loup Gailly and Mark Adler), unchanged, under the zlib licence
below (also in README). The game links zlib 1.2.7: BSSystem.lib's objects were compiled with Visual C++ 2012
(cl 17.00.61030, /TC /Zl /O2 /GS- /GF /Gy /MT /DWIN32 /DNDEBUG) and compress.obj (BSPlatform.lib) with Visual C++ 2010
(cl 16.00.30319.01, same flags); chaosen3 measured the per-function table (functions.tsv: address, function, object,
size), and our own byte compare reproduced it.

**How to submit a zlib function:** your file is one line, `#include "zlib-1.2.7/<object>.c"` (for example
`#include "zlib-1.2.7/inflate.c"` for any inflate.obj function; comments are allowed). f4check and the verifier compile
their own copy of that stock file and compare the one function at the claim's address. Nothing else is accepted at a
zlib address in this form, so the code stays untouched.

## SHA-256 of the files

```
341d49ae2703037d2d10c8486f1a1ca3b65e0f10cc9e5fead6bfbbc0b34564ba  adler32.c
dfc5354f2fc5ad23af198562c244dbae6279907f4b566b842c6699a8834a985f  compress.c
3f3daca510273dda74eaf381c46d2551e3a3506891ae063ab451b87744a7a36c  crc32.c
9be40cc4c595d2ff7dfa3212d6937eea499b6a4514c78fd986bc31c2a777f0f7  deflate.c
f9439fbfad6112b155c1ede0b5c409a83c38096e741187f0ecb974f9babcac03  inffast.c
1af516922a8ee15858f6fb2797c9c98f2f35a55259acd3801fa436dc28a02938  inflate.c
a8aafb94c5f816033bf2c449a28fcbc08c5e17a352dcfb04fa5ff90372aca3ca  inftrees.c
d11ac530efc238d69cd44ffd29884a9ab75da347749545c06bb74e607781727c  trees.c
2a04ea6d8cbd602ecc4eef49c4e8aff438ab9497f116cbe4d3bda5c7f3586551  zutil.c
407af59d0abfea84a6507c603eb29809411797f98249614fe76a661def783ce1  crc32.h
cae804509b4d9a616d8390949bbc8a36162d3a6cbd2865529d2cbc63f16bdd1c  deflate.h
c2ad904fd2c99ed19d6443fe8064cba244ceb9567ac36be032c0c0ac16a4a6c1  gzguts.h
7d8c1c873ce9bc346ad6005bb9d75cce5c6352aaf7395385be216a9452a34908  inffast.h
237ba710f090e432b62ebf963bee8b302867e9691406b2d3f8ee89ee7bfef9b0  inffixed.h
36e5300408aa55a175a7d9be6b2f25dc0c5f80d79b2115fe43a2fe531e84775d  inflate.h
c510b36402784b1f898be3b049b923469aa92701de2d9195aed19f6b65c0dce2  inftrees.h
bb0a9d3ca88ee00c81adb7c636e73b97085f6ef1b52d6d58edbe2b6dc3adeb4d  trees.h
ed886c15c846d31d2f6e6f5a33d3f6547812d85ec2aff4c3d70e8781e45d0959  zconf.h
31b7ed2b5bceea407626bdbcf16a1efa9770e91b646012906ac8303aa3f1f242  zlib.h
d2b4691745daea85d212899618ba1f50b338dc3f18975bb44660138f1236a644  zutil.h
a4dfc7f4225a68315763aafb536428852aff6dd3135ab4e0cdc9e3e6a65fd796  README
```

## The zlib licence (from README)

Copyright notice:

 (C) 1995-2012 Jean-loup Gailly and Mark Adler

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.

  Jean-loup Gailly        Mark Adler
  jloup@gzip.org          madler@alumni.caltech.edu

If you use the zlib library in a product, we would appreciate *not* receiving
lengthy legal documents to sign.  The sources are provided for free but without
warranty of any kind.  The library has been entirely written by Jean-loup
Gailly and Mark Adler; it does not include third-party code.

If you redistribute modified sources, we would appreciate that you include in
the file ChangeLog history information documenting your changes.  Please read
