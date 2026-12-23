// src/f4staging/f4blk_140480000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1404807a0
namespace f4m_1404807a0 {
class TESBoundObject;
class MultiBoundMarkerData {
public:
    NiPoint3 halfExtent;
};

class BGSPrimitive {
public:
    void* vtable;
    unsigned int type;
    NiPoint3 halfExtent;
};

class ExtraDataList {
public:
    MultiBoundMarkerData* GetMultiBoundData() const;
    BGSPrimitive* GetPrimitive() const;
};

extern TESBoundObject* DAT_1459d6ef0;
extern TESBoundObject* DAT_1459d6f00;
extern const NiPoint3 DAT_1436d3fb8;

class TESObjectREFR {
public:
    const NiPoint3& GetMultiBoundHalfExtent();

    char pad00[0xe0];
    TESBoundObject* baseObject;
    char padE8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x1404807a0
const NiPoint3& TESObjectREFR::GetMultiBoundHalfExtent()
{
    MultiBoundMarkerData* marker = nullptr;
    if (baseObject == DAT_1459d6ef0 || baseObject == DAT_1459d6f00)
        marker = spExtraList->GetMultiBoundData();

    if (BGSPrimitive* primitive = spExtraList->GetPrimitive()) {
        if (marker) {
            // Q14: Snapshot the marker extent before the primitive extent.
            const NiPoint3 oldExtent = marker->halfExtent;
            const NiPoint3 extent = primitive->halfExtent;
            if (extent.x != oldExtent.x || extent.y != oldExtent.y || extent.z != oldExtent.z)
                marker->halfExtent = extent;
        }
        return primitive->halfExtent;
    }

    if (marker)
        return marker->halfExtent;
    return DAT_1436d3fb8;
}
}   // namespace f4m_1404807a0
