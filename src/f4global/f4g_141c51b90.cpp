#include "f4_common.h"

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager {
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct NiQuaternion;
void FUN_141ba8a70(NiQuaternion* quaternion, float w, float x, float y, float z);

// A rotation.  src: modding community (NiQuaternion)
struct NiQuaternion {
    NiQuaternion(float w, float x, float y, float z) { FUN_141ba8a70(this, w, x, y, z); }

    float w;
    float x;
    float y;
    float z;
};

struct BoneOwner;

struct BoneWeight {
    BoneWeight() : weight(-1.0f), rotation(0.0f, 0.0f, 0.0f, 0.0f) {}
    ~BoneWeight();

    void FUN_141c2dd30(BoneOwner* owner);

    float weight;
    NiQuaternion rotation;
};

// Allocates count bone weights and binds each to owner.
BoneWeight* FUN_141c51b90(BoneOwner* owner, uint32_t count) {
    BoneWeight* weights = new BoneWeight[count];
    for (uint32_t i = 0; i < count; ++i) {
        weights[i].FUN_141c2dd30(owner);
    }
    return weights;
}
