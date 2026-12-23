// Workshop_ContextData.h: Workshop::ContextData (shared/misc/workshop.h, struct, 0x30)
// Prep wave, 9 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred.
// Methods: the engine's constructor, out of line at its 1.10.163 address (the PDB lists no default constructor, so the type
// is built from an actor, as the engine does).
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class Actor;
class TESObjectCELL;
class TESWorldSpace;

namespace Workshop
{
    struct ContextData
    {
        ContextData(const Actor& arActor);   // 0x1401f8830

        NiPoint3 LookPos;   // 0x0
        NiPoint3 LookDir;   // 0xc
        float fZAngle;   // 0x18
        TESObjectCELL* pParentCell;   // 0x20
        TESWorldSpace* pWorldSpace;   // 0x28
    };
}
