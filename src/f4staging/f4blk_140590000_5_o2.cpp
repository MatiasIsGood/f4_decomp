// src/f4staging/f4blk_140590000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1405950d0
namespace f4m_1405950d0 {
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
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    SceneResultsCallBack() : uiUnk10(0) {}
    virtual ~SceneResultsCallBack();
    unsigned int uiUnk10;
};
}

// src: PC_PDB_2019 0x1405950d0
template class REFREventCallbacks::ConcreteEventCallbackFactory<SceneResultsCallBack>;
}   // namespace f4m_1405950d0

// @f4 0x140595170
namespace f4m_140595170 {
class MemoryManager;
class BGSScene;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSScene* FUN_14058a560(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSScene, static_cast<ENUM_FORM_ID>(126)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSScene* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSScene* ConcreteFormFactory<BGSScene, static_cast<ENUM_FORM_ID>(126)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xe8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14058a560(storage);
    }
    return nullptr;
}
}   // namespace f4m_140595170

// @f4 0x1405951c0
namespace f4m_1405951c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405951c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405951c0

// @f4 0x140595200
namespace f4m_140595200 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140595200(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140595200

// @f4 0x140595240
namespace f4m_140595240 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140595240(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140595240

// @f4 0x140595310
namespace f4m_140595310 {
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
ScatterEntry24* FUN_140595310(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140595310

// @f4 0x140595370
namespace f4m_140595370 {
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
ScatterEntry24* FUN_140595370(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_140595370

// @f4 0x1405953d0
namespace f4m_1405953d0 {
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
ScatterEntry24* FUN_1405953d0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405953d0

// @f4 0x140595430
namespace f4m_140595430 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140595430(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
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
}   // namespace f4m_140595430

// @f4 0x1405954d0
namespace f4m_1405954d0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1405954d0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1405954d0* next;
};

struct HashMap_1405954d0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1405954d0* sentinel;
    uint64_t unk18;
    HashEntry_1405954d0* entries;
};

bool FUN_1405954d0(HashMap_1405954d0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1405954d0* found = nullptr;
    if (map->entries) {
        HashEntry_1405954d0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1405954d0

// @f4 0x140595570
namespace f4m_140595570 {
// Looks a 64-bit key up in a scatter table; when it is there, copies its 32-bit value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint32_t value;
        Entry* next;
    };

    bool FUN_140595570(const uint64_t& key, uint32_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::FUN_140595570(const uint64_t& key, uint32_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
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
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_140595570

// @f4 0x140595610
namespace f4m_140595610 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140595610(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140595610

// @f4 0x140595620
namespace f4m_140595620 {
// src: RTTI (class key)
class BGSSceneActionDialogue;

// Two values kept together in the dialogue camera settings table.  src: reasoned (8 bytes, copied whole)
struct DialogueFOV {
    float maxFOV;
    float changeRate;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the dialogue-camera-settings hash table.  src: reasoned (key, value, next: 24 bytes)
struct DialogueFOVEntry {
    const BGSSceneActionDialogue* key;
    DialogueFOV value;
    DialogueFOVEntry* next;
};

// A hash table from dialogue action to dialogue camera settings.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct DialogueFOVMap {
    DialogueFOVEntry* Find(const BGSSceneActionDialogue* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        DialogueFOVEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DialogueFOVEntry* sentinel;
    uint64_t pad20;
    DialogueFOVEntry* entries;
};

// The dialogue camera settings of each dialogue action.  src: reasoned (read by GetFOVChangeRate)
extern DialogueFOVMap DAT_143714978;

// src: RTTI
class BGSSceneActionDialogue {
public:
    float GetFOVChangeRate() const;
};

// The rate at which the camera field of view changes during this dialogue action, or 0.  src: modding community (Buffout 4 PDB)
float BGSSceneActionDialogue::GetFOVChangeRate() const
{
    float result = 0.0f;
    DialogueFOVEntry* entry = DAT_143714978.Find(this);
    if (entry) {
        DialogueFOV values = entry->value;
        result = values.changeRate;
    }
    return result;
}
}   // namespace f4m_140595620

// @f4 0x1405956b0
namespace f4m_1405956b0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSScene;

const ENUM_FORM_ID kSCEN = static_cast<ENUM_FORM_ID>(0x7E);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSScene, kSCEN>*)
{
    return kSCEN;
}
}   // namespace f4m_1405956b0

// @f4 0x1405956c0
namespace f4m_1405956c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405956c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405956c0

// @f4 0x1405956d0
namespace f4m_1405956d0 {
// src: RTTI (class key)
class BGSSceneActionDialogue;

// Two values kept together in the dialogue camera settings table.  src: reasoned (8 bytes, copied whole)
struct DialogueFOV {
    float maxFOV;
    float changeRate;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the dialogue-camera-settings hash table.  src: reasoned (key, value, next: 24 bytes)
struct DialogueFOVEntry {
    const BGSSceneActionDialogue* key;
    DialogueFOV value;
    DialogueFOVEntry* next;
};

// A hash table from dialogue action to dialogue camera settings.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct DialogueFOVMap {
    DialogueFOVEntry* Find(const BGSSceneActionDialogue* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        DialogueFOVEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    DialogueFOVEntry* sentinel;
    uint64_t pad20;
    DialogueFOVEntry* entries;
};

// The dialogue camera settings of each dialogue action.  src: reasoned (read by GetMaxDialogueFOV)
extern DialogueFOVMap DAT_143714978;

// src: RTTI
class BGSSceneActionDialogue {
public:
    float GetMaxDialogueFOV() const;
};

// The largest camera field of view during this dialogue action, or 0.  src: modding community (Buffout 4 PDB)
float BGSSceneActionDialogue::GetMaxDialogueFOV() const
{
    float result = 0.0f;
    DialogueFOVEntry* entry = DAT_143714978.Find(this);
    if (entry) {
        DialogueFOV values = entry->value;
        result = values.maxFOV;
    }
    return result;
}
}   // namespace f4m_1405956d0

// @f4 0x140595760
namespace f4m_140595760 {
// One 24-byte slot of a scatter table (BSTScatterTable layout): key/value, then the chain link.
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;  // 0x10, null while the slot is free
};

// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
};

// Finds an unused slot by walking down from the last free index; null when the table is full.
ScatterEntry* FUN_140595760(ScatterTable* table, ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (table->freeCount)
    {
        uint32_t mask = table->capacity - 1;
        do
        {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry* candidate = &entries[table->freeIndex];
            if (!candidate->next)
                entry = candidate;
        } while (!entry);
        --table->freeCount;
    }
    return entry;
}
}   // namespace f4m_140595760

// @f4 0x1405957c0
namespace f4m_1405957c0 {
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

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405957c0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405957c0

// @f4 0x140595820
namespace f4m_140595820 {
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

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140595820(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140595820

// @f4 0x140595880
namespace f4m_140595880 {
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

void* FUN_140595880(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140595880

// @f4 0x140595890
namespace f4m_140595890 {
extern void* DAT_1459da8e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da8e0.
void* FUN_140595890()
{
    return &DAT_1459da8e0;
}
}   // namespace f4m_140595890

// @f4 0x1405958a0
namespace f4m_1405958a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
};

unsigned int FUN_1405958a0(UnkObject* self) {
    return self->unk13;
}
}   // namespace f4m_1405958a0

// @f4 0x1405958b0
namespace f4m_1405958b0 {
void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);

uint32_t FUN_1405958b0(void* object, void* const& key)
{
    uint32_t hash;
    FUN_141b10830(hash, key, 0);
    return hash;
}
}   // namespace f4m_1405958b0

// @f4 0x1405958d0
namespace f4m_1405958d0 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
extern "C" void FUN_141b10830(unsigned int* outCrc, unsigned __int64 value, int initialCrc);

// BSTScatterTableDefaultHashPolicy<BGSScene const*>::Hash  // src: PDB 1.10.155
__int64 FUN_1405958d0(void* aThis, const void* const* aKey)
{
    unsigned int aiCRC;
    FUN_141b10830(&aiCRC, (unsigned __int64)*aKey, 0);
    return aiCRC;
}
}   // namespace f4m_1405958d0

// @f4 0x140595a40
namespace f4m_140595a40 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140595a40(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140595a40

// @f4 0x140595ab0
namespace f4m_140595ab0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140595ab0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140595ab0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140595ab0

// @f4 0x140595b10
namespace f4m_140595b10 {
class BSStorage
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual int Read(uint64_t auiSize, void* apBuffer) const;
};

class BGSNumericIDIndex
{
public:
    BGSNumericIDIndex() { data[0] = 0; data[1] = 0; data[2] = 0; }
    uint32_t GetNumericID();
    uint8_t data[3];
};

namespace REFREventCallbacks {
class IEventCallback
{
protected:
    virtual bool Load(const BSStorage& akStorage);
    char pad8[8];
};
}

class SceneResultsCallBack : public REFREventCallbacks::IEventCallback
{
protected:
    virtual bool Load(const BSStorage& akStorage);
    uint32_t uiSceneID;
};

// src: PC_PDB_2019 0x140595b10
bool SceneResultsCallBack::Load(const BSStorage& akStorage)
{
    bool bLoaded = IEventCallback::Load(akStorage);
    BGSNumericIDIndex kIndex;
    bool bResult = bLoaded && akStorage.Read(3, &kIndex) == 0;
    uiSceneID = kIndex.GetNumericID();
    return bResult;
}
}   // namespace f4m_140595b10

// @f4 0x140595b70
namespace f4m_140595b70 {
struct BGSSceneAction;  // BGSSceneAction

// BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSceneActionPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSSceneAction*));
}
}   // namespace f4m_140595b70

// @f4 0x140595ba0
namespace f4m_140595ba0 {
struct BGSScenePhase;  // BGSScenePhase

// BSTArray<BGSScenePhase*, BSTArrayHeapAllocator>
struct BGSScenePhasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSScenePhasePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSScenePhase*));
}
}   // namespace f4m_140595ba0

// @f4 0x140595bd0
namespace f4m_140595bd0 {
// Does nothing (an empty override or callback).
void FUN_140595bd0()
{
}
}   // namespace f4m_140595bd0

// @f4 0x140595be0
namespace f4m_140595be0 {
// Does nothing (an empty override or callback).
void FUN_140595be0()
{
}
}   // namespace f4m_140595be0

// @f4 0x140595bf0
namespace f4m_140595bf0 {
// Does nothing (an empty override or callback).
void FUN_140595bf0()
{
}
}   // namespace f4m_140595bf0

// @f4 0x140595c00
namespace f4m_140595c00 {
struct Obj { char m_pad[1]; };
Obj* FUN_140595c00(Obj* self) { return (Obj*)((char*)self + 0x90); }
}   // namespace f4m_140595c00

// @f4 0x140595c10
namespace f4m_140595c10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
};

unsigned int FUN_140595c10(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_140595c10

// @f4 0x140595c20
namespace f4m_140595c20 {
struct Obj { char m_pad[1]; };
Obj* FUN_140595c20(Obj* self) { return (Obj*)((char*)self + 0x430); }
}   // namespace f4m_140595c20

// @f4 0x140595c30
namespace f4m_140595c30 {
struct Record_140595c30
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned int flags;
};
unsigned char FUN_140595c30(const Record_140595c30* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140595c30

// @f4 0x140595c40
namespace f4m_140595c40 {
struct Object_140595c40
{
    uint32_t FUN_140595c40() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 6; // 0x28
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_140595c40::FUN_140595c40() const
{
    return flag;
}
}   // namespace f4m_140595c40

// @f4 0x140595c50
namespace f4m_140595c50 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_140595c50(Obj* self) { return self->m_value; }
}   // namespace f4m_140595c50

// @f4 0x140595c60
namespace f4m_140595c60 {
struct Object_140595c60
{
    uint32_t FUN_140595c60() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 7; // 0x28
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object_140595c60::FUN_140595c60() const
{
    return flag;
}
}   // namespace f4m_140595c60

// @f4 0x140595c70
namespace f4m_140595c70 {
struct Record_140595c70
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    unsigned __int64 unk398;
    unsigned __int64 unk3a0;
    unsigned __int64 unk3a8;
    unsigned __int64 unk3b0;
    unsigned __int64 unk3b8;
    unsigned __int64 unk3c0;
    unsigned __int64 unk3c8;
    unsigned __int64 unk3d0;
    unsigned __int64 unk3d8;
    unsigned __int64 unk3e0;
    unsigned __int64 unk3e8;
    unsigned __int64 unk3f0;
    unsigned __int64 unk3f8;
    unsigned __int64 unk400;
    unsigned __int64 unk408;
    unsigned __int64 unk410;
    unsigned __int64 unk418;
    unsigned __int64 unk420;
    unsigned __int64 unk428;
    unsigned __int64 unk430;
    unsigned __int64 unk438;
    unsigned int flags;
};
unsigned char FUN_140595c70(const Record_140595c70* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140595c70

// @f4 0x140595c80
namespace f4m_140595c80 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t unk0E;
};

unsigned int FUN_140595c80(UnkObject* self) {
    return self->unk0E;
}
}   // namespace f4m_140595c80

// @f4 0x140595c90
namespace f4m_140595c90 {
// Returns the object itself.
void* FUN_140595c90(void* self) { return self; }
}   // namespace f4m_140595c90

// @f4 0x140595ca0
namespace f4m_140595ca0 {
struct Object_140595ca0
{
    uint32_t FUN_140595ca0() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 22; // 0x28
    uint32_t flag : 1;    // bit 22
};

// Returns flag bit 22.
uint32_t Object_140595ca0::FUN_140595ca0() const
{
    return flag;
}
}   // namespace f4m_140595ca0

// @f4 0x140595cb0
namespace f4m_140595cb0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightWordAtF4ByF(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[122]) >> 0xf;
}
}   // namespace f4m_140595cb0

// @f4 0x140595cc0
namespace f4m_140595cc0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt18By3FFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[6]) & 0x3fffffff;
}
}   // namespace f4m_140595cc0

// @f4 0x140595cd0
namespace f4m_140595cd0 {
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool FUN_140595cd0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140595cd0

// @f4 0x140595ce0
namespace f4m_140595ce0 {
// Returns the object itself.
void* FUN_140595ce0(void* self) { return self; }
}   // namespace f4m_140595ce0

// @f4 0x140595cf0
namespace f4m_140595cf0 {
// Returns the object itself.
void* FUN_140595cf0(void* self) { return self; }
}   // namespace f4m_140595cf0

// @f4 0x140595d00
namespace f4m_140595d00 {
// Returns the object itself.
void* FUN_140595d00(void* self) { return self; }
}   // namespace f4m_140595d00

// @f4 0x140595d10
namespace f4m_140595d10 {
// Returns the object itself.
void* FUN_140595d10(void* self) { return self; }
}   // namespace f4m_140595d10

// @f4 0x140595d20
namespace f4m_140595d20 {
// Returns the object itself.
void* FUN_140595d20(void* self) { return self; }
}   // namespace f4m_140595d20

// @f4 0x140595d30
namespace f4m_140595d30 {
// Returns the object itself.
void* FUN_140595d30(void* self) { return self; }
}   // namespace f4m_140595d30

// @f4 0x140595d40
namespace f4m_140595d40 {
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
    uint16_t unk50;
    uint8_t unk52;
};

unsigned int FUN_140595d40(UnkObject* self) {
    return self->unk52;
}
}   // namespace f4m_140595d40

// @f4 0x140595d50
namespace f4m_140595d50 {
struct Record_140595d50
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned int flags;
};
unsigned char FUN_140595d50(const Record_140595d50* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140595d50

// @f4 0x140595d60
namespace f4m_140595d60 {
struct Object_140595d60
{
    uint32_t FUN_140595d60() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 4; // 0x28
    uint32_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t Object_140595d60::FUN_140595d60() const
{
    return flag;
}
}   // namespace f4m_140595d60

// @f4 0x140595d70
namespace f4m_140595d70 {
// Reasoned: bit 12 of the flags at 0xb8.
struct FUN_140595d70_Object
{
    bool FUN_140595d70() const;
    bool IsBit() const { return bit12 ? true : false; }

    uint8_t  unk00[0xb8];
    uint32_t unkLow : 12; // 0xb8
    uint32_t bit12 : 1;
    uint32_t unkHigh : 19;
};

bool FUN_140595d70_Object::FUN_140595d70() const
{
    return IsBit();
}
}   // namespace f4m_140595d70

// @f4 0x140595d80
namespace f4m_140595d80 {
struct Object_140595d80
{
    uint32_t FUN_140595d80() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 10; // 0x28
    uint32_t flag : 1;    // bit 10
};

// Returns flag bit 10.
uint32_t Object_140595d80::FUN_140595d80() const
{
    return flag;
}
}   // namespace f4m_140595d80

// @f4 0x140595d90
namespace f4m_140595d90 {
struct Object_140595d90
{
    uint32_t FUN_140595d90() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 8; // 0x28
    uint32_t flag : 1;    // bit 8
};

// Returns flag bit 8.
uint32_t Object_140595d90::FUN_140595d90() const
{
    return flag;
}
}   // namespace f4m_140595d90

// @f4 0x140595da0
namespace f4m_140595da0 {
struct Object_140595da0
{
    uint32_t FUN_140595da0() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 1; // 0x28
    uint32_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_140595da0::FUN_140595da0() const
{
    return flag;
}
}   // namespace f4m_140595da0

// @f4 0x140595db0
namespace f4m_140595db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_140595db0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_140595db0

// @f4 0x140595dc0
namespace f4m_140595dc0 {
struct Object_140595dc0
{
    uint32_t FUN_140595dc0() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 20; // 0x28
    uint32_t flag : 1;    // bit 20
};

// Returns flag bit 20.
uint32_t Object_140595dc0::FUN_140595dc0() const
{
    return flag;
}
}   // namespace f4m_140595dc0

// @f4 0x140595dd0
namespace f4m_140595dd0 {
struct Record_140595dd0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_140595dd0(const Record_140595dd0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 12);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140595dd0

// @f4 0x140595de0
namespace f4m_140595de0 {
struct FUN_140595de0_Struct {
    uint64_t unk00;
    uint8_t unk08[0xd68];
    uint64_t unkD70;
};

extern "C" uint64_t FUN_140595de0(FUN_140595de0_Struct* self)
{
    typedef uint64_t (*VFunc)(FUN_140595de0_Struct*);
    uint64_t result = reinterpret_cast<VFunc>(reinterpret_cast<uint64_t*>(self->unk00)[0x5c])(self);
    if (result != 0) {
        return reinterpret_cast<VFunc>(reinterpret_cast<uint64_t*>(self->unk00)[0x5c])(self);
    }
    return self->unkD70;
}
}   // namespace f4m_140595de0

// @f4 0x140595f50
namespace f4m_140595f50 {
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
struct ActorRefLinkMapTag;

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
typedef BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag> ActorRefLinkScatterTable;

// src: reasoned
extern "C" void FUN_140596630(
    ActorRefLinkScatterTable* table,
    ActorRefLinkScatterTable::Entry* entries,
    uint32_t hash,
    ActorRefLinkScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorRefLinkMapTag>::Grow() {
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
                FUN_140596630(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140595f50
