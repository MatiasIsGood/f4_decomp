// src/f4staging/f4blk_1402d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1402da000
namespace f4m_1402da000 {
// FUN_1402da000: constructs a ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8>.
// The constructor stores the form-creation input at +8, installs the ConcreteFormFactory base
// vftable, registers the factory in the global form-type table through FUN_140151bd0(0x98, this),
// and finally installs the ConcreteObjectFormFactory vftable.
// src: RTTI - the executable's vftable symbols name the class and its arguments.

class BGSSoundCategorySnapshot;

void FUN_140151bd0(unsigned char formType, void* factory);  // registers a factory by form-type id

template <class T, unsigned char formType>
class ConcreteFormFactory
{
public:
    void* unk08;  // form-creation input
    ConcreteFormFactory(void* a) : unk08(a) { FUN_140151bd0(formType, this); }
    virtual void vm00();
};

template <class T, unsigned char formType, unsigned char unkA, unsigned char unkB>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, formType>
{
public:
    ConcreteObjectFormFactory(void* a) : ConcreteFormFactory<T, formType>(a) {}
    virtual void vm00();
};

ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8> FUN_1402da000(void* handler)
{
    return ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8>(handler);
}
}   // namespace f4m_1402da000

// @f4 0x1402da0b0
namespace f4m_1402da0b0 {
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

void FUN_1402da890(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1402da0b0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1402da890(entry, &entry->owner);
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
}   // namespace f4m_1402da0b0

// @f4 0x1402da1b0
namespace f4m_1402da1b0 {
class TESForm;
class BGSSoundCategorySnapshot;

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
ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory()
{
    FUN_140151c30(152);
    FUN_140151af0(this);
}
}   // namespace f4m_1402da1b0

// @f4 0x1402da260
namespace f4m_1402da260 {
// src: RTTI
class BGSSoundCategory : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSSoundCategory.
BGSSoundCategory* FUN_1402da260(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSSoundCategory*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402da260

// @f4 0x1402da290
namespace f4m_1402da290 {
struct Obj { uint8_t unknown0[0x10]; void* f10; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);

// Clears the slot and optionally returns the object to the cache.
Obj* FUN_1402da290(Obj* self, int flag)
{
    self->f10 = 0;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1402da290

// @f4 0x1402da2e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402da2e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSSoundCategorySnapshot;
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

ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* FUN_1402da2e0(ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402da2e0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402da350
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402da350 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSSoundCategorySnapshot;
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

ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* FUN_1402da350(ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402da350
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402da3c0
namespace f4m_1402da3c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c6d6d8[];
void FUN_1402da0b0(void* ptr);
void FUN_140152030(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1402da3c0(void** self, uint32_t flags) {
    self[0] = DAT_142c6d6d8;
    FUN_1402da0b0(reinterpret_cast<uint8_t*>(self) + 40);
    FUN_140152030(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402da3c0

// @f4 0x1402da430
namespace f4m_1402da430 {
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

// BSTScatterTableEntry<BGSSoundCategory*, float>: one slot of the hash table.
struct BGSSoundCategoryFloatEntry {
    void* key;
    float value;
    BGSSoundCategoryFloatEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, float>>
struct BGSSoundCategoryFloatEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402da430(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSSoundCategoryFloatEntryAllocator::FUN_1402da430(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSSoundCategoryFloatEntry), 0, false);
}
}   // namespace f4m_1402da430

// @f4 0x1402da510
namespace f4m_1402da510 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

extern const unsigned char DAT_1436e0f78[];

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char reserved[12];
    unsigned capacity;
    unsigned freeCount;
    unsigned good;
    const Entry* sentinel;
    struct HeapAllocator {
        size_t reserved;
        Entry* entries;
        HeapAllocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), freeCount(0), good(0),
        sentinel(reinterpret_cast<const Entry*>(DAT_1436e0f78)) {}
};

class BGSSoundCategory;
class BGSSoundCategorySnapshot : public TESForm {
    BSTHashMap<BGSSoundCategory*, float> categoryMult;
    signed char priority;
public:
    BGSSoundCategorySnapshot() : priority(50) { formType = 152; }
    virtual ~BGSSoundCategorySnapshot();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1402da510
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::Create();
}   // namespace f4m_1402da510

// @f4 0x1402da5a0
namespace f4m_1402da5a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402da5a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402da5a0

// @f4 0x1402da630
namespace f4m_1402da630 {
struct ListNode
{
    void* key;
    uint64_t unk08;
    ListNode* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t bucketCount;
    uint64_t unk08;
    ListNode* sentinel;
};

// Looks up a key in the bucket chain, stopping at the end sentinel.
ListNode* FUN_1402da630(HashTable* self, ListNode* buckets, uint32_t hash, void** keyPtr)
{
    ListNode* found = 0;
    if (buckets)
    {
        uint32_t index = (self->bucketCount - 1) & hash;
        ListNode* node = &buckets[index];
        if (node)
        {
            if (node->next != found)
            {
                void* key = *keyPtr;
                do
                {
                    if (node->key == key)
                    {
                        found = node;
                        break;
                    }
                    node = node->next;
                } while (node != found && node != self->sentinel);
            }
        }
    }
    return found;
}
}   // namespace f4m_1402da630

// @f4 0x1402da690
namespace f4m_1402da690 {
struct BGSSoundCategory;

struct ScatterEntry1402da690 {
    BGSSoundCategory* key;
    float value;
    uint32_t pad0C;
    ScatterEntry1402da690* next;
};

struct ScatterTable1402da690 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0C;
    ScatterEntry1402da690* sentinel;
    uint64_t pad18;
    ScatterEntry1402da690* entries;

    bool GetAtImpl(BGSSoundCategory* const& aKey, float& aValue) const;
};

extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1402da690
bool ScatterTable1402da690::GetAtImpl(BGSSoundCategory* const& aKey, float& aValue) const
{
    uint32_t hash;
    FUN_141b10830(&hash, (uint64_t)aKey, 0);

    ScatterEntry1402da690* result = 0;
    if (entries) {
        ScatterEntry1402da690* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_1402da690

// @f4 0x1402da730
namespace f4m_1402da730 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundCategorySnapshotFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x98);
}
}   // namespace f4m_1402da730

// @f4 0x1402da740
namespace f4m_1402da740 {
void* FUN_1402da740(void** block)
{
    return block[1];
}
}   // namespace f4m_1402da740

// @f4 0x1402da750
namespace f4m_1402da750 {
// BSTScatterTableEntry<BGSSoundCategory*, float>: one slot of the hash table.
struct BGSSoundCategoryFloatEntry {
    void* key;
    float value;
    BGSSoundCategoryFloatEntry* next;
};

// BSTScatterTableKernel for keys BGSSoundCategory* and values float: the counts of a hash table.
struct BGSSoundCategoryFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSoundCategoryFloatEntry* FUN_1402da750(BGSSoundCategoryFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSoundCategoryFloatEntry* BGSSoundCategoryFloatEntryKernel::FUN_1402da750(BGSSoundCategoryFloatEntry* entries)
{
    BGSSoundCategoryFloatEntry* entry = nullptr;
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
}   // namespace f4m_1402da750

// @f4 0x1402da7b0
namespace f4m_1402da7b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundCategorySnapshotFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1402da7b0

// @f4 0x1402da7c0
namespace f4m_1402da7c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402da7c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402da7c0

// @f4 0x1402da7d0
namespace f4m_1402da7d0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSSoundCategorySnapshotFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x79);
}
}   // namespace f4m_1402da7d0

// @f4 0x1402da7e0
namespace f4m_1402da7e0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1402da7e0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1402da7e0

// @f4 0x1402da800
namespace f4m_1402da800 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_1402da800(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1402da800

// @f4 0x1402da890
namespace f4m_1402da890 {
void FUN_1402da890()
{
}
}   // namespace f4m_1402da890

// @f4 0x1402da8a0
namespace f4m_1402da8a0 {
// Reads the 32-bit value the argument points to.
int FUN_1402da8a0(int* value) {
    return *value;
}
}   // namespace f4m_1402da8a0

// @f4 0x1402da8b0
namespace f4m_1402da8b0 {
// Returns the object itself.
void* FUN_1402da8b0(void* self) { return self; }
}   // namespace f4m_1402da8b0

// @f4 0x1402da8c0
namespace f4m_1402da8c0 {
// Returns the object itself.
void* FUN_1402da8c0(void* self) { return self; }
}   // namespace f4m_1402da8c0

// @f4 0x1402da8d0
namespace f4m_1402da8d0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1402da8d0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402da8d0

// @f4 0x1402da8e0
namespace f4m_1402da8e0 {
struct Unk1402da8e0 {
    int unk00;
    int unk04;
    int unk08;
};

int FUN_1402da8e0(Unk1402da8e0* self) {
    return self->unk04 - self->unk08;
}
}   // namespace f4m_1402da8e0

// @f4 0x1402da8f0
namespace f4m_1402da8f0 {
// src: reasoned name

extern unsigned char DAT_1436e0f78[];

void* FUN_1402da8f0()
{
    return DAT_1436e0f78;
}
}   // namespace f4m_1402da8f0

// @f4 0x1402da900
namespace f4m_1402da900 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402da900(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402da900

// @f4 0x1402da910
namespace f4m_1402da910 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402da910(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402da910

// @f4 0x1402da920
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402da920 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1402daa70(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1402da920(unsigned char* table)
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
                FUN_1402daa70(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402da920
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402daa70
namespace f4m_1402daa70 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_1402da750(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1402daa70(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402da750(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402daa70

// @f4 0x1402dabc0
namespace f4m_1402dabc0 {
struct HashMap_1402dabc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402d9b00(HashMap_1402dabc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402da920(HashMap_1402dabc0* map);

void FUN_1402dabc0(HashMap_1402dabc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402d9b00(map, map->entries, keyHash, key, value, &result))
        FUN_1402da920(map);
}
}   // namespace f4m_1402dabc0

// @f4 0x1402dad70
namespace f4m_1402dad70 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the two maps (0xDEADBEEF).  src: reasoned
extern uint32_t DAT_1436e1088;
extern uint32_t DAT_1436e108c;
// src: PC_PDB_2019 (data name)
extern SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold;

class BGSSoundDescriptorForm;
// Which sound descriptor plays for a keyword.  src: PC_PDB_2019 (class name, field names)
class BGSSoundKeywordMapping : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSoundKeywordMapping();
    virtual ~BGSSoundKeywordMapping();
    // A BSTSet<BGSKeyword*> (the same layout as a map).  src: PC_PDB_2019 (field name)
    BSTHashMap<&DAT_1436e1088> KeywordSet;
    BSTHashMap<&DAT_1436e108c> ReverbDescMap;
    BGSSoundDescriptorForm* pDescriptor;
    BGSSoundDescriptorForm* pExteriorTail;
    BGSSoundDescriptorForm* pVATSDescriptor;
    float fVATSDescThreshold;
};

BGSSoundKeywordMapping::BGSSoundKeywordMapping() : pDescriptor(0), pExteriorTail(0), pVATSDescriptor(0)
{
    fVATSDescThreshold = fDefaultVATSDescriptorThreshold.uValue.f;
    formType = 0x94;
}
}   // namespace f4m_1402dad70

// @f4 0x1402dadf0
namespace f4m_1402dadf0 {
struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* DAT_142c6d9e8[];
void FUN_1402dd450(void* apThis);
void FUN_1402dd510(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1402dadf0(Object* apThis)
{
	apThis->pVtable = DAT_142c6d9e8;
	FUN_1402dd450(&apThis->k58);
	FUN_1402dd510(&apThis->k28);
	FUN_140152030(apThis);
}
}   // namespace f4m_1402dadf0

// @f4 0x1402dae30
namespace f4m_1402dae30 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1402dae30 { uint32_t key; void* value; Entry_1402dae30* next; };

struct Table_1402dae30 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1402dae30* sentinel;
    uint8_t pad18[0x8];
    Entry_1402dae30* entries;

    __forceinline Entry_1402dae30* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_1402dae30* result = 0;
        if (entries) {
            Entry_1402dae30* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1402dae30 {
    uint8_t pad0[0x58];
    Table_1402dae30 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1402dae30(Owner_1402dae30* table, uint32_t key)
{
    void* value = 0;
    Entry_1402dae30* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1402dae30
