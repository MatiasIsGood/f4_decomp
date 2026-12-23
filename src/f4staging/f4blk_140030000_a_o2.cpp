// src/f4staging/f4blk_140030000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x14003a0f0
namespace f4m_14003a0f0 {
extern "C" {
    void FUN_141b41e60(void* p);
    void FUN_14003b020(void* self, uint32_t b);
}

struct S {
    uint64_t f0;
    uint64_t base;
    char pad[0x20];
    uint64_t cur;
    uint32_t count;
};

void FUN_14003a0f0(S* self, uint8_t b)
{
    FUN_141b41e60((void*)self->cur);
    uint64_t limit = self->base + 0x100;
    self->cur += 8;
    if (self->cur >= limit) FUN_14003b020(self, b);
    self->count--;
}
}   // namespace f4m_14003a0f0

// @f4 0x14003a1c0
namespace f4m_14003a1c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry_14003a1c0(void*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_14003a1c0

// @f4 0x14003a280
namespace f4m_14003a280 {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::~BSFixedString  // src: modding community (Buffout 4 PDB)
    void FUN_141b41e60();

    uint8_t bytes[8];
};
class ScrapHeap;

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSFixedStringArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_141b41e60();
        ++item;
    }
}
}   // namespace f4m_14003a280

// @f4 0x14003a2d0
namespace f4m_14003a2d0 {
// One entry of the hash map: key, value, chain link.
struct Entry14003a2d0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry14003a2d0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable14003a2d0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry14003a2d0* sentinel;   // 10 (end of chain)

    Entry14003a2d0* FUN_14003a2d0(Entry14003a2d0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry14003a2d0* ScatterTable14003a2d0::FUN_14003a2d0(Entry14003a2d0* entries, uint32_t hash, const uint32_t& key)
{
    Entry14003a2d0* result = NULL;
    if (entries != NULL)
    {
        Entry14003a2d0* entry = &entries[hash & (capacity - 1)];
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
}   // namespace f4m_14003a2d0

// @f4 0x14003a330
namespace f4m_14003a330 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_14003a330(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_14003a330

// @f4 0x14003a580
namespace f4m_14003a580 {
// BSTScatterTableEntry<uint, BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* FUN_14003a580(UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntryKernel::FUN_14003a580(UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_14003a580

// @f4 0x14003a5e0
namespace f4m_14003a5e0 {
class BSReadWriteLock {
  unsigned state, writer;
};
extern void FUN_141b10930(BSReadWriteLock *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
class BSAutoReadLock {
public:
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) {
    FUN_141b10930(pLock);
  }
  ~BSAutoReadLock() {
    if (pLock)
      FUN_141b10bf0(pLock);
  }
};

namespace BSResource {
struct ID {
  unsigned uiFile;
  unsigned uiExt;
  unsigned uiDir;
  ID(const char *apPath);
};
} // namespace BSResource

template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  __forceinline Slot<T> *find(unsigned key) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    Slot<T> *match = 0;
    if (entries) {
      Slot<T> *iter = entries + ((capacity - 1) & hash);
      if (iter && iter->next) {
        do {
          if (iter->key == key) {
            match = iter;
            break;
          }
          iter = iter->next;
        } while (iter && iter != sentinel);
      }
    }
    return match;
  }
  __forceinline bool get(unsigned key, T &out) const {
    Slot<T> *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};

extern const char DAT_142c4bb83[], DAT_142c4bc48[];
extern const char *FUN_141b41fe0(const BSFixedString *) throw();
extern unsigned FUN_141b42170(const BSFixedString *) throw();
extern BSFixedString *FUN_141b41d40(BSFixedString *, const char *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();

class FixedLengthMemoryManagementPol {};
template <class C, unsigned N, class Allocator> class BSStringT {
public:
  C buffer[N];
  C *pString;
  unsigned short usLen, usMax;
  BSStringT() : pString(0), usLen(0), usMax(0) {}
  explicit BSStringT(const C *src) : pString(0), usLen(0), usMax(0) {
    Set(src, 0);
  }
  ~BSStringT() { pString = 0; }
  unsigned Length() const {
    return usLen == 0xffff ? static_cast<unsigned>(strlen(pString)) : usLen;
  }
  const C *c_str() const { return pString ? pString : DAT_142c4bb83; }
  bool Set(const C *, size_t);
  BSStringT &operator+=(const C *);
};
template <unsigned N>
class BSStaticStringT
    : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
public:
  BSStaticStringT() {}
  explicit BSStaticStringT(const char *src)
      : BSStringT<char, N, FixedLengthMemoryManagementPol>(src) {}
};
namespace FilePathUtilities {
bool SplitExt(const char *, BSStaticStringT<260> &, BSStaticStringT<260> &);
}
namespace WildCard {
bool Match(const char *, const char *, unsigned);
}

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  unsigned Add(T &&) throw();
  bool empty() const { return size == 0; }
  const T *begin() const {
    return empty() ? 0 : static_cast<const T *>(this->data);
  }
  const T *end() const {
    return empty() ? 0 : static_cast<const T *>(this->data) + size;
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
class DynamicIdleDataSingletonHelper {
public:
  struct FileInfo {
    BSFixedString FilePath, Filename;
  };
  typedef BSTArray<FileInfo, BSTArrayHeapAllocator> FileArray;
  void *sinks[3];
  void *mapHeader;
  Table<FileArray *> DirectoryToFileLookup;
  mutable BSReadWriteLock DataLock;
  bool GetWildcardFilePath(const BSFixedString &, BSScrapArray<BSFixedString> &,
                           const BSStaticStringT<260> &, size_t) const throw();
};
// src: PC_PDB_2019 0x14003a5e0
bool DynamicIdleDataSingletonHelper::GetWildcardFilePath(
    const BSFixedString &arDirectory,
    BSScrapArray<BSFixedString> &arAnimPathListA,
    const BSStaticStringT<260> &arWildCard, size_t aWildcardCharacter) const
    throw() {
  BSAutoReadLock lock(&DataLock);
  BSResource::ID sdir(FUN_141b41fe0(&arDirectory));
  BSStaticStringT<260> wildcardNoExt, unusedExt;
  FileArray *files = 0;
  if (DirectoryToFileLookup.get(sdir.uiDir, files) && files &&
      FilePathUtilities::SplitExt(arWildCard.c_str(), wildcardNoExt,
                                  unusedExt)) {
    for (const FileInfo &file : *files) {
      if (FUN_141b42170(&file.Filename) > aWildcardCharacter &&
          !_strnicmp(FUN_141b41fe0(&file.Filename), wildcardNoExt.c_str(),
                     aWildcardCharacter) &&
          (wildcardNoExt.Length() == aWildcardCharacter + 1 ||
           WildCard::Match(FUN_141b41fe0(&file.Filename), wildcardNoExt.c_str(),
                           0))) {
        BSStaticStringT<260> rpathWithExt(FUN_141b41fe0(&file.FilePath));
        rpathWithExt += DAT_142c4bc48;
        BSFixedString path;
        BSFixedString *added = FUN_141b41d40(&path, rpathWithExt.c_str());
        arAnimPathListA.Add(static_cast<BSFixedString &&>(*added));
        FUN_141b41e60(&path);
      }
    }
  }
  return arAnimPathListA.size > 0;
}
}   // namespace f4m_14003a5e0

// @f4 0x14003a910
namespace f4m_14003a910 {
extern void* DAT_1458cede0;
extern char DAT_1458cedf0;
void* FUN_140038db0(void*);

void FUN_14003a910()
{
    if (DAT_1458cede0 == nullptr)
        DAT_1458cede0 = FUN_140038db0(&DAT_1458cedf0);
}
}   // namespace f4m_14003a910

// @f4 0x14003a940
namespace f4m_14003a940 {
extern void* DAT_1458cede0;
extern char DAT_1458cedf0;
void* FUN_140038db0(void*);

void FUN_14003a940()
{
    if (DAT_1458cede0 == nullptr)
        DAT_1458cede0 = FUN_140038db0(&DAT_1458cedf0);
}
}   // namespace f4m_14003a940

// @f4 0x14003a970
namespace f4m_14003a970 {
class BSScrapArrayAllocator {};

void FUN_141b10d50(void*, void*, uint32_t, uint32_t);

void FUN_14003a970(void* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    FUN_141b10d50((char*)self + 0x18, &functor, count, 8);
}
}   // namespace f4m_14003a970

// @f4 0x14003a9d0
namespace f4m_14003a9d0 {
struct Obj {
    virtual ~Obj() {}
};

extern Obj* DAT_1458cede0;

void FUN_14003a9d0()
{
    Obj* p = DAT_1458cede0;
    if (p) {
        p->~Obj();
        DAT_1458cede0 = nullptr;
    }
}
}   // namespace f4m_14003a9d0

// @f4 0x14003aa00
namespace f4m_14003aa00 {
// DynamicIdleDataSingletonHelper: the singleton object (destroyed through its virtual destructor).
class DynamicIdleDataSingletonHelper {
public:
    virtual ~DynamicIdleDataSingletonHelper();
};

extern DynamicIdleDataSingletonHelper* g_1458cede0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<DynamicIdleDataSingletonHelper,BSTSingletonSDMOpStaticBuffer<DynamicIdleDataSingletonHelper>>>
struct DynamicIdleDataSingletonHelperSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void DynamicIdleDataSingletonHelperSingleton::KillSDM()
{
    if (g_1458cede0) {
        g_1458cede0->~DynamicIdleDataSingletonHelper();
        g_1458cede0 = nullptr;
    }
}
}   // namespace f4m_14003aa00

// @f4 0x14003aa30
namespace f4m_14003aa30 {
struct Arr {
    char pad8[8];
    void* data;
    char pad10[8];
    BSTArrayBase base;
};

void FUN_14003aa30(Arr* self, uint32_t dest, uint32_t src, uint32_t count)
{
    self->base.MoveItems(self->data, dest, src, count, 8);
}
}   // namespace f4m_14003aa30

// @f4 0x14003aa60
namespace f4m_14003aa60 {
// Does nothing (an empty override or callback).
void FUN_14003aa60()
{
}
}   // namespace f4m_14003aa60

// @f4 0x14003aa70
namespace f4m_14003aa70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140038f90(void* object);
void FUN_141b0f450(void* manager, uint32_t* state);
void FUN_141b0f2e0(void* manager, void* object, uint32_t flags);
}

struct EntryCleanupSlot {
    uint64_t metadata;
    void* object;
    void* occupied;
};

struct EntryCleanupState {
    uint8_t reservedPrefix[0x1c];
    uint32_t count;
    uint32_t firstIndex;
    uint32_t secondIndex;
    uint8_t reservedBeforeEntries[0x10];
    EntryCleanupSlot* entries;
};

// src: supplied executable disassembly
int ClearOccupiedEntries(EntryCleanupState* self)
{
    EntryCleanupSlot* entry = self->entries;
    if (entry) {
        uint32_t remaining = self->count;
        if (remaining) {
            do {
                --remaining;
                if (entry->occupied) {
                    void* object = entry->object;
                    if (object) {
                        FUN_140038f90(object);
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
                    }
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining);
        }
    } else {
        self->count = 0;
    }

    const uint32_t count = self->count;
    self->firstIndex = count;
    self->secondIndex = count;
    return 0;
}
}   // namespace f4m_14003aa70

// @f4 0x14003ab30
namespace f4m_14003ab30 {
struct Localm28;
struct Result1;
struct Type_1438ccfd0;

struct Localm28
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Result1
{
	char pad00[0x8];
	unsigned int u8;
};

struct Member100_Type_1438ccfd0
{
	char data[0x8];
};

struct Type_1438ccfd0
{
	char pad00[0x100];
	Member100_Type_1438ccfd0 k100;
};

extern Type_1438ccfd0* DAT_1438ccfd0;
extern char DAT_142c4bc58[];
unsigned __int64 FUN_1414aeba0();
Result1* FUN_141b6f0e0(void*, void*);
void FUN_140038300(void*, unsigned int, void*);

unsigned int FUN_14003ab30(unsigned __int64 auiArg0)
{
	Localm28 kLocalm28;
	unsigned __int64 r0 = FUN_1414aeba0();
	kLocalm28.u18 = auiArg0;
	kLocalm28.u10 = r0;
	Result1* r1 = FUN_141b6f0e0(&kLocalm28, DAT_142c4bc58);
	FUN_140038300(&DAT_1438ccfd0->k100, r1->u8, &kLocalm28.u10);
	return 0;
}
}   // namespace f4m_14003ab30

// @f4 0x14003ac90
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14003ac90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14003b1d0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14003ac90(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14003b1d0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14003ac90
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14003ada0
namespace f4m_14003ada0 {
extern "C" void FUN_141b41e60(void* item);

struct ArrayOwner {
    void* vtable;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

// src: Fallout 4 1.10.163 disassembly
void RemoveArrayItems(ArrayOwner* self, uint32_t index, uint32_t count)
{
    const uint32_t size = self->array.size;
    if (count == size) {
        uint64_t* item = static_cast<uint64_t*>(self->allocator.data);
        if (item) {
            if (size) {
                size_t remaining = size;
                do {
                    FUN_141b41e60(item);
                    ++item;
                } while (--remaining);
            }
            self->array.size = 0;
        }
    } else {
        uint64_t* item = static_cast<uint64_t*>(self->allocator.data) + index;
        if (count) {
            size_t remaining = count;
            do {
                FUN_141b41e60(item);
                ++item;
            } while (--remaining);
        }
        self->array.MoveItems(self->allocator.data, index, index + count,
                              self->array.size - index - count, 8);
        self->array.size -= count;
    }
}
}   // namespace f4m_14003ada0

// @f4 0x14003ae60
namespace f4m_14003ae60 {
struct ArrayOwner;
void RemoveArrayItems(ArrayOwner *, unsigned int, unsigned int);
uint8_t * FUN_14003ae60(uint8_t *self, uint8_t *a1,int64_t *a3);

uint8_t * FUN_14003ae60(uint8_t *self, uint8_t *a1,int64_t *a3)
{
    struct { uint64_t v; } w_v1;

    w_v1.v = (*a3 - *(int64_t *)(self + 8)) >> 3;
    RemoveArrayItems((ArrayOwner *)((uint8_t *)self), (uint32_t)w_v1.v, 1);
    if (*(int *)(self + 0x18) == 0) {
        *(int64_t *)a1 = 0;
        return a1;
    }
    *(uint64_t *)a1 = *(int64_t *)(self + 8) + (w_v1.v & 0xffffffff) * 8;
    return a1;
}
}   // namespace f4m_14003ae60

// @f4 0x14003aed0
namespace f4m_14003aed0 {
class ScrapHeap;
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<BSFixedString, BSScrapArrayAllocator> StringArray;
typedef BSTArrayIterator<BSFixedString> StringIterator;

template<>
// src: PC_PDB_2019 0x14003aed0
StringIterator StringArray::RemoveFast(StringIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    GetData()[index].~BSFixedString();
    MoveItems(GetData(), index, size - moved, moved, sizeof(BSFixedString));
    --size;
    return StringIterator(*this, index);
}
}   // namespace f4m_14003aed0

// @f4 0x14003af80
namespace f4m_14003af80 {
extern "C" void FUN_141b41e60(uint64_t* item);

void FUN_14003af80(void* self, uint32_t index, uint32_t count)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(object + 0x18);
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(object + 0x08);

    uint32_t remaining = array->size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    uint64_t* item = static_cast<uint64_t*>(allocator->data) + index;

    if (count) {
        uint64_t pending = count;
        do {
            FUN_141b41e60(item);
            ++item;
        } while (--pending);
    }

    array->MoveItems(allocator->data, index, array->size - moveCount,
                     moveCount, sizeof(uint64_t));
    array->size -= count;
}
}   // namespace f4m_14003af80
