// src/f4staging/f4blk_140730000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <limits.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14073c0a0
namespace f4m_14073c0a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14073c0a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14073c0a0

// @f4 0x14073c0c0
namespace f4m_14073c0c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14073c0c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14073c0c0

// @f4 0x14073c110
namespace f4m_14073c110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14073c110(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14073c110

// @f4 0x14073c160
namespace f4m_14073c160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14073c160(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14073c160

// @f4 0x14073c1e0
namespace f4m_14073c1e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct CacheKey {  // src: reasoned name from the hash and reference count
    uint32_t hash;
    uint32_t keyIndex;
    uint32_t keyFlags;
    volatile long refCount;
};

struct CacheValue;
struct CacheValueHandle {  // src: reasoned name from the value pointer
    const CacheValue* value;
};

struct CacheValueSource {  // src: reasoned name from the indirect value access
    const CacheValueHandle* handle;
};

struct CacheEntry {  // src: reasoned name from the table slots
    CacheKey key;
    CacheValue* value;
    void* firstLink;
    void* secondLink;
    uint32_t flags;
};

struct CacheAccessState {  // src: reasoned name from the reader count and writer bit
    volatile long nativeValue;

    long CompareExchange(const CacheAccessState& desired, const CacheAccessState& expected)
    {
        return _InterlockedCompareExchange(&nativeValue, desired.nativeValue, expected.nativeValue);
    }

    bool TryPromote()
    {
        CacheAccessState desired = { LONG_MIN };
        CacheAccessState expected = { 1 };
        return CompareExchange(desired, expected) == 1;
    }

    void ExchangeAfterFence(long replacement)
    {
        CacheAccessState desired = { replacement };
        _mm_mfence();
        _InterlockedExchange(&nativeValue, desired.nativeValue);
    }
};

struct CacheLockBackoff {  // src: reasoned name from the spin count and sleep intervals
    uint32_t retries;

    void Wait()
    {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct EntryCache {  // src: reasoned name from the hashed slots and retained entries
    CacheAccessState access;
    CacheEntry** slots;
    uint32_t capacity;
    uint32_t deletedCount;
    uint32_t entryCount;
    uint32_t growthThreshold;
    uint32_t revision;

    CacheEntry* GetOrInsert(const CacheKey& key, const CacheValueSource& source);
};

extern CacheEntry DAT_1436d4100;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

CacheEntry* FUN_140196950(EntryCache* cache, const CacheKey& key);
void FUN_140198020(EntryCache* cache);
CacheEntry** FUN_140198660(EntryCache* cache, const CacheKey& key, CacheEntry* deletedEntry);
void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
void FUN_141b6cfb0(CacheKey* destination, const CacheKey& key);
void FUN_141b71b00(const CacheValue* value, CacheValue** destination);
void* FUN_141b7db90(uint32_t size);
void FUN_141b7dbe0(void* block);

// src: reasoned name from looking up and inserting a reference-counted entry
CacheEntry* EntryCache::GetOrInsert(const CacheKey& key, const CacheValueSource& source)
{
    CacheEntry* const deletedEntry = &DAT_1436d4100;
    CacheEntry* entry = nullptr;
    CacheLockBackoff backoff = { 0 };
    do {
        long readers = access.nativeValue & LONG_MAX;
        CacheAccessState expected = { readers };
        CacheAccessState desired = { readers + 1 };
        long observed = access.CompareExchange(desired, expected);
        while (observed != readers) {
            if (observed < 0) {
                backoff.Wait();
                readers = access.nativeValue;
            } else {
                readers = observed;
            }
            readers &= LONG_MAX;
            expected.nativeValue = readers;
            desired.nativeValue = readers + 1;
            observed = access.CompareExchange(desired, expected);
        }

        CacheEntry** slot = FUN_140198660(this, key, deletedEntry);
        if (slot) {
            CacheEntry* current = *slot;
            unsigned int replacingDeleted = current == deletedEntry;
            if (!replacingDeleted && current) {
                _InterlockedIncrement(&current->key.refCount);
                entry = current;
                _mm_mfence();
                _InterlockedDecrement(&access.nativeValue);
                continue;
            }

            if (entryCount + 1 < growthThreshold) {
                bool promoted = access.TryPromote();
                if (!promoted) {
                    _InterlockedDecrement(&access.nativeValue);
                    backoff.Wait();
                    continue;
                }

                _mm_mfence();
                entry = FUN_140196950(this, key);
                FUN_141b71b00(source.handle->value, &entry->value);
                if (capacity > 32 && deletedCount > capacity / 2) {
                    FUN_140198020(this);
                    uint32_t mask = capacity - 1;
                    uint32_t index = entry->key.hash & mask;
                    CacheEntry** currentSlots = slots;
                    uint32_t remaining = mask;
                    do {
                        if (!currentSlots[index]) {
                            currentSlots[index] = entry;
                            remaining = 1;
                        } else {
                            index = (index * 5 + 1) & mask;
                        }
                    } while (--remaining);
                    ++entryCount;
                    ++revision;
                } else {
                    *slot = entry;
                    deletedCount -= replacingDeleted;
                    ++entryCount;
                    ++revision;
                }
                access.ExchangeAfterFence(0);
                continue;
            }
        }

        bool promoted = access.TryPromote();
        if (!promoted) {
            _InterlockedDecrement(&access.nativeValue);
            backoff.Wait();
            continue;
        }

        _mm_mfence();
        uint32_t newCapacity = capacity << 1;
        CacheEntry** newSlots = static_cast<CacheEntry**>(FUN_141b7db90(newCapacity * 8));
        memset(newSlots, 0, newCapacity * sizeof(*newSlots));
        for (uint32_t i = 0; i < capacity; ++i) {
            CacheEntry** currentSlots = slots;
            CacheEntry* current = currentSlots[i];
            if (current && current != &DAT_1436d4100) {
                uint32_t mask = newCapacity - 1;
                uint32_t index = mask & current->key.hash;
                uint32_t remaining = mask;
                do {
                    if (!newSlots[index]) {
                        newSlots[index] = current;
                        remaining = 1;
                    } else {
                        index = (index * 5 + 1) & mask;
                    }
                } while (--remaining);
            }
        }

        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        CacheEntry* storage = static_cast<CacheEntry*>(DAT_1438cc980.Allocate(sizeof(CacheEntry), 0, false));
        if (storage) {
            FUN_141b6cfb0(&storage->key, key);
            storage->firstLink = nullptr;
            storage->secondLink = nullptr;
            storage->flags = 0;
            entry = storage;
        } else {
            entry = nullptr;
        }
        FUN_141b71b00(source.handle->value, &entry->value);

        uint32_t mask = newCapacity - 1;
        uint32_t index = entry->key.hash & mask;
        uint32_t remaining = mask;
        do {
            if (!newSlots[index]) {
                newSlots[index] = entry;
                remaining = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        } while (--remaining);

        FUN_141b7dbe0(slots);
        uint32_t newThreshold = (newCapacity * 2) / 3;
        capacity = newCapacity;
        slots = newSlots;
        deletedCount = 0;
        if (newThreshold < 16) {
            newThreshold = 16;
        }
        ++entryCount;
        ++revision;
        growthThreshold = newThreshold;

        access.ExchangeAfterFence(0);
    } while (!entry);

    return entry;
}
}   // namespace f4m_14073c1e0

// @f4 0x14073c590
namespace f4m_14073c590 {
struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

extern const NiMatrix3 DAT_143848810;

struct TargetEntry
{
    NiMatrix3 rotation;
    void* target;
    uint32_t state;

    TargetEntry(void* object) : rotation(DAT_143848810), target(object), state(0) {}
};

struct TargetEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t FUN_14073c590(void* object);
};

uint32_t TargetEntryArray::FUN_14073c590(void* object)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(TargetEntry));
    if (index != 0xFFFFFFFF)
        new (static_cast<TargetEntry*>(data) + index) TargetEntry(object);
    return index;
}
}   // namespace f4m_14073c590

// @f4 0x14073c610
namespace f4m_14073c610 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

extern const NiMatrix3 DAT_143848810;

struct TargetEntry
{
    NiMatrix3 rotation;
    void* target;
    uint32_t state;

    TargetEntry(void* object) : rotation(DAT_143848810), target(object), state(0) {}
};

struct TargetEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t FUN_14073c610(void* object);
};

// BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Add<NiNode * __ptr64> in the 2019 PC symbols; placeholder name kept (template: BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>::Add<NiNode * __ptr64>)
uint32_t TargetEntryArray::FUN_14073c610(void* object)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(TargetEntry));
    if (index != 0xFFFFFFFF)
        new (static_cast<TargetEntry*>(data) + index) TargetEntry(object);
    return index;
}
}   // namespace f4m_14073c610

// @f4 0x14073c760
namespace f4m_14073c760 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14073c760(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14073c760

// @f4 0x14073c7b0
namespace f4m_14073c7b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_14073c7b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14073c7b0

// @f4 0x14073c800
namespace f4m_14073c800 {
// src: PC_PDB_2019 0x14073c800

extern "C" const void* DAT_142c4a948;
extern "C" const void* DAT_142c496c8;
extern "C" const __m128 DAT_143848810;
extern "C" const __m128 DAT_143848820;
extern "C" const __m128 DAT_143848830;

class NiAVObject;

struct TargetArray {
    char* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

extern "C" uint32_t FUN_141b10d80(void* base, void* functor, uint32_t capacity, uint32_t itemSize);

struct AllocatorFunctor {
    const void* vtable;
    TargetArray* allocator;
    AllocatorFunctor(TargetArray* a) : vtable(&DAT_142c4a948), allocator(a) {}
    ~AllocatorFunctor() { vtable = &DAT_142c496c8; }
};

struct FunctorCapture {
    TargetArray* array;
};

struct FunctorClosure {
    FunctorCapture* capture;
};

struct SourceArray {
    const NiAVObject** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

uint32_t FUN_14073c800(const SourceArray* self, const FunctorClosure* functor) {
    const NiAVObject* const* cur = self->size == 0 ? nullptr : self->data;
    const NiAVObject* const* end = self->size == 0 ? nullptr : self->data + self->size;
    for (; cur != end; ++cur) {
        const NiAVObject* obj = *cur;
        TargetArray* target = functor->capture->array;
        uint32_t idx = FUN_141b10d80(&target->size, &AllocatorFunctor(target), target->capacity, 0x40);
        if (idx != (uint32_t)-1) {
            char* elem = target->data + ((size_t)idx << 6);
            if (elem) {
                _mm_store_ps((float*)elem, _mm_load_ps((const float*)&DAT_143848810));
                _mm_store_ps((float*)elem + 4, _mm_load_ps((const float*)&DAT_143848820));
                _mm_store_ps((float*)elem + 8, _mm_load_ps((const float*)&DAT_143848830));
                *(const NiAVObject**)(elem + 0x30) = obj;
                *(uint32_t*)(elem + 0x38) = 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14073c800

// @f4 0x14073c910
namespace f4m_14073c910 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_14073c910(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_14073c910

// @f4 0x14073c970
namespace f4m_14073c970 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_14073c970(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_14073c970

// @f4 0x14073c9d0
namespace f4m_14073c9d0 {
struct Node_14073c9d0;
struct Leaf_14073c9d0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14073c9d0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14073c9d0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14073c9d0* AsLeaf();
};

struct Node_14073c9d0 {
    uint8_t unk00[0x128];
    Object_14073c9d0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14073cdb0(void* visitor, Leaf_14073c9d0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14073c9d0(Object_14073c9d0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14073c9d0* leaf = object->AsLeaf()) {
            result = FUN_14073cdb0(visitor, leaf);
        } else if (Node_14073c9d0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14073c9d0* child = node->children[i];
                result = FUN_14073c9d0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14073c9d0

// @f4 0x14073ca90
namespace f4m_14073ca90 {
struct Node_14073ca90;
struct Leaf_14073ca90;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14073ca90 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14073ca90* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14073ca90* AsLeaf();
};

struct Node_14073ca90 {
    uint8_t unk00[0x128];
    Object_14073ca90** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14073ce50(void* visitor, Leaf_14073ca90* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14073ca90(Object_14073ca90* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14073ca90* leaf = object->AsLeaf()) {
            result = FUN_14073ce50(visitor, leaf);
        } else if (Node_14073ca90* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14073ca90* child = node->children[i];
                result = FUN_14073ca90(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14073ca90

// @f4 0x14073cb50
namespace f4m_14073cb50 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct Array
{
    ArrayStorage storage;
    uint32_t count;
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
uint32_t* FUN_141b10d00(uint32_t* count);

Array* FUN_14073cb50(Array* array)
{
    FUN_141b10fd0(&array->storage);
    FUN_141b10d00(&array->count);
    return array;
}
}   // namespace f4m_14073cb50

// @f4 0x14073cb90
namespace f4m_14073cb90 {
// ConcreteTempEffectFactory<BSTerrainEffect, 0>
struct BSTerrainEffectFactory
{
    const void* vtable;
};

extern const void* const DAT_142cfe3c0[];  // ConcreteTempEffectFactory<BSTerrainEffect, 0> vftable

void FUN_14072e470(uint32_t functorType, BSTerrainEffectFactory* factory);  // TempEffectFactory registry: register type

// src: RTTI ConcreteTempEffectFactory<BSTerrainEffect,0> (constructor: vtable store, then registers the factory)
BSTerrainEffectFactory* BSTerrainEffectFactory_Construct(BSTerrainEffectFactory* factory)
{
    factory->vtable = DAT_142cfe3c0;
    FUN_14072e470(0x0, factory);
    return factory;
}
}   // namespace f4m_14073cb90

// @f4 0x14073cc60
namespace f4m_14073cc60 {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14073cc60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTerrainEffect_BoneAdjustmentArray::FUN_14073cc60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14073cc60

// @f4 0x14073ccc0
namespace f4m_14073ccc0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142cfe3c0[];
extern void* DAT_142c5afb8[];
void FUN_14072e4d0(unsigned int);

void FUN_14073ccc0(Object* apThis)
{
	apThis->pVtable = DAT_142cfe3c0;
	FUN_14072e4d0(0);
	apThis->pVtable = DAT_142c5afb8;
}
}   // namespace f4m_14073ccc0

// @f4 0x14073cd20
namespace f4m_14073cd20 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* DAT_142cfe3a0[];

void FUN_14073cd20(Object* apThis)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = DAT_142cfe3a0;
}
}   // namespace f4m_14073cd20

// @f4 0x14073cdb0
namespace f4m_14073cdb0 {
// src: PC_PDB_2019 0x14073cdb0

class NiNode;

class NiAVObject
{
public:
    char pad00[0x28];
    NiNode* pParent;   // +0x28
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(Allocator::data); }
    void SetCapacity(uint32_t auiNewCapacity)
    {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, auiNewCapacity, sizeof(T));
    }
};

namespace BSSkin
{
    class Instance
    {
    public:
        char pad00[0x10];
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> kBones;            // +0x10
        BSTArray<void*, BSTArrayHeapAllocator> kWorldTransforms;               // +0x28
    };
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSGeometry : public NiAVObject
{
public:
    char pad30[0x140 - 0x30];
    NiPointer<BSSkin::Instance> spSkinInstance;   // +0x140
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

namespace BSTerrainEffect
{
    struct BoneAdjustment
    {
        char pad00[0x40];
    };
}

typedef BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator> BoneAdjustmentArray;

uint32_t FUN_14073c610(BoneAdjustmentArray& arArray, NiNode* apNode);

struct EffectBoneFunctor;

struct EffectBoneClosure
{
    EffectBoneFunctor* pThis;
};

void FUN_14073c800(const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& arArray, const EffectBoneClosure& arFunctor);

struct EffectBoneFunctor
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

    BoneAdjustmentArray& rTerrainAdjustmentsA;
    BoneAdjustmentArray& rDynamicAdjustmentsA;
};

BSVisit::BSVisitControl EffectBoneFunctor::operator()(BSGeometry* apGeometry)
{
    BSSkin::Instance* pSkin = apGeometry->spSkinInstance;
    if (pSkin) {
        uint32_t uiBoneCount = pSkin->kWorldTransforms.size;
        if (uiBoneCount > 1) {
            rTerrainAdjustmentsA.SetCapacity(rTerrainAdjustmentsA.capacity + uiBoneCount);
            EffectBoneClosure kClosure = { this };
            FUN_14073c800(pSkin->kBones, kClosure);
            return BSVisit::BSVISIT_CONTINUE;
        } else if (uiBoneCount == 1) {
            NiNode* pNode = pSkin->kBones.GetData()[0]->pParent;
            if (pNode) {
                FUN_14073c610(rDynamicAdjustmentsA, pNode);
            }
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace f4m_14073cdb0

// @f4 0x14073ce50
namespace f4m_14073ce50 {
void* AllocateDefaultAlignedBytes(uint64_t auiBytes);

class NiRTTI;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        T* obj = rhs.m_pObject;
        if (obj)
        {
            obj->IncRefCount();
        }
        m_pObject = obj;
    }

    T* m_pObject;
};

class NiFixedString
{
public:
    bool operator==(const NiFixedString& rhs) const
    {
        return m_kHandle == rhs.m_kHandle;
    }

    const char* m_kHandle;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* GetHeadPos() const
    {
        return m_pkHead;
    }

    T& GetNext(NiTListItem<T>*& pos) const
    {
        T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
};

class NiPSysModifier : public NiObject
{
public:
    NiFixedString m_kName;
};

class BSPSysHavokUpdateModifier : public NiPSysModifier
{
public:
    class ICollisionObjectHandler
    {
    public:
        ICollisionObjectHandler(const void* apVftable) : vftable(apVftable) {}
        const void* vftable;
    };

    void SetCollisionObjectHandler(ICollisionObjectHandler* apHandler);
};

struct NiAVObjectBlock
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
};

class NiParticleSystem : public NiObject
{
public:
    NiPSysModifier* GetModifierByName(const NiFixedString& akName) const
    {
        NiTListItem<NiPSysModifier*>* pos = m_kModifierList.GetHeadPos();
        while (pos)
        {
            NiPSysModifier* modifier = m_kModifierList.GetNext(pos);
            if (modifier && modifier->m_kName == akName)
            {
                return modifier;
            }
        }
        return 0;
    }

    NiAVObjectBlock block10;
    NiAVObjectBlock block50;
    NiAVObjectBlock block90;
    NiAVObjectBlock blockD0;
    NiAVObjectBlock block110;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    NiTPointerList<NiPSysModifier*> m_kModifierList;
};

class BSGeometry : public NiObject
{
public:
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual NiParticleSystem* IsParticleSystem();
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

extern NiFixedString DAT_145c0bdf8;
extern const NiRTTI DAT_145c0be08;
extern const NiRTTI DAT_145c0bde8;
extern const void* DAT_142cfe3d8;

namespace
{
    class PhysicsWorldHandler : public BSPSysHavokUpdateModifier::ICollisionObjectHandler
    {
    public:
        PhysicsWorldHandler(const NiPointer<NiRefObject>& aspWorld, uint32_t auiLayer)
            : ICollisionObjectHandler(&DAT_142cfe3d8), spWorld(aspWorld), uiLayer(auiLayer)
        {
        }

        NiPointer<NiRefObject> spWorld;
        uint32_t uiLayer;
    };

    struct InstallPhysHandlerFunctor
    {
        BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

        NiPointer<NiRefObject> spWorld;
        uint32_t uiLayer;
    };
}

// src: PC_PDB_2019 0x14073ce50
BSVisit::BSVisitControl InstallPhysHandlerFunctor::operator()(BSGeometry* apGeometry)
{
    NiParticleSystem* particles = apGeometry->IsParticleSystem();
    if (particles && particles->GetRTTI() == &DAT_145c0be08)
    {
        NiPSysModifier* modifier = particles->GetModifierByName(DAT_145c0bdf8);
        if (modifier && modifier->GetRTTI() == &DAT_145c0bde8)
        {
            BSPSysHavokUpdateModifier* havokModifier = static_cast<BSPSysHavokUpdateModifier*>(modifier);
            void* memory = AllocateDefaultAlignedBytes(sizeof(PhysicsWorldHandler));
            havokModifier->SetCollisionObjectHandler(
                memory ? new (memory) PhysicsWorldHandler(spWorld, uiLayer) : 0);
        }
    }
    return BSVisit::BSVISIT_CONTINUE;
}
}   // namespace f4m_14073ce50

// @f4 0x14073cf50
namespace f4m_14073cf50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142cfe3c0[];
extern unsigned char DAT_1438cc980[];
void* FUN_14072e4d0(int, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14073cf50(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfe3c0;
    FUN_14072e4d0(0, apArg2);
    apArg1->m0 = DAT_142c5afb8;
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
}   // namespace f4m_14073cf50

// @f4 0x14073cfc0
namespace f4m_14073cfc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14073adb0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14073cfc0(void* apArg1, int apArg2)
{
    FUN_14073adb0(apArg1, apArg2);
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
}   // namespace f4m_14073cfc0
