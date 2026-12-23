// src/f4staging/f4blk_140ec0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140eca020
namespace f4m_140eca020 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class RefCounted_140eca020
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Ref_140eca020
{
    Ref_140eca020(const Ref_140eca020& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~Ref_140eca020() throw()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            ptr->DeleteThis();
    }
    RefCounted_140eca020* ptr;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    RefCounted_140eca020** data;// 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_140eca020 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
    uint32_t FUN_140eca020(Ref_140eca020* item);
};

uint32_t ScrapArray_140eca020::FUN_140eca020(Ref_140eca020* item)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
    if (index != 0xffffffff)
    {
        RefCounted_140eca020* c = item->ptr;
        if (c)
            _InterlockedIncrement(&c->refCount);
        RefCounted_140eca020** slot = &data[index];
        if (slot)
            *slot = c;
        if (c && AtomicDecrement(&c->refCount) == 0)
            c->DeleteThis();
    }
    RefCounted_140eca020* p = item->ptr;
    if (p && AtomicDecrement(&p->refCount) == 0)
        p->DeleteThis();
    return index;
}
}   // namespace f4m_140eca020

// @f4 0x140eca160
namespace f4m_140eca160 {
// addr: 0x140eca160
// src: public symbol PC_PDB_2019 0x140eca160
// AddUnique for a small array of MagicItem pointers: find the value, append it when absent

class MagicItem;

class BSTSmallArrayHeapAllocator_140eca160
{
public:
    uint32_t uiCapacity; // 0x00, high bit set while the local buffer is in use
    union
    {
        MagicItem** pHeapBuffer; // 0x08
        MagicItem* LocalBuffer[4];
    };
};

class BSTArray_140eca160 : public BSTSmallArrayHeapAllocator_140eca160
{
public:
    // BSTArray::Add
    uint32_t FUN_140edff70(MagicItem* const& arValue);

    uint32_t uiSize; // 0x28
};

uint32_t FUN_140eca160(BSTArray_140eca160& arArray, MagicItem* const& arValue)
{
    uint32_t uiFound = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.uiSize && uiFound == (uint32_t)-1; ++i)
    {
        MagicItem* const* pBuffer = (arArray.uiCapacity & 0x80000000) ? arArray.LocalBuffer : arArray.pHeapBuffer;
        if (pBuffer[i] == arValue)
            uiFound = i;
    }
    uint32_t uiIndex = uiFound;
    if (uiIndex == (uint32_t)-1)
        uiIndex = arArray.FUN_140edff70(arValue);
    return uiIndex;
}
}   // namespace f4m_140eca160

// @f4 0x140eca1d0
namespace f4m_140eca1d0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_140eca1d0(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_140eca1d0

// @f4 0x140eca280
namespace f4m_140eca280 {
struct Entry {
    uint64_t key;
    uint8_t tag;
};

struct EntryArray {
    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    uint32_t FUN_140eca280(const Entry* wanted);
};

uint32_t FUN_140ee0050(EntryArray* self, const Entry* wanted);

// Returns the index of the entry equal to *wanted, adding it when it is not present.
uint32_t EntryArray::FUN_140eca280(const Entry* wanted)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    for (; i < size; ++i) {
        if (found != 0xFFFFFFFF) break;
        if (data[i].key == wanted->key && data[i].tag == wanted->tag) found = i;
    }
    uint32_t result = found;
    if (found == 0xFFFFFFFF) result = FUN_140ee0050(this, wanted);
    return result;
}
}   // namespace f4m_140eca280

// @f4 0x140eca320
namespace f4m_140eca320 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140eca320: hash a 64-bit value with the supplied seed.
uint32_t FUN_140eca320(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140eca320

// @f4 0x140eca340
namespace f4m_140eca340 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140eca340(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140eca340

// @f4 0x140eca360
namespace f4m_140eca360 {
extern "C" {
    float FUN_1410b6e20(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* FUN_140eca360(TargetObject* self, void* param_rdx, void* param_r8) {
    float result_xmm0 = FUN_1410b6e20(param_rdx, param_r8);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_140eca360

// @f4 0x140eca390
namespace f4m_140eca390 {
extern "C" {
    float FUN_1410b6b10(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* FUN_140eca390(TargetObject* self, void* param_rdx, void* param_r8) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = FUN_1410b6b10(param_rax, param_r8);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_140eca390

// @f4 0x140eca730
namespace f4m_140eca730 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);

class BSString {
public:
  char *data;
  unsigned short length, capacity;
  BSString() : data(0), length(0), capacity(0) {}
};
extern int FormatBSString(BSString *, const char *, ...);
extern const char *DAT_14372f098;
extern const char *DAT_14372ee88;
class MagicItem;
class MagicTarget {};
struct PlayerCharacter {
  char referenceState[0x110];
  MagicTarget magicTarget;
};
extern PlayerCharacter *DAT_145aa4388;
extern bool FUN_140c6b9b0(MagicTarget *, MagicItem *);
extern void FUN_1412be320(const char *);
extern const char *FUN_1401599b0(const MagicItem *);
extern void FUN_140ae1e90(const char *, const char *, bool, bool);

enum VisitAction { Stop, Continue };
struct WornOffChem {
  VisitAction operator()(MagicItem *item, bool &remove) const {
    remove = !FUN_140c6b9b0(&DAT_145aa4388->magicTarget, item);
    return Continue;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[N];
  };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  struct Iterator {
    T *current;
    Iterator(BSTArray &array, unsigned index) {
      current = !array.size ? 0
                            : (array.local ? reinterpret_cast<T *>(array.buffer)
                                           : static_cast<T *>(array.heap)) +
                                  index;
    }
    Iterator(const Iterator &other) : current(other.current) {}
    ~Iterator() {}
    Iterator &operator=(const Iterator &rhs) {
      if (this != &rhs)
        current = rhs.current;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
  };

public:
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140eca730
template <>
template <>
void BSTArray<MagicItem *, BSTSmallArrayHeapAllocator<32>>::ConditionalRemove<
    WornOffChem>(const WornOffChem &aFunctor, bool abRemoveFast) {
  VisitAction action = Continue;
  Iterator it(*this, 0);
  while (it != Iterator(*this, size) && action == Continue) {
    MagicItem *item = *it.current;
    bool remove;
    action = aFunctor(item, remove);
    if (remove) {
      {
        FUN_1412be320("UIHealthChemsWearOff");
        BSString message;
        const char *name = FUN_1401599b0(item);
        FormatBSString(&message, DAT_14372ee88,
                       name && *name ? name : DAT_14372f098);
        char *text = message.data;
        FUN_140ae1e90(text ? text : "", 0, true, true);
        if (text) {
          if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
          DAT_1438cc980.Deallocate(text, false);
          message.data = 0;
        }
      }
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(
            it.current - (local ? reinterpret_cast<MagicItem **>(buffer)
                                : static_cast<MagicItem **>(heap)));
        unsigned after = size - index - 1;
        unsigned moved = after < 1 ? after : 1;
        unsigned source = size - moved;
        MoveItems((local ? reinterpret_cast<MagicItem **>(buffer)
                         : static_cast<MagicItem **>(heap)),
                  index, source, moved, sizeof(MagicItem *));
        --size;
        it = Iterator(*this, index);
      } else {
        unsigned index = static_cast<unsigned>(
            it.current - (local ? reinterpret_cast<MagicItem **>(buffer)
                                : static_cast<MagicItem **>(heap)));
        if (size == 1) {
          if ((local ? reinterpret_cast<MagicItem **>(buffer)
                     : static_cast<MagicItem **>(heap)))
            size = 0;
        } else {
          unsigned remaining = size - index - 1;
          MoveItems((local ? reinterpret_cast<MagicItem **>(buffer)
                           : static_cast<MagicItem **>(heap)),
                    index, index + 1, remaining, sizeof(MagicItem *));
          --size;
        }
        it = Iterator(*this, index);
      }
    } else {
      ++it.current;
    }
  }
}
}   // namespace f4m_140eca730

// @f4 0x140ecab10
namespace f4m_140ecab10 {
struct Elem_140ecab10 {
    uint64_t words[2];
};

extern "C" bool FUN_1405686b0(Elem_140ecab10* item);

struct Array_140ecab10 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140ecab10* Data() const { return static_cast<Elem_140ecab10*>(data); }

    Elem_140ecab10* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem_140ecab10));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem_140ecab10* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140ecab10));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_140ecab10 {
    Elem_140ecab10* ptr;
    EndIter_140ecab10(const Array_140ecab10* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_140ecab10() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x140ecab10
void Array_140ecab10::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    Elem_140ecab10* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_140ecab10(this).ptr && result == 1) {
        bool removeItem = !FUN_1405686b0(it);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140ecab10

// @f4 0x140ecac60
namespace f4m_140ecac60 {
struct ScatterTableEntry140ecac60
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140ecac60* next;
};

struct ScatterTable140ecac60
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140ecac60* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140ecac60(ScatterTable140ecac60* table, ScatterTableEntry140ecac60* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140ecac60* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140ecac60* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140ecac60* next = entry->next;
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
}   // namespace f4m_140ecac60

// @f4 0x140ecad30
namespace f4m_140ecad30 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140ecad30(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140ecad30

// @f4 0x140ecae00
namespace f4m_140ecae00 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_140edeab0(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_140ecae00(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_140edeab0(entry, 0);
                    } else {
                        FUN_140edeab0(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140ecae00

// @f4 0x140ecaef0
namespace f4m_140ecaef0 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_140edeab0(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_140ecaef0(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_140edeab0(entry, 0);
                    } else {
                        FUN_140edeab0(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140ecaef0
