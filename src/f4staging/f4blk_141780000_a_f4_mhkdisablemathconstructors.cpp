// src/f4staging/f4blk_141780000_a_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x14178ad70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178ad70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: reasoned (Havok hkLocalArray: an hkArray whose buffer comes from the thread's stack allocator)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    inline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    inline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019 (field names and offsets from the pdb layout; types simplified)
class hknpBody
{
public:
    hkVector4f m_transform[4];        // 00 (hkTransformf: rotation columns and translation)
    hkUint32 m_flags;                 // 40
    hkUint32 m_collisionFilterInfo;   // 44
    const void* m_shape;              // 48
    hkAabb16 m_aabb;                  // 50
    hknpBodyId m_id;                  // 60
    hknpBodyId m_nextAttachedBodyId;  // 64
    hkUint32 m_motionId;              // 68
    hkUint32 m_broadPhaseId;          // 6c
    hkUint16 m_materialId;            // 70
    hkUint8 m_qualityId;              // 72
    hkUint8 m_timAngle;               // 73
    hkUint16 m_maxTimDistance;        // 74
    hkUint16 m_maxContactDistance;    // 76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId; // 78
    hkUint16 m_radiusOfComCenteredBoundingSphere; // 7c
    hkUint8 m_spuFlags;               // 7e
    hkUint8 m_shapeSizeDiv16;         // 7f
    hkUint32 m_motionToBodyRotation[2]; // 80
    unsigned __int64 m_userData;                 // 88
};

// src: reasoned (Havok hkBitField: word array plus bit count)
class hkBitField
{
public:
    int getSize() const { return m_numBits; }
    void clear(int index) { m_words[index >> 5] &= ~(1 << (index & 31)); }

    hkArray<hkUint32> m_words;   // 00
    int m_numBits;               // 10
};

template <typename KEY, typename INDEX, typename VOLUME> class hknpHybridAabbTree;
class hknpBroadPhaseConfig;

// src: reasoned (callee names from the symbol map)
class hknpHybridBroadPhaseUtils
{
public:
    static void removeBody(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, hknpBodyId id, hknpBody* bodies);
    static void removeBodyBatch(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, const hknpBodyId* ids, int numIds, hknpBody* bodies);
};

// src: reasoned (virtual order before removeBodies not used here)
class hknpBroadPhase
{
public:
    virtual void optimize(hknpBody* bodies) = 0;
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies) = 0;
};

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);

    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;                    // 08
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* m_trees[8];      // 10
    hkBool m_isTreeVolatile[8];                                                 // 50
    hkBool m_isTreeDirty[8];                                                    // 58
    int m_numLayers;                                                            // 60
    hkArray<int> m_collideTreePairs;                                            // 68
    hkBitField m_dirtyBodies;                                                   // 78
    hkUint32 m_minDirtyBodiesBit;                                               // 90
    hkUint32 m_maxDirtyBodiesBit;                                               // 94
    void* m_taskContext;                                                        // 98
};

// src: PC_PDB_2019 0x14178ad70
void hknpHybridBroadPhase::removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies)
{
    if (numIds == 1)
    {
        const hknpBody& body = bodies[ids[0].value()];
        if (body.m_broadPhaseId != 0xffffffff)
        {
            int treeIdx = body.m_broadPhaseId >> 29;
            hknpHybridBroadPhaseUtils::removeBody(m_trees[treeIdx], ids[0], bodies);
            m_isTreeDirty[treeIdx] = true;
            if (ids[0].value() < (hkUint32)m_dirtyBodies.getSize())
            {
                m_dirtyBodies.clear(ids[0].value());
            }
        }
    }
    else
    {
        hkLocalArray<hknpBodyId> bodyIds(numIds);
        for (hkUint8 layer = 0; layer < m_numLayers; layer++)
        {
            for (int i = 0; i < numIds; i++)
            {
                const hknpBody& body = bodies[ids[i].value()];
                if ((body.m_broadPhaseId & 0x1fffffff) != 0x1fffffff && (body.m_broadPhaseId >> 29) == layer)
                {
                    bodyIds.pushBackUnchecked(ids[i]);
                    if (ids[i].value() < (hkUint32)m_dirtyBodies.getSize())
                    {
                        m_dirtyBodies.clear(ids[i].value());
                    }
                }
            }
            if (!bodyIds.isEmpty())
            {
                hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[layer], bodyIds.begin(), bodyIds.getSize(), bodies);
                m_isTreeDirty[layer] = true;
                bodyIds.clear();
            }
        }
    }
}
}   // namespace f4m_14178ad70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
