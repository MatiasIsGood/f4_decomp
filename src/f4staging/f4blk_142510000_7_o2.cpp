// src/f4staging/f4blk_142510000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x142517080
namespace f4m_142517080 {
extern "C" void FUN_141b10fc0(void* base);
extern "C" void FUN_141b11250(void* array);
extern "C" void FUN_141b0f450(void* lock, void* flag);
extern "C" void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// A heap-backed array of records.
// src: reasoned name
struct RecordArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Destroys the array and frees its storage.
// src: reasoned name
int DestroyRecordArray(void* unused, RecordArray* array)
{
    if (array != NULL) {
        if (array->allocator.data != NULL) {
            array->allocator.Deallocate();
            array->base.size = 0;
        }
        FUN_141b10fc0(&array->base);
        FUN_141b11250(array);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, array, false);
    }
    return 1;
}
}   // namespace f4m_142517080

// @f4 0x142517100
namespace f4m_142517100 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_142517100(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142517100

// @f4 0x142517180
namespace f4m_142517180 {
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

void* FUN_142517180(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142517180

// @f4 0x1425171d0
namespace f4m_1425171d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e08[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425171d0(void** self, uint32_t flags) {
    *self = DAT_143030e08;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425171d0

// @f4 0x142517220
namespace f4m_142517220 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_142517220(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_142517220(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_142517220

// @f4 0x142517280
namespace f4m_142517280 {
class BSPathingDoor;

struct DoorPtr_142517280
{
    BSPathingDoor* ptr;
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    DoorPtr_142517280* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_142517280 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t FUN_142517280(ScrapArray_142517280* array, DoorPtr_142517280&& value)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(DoorPtr_142517280));
    DoorPtr_142517280* slot = array->data + index;
    if (slot) {
        slot->ptr = value.ptr;
        value.ptr = 0;
    }
    return index;
}
}   // namespace f4m_142517280

// @f4 0x1425172f0
namespace f4m_1425172f0 {
struct Elem_1425172f0
{
    Elem_1425172f0(const Elem_1425172f0& other) : p(other.p) {}
    void* p;
};

bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct Array_1425172f0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

uint32_t FUN_1425172f0(Array_1425172f0* self, const Elem_1425172f0& value, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t oldSize = self->base.size;
    uint32_t result;
    if (!FUN_141b10f40(&self->base, functor, self->capacity, oldSize + count, 8)) {
        result = 0xffffffff;
    } else {
        Elem_1425172f0* item = (Elem_1425172f0*)self->data + self->base.size;
        for (uint32_t i = 0; i < count; ++i, ++item)
            new (item) Elem_1425172f0(value);
        self->base.size += count;
        result = oldSize;
    }
    return result;
}
}   // namespace f4m_1425172f0

// @f4 0x1425173a0
namespace f4m_1425173a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1425173a0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1425173a0

// @f4 0x142517470
namespace f4m_142517470 {
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocator;  // BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142517470

// @f4 0x1425174a0
namespace f4m_1425174a0 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfKeywordPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void FUN_1425174a0(BSTArrayOfKeywordPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_1425174a0

// @f4 0x142517540
namespace f4m_142517540 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142517540(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142517540

// @f4 0x142517640
namespace f4m_142517640 {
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

    TableEntry* FUN_142517640(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142517640(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_142517640

// @f4 0x1425176c0
namespace f4m_1425176c0 {
struct BSNavmeshInfo;  // src: PDB 1.10.155

struct BSTScatterTableEntry  // src: PDB 1.10.155
{
    const BSNavmeshInfo* Key;      // +0x00
    unsigned int Value;            // +0x08
    BSTScatterTableEntry* pNext;   // +0x10
};

struct BSTScatterTable  // src: PDB 1.10.155
{
    unsigned int pad00;                     // +0x00
    unsigned int uiSize;                    // +0x04
    unsigned __int64 pad08;                 // +0x08
    BSTScatterTableEntry* pTerminator;      // +0x10
    unsigned __int64 pad18;                 // +0x18
    BSTScatterTableEntry* pTable;           // +0x20
};

void FUN_141b10830(unsigned int* outHash, unsigned __int64 key, unsigned int seed);

bool FUN_1425176c0(BSTScatterTable* table, const BSNavmeshInfo* const* aKey, unsigned int* aValue)
{
    unsigned int hash;
    FUN_141b10830(&hash, (unsigned __int64)*aKey, 0);

    BSTScatterTableEntry* pTable = table->pTable;
    BSTScatterTableEntry* found = nullptr;
    if (pTable != nullptr)
    {
        BSTScatterTableEntry* entry = &pTable[hash & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            for (;;)
            {
                if (entry->Key == *aKey)
                    break;
                entry = entry->pNext;
                if (entry != nullptr && entry != table->pTerminator)
                    continue;
                goto done;
            }
            found = entry;
        }
    }
done:
    bool result = found != nullptr;
    if (result)
        *aValue = found->Value;
    return result;
}
}   // namespace f4m_1425176c0

// @f4 0x142517780
namespace f4m_142517780 {
// BSTScatterTableEntry<BSNavmeshInfo*, uint>: one slot of the hash table.
struct BSNavmeshInfoUintEntry {
    void* key;
    uint32_t value;
    BSNavmeshInfoUintEntry* next;
};

// BSTScatterTableKernel for keys BSNavmeshInfo* and values uint: the counts of a hash table.
struct BSNavmeshInfoUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSNavmeshInfoUintEntry* GetNewEntry(BSNavmeshInfoUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSNavmeshInfoUintEntry* BSNavmeshInfoUintEntryKernel::GetNewEntry(BSNavmeshInfoUintEntry* entries)
{
    BSNavmeshInfoUintEntry* entry = nullptr;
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
}   // namespace f4m_142517780

// @f4 0x142517870
namespace f4m_142517870 {
// Does nothing (an empty override or callback).
void FUN_142517870()
{
}
}   // namespace f4m_142517870

// @f4 0x142517880
namespace f4m_142517880 {
struct Object_142517880
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_142517880(const Object_142517880* object)
{
    return object->value;
}
}   // namespace f4m_142517880

// @f4 0x142517890
namespace f4m_142517890 {
void* FUN_142517890(void* value)
{
    return value;
}
}   // namespace f4m_142517890

// @f4 0x1425178a0
namespace f4m_1425178a0 {
void* FUN_1425178a0(void* value)
{
    return value;
}
}   // namespace f4m_1425178a0

// @f4 0x1425178b0
namespace f4m_1425178b0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_1425178b0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1425178b0

// @f4 0x1425178c0
namespace f4m_1425178c0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1425178c0

// @f4 0x1425178d0
namespace f4m_1425178d0 {
extern char DAT_1438a6670;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1425178d0() const;
};

const void* BGSProcedureRangeExecState::FUN_1425178d0() const
{
    return &DAT_1438a6670;
}
}   // namespace f4m_1425178d0

// @f4 0x1425178e0
namespace f4m_1425178e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425178e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425178e0

// @f4 0x1425178f0
namespace f4m_1425178f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425178f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425178f0

// @f4 0x142517a20
namespace f4m_142517a20 {
// A source object whose vtable supplies the number of items to collect.  src: vtable slot +0x20
struct ItemCollector {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void GetItemCount(uint32_t* count) = 0;
};

// A pointer array whose elements are handed to the collector one by one.
struct ItemArray {
    void** items;
};

void FUN_142517900(ItemCollector* self, void** item);
void FUN_142518120(ItemArray* array, uint32_t count);

// src: reasoned from the call graph -- gathers item pointers from a source into an array.
bool CollectItemPointers(ItemCollector* self, ItemArray* array)
{
    uint32_t count;
    self->GetItemCount(&count);
    FUN_142518120(array, count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_142517900(self, &array->items[i]);
    return true;
}
}   // namespace f4m_142517a20

// @f4 0x142517a90
namespace f4m_142517a90 {
class BSNavmeshInfo;

class BSNavmeshInfoMap
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual const BSNavmeshInfo* GetInfo(uint32_t auiID);
};

extern BSNavmeshInfoMap* DAT_145a05f90;     // BSNavmeshInfoMap::pInstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);
    T* GetData() const { return (T*)this->data; }
};

class BSPathingStreamRead
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void ReadUInt(uint32_t& arValue);           // 0x20
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void ReadForm(uint32_t& arValue);           // 0x60
};

struct BSPathingStream
{
    template <class T> struct Trait;
};

template <>
struct BSPathingStream::Trait<BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> >
{
    static bool Read(BSPathingStreamRead& arStream, BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arRetVal);
};

// src: PC_PDB_2019 0x142517a90
bool BSPathingStream::Trait<BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> >::Read(BSPathingStreamRead& arStream, BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arRetVal)
{
    uint32_t isize;
    arStream.ReadUInt(isize);
    arRetVal.SetSize(isize);
    for (uint32_t i = 0; i < isize; i++)
    {
        const BSNavmeshInfo** slot = &arRetVal.GetData()[i];
        uint32_t id = 0;
        arStream.ReadForm(id);
        if (id)
            *slot = DAT_145a05f90->GetInfo(id);
        else
            *slot = 0;
    }
    return true;
}
}   // namespace f4m_142517a90

// @f4 0x142517b30
namespace f4m_142517b30 {
class BSNavmeshInfo;
extern void FUN_141b10830(unsigned *, const BSNavmeshInfo *, unsigned);
template <class T> struct NavInfoTable {
  struct Entry {
    const BSNavmeshInfo *key;
    T value;
    Entry *next;
    Entry(const BSNavmeshInfo *source, const T &data, Entry *link)
        : key(source), value(data), next(link) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSNavmeshInfo *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadByte();
  virtual void ReadShort();
  virtual void ReadInt();
  virtual void ReadUnsigned(unsigned &);
  virtual void ReadFloat();
  virtual void ReadVector();
  virtual void ReadString();
  virtual void ReadValue8();
  virtual void ReadValue9();
  virtual void ReadValue10();
  virtual void ReadValue11();
  virtual void ReadFormID(unsigned &);
};
class NavmeshInfoMap {
public:
  virtual ~NavmeshInfoMap();
  virtual void Clear();
  virtual const BSNavmeshInfo *Get(unsigned id);
};
extern NavmeshInfoMap *DAT_145a05f90;
struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  NavInfoTable<V> table;
};
class BSPathingStream {
public:
  template <class T> class Trait;
};
typedef BSTHashMap<const BSNavmeshInfo *, unsigned, BSTDefaultScatterTable>
    NavInfoMap;
template <> class BSPathingStream::Trait<NavInfoMap> {
public:
  static bool Read(BSPathingStreamRead &arStream, NavInfoMap &arRetVal);
};
extern void FUN_142517870(const BSNavmeshInfo *const &, const unsigned &);
extern void FUN_142517da0(NavInfoTable<unsigned> *);

// src: PC_PDB_2019 0x142517b30
bool BSPathingStream::Trait<NavInfoMap>::Read(BSPathingStreamRead &arStream,
                                              NavInfoMap &arRetVal) {
  NavInfoTable<unsigned> &map = arRetVal.table;
  typedef NavInfoTable<unsigned>::Entry Entry;
  Entry *entry = map.entries;
  if (entry) {
    for (unsigned remaining = map.capacity; remaining--; ++entry) {
      if (entry->next) {
        FUN_142517870(entry->key, entry->value);
        entry->next = 0;
      }
    }
  } else {
    map.capacity = 0;
  }
  map.freeIndex = map.freeCount = map.capacity;
  unsigned isize;
  arStream.ReadUnsigned(isize);
  for (unsigned i = 0; i < isize; ++i) {
    unsigned id = 0;
    arStream.ReadFormID(id);
    const BSNavmeshInfo *key = id ? DAT_145a05f90->Get(id) : 0;
    unsigned val;
    arStream.ReadUnsigned(val);
    unsigned firstHash;
    FUN_141b10830(&firstHash, key, 0);
    const unsigned hash = firstHash;

    for (;;) {
      Entry *cells = map.entries;
      if (cells) {
        const unsigned mask = map.capacity - 1;
        Entry *entry = cells + (size_t(hash) & mask);
        if (!entry->next) {
          new (entry) Entry(key, val, map.sentinel);
          --map.freeCount;
          break;
        }
        if (map.updateExisting(entry, key, val))
          break;
        Entry *slot = map.getFree(cells);
        if (slot) {
          unsigned homeHash;
          FUN_141b10830(&homeHash, entry->key, 0);
          Entry *home = cells + (size_t(homeHash) & (map.capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, val, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, val, map.sentinel);
          }

          break;
        }
      }
      FUN_142517da0(&map);
    }
  }
  return true;
}
}   // namespace f4m_142517b30

// @f4 0x142517da0
namespace f4m_142517da0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_142517f40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142517da0(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_142517f40(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142517da0

// @f4 0x142517eb0
namespace f4m_142517eb0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142517eb0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142517eb0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_142517eb0

// @f4 0x142517ef0
namespace f4m_142517ef0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142517ef0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142517ef0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_142517ef0

// @f4 0x142517f40
namespace f4m_142517f40 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_142517780(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_142517f40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_142517780(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142517f40
