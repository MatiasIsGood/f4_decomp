// src/f4staging/f4blk_140330000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"

// @f4 0x140330020
namespace f4m_140330020 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140330020 {
    void* data;
};

struct Result_140330020 {
    BSFixedString_140330020 str;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" Result_140330020* FUN_140330020(Result_140330020* self, const void* other, const uint32_t* src)
{
    FUN_141b41d70(&self->str, other);
    self->unk08 = src[0];
    self->unk0c = src[1];
    self->unk10 = src[2];
    return self;
}
}   // namespace f4m_140330020

// @f4 0x140330060
namespace f4m_140330060 {
// src: reasoned
struct FixedName {
    const char* text;
};

// src: reasoned
extern FixedName* FUN_141b41d70(FixedName* self, const char* text);

// src: reasoned
struct NamedPointEntry {
    FixedName name;
    NiPoint3 position;
    void* owner;
};

// src: reasoned
NamedPointEntry* FUN_140330060(NamedPointEntry* self,
                               void* owner,
                               const char* nameText,
                               const NiPoint3* position) {
    FUN_141b41d70(&self->name, nameText);
    self->position = *position;
    self->owner = owner;
    return self;
}
}   // namespace f4m_140330060

// @f4 0x1403300e0
namespace f4m_1403300e0 {
class TESForm;
class TESObjectARMA;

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
ConcreteFormFactory<TESObjectARMA, 105>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(105, this);
}
}   // namespace f4m_1403300e0

// @f4 0x1403301b0
namespace f4m_1403301b0 {
struct TESRace;  // TESRace
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1403301b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESRacePtrArray::FUN_1403301b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1403301b0

// @f4 0x1403301f0
namespace f4m_1403301f0 {
class TESForm;
class TESObjectARMA;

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
ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory()
{
    FUN_140151c30(105);
    FUN_140151af0(this);
}
}   // namespace f4m_1403301f0

// @f4 0x140330290
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140330290 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectARMA;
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

ConcreteFormFactory<TESObjectARMA, 105>* FUN_140330290(ConcreteFormFactory<TESObjectARMA, 105>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140330290
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140330300
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140330300 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectARMA;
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

ConcreteFormFactory<TESObjectARMA, 105>* FUN_140330300(ConcreteFormFactory<TESObjectARMA, 105>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMA, 105>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140330300
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140330370
namespace f4m_140330370 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14032df20(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140330370(void* object, uint32_t flags)
{
    FUN_14032df20(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140330370

// @f4 0x1403303d0
namespace f4m_1403303d0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1403303d0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1403303d0

// @f4 0x140330430
namespace f4m_140330430 {
struct TESRace;  // TESRace

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRacePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESRace*));
}
}   // namespace f4m_140330430

// @f4 0x140330470
namespace f4m_140330470 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140330470(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace f4m_140330470

// @f4 0x1403304c0
namespace f4m_1403304c0 {
struct TESRace;  // TESRace

// BSTArray<TESRace*, BSTArrayHeapAllocator>
struct TESRacePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRacePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403304c0

// @f4 0x140330540
namespace f4m_140330540 {
class MemoryManager;
class TESObjectARMA;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectARMA* FUN_14032de20(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectARMA, static_cast<ENUM_FORM_ID>(105)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectARMA* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectARMA* ConcreteFormFactory<TESObjectARMA, static_cast<ENUM_FORM_ID>(105)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x228;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14032de20(storage);
    }
    return nullptr;
}
}   // namespace f4m_140330540

// @f4 0x1403305a0
namespace f4m_1403305a0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectARMA factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectARMAFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x69);
}
}   // namespace f4m_1403305a0

// @f4 0x1403305b0
namespace f4m_1403305b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403305b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403305b0

// @f4 0x1403305c0
namespace f4m_1403305c0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_1403305c0(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_1403305c0

// @f4 0x140330610
namespace f4m_140330610 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectARMA factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectARMAFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140330610

// @f4 0x140330620
namespace f4m_140330620 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140330620(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140330620

// @f4 0x140330630
namespace f4m_140330630 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectARMA factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_140330630(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(57);
}
}   // namespace f4m_140330630

// @f4 0x140330640
namespace f4m_140330640 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_140330640(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140330640

// @f4 0x140330660
namespace f4m_140330660 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140330660(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140330660

// @f4 0x140330670
namespace f4m_140330670 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void FUN_140330670(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_140330670

// @f4 0x140330690
namespace f4m_140330690 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_140330690(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140330690

// @f4 0x1403306e0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403306e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140330860(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1403306e0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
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
                FUN_140330860(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403306e0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403307f0
namespace f4m_1403307f0 {
void FUN_1403307f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1403307f0

// @f4 0x140330860
namespace f4m_140330860 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_140330860(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140330860

// @f4 0x140330a00
namespace f4m_140330a00 {
struct HashMap_140330a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14032fd40(HashMap_140330a00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1403306e0(HashMap_140330a00* map);

void FUN_140330a00(HashMap_140330a00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14032fd40(map, map->entries, keyHash, key, value, &result))
        FUN_1403306e0(map);
}
}   // namespace f4m_140330a00

// @f4 0x140330b60
namespace f4m_140330b60 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140330b60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140330b60

// @f4 0x140330bb0
namespace f4m_140330bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140330bb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140330bb0

// @f4 0x140330c20
namespace f4m_140330c20 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140330c20(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140330c20

// @f4 0x140330c80
namespace f4m_140330c80 {
// FUN_140330c80: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140330c80;

class Checker_140330c80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140330c80* a_item);  // 20
};

struct Callback_140330c80 {
    bool*              result;   // 00
    Checker_140330c80* checker;  // 08

    uint32_t FUN_140330c80(void* a_key, Item_140330c80* a_item);
};

uint32_t Callback_140330c80::FUN_140330c80(void* a_key, Item_140330c80* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140330c80

// @f4 0x140330cc0
namespace f4m_140330cc0 {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18;
};
}}

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28;
    BGSMod::Template::Items objectTemplate;   // 0x30
    uint64_t unk50, unk58, unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESRaceForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// The first part of the class: up to the components this function returns.
class TESObjectARMO :
    public TESBoundObject,
    public TESFullName,
    public TESRaceForm,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public TESBipedModelForm,
    public BGSEquipType,
    public BGSBipedObjectForm,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    uint64_t unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288;
    uint64_t unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0;
    AttachParentArray attachParents;   // 0x2c8
};

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041,   // the attach parent points
    COMPONENT_ID_OBJT = 0x544a424f,   // the object template
    COMPONENT_ID_CINR = 0x524e4943,   // the instance naming rules
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a piece of armor, or null.
BaseFormComponent* GetComponentsARMO(TESForm* form, unsigned int componentID)
{
    TESObjectARMO* const item = static_cast<TESObjectARMO*>(form);
    if (componentID == COMPONENT_ID_APPA)
        return &item->attachParents;
    if (componentID == COMPONENT_ID_OBJT)
        return &item->objectTemplate;
    if (componentID == COMPONENT_ID_CINR)
        return static_cast<BGSInstanceNamingRulesForm*>(item);
    if (componentID == COMPONENT_ID_CKWD)
        return static_cast<BGSKeywordForm*>(item);
    return 0;
}
}   // namespace f4m_140330cc0

// @f4 0x140330d60
namespace f4m_140330d60 {
extern uint64_t (*DAT_142c7b7b0)();
class DispatchInterface140330d60_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140330d60_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140330d60_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140155450(uint64_t);
uint64_t FUN_140324160(uint64_t);

extern unsigned char DAT_142c7b788[];

uint64_t FUN_140330d60(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7b788);
    DAT_142c7b7b0();
    reinterpret_cast<DispatchInterface140330d60_1f*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface140330d60_28*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface140330d60_31*>(arg1)->Invoke();
    FUN_140155450(arg1 + 0x30);
    FUN_140155450(arg1 + 0x38);
    return FUN_140324160(arg1);
}
}   // namespace f4m_140330d60

// @f4 0x140330dc0
namespace f4m_140330dc0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_140330dc0;
struct Object2_140330dc0;
struct Object3_140330dc0;
struct Object4_140330dc0;
struct Object5_140330dc0;
struct Object6_140330dc0;
struct Object7_140330dc0;
struct Object8_140330dc0;
struct Object9_140330dc0;
struct Object10_140330dc0;

struct Object_140330dc0
{
    uint8_t pad0[0x10];
    Object5_140330dc0* m10; // +0x10
    Object8_140330dc0* m18; // +0x18
    void* m20; // +0x20
    Object3_140330dc0* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    unsigned short m54; // +0x54
    unsigned short m56; // +0x56
};

struct Object2_140330dc0
{
    uint8_t pad0[0x10];
    Object7_140330dc0* m10; // +0x10
    Object9_140330dc0* m18; // +0x18
    Object10_140330dc0* m20; // +0x20
    Object4_140330dc0* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    unsigned short m54; // +0x54
    unsigned short m56; // +0x56
};

struct Object3_140330dc0
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4_140330dc0
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

struct Object5_140330dc0
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
};

struct Object6_140330dc0
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object7_140330dc0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object8_140330dc0
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
};

struct Object9_140330dc0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object10_140330dc0
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140138df0(Object6_140330dc0*);
void* FUN_140140f00(Object6_140330dc0*);
void* FUN_1401553b0(void*, void*);
void* FUN_140155450(void*, void*);
void* FUN_140333e50(void*, void*);
void* FUN_140333fe0(void*, void*);
Object6_140330dc0* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10d00(void*);
void* FUN_141b10fc0(void*);
void* FUN_141b10fd0(Object6_140330dc0*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

// TESObjectARMO::InstanceData::operator= in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): TESObjectARMO::InstanceData::operator=)
void* FUN_140330dc0(Object2_140330dc0* apArg1, Object_140330dc0* apArg2)
{
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m4c = apArg2->m4c;
    apArg1->m54 = apArg2->m54;
    apArg1->m56 = apArg2->m56;
    apArg1->m50 = apArg2->m50;
    if (apArg2->m28 != 0 && apArg2->m28->m18 != 0)
    {
        if (apArg1->m28 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Object6_140330dc0* result2 = (Object6_140330dc0*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0));
            void* value4;
            if (result2 != 0)
            {
                void* result3 = FUN_140140f00(result2);
                value4 = result3;
            }
            else
            {
                value4 = 0;
            }
            apArg1->m28 = (Object4_140330dc0*)value4;
        }
        apArg1->m28->vf6(apArg2->m28);
    }
    else
    {
        if (apArg1->m28 != 0)
        {
            apArg1->m28->vf0(1);
        }
        apArg1->m28 = 0;
    }
    if (apArg2->m10 != 0 && apArg2->m10->m10 > 0)
    {
        if (apArg1->m10 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Object6_140330dc0* result7 = (Object6_140330dc0*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x18, 0, 0));
            Object6_140330dc0* value12;
            if (result7 != 0)
            {
                FUN_141b10fd0(result7);
                FUN_141b10d00(&result7->m10);
                value12 = result7;
            }
            else
            {
                value12 = 0;
            }
            apArg1->m10 = (Object7_140330dc0*)value12;
        }
        FUN_140333fe0(apArg2->m10, apArg1->m10);
    }
    else
    {
        void* value21 = apArg1->m10;
        if (apArg1->m10 != 0)
        {
            Object7_140330dc0* value16 = apArg1->m10;
            if (apArg1->m10->m0 != 0)
            {
                Object7_140330dc0* value14 = apArg1->m10;
                FUN_141b111f0(apArg1->m10);
                value14->m10 = 0;
                value16 = value14;
            }
            FUN_141b10fc0(&value16->m10);
            FUN_141b11250(value16);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value16, 0);
            value21 = value16;
        }
        apArg1->m10 = 0;
    }
    if (apArg2->m18 != 0 && apArg2->m18->m10 > 0)
    {
        if (apArg1->m18 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Object6_140330dc0* result17 = (Object6_140330dc0*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x18, 0, 0));
            Object6_140330dc0* value27;
            if (result17 != 0)
            {
                FUN_141b10fd0(result17);
                FUN_141b10d00(&result17->m10);
                value27 = result17;
            }
            else
            {
                value27 = 0;
            }
            apArg1->m18 = (Object9_140330dc0*)value27;
        }
        FUN_140333e50(apArg2->m18, apArg1->m18);
    }
    else
    {
        void* value36 = apArg1->m18;
        if (apArg1->m18 != 0)
        {
            Object9_140330dc0* value31 = apArg1->m18;
            if (apArg1->m18->m0 != 0)
            {
                Object9_140330dc0* value29 = apArg1->m18;
                FUN_141b111f0(apArg1->m18);
                value29->m10 = 0;
                value31 = value29;
            }
            FUN_141b10fc0(&value31->m10);
            FUN_141b11250(value31);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value31, 0);
            value36 = value31;
        }
        apArg1->m18 = 0;
    }
    if (apArg2->m20 != 0)
    {
        void* value41 = 0;
        if (apArg1->m20 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Object6_140330dc0* result27 = (Object6_140330dc0*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x18, 0, 0));
            void* value40 = 0;
            if (result27 != 0)
            {
                void* result28 = FUN_140138df0(result27);
                value40 = result28;
            }
            apArg1->m20 = (Object10_140330dc0*)value40;
            value41 = value40;
        }
        apArg1->m20->vf6(apArg2->m20);
    }
    else
    {
        if (apArg1->m20 != 0)
        {
            apArg1->m20->vf0(1);
        }
        apArg1->m20 = 0;
    }
    if (apArg2->m30 != 0)
    {
        FUN_1401553b0(&apArg1->m30, apArg2->m30);
    }
    else
    {
        FUN_140155450(&apArg1->m30, apArg2->m30);
    }
    if (apArg2->m38 != 0)
    {
        FUN_1401553b0(&apArg1->m38, apArg2->m38);
        return apArg1;
    }
    FUN_140155450(&apArg1->m38, apArg2->m38);
    return apArg1;
}
}   // namespace f4m_140330dc0
