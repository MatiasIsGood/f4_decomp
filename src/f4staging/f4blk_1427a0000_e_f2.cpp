// src/f4staging/f4blk_1427a0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1427ae1a0
namespace f4m_1427ae1a0 {
namespace Umbra
{
class Vector3
{
public:
    float x;
    float y;
    float z;
};

class TomeCollection
{
public:
    void getBounds(Vector3& aabbMin, Vector3& aabbMax) const;
};
}

extern float DAT_142c48d68;
extern float DAT_142c4b1f4;
void FUN_1428a3ce0(void* tome, Umbra::Vector3* aabbMin, Umbra::Vector3* aabbMax);

namespace BSPrecomputedVisibility
{
class MultiCellVisibilityData
{
public:
    bool IsPointInBounds(NiPoint3 const& arPosition, float aBuffer) const;

private:
    unsigned char pad00[0xd8];
    void* pSingleCellUmbraTome;
    Umbra::TomeCollection* spUmbraTomeCollection;
};
}

// src: PC_PDB_2019 0x1427ae1a0
bool BSPrecomputedVisibility::MultiCellVisibilityData::IsPointInBounds(NiPoint3 const& arPosition, float aBuffer) const
{
    Umbra::Vector3 aabbMin;
    Umbra::Vector3 aabbMax;

    aabbMin.x = DAT_142c48d68;
    aabbMin.y = DAT_142c48d68;
    aabbMin.z = DAT_142c48d68;
    aabbMax.x = DAT_142c4b1f4;
    aabbMax.y = DAT_142c4b1f4;
    aabbMax.z = DAT_142c4b1f4;

    if (*(int*)((unsigned char*)this + 0x80) == 1) {
        if (pSingleCellUmbraTome)
            FUN_1428a3ce0(pSingleCellUmbraTome, &aabbMin, &aabbMax);
    } else {
        if (spUmbraTomeCollection) {
            Umbra::TomeCollection* collection = *(Umbra::TomeCollection**)((unsigned char*)spUmbraTomeCollection + 8);
            if (collection)
                collection->getBounds(aabbMin, aabbMax);
        }
    }

    aabbMin.x -= aBuffer;
    aabbMin.y -= aBuffer;
    aabbMin.z -= aBuffer;
    aabbMax.x += aBuffer;
    aabbMax.y += aBuffer;
    aabbMax.z += aBuffer;

    if (arPosition.x < aabbMin.x || arPosition.y < aabbMin.y || arPosition.z < aabbMin.z ||
        arPosition.x > aabbMax.x || arPosition.y > aabbMax.y || arPosition.z > aabbMax.z)
        return false;

    return true;
}
}   // namespace f4m_1427ae1a0
