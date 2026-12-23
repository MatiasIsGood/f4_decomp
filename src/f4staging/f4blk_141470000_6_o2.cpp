// src/f4staging/f4blk_141470000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x141476030
namespace f4m_141476030 {
extern "C" void FUN_141476880(void* self, void* desc, uint8_t flag);

struct Desc_141476030 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void FUN_141476030(void* self, void* arg)
{
    Desc_141476030 desc;
    void* a = *reinterpret_cast<void**>(self);
    desc.unk00 = a;
    desc.unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a) + 8);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    desc.unk10 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x10);
    void* target = *reinterpret_cast<void**>(arg);
    FUN_141476880(reinterpret_cast<uint8_t*>(target) + 8, &desc, 1);
}
}   // namespace f4m_141476030

// @f4 0x141476080
namespace f4m_141476080 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void FUN_140550b00(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void FUN_141476080(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sTracked stat events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_141476080

// @f4 0x141476110
namespace f4m_141476110 {
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_141475890(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142c4bb83[];

uint32_t FUN_141476110(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = FUN_141b41fe0(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x40);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg3);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
        FUN_141475890(value7, (value5 != 0) ? value5 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), callResult1, value8, value6, value4);
        return 1;
    }
    return 1;
}
}   // namespace f4m_141476110

// @f4 0x141476190
namespace f4m_141476190 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141476190(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141476190

// @f4 0x141476210
namespace f4m_141476210 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141476210(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141476210

// @f4 0x1414762a0
namespace f4m_1414762a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1414762a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1414762a0

// @f4 0x1414762f0
namespace f4m_1414762f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1414762f0(ManagedObject* const& object)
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
}   // namespace f4m_1414762f0

// @f4 0x141476370
namespace f4m_141476370 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141476370(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141476370

// @f4 0x141476390
namespace f4m_141476390 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_141476390(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141476390

// @f4 0x1414763f0
namespace f4m_1414763f0 {
bool FUN_141475dc0(void* a);
bool FUN_141475460(void* a, void* b, void* c, void* d);
bool FUN_141475550(void* a);

struct ValidationVisitor_1414763f0
{
    uint8_t* result;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

uint32_t FUN_1414763f0(ValidationVisitor_1414763f0* visitor, void* unused, void** item)
{
    *visitor->result = (*visitor->result != 0 && FUN_141475dc0(visitor->unk08)) ? 1 : 0;
    if (*item) {
        *visitor->result = (*visitor->result != 0 && FUN_141475460(*item, visitor->unk10, visitor->unk18, visitor->unk20)) ? 1 : 0;
    } else {
        *visitor->result = (*visitor->result != 0 && FUN_141475550(visitor->unk20)) ? 1 : 0;
    }
    return *visitor->result != 0;
}
}   // namespace f4m_1414763f0

// @f4 0x141476a40
namespace f4m_141476a40 {
// Removes the first entry of a keyed list whose object matches, keeping the order or swapping the last entry in.

// A reference-counted object; the class is not identified yet.
class Unknown141476a40Object;

int FUN_1426ed210(Unknown141476a40Object* object);
void FUN_1426ebfa0(Unknown141476a40Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown141476a40Object.
class Unknown141476a40Ref {
public:
    ~Unknown141476a40Ref()
    {
        Unknown141476a40Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown141476a40Object* object;
};

struct Unknown141476a40Entry
{
    Unknown141476a40Ref key;
    uint64_t value;
};

struct Unknown141476a40Iterator
{
    Unknown141476a40Iterator(Unknown141476a40Entry* data, uint32_t size, uint32_t index) : ptr(size == 0 ? 0 : data + index) {}
    ~Unknown141476a40Iterator() {}

    bool operator!=(const Unknown141476a40Iterator& other) const { return ptr != other.ptr; }
    Unknown141476a40Iterator& operator++()
    {
        ++ptr;
        return *this;
    }

    Unknown141476a40Entry* ptr;
};

class Unknown141476a40List
{
public:
    void FUN_141476a40(const Unknown141476a40Ref* const& key, bool unordered);

    Unknown141476a40Entry* Data() { return static_cast<Unknown141476a40Entry*>(allocator.data); }

    void FUN_141479820(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void Unknown141476a40List::FUN_141476a40(const Unknown141476a40Ref* const& key, bool unordered)
{
    Unknown141476a40Iterator it(Data(), base.size, 0);
    int searching = 1;
    for (; it != Unknown141476a40Iterator(Data(), base.size, base.size) && searching == 1;) {
        bool found = it.ptr->key.object == key->object;
        searching = !found;
        if (found) {
            if (unordered) {
                uint32_t index = (uint32_t)(it.ptr - Data());
                uint32_t count = base.size - index - 1;
                uint32_t moved = count < 1 ? count : 1;
                Data()[index].~Unknown141476a40Entry();
                base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(Unknown141476a40Entry));
                --base.size;
                it = Unknown141476a40Iterator(Data(), base.size, index);
            } else {
                uint32_t index = (uint32_t)(it.ptr - Data());
                FUN_141479820(index, 1);
                it = Unknown141476a40Iterator(Data(), base.size, index);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_141476a40

// @f4 0x141476d30
namespace f4m_141476d30 {
namespace GameScript {
namespace Internal {
struct StatsEventList {
  long references;
  unsigned pad04;
  char registrations[0x10];
  unsigned size;
};
} // namespace Internal
} // namespace GameScript
using GameScript::Internal::StatsEventList;
struct Entry {
  BSFixedString key;
  StatsEventList *value;
  Entry *next;
};
extern void FUN_141476a40(void *, const unsigned __int64 &, bool);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern void FUN_141b41ed0(BSFixedString *, const BSFixedString &);
extern void FUN_141b41e60(BSFixedString *);
extern void FUN_1414797b0(StatsEventList *);
struct UnregisterFilter {
  unsigned __int64 handle;
  bool Unregister(StatsEventList *const &aspList) const {
    unsigned __int64 uiHandle = handle;
    FUN_141476a40(aspList->registrations, uiHandle, true);
    return aspList->size == 0;
  }
  bool operator()(const BSFixedString &, StatsEventList *const &aspList) const {
    bool bremove = !aspList;
    if (!bremove)
      bremove = Unregister(aspList);
    return bremove;
  }
};
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class StatsEventTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x141476d30
void FUN_141476d30(StatsEventTable *table, const UnregisterFilter &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(curr->key.pData), 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            FUN_141b41ed0(&curr->key, next->key);
            StatsEventList *replacement = next->value;
            StatsEventList *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              FUN_1414797b0(old);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          FUN_1414797b0(removed->value);
          FUN_141b41e60(&removed->key);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_141476d30

// @f4 0x141476fd0
namespace f4m_141476fd0 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_141476fd0(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_141476fd0
