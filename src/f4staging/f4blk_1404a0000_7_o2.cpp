// src/f4staging/f4blk_1404a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1404a7290
namespace f4m_1404a7290 {
// Clears a collision layer form's data: frees its list of layers it collides with.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct CollisionLayerArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (BGSCollisionLayer)
class BGSCollisionLayer
{
public:
    void FUN_1404a7290();

    unsigned char unknown000[0x50];
    CollisionLayerArray collidesWith;
};

void BGSCollisionLayer::FUN_1404a7290()
{
    collidesWith.FreeBlock();
}
}   // namespace f4m_1404a7290

// @f4 0x1404a72c0
namespace f4m_1404a72c0 {
void FUN_140153d20();

void FUN_1404a72c0(void)
{
    FUN_140153d20();
    return;
}
}   // namespace f4m_1404a72c0

// @f4 0x1404a72d0
namespace f4m_1404a72d0 {
struct Cls_1404a72d0 {
    uint8_t unk00[0x50];
    void** data;
    uint8_t unk58[8];
    uint32_t count;
};

extern "C" uint64_t FUN_1404a72d0(Cls_1404a72d0* self)
{
    uint64_t result = 0;
    uint32_t count = self->count;
    if (count != 0) {
        void** p = self->data;
        uint64_t n = count;
        do {
            void* entry = *p;
            uint32_t shift = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(entry) + 0x38);
            result |= 1ULL << shift;
            p += 1;
            --n;
        } while (n != 0);
    }
    return result;
}
}   // namespace f4m_1404a72d0

// @f4 0x1404a7310
namespace f4m_1404a7310 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned int auiData, unsigned int auiSeed);
}

class BGSCollisionLayer;

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, BGSCollisionLayer*>)
struct CollisionLayerMapEntry
{
    unsigned int key;                 // 00
    BGSCollisionLayer* value;         // 08
    CollisionLayerMapEntry* pNext;    // 10
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, BGSCollisionLayer*>, reduced)
struct CollisionLayerMap
{
    bool GetAt(unsigned int auiKey, BGSCollisionLayer*& arValue) const
    {
        CollisionLayerMapEntry* pEntry = find(auiKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    CollisionLayerMapEntry* find(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        CollisionLayerMapEntry* pResult = 0;
        if (pEntries)
        {
            CollisionLayerMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == auiKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char unk00[0x0c];
    unsigned int uiCapacity;              // 0c
    unsigned int uiFree;                  // 10
    unsigned int uiLastFree;              // 14
    CollisionLayerMapEntry* pSentinel;    // 18
    void* pAllocatorData;                 // 20
    CollisionLayerMapEntry* pEntries;     // 28
};

extern CollisionLayerMap DAT_1436ebab8;

class BGSCollisionLayer
{
public:
    static const BGSCollisionLayer* GetCollisionLayerFromIndex(unsigned int auiIndex);
};

// src: PC_PDB_2019 0x1404a7310
const BGSCollisionLayer* BGSCollisionLayer::GetCollisionLayerFromIndex(unsigned int auiIndex)
{
    BGSCollisionLayer* pLayer = 0;
    DAT_1436ebab8.GetAt(auiIndex, pLayer);
    return pLayer;
}
}   // namespace f4m_1404a7310

// @f4 0x1404a7390
namespace f4m_1404a7390 {
void FUN_1404a73b0(void* apThis);

void* FUN_1404a7390(void* apThis)
{
	FUN_1404a73b0(apThis);
	return apThis;
}
}   // namespace f4m_1404a7390

// @f4 0x1404a73b0
namespace f4m_1404a73b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BGSCollisionLayer;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1404a73b0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1404a73b0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<BGSCollisionLayer*> on the heap allocator.
class Unknown1404a73b0Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSCollisionLayer* const* begin() const
    {
        BGSCollisionLayer* const* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSCollisionLayer* const*>(data);
        }
        return first;
    }
    BGSCollisionLayer* const* end() const
    {
        BGSCollisionLayer* const* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSCollisionLayer* const*>(data) + size;
        }
        return last;
    }
};

// A BSScrapArray<BGSCollisionLayer*>.
class Unknown1404a73b0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x1404a73b0 (converting copy constructor)
    Unknown1404a73b0* FUN_1404a73b0(const Unknown1404a73b0Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown1404a73b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(BGSCollisionLayer*));
    }

    void Add(BGSCollisionLayer* const& item)
    {
        Unknown1404a73b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSCollisionLayer*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BGSCollisionLayer**>(pBuffer) + index) BGSCollisionLayer*(item);
        }
    }
};

Unknown1404a73b0* Unknown1404a73b0::FUN_1404a73b0(const Unknown1404a73b0Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    FUN_141b10d00(this);
    InitialReserve(aCopy.size);
    BGSCollisionLayer* const* item = aCopy.begin();
    BGSCollisionLayer* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_1404a73b0

// @f4 0x1404a74d0
namespace f4m_1404a74d0 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool FUN_1404a74d0(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::FUN_1404a74d0(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1404a74d0

// @f4 0x1404a7540
namespace f4m_1404a7540 {
struct Node {
    uint8_t unknown0[8];
    void* f8;
    void* f10;
};

struct Cont {
    uint8_t unknown0[4];
    int count;
    int f8;
    int fC;
    uint8_t unknown10[0x10];
    Node* list;
};

struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);

// Invokes the callback on each active node, optionally returns the list to the cache, and syncs the counts.
void FUN_1404a7540(Cont* cont, void (*cb)(Node*, void*), bool releaseFlag)
{
    Node* node = cont->list;
    if (node) {
        int i = cont->count;
        if (i != 0) {
            do {
                --i;
                if (node->f10) {
                    cb(node, &node->f8);
                    node->f10 = 0;
                }
                ++node;
            } while (i != 0);
        }
        if (releaseFlag) {
            Node* head = cont->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, head, 0);
            cont->count = 0;
            cont->list = 0;
        }
    } else {
        cont->count = 0;
    }
    int c = cont->count;
    cont->f8 = c;
    cont->fC = c;
}
}   // namespace f4m_1404a7540

// @f4 0x1404a7600
namespace f4m_1404a7600 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1404a8200(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1404a7600(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1404a8200(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1404a7600

// @f4 0x1404a7770
namespace f4m_1404a7770 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1404a7600(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1404a83a0(Object* object);

// Retries an operation until it succeeds.
void FUN_1404a7770(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1404a7600(object, object->field_20, value, id, arg, extra))
        FUN_1404a83a0(object);
}
}   // namespace f4m_1404a7770

// @f4 0x1404a7810
namespace f4m_1404a7810 {
struct ConditionStorage
{
    void* entries;
    uint32_t capacity;
};

struct ConditionCount
{
    uint32_t size;
};

struct ConditionArray
{
    ConditionStorage storage;
    ConditionCount count;
};

ConditionStorage* FUN_141b10fd0(ConditionStorage* storage);
ConditionCount* FUN_141b10d00(ConditionCount* count);

ConditionArray* FUN_1404a7810(ConditionArray* conditions)
{
    FUN_141b10fd0(&conditions->storage);
    FUN_141b10d00(&conditions->count);
    return conditions;
}
}   // namespace f4m_1404a7810

// @f4 0x1404a7940
namespace f4m_1404a7940 {
class TESForm;
class BGSCollisionLayer;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCollisionLayer, 136>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(136, this);
}
}   // namespace f4m_1404a7940

// @f4 0x1404a79b0
namespace f4m_1404a79b0 {
struct BGSCollisionLayer;  // BGSCollisionLayer
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSCollisionLayer*, BSScrapArrayAllocator>
struct BGSCollisionLayerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1404a79b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSCollisionLayerPtrArrayScrap::FUN_1404a79b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1404a79b0

// @f4 0x1404a79e0
namespace f4m_1404a79e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1404a79e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1404a79e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1404a79e0

// @f4 0x1404a7a10
namespace f4m_1404a7a10 {
struct BGSCollisionLayer;  // BGSCollisionLayer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1404a7a10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCollisionLayerPtrArray::FUN_1404a7a10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1404a7a10

// @f4 0x1404a7aa0
namespace f4m_1404a7aa0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1404a8340(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1404a7aa0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1404a8340(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1404a7aa0

// @f4 0x1404a7b90
namespace f4m_1404a7b90 {
class TESForm;
class BGSCollisionLayer;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory()
{
    FUN_140151c30(136);
    FUN_140151af0(this);
}
}   // namespace f4m_1404a7b90

// @f4 0x1404a7c58
namespace f4m_1404a7c58 {
struct BGSCollisionLayerPrimaryBase_1404a7c58 {
    virtual ~BGSCollisionLayerPrimaryBase_1404a7c58();
    char pad[0x18];
};

struct BGSCollisionLayerSecondaryBase_1404a7c58 {
    virtual ~BGSCollisionLayerSecondaryBase_1404a7c58();
};

class BGSCollisionLayer : public BGSCollisionLayerPrimaryBase_1404a7c58, public BGSCollisionLayerSecondaryBase_1404a7c58 {
public:
    // src: RTTI 0x1404a7c58
    virtual ~BGSCollisionLayer();
};


template <class T>
void InstantiateVtable_1404a7c58() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1404a7c58<BGSCollisionLayer>();
}   // namespace f4m_1404a7c58

// @f4 0x1404a7c70
namespace f4m_1404a7c70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSCollisionLayerEntry* FUN_1404a7c70(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSCollisionLayerEntry* UintBGSCollisionLayerEntry::FUN_1404a7c70(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1404a7c70

// @f4 0x1404a7cc0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a7cc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSCollisionLayer;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSCollisionLayer, 136>* FUN_1404a7cc0(ConcreteFormFactory<BGSCollisionLayer, 136>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a7cc0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a7d30
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a7d30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSCollisionLayer;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSCollisionLayer, 136>* FUN_1404a7d30(ConcreteFormFactory<BGSCollisionLayer, 136>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a7d30
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a7da0
namespace f4m_1404a7da0 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool aligned);

class BGSCollisionLayer
{
public:
    void FUN_1404a6c70();
    void* ScalarDeletingDestructor(uint32_t flags);
};

// src: RTTI (slot 0 of the BGSCollisionLayer vtable)
// Runs the destructor, then frees the block when bit 0 of flags is set.
void* BGSCollisionLayer::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_1404a6c70();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404a7da0

// @f4 0x1404a7e00
namespace f4m_1404a7e00 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1404a7e00(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1404a7e00

// @f4 0x1404a7e60
namespace f4m_1404a7e60 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1404a7e60(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1404a7e60

// @f4 0x1404a7ec0
namespace f4m_1404a7ec0 {
struct BGSCollisionLayer;  // BGSCollisionLayer
class ScrapHeap;

// BSTArray<BGSCollisionLayer*, BSScrapArrayAllocator>
struct BGSCollisionLayerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCollisionLayerPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCollisionLayer*));
}
}   // namespace f4m_1404a7ec0

// @f4 0x1404a7f00
namespace f4m_1404a7f00 {
struct BGSCollisionLayer;  // BGSCollisionLayer

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCollisionLayerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCollisionLayer*));
}
}   // namespace f4m_1404a7f00

// @f4 0x1404a7f40
namespace f4m_1404a7f40 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSCollisionLayer*>>
struct UintBGSCollisionLayerEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1404a7f40(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSCollisionLayerEntryAllocator::FUN_1404a7f40(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSCollisionLayerEntry), 0, false);
}
}   // namespace f4m_1404a7f40

// @f4 0x1404a7f90
namespace f4m_1404a7f90 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1404a7f90(bool enable);
};

void NiCamera::FUN_1404a7f90(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1404a7f90

// @f4 0x1404a7fc0
namespace f4m_1404a7fc0 {
struct BGSCollisionLayer;  // BGSCollisionLayer

// BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>
struct BGSCollisionLayerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCollisionLayerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404a7fc0
