extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

struct hkbAssetBundleStringData
{
	hkStringPtr m_name;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_strings;
};

// src: PC_PDB_2019 0x141a81e40
template void hkArrayBase<hkbAssetBundleStringData>::removeAt(int);
