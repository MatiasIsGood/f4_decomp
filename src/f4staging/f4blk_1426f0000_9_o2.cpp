// src/f4staging/f4blk_1426f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include <utility>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426f9030
namespace f4m_1426f9030 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool FUN_1426f9030(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_1426f9030

// @f4 0x1426f90a0
namespace f4m_1426f90a0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_1426f90a0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1426f90a0

// @f4 0x1426f9110
namespace f4m_1426f9110 {
extern "C" char* FUN_141b41fe0(void* self);
extern "C" int (__cdecl* DAT_142c18038)(const char*, const char*);

extern "C" void* FUN_1426f9110(void* a, uint64_t* begin, uint32_t count, const char* name)
{
    uint64_t* end = begin + count;
    uint64_t* it = begin;
    void* result = nullptr;
    while (it != end && result == nullptr) {
        uint64_t val = *it & 0xfffffffffffffffeULL;
        char* str = FUN_141b41fe0(&val);
        if (DAT_142c18038(str, name) == 0) {
            result = it;
        }
        ++it;
    }
    return result;
}
}   // namespace f4m_1426f9110

// @f4 0x1426f9190
namespace f4m_1426f9190 {
extern char DAT_142d8dfc8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1426f9190(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dfc8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1426f9190

// @f4 0x1426f9210
namespace f4m_1426f9210 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1426f7f90(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1426f8090(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1426f9210(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1426f7f90(list, key, 0, last);
            if (found != 0) {
                FUN_1426f8090(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1426f8090(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1426f9210

// @f4 0x1426f9450
namespace f4m_1426f9450 {
extern char const* FUN_141b41fe0(BSFixedString const* self);
extern void FUN_1426f81a0(void* at1, void* at2);

namespace BSScript {
class ObjectTypeInfo {
public:
    struct PropertyInfo {
        BSFixedString name;
        char info[64];
    };

private:
    template <class T> void QuickSortRecursive(T* apBase, unsigned auiCount);
};

template <>
// src: PC_PDB_2019 0x1426f9450
void ObjectTypeInfo::QuickSortRecursive(PropertyInfo* apBase, unsigned auiCount)
{
    if (auiCount == 2) {
        const char* left = FUN_141b41fe0(&apBase[0].name);
        const char* right = FUN_141b41fe0(&apBase[1].name);
        if (_stricmp(left, right) > 0)
            FUN_1426f81a0(apBase, apBase + 1);
        return;
    }
    int midpoint = static_cast<int>(auiCount / 2);

    const char* pivot = FUN_141b41fe0(&apBase[midpoint].name);
    FUN_1426f81a0(apBase, &apBase[midpoint]);
    PropertyInfo* left = apBase + 1;
    PropertyInfo* right = apBase + auiCount - 1;
    for (;;) {
        while (_stricmp(pivot, FUN_141b41fe0(&right->name)) < 0)
            --right;
        while (left < right && _stricmp(pivot, FUN_141b41fe0(&left->name)) > 0)
            ++left;
        if (left >= right)
            break;
        FUN_1426f81a0(left, right);
    }
    FUN_1426f81a0(apBase, right);
    unsigned partition = static_cast<unsigned>(right - apBase);
    if (partition >= 2)
        QuickSortRecursive(apBase, partition);
    if (auiCount - partition > 2)
        QuickSortRecursive(apBase + partition + 1, auiCount - partition - 1);
}
}
}   // namespace f4m_1426f9450

// @f4 0x1426f97c0
namespace f4m_1426f97c0 {
struct ScriptName;
extern const char *FUN_141b41fe0(const ScriptName *name);
namespace BSScript {
struct IFunction {
  virtual ~IFunction();
  virtual const ScriptName &GetName() const;
  long references;
  const char *name() const { return FUN_141b41fe0(&GetName()); }
  void release() {
    if (_InterlockedDecrement(&references) == 0)
      delete this;
  }
};
} // namespace BSScript
struct FunctionRef {
  BSScript::IFunction *ptr;
  FunctionRef(FunctionRef &&other) : ptr(other.ptr) { other.ptr = 0; }
  FunctionRef &operator=(FunctionRef &&other) {
    if (ptr != other.ptr) {
      BSScript::IFunction *previous = ptr;
      ptr = other.ptr;
      other.ptr = previous;
    }
    return *this;
  }
  ~FunctionRef() {
    if (ptr)
      ptr->release();
  }
  void swap(FunctionRef &rhs) {
    FunctionRef saved(std::move(rhs));
    rhs = std::move(*this);
    *this = std::move(saved);
  }
};
struct ScriptFunctionSorter;
void FUN_1426f97c0(ScriptFunctionSorter *sorter, FunctionRef *first,
                   unsigned int count) {
  if (count == 2) {
    const char *left = first[0].ptr->name();
    const char *right = first[1].ptr->name();
    if (_stricmp(left, right) > 0)
      first[0].swap(first[1]);
    return;
  }
  int midpoint = static_cast<int>(count / 2);
  FunctionRef *middle = first + midpoint;
  const char *pivot = middle->ptr->name();
  first->swap(*middle);
  FunctionRef *left = first + 1;
  FunctionRef *right = first + count - 1;
  for (;;) {
    while (_stricmp(pivot, right->ptr->name()) < 0)
      --right;
    while (left < right && _stricmp(pivot, left->ptr->name()) > 0)
      ++left;
    if (left >= right)
      break;
    left->swap(*right);
  }
  first->swap(*right);
  unsigned int partition = static_cast<unsigned int>(right - first);
  if (partition >= 2)
    FUN_1426f97c0(sorter, first, partition);
  if (count - partition > 2)
    FUN_1426f97c0(sorter, first + partition + 1, count - partition - 1);
}
}   // namespace f4m_1426f97c0

// @f4 0x1426f9a50
namespace f4m_1426f9a50 {
struct FixedStr_1426f9a50 {
    void* pData;
};

extern "C" {
void FUN_141b41d70(FixedStr_1426f9a50* dst, const FixedStr_1426f9a50* src);
}

struct ScatterEntry_1426f9a50;
extern "C" void FUN_1426fb010(ScatterEntry_1426f9a50* dst, ScatterEntry_1426f9a50* next, const FixedStr_1426f9a50* key, const uint32_t* value);

struct ScatterEntry_1426f9a50 {
    FixedStr_1426f9a50 key;
    uint32_t value;
    ScatterEntry_1426f9a50* next;

    ScatterEntry_1426f9a50(ScatterEntry_1426f9a50* nextEntry, const FixedStr_1426f9a50& newKey, const uint32_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1426f9a50;
extern ScatterEntry_1426f9a50* FUN_1426fbb10(ScatterTable_1426f9a50* table, ScatterEntry_1426f9a50* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1426f9a50 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426f9a50* sentinel;
    bool SetAt(ScatterEntry_1426f9a50* entries, uint32_t hash, const FixedStr_1426f9a50* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1426f9a50
bool ScatterTable_1426f9a50::SetAt(ScatterEntry_1426f9a50* entries, uint32_t hash, const FixedStr_1426f9a50* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1426f9a50* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1426f9a50(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1426f9a50* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1426f9a50* freeEntry = FUN_1426fbb10(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1426f9a50* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1426fb010(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1426f9a50), entry, sizeof(ScatterEntry_1426f9a50));
                        home->next = freeEntry;
                        FUN_1426fb010(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1426f9a50

// @f4 0x1426f9bc0
namespace f4m_1426f9bc0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1426fc330(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1426f9a50(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1426f9bc0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1426f9a50(table, table->entries, keyHash, key, value, extra)) {
        FUN_1426fc330(table);
    }
}
}   // namespace f4m_1426f9bc0

// @f4 0x1426f9e20
namespace f4m_1426f9e20 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void FUN_141b10d00(void* arrayBase);

void FUN_141b10d50(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* FUN_1426f9e20(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    FUN_141b10d00(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    FUN_141b10d50(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_1426f9e20

// @f4 0x1426f9ea0
namespace f4m_1426f9ea0 {
struct Object_1426f9f70 {
    char head[8];
    char value[1];  // 08
};
struct Bits_1426f9ea0 {
    uint32_t low : 9;
    uint32_t high : 23;
};
struct Object_1426f9ea0 {
    char head[8];
    Bits_1426f9ea0 bits;  // 08
};
void FUN_141b41d70(Object_1426f9f70* object);

// Copy-constructs the object: its head through FUN_141b41d70, then both bit fields at +8.
Object_1426f9ea0* FUN_1426f9ea0(Object_1426f9ea0* object, const Object_1426f9ea0* other)
{
    FUN_141b41d70(reinterpret_cast<Object_1426f9f70*>(object));
    object->bits.low = other->bits.low;
    object->bits.high = other->bits.high;
    return object;
}
}   // namespace f4m_1426f9ea0

// @f4 0x1426f9ef0
namespace f4m_1426f9ef0 {
void FUN_141b41ca0(void* apThis);

void* FUN_1426f9ef0(void* apThis)
{
	FUN_141b41ca0(apThis);
	return apThis;
}
}   // namespace f4m_1426f9ef0

// @f4 0x1426f9f10
namespace f4m_1426f9f10 {
extern "C" void FUN_141b41d70(void* self, void* src);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);

struct Cls_1426f9f10 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
};

extern "C" Cls_1426f9f10* FUN_1426f9f10(Cls_1426f9f10* self, void* a2, void* a3, uint32_t a4)
{
    self->unk00 = 0;
    FUN_141b41d70(&self->unk08, a2);
    FUN_141b41d70(&self->unk10, a3);
    self->unk18 = a4;
    FUN_141b10fd0(&self->unk20);
    FUN_141b10d00(&self->unk30);
    return self;
}
}   // namespace f4m_1426f9f10

// @f4 0x1426f9f70
namespace f4m_1426f9f70 {
struct Object_1426f9f70 {
    char head[8];
    char value[1];  // 08
};
void FUN_141b41d70(Object_1426f9f70* object);
void FUN_1426f9fc0(void* value, void* source);

// Copy-constructs the object: its head through FUN_141b41d70, its value at +8 through FUN_1426f9fc0.
Object_1426f9f70* FUN_1426f9f70(Object_1426f9f70* object, Object_1426f9f70* other)
{
    FUN_141b41d70(object);
    FUN_1426f9fc0(object->value, other->value);
    return object;
}
}   // namespace f4m_1426f9f70

// @f4 0x1426f9fa0
namespace f4m_1426f9fa0 {
// FUN_1426f9fa0: runs FUN_141b41ca0 on itself and FUN_1405498a0 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_1426f9fa0 {
    uint64_t unk00;  // 00

    void FUN_1405498a0();
};

struct Object_1426f9fa0 {
    uint64_t unk00;  // 00
    Part_1426f9fa0 part;  // 08

    void FUN_141b41ca0();
    Object_1426f9fa0* FUN_1426f9fa0();
};

Object_1426f9fa0* Object_1426f9fa0::FUN_1426f9fa0()
{
    FUN_141b41ca0();
    part.FUN_1405498a0();
    return this;
}
}   // namespace f4m_1426f9fa0

// @f4 0x1426f9fc0
namespace f4m_1426f9fc0 {
void FUN_141b41d70(BSFixedString* string, const BSFixedString* other);

struct SharedRefObject {
    void* vtable;
    volatile long refCount;
};

class FixedStringRecord
{
public:
    FixedStringRecord(const FixedStringRecord& other);

    BSFixedString name;      // 00
    BSFixedString path;      // 08
    uint64_t value10;        // 10
    uint32_t value18;        // 18
    SharedRefObject* first;  // 20
    SharedRefObject* second; // 28
    uint32_t value30;        // 30
    uint32_t value34;        // 34
    BSFixedString extra;     // 38
};

// src: reasoned name (copy constructor: copies the strings and adds references to both shared objects)
FixedStringRecord::FixedStringRecord(const FixedStringRecord& other)
{
    FUN_141b41d70(&name, &other.name);
    FUN_141b41d70(&path, &other.path);
    value10 = other.value10;
    value18 = other.value18;
    first = other.first;
    if (other.first) {
        _InterlockedIncrement(&other.first->refCount);
    }
    second = other.second;
    if (other.second) {
        _InterlockedIncrement(&other.second->refCount);
    }
    value30 = other.value30;
    value34 = other.value34;
    FUN_141b41d70(&extra, &other.extra);
}
}   // namespace f4m_1426f9fc0
