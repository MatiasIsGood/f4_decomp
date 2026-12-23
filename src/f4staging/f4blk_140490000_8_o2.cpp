// src/f4staging/f4blk_140490000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x1404980d0
namespace f4m_1404980d0 {
// src: PC_PDB_2019 0x1404980d0

struct Actor {
    unsigned short GetLevel() const;
};

struct ZoneData {
    Setting* pMinimumLevel;
    Setting* pMaximumLevel;
};

struct TESWorldSpace {
    char pad00[0x2BC];
    char LvlDataCellStartX;
    char LvlDataCellStartY;
    unsigned char LvlDataCellWidthX;
    unsigned char LvlDataCellWidthY;
    unsigned char* pLvlDataCellA;

    unsigned int GetDefaultLevelForCell(int aX, int aY) const;
};


extern "C" Actor* DAT_145aa4388;
extern "C" ZoneData DAT_1436eb150[8];
extern "C" Setting* DAT_1436eb1d0;
extern "C" float DAT_1436d2e28;

unsigned int TESWorldSpace::GetDefaultLevelForCell(int aX, int aY) const
{
    const unsigned int unlimitedLevel = 0xFFFFFFFFu;
    unsigned int result;
    if (pLvlDataCellA)
    {
        const int x = aX - LvlDataCellStartX;
        const int y = LvlDataCellStartY - aY;
        if (x < (int)LvlDataCellWidthX && y < (int)LvlDataCellWidthY)
        {
            const unsigned int zone = pLvlDataCellA[y * LvlDataCellWidthX + x];
            if (zone)
            {
                Actor* const pActor = DAT_145aa4388;
                unsigned int playerLevel;
                if (zone < 9)
                {
                    const ZoneData& data = DAT_1436eb150[zone - 1];
                    playerLevel = pActor->GetLevel();
                    const unsigned int maximumLevel = data.pMaximumLevel->uValue.u;
                    result = data.pMinimumLevel->uValue.u;
                    if (playerLevel > maximumLevel)
                        return maximumLevel;
                }
                else
                {
                    playerLevel = pActor->GetLevel();
                    result = DAT_1436eb1d0->uValue.u;
                    if (playerLevel > unlimitedLevel)
                        return unlimitedLevel;
                }
                if (playerLevel >= result)
                    return playerLevel;
                goto done;
            }
        }
    }
    {
        const float scale = DAT_1436d2e28;
        const unsigned short level = DAT_145aa4388->GetLevel();
        const float scaled = (float)level * scale;
        const unsigned int scaledLevel = (unsigned int)(__int64)scaled;
        result = scaledLevel > 1u ? scaledLevel : 1u;
    }
done:
    return result;
}
}   // namespace f4m_1404980d0

// @f4 0x1404981f0
namespace f4m_1404981f0 {
// src: PC_PDB_2019 0x1404981f0
// Looks up OFFSET_DATA for the root TESFile in this world's offset-data map.

class TESFile {
public:
	TESFile* GetThreadSafeParent();
};

// Q5: private types the shared headers lack; NiTMap shape from the inlined lookup.
template <typename T_Key, typename T_Data>
class NiTMap {
public:
	struct Item {
		Item* m_pkNext;
		T_Key m_key;
		T_Data m_data;
	};

	virtual ~NiTMap() {}
	virtual unsigned int KeyToHashIndex(T_Key key) const { return 0; }
	virtual bool IsKeysEqual(T_Key k0, T_Key k1) const { return k0 == k1; }

	bool GetAt(T_Key key, T_Data& data) {
		Item* item = m_ppkHashTable[KeyToHashIndex(key)];
		while (item) {
			if (IsKeysEqual(key, item->m_key)) {
				data = item->m_data;
				return true;
			}
			item = item->m_pkNext;
		}
		return false;
	}

private:
	unsigned int m_uiHashSize;
	Item** m_ppkHashTable;
};

class TESWorldSpace {
public:
	struct OFFSET_DATA {
		uint8_t _opaque[1];
	};

protected:
	OFFSET_DATA* GetOffsetData(TESFile* apFile);

private:
	uint8_t _pad0[0x1e8];
	NiTMap<TESFile*, OFFSET_DATA*> OffsetDataMap;
};

TESWorldSpace::OFFSET_DATA* TESWorldSpace::GetOffsetData(TESFile* apFile)
{
	TESFile* current = apFile;
	while (current && current->GetThreadSafeParent()) {
		current = current->GetThreadSafeParent();
	}
	OFFSET_DATA* result = nullptr;
	if (!OffsetDataMap.GetAt(current, result)) {
		result = nullptr;
	}
	return result;
}
}   // namespace f4m_1404981f0

// @f4 0x1404985d0
namespace f4m_1404985d0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_1400aa8e0(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1404985d0(uint64_t argument1,uint64_t argument2,uint64_t *argument3)

{
  int64_t value1;
  int64_t value2;
  
  if (argument3 != (uint64_t *)0x0) {
    value1 = argument3[1];
    while (value1 != 0) {
      value1 = *(int64_t *)(argument3[1] + 8);
      *(uint64_t *)(argument3[1] + 8) = 0;
      value2 = argument3[1];
      if (value2 != 0) {
        FUN_1400aa8e0((uint64_t)(value2));
        if (DAT_1438cce00 != 2) {
          FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
      }
      argument3[1] = value1;
    }
    *argument3 = 0;
    FUN_1400aa8e0((uint64_t)(argument3));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(argument3),(uint64_t)(0));
  }
  return 1;
}
}   // namespace f4m_1404985d0

// @f4 0x1404986f0
namespace f4m_1404986f0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404986f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404986f0

// @f4 0x140498770
namespace f4m_140498770 {
extern void* DAT_1458d08a8;

void FUN_1400f2bb0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140498770(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2bb0(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140498770

// @f4 0x1404987f0
namespace f4m_1404987f0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404987f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404987f0

// @f4 0x140498880
namespace f4m_140498880 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140498880(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140498880

// @f4 0x1404988a0
namespace f4m_1404988a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404988a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404988a0

// @f4 0x140498930
namespace f4m_140498930 {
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

extern Dispatcher* DAT_1458d08a8;

void FUN_1400ee8d0(DispatchSink* sink, Record* record);

bool FUN_140498930(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee8d0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140498930

// @f4 0x140498980
namespace f4m_140498980 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140498980(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140498980

// @f4 0x140498a20
namespace f4m_140498a20 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140498a20(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140498a20

// @f4 0x140498a70
namespace f4m_140498a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140498a70(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140498a70

// @f4 0x140498ba0
namespace f4m_140498ba0 {
struct ScatterTableEntry140498ba0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140498ba0* next;
};

struct ScatterTable140498ba0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140498ba0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140498ba0(ScatterTable140498ba0* table, ScatterTableEntry140498ba0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140498ba0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140498ba0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140498ba0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140498ba0

// @f4 0x140498c70
namespace f4m_140498c70 {
struct ScatterTableEntry140498c70
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140498c70* next;
};

struct ScatterTable140498c70
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140498c70* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140498c70(ScatterTable140498c70* table, ScatterTableEntry140498c70* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140498c70* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140498c70* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140498c70* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140498c70

// @f4 0x140498d40
namespace f4m_140498d40 {
struct Table_140498d40
{
    char pad00[0x20];
    void* entries;              // 0x20
};

struct Owner_140498d40
{
    char pad00[8];
    Table_140498d40 table;      // 0x08

    void FUN_140498d40(const uint32_t* key, void** out);
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_140498da0(Table_140498d40* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

void Owner_140498d40::FUN_140498d40(const uint32_t* key, void** out)
{
    Table_140498d40* t = &table;
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    FUN_140498da0(t, t->entries, hash, key, out);
}
}   // namespace f4m_140498d40

// @f4 0x140498da0
namespace f4m_140498da0 {
struct RmEntry_140498da0 {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    RmEntry_140498da0* next;
};

struct MatchFunctor_140498da0 {
    uint64_t target;
};

struct RmTable_140498da0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_140498da0* sentinel;

    // Conditionally removes a 32-bit keyed entry from the scatter table if its value matches the functor target.
    // src: PC_PDB_2019 0x140498da0
    bool ConditionalRemoveAt(RmEntry_140498da0* entries, uint32_t hash, const uint32_t& key, MatchFunctor_140498da0& matchFn);
};

bool RmTable_140498da0::ConditionalRemoveAt(RmEntry_140498da0* entries, uint32_t hash, const uint32_t& key, MatchFunctor_140498da0& matchFn) {
    bool removed = false;
    if (entries) {
        RmEntry_140498da0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry_140498da0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (cur->val == matchFn.target);
                    if (removed) {
                        RmEntry_140498da0* next = cur->next;
                        if (next == sentinel) {
                            if (prev) {
                                prev->next = sentinel;
                            }
                            cur->next = 0;
                        } else {
                            cur->next = 0;
                            memcpy_s(cur, sizeof(RmEntry_140498da0), next, sizeof(RmEntry_140498da0));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140498da0

// @f4 0x140498e80
namespace f4m_140498e80 {
struct LocatorEntry;
struct LocatorValue;
struct LocatorTable
{
    uint32_t capacity;
    uint32_t size;
    LocatorEntry* firstFree;
    LocatorEntry* end;
    void* allocator;
    LocatorEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140498da0(LocatorTable* table, LocatorEntry* entries, uint32_t hash,
                   const uint32_t* key, LocatorValue* value);

bool FUN_140498e80(LocatorTable* table, const uint32_t* key, LocatorValue* value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    return FUN_140498da0(table, table->entries, hash, key, value);
}
}   // namespace f4m_140498e80

// @f4 0x140498f00
namespace f4m_140498f00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140498f00(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140498f00

// @f4 0x140498f70
namespace f4m_140498f70 {
class Visitor
{
public:
    uint32_t FUN_14049bc10(uint32_t* element);
};

class ValueArray
{
public:
    uint32_t FUN_140498f70(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140498f70(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        result = visitor->FUN_14049bc10(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140498f70

// @f4 0x140498fe0
namespace f4m_140498fe0 {
template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Value value_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;
    entry_type* pTable;

    // Name inferred from the iterator's empty-slot test.
    static bool IsEmptySlot(const entry_type* current, const entry_type* last)
    {
        return current < last && !current->pNext;
    }

    struct ConstIterator
    {
        // Iterator field and accessor names are inferred.
        const entry_type* pCurrent;
        const entry_type* pEnd;

        typename Traits::value_type GetValue() const
        {
            typename Traits::value_type value = typename Traits::value_type();
            if (pCurrent)
                value = pCurrent->Value;
            return value;
        }

        void operator++()
        {
            do {
                ++pCurrent;
            } while (IsEmptySlot(pCurrent, pEnd));
        }

        bool operator!=(const ConstIterator& other) const { return pCurrent != other.pCurrent; }
    };
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type::entry_type entry_type;
    typedef typename Traits::table_type::ConstIterator ConstIterator;

    ConstIterator begin() const
    {
        const entry_type* current = 0;
        const entry_type* last = 0;
        if (this->pTable) {
            last = this->pTable + this->uiSize;
            current = this->pTable;
            while (this->IsEmptySlot(current, last))
                ++current;
        }
        ConstIterator it = {current, last};
        return it;
    }

    ConstIterator end() const
    {
        const entry_type* last = this->pTable ? this->pTable + this->uiSize : 0;
        ConstIterator it = {last, last};
        return it;
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

struct TESFileContainer { class TESFileArray* pFiles; };
class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSLocalizedString { BSFixedString cString; };
class TESFullName : public BaseFormComponent { BGSLocalizedString cFullName; };
class TESTexture : public BaseFormComponent { BSFixedString strTextureName; };

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESObjectCELL
{
public:
    template <class F> BSContainer::ForEachResult ForEachReference(const F&);
};

class LargeRefDataUpdateFunc;
template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (pCell)
            result = pCell->ForEachReference(rFunc);
        return result;
    }
};

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
    BSTHashMap<int, TESObjectCELL*> CellMap;
    TESObjectCELL* pPersistentCell;
public:
    template <class F> BSContainer::ForEachResult ForEachCell(F& aFunc, TESObjectCELL* apStartCell);
};

// src: PC_PDB_2019 0x140498fe0
template <class F>
BSContainer::ForEachResult TESWorldSpace::ForEachCell(F& aFunc, TESObjectCELL* apStartCell)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pPersistentCell)
        result = aFunc(pPersistentCell);
    const auto last = CellMap.end();
    auto it = CellMap.begin();
    if (apStartCell) {
        while (it != last && result == BSContainer::kContinue) {
            TESObjectCELL* pCell = it.GetValue();
            ++it;
            if (apStartCell == pCell) {
                result = aFunc(pCell);
                break;
            }
        }
    }
    while (it != last && result == BSContainer::kContinue) {
        TESObjectCELL* pCell = it.GetValue();
        ++it;
        result = aFunc(pCell);
    }
    return result;
}

template BSContainer::ForEachResult TESWorldSpace::ForEachCell(ForEachReferenceFunc<LargeRefDataUpdateFunc>&, TESObjectCELL*);
}   // namespace f4m_140498fe0
