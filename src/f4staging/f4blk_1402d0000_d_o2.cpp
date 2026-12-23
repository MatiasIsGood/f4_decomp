// src/f4staging/f4blk_1402d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1402dd220
namespace f4m_1402dd220 {
void FUN_1402dcfe0(void*);

void* FUN_1402dd220(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1402dcfe0(ptr);
    return apArg1;
}
}   // namespace f4m_1402dd220

// @f4 0x1402dd260
namespace f4m_1402dd260 {
void FUN_1402dcfe0(void*);

void* FUN_1402dd260(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1402dcfe0(ptr);
    return apArg1;
}
}   // namespace f4m_1402dd260

// @f4 0x1402dd2c0
namespace f4m_1402dd2c0 {
class TESForm;
class BGSSoundKeywordMapping;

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
ConcreteFormFactory<BGSSoundKeywordMapping, 148>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(148, this);
}
}   // namespace f4m_1402dd2c0

// @f4 0x1402dd380
namespace f4m_1402dd380 {
struct BSTTupleUintBGSKeyword;  // BSTTuple<uint,BGSKeyword*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<uint,BGSKeyword*>, BSScrapArrayAllocator>
struct BSTTupleUintBGSKeywordArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1402dd380();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleUintBGSKeywordArrayScrap::FUN_1402dd380()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1402dd380

// @f4 0x1402dd3b0
namespace f4m_1402dd3b0 {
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

    void FUN_1402dd3b0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1402dd3b0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1402dd3b0

// @f4 0x1402dd450
namespace f4m_1402dd450 {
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

void FUN_1402de0a0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1402dd450(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1402de0a0(entry, &entry->owner);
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
}   // namespace f4m_1402dd450

// @f4 0x1402dd510
namespace f4m_1402dd510 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_1402de0b0(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1402dd510(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_1402de0b0(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1402dd510

// @f4 0x1402dd660
namespace f4m_1402dd660 {
class TESForm;
class BGSSoundKeywordMapping;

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
ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory()
{
    FUN_140151c30(148);
    FUN_140151af0(this);
}
}   // namespace f4m_1402dd660

// @f4 0x1402dd7c0
namespace f4m_1402dd7c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

struct PooledObject
{
    void* vtable;
    uint64_t unk08;
    void* data;
};

// Clears the data pointer and releases the object's memory when the delete flag is set.
PooledObject* FUN_1402dd7c0(PooledObject* object, unsigned int flags)
{
    object->data = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dd7c0

// @f4 0x1402dd810
namespace f4m_1402dd810 {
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

// BSTScatterTableEntry<BGSKeyword*, (a set: no value)>: one slot of the hash table.
struct BGSKeywordSetEntry {
    void* key;
    BGSKeywordSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSKeywordSetEntry* FUN_1402dd810(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSKeywordSetEntry* BGSKeywordSetEntry::FUN_1402dd810(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1402dd810

// @f4 0x1402dd860
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402dd860 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSSoundKeywordMapping;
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

ConcreteFormFactory<BGSSoundKeywordMapping, 148>* FUN_1402dd860(ConcreteFormFactory<BGSSoundKeywordMapping, 148>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dd860
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dd8d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402dd8d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSSoundKeywordMapping;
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

ConcreteFormFactory<BGSSoundKeywordMapping, 148>* FUN_1402dd8d0(ConcreteFormFactory<BGSSoundKeywordMapping, 148>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dd8d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dd940
namespace f4m_1402dd940 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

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

Object* FUN_1402dd940(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c6d9e8;
	FUN_1402dd450(&apThis->k58);
	FUN_1402dd510(&apThis->k28);
	FUN_140152030(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1402dd940

// @f4 0x1402dd9d0
namespace f4m_1402dd9d0 {
struct BSTTupleUintBGSKeyword;  // BSTTuple<uint,BGSKeyword*>
class ScrapHeap;

// BSTArray<BSTTuple<uint,BGSKeyword*>, BSScrapArrayAllocator>
struct BSTTupleUintBGSKeywordArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintBGSKeywordArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<uint,BGSKeyword*>) */);
}
}   // namespace f4m_1402dd9d0

// @f4 0x1402dda10
namespace f4m_1402dda10 {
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

// BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>: one slot of the hash table.
struct UintBGSSoundDescriptorFormEntry {
    uint32_t key;
    void* value;
    UintBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>>
struct UintBGSSoundDescriptorFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402dda10(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSSoundDescriptorFormEntryAllocator::FUN_1402dda10(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSSoundDescriptorFormEntry), 0, false);
}
}   // namespace f4m_1402dda10

// @f4 0x1402dda60
namespace f4m_1402dda60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1402dda60(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1402dda60

// @f4 0x1402ddb30
namespace f4m_1402ddb30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1402ddb30(bool enable);
};

void NiCamera::FUN_1402ddb30(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402ddb30

// @f4 0x1402ddc00
namespace f4m_1402ddc00 {
class MemoryManager;
class BGSSoundKeywordMapping;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSSoundKeywordMapping* FUN_1402dad70(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSSoundKeywordMapping, static_cast<ENUM_FORM_ID>(148)> {
public:
    virtual BGSSoundKeywordMapping* FUN_1402ddc00();
};

// src: RTTI identifies the form factory specialization.
BGSSoundKeywordMapping* ConcreteFormFactory<BGSSoundKeywordMapping, static_cast<ENUM_FORM_ID>(148)>::FUN_1402ddc00()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xa0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402dad70(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402ddc00

// @f4 0x1402ddc50
namespace f4m_1402ddc50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402ddc50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402ddc50

// @f4 0x1402ddc90
namespace f4m_1402ddc90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402ddc90(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402ddc90

// @f4 0x1402ddd70
namespace f4m_1402ddd70 {
// One entry of the hash map: key, value, chain link.
struct Entry1402ddd70 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1402ddd70* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1402ddd70 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1402ddd70* sentinel;   // 10 (end of chain)

    Entry1402ddd70* FUN_1402ddd70(Entry1402ddd70* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1402ddd70* ScatterTable1402ddd70::FUN_1402ddd70(Entry1402ddd70* entries, uint32_t hash, const uint32_t& key)
{
    Entry1402ddd70* result = NULL;
    if (entries != NULL)
    {
        Entry1402ddd70* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1402ddd70

// @f4 0x1402dddd0
namespace f4m_1402dddd0 {
// Computes the CRC32 of a 32-bit key (BSCRC32<uint32_t>).
void FUN_141b107a0(uint32_t& result, uint32_t key, uint32_t seed);

// One bucket of a BSTScatterTable<uint32_t, void*>.
struct ScatterTableEntry
{
    uint32_t key;              // 00
    void* value;               // 08
    ScatterTableEntry* next;   // 10
};

// A BSTScatterTable keyed by uint32_t with pointer values.
struct PointerScatterTable
{
    bool GetValue(const uint32_t& key, void*& value);

    uint32_t pad00;            // 00
    uint32_t capacity;         // 04
    uint32_t free;             // 08
    uint32_t good;             // 0C
    ScatterTableEntry* sentinel; // 10
    void* allocator;           // 18
    ScatterTableEntry* entries;  // 20
};

// src: reasoned name (BSTScatterTable lookup: CRC32 of the key, bucket walk to the end-of-chain sentinel,
// copies the value out when found).
bool PointerScatterTable::GetValue(const uint32_t& key, void*& value)
{
    uint32_t hash;
    FUN_141b107a0(hash, key, 0);
    ScatterTableEntry* found = 0;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result) {
        value = found->value;
    }
    return result;
}
}   // namespace f4m_1402dddd0

// @f4 0x1402dde60
namespace f4m_1402dde60 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundKeywordMapping factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundKeywordMappingFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x94);
}
}   // namespace f4m_1402dde60

// @f4 0x1402dde70
namespace f4m_1402dde70 {
struct Holder
{
    void* unk00;
    void* unk08;
};

void* FUN_1402dde70(Holder* self)
{
    return self->unk08;
}
}   // namespace f4m_1402dde70

// @f4 0x1402dde80
namespace f4m_1402dde80 {
// BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>: one slot of the hash table.
struct UintBGSSoundDescriptorFormEntry {
    uint32_t key;
    void* value;
    UintBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSSoundDescriptorForm*: the counts of a hash table.
struct UintBGSSoundDescriptorFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSSoundDescriptorFormEntry* FUN_1402dde80(UintBGSSoundDescriptorFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSSoundDescriptorFormEntry* UintBGSSoundDescriptorFormEntryKernel::FUN_1402dde80(UintBGSSoundDescriptorFormEntry* entries)
{
    UintBGSSoundDescriptorFormEntry* entry = nullptr;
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
}   // namespace f4m_1402dde80

// @f4 0x1402ddee0
namespace f4m_1402ddee0 {
struct HashEntry_1402ddee0
{
    uint64_t value;     // 00
    HashEntry_1402ddee0* next;    // 08
};

struct HashTable_1402ddee0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1402ddee0* FUN_1402ddee0(HashTable_1402ddee0* table, HashEntry_1402ddee0* entries)
{
    HashEntry_1402ddee0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1402ddee0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1402ddee0

// @f4 0x1402ddf30
namespace f4m_1402ddf30 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundKeywordMapping factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundKeywordMappingFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1402ddf30

// @f4 0x1402ddf40
namespace f4m_1402ddf40 {
// ConcreteObjectFormFactory virtual slot 4: returns a stored pointer. // src: RTTI (owner in pack.json)

void* FUN_1402ddf40(void* self)
{
    return *(void**)((char*)self + 8);
}
}   // namespace f4m_1402ddf40

// @f4 0x1402ddf50
namespace f4m_1402ddf50 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSSoundKeywordMapping factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1402ddf50(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(115);
}
}   // namespace f4m_1402ddf50

// @f4 0x1402ddf60
namespace f4m_1402ddf60 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1402ddf60(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1402ddf60

// @f4 0x1402ddf80
namespace f4m_1402ddf80 {
// FUN_1402ddf80: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1402ddf80 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1402ddf80(const Entry_1402ddf80* a_it, const Entry_1402ddf80* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1402ddf80* FUN_1402ddf80(Entry_1402ddf80* a_begin, Entry_1402ddf80* a_end)
{
    while (IsEmpty_1402ddf80(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1402ddf80

// @f4 0x1402ddfa0
namespace f4m_1402ddfa0 {
extern "C" uint64_t FUN_1402ddfa0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402ddfa0

// @f4 0x1402ddfc0
namespace f4m_1402ddfc0 {
extern "C" uint64_t FUN_1402ddfc0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402ddfc0

// @f4 0x1402ddfe0
namespace f4m_1402ddfe0 {
extern "C" uint64_t FUN_1402ddfe0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1402ddfe0
