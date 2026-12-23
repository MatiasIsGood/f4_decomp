// src/f4staging/f4blk_140f90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f9f050
namespace f4m_140f9f050 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_140f9f050(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_140f9f050

// @f4 0x140f9f0c0
namespace f4m_140f9f0c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140f9f0c0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140f9f0c0

// @f4 0x140f9f110
namespace f4m_140f9f110 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_140f9f110(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_140f9f110

// @f4 0x140f9f1a0
namespace f4m_140f9f1a0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_140f9f1a0(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_140f9f1a0

// @f4 0x140f9f3c0
namespace f4m_140f9f3c0 {
uint64_t FUN_141d83d40(uint64_t, uint32_t);

bool FUN_140f9f3c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = FUN_141d83d40(value3, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint8_t*>(value5) = static_cast<uint8_t>(callResult1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1);
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(value7);
    return value8 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140f9f3c0

// @f4 0x140f9f400
namespace f4m_140f9f400 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140f9f400(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f9f400

// @f4 0x140f9f450
namespace f4m_140f9f450 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* FUN_140f9f450(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f9f450

// @f4 0x140f9f4c0
namespace f4m_140f9f4c0 {
extern void* DAT_1459d6e08;
extern const void* const DAT_142d51c18[];
void FUN_1417399c0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSRagdollContactListenerModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSRagdollContactListenerModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d51c18;
    DAT_1459d6e08 = nullptr;
    FUN_1417399c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140f9f4c0

// @f4 0x140f9f530
namespace f4m_140f9f530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f9ef50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f9f530(void* apArg1, int apArg2)
{
    FUN_140f9ef50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140f9f530

// @f4 0x140f9f590
namespace f4m_140f9f590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140f9f590(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140f9f590

// @f4 0x140f9f5f0
namespace f4m_140f9f5f0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

extern const char DAT_1437b2560[];

// Havok hkArray (hkArrayBase layout: m_data, m_size, m_capacityAndFlags)
template <class T>
class hkArray
{
public:
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ContactListenerData_140f9f5f0
{
    ContactListenerData_140f9f5f0() throw()
        : pName(DAT_1437b2560), f0c(0), f10(0), f14(0),
          d28(0), d30(0), d38(0), d50(0) {}

    char pad00[0xc];
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
    const char* pName;               // 0x18
    char pad20[0x8];
    uint64_t d28;
    uint64_t d30;
    uint64_t d38;
    hkArray<void*> contacts;         // 0x40
    uint32_t d50;
};

struct ContactListenerArray_140f9f5f0 : public BSTSmallArrayHeapAllocator<0x6e0>
{
    BSTArrayBase base;

    uint32_t FUN_140f9f5f0();
};

// src: PC_PDB_2019 0x140f9f5f0 (BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::Add)
uint32_t ContactListenerArray_140f9f5f0::FUN_140f9f5f0()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6e0> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ContactListenerData_140f9f5f0));
    if (index != 0xffffffff)
    {
        ContactListenerData_140f9f5f0* element = &((ContactListenerData_140f9f5f0*)GetData())[index];
        if (element)
            new (element) ContactListenerData_140f9f5f0();
    }
    return index;
}
}   // namespace f4m_140f9f5f0

// @f4 0x140f9f6b0
namespace f4m_140f9f6b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x6e0>, public BSTArrayBase {
public:
    uint32_t FUN_140f9f6b0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f9f6b0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6e0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 88);
}
}   // namespace f4m_140f9f6b0

// @f4 0x140f9f6f0
namespace f4m_140f9f6f0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_140f9f6f0(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_140f9f6f0

// @f4 0x140f9f740
namespace f4m_140f9f740 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140f9f740(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 1760); }
}   // namespace f4m_140f9f740

// @f4 0x140f9f750
namespace f4m_140f9f750 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140f9f750(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140f9f750

// @f4 0x140f9f7f0
namespace f4m_140f9f7f0 {
extern "C" {
void FUN_140f9ef50(void* elem);
void FUN_141b11be0(void* arr);
}

struct _Elem_140f9f7f0 {
    uint8_t raw[0x58];
    ~_Elem_140f9f7f0() { FUN_140f9ef50(this); }
};

struct _SmallArr_140f9f7f0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x6e0];
    };
    uint32_t size;

    _Elem_140f9f7f0* Data() {
        return local ? (_Elem_140f9f7f0*)inlineBuf : (_Elem_140f9f7f0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140f9f7f0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140f9f7f0();
            ++p;
        }
    }

    void ClearElements_140f9f7f0(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140f9f7f0::ClearElements_140f9f7f0(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140f9f7f0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140f9f7f0

// @f4 0x140f9f880
namespace f4m_140f9f880 {
struct TreePage
{
    uint64_t keys[6];
    TreePage* nextFree;
};

struct PageReleasePolicy {};
struct PageTree;

void FUN_140f9d2c0(PageTree* tree, TreePage** root, const PageReleasePolicy* policy,
                   bool releaseStorage);
void FUN_141b138c0(PageTree* tree, TreePage* page);

struct PageTree
{
    void* allocator;
    uint32_t size;
    uint32_t activeSlots;
    TreePage* root;
    TreePage* freePages;

    void FUN_140f9f880(bool releaseStorage);
};

void PageTree::FUN_140f9f880(bool releaseStorage)
{
    PageReleasePolicy policy;
    FUN_140f9d2c0(this, &root, &policy, releaseStorage);
    if (releaseStorage)
    {
        TreePage* page = freePages;
        if (page)
        {
            do
            {
                TreePage* released = page;
                page = page->nextFree;
                FUN_141b138c0(this, released);
            } while (page);
        }
    }
    size = 0;
}
}   // namespace f4m_140f9f880

// @f4 0x140f9f970
namespace f4m_140f9f970 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140f9f970();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140f9f970()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_140f9f970

// @f4 0x140f9f980
namespace f4m_140f9f980 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140f9f980(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140f9f980

// @f4 0x140f9f9d0
namespace f4m_140f9f9d0 {
void FUN_141b138c0(void);

void FUN_140f9f9d0(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140f9f9d0

// @f4 0x140f9fa40
namespace f4m_140f9fa40 {
namespace {
    struct ContactListenerData;
}
extern void FUN_140f9ef50(ContactListenerData* element);

namespace {
    struct ContactListenerData {
        unsigned char storage[88];
        ~ContactListenerData() { FUN_140f9ef50(this); }
    };
}

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140f9fa40
void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    ContactListenerData* elements = static_cast<ContactListenerData*>(GetData()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        elements[i].~ContactListenerData();
}
}   // namespace f4m_140f9fa40

// @f4 0x140f9fb10
namespace f4m_140f9fb10 {
struct Resource;

struct ResourcePointer {
    Resource* object;
};

struct ResourceEntry {
    ResourcePointer value;
    ResourceEntry* next;
};

struct ResourceSet {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResourceEntry* chainEnd;
    void* allocator;
    ResourceEntry* entries;
};

void FUN_141b10830(uint32_t* hash, const Resource* key, uint32_t seed);
bool FUN_140f9d940(const ResourceSet*, ResourceEntry*, uint32_t hash,
    const ResourcePointer& key, ResourcePointer& result);

bool FUN_140f9fb10(const ResourceSet* set, const ResourcePointer& key, ResourcePointer& result)
{
    uint32_t hash;
    FUN_141b10830(&hash, key.object, 0);
    return FUN_140f9d940(set, set->entries, hash, key, result);
}
}   // namespace f4m_140f9fb10

// @f4 0x140f9fc50
namespace f4m_140f9fc50 {
struct HashEntry_140f9fc50
{
    uint64_t value;     // 00
    HashEntry_140f9fc50* next;    // 08
};

struct HashTable_140f9fc50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140f9fc50* FUN_140f9fc50(HashTable_140f9fc50* table, HashEntry_140f9fc50* entries)
{
    HashEntry_140f9fc50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140f9fc50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140f9fc50

// @f4 0x140f9fca0
namespace f4m_140f9fca0 {
// FUN_140f9fca0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140f9fca0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140f9fca0(const Entry_140f9fca0* a_it, const Entry_140f9fca0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140f9fca0* FUN_140f9fca0(Entry_140f9fca0* a_begin, Entry_140f9fca0* a_end)
{
    while (IsEmpty_140f9fca0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140f9fca0

// @f4 0x140f9fcc0
namespace f4m_140f9fcc0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140f9fcc0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140f9fcc0

// @f4 0x140f9fd50
namespace f4m_140f9fd50 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_1459d6e08;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_140f9fd50() {
    if (DAT_1459d6e08) {
        DAT_1459d6e08->Destroy(false);
        DAT_1459d6e08 = nullptr;
    }
}
}   // namespace f4m_140f9fd50

// @f4 0x140f9fd80
namespace f4m_140f9fd80 {
// BSRagdollContactListenerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSRagdollContactListenerModifierInterface {
public:
    virtual ~BSRagdollContactListenerModifierInterface();
};

extern BSRagdollContactListenerModifierInterface* g_1459d6e08;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>
struct BSRagdollContactListenerModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSRagdollContactListenerModifierInterfaceSDMBase::KillSDM()
{
    if (g_1459d6e08) {
        g_1459d6e08->~BSRagdollContactListenerModifierInterface();
        g_1459d6e08 = nullptr;
    }
}
}   // namespace f4m_140f9fd80

// @f4 0x140f9fdb0
namespace f4m_140f9fdb0 {
struct Anonymous_namespace_ContactListenerData;  // `anonymous_namespace'::ContactListenerData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<`anonymous_namespace'::ContactListenerData, BSTSmallArrayHeapAllocator<1760>>
struct Anonymous_namespace_ContactListenerDataArraySmall1760 : BSTSmallArrayHeapAllocator<1760>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ContactListenerDataArraySmall1760::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 88  /* sizeof(`anonymous_namespace'::ContactListenerData) */);
}
}   // namespace f4m_140f9fdb0

// @f4 0x140f9fdf0
namespace f4m_140f9fdf0 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_140f9fdf0(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_140f9fdf0

// @f4 0x140f9fe70
namespace f4m_140f9fe70 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_140f9fe70(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_140f9fe70

// @f4 0x140f9fec0
namespace f4m_140f9fec0 {
// Does nothing (an empty override or callback).
void FUN_140f9fec0()
{
}
}   // namespace f4m_140f9fec0

// @f4 0x140f9fed0
namespace f4m_140f9fed0 {
unsigned int FUN_140f9fed0(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_140f9fed0

// @f4 0x140f9fee0
namespace f4m_140f9fee0 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
};

void* FUN_140f9fee0(TaggedPointer* object)
{
    if ((object->flags & 0x80000000u) != 0)
        return &object->value;
    return object->value;
}
}   // namespace f4m_140f9fee0

// @f4 0x140f9ff00
namespace f4m_140f9ff00 {
// Hands the object back unchanged; used where a predicate wants the pointer.
void* FUN_140f9ff00(void* apObject)
{
    return apObject;
}
}   // namespace f4m_140f9ff00

// @f4 0x140f9ff10
namespace f4m_140f9ff10 {
void* FUN_140f9ff10(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff10

// @f4 0x140f9ff20
namespace f4m_140f9ff20 {
void* FUN_140f9ff20(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff20

// @f4 0x140f9ff30
namespace f4m_140f9ff30 {
// FUN_140f9ff30: indexed qword field getter, table at 0x30.
// src: reasoned â€” unsigned index keeps the zero-extend + scaled load (L37).
long long FUN_140f9ff30(void* self, unsigned int index) {
    return *(long long*)((char*)self + 0x30 + (size_t)index * 8);
}
}   // namespace f4m_140f9ff30

// @f4 0x140f9ff40
namespace f4m_140f9ff40 {
struct Self140f9ff40 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28;
    void* value;
};

// src: reasoned — returns the element after the one indexed
void* FUN_140f9ff40(Self140f9ff40* self, unsigned int index)
{
    return (&self->value)[index + 1];
}
}   // namespace f4m_140f9ff40

// @f4 0x140f9ff50
namespace f4m_140f9ff50 {
extern char DAT_1437b2560;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140f9ff50() const;
};

const void* BGSProcedureRangeExecState::FUN_140f9ff50() const
{
    return &DAT_1437b2560;
}
}   // namespace f4m_140f9ff50

// @f4 0x140f9ff60
namespace f4m_140f9ff60 {
void* FUN_140f9ff60(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff60

// @f4 0x140f9ff70
namespace f4m_140f9ff70 {
void* FUN_140f9ff70(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff70

// @f4 0x140f9ff80
namespace f4m_140f9ff80 {
void* FUN_140f9ff80(void* value)
{
    return value;
}
}   // namespace f4m_140f9ff80

// @f4 0x140f9ff90
namespace f4m_140f9ff90 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6E0>>::Reallocate (vtable slot 1).  src: RTTI
// The shared template cannot take a member named FUN_140f9ff90, so this stand-in repeats its layout.
// FUN_141b11a60: the small-array allocator's Reallocate, given the size of its inline buffer last.
bool FUN_141b11a60(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);

struct BSTSmallArrayAllocatorFunctor6E0
{
    bool FUN_140f9ff90(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    void* vtable;     // +00
    void* allocator;  // +08
};

bool BSTSmallArrayAllocatorFunctor6E0::FUN_140f9ff90(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return FUN_141b11a60(allocator, minCount, frontCount, shiftCount, backCount, itemSize, 0x6E0);
}
}   // namespace f4m_140f9ff90

// @f4 0x140f9fff0
namespace f4m_140f9fff0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140f9fff0
{
    unsigned __int64 key;
    Entry_FUN_140f9fff0* next;
};

struct Table_FUN_140f9fff0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140f9fff0* entries;
};

void FUN_140fa0450(Table_FUN_140f9fff0* table, Entry_FUN_140f9fff0* entries, unsigned int hash, Entry_FUN_140f9fff0* source);

void FUN_140f9fff0(Table_FUN_140f9fff0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140f9fff0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140f9fff0* entries = (Entry_FUN_140f9fff0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140f9fff0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140f9fff0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_140fa0450(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140f9fff0
