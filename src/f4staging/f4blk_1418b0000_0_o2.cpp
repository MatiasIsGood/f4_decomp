// src/f4staging/f4blk_1418b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1418b0000
namespace f4m_1418b0000 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkbClipTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad18[0x8];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbClipTrigger>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    hkbClipTrigger* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbClipTrigger();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbClipTrigger)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418b0000

// @f4 0x1418b00e0
namespace f4m_1418b00e0 {
extern "C" void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int size);

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

struct hkbEventBase
{
    int m_id;
    uint8_t pad4[0x4];
    hkbEventPayload* m_payload;

    __forceinline __declspec(nothrow) hkbEventBase(const hkbEventBase& other)
        : m_id(other.m_id), m_payload(nullptr)
    {
        hkbEventPayload* const newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

struct hkbEventProperty : public hkbEventBase
{
    __forceinline __declspec(nothrow) hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other)
    {
    }
};

struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    signed char m_relativeToEndOfClip;
    signed char m_acyclic;
    signed char m_isAnnotation;

    __forceinline __declspec(nothrow) hkbClipTrigger(const hkbClipTrigger& other)
        : m_localTime(other.m_localTime),
          m_event(other.m_event),
          m_relativeToEndOfClip(other.m_relativeToEndOfClip),
          m_acyclic(other.m_acyclic),
          m_isAnnotation(other.m_isAnnotation)
    {
    }
};

class ArrayBase
{
public:
    void FUN_1418b00e0(hkMemoryAllocator& alloc, const hkbClipTrigger& t);

private:
    hkbClipTrigger* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void ArrayBase::FUN_1418b00e0(hkMemoryAllocator& alloc, const hkbClipTrigger& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(alloc, this, sizeof(hkbClipTrigger));
    }
    hkbClipTrigger* const dst = m_data + m_size;
    if (dst)
    {
        new (dst) hkbClipTrigger(t);
    }
    ++m_size;
}
}   // namespace f4m_1418b00e0

// @f4 0x1418b01f0
namespace f4m_1418b01f0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1418b01f0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1418b01f0

// @f4 0x1418b0240
namespace f4m_1418b0240 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1418b0240(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1418b0240

// @f4 0x1418b0290
namespace f4m_1418b0290 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1418b0290(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1418b0290

// @f4 0x1418b0440
namespace f4m_1418b0440 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkbClipTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad18[0x8];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbClipTrigger>::clear()
{
    hkbClipTrigger* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbClipTrigger();
    }
    m_size = 0;
}
}   // namespace f4m_1418b0440

// @f4 0x1418b04f0
namespace f4m_1418b04f0 {
struct _1418b04f0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _1418b04f0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _1418b04f0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1418b04f0_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0xf0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_1418b04f0

// @f4 0x1418b0560
namespace f4m_1418b0560 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1418b0560(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1418b0560

// @f4 0x1418b05c0
namespace f4m_1418b05c0 {
// Havok base class: one virtual destructor plus the dummy entry that pins the vtable layout.  // src: reasoned
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// The packed size and reference count of a reference-counted object.  // src: PDB 1.10.155
union hkMemSizeAndRefCount
{
    unsigned int m_packed;  // +0x00

    struct hkMemSizeAndRefCountParts
    {
        unsigned short m_referenceCount;  // +0x00
        unsigned short m_memSize;         // +0x02
    } m_parts;
};

// Reference-counted Havok object; the high 16 bits hold the allocation size, the low 16 bits the count.  // src: PDB 1.10.155
class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const { return nullptr; }
    virtual void deleteThisReferencedObject() {}

    void removeReference();

    hkMemSizeAndRefCount m_memSizeAndRefCount;  // +0x08
};

inline void hkReferencedObject::removeReference()
{
    if (m_memSizeAndRefCount.m_parts.m_memSize == 0)
        return;

    unsigned int previous;
    unsigned int updated;
    do
    {
        previous = m_memSizeAndRefCount.m_packed;
        updated = previous ^ ((previous ^ (previous - 1)) & 0xFFFF);
    } while (_InterlockedCompareExchange((long*)&m_memSizeAndRefCount.m_packed, updated, previous) != previous);

    if ((unsigned short)updated == 0)
        deleteThisReferencedObject();
}

// Payload of a behavior event, e.g. a clip trigger.  // src: PDB 1.10.155
class hkbEventPayload : public hkReferencedObject
{
};

// Event id plus its release-counted payload.  // src: PDB 1.10.155
struct hkbEventBase
{
    int m_id;                    // +0x00
    hkbEventPayload* m_payload;  // +0x08

    ~hkbEventBase()
    {
        if (m_payload != nullptr)
            m_payload->removeReference();
        m_payload = nullptr;
    }
};

struct hkbEventProperty : hkbEventBase
{
};

struct hkBool
{
    char m_bool;
};

// One time-stamped event of a clip generator.  // src: PDB 1.10.155
struct hkbClipTrigger
{
    float m_localTime;             // +0x00
    hkbEventProperty m_event;      // +0x08
    hkBool m_relativeToEndOfClip;  // +0x18
    hkBool m_acyclic;              // +0x19
    hkBool m_isAnnotation;         // +0x1A
};

// The heap allocator the Havok containers use: an object whose first word is its vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
    void* m_vtable;  // +0x00
};

extern hkContainerHeapAllocator DAT_14382a4d0;  // s_alloc

typedef void (*hkBufFreeFn)(hkContainerHeapAllocator* allocator, void* p, int numBytes);

// Growable array header shared by all Havok arrays.  // src: PDB 1.10.155
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;               // +0x00
    int m_size;              // +0x08
    int m_capacityAndFlags;  // +0x0C

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

// Drops every element and releases the storage.  // src: PDB 1.10.155
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    int count = this->m_size;
    T* data = this->m_data;
    for (__int64 i = count - 1; i >= 0; --i)
        data[i].~T();

    this->m_size = 0;
    if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
    {
        hkBufFreeFn bufFree = (hkBufFreeFn)((const void**)DAT_14382a4d0.m_vtable)[4];
        bufFree(&DAT_14382a4d0, this->m_data, this->getCapacity() * (int)sizeof(T));
    }
    this->m_data = nullptr;
    this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
}

template class hkArray<hkbClipTrigger, hkContainerHeapAllocator>;
}   // namespace f4m_1418b05c0

// @f4 0x1418b09d0
namespace f4m_1418b09d0 {
float FUN_1418ac690(void* object);

struct Data_1418b09d0 {
    char unk00[0x9c];
    float bonus;  // 9c
};

struct Object_1418b09d0 {
    char unk00[0xd0];
    Data_1418b09d0* data;  // d0
};

// src: reasoned; FUN_1418ac690's value plus the data +0x9c bonus. Name unknown.
float FUN_1418b09d0(Object_1418b09d0* object)
{
    return FUN_1418ac690(object) + object->data->bonus;
}
}   // namespace f4m_1418b09d0

// @f4 0x1418b0ad0
namespace f4m_1418b0ad0 {
extern "C" void FUN_1414d7200(void* self, void* src, uint32_t count);
extern "C" float DAT_14382a4d0;

struct Cls_1418b0ad0 {
    void* data;
    int32_t size;
    uint32_t capacity;
};

struct Src_1418b0ad0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

struct RefCounted_1418b0ad0 {
    uint8_t unk00[8];
    volatile long refCount;
    uint16_t unk0c;
};

extern "C" void FUN_1418b0ad0(Cls_1418b0ad0* self, Src_1418b0ad0* src)
{
    uint32_t cap = self->capacity & 0x3fffffff;
    if (self->size == cap) {
        FUN_1414d7200(&DAT_14382a4d0, self, 0x20);
    }
    uint8_t* slot = reinterpret_cast<uint8_t*>(self->data) + (static_cast<int64_t>(self->size) << 5);
    if (slot != nullptr) {
        *reinterpret_cast<uint32_t*>(slot) = src->unk00;
        *reinterpret_cast<uint32_t*>(slot + 8) = src->unk08;
        *reinterpret_cast<void**>(slot + 0x10) = nullptr;
        void* rsi = src->unk10;
        if (rsi != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rsi) + 0xa) != 0) {
            RefCounted_1418b0ad0* rc = reinterpret_cast<RefCounted_1418b0ad0*>(rsi);
            long old;
            do {
                old = rc->refCount;
                long next = old + 1;
                long delta = (next ^ old) & 0xffff;
                long desired = old ^ delta;
                if (_InterlockedCompareExchange(&rc->refCount, desired, old) == old) break;
            } while (true);
        }
        void* rdx = *reinterpret_cast<void**>(slot + 0x10);
        if (rdx != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rdx) + 0xa) != 0) {
            RefCounted_1418b0ad0* rc2 = reinterpret_cast<RefCounted_1418b0ad0*>(rdx);
            long old2;
            long result;
            do {
                old2 = rc2->refCount;
                long next = old2 - 1;
                long delta = (next ^ old2) & 0xffff;
                result = old2 ^ delta;
                if (_InterlockedCompareExchange(&rc2->refCount, result, old2) == old2) break;
            } while (true);
            if ((result & 0xffff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rdx);
                reinterpret_cast<void(*)(void*)>(vtbl[3])(rdx);
            }
        }
        *reinterpret_cast<void**>(slot + 0x10) = rsi;
        *reinterpret_cast<uint8_t*>(slot + 0x18) = src->unk18;
        *reinterpret_cast<uint8_t*>(slot + 0x19) = src->unk19;
        *reinterpret_cast<uint8_t*>(slot + 0x1a) = src->unk1a;
    }
    self->size++;
}
}   // namespace f4m_1418b0ad0

// @f4 0x1418b0c30
namespace f4m_1418b0c30 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418b0c30(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418b0c30

// @f4 0x1418b0ca0
namespace f4m_1418b0ca0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418b0ca0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418b0ca0

// @f4 0x1418b0d10
namespace f4m_1418b0d10 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418b0d10(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418b0d10

// @f4 0x1418b0d80
namespace f4m_1418b0d80 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418b0d80(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418b0d80

// @f4 0x1418b0e60
namespace f4m_1418b0e60 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1418b0e60(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1418b0e60

// @f4 0x1418b0ec0
namespace f4m_1418b0ec0 {
// A game-side payload object; its reference-counting behaviour comes from the shared Havok base.
struct hkbEventPayload : hkReferencedObject
{
};

struct hkbEventBase
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;

    hkbEventBase()
      : m_id(-1), m_payload(nullptr)
    {
    }
};

struct hkbEventProperty : hkbEventBase
{
};

// src: PDB 1.10.155
struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    bool m_relativeToEndOfClip;
    bool m_acyclic;
    bool m_isAnnotation;

    hkbClipTrigger()
      : m_localTime(0.0f), m_event(), m_relativeToEndOfClip(false), m_acyclic(false), m_isAnnotation(false)
    {
    }
};

// The clip-trigger array; its kept copy of the header's force-inlined setSize is 0x1418b0ec0.
struct hkbClipTriggerArray : hkArray<hkbClipTrigger, hkContainerHeapAllocator>
{
    void FUN_1418b0ec0(int size);
};

// src: PC_PDB_2019 0x1418b0ec0 (hkArray<hkbClipTrigger, hkContainerHeapAllocator>::setSize; sibling 0x1418b02f0)
void hkbClipTriggerArray::FUN_1418b0ec0(int size)
{
    setSize(size);
}
}   // namespace f4m_1418b0ec0
