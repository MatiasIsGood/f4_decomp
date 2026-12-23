// src/f4staging/f4blk_140cd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <utility>
#include "BSTArray.h"

// @f4 0x140cdb110
namespace f4m_140cdb110 {
extern "C" void FUN_140034460(void* self, void* fn, uint8_t flag);
extern "C" void FUN_1400362b0(void);

extern "C" void FUN_140cdb110(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140034460(p + 8, reinterpret_cast<void*>(&FUN_1400362b0), flag);
    FUN_140034460(p + 0x38, reinterpret_cast<void*>(&FUN_1400362b0), flag);
}
}   // namespace f4m_140cdb110

// @f4 0x140cdb160
namespace f4m_140cdb160 {
class TESDataHandler;
extern TESDataHandler *DAT_1458cf080;
extern bool FUN_14011b060(TESDataHandler *self, unsigned aiFormID);
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern void FUN_1400363d0(void *self);
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef H HashPolicy;
  typedef A Allocator;
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
extern void *FUN_1400360a0(void *self, void *apTable);
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Key Key;
  typedef typename Traits::Value Value;
  unsigned uiSize, uiFree, uiLastFree;
  Entry *pTerminator;

  struct NoOpPreviousValueFunctor {
    void operator()(const Value &) const {}
  };
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const Value &value,
             Previous &previous) {
    if (!table)
      return false;
    Entry *bucket = table + (hash & (uiSize - 1));
    if (!bucket->next) {
      bucket->key = key;
      bucket->value = value;
      bucket->next = pTerminator;
      --uiFree;
      return true;
    }
    Entry *it = bucket;
    do {
      if (it->key == key) {
        previous(it->value);
        it->value = value;
        return true;
      }
      it = it->next;
    } while (it != pTerminator);
    Entry *free = static_cast<Entry *>(FUN_1400360a0(this, table));
    if (!free)
      return false;
    unsigned residentHash;
    FUN_141b107a0(residentHash, bucket->key, 0);
    Entry *parent = table + (residentHash & (uiSize - 1));
    if (parent == bucket) {
      free->key = key;
      free->value = value;
      free->next = bucket->next;
      bucket->next = free;
    } else {
      while (parent->next != bucket)
        parent = parent->next;
      memcpy_s(free, sizeof(Entry), bucket, sizeof(Entry));
      parent->next = free;
      bucket->key = key;
      bucket->value = value;
      bucket->next = pTerminator;
    }
    return true;
  }
  const Entry *GetAt(const Entry *table, unsigned hash, const Key &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *entry = table + (hash & (this->uiSize - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->pTerminator);
      }
    }
    return found;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            public Traits::Allocator {
  typedef typename Traits::Entry Entry;

public:
  Entry *pTable;
  bool GetAtImpl(const typename Traits::Key &key,
                 typename Traits::Value &value) const {
    unsigned raw;
    FUN_141b107a0(raw, key, 0);
    const typename Traits::Entry *found = this->GetAt(this->pTable, raw, key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
class BSTHashMap {
public:
  typedef BSTScatterTableEntry<unsigned, unsigned,
                               BSTScatterTableDefaultKVStorage>
      Entry;
  typedef BSTScatterTableTraits<unsigned, unsigned,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<unsigned>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  typedef BSTScatterTableBase<Traits> Kernel;
  void *policy;
  Kernel kernel;
  typedef Kernel::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

  bool GetAt(const unsigned &key, unsigned &value) const {
    return kernel.GetAtImpl(key, value);
  }
};
class BGSSaveLoadFormIDMap {
  BSTHashMap FormIDToIndexMap, IndexToFormIDMap;
  unsigned iCurrentIndex;

public:
  unsigned AddFormID(unsigned aiFormID);
};

// src: PC_PDB_2019 0x140cdb160
unsigned BGSSaveLoadFormIDMap::AddFormID(unsigned aiFormID) {
  if (FUN_14011b060(DAT_1458cf080, aiFormID))
    return aiFormID;
  unsigned iindex;
  if (!FormIDToIndexMap.GetAt(aiFormID, iindex)) {
    iindex = iCurrentIndex++;
    {
      BSTHashMap::NoOpPreviousValueFunctor previous;
      unsigned crc;
      FUN_141b107a0(crc, aiFormID, 0);
      unsigned hash = crc;
      BSTHashMap::Kernel *map = &FormIDToIndexMap.kernel;
      while (!map->SetAt(map->pTable, hash, aiFormID, iindex, previous))
        FUN_1400363d0(map);
    }
    {
      BSTHashMap::NoOpPreviousValueFunctor previous;
      unsigned crc;
      FUN_141b107a0(crc, iindex, 0);
      unsigned hash = crc;
      BSTHashMap::Kernel *map = &IndexToFormIDMap.kernel;
      while (!map->SetAt(map->pTable, hash, iindex, aiFormID, previous))
        FUN_1400363d0(map);
    }
  }
  return iindex;
}
}   // namespace f4m_140cdb160

// @f4 0x140cdb310
namespace f4m_140cdb310 {
struct Object;

void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	FUN_141b107a0(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x30];
	HashTable0 k30;
};

extern unsigned __int64 DAT_1458cf080;
unsigned char FUN_14011b060(unsigned __int64);

unsigned int FUN_140cdb310(Object* apThis, unsigned int auiArg1)
{
	unsigned char r0 = FUN_14011b060(DAT_1458cf080);
	if ((unsigned char)r0)
	{
	return (unsigned int)auiArg1;
	}
	unsigned int hv0;
	bool r1 = Get(apThis->k30, (unsigned int)auiArg1, hv0);
	if (r1)
	{
	return hv0;
	}
	return 0;
}
}   // namespace f4m_140cdb310

// @f4 0x140cdb3e0
namespace f4m_140cdb3e0 {
struct DataHandler;
struct SaveWriter;

extern DataHandler* DAT_1458cf080;
bool FUN_14011b060(DataHandler* handler, uint32_t formId);
void FUN_140cd9e00(SaveWriter* writer, const void* data, uint32_t bytes);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct FormIdEntry
{
    uint32_t id;
    uint32_t mappedId;
    FormIdEntry* next;
};

struct FormIdMap
{
    std::aligned_storage<0x38, 8>::type saveState;
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormIdEntry* chainEnd;
    void* allocator;
    FormIdEntry* buckets;
    uint32_t nextId;

    void FindEntry(FormIdEntry*& found, uint32_t id, uint32_t hash) const
    {
        found = 0;
        if (buckets)
        {
            FormIdEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->id == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
    }

    bool FindMappedId(uint32_t id, uint32_t& output) const
    {
        uint32_t hash;
        FUN_141b107a0(&hash, id, 0);
        FormIdEntry* found;
        FindEntry(found, id, hash);
        const bool exists = found != 0;
        if (exists)
            output = found->mappedId;
        return exists;
    }

    void FUN_140cdb3e0(SaveWriter* writer) const;
};

inline void WriteId(SaveWriter* writer, uint32_t id)
{
    FUN_140cd9e00(writer, &id, sizeof(id));
}

void FormIdMap::FUN_140cdb3e0(SaveWriter* writer) const
{
    const uint32_t count = nextId - 1;
    FUN_140cd9e00(writer, &count, sizeof(count));
    for (uint32_t id = 1; id < nextId; ++id)
    {
        uint32_t mappedId;
        if (FUN_14011b060(DAT_1458cf080, id))
            mappedId = id;
        else
        {
            if (!FindMappedId(id, mappedId))
                mappedId = 0;
        }
        WriteId(writer, mappedId);
    }
}
}   // namespace f4m_140cdb3e0

// @f4 0x140cdb4d0
namespace f4m_140cdb4d0 {
struct Stream_140cdb4d0;

struct Table_140cdb4d0;
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1400345a0(Table_140cdb4d0* table, void* entries, uint32_t hash, const uint32_t& key,
                   const uint32_t& value, void* result);
void FUN_1400363d0(Table_140cdb4d0* table);

struct Table_140cdb4d0
{
    char pad00[0x20];
    void* entries;

    void Insert(const uint32_t& key, const uint32_t& value, bool& result)
    {
        uint32_t hashValue;
        FUN_141b107a0(&hashValue, key, 0);
        uint32_t hash = hashValue;
        while (!FUN_1400345a0(this, entries, hash, key, value, &result))
            FUN_1400363d0(this);
    }
};

struct Map_140cdb4d0
{
    char pad00[8];
    Table_140cdb4d0 idToIndex;
    char pad30[8];
    Table_140cdb4d0 indexToId;
    uint32_t nextIndex;
};

extern void* DAT_145a73360;

void FUN_140cdafe0(Map_140cdb4d0* self);
void FUN_140cd9e10(Stream_140cdb4d0* stream, void* buffer, uint32_t size);
uint32_t FUN_140cde410(void* manager, uint32_t formID);
inline uint32_t ResolveID(uint32_t formID)
{
    if ((uint8_t)(formID >> 24) != 0xff)
        formID = FUN_140cde410(DAT_145a73360, formID);
    return formID;
}

void FUN_140cdb4d0(Map_140cdb4d0* self, Stream_140cdb4d0* stream)
{
    FUN_140cdafe0(self);
    uint32_t count = 0;
    FUN_140cd9e10(stream, &count, 4);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t formID = 0;
        FUN_140cd9e10(stream, &formID, 4);
        uint32_t id = ResolveID(formID);
        bool inserted;
        if (id)
            self->idToIndex.Insert(id, self->nextIndex, inserted);
        self->indexToId.Insert(self->nextIndex, id, inserted);
        ++self->nextIndex;
    }
}
}   // namespace f4m_140cdb4d0

// @f4 0x140cdb6b0
namespace f4m_140cdb6b0 {
// src: PC_PDB_2019 0x140cdb6b0

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t pad18;
    void* entries;

    void Swap(BSTScatterTableBase* other) {
        std::swap(other->capacity, capacity);
        std::swap(other->freeCount, freeCount);
        std::swap(other->freeOffset, freeOffset);
        std::swap(other->sentinel, sentinel);
        std::swap(other->entries, entries);
    }
};

struct BSTScatterTableKernel {
    uint64_t pad00;
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel, public BSTScatterTableBase {
public:
    void Swap(BSTHashMap& other) {
        BSTScatterTableBase::Swap(&other);
    }
};

class BGSSaveLoadFormIDMap {
public:
    BSTHashMap<unsigned int, unsigned int> FormIDToIndexMap;
    BSTHashMap<unsigned int, unsigned int> IndexToFormIDMap;
    unsigned int iCurrentIndex;

    void Swap(BGSSaveLoadFormIDMap& arRhs);
};

void BGSSaveLoadFormIDMap::Swap(BGSSaveLoadFormIDMap& arRhs) {
    FormIDToIndexMap.Swap(arRhs.FormIDToIndexMap);
    IndexToFormIDMap.Swap(arRhs.IndexToFormIDMap);
    std::swap(arRhs.iCurrentIndex, iCurrentIndex);
}
}   // namespace f4m_140cdb6b0

// @f4 0x140cdb790
namespace f4m_140cdb790 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140cdb790(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140cdb790

// @f4 0x140cdb7a0
namespace f4m_140cdb7a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cdb7a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cdb7a0

// @f4 0x140cdb830
namespace f4m_140cdb830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cdb830(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cdb830

// @f4 0x140cdb850
namespace f4m_140cdb850 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cdb850(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cdb850

// @f4 0x140cdb8f0
namespace f4m_140cdb8f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cdb8f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cdb8f0

// @f4 0x140cdb940
namespace f4m_140cdb940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cdb940(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140cdb940

// @f4 0x140cdbb20
namespace f4m_140cdbb20 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct OwnedObject {
    void FUN_140cd7fb0();
};

struct CachedString {
    const char* data;
    void FUN_141b41e60();
};

struct PlainArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct MemberA {
    uint64_t storage[13];
    void FUN_140cdafb0();
};

struct MemberB {
    uint64_t storage[5];
    void FUN_140ce25a0();
};

struct MemberC {
    uint64_t storage[20];
    void FUN_140cfcd00();
};

struct MemberD {
    uint64_t storage[5];
    void FUN_140034fd0();
};

struct MemberE {
    uint64_t storage[16];
    void FUN_140cd7ba0();
};

struct MemberF {
    uint64_t storage[18];
    void FUN_140d07a60();
};

struct MemberG {
    uint64_t storage[3];
    void FUN_140ce9be0();
};

struct Owner {
    uint64_t base[6];       // 000
    MemberA unk030;         // 030
    uint64_t unk098;        // 098
    MemberB unk0a0;         // 0A0
    PlainArray unk0c8;      // 0C8
    MemberC unk0e0;         // 0E0
    MemberD unk180;         // 180
    MemberE unk1a8;         // 1A8
    MemberF unk228;         // 228
    MemberA unk2b8;         // 2B8
    MemberG unk320;         // 320
    PlainArray unk338;      // 338
    OwnedObject* unk350;    // 350
    uint64_t unk358;        // 358
    uint64_t unk360;        // 360
    CachedString unk368;    // 368

    void FUN_140125010();
    void FUN_140cdbb20();
};

// Releases the members in reverse order, then runs the base part's teardown.
void Owner::FUN_140cdbb20()
{
    OwnedObject* owned = unk350;
    if (owned) {
        owned->FUN_140cd7fb0();
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, owned, false);
    }
    unk368.FUN_141b41e60();
    unk338.Destroy();
    unk320.FUN_140ce9be0();
    unk2b8.FUN_140cdafb0();
    unk228.FUN_140d07a60();
    unk1a8.FUN_140cd7ba0();
    unk180.FUN_140034fd0();
    unk0e0.FUN_140cfcd00();
    unk0c8.Destroy();
    unk0a0.FUN_140ce25a0();
    unk030.FUN_140cdafb0();
    FUN_140125010();
}
}   // namespace f4m_140cdbb20

// @f4 0x140cdbc60
namespace f4m_140cdbc60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145a73360;

void* FUN_140cdb990(void*);
void FUN_140cff5f0();
void* FUN_141b0efd0(void*, uint32_t, int, int);
void FUN_141b0f450(void*, void*);

void FUN_140cdbc60()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 880, 0, 0);
    if (result != 0) {
        DAT_145a73360 = FUN_140cdb990(result);
        FUN_140cff5f0();
        return;
    }
    DAT_145a73360 = 0;
    FUN_140cff5f0();
}
}   // namespace f4m_140cdbc60

// @f4 0x140cdbcd0
namespace f4m_140cdbcd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145a73360;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_140cdbb20(void*);

void FUN_140cdbcd0()
{
    void* value = DAT_145a73360;
    if (value != 0) {
        FUN_140cdbb20(value);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
    DAT_145a73360 = 0;
}
}   // namespace f4m_140cdbcd0
