extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

struct hkMeshBoneIndexMapping
{
	hkArray<unsigned short,hkContainerHeapAllocator> m_indices;
};

// src: PC_PDB_2019 0x141ab8310
template void hkArrayBase<hkMeshBoneIndexMapping>::setSizeUnchecked(int);
