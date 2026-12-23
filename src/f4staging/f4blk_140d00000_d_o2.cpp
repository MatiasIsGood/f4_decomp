// src/f4staging/f4blk_140d00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140d0d050
namespace f4m_140d0d050 {
struct FUN_140d0d050_Data
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
};

FUN_140d0d050_Data* FUN_140d0f470(void* a, void* b, void* c, void* d);

// Reasoned: looks the data up; writes its value and returns whether it was found.
bool FUN_140d0d050(void* a, void* b, void* c, void* d, uint32_t* value)
{
    FUN_140d0d050_Data* data = FUN_140d0f470(a, b, c, d);
    bool found = data != NULL;
    if (found)
        *value = data->value;
    return found;
}
}   // namespace f4m_140d0d050

// @f4 0x140d0d080
namespace f4m_140d0d080 {
namespace BSResource {
struct ID {
    unsigned file;
    unsigned extension;
    unsigned directory;
};
}

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Policy> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Policy, class Hash, class Allocator, int BucketSize>
struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableKernel;

template <class Key, class Value, class Policy, class Hash, class Allocator, int BucketSize>
class BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Policy, Hash, Allocator, BucketSize> > {
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;

public:
    const Entry* GetAt(const Entry* entries, unsigned capacity, const Key& key) const;

    template <class Out>
    bool GetAt(const Entry* entries, unsigned capacity, const Key& key, Out& value) const;
};

template <>
struct BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> {
    BSResource::ID value;
};

typedef BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> ResourceEntry;
typedef BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<ResourceEntry>, 8> ResourceTraits;

// src: PC_PDB_2019 0x140d0d080
template <>
template <>
bool BSTScatterTableKernel<ResourceTraits>::GetAt<BSResource::ID>(
    const ResourceEntry* entries, unsigned capacity, const BSResource::ID& key, BSResource::ID& value) const
{
    const ResourceEntry* entry = GetAt(entries, capacity, key);
    const bool found = entry != nullptr;
    if (found) {
        value.directory = entry->value.directory;
        const uint64_t file = (static_cast<uint64_t>(entry->value.extension) << 32) | entry->value.file;
        value.file = static_cast<unsigned>(file);
        value.extension = static_cast<unsigned>(file >> 32);
    }
    return found;
}
}   // namespace f4m_140d0d080

// @f4 0x140d0d0d0
namespace f4m_140d0d0d0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void FUN_140d0d0d0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::FUN_140d0d0d0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140d0d0d0

// @f4 0x140d0d190
namespace f4m_140d0d190 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// A 0x18-byte entry holding a pointer cleared during reset.  src: reasoned name
struct Entry {
    uint64_t unk00;  // +0x00
    uint64_t unk08;  // +0x08
    void* ptr10;     // +0x10
};

// A container of Entry items with a heap-backed buffer.  src: reasoned name
struct EntryContainer {
    uint32_t unk00;   // +0x00
    uint32_t count;   // +0x04
    uint32_t unk08;   // +0x08
    uint32_t unk0c;   // +0x0c
    uint64_t unk10;   // +0x10
    uint64_t unk18;   // +0x18
    Entry* entries;   // +0x20
};

// Clears entries, optionally freeing the backing buffer.  src: reasoned name
void FUN_140d0d190(EntryContainer* container, void (*callback)(Entry*, Entry*), bool deallocate)
{
    Entry* entry = container->entries;
    if (entry != 0) {
        uint32_t count = container->count;
        if (count != 0) {
            do {
                --count;
                if (entry->ptr10 != 0) {
                    callback(entry, entry);
                    entry->ptr10 = 0;
                }
                ++entry;
            } while (count != 0);
        }

        if (deallocate) {
            Entry* buffer = container->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(buffer, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }

    uint32_t count = container->count;
    container->unk08 = count;
    container->unk0c = count;
}
}   // namespace f4m_140d0d190

// @f4 0x140d0d250
namespace f4m_140d0d250 {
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

void FUN_140d0d250(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                fn(table, table + 12);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140d0d250

// @f4 0x140d0d630
namespace f4m_140d0d630 {
struct ScatterKey {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
    __forceinline ScatterKey(const ScatterKey& o) : file(o.file), ext(o.ext), dir(o.dir) {}
};
typedef ScatterKey ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad0c;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, ScatterEntry* n) : key(k), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_140d0f7b0(void* table, ScatterEntry* entries);
void __fastcall FUN_141b10740(uint32_t* outHash, const void* buf, uint32_t len, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140d0d630
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    (void)val;
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, sentinel);
            --freeCount;
            result = true;
        } else {
            uint64_t k01 = (static_cast<uint64_t>(key.ext) << 32) | key.file;
            uint32_t k2 = key.dir;
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if ((static_cast<uint8_t>(((static_cast<uint64_t>(cur->key.ext) << 32) | cur->key.file) == k01) & static_cast<uint8_t>(cur->key.dir == k2))) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = true;
            } else {
                ScatterEntry* spare = FUN_140d0f7b0(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10740(&homeHash, &slot->key, 12, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d0d630

// @f4 0x140d0d7b0
namespace f4m_140d0d7b0 {
struct Object_140d0d7b0
{
    char pad[0x20];
    void* table;    // 0x20
};

bool FUN_140d0d310(Object_140d0d7b0* self, void* table, uint32_t key, const uint32_t* keyPtr, void* a, void* b) throw();
void FUN_140d10540(Object_140d0d7b0* self) throw();

void FUN_140d0d7b0(Object_140d0d7b0* self, const uint32_t* keyPtr, void* a, void* b)
{
    uint32_t key = *keyPtr;
    while (!FUN_140d0d310(self, self->table, key, keyPtr, a, b)) {
        FUN_140d10540(self);
    }
}
}   // namespace f4m_140d0d7b0

// @f4 0x140d0d840
namespace f4m_140d0d840 {
struct Table_140d0d840
{
    uint8_t pad[0x20];
    void* data;
};

bool FUN_140d0d470(Table_140d0d840* table, void* data, uint32_t hash, uint32_t* key, void* a, void* b);
void FUN_140d10640(Table_140d0d840* table);

bool FUN_140d0d840(Table_140d0d840* table, uint32_t* key, void* a, void* b)
{
    uint32_t hash = *key;
    bool inserted = FUN_140d0d470(table, table->data, hash, key, a, b);
    while (!inserted)
    {
        FUN_140d10640(table);
        inserted = FUN_140d0d470(table, table->data, hash, key, a, b);
    }
    return inserted;
}
}   // namespace f4m_140d0d840

// @f4 0x140d0d8d0
namespace f4m_140d0d8d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char FUN_140d0d630(void*, void*, int, void*, void*, void*);
void FUN_140d10740(void*);
void FUN_141b10740(void*, void*, int, int);

void FUN_140d0d8d0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    FUN_141b10740(&tmp, apArg2, 0 + 0xc, 0);
    int value = tmp;
    if ((FUN_140d0d630(apArg1, apArg1->m20, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            FUN_140d10740(apArg1);
        } while ((FUN_140d0d630(apArg1, apArg1->m20, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace f4m_140d0d8d0

// @f4 0x140d0d960
namespace f4m_140d0d960 {
// The function's original name is not established, so the placeholder is retained.
// Splits a comma-delimited string into tokens: spaces and tabs before a token are
// skipped, and each completed token is handed to the token consumer.

extern void* DAT_145a738d0;
void FUN_140d10100(void* context, const char* token);

void FUN_140d0d960(const char* text)
{
    char token[0x110];
    char* out = 0;
    const char* in = text;
    int ch = 0;
    int state = 0;

    for (;;) {
        switch (state) {
        case 0:
            ch = *in++;
            if (ch == 0)
                return;
            if (ch == '\t' || ch == ' ')
                continue;
            state = 1;
            out = token;
            break;
        case 1:
            if (ch == 0) {
                *out = 0;
                FUN_140d10100(DAT_145a738d0, token);
                return;
            }
            if (ch != ',') {
                *out++ = ch;
                ch = *in++;
                break;
            }
            *out = 0;
            FUN_140d10100(DAT_145a738d0, token);
            state = 0;
            continue;
        case 2:
            break;
        }
        if (state == 2)
            return;
    }
}
}   // namespace f4m_140d0d960

// @f4 0x140d0da10
namespace f4m_140d0da10 {
void FUN_141b10d00(void*);

void* FUN_140d0da10(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140d0da10

// @f4 0x140d0dd70
namespace f4m_140d0dd70 {
void FUN_141b10d00(void*);

void* FUN_140d0dd70(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140d0dd70

// @f4 0x140d0de40
namespace f4m_140d0de40 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141b88ab0(ConstructedObject* object);

extern const char DAT_142d39fd8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140d0de40(ConstructedObject* object)
{
    FUN_141b88ab0(object);
    object->vtable = &DAT_142d39fd8;
    return object;
}
}   // namespace f4m_140d0de40

// @f4 0x140d0de70
namespace f4m_140d0de70 {
extern const void *DAT_142d064b0[], *DAT_142d3a010[], *DAT_142d3a028[];
extern const void *DAT_142d3a040[], *DAT_142d3a058[], *DAT_142d3a070[];
extern const unsigned DAT_14378a30c, DAT_14378a310, DAT_14378a314;
extern void *DAT_145a738d0;
extern void FUN_141b10d00(BSTArrayBase *self);
namespace BSResource {
    class CacheDrive { public: class Task; };
    struct FileID {
        unsigned uiFile, uiExt;
        void Clear() { uiFile = 0; uiExt = 0; }
    };
    struct ID : FileID {
        unsigned uiDir;
        void Clear() { FileID::Clear(); uiDir = 0; }
    };
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
}
struct TESDataHandlerPostBuildFileListEvent;

template<class Event> struct BSTEventSink {
    const void **vtable;
    explicit BSTEventSink(const void **table) : vtable(table) {}
};
template<class T> class BSTSingletonSDM {
protected:
    BSTSingletonSDM() { DAT_145a738d0 = static_cast<T *>(this); }
};
template<class T> struct BSTSmartPointer {
    T *pPtr;
    void Initialize() { pPtr = 0; }
};
struct CacheScatterTable {
    unsigned char policies[12];
    unsigned uiSize, uiFree, uiLastFree;
    const unsigned *pTerminator;
    void *allocatorState;
    void *pEntries;
    void Initialize(const unsigned &terminator) {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pEntries = 0;
        pTerminator = &terminator;
    }
};

namespace AppResourceCaching {
namespace {
class Manager : public BSTEventSink<BSResource::NameFoundEvent>,
                public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                public BSTEventSink<TESDataHandlerPostBuildFileListEvent>,
                public BSTSingletonSDM<Manager> {
    char cacheState[7];
    CacheScatterTable names, operations, archives;
    unsigned smallArrayCapacity;
    char inlineStorage[68];
    BSTArrayBase count;
    char arrayAlignment[4];
    BSResource::ID resourceID;
    BSTSmartPointer<BSResource::CacheDrive::Task> activeTask;
    BSResource::FileID lastFile;
    unsigned priority;
    unsigned queued, completed;
    bool hasName, enabled, flushing;
public:
    Manager();
};

// src: PC_PDB_2019 0x140d0de70
Manager::Manager()
    : BSTEventSink<BSResource::NameFoundEvent>(DAT_142d064b0),
      BSTEventSink<BSResource::ArchiveRegisteredEvent>(DAT_142d3a010),
      BSTEventSink<TESDataHandlerPostBuildFileListEvent>(DAT_142d3a028) {
    BSTEventSink<BSResource::NameFoundEvent>::vtable = DAT_142d3a040;
    BSTEventSink<BSResource::ArchiveRegisteredEvent>::vtable = DAT_142d3a058;
    BSTEventSink<TESDataHandlerPostBuildFileListEvent>::vtable = DAT_142d3a070;
    names.Initialize(DAT_14378a30c);
    operations.Initialize(DAT_14378a310);
    archives.Initialize(DAT_14378a314);
    smallArrayCapacity = 0x80000000;
    FUN_141b10d00(&count);
    resourceID.Clear();
    activeTask.Initialize();
    lastFile.Clear();
    priority = ~0u;
    queued = 0;
    completed = 0;
    hasName = false;
    enabled = false;
    flushing = false;
}
}
}
}   // namespace f4m_140d0de70

// @f4 0x140d0dfa0
namespace f4m_140d0dfa0 {
struct FixedString
{
    const char* entry;
};

struct NamedRecord
{
    FixedString name;
    uint64_t state;
};

struct NamedRecordArray;
void FUN_141b41e60(FixedString* name);
void FUN_141b11be0(NamedRecordArray* storage);
void FUN_141b10fc0(uint32_t* count);

struct NamedRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        NamedRecord entries[4];
        NamedRecord* allocation;
    };
    uint32_t count;

    NamedRecord* Data()
    {
        return (capacityAndFlags >> 31) ? entries : allocation;
    }

    void FUN_140d0dfa0();
};

void NamedRecordArray::FUN_140d0dfa0()
{
    if (Data())
    {
        uint32_t size = count;
        NamedRecord* record = Data();
        if (size)
        {
            size_t remaining = size;
            do
            {
                FUN_141b41e60(&record->name);
                ++record;
            } while (--remaining);
        }
        FUN_141b11be0(this);
        count = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140d0dfa0
