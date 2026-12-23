extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

namespace hkResource
{
struct Import
{
    unsigned __int64 m_a;
    unsigned __int64 m_b;
};
}

// src: PC_PDB_2019 0x141940a50
template void hkArrayBase<hkResource::Import>::removeAt(int);
