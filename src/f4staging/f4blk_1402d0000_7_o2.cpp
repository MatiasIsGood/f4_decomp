// src/f4staging/f4blk_1402d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1402d7580
namespace f4m_1402d7580 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t FUN_1402d7580(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_1402d7580

// @f4 0x1402d7650
namespace f4m_1402d7650 {
// src: PDB 1.10.155 - BGSMaterialSwap::Entry held in a scatter-table slot.
struct MaterialSwapKey {
	unsigned char data[8];  // 00
};

struct MaterialSwapValue {
	unsigned char data[0x10];  // 00
};

struct MaterialSwapEntry {
	MaterialSwapKey key;       // 00
	MaterialSwapValue value;   // 08
	MaterialSwapEntry* pNext;  // 18
};

struct MaterialSwapTable {
	unsigned char gap00[4];    // 00
	unsigned int uiSize;       // 04
	unsigned char gap08[0x18]; // 08
	MaterialSwapEntry* pTable; // 20
};

struct ScatterIterator {
	MaterialSwapEntry* entry;  // 00
	MaterialSwapEntry* stop;   // 08

	ScatterIterator() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(MaterialSwapEntry* current, MaterialSwapEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterIterator tableBegin(MaterialSwapTable* table)
{
	MaterialSwapEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterIterator tableEnd(MaterialSwapTable* table)
{
	MaterialSwapEntry* entries = table->pTable;
	ScatterIterator it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

// src: PDB 1.10.155 - lambda_8b297e853be91dc3c22f6b8186142a5b::operator()
extern "C" int FUN_1402d6f00(MaterialSwapKey* functor, MaterialSwapKey* key, MaterialSwapValue* value);

// src: PDB 1.10.155 - BSTScatterTableBase::ForEachImpl<lambda_8b297e>
void FUN_1402d7650(MaterialSwapTable* table, MaterialSwapKey* functor)
{
	ScatterIterator current = tableBegin(table);
	ScatterIterator last = tableEnd(table);
	int result = 1;
	for (;;) {
		if (current.entry == last.entry)
			break;
		if (result != 1)
			break;
		result = FUN_1402d6f00(functor, &current.entry->key, &current.entry->value);
		do {
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_1402d7650

// @f4 0x1402d76f0
namespace f4m_1402d76f0 {
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const void* data;
};

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemappingIndex;
    };
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    ScatterEntry;
typedef BSTScatterTableTraits<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage,
                             BSTScatterTableDefaultHashPolicy<BSFixedString>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x1402d76f0
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const BSFixedString& aKey, BGSMaterialSwap::Entry& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace f4m_1402d76f0

// @f4 0x1402d7780
namespace f4m_1402d7780 {
struct MapEntry_1402df260;

struct String_1402d7780;
struct Object2_1402d7780;

typedef void (*Callback_1402d7780)(Object2_1402d7780* entry, String_1402d7780* value);
void FUN_141b41e60(MapEntry_1402df260*);
void FUN_141b0f450(void*,int*);
void FUN_141b0f2e0(void*,void*,bool);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct String_1402d7780 {
    uint64_t unk00;               
};

struct Object2_1402d7780 {
    String_1402d7780 stringA;     
    String_1402d7780 stringB;     
    uint64_t unk10;               
    uint64_t next;                
};

struct Table_1402d7780 {
    uint32_t unk00;               
    uint32_t count;               
    uint32_t unk08;               
    uint32_t unk0c;               
    uint64_t unk10;               
    uint64_t unk18;               
    Object2_1402d7780* entries;     
};

int FUN_1402d7780(Table_1402d7780* table, Callback_1402d7780 callback, bool freeAll)
{
    Object2_1402d7780* entry = table->entries;
    if (entry != 0) {
        uint32_t remaining = table->count;
        while (remaining--) {
            if (entry->next != 0) {
                callback(entry, &entry->stringB);
                entry->next = 0;
                FUN_141b41e60((MapEntry_1402df260*)&entry->stringB);
                FUN_141b41e60((MapEntry_1402df260*)&entry->stringA);
            }
            ++entry;
        }
        if (freeAll) {
            Object2_1402d7780* released = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0((void*)&DAT_1438cc980, released, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
    return table->count;
}
}   // namespace f4m_1402d7780

// @f4 0x1402d7870
namespace f4m_1402d7870 {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870

class BGSMaterialSwap;

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray_1402d7870 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator_1402d7870
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor_1402d7870
{
    uint8_t unk00;
};

uint32_t FUN_1402d7870(MaterialSwapArray_1402d7870& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor_1402d7870& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator_1402d7870 it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace f4m_1402d7870

// @f4 0x1402d7950
namespace f4m_1402d7950 {
extern "C" {
void* __fastcall FUN_141b41d70(void* dst, const void* src);
void* __fastcall FUN_141b41ed0(void* dst, const void* src);
void* __fastcall FUN_1402d8790(void* table, void* entries);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall FUN_1402d84b0(void* dst, void* next, const void* key, const void* val);
}

struct FixedStr_1402d7950 {
    const char* data;
    __forceinline FixedStr_1402d7950(const FixedStr_1402d7950& o) { FUN_141b41d70(this, &o); }
    __forceinline FixedStr_1402d7950& operator=(const FixedStr_1402d7950& o) { FUN_141b41ed0(this, &o); return *this; }
};

struct ValEntry_1402d7950 {
    FixedStr_1402d7950 name;
    uint32_t f08;
    __forceinline ValEntry_1402d7950(const ValEntry_1402d7950& o) : name(o.name), f08(o.f08) {}
    __forceinline ValEntry_1402d7950& operator=(const ValEntry_1402d7950& o) {
        name = o.name;
        f08 = o.f08;
        return *this;
    }
};

struct ScatterEntry_1402d7950 {
    FixedStr_1402d7950 key;
    ValEntry_1402d7950 val;
    ScatterEntry_1402d7950* next;
    __forceinline ScatterEntry_1402d7950(const FixedStr_1402d7950& k, const ValEntry_1402d7950& v, ScatterEntry_1402d7950* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable_1402d7950 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1402d7950* sentinel;

    // Inserts or updates a fixed-string key/value entry in the scatter table.
    // src: PC_PDB_2019 0x1402d7950
    bool SetAt(ScatterEntry_1402d7950* entries, uint32_t hash, const FixedStr_1402d7950& key, const ValEntry_1402d7950& val);
};

bool ScatterTable_1402d7950::SetAt(ScatterEntry_1402d7950* entries, uint32_t hash, const FixedStr_1402d7950& key, const ValEntry_1402d7950& val) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402d7950* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_1402d7950(key, val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402d7950* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                cur->val = val;
                result = true;
            } else {
                ScatterEntry_1402d7950* spare = reinterpret_cast<ScatterEntry_1402d7950*>(FUN_1402d8790(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry_1402d7950* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FUN_1402d84b0(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry_1402d7950* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_1402d7950), slot, sizeof(ScatterEntry_1402d7950));
                        prev->next = spare;
                        FUN_1402d84b0(slot, sentinel, &key, &val);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402d7950

// @f4 0x1402d7ac0
namespace f4m_1402d7ac0 {
struct InternedName
{
    const char* text;
};

struct NameMapValue
{
    InternedName name;
    uint32_t flags;
};

struct NameMapEntry
{
    InternedName key;
    NameMapValue value;
    NameMapEntry* next;
};

struct NameMap
{
    uint32_t growthLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    NameMapEntry* chainEnd;
    void* allocator;
    NameMapEntry* entries;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
bool FUN_1402d7950(NameMap* map, NameMapEntry* entries, uint32_t hash, const InternedName& key, const NameMapValue& value, bool* inserted);
void FUN_1402d8930(NameMap* map);

inline uint32_t HashName(const InternedName& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key.text, 0);
    return hash;
}

void FUN_1402d7ac0(NameMap* map, const InternedName& key, const NameMapValue& value, bool* inserted)
{
    const uint32_t hash = HashName(key);
    if (!FUN_1402d7950(map, map->entries, hash, key, value, inserted))
    {
        do
        {
            FUN_1402d8930(map);
        } while (!FUN_1402d7950(map, map->entries, hash, key, value, inserted));
    }
}
}   // namespace f4m_1402d7ac0

// @f4 0x1402d7b60
namespace f4m_1402d7b60 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402d7b60 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402d7b60* FUN_1402d7b60();
};

extern void FUN_141b10d00(void*);

Cls1402d7b60* Cls1402d7b60::FUN_1402d7b60()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402d7b60

// @f4 0x1402d7b90
namespace f4m_1402d7b90 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402d7b90 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402d7b90* FUN_1402d7b90();
};

extern void FUN_141b10d00(void*);

Cls1402d7b90* Cls1402d7b90::FUN_1402d7b90()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402d7b90

// @f4 0x1402d7cc0
namespace f4m_1402d7cc0 {
// A one-pointer string value whose copy constructor is out of line.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    void* data;
};

// A string paired with a 32-bit value.  src: reasoned name
struct CountedString {
    BSFixedString text;  // +0x00
    uint32_t value;      // +0x08
};

// A destination record: a name, a counted string and the owning path.  src: reasoned name
struct Destination {
    BSFixedString name;   // +0x00
    CountedString tail;   // +0x08
    void* owner;          // +0x18

    Destination(void* owner, const BSFixedString& name, const CountedString& source);
};

// Builds a destination from the owning path, a name and a counted string.  src: reasoned name
Destination::Destination(void* owner, const BSFixedString& name, const CountedString& source)
    : name(name), tail(source), owner(owner)
{
}
}   // namespace f4m_1402d7cc0

// @f4 0x1402d7d50
namespace f4m_1402d7d50 {
class TESForm;
class BGSMaterialSwap;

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
ConcreteFormFactory<BGSMaterialSwap, 145>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(145, this);
}
}   // namespace f4m_1402d7d50

// @f4 0x1402d7dd0
namespace f4m_1402d7dd0 {
void FUN_141b41d70(void*, void*);

void* FUN_1402d7dd0(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1402d7dd0

// @f4 0x1402d7e00
namespace f4m_1402d7e00 {
struct Object
{
	char pad00[0x8];
	unsigned int u8;
};
void FUN_141b41ca0(Object* apThis);

Object* FUN_1402d7e00(Object* apThis)
{
	FUN_141b41ca0(apThis);
	apThis->u8 = 0x7f7fffff;
	return apThis;
}
}   // namespace f4m_1402d7e00

// @f4 0x1402d7e20
namespace f4m_1402d7e20 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<char*, BSScrapArrayAllocator>
struct CharPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1402d7e20();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CharPtrArrayScrap::FUN_1402d7e20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1402d7e20

// @f4 0x1402d7e50
namespace f4m_1402d7e50 {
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

    void FUN_1402d7e50();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1402d7e50()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1402d7e50

// @f4 0x1402d7ef0
namespace f4m_1402d7ef0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_1402d7ef0(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_1402d7ef0

// @f4 0x1402d7f10
namespace f4m_1402d7f10 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void FUN_141b41e60(Object* obj);

void FUN_1402d7f10(Object* obj)
{
    obj->field18 = 0;
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_1402d7f10

// @f4 0x1402d7f60
namespace f4m_1402d7f60 {
class TESForm;
class BGSMaterialSwap;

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
ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory()
{
    FUN_140151c30(145);
    FUN_140151af0(this);
}
}   // namespace f4m_1402d7f60

// @f4 0x1402d7ff0
namespace f4m_1402d7ff0 {
void FUN_141b41ed0(void*, void*);

void* FUN_1402d7ff0(void* apArg1, void* apArg2)
{
    FUN_141b41ed0(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1402d7ff0
