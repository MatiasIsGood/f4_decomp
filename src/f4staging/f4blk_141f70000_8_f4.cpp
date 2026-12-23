// src/f4staging/f4blk_141f70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f78390
namespace f4m_141f78390 {
class hclSimClothInstance;

class hclConstraintSet : public hkReferencedObject {
public:
    hkStringPtr m_name;
    unsigned int m_constraintId;
    unsigned int m_type;
};

class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        int m_particleIndex;
        int m_referenceVertex;
    };
    hkArray<PerParticle> m_perParticleData;
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    int m_referenceMeshBufferIdx;
};

class hclAntiPinchConstraintInstanceData : public hkReferencedObject {
public:
    enum State { STATE_SIMULATED = 0, STATE_ANIMATED = 1 };

    hclAntiPinchConstraintInstanceData(const hclSimClothInstance *simClothInstance, const hclAntiPinchConstraintSet *owner);

    hkArray<float> m_maxDistance;
    hkArray<float> m_particleTimes;
    hkArray<hkEnum<State, hkUint8> > m_particleStates;
    const hclAntiPinchConstraintSet *m_owner;
};

// src: PC_PDB_2019 0x141f78390
hclAntiPinchConstraintInstanceData::hclAntiPinchConstraintInstanceData(const hclSimClothInstance *simClothInstance, const hclAntiPinchConstraintSet *owner)
    : m_owner(owner) {
    const int numParticles = owner->m_perParticleData.getSize();
    m_maxDistance.setSize(numParticles, 3.40282e+38f);
    m_particleTimes.setSize(numParticles, 0.0f);
    m_particleStates.setSize(numParticles, STATE_SIMULATED);
}
}   // namespace f4m_141f78390

// @f4 0x141f785f0
namespace f4m_141f785f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator DAT_14382a4d0;

template<class T> struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if (capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &DAT_14382a4d0;
            allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

class hclConstraintSet;
void FUN_141f782c0(hclConstraintSet* set);

class __declspec(novtable) hclConstraintSet {
public:
    __forceinline virtual ~hclConstraintSet() {
        FUN_141f782c0(this);
    }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

template<class T> struct hkOwnedArray : hkArray<T> {
    __forceinline ~hkOwnedArray() {
        this->clearAndDeallocate();
    }
};

class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    __forceinline virtual ~hclAntiPinchConstraintSet() {}

    void FUN_141f785f0();

    hkOwnedArray<uint32_t> pairs;
};

// Destroys the constraint set's members, then the base.
void hclAntiPinchConstraintSet::FUN_141f785f0() {
    this->hclAntiPinchConstraintSet::~hclAntiPinchConstraintSet();
}
}   // namespace f4m_141f785f0
