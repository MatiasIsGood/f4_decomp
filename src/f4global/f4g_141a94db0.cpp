extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

namespace hkServerDebugDisplayHandler
{
struct UnbuiltGeometryInfo
{
    unsigned __int64 m_a;
    unsigned __int64 m_b;
    unsigned __int64 m_c;
};
}

// src: PC_PDB_2019 0x141a94db0
template void hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::removeAtAndCopy(int, int);
