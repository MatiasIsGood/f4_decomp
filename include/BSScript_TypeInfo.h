// BSScript_TypeInfo.h: BSScript::TypeInfo (bsscript, class, 0x8): a Papyrus type, a RawType or a complex type with flags
// Header wave, 10 Dec 2026, for IVirtualMachine::CreateArray: written from the PC_PDB_2019 facts (credit: mathisto). Size 8,
// one field uData at 0, an unnamed union the facts do not describe; it is written here as one 64-bit word. RawType's
// enumerators are not in the facts either, so the enumeration is declared without them (opaque, int-sized).
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt).
#pragma once
#include "f4_common.h"

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType : int;

        unsigned __int64 uData;   // 0x0 (the PDB's unnamed union)
    };
}
