// src/f4staging/f4blk_141dd0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>

// @f4 0x141ddc030
namespace f4m_141ddc030 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hkTransformf;
class hclSimClothInstance;
class hclBuffer;
class hclTransformSet;
class hclAction;
class hclSimClothData;

class hclSimClothData
{
public:
    hclSimClothInstance* createInstance(const hkTransformf& transform) const;
};

class hclClothData : public hkReferencedObject
{
public:
    char m_pad0[8];
    hkArray<const hclSimClothData*, hkContainerHeapAllocator> m_simClothDatas;
    hkArray<void*, hkContainerHeapAllocator> m_bufferDefinitions;
    hkArray<void*, hkContainerHeapAllocator> m_transformSetDefinitions;
};

class hclClothInstance : public hkReferencedObject
{
public:
    hclClothInstance(const hclClothData* clothData, unsigned int currentState, const hkTransformf& initTransform);

    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

// src: PC_PDB_2019 0x141ddc030
hclClothInstance::hclClothInstance(const hclClothData* clothData, unsigned int currentState, const hkTransformf& initTransform)
    : m_clothData(clothData), m_currentState(currentState), m_stateTiming(-1.0f)
{
    m_clothData->addReference();
    m_buffers.setSize(clothData->m_bufferDefinitions.getSize(), 0);
    m_transformSets.setSize(clothData->m_transformSetDefinitions.getSize(), 0);
    for (int i = 0; i < clothData->m_simClothDatas.getSize(); ++i)
    {
        hclSimClothInstance* instance = clothData->m_simClothDatas[i]->createInstance(initTransform);
        m_simClothInstances.pushBack(instance);
    }
}
}   // namespace f4m_141ddc030

// @f4 0x141ddc230
namespace f4m_141ddc230 {
extern "C" {
    extern char DAT_14382a4d0[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hclClothData : public hkReferencedObject {};
class hclSimClothInstance : public hkReferencedObject {};
class hclBuffer : public hkReferencedObject {};
class hclTransformSet : public hkReferencedObject {};
class hclAction : public hkReferencedObject {};

// src: PC_PDB_2019 0x141ddc230
class hclClothInstance : public hkReferencedObject {
public:
    virtual ~hclClothInstance();

    const hclClothData* m_clothData;
    uint32_t m_currentState;
    float m_stateTiming;
    hkPodArray<hclSimClothInstance*> m_simClothInstances;
    hkPodArray<hclBuffer*> m_buffers;
    hkPodArray<hclTransformSet*> m_transformSets;
    hkPodArray<const hclAction*> m_actions;
};

// src: PC_PDB_2019 0x141ddc230
hclClothInstance::~hclClothInstance() {
    m_clothData->removeReference();
    for (int i = 0; i < m_buffers.m_size; ++i) {
        if (m_buffers.m_data[i]) {
            m_buffers.m_data[i]->removeReference();
        }
    }
    for (int i = 0; i < m_simClothInstances.m_size; ++i) {
        if (m_simClothInstances.m_data[i]) {
            m_simClothInstances.m_data[i]->removeReference();
        }
    }
    for (int i = 0; i < m_actions.m_size; ++i) {
        m_actions.m_data[i]->removeReference();
    }
    for (int i = 0; i < m_transformSets.m_size; ++i) {
        if (m_transformSets.m_data[i]) {
            m_transformSets.m_data[i]->removeReference();
        }
    }
}
}   // namespace f4m_141ddc230

// @f4 0x141ddc510
namespace f4m_141ddc510 {
struct SimClothInstance {
    char pad0[0x50];
    hkAabb m_aabb0; // +0x50
    hkAabb m_aabb1; // +0x70
    hkAabb m_aabb2; // +0x90
};

class hclClothInstance {
public:
    char pad0[0x18];
    hkUint32 m_currentState; // +0x18
    hkArray<SimClothInstance*> m_simClothInstances; // +0x20

    void getActiveSimClothIndices(hkUint32 stateIdx, hkArray<hkUint32>& out) const;
    void FUN_141ddc510(hkUint32 stateIndex);
};

void hclClothInstance::FUN_141ddc510(hkUint32 stateIndex) {
    if (stateIndex != m_currentState) {
        {
            hkArray<hkUint32> oldIndices;
            getActiveSimClothIndices(m_currentState, oldIndices);
            hkArray<hkUint32> newIndices;
            getActiveSimClothIndices(stateIndex, newIndices);

            for (int i = 0; i < newIndices.getSize(); ++i) {
                bool found = false;
                for (int j = 0; j < oldIndices.getSize(); ++j) {
                    if (newIndices[i] == oldIndices[j]) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    m_simClothInstances[i]->m_aabb0.setEmpty();
                    m_simClothInstances[i]->m_aabb1.setEmpty();
                    m_simClothInstances[i]->m_aabb2.setEmpty();
                }
            }
        }
        m_currentState = stateIndex;
    }
}
}   // namespace f4m_141ddc510

// @f4 0x141ddca30
namespace f4m_141ddca30 {
struct hclSimClothData {
    char pad0[0x148];
    hkUint32 m_numCollidables; // +0x148
};

class hclSimClothInstance {
public:
    char pad0[0x10];
    hclSimClothData* m_data; // +0x10
    char pad18[0x38];
    hkAabb m_particlesAabb;  // +0x50
    hkAabb m_aabb1;          // +0x70
    hkAabb m_aabb2;          // +0x90

    void updateParticlesAabb();
    void updateAabbs();
};

class hclClothInstance {
public:
    char pad0[0x18];
    hkUint32 m_currentState; // +0x18
    hkArray<hclSimClothInstance*> m_simClothInstances; // +0x20

    void getActiveSimClothIndices(hkUint32 stateIdx, hkArray<hkUint32>& out) const;
    hkBool FUN_141ddca30(hkAabb& outAabb, int mode) const;
};

hkBool hclClothInstance::FUN_141ddca30(hkAabb& outAabb, int mode) const {
    outAabb.setEmpty();
    hkArray<hkUint32> activeIndices;
    getActiveSimClothIndices(m_currentState, activeIndices);
    if (activeIndices.getSize() == 0) {
        return false;
    }
    for (int i = 0; i < activeIndices.getSize(); ++i) {
        hclSimClothInstance* sci = m_simClothInstances[activeIndices[i]];
        switch (mode) {
        case 0:
            if (!sci->m_particlesAabb.isValid()) {
                sci->updateParticlesAabb();
            }
            outAabb.includeAabb(sci->m_particlesAabb);
            break;
        case 1:
            if (!sci->m_aabb1.isValid()) {
                sci->updateAabbs();
            }
            outAabb.includeAabb(sci->m_aabb1);
            break;
        case 2:
            if (sci->m_data->m_numCollidables > 0) {
                if (!sci->m_aabb2.isValid()) {
                    sci->updateAabbs();
                }
                outAabb.includeAabb(sci->m_aabb2);
            }
            break;
        }
    }
    return true;
}
}   // namespace f4m_141ddca30

// @f4 0x141ddcbf0
namespace f4m_141ddcbf0 {
class hkOstream {
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    char m_storage[0x18];
};

class hkErrStream : public hkOstream {
public:
    hkErrStream(void* buffer, int capacity);
    virtual ~hkErrStream();
};

extern const char DAT_142e45d68[];
extern "C" void FUN_1416ddfb0(unsigned int id, const char* message, const char* source, int line);

struct ConstraintFields {
    char m_bytes[0xc];
};

struct ConstraintEntry {
    int m_target;
    ConstraintFields m_fields;
};

struct BufferBlock {
    char m_pad0[0x28];
    ConstraintEntry* m_entries;  // 0x28
    int m_count;                 // 0x30
};

class ClothConstraint {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual bool* check(bool* scratch, void* context, ConstraintFields* fields) = 0;
};

struct ClothData {
    char m_pad0[0x28];
    ClothConstraint** m_constraints; // 0x28
    char m_pad1[0x28];               // 0x30
    BufferBlock** m_blocks;          // 0x58
};

struct ClothInstance {
    char m_pad0[0x10];
    ClothData* m_data;        // 0x10
    int m_blockIndex;         // 0x18
    char m_pad1[0x14];        // 0x1c
    void** m_table;           // 0x30
};

// FUN_141ddcbf0: reports whether the runtime buffer of a cloth instance matches
// the expected constraint layout.  src: string "Invalid runtime buffer - doesn't
// match expected layout." and "Cloth\\hclClothInstance.cpp" in the executable.
bool* FUN_141ddcbf0(ClothInstance* self, bool& valid)
{
    BufferBlock* block = self->m_data->m_blocks[self->m_blockIndex];
    for (int i = 0; i < block->m_count; ++i) {
        int target = block->m_entries[i].m_target;
        void* context = self->m_table[target];
        ClothConstraint* constraint = self->m_data->m_constraints[target];
        bool scratch;
        ConstraintFields* fields = &block->m_entries[i].m_fields;
        bool* result = constraint->check(&scratch, context, fields);
        if (*result == false) {
            {
                char buffer[0x200];
                hkErrStream stream(buffer, 0x200);
                stream << DAT_142e45d68;
                FUN_1416ddfb0(0xabbab123u, buffer, "Cloth\\hclClothInstance.cpp", 0x11a);
            }
            valid = false;
            return &valid;
        }
    }
    valid = true;
    return &valid;
}
}   // namespace f4m_141ddcbf0
