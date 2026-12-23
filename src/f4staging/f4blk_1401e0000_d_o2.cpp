// src/f4staging/f4blk_1401e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1401ed020
namespace f4m_1401ed020 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1401ed020();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1401ed020()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1401ed020

// @f4 0x1401ed030
namespace f4m_1401ed030 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401ed030(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401ed030

// @f4 0x1401ed100
namespace f4m_1401ed100 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            DeleteThis();
        return remaining;
    }
};

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

class BSFixedString;
extern void FUN_141b41e60(BSFixedString*) throw();
class BSFixedString {
    const char* entry;
public:
    ~BSFixedString() { FUN_141b41e60(this); }
};

class SegmentMap;
extern void FUN_1401ec390(SegmentMap*) throw();
class SegmentMap {
    unsigned char tableState[40];
public:
    ~SegmentMap() { FUN_1401ec390(this); }
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiRefObject> geometry;
        NamedSegment segment;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1401ed100
void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    VatsEffectTarget::GeometrySegmentState* next = static_cast<VatsEffectTarget::GeometrySegmentState*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~GeometrySegmentState();
}
}   // namespace f4m_1401ed100

// @f4 0x1401ed170
namespace f4m_1401ed170 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown1401e7e60Object {
    long refCount;
};

void FUN_1401e7e60(Unknown1401e7e60Object* object);

// A buffer of references to Unknown1401e7e60Object.
struct Unknown1401ed170Buffer {
    Unknown1401e7e60Object** entries;
};

void FUN_1401ed170(Unknown1401ed170Buffer* buffer, uint32_t index, uint32_t count)
{
    Unknown1401e7e60Object** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown1401e7e60Object* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            FUN_1401e7e60(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(object, false);
        }
    }
}
}   // namespace f4m_1401ed170

// @f4 0x1401ed1f0
namespace f4m_1401ed1f0 {
class RefCounted_1401ed1f0 { public: virtual ~RefCounted_1401ed1f0(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray_1401ed1f0 { void* owner; RefCounted_1401ed1f0** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray_1401ed1f0::ReleaseRange(uint32_t index, uint32_t count) { RefCounted_1401ed1f0** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted_1401ed1f0* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace f4m_1401ed1f0

// @f4 0x1401ed240
namespace f4m_1401ed240 {
// FUN_1401ed240: releases a_count reference-counted entries of a small-buffer array, starting
// at a_index. Bit 31 of the header says the entries are stored inline instead of on the heap.

class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmallRefArray
{
    unsigned int header;
    union
    {
        RefCountedObject* inlineEntries[1];
        RefCountedObject** heapEntries;
    };
};

void FUN_1401ed240(SmallRefArray* a_array, unsigned int a_index, unsigned int a_count)
{
    RefCountedObject** entries = (a_array->header & 0x80000000) ? a_array->inlineEntries : a_array->heapEntries;
    RefCountedObject** entry = entries + a_index;
    for (unsigned int i = 0; i < a_count; ++i) {
        RefCountedObject* object = entry[i];
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_1401ed240

// @f4 0x1401ed2c0
namespace f4m_1401ed2c0 {
extern unsigned char DAT_145c08f00[];

void FUN_141b42100(void*, void*);
void* FUN_141b9a770();

void FUN_1401ed2c0()
{
    FUN_141b42100(DAT_145c08f00, FUN_141b9a770());
}
}   // namespace f4m_1401ed2c0

// @f4 0x1401ed300
namespace f4m_1401ed300 {
struct Object;

struct Member38_Object
{
	char data[0x68];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	unsigned char ua0;
};

extern char DAT_145c08f00[];
extern char DAT_145c08ef8[];
void FUN_1401ed8b0(void*, void*);
unsigned __int64 FUN_141b9a670(void*, unsigned int, void*);

void FUN_1401ed300(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	if (!apThis->ua0)
	{
	FUN_1401ed8b0(&apThis->k38, DAT_145c08f00);
	}
	unsigned __int64 r1 = FUN_141b9a670(&apThis->k38, (((unsigned char)((unsigned int)auiArg1) << 8) | (unsigned char)((unsigned int)auiArg2)) << 8, DAT_145c08ef8);
	unsigned __int64 v0 = r1;
	apThis->ua0 = 1;
}
}   // namespace f4m_1401ed300

// @f4 0x1401ed370
namespace f4m_1401ed370 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1401ed370 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1401ed370(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1401ed370::FUN_1401ed370(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1401ed370

// @f4 0x1401ed3b0
namespace f4m_1401ed3b0 {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1401ed3b0

// @f4 0x1401ed3e0
namespace f4m_1401ed3e0 {
void FUN_1401ed3e0()
{
}
}   // namespace f4m_1401ed3e0

// @f4 0x1401ed3f0
namespace f4m_1401ed3f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401ed3f0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1401ed3f0(Owner_1401ed3f0* p) { return p->value; }
}   // namespace f4m_1401ed3f0

// @f4 0x1401ed400
namespace f4m_1401ed400 {
unsigned int FUN_1401ed400(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1401ed400

// @f4 0x1401ed410
namespace f4m_1401ed410 {
struct Obj { char m_pad[1]; };
Obj* FUN_1401ed410(Obj* self) { return (Obj*)((char*)self + 0xc8); }
}   // namespace f4m_1401ed410

// @f4 0x1401ed420
namespace f4m_1401ed420 {
// FUN_1401ed420: float getter at offset 0xc.
// src: reasoned â€” movss getter shape.
struct Self1401ed420 {
    void* f00;
    int f08;
    float value;
};
float FUN_1401ed420(Self1401ed420* self) { return self->value; }
}   // namespace f4m_1401ed420

// @f4 0x1401ed430
namespace f4m_1401ed430 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401ed430 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1401ed430();
};

void* Cls1401ed430::FUN_1401ed430()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1401ed430

// @f4 0x1401ed450
namespace f4m_1401ed450 {
// FUN_1401ed450: float getter at offset 8.
// src: reasoned â€” movss getter shape.
struct Self1401ed450 {
    void* f00;
    float value;
};
float FUN_1401ed450(Self1401ed450* self) { return self->value; }
}   // namespace f4m_1401ed450

// @f4 0x1401ed460
namespace f4m_1401ed460 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* FUN_1401ed460(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_1401ed460

// @f4 0x1401ed470
namespace f4m_1401ed470 {
struct Object
{
    uint8_t unknown000[0x88];
    uint64_t unknown088;
    uint64_t unknown090;
};

bool FUN_1401ed470(Object* object)
{
    if (object->unknown088 == 0 && object->unknown090 == 0)
        return false;
    return true;
}
}   // namespace f4m_1401ed470

// @f4 0x1401ed490
namespace f4m_1401ed490 {
// Returns the object itself.
void* FUN_1401ed490(void* self) { return self; }
}   // namespace f4m_1401ed490

// @f4 0x1401ed4a0
namespace f4m_1401ed4a0 {
// Returns the object itself.
void* FUN_1401ed4a0(void* self) { return self; }
}   // namespace f4m_1401ed4a0

// @f4 0x1401ed4b0
namespace f4m_1401ed4b0 {
uint32_t FUN_1401ed4b0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3d);
    if (value1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
        return value2;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
    if (value2 > 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    return value3;
}
}   // namespace f4m_1401ed4b0

// @f4 0x1401ed4d0
namespace f4m_1401ed4d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1401ed4d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401ed4d0

// @f4 0x1401ed4e0
namespace f4m_1401ed4e0 {
unsigned __int64 FUN_1401ed4e0(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) + 17];
}
}   // namespace f4m_1401ed4e0

// @f4 0x1401ed4f0
namespace f4m_1401ed4f0 {
extern char DAT_145c08f00[];
unsigned __int64 FUN_141b9a770(unsigned __int64, unsigned int);
void FUN_141b42100(void*, unsigned __int64);

void FUN_1401ed4f0(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	unsigned __int64 r0 = FUN_141b9a770(auiArg0 + 0x38, ((unsigned char)auiArg1 << 0x10) | 0xff00);
	FUN_141b42100(DAT_145c08f00, r0);
}
}   // namespace f4m_1401ed4f0

// @f4 0x1401ed5f0
namespace f4m_1401ed5f0 {
class MemoryManager;

struct ReferencedResourceStorage1401ed5f0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1401e7e60(ReferencedResourceStorage1401ed5f0* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1401ed5f0(ReferencedResourceStorage1401ed5f0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1401e7e60(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1401ed5f0

// @f4 0x1401ed660
namespace f4m_1401ed660 {
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* a_mem, bool a_alignment);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_mgr, uint32_t* a_state);

inline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class VatsEffectTarget;
void FUN_1401e7e60(VatsEffectTarget* a_target);

class VatsEffectTarget {
public:
    long refCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* a_ptr) {
        if (_InterlockedDecrement(&a_ptr->refCount) == 0) {
            FUN_1401e7e60(a_ptr);
            MemoryManager::GetSingleton()->Deallocate(a_ptr, false);
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (ptr) {
            RefManager<T>::Release(ptr);
        }
    }

    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void FUN_1401ed170(uint32_t a_index, uint32_t a_count);
    void RemoveRange(uint32_t a_index, uint32_t a_count);
};

// src: reasoned
template <class T, class Allocator>
void BSTArray<T, Allocator>::RemoveRange(uint32_t a_index, uint32_t a_count) {
    if (a_count == size) {
        if (data) {
            uint32_t count = size;
            T* it = static_cast<T*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                it[i].~T();
            }
            size = 0;
        }
    } else {
        FUN_1401ed170(a_index, a_count);
        MoveItems(data, a_index, a_index + a_count, size - a_index - a_count, sizeof(T));
        size -= a_count;
    }
}

template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveRange(uint32_t, uint32_t);
}   // namespace f4m_1401ed660

// @f4 0x1401ed740
namespace f4m_1401ed740 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_1401ed660(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_1401ed740(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_1401ed740(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_1401ed660(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_1401ed740

// @f4 0x1401ed7b0
namespace f4m_1401ed7b0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_1401ed820(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_1401ed7b0(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_1401ed7b0(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_1401ed820(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_1401ed7b0

// @f4 0x1401ed820
namespace f4m_1401ed820 {
struct Arr {
    void* data;
    uint8_t unknown8[8];
    BSTArrayBase base;
};

void FUN_1401ed170(Arr* arr);

// Erases len items at start, compacting the tail with MoveItems.
void FUN_1401ed820(Arr* arr, uint32_t start, uint32_t len)
{
    uint32_t remaining = arr->base.size - start - len;
    uint32_t n = len;
    if (remaining < len)
        n = remaining;
    FUN_1401ed170(arr);
    arr->base.MoveItems(arr->data, start, arr->base.size - n, n, 8);
    arr->base.size -= len;
}
}   // namespace f4m_1401ed820

// @f4 0x1401ed8b0
namespace f4m_1401ed8b0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* pData;
};

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

typedef BSTScatterTableEntry<uint32_t, BSFixedString, BSTScatterTableDefaultKVStorage> SegmentEntryT;
typedef BSTScatterTableTraits<uint32_t, BSFixedString, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<SegmentEntryT>, 8> SegmentTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    static void NoOpFunctor(const uint32_t& key, const BSFixedString& value) throw();
};

struct SegmentEntry
{
    uint32_t key;
    BSFixedString value;
    SegmentEntry* next;
};

class BSGeometrySegmentFlagData
{
public:
    void SetAllSegmentBoneNames(const BSFixedString& arBoneName);

    char pad00[0xc];
    uint32_t count;             // 0x0c
    uint32_t freeIndex;         // 0x10
    uint32_t freeCount;         // 0x14
    char pad18[0x10];
    SegmentEntry* entries;      // 0x28
    BSFixedString BaseBoneName; // 0x30
};

// src: PC_PDB_2019 0x1401ed8b0
void BSGeometrySegmentFlagData::SetAllSegmentBoneNames(const BSFixedString& arBoneName)
{
    BaseBoneName = arBoneName;
    SegmentEntry* e = entries;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->next)
                {
                    BSTScatterTableKernel<SegmentTraits>::NoOpFunctor(e->key, e->value);
                    e->next = 0;
                    e->value.~BSFixedString();
                }
                ++e;
            } while (n);
        }
    }
    else
        count = 0;
    freeIndex = count;
    freeCount = count;
}
}   // namespace f4m_1401ed8b0

// @f4 0x1401ed950
namespace f4m_1401ed950 {
struct VatsEffectTarget_GeometrySegmentState;  // VatsEffectTarget::GeometrySegmentState
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>
struct VatsEffectTarget_GeometrySegmentStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void VatsEffectTarget_GeometrySegmentStateArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 64  /* sizeof(VatsEffectTarget::GeometrySegmentState) */);
}
}   // namespace f4m_1401ed950

// @f4 0x1401ed990
namespace f4m_1401ed990 {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1401ed990

// @f4 0x1401eda80
namespace f4m_1401eda80 {
struct Object;

struct Member38_Object
{
	char data[0x68];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	unsigned char ua0;
};

extern char DAT_145c08f00[];
unsigned __int64 FUN_1401ed8b0(void*, void*);

void FUN_1401eda80(Object* apThis)
{
	unsigned __int64 r0 = FUN_1401ed8b0(&apThis->k38, DAT_145c08f00);
	unsigned __int64 v0 = r0;
	apThis->ua0 = 0;
}
}   // namespace f4m_1401eda80

// @f4 0x1401edcb0
namespace f4m_1401edcb0 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e30;
extern __m128 DAT_142c63070;
extern __m128 DAT_142c63080;
extern __m128 DAT_142c63090;
extern __m128 DAT_142c630a0;
extern __m128 DAT_142c630b0;
extern __m128 DAT_142c630c0;

// Four-lane arcsine: polynomial on |x| <= 0.5, half-angle identity above it.
// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadAsin)
__m128 FUN_1401edcb0(const __m128* input) {
    __m128 a = _mm_andnot_ps(DAT_142db9e00, *input);
    a = _mm_min_ps(DAT_142db9e80, a);
    __m128 sign = _mm_and_ps(DAT_142db9e00, *input);

    __m128 lessLimit = _mm_cmplt_ps(a, DAT_142c63070);

    __m128 zGT = _mm_mul_ps(DAT_142db9eb0, _mm_sub_ps(DAT_142db9e80, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, DAT_142db9eb0);
    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(DAT_142c63080, z);
    zz = _mm_add_ps(DAT_142c63090, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142c630a0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142c630b0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142c630c0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(DAT_142db9e30, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

    return _mm_xor_ps(zz, sign);
}
}   // namespace f4m_1401edcb0

// @f4 0x1401eddb0
namespace f4m_1401eddb0 {
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142c63080;
extern const __m128 DAT_142db9eb0;
extern const __m128 DAT_142c63070;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142c63090;
extern const __m128 DAT_142c630a0;
extern const __m128 DAT_142c630b0;
extern const __m128 DAT_142c630c0;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 FUN_1401eddb0(__m128 value)
{
    __m128 magnitude = _mm_min_ps(DAT_142db9e80, _mm_andnot_ps(DAT_142db9e00, value));
    __m128 sign = _mm_and_ps(value, DAT_142db9e00);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, magnitude), DAT_142db9eb0);
    __m128 isSmall = _mm_cmplt_ps(magnitude, DAT_142c63070);
    __m128 isLarge = _mm_cmplt_ps(DAT_142db9eb0, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(DAT_142c63080, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142c63090), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142c630a0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142c630b0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142c630c0), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(DAT_142db9e30, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(DAT_142db9e30, _mm_xor_ps(selected, sign));
}
}   // namespace f4m_1401eddb0

// @f4 0x1401eded0
namespace f4m_1401eded0 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e30;
extern __m128 DAT_142c63070;
extern __m128 DAT_142c63080;
extern __m128 DAT_142c63090;
extern __m128 DAT_142c630a0;
extern __m128 DAT_142c630b0;
extern __m128 DAT_142c630c0;

// Scalar inverse-trigonometric approximation computed in vector registers.
float FUN_1401eded0(float value)
{
    __m128 input = _mm_load_ss(&value);
    __m128 sign = _mm_and_ps(DAT_142db9e00, input);
    __m128 magnitude = _mm_andnot_ps(DAT_142db9e00, input);
    __m128 clamped = _mm_min_ps(DAT_142db9e80, magnitude);
    __m128 remainder = _mm_sub_ps(DAT_142db9e80, clamped);
    __m128 small = _mm_cmplt_ps(clamped, DAT_142c63070);
    __m128 halved = _mm_mul_ps(remainder, DAT_142db9eb0);
    __m128 large = _mm_cmplt_ps(DAT_142db9eb0, clamped);
    __m128 root = _mm_sqrt_ps(halved);
    __m128 maskedRoot = _mm_and_ps(root, large);
    __m128 maskedClamped = _mm_andnot_ps(large, clamped);
    __m128 base = _mm_or_ps(maskedRoot, maskedClamped);
    __m128 square = _mm_mul_ps(clamped, clamped);
    __m128 maskedSquare = _mm_andnot_ps(large, square);
    __m128 maskedHalved = _mm_and_ps(large, halved);
    __m128 arg = _mm_or_ps(maskedSquare, maskedHalved);
    __m128 poly = _mm_mul_ps(arg, DAT_142c63080);
    poly = _mm_add_ps(poly, DAT_142c63090);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, DAT_142c630a0);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, DAT_142c630b0);
    poly = _mm_mul_ps(poly, arg);
    poly = _mm_add_ps(poly, DAT_142c630c0);
    poly = _mm_mul_ps(poly, arg);
    __m128 scaled = _mm_mul_ps(poly, base);
    __m128 biased = _mm_add_ps(scaled, base);
    __m128 doubled = _mm_add_ps(biased, biased);
    __m128 reflected = _mm_sub_ps(DAT_142db9e30, doubled);
    __m128 maskedReflected = _mm_and_ps(reflected, large);
    __m128 maskedBiased = _mm_andnot_ps(large, biased);
    __m128 result = _mm_or_ps(maskedReflected, maskedBiased);
    __m128 maskedResult = _mm_andnot_ps(small, result);
    __m128 maskedClampedSmall = _mm_and_ps(small, clamped);
    result = _mm_or_ps(maskedResult, maskedClampedSmall);
    result = _mm_xor_ps(result, sign);
    result = _mm_sub_ps(DAT_142db9e30, result);
    return _mm_cvtss_f32(result);
}
}   // namespace f4m_1401eded0
