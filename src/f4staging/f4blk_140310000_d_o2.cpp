// src/f4staging/f4blk_140310000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>

// @f4 0x14031d030
namespace f4m_14031d030 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_141b42850(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_14031d030(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_141b42850(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_14031d030

// @f4 0x14031d0a0
namespace f4m_14031d0a0 {
// FUN_14031d0a0: clears a hash map keyed by names. Every occupied entry is passed to
// a_visitor before its name is released. When a_release is set the entry block goes back to
// the pool. The free and good counts are reset to the remaining capacity.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct NameKey
{
    void* data;
};

void FUN_141b427e0(NameKey* a_key);

struct NameEntry
{
    void* value;
    NameKey key;
    NameEntry* next;
};

typedef void (*EntryVisitor)(NameEntry* a_entry, NameKey* a_key);

struct NameMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    NameEntry* entries;
};

void FUN_14031d0a0(NameMap* a_map, EntryVisitor a_visitor, bool a_release)
{
    NameEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_visitor(entry, &entry->key);
                entry->next = 0;
                FUN_141b427e0(&entry->key);
            }
            ++entry;
        }
        if (a_release) {
            NameEntry* block = a_map->entries;
            if (DAT_1438cce00.state != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            a_map->capacity = 0;
            a_map->entries = 0;
        }
    } else {
        a_map->capacity = 0;
    }
    a_map->free = a_map->capacity;
    a_map->good = a_map->capacity;
}
}   // namespace f4m_14031d0a0

// @f4 0x14031d180
namespace f4m_14031d180 {
struct ValObj_14031d180 {
    uint64_t data;
};

extern "C" {
void FUN_141b42770(ValObj_14031d180* dst, const ValObj_14031d180* src);
void FUN_141b42850(ValObj_14031d180* dst, const ValObj_14031d180* src);
}

struct ScatterEntry_14031d180;
extern "C" void FUN_14031d940(ScatterEntry_14031d180* dst, ScatterEntry_14031d180* next, const uint64_t* key, const ValObj_14031d180* value);

struct ScatterEntry_14031d180 {
    uint64_t key;
    ValObj_14031d180 value;
    ScatterEntry_14031d180* next;

    ScatterEntry_14031d180(ScatterEntry_14031d180* nextEntry, const uint64_t& newKey, const ValObj_14031d180& newValue) {
        key = newKey;
        FUN_141b42770(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_14031d180;
extern ScatterEntry_14031d180* FUN_14031dba0(ScatterTable_14031d180* table, ScatterEntry_14031d180* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_14031d180 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14031d180* sentinel;
    bool SetAt(ScatterEntry_14031d180* entries, uint32_t hash, const uint64_t* key, const ValObj_14031d180* value);
};

// src: PC_PDB_2019 0x14031d180
bool ScatterTable_14031d180::SetAt(ScatterEntry_14031d180* entries, uint32_t hash, const uint64_t* key, const ValObj_14031d180* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14031d180* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14031d180(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14031d180* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141b42850(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14031d180* freeEntry = FUN_14031dba0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_14031d180* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14031d940(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14031d180), entry, sizeof(ScatterEntry_14031d180));
                        home->next = freeEntry;
                        FUN_14031d940(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14031d180

// @f4 0x14031d2f0
namespace f4m_14031d2f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14031dd20(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14031d180(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14031d2f0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14031d180(table, table->entries, keyHash, key, value, extra)) {
        FUN_14031dd20(table);
    }
}
}   // namespace f4m_14031d2f0

// @f4 0x14031d430
namespace f4m_14031d430 {
struct RefPtr {
    void* pointee;
};

void FUN_141b42770(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* FUN_14031d430(RefCountedHolder* self, const RefCountedHolder* rhs, const RefPtr* extra)
{
    self->unk00 = rhs->unk00;
    FUN_141b42770(&self->unk08, extra);
    return self;
}
}   // namespace f4m_14031d430

// @f4 0x14031d460
namespace f4m_14031d460 {
extern "C" void FUN_141b42770(void* self, void* src);

struct Result_14015a1f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result_14015a1f0* FUN_14031d460(Result_14015a1f0* self, uint64_t value, uint64_t* src, void* arg)
{
    self->unk00 = *src;
    FUN_141b42770(reinterpret_cast<uint8_t*>(self) + 8, arg);
    self->unk10 = value;
    return self;
}
}   // namespace f4m_14031d460

// @f4 0x14031d4d0
namespace f4m_14031d4d0 {
class TESForm;
class TESLevItem;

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
ConcreteFormFactory<TESLevItem, 56>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(56, this);
}
}   // namespace f4m_14031d4d0

// @f4 0x14031d580
namespace f4m_14031d580 {
struct PoolEntry2;
struct PoolTable2;

void FUN_14031dcc0(void*, void*);
void FUN_141b427e0(void*);
void FUN_141b0f2e0(uint64_t*, void*, int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void FUN_14031d580(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    FUN_14031dcc0(entry, &entry->unk08);
                    entry->unk10 = 0;
                    FUN_141b427e0(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_14031d580

// @f4 0x14031d6c0
namespace f4m_14031d6c0 {
class TESForm;
class TESLevItem;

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
ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory()
{
    FUN_140151c30(56);
    FUN_140151af0(this);
}
}   // namespace f4m_14031d6c0

// @f4 0x14031d734
namespace f4m_14031d734 {
struct TESLevItemPrimaryBase_14031d734 {
    virtual ~TESLevItemPrimaryBase_14031d734();
    char pad[0x60];
};

struct TESLevItemSecondaryBase_14031d734 {
    virtual ~TESLevItemSecondaryBase_14031d734();
};

class TESLevItem : public TESLevItemPrimaryBase_14031d734, public TESLevItemSecondaryBase_14031d734 {
public:
    // src: RTTI 0x14031d734
    virtual ~TESLevItem();
};


template <class T>
void InstantiateVtable_14031d734() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14031d734<TESLevItem>();
}   // namespace f4m_14031d734

// @f4 0x14031d740
namespace f4m_14031d740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_14031d740(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b427e0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14031d740

// @f4 0x14031d7b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031d7b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLevItem;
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

ConcreteFormFactory<TESLevItem, 56>* FUN_14031d7b0(ConcreteFormFactory<TESLevItem, 56>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031d7b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031d820
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031d820 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLevItem;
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

ConcreteFormFactory<TESLevItem, 56>* FUN_14031d820(ConcreteFormFactory<TESLevItem, 56>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031d820
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031d890
namespace f4m_14031d890 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14031c770(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14031d890(void* object, uint32_t flags)
{
    FUN_14031c770(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14031d890

// @f4 0x14031d8f0
namespace f4m_14031d8f0 {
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

// BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>: one slot of the hash table.
struct TESLevItemBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESLevItemBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>>
struct TESLevItemBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14031d8f0(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESLevItemBGSLocalizedStringEntryAllocator::FUN_14031d8f0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESLevItemBGSLocalizedStringEntry), 0, false);
}
}   // namespace f4m_14031d8f0

// @f4 0x14031d940
namespace f4m_14031d940 {
struct DataNode
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_141b42770(uint64_t* field, uint64_t value, const uint64_t* source);

void FUN_14031d940(DataNode* object, uint64_t data, const uint64_t* source, uint64_t value)
{
    if (object)
    {
        object->unknown000 = *source;
        FUN_141b42770(&object->unknown008, value, source);
        object->unknown010 = data;
    }
}
}   // namespace f4m_14031d940

// @f4 0x14031da10
namespace f4m_14031da10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14031da10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14031da10

// @f4 0x14031da80
namespace f4m_14031da80 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14031da80(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14031da80(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14031da80

// @f4 0x14031dae0
namespace f4m_14031dae0 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b42850(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_14031dae0(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_141b42850(destination, &found->value);
    return result;
}
}   // namespace f4m_14031dae0

// @f4 0x14031db80
namespace f4m_14031db80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x38);
}
}   // namespace f4m_14031db80

// @f4 0x14031db90
namespace f4m_14031db90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031db90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031db90

// @f4 0x14031dba0
namespace f4m_14031dba0 {
// BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>: one slot of the hash table.
struct TESLevItemBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESLevItemBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys TESLevItem* and values BGSLocalizedString: the counts of a hash table.
struct TESLevItemBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLevItemBGSLocalizedStringEntry* FUN_14031dba0(TESLevItemBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLevItemBGSLocalizedStringEntry* TESLevItemBGSLocalizedStringEntryKernel::FUN_14031dba0(TESLevItemBGSLocalizedStringEntry* entries)
{
    TESLevItemBGSLocalizedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14031dba0

// @f4 0x14031dc00
namespace f4m_14031dc00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLevItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_14031dc00

// @f4 0x14031dc10
namespace f4m_14031dc10 {
void* FUN_14031dc10(void** block)
{
    return block[1];
}
}   // namespace f4m_14031dc10

// @f4 0x14031dc20
namespace f4m_14031dc20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x12);
}
}   // namespace f4m_14031dc20

// @f4 0x14031dc30
namespace f4m_14031dc30 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14031dc30(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14031dc30

// @f4 0x14031dcc0
namespace f4m_14031dcc0 {
void FUN_14031dcc0()
{
}
}   // namespace f4m_14031dcc0

// @f4 0x14031dcd0
namespace f4m_14031dcd0 {
// Returns the object itself.
void* FUN_14031dcd0(void* self) { return self; }
}   // namespace f4m_14031dcd0

// @f4 0x14031dce0
namespace f4m_14031dce0 {
// Returns the object itself.
void* FUN_14031dce0(void* self) { return self; }
}   // namespace f4m_14031dce0

// @f4 0x14031dcf0
namespace f4m_14031dcf0 {
// src: reasoned name

extern unsigned char DAT_1436e38f0[];

void* FUN_14031dcf0()
{
    return DAT_1436e38f0;
}
}   // namespace f4m_14031dcf0

// @f4 0x14031dd00
namespace f4m_14031dd00 {
// Returns the address of a field at offset 8. // src: reasoned name

void* FUN_14031dd00(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_14031dd00

// @f4 0x14031dd10
namespace f4m_14031dd10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14031dd10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14031dd10

// @f4 0x14031dd20
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14031dd20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14031df00(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14031dd20(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_14031df00(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14031dd20
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14031de30
namespace f4m_14031de30 {
struct UnkTable_14031de30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14031de30
{
    uint64_t unk00;
    UnkTable_14031de30 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14031cf30(UnkTable_14031de30* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14031de30(UnkOwner_14031de30* owner, uint64_t* key)
{
    UnkTable_14031de30* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14031cf30(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14031de30

// @f4 0x14031de80
namespace f4m_14031de80 {
uintptr_t FUN_14031cf30(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14031de80(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14031cf30(self, a, b, c, scratch);
}
}   // namespace f4m_14031de80

// @f4 0x14031dea0
namespace f4m_14031dea0 {
void FUN_141b10830(uint32_t* out, const void* value, uint32_t seed);
bool FUN_14031cf30(void* self, void* buckets, uint32_t hash, const void* key, void* found);

// The owner's bucket array lives at offset 0x20.
struct KeyedTable { char pad[0x20]; void* buckets; };

// FUN_14031dea0: hash the key's id, then remove the matching entry.
// Parameters are opaque pointers: typed struct parameters make MSVC home them
// and shift the home-space slots for `found`, saved rbx and `hash`.
bool FUN_14031dea0(void* self, const void* key) {
    uint32_t hash;
    bool found;
    FUN_141b10830(&hash, *(const void* const*)key, 0);
    return FUN_14031cf30(self, ((KeyedTable*)self)->buckets, hash, key, &found);
}
}   // namespace f4m_14031dea0

// @f4 0x14031df00
namespace f4m_14031df00 {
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
    bool FUN_14031df00(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_14031dba0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_14031df00(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_14031dba0(this, entries);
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
}   // namespace f4m_14031df00
