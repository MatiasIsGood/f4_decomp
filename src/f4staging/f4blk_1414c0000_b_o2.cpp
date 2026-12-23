// src/f4staging/f4blk_1414c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1414cb8e0
namespace f4m_1414cb8e0 {
// src: PC_PDB_2019 0x1414cb8e0
class hkReferencedObject { public: virtual void Slot0(); uint32_t m_memSizeAndFlags; hkReferencedObject() { m_memSizeAndFlags = 0xffff0001; } };
class hknpManifoldEventCreator { public: hknpManifoldEventCreator() {} virtual void Slot0(); };
class hknpContactImpulseEventCreator { public: hknpContactImpulseEventCreator() {} virtual void Slot0(); };
class hknpContactImpulseClippedEventCreator { public: hknpContactImpulseClippedEventCreator() {} virtual void Slot0(); };
class hknpConstraintForceEventCreator { public: hknpConstraintForceEventCreator() {} virtual void Slot0(); };
class hknpConstraintForceExceededEventCreator { public: hknpConstraintForceExceededEventCreator() {} virtual void Slot0(); };
class hknpNeighborWeldingModifier { public: hknpNeighborWeldingModifier() {} virtual void Slot0(); };
class hknpMotionWeldingModifier { public: hknpMotionWeldingModifier() {} virtual void Slot0(); };
class hknpTriangleWeldingModifier { public: hknpTriangleWeldingModifier() {} virtual void Slot0(); };
class hknpRestitutionModifier { public: hknpRestitutionModifier() {} virtual void Slot0(); };
class hknpSoftContactModifier { public: hknpSoftContactModifier() {} virtual void Slot0(); };
class hknpTriggerModifier { public: hknpTriggerModifier() {} virtual void Slot0(); };
class hknpSurfaceVelocityModifier { public: hknpSurfaceVelocityModifier(); virtual void Slot0(); };
class hknpMassChangerModifier { public: hknpMassChangerModifier() {} virtual void Slot0(); };
class hknpShapeKeyArrayCacheCdDetector { public: hknpShapeKeyArrayCacheCdDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpSetShapeKeyACdDetector { public: hknpSetShapeKeyACdDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpConvexConvexCollisionDetector { public: hknpConvexConvexCollisionDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpConvexCompositeCollisionDetector { public: hknpConvexCompositeCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpCompositeCompositeCollisionDetector { public: hknpCompositeCompositeCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpSignedDistanceFieldCollisionDetector { public: hknpSignedDistanceFieldCollisionDetector() { m_a = 1; } virtual void Slot0(); uint32_t m_a; };
class hknpTriggerCollisionDetector { public: hknpTriggerCollisionDetector() { m_a = 0; } virtual void Slot0(); uint32_t m_a; };
class hknpDefaultModifierSet : public hkReferencedObject {
public:
    hknpDefaultModifierSet();
    hknpManifoldEventCreator m_ManifoldEventCreator;
    hknpContactImpulseEventCreator m_ContactImpulseEventCreator;
    hknpContactImpulseClippedEventCreator m_ContactImpulseClippedEventCreator;
    hknpConstraintForceEventCreator m_ConstraintForceEventCreator;
    hknpConstraintForceExceededEventCreator m_ConstraintForceExceededEventCreator;
    hknpNeighborWeldingModifier m_NeighborWeldingModifier;
    hknpMotionWeldingModifier m_MotionWeldingModifier;
    hknpTriangleWeldingModifier m_TriangleWeldingModifier;
    hknpRestitutionModifier m_RestitutionModifier;
    hknpSoftContactModifier m_SoftContactModifier;
    hknpTriggerModifier m_TriggerModifier;
    hknpSurfaceVelocityModifier m_SurfaceVelocityModifier;
    hknpMassChangerModifier m_MassChangerModifier;
    hknpShapeKeyArrayCacheCdDetector m_ShapeKeyArrayCacheCdDetector;
    hknpSetShapeKeyACdDetector m_SetShapeKeyACdDetector;
    hknpConvexConvexCollisionDetector m_ConvexConvexCollisionDetector;
    hknpConvexCompositeCollisionDetector m_ConvexCompositeCollisionDetector;
    hknpCompositeCompositeCollisionDetector m_CompositeCompositeCollisionDetector;
    hknpSignedDistanceFieldCollisionDetector m_SignedDistanceFieldCollisionDetector;
    hknpTriggerCollisionDetector m_TriggerCollisionDetector;
};

hknpDefaultModifierSet::hknpDefaultModifierSet() {}
}   // namespace f4m_1414cb8e0

// @f4 0x1414cbbe0
namespace f4m_1414cbbe0 {
// Per-thread simulation state (0x3e0 bytes); constructed out of line.
struct hknpSimulationThreadContext
{
    hknpSimulationThreadContext();
    char m_data[0x3e0];
};

// Havok dynamic array: data, size, capacity with the don't-deallocate flag in the top bit.
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

// Array with 32-byte aligned inline storage for N elements.
template <class T, int N>
struct hkInplaceArrayAligned32 : hkArray<T>
{
    __declspec(align(32)) unsigned char m_storage[N * sizeof(T)];

    hkInplaceArrayAligned32()
    {
        this->m_data = reinterpret_cast<T*>(m_storage);
        this->m_size = 0;
        this->m_capacityAndFlags = N | 0x80000000;
    }
};

struct hknpTaskSlot
{
    void* m_task;
};

// src: PC_PDB_2019 0x1414cbbe0
struct hknpSimulationContext
{
    void* m_vtableOrHeader;                                  // +0x00
    void* m_header08;                                        // +0x08
    hknpSimulationThreadContext m_threadContexts[12];        // +0x10
    hkArray<void*> m_pendingCommands;                        // +0x2e90
    char m_gap2ea0[0x20];                                    // +0x2ea0
    hkInplaceArrayAligned32<hknpTaskSlot, 24> m_tasks;                // +0x2ec0

    hknpSimulationContext();
};

hknpSimulationContext::hknpSimulationContext()
{
}
}   // namespace f4m_1414cbbe0

// @f4 0x1414cbde0
namespace f4m_1414cbde0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1414cbde0();
};

void BufferStub::FUN_1414cbde0()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1414cbde0

// @f4 0x1414cbe40
namespace f4m_1414cbe40 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_1414cbe40(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414cbe40

// @f4 0x1414cbea0
namespace f4m_1414cbea0 {
// FUN_1414cbea0: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the container allocator unless the array
// does not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkRefPtr, hkReferencedObject, hkMemoryAllocator),
// whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.
// The container allocator is a placeholder global.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void FUN_1414cbea0();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArray<T>::FUN_1414cbea0()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        ContainerAllocator().bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArray<Entry>::FUN_1414cbea0();
}   // namespace f4m_1414cbea0

// @f4 0x1414cbf70
namespace f4m_1414cbf70 {
struct _1414cbf70_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _1414cbf70_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1414cbf70_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1414cbf70_Alloc*)DAT_14382a4d0)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1414cbf70

// @f4 0x1414cbfd0
namespace f4m_1414cbfd0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4c8;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1414cbfd0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4c8[4](&DAT_14382a4c8, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1414cbfd0
