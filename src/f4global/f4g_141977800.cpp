extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

namespace hkgpMeshBase
{
struct Edge
{
	unsigned __int64 m0;
	unsigned __int64 m1;
};
}

// src: PC_PDB_2019 0x141977800
template void hkArray<hkArray<hkgpMeshBase::Edge,hkContainerHeapAllocator>,hkContainerHeapAllocator>::setSize(int);
