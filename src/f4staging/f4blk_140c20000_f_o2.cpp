// src/f4staging/f4blk_140c20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140c2f0c0
namespace f4m_140c2f0c0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140c2f990(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140c2f0c0();
};

void BSTScatterTable::FUN_140c2f0c0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140c2f990(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c2f0c0

// @f4 0x140c2f1d0
namespace f4m_140c2f1d0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c2f1d0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140c2f1d0* next;
};

struct Table_FUN_140c2f1d0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c2f1d0* entries;
};

void FUN_140c2fae0(Table_FUN_140c2f1d0* table, Entry_FUN_140c2f1d0* entries, unsigned int hash, Entry_FUN_140c2f1d0* source);

void FUN_140c2f1d0(Table_FUN_140c2f1d0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c2f1d0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c2f1d0* entries = (Entry_FUN_140c2f1d0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c2f1d0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c2f1d0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140c2fae0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c2f1d0

// @f4 0x140c2f2e0
namespace f4m_140c2f2e0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c2f2e0
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140c2f2e0* next;
};

struct Table_FUN_140c2f2e0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c2f2e0* entries;
};

void FUN_140c2fc30(Table_FUN_140c2f2e0* table, Entry_FUN_140c2f2e0* entries, unsigned int hash, Entry_FUN_140c2f2e0* source);

void FUN_140c2f2e0(Table_FUN_140c2f2e0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c2f2e0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c2f2e0* entries = (Entry_FUN_140c2f2e0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c2f2e0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c2f2e0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140c2fc30(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c2f2e0

// @f4 0x140c2f3f0
namespace f4m_140c2f3f0 {
void FUN_140c2f410(void*, void*);

void* FUN_140c2f3f0(void* apArg1, void* apArg2)
{
    FUN_140c2f410(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_140c2f3f0

// @f4 0x140c2f410
namespace f4m_140c2f410 {
// One 0x18-byte entry of the table's bucket chains: key, value and chain link.
// src: reasoned name (same layout as the solved table helpers)
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t pad04;
    uint64_t value;      // +0x08
    HashEntry* next;     // +0x10
};

// The scatter table: bucket count at +0x04, free count at +0x08, chain end at
// +0x10 and the bucket array at +0x20.  src: reasoned name
struct HashTable {
    uint32_t pad000;
    uint32_t bucketCount;  // +0x04
    uint32_t freeCount;    // +0x08
    uint32_t pad00c;
    HashEntry* chainEnd;   // +0x10
    uint64_t pad018;
    HashEntry* buckets;    // +0x20
};

// A scatter-table iterator: the current entry and the end of the array.
// src: reasoned name
struct Iterator {
    HashEntry* node;   // +0x00
    HashEntry* end;    // +0x08
};

extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Erases the iterator's entry and returns the iterator to the next used slot.
// src: reasoned name
Iterator* FUN_140c2f410(HashTable* self, Iterator* out, Iterator* in)
{
    HashEntry* entry = in->node;

    if (entry != NULL)
    {
        HashEntry* next = entry->next;
        if (next != NULL)
        {
            HashEntry* freed;
            if (next == self->chainEnd)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);

                HashEntry* home = &self->buckets[hash & (self->bucketCount - 1)];
                if (home != entry)
                {
                    HashEntry* prev = home;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = self->chainEnd;
                }

                freed = entry;
                ++entry;
            }
            else
            {
                entry->key = next->key;
                entry->value = next->value;
                entry->next = next->next;
                freed = next;
                if (next < entry)
                    ++entry;
            }

            freed->next = NULL;
            ++self->freeCount;
        }

        for (;;)
        {
            bool stop = entry >= in->end || entry->next != NULL;
            if (stop)
                break;
            ++entry;
        }
    }

    out->end = in->end;
    out->node = entry;
    return out;
}
}   // namespace f4m_140c2f410

// @f4 0x140c2f510
namespace f4m_140c2f510 {
void FUN_140c2f510(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140c2f510

// @f4 0x140c2f570
namespace f4m_140c2f570 {
void FUN_140c2f570(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140c2f570

// @f4 0x140c2f620
namespace f4m_140c2f620 {
extern unsigned char DAT_142c4bb83[];

void* FUN_141489c30(void* output, void** source);
void FUN_14148aae0(void* object, void* value);

struct Holder
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Output
{
    uint8_t unknown000[0x30];
};

void FUN_140c2f620(Holder* object, void* destination)
{
    Output output;
    void* source = object->value;
    void* chosen = DAT_142c4bb83;
    if (source != nullptr)
        chosen = source;
    void* value = FUN_141489c30(&output, &chosen);
    FUN_14148aae0(destination, value);
}
}   // namespace f4m_140c2f620

// @f4 0x140c2f660
namespace f4m_140c2f660 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t FUN_1401b2eb0(void* data);
void* FUN_1401b2e10(void* data);
void FUN_141b0cae0(void* source, void* data, uint32_t count);

void FUN_140c2f660(ObjectData* object, void* source)
{
    uint32_t count = FUN_1401b2eb0(&object->unknown018);
    void* data = FUN_1401b2e10(&object->unknown018);
    FUN_141b0cae0(source, data, count);
}
}   // namespace f4m_140c2f660

// @f4 0x140c2f6b0
namespace f4m_140c2f6b0 {
// Builds a value from the localized text of the owner's name string and hands it to the output.
namespace detail
{
    template <class CharT, bool CaseInsensitive>
    class BSFixedString
    {
    public:
        const CharT* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& a_id);

struct TextValue
{
    const char* text;
    unsigned long long length;
    unsigned long long capacity;
    unsigned long long flags;
    unsigned long long owner;
    unsigned long long extra;
};

TextValue* FUN_141489c30(TextValue* a_this, const char* const* a_text);
void FUN_14148aae0(void* a_out, TextValue* a_value);

struct NamedEntry
{
    void* vtable;
    unsigned long long formFlags;
    unsigned long long formID;
    detail::BSFixedString<char, true> name;
};

void FUN_140c2f6b0(NamedEntry* a_this, void* a_out)
{
    const char* text = GetTextAfterLocalizationId_1401b2e10(a_this->name);
    TextValue value;
    FUN_14148aae0(a_out, FUN_141489c30(&value, &text));
}
}   // namespace f4m_140c2f6b0

// @f4 0x140c2f710
namespace f4m_140c2f710 {
struct Source
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct Local
{
    uint8_t unknown000[0x30];
};

void* FUN_141489c60(void* destination, uint8_t value);
void FUN_14148aae0(void* object, void* value);

void FUN_140c2f710(Source* source, void* object)
{
    Local local;
    void* value = FUN_141489c60(&local, source->unknown018);
    FUN_14148aae0(object, value);
}
}   // namespace f4m_140c2f710

// @f4 0x140c2f790
namespace f4m_140c2f790 {
extern unsigned char DAT_142c4bb83[];

void* FUN_141489c30(void* output, void** source);
void FUN_14148aae0(void* object, void* value);

struct Holder
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Output
{
    uint8_t unknown000[0x30];
};

void FUN_140c2f790(Holder* object, void* destination)
{
    Output output;
    void* source = object->value;
    void* chosen = DAT_142c4bb83;
    if (source != nullptr)
        chosen = source;
    void* value = FUN_141489c30(&output, &chosen);
    FUN_14148aae0(destination, value);
}
}   // namespace f4m_140c2f790

// @f4 0x140c2f7d0
namespace f4m_140c2f7d0 {
struct ObjectData {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

uint32_t FUN_1401b2eb0(void* data);
void* FUN_1401b2e10(void* data);
void FUN_141b0cae0(void* source, void* data, uint32_t count);

void FUN_140c2f7d0(ObjectData* object, void* source)
{
    uint32_t count = FUN_1401b2eb0(&object->unknown018);
    void* data = FUN_1401b2e10(&object->unknown018);
    FUN_141b0cae0(source, data, count);
}
}   // namespace f4m_140c2f7d0

// @f4 0x140c2f820
namespace f4m_140c2f820 {
// Builds a value from the localized text of the owner's name string and hands it to the output.
namespace detail
{
    template <class CharT, bool CaseInsensitive>
    class BSFixedString
    {
    public:
        const CharT* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& a_id);

struct TextValue_140c2f820
{
    const char* text;
    unsigned long long length;
    unsigned long long capacity;
    unsigned long long flags;
    unsigned long long owner;
    unsigned long long extra;
};

TextValue_140c2f820* FUN_141489c30(TextValue_140c2f820* a_this, const char* const* a_text);
void FUN_14148aae0(void* a_out, TextValue_140c2f820* a_value);

struct NamedEntry
{
    void* vtable;
    unsigned long long formFlags;
    unsigned long long formID;
    detail::BSFixedString<char, true> name;
};

void FUN_140c2f820(NamedEntry* a_this, void* a_out)
{
    const char* text = GetTextAfterLocalizationId_1401b2e10(a_this->name);
    TextValue_140c2f820 value;
    FUN_14148aae0(a_out, FUN_141489c30(&value, &text));
}
}   // namespace f4m_140c2f820

// @f4 0x140c2f860
namespace f4m_140c2f860 {
void FUN_140c47b20(char*);
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c2f860(char* arg0, char* arg1)
{
    FUN_140c47b20(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    FUN_141b0a730(value2, (arg0 + 0x18), 1);
}
}   // namespace f4m_140c2f860

// @f4 0x140c2f8a0
namespace f4m_140c2f8a0 {
extern uint8_t DAT_142c4bb83[];
extern void FUN_140c47b20(void);
extern void FUN_141b0cae0(uint64_t, uint64_t, uint64_t);

void FUN_140c2f8a0(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint8_t *value2;

  FUN_140c47b20();
  if (*(uint16_t *)(argument1 + 0x20) == 0xffff) {
    value1 = 0xffffffffffffffff;
    do {
      value1 = value1 + 1;
    } while (*(char *)(*(int64_t *)(argument1 + 0x18) + value1) != '\0');
  }
  else {
    value1 = (uint64_t)*(uint16_t *)(argument1 + 0x20);
  }
  value2 = (uint8_t *)DAT_142c4bb83;
  if (*(uint8_t **)(argument1 + 0x18) != (uint8_t *)0x0) {
    value2 = *(uint8_t **)(argument1 + 0x18);
  }
  FUN_141b0cae0((uint64_t)(argument2), (uint64_t)(value2), (uint64_t)(value1 & 0xffffffff));
  return;
}
}   // namespace f4m_140c2f8a0

// @f4 0x140c2f910
namespace f4m_140c2f910 {
extern "C" void FUN_140c47b20(void* self);
extern "C" uint32_t FUN_1401b2eb0(const void* str);
extern "C" const char* FUN_1401b2e10(const void* str);
extern "C" void FUN_141b0cae0(void* dst, const char* src, uint32_t len);

struct Cls_140c2f910 {
    uint8_t unk00[0x18];
    uint8_t str18[0x10];
};

extern "C" void FUN_140c2f910(Cls_140c2f910* self, void* dst)
{
    FUN_140c47b20(self);
    uint32_t len = FUN_1401b2eb0(self->str18);
    const char* text = FUN_1401b2e10(self->str18);
    FUN_141b0cae0(dst, text, len);
}
}   // namespace f4m_140c2f910

// @f4 0x140c2f990
namespace f4m_140c2f990 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140c2f990(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140c2e6f0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140c2f990(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140c2e6f0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c2f990

// @f4 0x140c2fae0
namespace f4m_140c2fae0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_140c2e750(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140c2fae0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140c2e750(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140c2fae0

// @f4 0x140c2fc30
namespace f4m_140c2fc30 {
struct SetEntry
{
    uint32_t key;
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

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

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
bool FUN_140c2fc30(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140c2fc30

// @f4 0x140c2fdc0
namespace f4m_140c2fdc0 {
struct HashMap_140c2fdc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140c2acb0(HashMap_140c2fdc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140c2f0c0(HashMap_140c2fdc0* map);

void FUN_140c2fdc0(HashMap_140c2fdc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c2acb0(map, map->entries, keyHash, key, value, &result))
        FUN_140c2f0c0(map);
}
}   // namespace f4m_140c2fdc0

// @f4 0x140c2fe50
namespace f4m_140c2fe50 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c2fe50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140c2ae20(HashMap_140c2fe50* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140c2f1d0(HashMap_140c2fe50* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140c2fe50(HashMap_140c2fe50* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140c2ae20(map, map->entries, hash, key, value, &existed))
    {
        FUN_140c2f1d0(map);
    }
}
}   // namespace f4m_140c2fe50

// @f4 0x140c2fee0
namespace f4m_140c2fee0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c2fee0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140c2af90(HashMap_140c2fee0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140c2f2e0(HashMap_140c2fee0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140c2fee0(HashMap_140c2fee0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140c2af90(map, map->entries, hash, key, value, &existed))
    {
        FUN_140c2f2e0(map);
    }
}
}   // namespace f4m_140c2fee0
