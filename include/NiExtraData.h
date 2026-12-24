// NiExtraData.h: NiExtraData, a named piece of data an NiObjectNET carries (standards Q5: use it, do not redefine it).
// src: PC_PDB_2019 (class NiExtraData, 0x18 bytes: a BSFixedString at 0x10, which the PDB calls m_kName; the field
// keeps the tree's spelling for now) and CommonLibF4 (RE::NiExtraData, MIT) for the four virtual functions it adds
// and their order, which is the 1.10.163 one.
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"

// gamebryo/corelibs/nimain/niextradata.h  (size 0x18)
class NiExtraData : public NiObject
{
public:
    // virtual functions in vftable order (the slots this class adds to NiObject's)
    virtual bool KeepForExport() const;        // slot 40 (+0x140)
    virtual bool KeepForExporterOnly() const;  // slot 41 (+0x148)
    virtual bool IsStreamable() const;         // slot 42 (+0x150)
    virtual bool IsCloneable() const;          // slot 43 (+0x158)

    BSFixedString name;   // 0x10
};
