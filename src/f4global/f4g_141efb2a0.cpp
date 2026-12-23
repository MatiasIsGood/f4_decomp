extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

namespace hkMemoryResourceHandle
{
struct ExternalLink
{
    hkStringPtr m_a;
    hkStringPtr m_b;
};
}

// src: PC_PDB_2019 0x141efb2a0
template void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::removeAt(int);
