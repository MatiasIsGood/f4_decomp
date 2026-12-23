// src/f4staging/f4blk_141870000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418773e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418773e0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
        short m_startBoneA;
        short m_endBoneA;
        short m_startBoneB;
        short m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

struct ChainMappingArray : hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>
{
    int getCapFlags() const { return static_cast<int>(m_capacityAndFlags); }
    void setCapFlags(int v) { m_capacityAndFlags = v; }
    int getSizeVal() const { return static_cast<uint32_t>(m_size); }
    void setSizeVal(int v) { m_size = v; }
    hkaSkeletonMapperData::ChainMapping* getDataPtr() { return m_data; }
    const hkaSkeletonMapperData::ChainMapping* getDataPtr() const { return m_data; }
    void setDataPtr(hkaSkeletonMapperData::ChainMapping* p) { m_data = p; }
};

// src: PC_PDB_2019 0x1418773e0
hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>& FUN_1418773e0(
    hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>* self,
    const hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>& a)
{
    ChainMappingArray* dstArr = static_cast<ChainMappingArray*>(self);
    int capAndFlags = dstArr->getCapFlags();
    const ChainMappingArray& srcArr = static_cast<const ChainMappingArray&>(a);
    int cap = 0x3fffffff & capAndFlags;
    if (cap < srcArr.getSizeVal())
    {
        hkMemoryAllocator& alloc = hkContainerHeapAllocator::s_alloc;
        if ((capAndFlags & static_cast<int>(0x80000000)) == 0)
        {
            alloc.bufFree(dstArr->getDataPtr(), cap * static_cast<int>(sizeof(hkaSkeletonMapperData::ChainMapping)));
        }
        int reqBytes = srcArr.getSizeVal() * static_cast<int>(sizeof(hkaSkeletonMapperData::ChainMapping));
        dstArr->setDataPtr(static_cast<hkaSkeletonMapperData::ChainMapping*>(alloc.bufAlloc(reqBytes)));
        dstArr->setCapFlags(reqBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::ChainMapping)));
    }
    int n = srcArr.getSizeVal();
    dstArr->setSizeVal(n);
    const hkaSkeletonMapperData::ChainMapping* src = srcArr.getDataPtr();
    hkaSkeletonMapperData::ChainMapping* dst = dstArr->getDataPtr();
    for (int i = 0; n > i; ++i)
    {
        hkaSkeletonMapperData::ChainMapping& d = dst[i];
        const hkaSkeletonMapperData::ChainMapping& s = src[i];
        d.m_startBoneA = s.m_startBoneA;
        d.m_endBoneA = s.m_endBoneA;
        d.m_startBoneB = s.m_startBoneB;
        d.m_endBoneB = s.m_endBoneB;
        dst[i].m_startAFromBTransform = src[i].m_startAFromBTransform;
        dst[i].m_endAFromBTransform = src[i].m_endAFromBTransform;
    }
    return *self;
}
}   // namespace f4m_1418773e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
