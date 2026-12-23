// src/f4staging/f4blk_1418e0000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x1418ee160
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418ee160 {
// src: PDB facts (PC_PDB_2019 via functions_linked/classes, hknpCacheSorter.obj) and
// Havok 2013.2 SDK Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.inl:30 (Reader::advanceAndAccessNext),
// hkBlockStreamBaseIterators.inl:52 (Reader::access), hkBlockStream.inl:149 (Reader::advanceAndAccessNext(data));
// hknpCacheSorter.cpp is not in the 2013.2/2014.1 SDK trees, so the hknp types below are standalone PDB layouts.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hknpBodyIdBaseDiscriminant {};
struct hknpMotionIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};
struct hknpBodyQualityIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(handle) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

struct hknpBodyQualityId : public hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>(handle) {}
};

struct hknpShape;
class hknpMotionManager;

struct hknpCollisionFlags : public hkFlags<void, int>
{
};

class hknpBody
{
public:
    hkTransformf m_transform; // 0x0
    hknpCollisionFlags m_flags; // 0x40
    unsigned int m_collisionFilterInfo; // 0x44
    const hknpShape* m_shape; // 0x48
    hkAabb16 m_aabb; // 0x50
    hknpBodyId m_id; // 0x60
    hknpBodyId m_nextAttachedBodyId; // 0x64
    hknpMotionId m_motionId; // 0x68
    unsigned int m_broadPhaseId; // 0x6c
    hknpMaterialId m_materialId; // 0x70
    hknpBodyQualityId m_qualityId; // 0x72
    unsigned char m_timAngle; // 0x73
    unsigned short m_maxTimDistance; // 0x74
    unsigned short m_maxContactDistance; // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId; // 0x78
    unsigned char pad_007c[20]; // to 144 bytes
};

struct hknpBodyIdPair
{
    hknpBodyId m_bodyA; // 0x0
    hknpBodyId m_bodyB; // 0x4
};

struct CacheInfo
{
    int m_linkIndex; // 0x0
    hknpBodyIdPair m_bodyPair; // 0x4
    const void* m_data; // 0x10
};

struct hknpCollisionCacheType
{
    enum Enum {};
};

struct hknpCollisionCache
{
    hknpBodyId m_bodyA; // 0x0
    hknpBodyId m_bodyB; // 0x4
    hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type; // 0x8
    unsigned char m_sizeDiv16; // 0x9
    unsigned char m_scratch[2]; // 0xa
    unsigned short m_linearTim; // 0xc
    hkFlags<void, unsigned short> m_qualityFlagsOrTriggerFlags; // 0xe
    int getSizeInBytes() const { return m_sizeDiv16 << 4; }
};

namespace hkBlockStreamBase {
struct Block;
class Reader
{
public:
    const void* access()
    {
        return (const void*)m_currentByteLocation;
    }
protected:
    const void* advanceAndAccessNext(int thisElemSize)
    {
        m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
        if (m_numElementsToReadInThisBlock > 0)
        {
            const char* nextLocation = m_currentByteLocation + thisElemSize;
            m_currentByteLocation = nextLocation;
            return (const void*)nextLocation;
        }
        else
        {
            return advanceToNewBlock();
        }
    }
    const void* advanceToNewBlock();
    const Block* m_currentBlock;
    const char* m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks;
    int m_numElementsToReadInThisBlock;
};
}

template<class T>
class hkBlockStream
{
public:
    class Reader : public hkBlockStreamBase::Reader
    {
    public:
        const T* access() { return (const T*)hkBlockStreamBase::Reader::access(); }
        const T* advanceAndAccessNext(const T* data) { return (const T*)hkBlockStreamBase::Reader::advanceAndAccessNext(data->getSizeInBytes()); }
    };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld;

class hknpBodyManager
{
public:
    hknpWorld* m_world; // 0x0
    hknpMotionManager* m_motionManager; // 0x8
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies; // 0x10
};

class hknpWorld
{
public:
    unsigned char pad_0000[16];
    hknpBodyManager m_bodyManager; // 0x10
    unsigned char pad_0030[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world; // 0x0
};

struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() { m_check->releaseReadAccess(); }
};

inline const hknpBody& hkl_getBody(hknpWorld* world, hknpBodyId bodyId)
{
    hkl_ReadCheck check(&world->m_threadSafetyCheck);
    return world->m_bodyManager.m_bodies[(int)bodyId.value()];
}

void hknpCacheSorter_putCacheInfosIntoArrayForSorting(const hknpSimulationThreadContext& tl, hkArray<CacheInfo, hkContainerHeapAllocator>& cacheInfos, hkBlockStream<hknpCollisionCache>::Reader& reader)
{
    const hknpCollisionCache* cache = reader.access();
    while (cache)
    {
        CacheInfo& cacheInfo = *cacheInfos.expandByUnchecked(1);
        hknpBodyId bodyIdA = cache->m_bodyA;
        hknpBodyId bodyIdB = cache->m_bodyB;
        cacheInfo.m_bodyPair.m_bodyA = bodyIdA;
        cacheInfo.m_bodyPair.m_bodyB = bodyIdB;
        cacheInfo.m_data = cache;

        const hknpBody& bodyA = hkl_getBody(tl.m_world, bodyIdA);
        const hknpBody& bodyB = hkl_getBody(tl.m_world, bodyIdB);

        if (0 == (bodyA.m_flags.get() & 9))
            cacheInfo.m_linkIndex = (int)bodyA.m_indexIntoActiveListOrDeactivatedIslandId;
        else
            cacheInfo.m_linkIndex = (int)bodyB.m_indexIntoActiveListOrDeactivatedIslandId;

        cache = reader.advanceAndAccessNext(cache);
    }
}
}   // namespace f4m_1418ee160
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
