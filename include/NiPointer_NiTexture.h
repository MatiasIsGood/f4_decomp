// NiPointer_NiTexture.h: NiPointer<NiTexture> (class, 0x8), layout only, in the form of the BSTSmartPointer_*.h headers
// Header wave, 10 Dec 2026, for BSScaleformExternalTexture: from the PC_PDB_2019 facts (credit: mathisto); m_pObject at 0,
// size 8, as the compiler lays it out. Flag-only under Q5: a private copy stays accepted (counted as Q5 debt).
#pragma once
#include "f4_common.h"

class NiTexture;
template<class T0> class NiPointer;

template<> class NiPointer<NiTexture>
{
public:
    NiTexture* m_pObject;   // 0x0
};
