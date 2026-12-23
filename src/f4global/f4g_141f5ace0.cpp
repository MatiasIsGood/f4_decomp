extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

struct hkMeshTexture : hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f5ace0
template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_spliceInto(hkMemoryAllocator &, int, int, hkRefPtr<hkMeshTexture> const *, int);
