#include "f4_common.h"

#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};


class hknpHybridBroadPhase;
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

extern void FUN_14179aa80(hknpHybridBroadPhase*, hknpBodyId*, unsigned char*, int, hknpBody*);

namespace {

template<int Capacity>
struct DirtyBodyDispatcher {
    // Member names inferred from the body lookup and layer-index batch.
    hknpHybridBroadPhase* broadPhase;
    hknpBody* bodies;
    hkInplaceArray<hknpBodyId, Capacity> bodyIds;
    unsigned char layerIndices[Capacity]; // Output buffer for one batch.

    void onBitSet(int index) {
        if (bodies[index].m_broadPhaseId + 1u != 0) {
            hknpBodyId id;
            id.m_value = index;
            bodyIds.pushBackUnchecked(id);
            if (bodyIds.getSize() == Capacity) {
                FUN_14179aa80(broadPhase, bodyIds.begin(), layerIndices, Capacity, bodies);
                bodyIds.clear();
            }
        }
    }
};

class hkBitFieldEx {
    // Member names inferred from word access and range clamping.
    hkArray<unsigned> words;
    int numBits;
public:
    template<class Collector> void forEach(int firstBit, int lastBit, Collector& collector) const;
};

// src: PC_PDB_2019 0x141797200
template<>
void hkBitFieldEx::forEach(int firstBit, int lastBit, DirtyBodyDispatcher<256>& collector) const {
    firstBit = hkMath::max2(firstBit, 0);
    lastBit = hkMath::min2(lastBit, numBits - 1);
    if (lastBit < firstBit)
        return;
    const int firstWordIndex = firstBit >> 5;
    const int lastWordIndex = lastBit >> 5;
    const int numWords = lastWordIndex - firstWordIndex + 1;
    const unsigned* nextWord = words.begin() + firstWordIndex;
    for (int i = 0; i < numWords; ++i, ++nextWord) {
        unsigned mask = ~0u;
        const unsigned word = *nextWord;
        while (word & mask) {
            const unsigned bits = word & mask;
            int bitIndex = hkMath::countTrailingZeros(bits);
            mask &= (~0u << bitIndex) << 1;
            bitIndex += ((firstWordIndex + i) << 5);
            collector.onBitSet(bitIndex);
        }
    }
}

}
