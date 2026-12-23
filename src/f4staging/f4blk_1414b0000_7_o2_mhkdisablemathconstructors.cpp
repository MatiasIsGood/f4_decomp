// src/f4staging/f4blk_1414b0000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x1414b7110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414b7110 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f DAT_142dc0030; // s_aabb16Max

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpBody
{
    unsigned char unknown000[0x50];
    hkAabb16 m_aabb;
    unsigned int unknown060;
    hknpBodyId m_nextAttachedBodyId;
    unsigned char unknown068[0x28];
};

struct hknpBodyManager
{
    unsigned char unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
};

// src: Havok 2014.1.0 SDK, hkIntSpaceUtil.inl
class hkIntSpaceUtil
{
public:
    void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi;
        mi.setAdd(m_bitOffsetLow, aabbF.m_min);
        hkVector4f ma;
        ma.setAdd(m_bitOffsetHigh, aabbF.m_max);

        mi.mul(m_bitScale);
        ma.mul(m_bitScale);

        hkVector4f minVal;
        minVal.setZero();
        hkVector4f maxVal;
        maxVal.m_quad = DAT_142dc0030.m_quad;

        mi.setMax(minVal, mi);
        ma.setMax(minVal, ma);
        mi.setMin(maxVal, mi);
        ma.setMin(maxVal, ma);

        hkIntVector imi;
        imi.setConvertF32toS32(mi);
        hkIntVector ima;
        ima.setConvertF32toS32(ma);

        ((hkIntVector&)aabbOut).setConvertU32ToU16(imi, ima);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hknpWorld
{
public:
    void getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const;

    unsigned char unknown000[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char unknown038[0x180 - 0x10 - sizeof(hknpBodyManager)];
    hkIntSpaceUtil m_intSpaceUtil;
};

// src: PC_PDB_2019 0x1414b7110
void hknpWorld_expandBodyAabb(hknpWorld* world, hknpBodyId bodyId, const hkVector4f& direction)
{
    hknpBodyId currentId = bodyId;
    do
    {
        hkAabb aabb;
        world->getBodyAabb(currentId, aabb);
        hknpBody& body = world->m_bodyManager.m_bodies[currentId.value()];
        hkAabb expanded;
        expanded.m_max.setAdd(aabb.m_max, direction);
        expanded.m_min.setAdd(aabb.m_min, direction);
        expanded.m_max.setMax(expanded.m_max, aabb.m_max);
        expanded.m_min.setMin(expanded.m_min, aabb.m_min);
        currentId = body.m_nextAttachedBodyId;
        world->m_intSpaceUtil.convertAabb(expanded, body.m_aabb);
    } while (currentId != bodyId);
}
}   // namespace f4m_1414b7110
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
