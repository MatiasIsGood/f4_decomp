extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

struct hkMemoryResourceContainer : hkReferencedObject
{
};

// src: PC_PDB_2019 0x141efb3d0
template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::removeAtAndCopy(int);
