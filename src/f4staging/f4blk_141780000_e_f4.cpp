// src/f4staging/f4blk_141780000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14178e380
namespace f4m_14178e380 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream's thread-local slot

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    bool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};

struct hkAabb16
{
    hkUint16 m_min[3], m_key;
    hkUint16 m_max[3], m_key1;
};

class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance, m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

class hkBitField
{
public:
    void assignAll(int value)
    {
        const int fill = value ? -1 : 0;
        hkString::memSet4(m_words.begin(), fill, m_words.getSize());
    }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hknpBroadPhaseConfig;
class hknpHybridBroadPhaseTaskContext;

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
};

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    void updateDirtyBodies(hknpBody* bodies);

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    void* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int> m_collideTreePairs;
    hkBitField m_dirtyBodies;
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    hknpHybridBroadPhaseTaskContext* m_taskContext;
};

// `anonymous namespace'::hknpHybridBroadPhaseInternals::assignBodiesToTrees
void FUN_14179aa80(hknpHybridBroadPhase* broadPhase, hknpBodyId* ids, hkUint8* layerIndices, int numIds, hknpBody* bodies);

namespace {

template<int Capacity>
struct DirtyBodyDispatcher
{
    DirtyBodyDispatcher(hknpHybridBroadPhase* broadPhase, hknpBody* bodies)
        : m_broadPhase(broadPhase), m_bodies(bodies)
    {
    }

    ~DirtyBodyDispatcher()
    {
        if (m_bodyIds.getSize())
        {
            FUN_14179aa80(m_broadPhase, m_bodyIds.begin(), m_layerIndices, m_bodyIds.getSize(), m_bodies);
        }
    }

    void onBitSet(int index)
    {
        if (m_bodies[index].m_broadPhaseId + 1u != 0)
        {
            hknpBodyId id;
            id.m_value = index;
            m_bodyIds.pushBackUnchecked(id);
            if (m_bodyIds.getSize() == Capacity)
            {
                FUN_14179aa80(m_broadPhase, m_bodyIds.begin(), m_layerIndices, m_bodyIds.getSize(), m_bodies);
                m_bodyIds.clear();
            }
        }
    }

    hknpHybridBroadPhase* m_broadPhase;
    hknpBody* m_bodies;
    hkInplaceArray<hknpBodyId, Capacity> m_bodyIds;
    hkUint8 m_layerIndices[Capacity];
};

struct hkBitFieldEx
{
    template<class Collector>
    static __forceinline void forEach(const hkBitField& bitField, int firstBit, int lastBit, Collector& collector)
    {
        firstBit = hkMath::max2(firstBit, 0);
        lastBit = hkMath::min2(lastBit, bitField.m_numBits - 1);
        if (lastBit < firstBit)
            return;
        const int firstWordIndex = firstBit >> 5;
        const int lastWordIndex = lastBit >> 5;
        const int numWords = lastWordIndex - firstWordIndex + 1;
        const hkUint32* word = bitField.m_words.begin() + firstWordIndex;
        for (int i = 0; i < numWords; ++i, ++word)
        {
            hkUint32 mask = ~0u;
            while (*word & mask)
            {
                int bitIndex = hkMath::countTrailingZeros(*word & mask);
                mask &= (~0u << bitIndex) << 1;
                bitIndex += (firstWordIndex + i) << 5;
                collector.onBitSet(bitIndex);
            }
        }
    }
};

}

// src: PC_PDB_2019 0x14178e380
void hknpHybridBroadPhase::updateDirtyBodies(hknpBody* bodies)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "TtUpdateDirtyBodies";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    {
        DirtyBodyDispatcher<256> dispatcher(this, bodies);
        hkBitFieldEx::forEach(m_dirtyBodies, m_minDirtyBodiesBit, m_maxDirtyBodiesBit, dispatcher);
    }

    m_dirtyBodies.assignAll(0);
    m_minDirtyBodiesBit = 0xffffffff;
    m_maxDirtyBodiesBit = 0;

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.m_end);
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
}   // namespace f4m_14178e380
