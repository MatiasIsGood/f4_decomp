// src/f4staging/f4blk_141c30000_f_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c3fe50
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c3fe50 {
#define NIPOINT3_SPECIAL_MEMBERS

class BSFixedString {
    const char* entry;
public:
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
};

class NiMorphData {
public:
    class MorphTarget {
        NiPoint3* m_aTargetVerts;
        BSFixedString m_kName;
    public:
        bool IsEqual(MorphTarget* pkOther, unsigned int uiNumVerts);
    };
};

// src: PC_PDB_2019 0x141c3fe50
bool NiMorphData::MorphTarget::IsEqual(MorphTarget* pkOther, unsigned int uiNumVerts)
{
    for (unsigned int i = 0; i < uiNumVerts; ++i) {
        // Q14: construct the other vertex component-wise before copying this vertex.
        const NiPoint3 other(pkOther->m_aTargetVerts[i].x, pkOther->m_aTargetVerts[i].y,
                             pkOther->m_aTargetVerts[i].z);
        const NiPoint3 vertex = m_aTargetVerts[i];
        if (vertex.x != other.x || vertex.y != other.y || vertex.z != other.z)
            return false;
    }
    // Q14: share the false return with the vertex comparison.
    if (!(m_kName == pkOther->m_kName))
        return false;
    return true;
}
}   // namespace f4m_141c3fe50
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
