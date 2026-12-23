// src/f4staging/f4blk_140050000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14005e020
namespace f4m_14005e020 {
// Empties an hkArray of 4-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}


// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_14005e020();

    uint32_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_14005e020()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint32_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14005e020

// @f4 0x14005e080
namespace f4m_14005e080 {
struct HavokAllocator
{
    virtual void AllocateBlock();
    virtual void FreeBlock();
    virtual void AllocateBuffer();
    virtual void ReallocateBuffer();
    virtual void FreeBuffer(void* memory, uint32_t bytes);
};

extern HavokAllocator DAT_14382a4d0;

template <class T>
struct HavokArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    void ClearAndFree()
    {
        int32_t capacity = capacityAndFlags;
        size = 0;
        if (capacity >= 0)
        {
            HavokAllocator* allocator = &DAT_14382a4d0;
            allocator->FreeBuffer(data, (capacity & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct ArrayEntry : HavokArray<uint32_t>
{
    uint64_t metadata;
};

void FUN_14005e080(HavokArray<ArrayEntry>* array)
{
    ArrayEntry* entries = array->data;
    for (ptrdiff_t index = array->size - 1; index >= 0; --index)
        entries[index].ClearAndFree();

    array->ClearAndFree();
}
}   // namespace f4m_14005e080

// @f4 0x14005e220
namespace f4m_14005e220 {
extern "C" void* DAT_14382a4d0;
typedef void (*Fn)(void*, void*, uint32_t);

struct Arr {
    void* data;
    uint32_t f8;
    uint32_t flags;
};

void FUN_14005e220(Arr* self)
{
    uint32_t n = self->flags;
    self->f8 = 0;
    if ((int)n >= 0) {
        ((Fn*)DAT_14382a4d0)[4]((void*)&DAT_14382a4d0, self->data, (n & 0x3fffffffu) * 0x70);
    }
    self->data = nullptr;
    self->flags = 0x80000000u;
}
}   // namespace f4m_14005e220

// @f4 0x14005e280
namespace f4m_14005e280 {
// A reference-counted object: the low 16 bits of the counter word count references.
struct Referenced_14005e280
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Destroy(); // slot 3

    void RemoveReference()
    {
        if (memSize != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = counter;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(&counter, newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0)
            {
                Destroy();
            }
        }
    }

    union
    {
        volatile long counter; // 0x08
        struct
        {
            uint16_t references; // 0x08
            uint16_t memSize;    // 0x0A, zero for objects that are never freed
        };
    };
};

struct Allocator_14005e280
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern Allocator_14005e280 DAT_14382a4d0;

inline Allocator_14005e280& GetAllocator_14005e280()
{
    return DAT_14382a4d0;
}

// A counted pointer to such an object.
struct RefPtr_14005e280
{
    void Release()
    {
        if (object)
        {
            object->RemoveReference();
        }
        object = NULL;
    }

    Referenced_14005e280* object;
};

struct Array_14005e280
{
    void FUN_14005e280();

    RefPtr_14005e280*      data;             // 0x00
    int32_t                size;             // 0x08
    int32_t                capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Releases every element, last first, then frees the storage.
void Array_14005e280::FUN_14005e280()
{
    RefPtr_14005e280* elements = data;
    for (int32_t i = size - 1; i >= 0; --i)
    {
        elements[i].Release();
    }
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator_14005e280().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(RefPtr_14005e280));
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14005e280

// @f4 0x14005e350
namespace f4m_14005e350 {
// hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::~hkArray
// src: PDB 1.10.155 0x14005e350

// A reference-counted object. Only the counts and the virtual slot that runs
// when the last reference goes are needed here.
class hkReferencedObject
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void DeleteThis();  // +0x18

    union RefCount
    {
        uint32_t m_value;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_derefCount;
        } m_parts;
    } m_count;  // +0x8
};

// One element of the array. The first pointer is its only non-trivial member.
struct hknpConstraintCinfo
{
    hkReferencedObject* m_constraint;  // +0x0
    uint32_t m_constraintType;         // +0x8
    uint32_t m_bodyA;                  // +0xc
    uint32_t m_bodyB;                  // +0x10
    uint32_t m_flags;                  // +0x14
};

// The allocator interface. Slot 4 (+0x20) frees a block.
class hkMemoryAllocator
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void m_unk18();
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

// The heap allocator singleton, which overrides the free slot.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct hkArray
{
    hknpConstraintCinfo* m_data;  // +0x0
    int m_size;                   // +0x8
    int m_capacityAndFlags;       // +0xc
};

void FUN_14005e350(hkArray* self)
{
    hknpConstraintCinfo* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
    {
        hknpConstraintCinfo* element = &data[i];
        hkReferencedObject* object = element->m_constraint;
        if (object != 0 && object->m_count.m_parts.m_derefCount != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = object->m_count.m_value;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            }
            while (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->m_count.m_value),
                                               static_cast<long>(newValue),
                                               static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                object->DeleteThis();
            }
        }
        element->m_constraint = 0;
    }

    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.Deallocate(self->m_data,
                             (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hknpConstraintCinfo)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14005e350

// @f4 0x14005e420
namespace f4m_14005e420 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct Element_14005e420
{
    ~Element_14005e420() throw();
    char data[0x50];
};

void FUN_1414b01c0(Element_14005e420* self) throw();

Element_14005e420::~Element_14005e420() throw()
{
    FUN_1414b01c0(this);
}

struct hkArray_14005e420
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_14005e420();

    Element_14005e420* m_data;      // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
};

void hkArray_14005e420::FUN_14005e420()
{
    Element_14005e420* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Element_14005e420();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element_14005e420));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14005e420

// @f4 0x14005e4b0
namespace f4m_14005e4b0 {
// Empties an hkArray of 64-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

struct Element64
{
    unsigned char unknown000[0x40];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_14005e4b0();

    Element64* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_14005e4b0()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element64));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_14005e4b0

// @f4 0x14005e5a0
namespace f4m_14005e5a0 {
struct FUN_14005e5a0_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void FUN_14005e5a0(FUN_14005e5a0_Object** pointer)
{
    FUN_14005e5a0_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}
}   // namespace f4m_14005e5a0

// @f4 0x14005e600
namespace f4m_14005e600 {
class hkClass;

class hkReferencedObject14005e600 {
public:
    virtual ~hkReferencedObject14005e600();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e600 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e600 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e600(hkReferencedObject14005e600*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e600* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e600

// @f4 0x14005e660
namespace f4m_14005e660 {
class hkClass;

class hkReferencedObject14005e660 {
public:
    virtual ~hkReferencedObject14005e660();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e660 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e660 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e660(hkReferencedObject14005e660*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e660* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e660

// @f4 0x14005e6c0
namespace f4m_14005e6c0 {
class hkClass;

class hkReferencedObject14005e6c0 {
public:
    virtual ~hkReferencedObject14005e6c0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e6c0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e6c0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e6c0(hkReferencedObject14005e6c0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e6c0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e6c0

// @f4 0x14005e720
namespace f4m_14005e720 {
class hkClass;

class hkReferencedObject14005e720 {
public:
    virtual ~hkReferencedObject14005e720();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e720 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e720 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e720(hkReferencedObject14005e720*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e720* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e720

// @f4 0x14005e780
namespace f4m_14005e780 {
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

struct IndexArrays {
    void FUN_14005e780();

    uint64_t unk00;
    hkArray<uint16_t> first;
    hkArray<uint16_t> second;
};

// Frees both index arrays.
void IndexArrays::FUN_14005e780() {
    second.clearAndDeallocate();
    first.clearAndDeallocate();
}
}   // namespace f4m_14005e780

// @f4 0x14005e810
namespace f4m_14005e810 {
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
void FUN_14005e810(ValueBuffer* buffer)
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
}   // namespace f4m_14005e810

// @f4 0x14005e890
namespace f4m_14005e890 {
struct Member30
{
	char data[0x80];
};

struct Memberb0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	Memberb0 kb0;
};
extern void* DAT_142c4cc98[];
void FUN_14005e9e0(void* apThis);
void FUN_14005e780(void* apThis);
void FUN_1414d8570(Object* apThis);

void FUN_14005e890(Object* apThis)
{
	apThis->pVtable = DAT_142c4cc98;
	FUN_14005e9e0(&apThis->kb0);
	FUN_14005e780(&apThis->k30);
	FUN_1414d8570(apThis);
}
}   // namespace f4m_14005e890

// @f4 0x14005e8d0
namespace f4m_14005e8d0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

struct HavokReferenceOwnerPart_14005e8d0;
// destructor of the member at +0x20
void FUN_1414b01c0(HavokReferenceOwnerPart_14005e8d0* part);

// The member at +0x20.  src: reasoned
struct HavokReferenceOwnerPart_14005e8d0 {
    uint8_t data[0x38];
};

// An object with a member at +0x20 and an hkRefPtr<T> at +0x58.  src: reasoned
struct HavokReferenceOwner_14005e8d0 {
    void Release();

    uint8_t unk00[0x20];
    HavokReferenceOwnerPart_14005e8d0 part;
    hkReferencedObject* object;
};

// src: reasoned name (drops the held reference, then destroys the member at +0x20)
void HavokReferenceOwner_14005e8d0::Release()
{
    if (object)
        object->removeReference();
    object = 0;
    FUN_1414b01c0(&part);
}
}   // namespace f4m_14005e8d0

// @f4 0x14005e930
namespace f4m_14005e930 {
extern "C" {
    void FUN_14005e780(void* a);
    void* FUN_1414d8570(void* a);
}

void* FUN_14005e930(char* self)
{
    FUN_14005e780(self + 0x30);
    return FUN_1414d8570(self);
}
}   // namespace f4m_14005e930

// @f4 0x14005e950
namespace f4m_14005e950 {
class hkClass;

class hkReferencedObject14005e950 {
public:
    virtual ~hkReferencedObject14005e950();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14005e950 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14005e950 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14005e950(hkReferencedObject14005e950*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14005e950* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14005e950

// @f4 0x14005e9b0
namespace f4m_14005e9b0 {
extern "C" {
    void FUN_14005e9e0(void* a);
    void FUN_14005e780(void* a);
    void* FUN_1414d8570(void* a);
}
void* FUN_14005e9b0(char* self)
{
    FUN_14005e9e0(self + 0xb0);
    FUN_14005e780(self + 0x30);
    return FUN_1414d8570(self);
}
}   // namespace f4m_14005e9b0

// @f4 0x14005e9e0
namespace f4m_14005e9e0 {
// Allocator interface; only the release slot is used here.
struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, uint32_t size);
};

extern Allocator DAT_14382a4d0;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    Allocator* allocator = &DAT_14382a4d0;
    allocator->Free(memory, size);
}

// Growable array of 32-bit values; the capacity's top bit marks storage that must not be released.
struct ValueArray
{
    uint32_t* data;
    uint32_t size;
    int32_t capacity;
};

// An entry that owns a value array.
struct ArrayEntry
{
    ValueArray values;
    uint64_t reserved;
};

struct EntryArray
{
    ArrayEntry* data;
    uint32_t size;
    int32_t capacity;

    void FUN_14005e9e0();
};

// Releases every entry's values, then the entry storage itself, leaving the array empty.
void EntryArray::FUN_14005e9e0()
{
    ArrayEntry* entries = data;
    for (int64_t index = (int32_t)(size - 1); index >= 0; --index)
    {
        ValueArray& values = entries[index].values;
        int32_t valueCapacity = values.capacity;
        values.size = 0;
        if (valueCapacity >= 0)
        {
            ReleaseMemory(values.data, (valueCapacity & 0x3fffffff) * 4);
        }
        values.data = 0;
        values.capacity = (int32_t)0x80000000;
    }
    int32_t entryCapacity = capacity;
    size = 0;
    if (entryCapacity >= 0)
    {
        ReleaseMemory(data, (entryCapacity & 0x3fffffff) * 24);
    }
    data = 0;
    capacity = (int32_t)0x80000000;
}
}   // namespace f4m_14005e9e0

// @f4 0x14005eac0
namespace f4m_14005eac0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t DAT_145b02960;
void FUN_14005eac0()
{
    void* tls = __imp_TlsGetValue(DAT_145b02960);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, 0x10);
}
}   // namespace f4m_14005eac0

// @f4 0x14005eaf0
namespace f4m_14005eaf0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t DAT_145b02960;
void FUN_14005eaf0(uint64_t a)
{
    void* tls = __imp_TlsGetValue(DAT_145b02960);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, (uint32_t)a);
}
}   // namespace f4m_14005eaf0

// @f4 0x14005eb20
namespace f4m_14005eb20 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t DAT_145b02960;
void FUN_14005eb20(uint64_t a)
{
    void* tls = __imp_TlsGetValue(DAT_145b02960);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, (uint32_t)a);
}
}   // namespace f4m_14005eb20

// @f4 0x14005eb60
namespace f4m_14005eb60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void FUN_14005eb60(void* object)
{
    if (object == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    unsigned int size = 0x18;
    void* target = object;
    threadData->unknown058->unknown010(target, size);
}
}   // namespace f4m_14005eb60

// @f4 0x14005eba0
namespace f4m_14005eba0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t DAT_145b02960;
void FUN_14005eba0(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(DAT_145b02960);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x60);
}
}   // namespace f4m_14005eba0

// @f4 0x14005ebe0
namespace f4m_14005ebe0 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t DAT_145b02960;
void FUN_14005ebe0(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(DAT_145b02960);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x18);
}
}   // namespace f4m_14005ebe0

// @f4 0x14005ec20
namespace f4m_14005ec20 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005ec20 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005ec20 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_14005ec20(uint64_t a2);
};

void Cls14005ec20::FUN_14005ec20(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_14005ec20* tgt = *(DispatchTarget_14005ec20**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005ec20

// @f4 0x14005ec70
namespace f4m_14005ec70 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t DAT_145b02960;
void FUN_14005ec70(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(DAT_145b02960);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x50);
}
}   // namespace f4m_14005ec70

// @f4 0x14005ecb0
namespace f4m_14005ecb0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14005ecb0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14005ecb0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_14005ecb0(uint64_t a2);
};

void Cls14005ecb0::FUN_14005ecb0(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_14005ecb0* tgt = *(DispatchTarget_14005ecb0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14005ecb0

// @f4 0x14005ed00
namespace f4m_14005ed00 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_14005ed00(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14005ed00

// @f4 0x14005ee40
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_14005ee40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_14005ee40(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14005ee40
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x14005eeb0
namespace f4m_14005eeb0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14005eeb0 {
    hkRefPtr_14005eeb0& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_14005eeb0& hkRefPtr_14005eeb0::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_14005eeb0

// @f4 0x14005ef20
namespace f4m_14005ef20 {
extern "C" {
extern const uint8_t DAT_142c4cc80;
extern const uint8_t DAT_142c4cc38;
extern long DAT_145c08e70;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14005c1d0(void* object);
void FUN_14005df10(void* member);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* object, uint32_t flags);
}

// src: CellHfCollision and NiRefObject vtables identify the deleting destructor.
void* DestroyCellHfCollision(void* object, uint32_t flags)
{
    *static_cast<const void**>(object) = &DAT_142c4cc80;
    FUN_14005c1d0(object);
    FUN_14005df10(static_cast<uint8_t*>(object) + 0x10);
    *static_cast<const void**>(object) = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14005ef20

// @f4 0x14005efa0
namespace f4m_14005efa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

// src: PC_PDB_2019 0x14005efa0
hkArr* target_14005efa0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * sizeof(uint32_t)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_14005efa0
