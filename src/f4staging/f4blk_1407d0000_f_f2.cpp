// src/f4staging/f4blk_1407d0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1407dfdd0
namespace f4m_1407dfdd0 {
struct NiPlane {
    float x, y, z;
    float constant;
};

class TESWaterReflections {
public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    NiPlane plane;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int aIndex) const { return static_cast<T*>(this->data)[aIndex]; }
};

class TESWaterSystem {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSTArray<TESWaterReflections*, BSTArrayHeapAllocator> reflections;

    TESWaterReflections* FindWaterReflection(const NiPlane& arPlane);
};

// src: PC_PDB_2019 0x1407dfdd0
TESWaterReflections* TESWaterSystem::FindWaterReflection(const NiPlane& arPlane)
{
    struct Index { unsigned int i; } c = { 0 };
    for (; c.i < reflections.size; ++c.i) {
        const NiPlane& p = reflections[c.i]->plane;
        if (fabsf(p.x - arPlane.x) < 0.01f && fabsf(p.y - arPlane.y) < 0.01f && fabsf(p.z - arPlane.z) < 0.01f
            && fabsf(p.constant - arPlane.constant) <= 0.01f) {
            return reflections[c.i];
        }
    }
    return 0;
}
}   // namespace f4m_1407dfdd0

// @f4 0x1407dff90
namespace f4m_1407dff90 {
class TESWaterForm;

class TESWaterDisplacement {
public:
    const void* const* vtable;       // +0x00
    uint32_t refCount;               // +0x08
    void* unk10;                     // +0x10
    const TESWaterForm* pWaterType;  // +0x18
    float fHeight;                   // +0x20
};

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T> struct HeapPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class TESWaterSystem {
public:
    TESWaterDisplacement* FindWaterDisplacement(float afHeight, const TESWaterForm* apWaterType);

    const void* const* vtable;                                       // +0x00
    void* pTag;                                                      // +0x08
    int iAccumulationCount;                                          // +0x10
    int iGlobalGetWaterGeometryCount;                                // +0x14
    HeapPointerArray<NiPointer<void> > WaterObjects;                 // +0x18
    HeapPointerArray<NiPointer<void> > WaterReflections;             // +0x30
    HeapPointerArray<NiPointer<void> > WaterNormals;                 // +0x48
    HeapPointerArray<NiPointer<TESWaterDisplacement> > WaterDisplacements; // +0x60
};


// Returns the displacement made for this water type at (nearly) this height, if there is one.
TESWaterDisplacement* TESWaterSystem::FindWaterDisplacement(float afHeight, const TESWaterForm* apWaterType)
// src: PC_PDB_2019 0x1407dff90
{
    for (uint32_t i = 0; i < WaterDisplacements.size; ++i) {
        TESWaterDisplacement* displacement = WaterDisplacements[i];
        if (displacement->pWaterType == apWaterType && fabsf(displacement->fHeight - afHeight) <= 0.01f) {
            return WaterDisplacements[i];
        }
    }
    return 0;
}
}   // namespace f4m_1407dff90
