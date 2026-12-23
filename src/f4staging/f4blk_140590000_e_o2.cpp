// src/f4staging/f4blk_140590000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <memory>
#include <string.h>

// @f4 0x14059e010
namespace f4m_14059e010 {
extern void* DAT_142cb7c48[];
void FUN_140434490(void* apThis);
void FUN_140434360(void* apThis);

void FUN_14059e010(void** apThis)
{
	*apThis = DAT_142cb7c48;
	FUN_140434490(apThis);
	FUN_140434360(apThis);
}
}   // namespace f4m_14059e010

// @f4 0x14059e070
namespace f4m_14059e070 {
extern "C" void* FUN_140152c90(uint32_t id);

struct Cls_14059e070 {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls_14059e070_holder {
    uint8_t unk00[0x90];
    void** unk90;
    uint8_t unk98[8];
    uint32_t unka0;
};

struct Cls_14059e070_entry {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" void FUN_14059e070(Cls_14059e070* self)
{
    uint32_t ebx = self->unk14;
    void* rax = FUN_140152c90(self->unk10);
    if (rax == nullptr) {
        return;
    }
    Cls_14059e070_holder* holder = static_cast<Cls_14059e070_holder*>(rax);
    uint32_t r9d = holder->unka0;
    uint32_t edx = 0;
    if (r9d == 0) {
        return;
    }
    void** r10 = holder->unk90;
    void** r8 = r10;
    do {
        Cls_14059e070_entry* entry = static_cast<Cls_14059e070_entry*>(*r8);
        uint32_t ecx = entry->unk18 & 0x3fffffff;
        if (ecx == ebx) {
            void* rcx = r10[edx];
            if (rcx != nullptr) {
                static_cast<uint8_t*>(rcx)[0x2d] = 1;
            }
            return;
        }
        ++edx;
        r8 += 1;
    } while (edx < r9d);
}
}   // namespace f4m_14059e070

// @f4 0x14059e0e0
namespace f4m_14059e0e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14059e0e0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14059e0e0

// @f4 0x14059e130
namespace f4m_14059e130 {
void FUN_140434490(void* object);
extern const void* const DAT_142cb7c48[];
void FUN_140434360(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfSceneActionResultsCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfSceneActionResultsCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb7c48;
    FUN_140434490(object);
    FUN_140434360(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14059e130

// @f4 0x14059e1a0
namespace f4m_14059e1a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6b658;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14059e1a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6b658;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14059e1a0

// @f4 0x14059e1f0
namespace f4m_14059e1f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404340a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14059e1f0(void* object, uint32_t flags)
{
    FUN_1404340a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14059e1f0

// @f4 0x14059e260
namespace f4m_14059e260 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14059e260(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14059e260

// @f4 0x14059e2d0
namespace f4m_14059e2d0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace REFREventCallbacks
{
class IEventCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IEventCallback();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class IEventCallbackFactory
{
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory
{
public:
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const;
};

template <class T>
void ConcreteEventCallbackFactory<T>::Create(BSTSmartPointer<IEventCallback>& apNewObj) const
{
    apNewObj = new T();
}
}

namespace
{
class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    SceneActionResultsCallBack() : uiUnk10(0), uiUnk14(0) {}
    virtual ~SceneActionResultsCallBack();
    unsigned int uiUnk10;
    unsigned int uiUnk14;
};
}

// src: PC_PDB_2019 0x14059e2d0
template class REFREventCallbacks::ConcreteEventCallbackFactory<SceneActionResultsCallBack>;
}   // namespace f4m_14059e2d0

// @f4 0x14059e370
namespace f4m_14059e370 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14059e370(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14059e370

// @f4 0x14059e3d0
namespace f4m_14059e3d0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_14059e3d0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14059e3d0

// @f4 0x14059e430
namespace f4m_14059e430 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

struct HashEntry_14059e430 {
    const void *key;    
    uint16_t value;     
    uint8_t unk0a[6];   
    HashEntry_14059e430 *next;    
};

struct HashTable_14059e430 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_14059e430 *end;       
    uint64_t unk018;      
    HashEntry_14059e430 *buckets;   
};

bool FUN_14059e430(HashTable_14059e430 *table, const void **key, uint16_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry_14059e430 *found = 0;
    HashEntry_14059e430 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_14059e430 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14059e430

// @f4 0x14059e4d0
namespace f4m_14059e4d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14059e4d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14059e4d0

// @f4 0x14059e4e0
namespace f4m_14059e4e0 {
struct HashSlot
{
    uint64_t key;
    uint64_t value;
    HashSlot* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;

    HashSlot* FUN_14059e4e0(HashSlot* slots);
};

HashSlot* HashTable::FUN_14059e4e0(HashSlot* slots)
{
    const uint32_t available = freeCount;
    HashSlot* result = 0;
    if (available)
    {
        const uint32_t mask = capacity - 1;
        size_t cursor = nextFree;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            nextFree = static_cast<uint32_t>(cursor);
            HashSlot* slot = slots + index;
            result = slot->next == 0 ? slot : result;
        }
        while (!result);
        freeCount = available - 1;
    }
    return result;
}
}   // namespace f4m_14059e4e0

// @f4 0x14059e540
namespace f4m_14059e540 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_14059e540(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14059e540

// @f4 0x14059e550
namespace f4m_14059e550 {
extern void* DAT_1459daa30;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459daa30.
void* FUN_14059e550()
{
    return &DAT_1459daa30;
}
}   // namespace f4m_14059e550

// @f4 0x14059e560
namespace f4m_14059e560 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14059e560(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14059e560

// @f4 0x14059e5f0
namespace f4m_14059e5f0 {
struct Object;
struct SceneActionResultsCallBack;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct SceneActionResultsCallBack
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
};

struct StackObj30
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char FUN_140434350(void*, void*);
int FUN_140cff490(void*);

bool FUN_14059e5f0(SceneActionResultsCallBack* apThis, Object* akStorage)
{
    StackObj30 tmp;
    int tmp2;
    int value3;
    unsigned char result;
    int result2;
    int result3;
    int result4;
    result = FUN_140434350(apThis, akStorage);
    tmp.m0 = 0x0; tmp.m0_hi = 0x0;
    tmp.m2 = 0;
    unsigned char value5;
    if (result != 0)
    {
        result2 = akStorage->vf4(3, &tmp);
        if (result2 != 0)
        {
            value3 = result2;
            goto L_45;
        }
        value5 = 1;
    }
    else
    {
        value3 = result;
        L_45: ;
        value5 = 0;
    }
    result3 = FUN_140cff490(&tmp);
    apThis->m10 = result3;
    if (value5 != 0)
    {
        result4 = akStorage->vf4(4, &tmp2);
        if (result4 == 0)
        {
            apThis->m14 = tmp2;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14059e5f0

// @f4 0x14059e690
namespace f4m_14059e690 {
// Does nothing (an empty override or callback).
void FUN_14059e690()
{
}
}   // namespace f4m_14059e690

// @f4 0x14059e6a0
namespace f4m_14059e6a0 {
// Returns the object itself.
void* FUN_14059e6a0(void* self) { return self; }
}   // namespace f4m_14059e6a0

// @f4 0x14059e6b0
namespace f4m_14059e6b0 {
// Returns the object itself.
void* FUN_14059e6b0(void* self) { return self; }
}   // namespace f4m_14059e6b0

// @f4 0x14059e6c0
namespace f4m_14059e6c0 {
// The object whose value this accessor exposes; only the fields before the
// returned one are named here.
struct UnkValueSource_14059e6c0
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint64_t unk20;    // 20
    uint64_t unk28;    // 28
    float unk30;       // 30
};

float FUN_14059e6c0(UnkValueSource_14059e6c0* self)
{
    return self->unk30;
}
}   // namespace f4m_14059e6c0

// @f4 0x14059e6d0
namespace f4m_14059e6d0 {
extern void* DAT_143714ad0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714ad0.
void* FUN_14059e6d0()
{
    return &DAT_143714ad0;
}
}   // namespace f4m_14059e6d0

// @f4 0x14059e6e0
namespace f4m_14059e6e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14059e6e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14059e6e0

// @f4 0x14059e6f0
namespace f4m_14059e6f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14059e6f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14059e6f0

// @f4 0x14059e700
namespace f4m_14059e700 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct ActorEffectCacheMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorEffectCacheMapTag> ActorEffectCacheScatterTable;

// src: reasoned
extern "C" void FUN_14059e9d0(
    ActorEffectCacheScatterTable* table,
    ActorEffectCacheScatterTable::Entry* entries,
    uint32_t hash,
    ActorEffectCacheScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorEffectCacheMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorEffectCacheMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_14059e9d0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14059e700

// @f4 0x14059e810
namespace f4m_14059e810 {
struct LookupEntry {
    uint64_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    LookupEntry* endOfChain;
    void* allocator;
    LookupEntry* entries;

    bool FUN_14059d920(LookupEntry* buckets, uint32_t hash, const uint64_t& key,
                       bool* movedEntry);
    bool Remove(const uint64_t& key);
};

extern void FUN_141b10830(uint32_t* hash, uint64_t value, uint32_t seed);

inline bool LookupTable::Remove(const uint64_t& key) {
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    bool movedEntry;
    return FUN_14059d920(entries, hash, key, &movedEntry);
}

struct LookupOwner {
    void* dispatch;
    LookupTable table;
    bool FUN_14059e810(const uint64_t& key);
};

bool LookupOwner::FUN_14059e810(const uint64_t& key) {
    return table.Remove(key);
}
}   // namespace f4m_14059e810

// @f4 0x14059e860
namespace f4m_14059e860 {
uintptr_t FUN_14059d920(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14059e860(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14059d920(self, a, b, c, scratch);
}
}   // namespace f4m_14059e860

// @f4 0x14059e880
namespace f4m_14059e880 {
struct HashMap_14059e880
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_14059d920(HashMap_14059e880* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14059e880(HashMap_14059e880* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_14059d920(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14059e880

// @f4 0x14059e8d0
namespace f4m_14059e8d0 {
// src: PC_PDB_2019 0x14059e8d0

class BSIntrusiveRefCounted
{
public:
    int32_t iRefCount;  // 0x00
    int32_t iUnk04;     // 0x04
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    class StreamBuffer
    {
    public:
        unsigned char* pBuffer;  // 0x00
        unsigned char* pEnd;     // 0x08
        unsigned char* pCursor;  // 0x10
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();                                                            // 0x00
    virtual void* GetStreamBufferPtr() const;                                        // 0x08
    virtual uint64_t GetStreamBufferSize() const;                                    // 0x10
    virtual BSStorageDefs::ErrorCode Seek(int64_t iOffset, int32_t eMode) const;     // 0x18
    virtual BSStorageDefs::ErrorCode Read(uint64_t uiSize, unsigned char* pData) const;  // 0x20
    virtual BSStorageDefs::ErrorCode Write(uint64_t uiSize, const unsigned char* pData); // 0x28

    template <typename T>
    BSStorageDefs::ErrorCode Write(const T& arg)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kErrorNone)
                return eResult;

            BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer.get();
            *reinterpret_cast<T*>(pStreamBuffer->pCursor) = arg;
            pStreamBuffer->pCursor += sizeof(T);
            return BSStorageDefs::kErrorNone;
        }

        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&arg));
    }

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                                          // 0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t uiSize);
};

class BGSNumericIDIndex
{
public:
    BGSNumericIDIndex() : ucHigh(0), ucMid(0), ucLow(0) {}

    void SetNumericID(unsigned int auiID);

private:
    uint8_t ucHigh;  // 0x00
    uint8_t ucMid;   // 0x01
    uint8_t ucLow;   // 0x02
};

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback();                                // 0x00
        virtual bool IsValid() const;                             // 0x08
        virtual bool Save(BSStorage& arkStorage) const;           // 0x10
    };
}

namespace
{
    class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
    {
    public:
        virtual bool Save(BSStorage& arkStorage) const;  // 0x10

        uint32_t uiFormID;  // 0x10
        uint32_t uiTimer;   // 0x14
    };

    bool SceneActionResultsCallBack::Save(BSStorage& arkStorage) const
    {
        bool bSaved = REFREventCallbacks::IEventCallback::Save(arkStorage);

        BGSNumericIDIndex formIDIndex;
        formIDIndex.SetNumericID(uiFormID);

        if (bSaved)
        {
            if (arkStorage.Write(3, reinterpret_cast<const unsigned char*>(&formIDIndex)) == 0)
            {
                uint32_t uiTimerValue = uiTimer;

                if (arkStorage.Write(uiTimerValue) == 0)
                    return true;
            }
        }

        return false;
    }
}
}   // namespace f4m_14059e8d0

// @f4 0x14059e9d0
namespace f4m_14059e9d0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_14059e9d0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_14059e4e0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_14059e9d0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_14059e4e0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14059e9d0

// @f4 0x14059eb20
namespace f4m_14059eb20 {
struct HashMap_14059eb20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14059db20(HashMap_14059eb20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14059e700(HashMap_14059eb20* map);

void FUN_14059eb20(HashMap_14059eb20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14059db20(map, map->entries, keyHash, key, value, &result))
        FUN_14059e700(map);
}
}   // namespace f4m_14059eb20

// @f4 0x14059ebb0
namespace f4m_14059ebb0 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58* a_previous);
};

struct Owner58
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58* current;
};

void FUN_14059ebb0(Owner58* a_this, Handler58* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_14059ebb0

// @f4 0x14059ec90
namespace f4m_14059ec90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14059ec90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059ec90

// @f4 0x14059ece0
namespace f4m_14059ece0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14059ece0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059ece0

// @f4 0x14059ed30
namespace f4m_14059ed30 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    int32_t saved;
};

// A list of conditions.  src: PC_PDB_2019 0x14059ed30
class TESCondition {
public:
    TESCondition();

    void* head;
};

// A scene phase.  src: PC_PDB_2019 0x14059ed30
class BGSScenePhase {
public:
    BGSScenePhase();

    TESCondition StartConditions;
    TESCondition CompletionConditions;
    uint16_t iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

// src: PC_PDB_2019 0x14059ed30
BGSScenePhase::BGSScenePhase()
{
    MemoryContextScope scope(0x1);
    iPhaseFlags = 0;
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
}
}   // namespace f4m_14059ed30

// @f4 0x14059ed90
namespace f4m_14059ed90 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_14072aa20(Object* obj);

void FUN_14059ed90(Object* obj)
{
    FUN_14072aa20(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_14072aa20(obj);
}
}   // namespace f4m_14059ed90

// @f4 0x14059edc0
namespace f4m_14059edc0 {
// Reads one scene phase from a plugin file: its start and completion conditions, flags and quest stages, until
// the phase's end marker.

// src: PC_PDB_2019 (enum name)
enum CHUNK_ID {
    kConditionChunk = 0x41445443,   // CTDA
    kFlagsChunk = 0x4D414E46,       // FNAM
    kPhaseEndChunk = 0x4D414E48,    // HNAM
    kQuestStagesChunk = 0x53514353, // SCQS
    kNextChunk = 0x5458454E         // NEXT
};

// A plugin file being loaded.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 0x1401316e0
    CHUNK_ID GetTESChunk();
    // src: PC_PDB_2019 0x140131730
    bool NextChunk();
    // src: PC_PDB_2019 0x1401317f0
    bool GetChunkData(void* data, uint32_t size);
};

// src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 0x14072aa30
    void Load(TESFile* apFile);

    void* head;  // 00  src: reasoned name
};

// src: PC_PDB_2019 (struct name)
struct SCENE_QUESTSTAGEDATA {
    // src: PC_PDB_2019 0x14058a540
    SCENE_QUESTSTAGEDATA();

    uint16_t startStage;     // 00  src: reasoned name
    uint16_t completeStage;  // 02  src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BGSScenePhase {
public:
    // src: PC_PDB_2019 0x14059edc0
    bool Load(TESFile* apFile);
    // src: PC_PDB_2019 0x14059f280
    void SetQuestStages(uint16_t aStartStage, uint16_t aCompleteStage);

    TESCondition startConditions;     // 00  src: reasoned name
    TESCondition completeConditions;  // 08  src: reasoned name
    uint16_t flags;                   // 10  src: reasoned name
};

// src: PC_PDB_2019 0x14059edc0
bool BGSScenePhase::Load(TESFile* apFile)
{
    uint32_t conditionSet = 0;
    bool result = true;
    bool done = false;
    while (!done && result) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case kPhaseEndChunk:
            done = true;
            break;
        case 0:
            result = false;
            break;
        case kConditionChunk:
            if (conditionSet) {
                completeConditions.Load(apFile);
            } else {
                startConditions.Load(apFile);
            }
            break;
        case kFlagsChunk:
            apFile->GetChunkData(&flags, 2);
            break;
        case kQuestStagesChunk: {
            SCENE_QUESTSTAGEDATA data;
            apFile->GetChunkData(&data, 4);
            SetQuestStages(data.startStage, data.completeStage);
            break;
        }
        case kNextChunk:
            if (!conditionSet) {
                conditionSet = 1;
            }
            break;
        }
    }
    return result;
}
}   // namespace f4m_14059edc0

// @f4 0x14059eec0
namespace f4m_14059eec0 {
struct Owner;

struct Link {
    void FUN_14072aae0(Owner* owner);

    void* target;
};

struct Owner {
    uint8_t unk00[0x30];
    struct Registration** registrations;
    uint64_t capacity;
    uint32_t count;
    uint8_t unk44[0xb0 - 0x44];
    void* active;
};

struct Registration {
    __forceinline bool IsPersistent() const {
        return (flags & 1) != 0;
    }
    __forceinline bool IsRegistered() const {
        return ((flags >> 2) & 1) != 0;
    }

    void FUN_14059eec0(Owner* owner);

    Link first;
    Link second;
    uint16_t flags;
};

// Detaches the registration from owner.
void Registration::FUN_14059eec0(Owner* owner) {
    first.FUN_14072aae0(owner);
    second.FUN_14072aae0(owner);
    if (!IsPersistent() || owner->active) {
        if (IsRegistered()) {
            uint32_t count = owner->count;
            int32_t index = -1;
            for (uint32_t i = 0; i < count; ++i) {
                if (index != -1) {
                    break;
                }
                if (owner->registrations[i] == this) {
                    index = i;
                }
            }
            flags &= 0xfffb;
        }
    }
}
}   // namespace f4m_14059eec0

// @f4 0x14059ef50
namespace f4m_14059ef50 {
extern "C" void FUN_14072aec0(void* self);
extern "C" void FUN_14059f280(void* self, uint16_t a, uint16_t b);
extern "C" uint16_t DAT_142cbbbc0;

struct Cls_14059ef50 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

extern "C" void FUN_14059ef50(Cls_14059ef50* self)
{
    FUN_14072aec0(self);
    FUN_14072aec0(&self->unk08);
    self->unk10 = 0;
    uint16_t v = DAT_142cbbbc0;
    FUN_14059f280(self, v, v);
}
}   // namespace f4m_14059ef50

// @f4 0x14059ef90
namespace f4m_14059ef90 {
class TESForm;

struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA() throw();

    uint16_t stage;     // 0x00
    uint16_t idx;       // 0x02
};

class TESCondition
{
public:
    void Copy(const TESCondition* src, TESForm* form);

    void* head;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, unsigned __int64 data, uint32_t seed);
}

class BGSScenePhase;

struct Entry_14059ef90
{
    BGSScenePhase* key;                 // 0x00
    SCENE_QUESTSTAGEDATA value;         // 0x08
    char pad0c[4];
    Entry_14059ef90* next;              // 0x10
};

struct Table_14059ef90
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    Entry_14059ef90* sentinel;          // 0x10
    uint64_t pad18;
    Entry_14059ef90* entries;           // 0x20
};

extern Table_14059ef90 DAT_143714c10;

inline Entry_14059ef90* Find_14059ef90(Table_14059ef90* table, Entry_14059ef90* entries, uint32_t hash, BGSScenePhase* const& key)
{
    Entry_14059ef90* result = 0;
    if (entries)
    {
        Entry_14059ef90* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

inline SCENE_QUESTSTAGEDATA GetQuestStageData(BGSScenePhase* apPhase)
{
    SCENE_QUESTSTAGEDATA data;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)apPhase, 0);
    Entry_14059ef90* found = Find_14059ef90(&DAT_143714c10, DAT_143714c10.entries, hash, apPhase);
    if (found)
        return found->value;
    return data;
}

class BGSScenePhase
{
public:
    void Copy(BGSScenePhase* apCopy);
    void SetQuestStages(uint16_t a, uint16_t b);

    TESCondition StartConditions;           // 0x00
    TESCondition CompletionConditions;      // 0x08
    uint16_t iPhaseFlags;                   // 0x10
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

// src: PC_PDB_2019 0x14059ef90
void BGSScenePhase::Copy(BGSScenePhase* apCopy)
{
    StartConditions.Copy(&apCopy->StartConditions, 0);
    CompletionConditions.Copy(&apCopy->CompletionConditions, 0);
    iPhaseFlags = apCopy->iPhaseFlags;

    SCENE_QUESTSTAGEDATA stages = GetQuestStageData(apCopy);
    SetQuestStages(stages.stage, stages.idx);
}
}   // namespace f4m_14059ef90
