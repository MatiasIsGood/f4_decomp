// src/f4staging/f4blk_1409f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409f1060
namespace f4m_1409f1060 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1409f1060(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1409f1060

// @f4 0x1409f1120
namespace f4m_1409f1120 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, int* state) throw();

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Entry_1409f1120
{
    NiRefObject* key;               // 0x00
    Entry_1409f1120* next;          // 0x08
};

typedef void (*Functor_1409f1120)(const Entry_1409f1120&, const Entry_1409f1120&);

struct Table_1409f1120
{
    void FUN_1409f1120(Functor_1409f1120 aFunctor, bool abFreeMemory);

    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t freeCount;             // 0x08
    uint32_t mask;                  // 0x0c
    char pad10[0x10];
    Entry_1409f1120* pTable;        // 0x20
};

void Table_1409f1120::FUN_1409f1120(Functor_1409f1120 aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        Entry_1409f1120* entry = pTable;
        int32_t remaining = capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    aFunctor(*entry, *entry);
                    NiRefObject* object = entry->key;
                    entry->next = 0;
                    if (object)
                    {
                        long count = _InterlockedDecrement(&object->refCount);
                        if (count == 0)
                            object->DeleteThis();
                    }
                }
                ++entry;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            Entry_1409f1120* memory = pTable;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
            capacity = 0;
            pTable = 0;
        }
    }
    else
        capacity = 0;
    freeCount = capacity;
    mask = capacity;
}
}   // namespace f4m_1409f1120

// @f4 0x1409f11f0
namespace f4m_1409f11f0 {
struct ScatterEntry_1409f11f0 {
    uint32_t key;
    uint8_t value;
    ScatterEntry_1409f11f0* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry_1409f11f0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1409f11f0;
extern ScatterEntry_1409f11f0* FUN_1409f50e0(ScatterTable_1409f11f0* table, ScatterEntry_1409f11f0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1409f11f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f11f0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1409f11f0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable_1409f11f0::InsertEntry(ScatterEntry_1409f11f0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f11f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f11f0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1409f11f0* freeEntry = FUN_1409f50e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1409f11f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f11f0), entry, sizeof(ScatterEntry_1409f11f0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f11f0

// @f4 0x1409f1360
namespace f4m_1409f1360 {
struct ScatterEntry_1409f1360 {
    uint64_t key;
    ScatterEntry_1409f1360* next;

    ScatterEntry_1409f1360(const uint64_t& newKey, ScatterEntry_1409f1360* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1409f1360;
extern ScatterEntry_1409f1360* FUN_1409f5130(ScatterTable_1409f1360* table, ScatterEntry_1409f1360* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1409f1360 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f1360* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_1409f1360* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_1409f1360::InsertEntry(ScatterEntry_1409f1360* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f1360* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1409f1360(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f1360* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1409f1360* freeEntry = FUN_1409f5130(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1409f1360* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1409f1360(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f1360), entry, sizeof(ScatterEntry_1409f1360));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1409f1360(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1360

// @f4 0x1409f1490
namespace f4m_1409f1490 {
struct ScatterEntry_1409f1490 {
    uint64_t key;
    ScatterEntry_1409f1490* next;

    ScatterEntry_1409f1490(const uint64_t& newKey, ScatterEntry_1409f1490* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1409f1490;
extern ScatterEntry_1409f1490* FUN_1409f5180(ScatterTable_1409f1490* table, ScatterEntry_1409f1490* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1409f1490 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f1490* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_1409f1490* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_1409f1490::InsertEntry(ScatterEntry_1409f1490* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f1490* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1409f1490(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f1490* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1409f1490* freeEntry = FUN_1409f5180(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1409f1490* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1409f1490(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f1490), entry, sizeof(ScatterEntry_1409f1490));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1409f1490(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1490

// @f4 0x1409f15c0
namespace f4m_1409f15c0 {
struct NiGeom_1409f15c0 {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr_1409f15c0 {
    NiGeom_1409f15c0* ptr;
    NiPtr_1409f15c0(const NiPtr_1409f15c0& other) : ptr(other.ptr) {
        NiGeom_1409f15c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1409f15c0 {
    NiPtr_1409f15c0 key;
    ScatterEntry_1409f15c0* next;
    ScatterEntry_1409f15c0(const NiPtr_1409f15c0& newKey, ScatterEntry_1409f15c0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1409f15c0;
extern ScatterEntry_1409f15c0* FUN_1409f51d0(ScatterTable_1409f15c0* table, ScatterEntry_1409f15c0* entries);
extern void FUN_141b10830(uint32_t* outHash, NiGeom_1409f15c0* key, uint32_t seed);

struct ScatterTable_1409f15c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f15c0* sentinel;
    bool SetAt(ScatterEntry_1409f15c0* entries, uint32_t hash, const NiPtr_1409f15c0* key);
};

// src: PC_PDB_2019 0x1409f15c0
bool ScatterTable_1409f15c0::SetAt(ScatterEntry_1409f15c0* entries, uint32_t hash, const NiPtr_1409f15c0* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f15c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1409f15c0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f15c0* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1409f15c0* freeEntry = FUN_1409f51d0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_1409f15c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1409f15c0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f15c0), entry, sizeof(ScatterEntry_1409f15c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1409f15c0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f15c0

// @f4 0x1409f1720
namespace f4m_1409f1720 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1409f11f0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1409f6000(Object* object);

// Retries an operation until it succeeds.
void FUN_1409f1720(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1409f11f0(object, object->field_20, value, id, arg, extra))
        FUN_1409f6000(object);
}
}   // namespace f4m_1409f1720

// @f4 0x1409f17b0
namespace f4m_1409f17b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1409f6110(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1409f1360(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1409f17b0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1409f1360(table, table->entries, keyHash, key, value, extra)) {
        FUN_1409f6110(table);
    }
}
}   // namespace f4m_1409f17b0

// @f4 0x1409f1840
namespace f4m_1409f1840 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1409f6220(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1409f1490(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1409f1840(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1409f1490(table, table->entries, keyHash, key, value, extra)) {
        FUN_1409f6220(table);
    }
}
}   // namespace f4m_1409f1840

// @f4 0x1409f18d0
namespace f4m_1409f18d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1409f6330(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1409f15c0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1409f18d0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1409f15c0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1409f6330(table);
    }
}
}   // namespace f4m_1409f18d0

// @f4 0x1409f1960
namespace f4m_1409f1960 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1409ebaf0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1409f1960(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1409ebaf0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1409f1960(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1960

// @f4 0x1409f1a30
namespace f4m_1409f1a30 {
struct Node_1409f1a30;
struct Leaf_1409f1a30;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1409f1a30 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1409f1a30* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1409f1a30* AsLeaf();
};

struct Node_1409f1a30 {
    uint8_t unk00[0x128];
    Object_1409f1a30** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1409e9710(void* visitor, Leaf_1409f1a30* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1409f1a30(Object_1409f1a30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1409f1a30* leaf = object->AsLeaf()) {
            result = FUN_1409e9710(visitor, leaf);
        } else if (Node_1409f1a30* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1409f1a30* child = node->children[i];
                result = FUN_1409f1a30(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1a30

// @f4 0x1409f1af0
namespace f4m_1409f1af0 {
struct Node_1409f1af0;
struct Leaf_1409f1af0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1409f1af0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1409f1af0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1409f1af0* AsLeaf();
};

struct Node_1409f1af0 {
    uint8_t unk00[0x128];
    Object_1409f1af0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1409ec340(void* visitor, Leaf_1409f1af0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1409f1af0(Object_1409f1af0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1409f1af0* leaf = object->AsLeaf()) {
            result = FUN_1409ec340(visitor, leaf);
        } else if (Node_1409f1af0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1409f1af0* child = node->children[i];
                result = FUN_1409f1af0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1af0

// @f4 0x1409f1be0
namespace f4m_1409f1be0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* FUN_1409f1be0(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1409f1be0

// @f4 0x1409f1c50
namespace f4m_1409f1c50 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409f1c50 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409f1c50* FUN_1409f1c50();
};

extern void FUN_141b10d00(void*);

Cls1409f1c50* Cls1409f1c50::FUN_1409f1c50()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1409f1c50

// @f4 0x1409f1c80
namespace f4m_1409f1c80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1409f1c80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1409f1c80

// @f4 0x1409f1ca0
namespace f4m_1409f1ca0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1409f1ca0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1409f1ca0

// @f4 0x1409f1cc0
namespace f4m_1409f1cc0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* FUN_1409f1cc0(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1409f1cc0

// @f4 0x1409f1d30
namespace f4m_1409f1d30 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409f1d30 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409f1d30* FUN_1409f1d30();
};

extern void FUN_141b10d00(void*);

Cls1409f1d30* Cls1409f1d30::FUN_1409f1d30()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1409f1d30

// @f4 0x1409f1d60
namespace f4m_1409f1d60 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_1409f1d60(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_1409f1d60

// @f4 0x1409f1e80
namespace f4m_1409f1e80 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1409f1e80(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1409f1e80

// @f4 0x1409f1ec0
namespace f4m_1409f1ec0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1409f1ec0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1409f1ec0

// @f4 0x1409f1f00
namespace f4m_1409f1f00 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1409f1f00(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1409f1f00

// @f4 0x1409f1f40
namespace f4m_1409f1f40 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1409f1f40(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1409f1f40
