// src/f4staging/f4blk_140040000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x140041080
namespace f4m_140041080 {
void* FUN_140152c90(uint32_t formId);

// Packed record list held by the owner: a payload pointer and a byte length, with
// a trailer past the payload that carries the record count in its low bits.
struct RecordTable_140041080 {
    uint8_t* payload;   // 0x00
    uint32_t length;    // 0x08
    uint32_t unk0c;     // 0x0c
};

// One 8-byte record of the list.
struct TableEntry_140041080 {
    uint32_t formId;    // 0x00
    uint32_t unk04;     // 0x04
};

struct Accum_140041080 {
    int* total;         // 0x00
    void* unk08;        // 0x08
    void* unk10;        // 0x10
    uint8_t* unk18;     // 0x18
};

struct FormRecord_140041080 {
    void* unk00;        // 0x00
    void* unk08;        // 0x08
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    uint16_t unk18;     // 0x18
    uint8_t formType;   // 0x1a
};

struct TableOwner_140041080 {
    void* unk00;          // 0x00
    void* unk08;          // 0x08
    void* unk10;          // 0x10
    RecordTable_140041080* table;   // 0x18
};

int FUN_1402f2cd0(FormRecord_140041080* record, void* a, void* b, uint32_t c);

void FUN_140041080(void* object, void* contextPtr)
{
    TableOwner_140041080* owner = (TableOwner_140041080*)object;
    Accum_140041080** context = (Accum_140041080**)contextPtr;
    RecordTable_140041080* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140041080* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140041080*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_140041080* entry = &entries[index];
        FormRecord_140041080* record = (FormRecord_140041080*)FUN_140152c90(entry->formId);
        if (record != 0 && record->formType == 0x90)
        {
            Accum_140041080* acc = *context;
            *acc->total += FUN_1402f2cd0(record, acc->unk08, acc->unk10, *acc->unk18);
        }
    }
}
}   // namespace f4m_140041080

// @f4 0x140041150
namespace f4m_140041150 {
extern "C" {
const uint8_t* FUN_140152c90(uint32_t formID);
int FUN_14003e220(void* visitor, const uint8_t* form, const uint8_t* entry);
}

// src: supplied disassembly
void VisitPackedFormEntries(const uint8_t* self, void** visitor)
{
    const uint8_t* table = *reinterpret_cast<const uint8_t* const*>(self + 0x18);
    if (!table)
        return;

    const uint8_t* base = *reinterpret_cast<const uint8_t* const*>(table);
    const uint8_t* entry;
    uint32_t count;

    if (base) {
        uintptr_t address = reinterpret_cast<uintptr_t>(base)
            + *reinterpret_cast<const uint32_t*>(table + 8);
        if (address) {
            const uint8_t* record = reinterpret_cast<const uint8_t*>(address);
            uint32_t offset = 0;
            uint32_t depth = 0;

            do {
                uint8_t tag = record[3];
                if (tag == 0) {
                    uint32_t descriptor = *reinterpret_cast<const uint32_t*>(record);
                    entry = base + offset;
                    count = (descriptor >> 3) & 0x1fffff;
                    goto visit;
                }
                if (tag == 0xff)
                    break;

                uint32_t displacement = *reinterpret_cast<const uint32_t*>(record);
                ++depth;
                record += 4;
                offset += displacement & 0xffffff;
            } while (depth < 1);
        }
    }

    entry = 0;
    count = 0;

visit:
    for (uint32_t index = 0; index < count; ++index, entry += 8) {
        const uint8_t* form = FUN_140152c90(*reinterpret_cast<const uint32_t*>(entry));
        if (form && form[0x1a] == 0x90 && !FUN_14003e220(*visitor, form, entry))
            break;
    }
}
}   // namespace f4m_140041150

// @f4 0x140041220
namespace f4m_140041220 {
// One packed record: a key and a flag byte.
struct KeyedEntry {
    uint32_t key;
    uint16_t unk04;
    uint8_t flag;
    uint8_t unk07;
};

// Header in front of each section of a packed block: byte size and section type (0xFF ends the list).
struct SectionHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// The entries of one section.
struct EntryRange {
    EntryRange(KeyedEntry* entries, uint32_t entryCount) : data(entries), count(entryCount) {}

    KeyedEntry* data;
    uint32_t count;
};

// A packed block of sections.
struct SectionBlock {
    static const uint32_t kSectionCount = 1;

    uint8_t* data;
    uint32_t offset;

    EntryRange GetEntries() const
    {
        if (data) {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(data + offset);
            if (header) {
                uint32_t position = 0;
                for (uint32_t i = 0; i < kSectionCount; ++i) {
                    if (header->type == 0)
                        return EntryRange(reinterpret_cast<KeyedEntry*>(data + position), header->size / sizeof(KeyedEntry));
                    if (header->type == 0xFF)
                        break;
                    position += header->size;
                    ++header;
                }
            }
        }
        return EntryRange(0, 0);
    }
};

// The key to look for and the flag to give it.
struct FlagUpdate {
    const uint32_t* key;
    const uint8_t* flag;

    bool operator()(KeyedEntry& entry) const
    {
        if (entry.key == *key) {
            entry.flag = *flag;
            return true;
        }
        return false;
    }
};

struct EntryOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    SectionBlock* block;

    void FUN_140041220(const FlagUpdate& update);
};

// Visits the block's entries until the update finds the entry whose key matches and sets its flag byte.
void EntryOwner::FUN_140041220(const FlagUpdate& update)
{
    if (block) {
        EntryRange range = block->GetEntries();
        KeyedEntry* entry = range.data;
        for (uint32_t i = 0; i < range.count; ++i) {
            if (update(*entry))
                break;
            ++entry;
        }
    }
}
}   // namespace f4m_140041220

// @f4 0x1400412b0
namespace f4m_1400412b0 {
struct RecordTable_1400412b0 {
    uint8_t* payload;
    uint32_t length;
    uint32_t unk0c;
};

struct TableEntry_1400412b0 {
    uint32_t formId;
    uint8_t unk04;
};

struct FormRecord_1400412b0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

struct Context_1400412b0 {
    int* total;
    void* unk08;
};

struct TableOwner_1400412b0 {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable_1400412b0* table;
};

extern "C" char DAT_142c4bde0[];
void* FUN_140152c90(uint32_t);
extern "C" int FUN_1402f3290(FormRecord_1400412b0* record, void* value, void* text);

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

void FUN_1400412b0(void* object, void* contextPtr)
{
    TableOwner_1400412b0* owner = (TableOwner_1400412b0*)object;
    Context_1400412b0** context = (Context_1400412b0**)contextPtr;
    RecordTable_1400412b0* table = owner->table;
    if (table == 0)
        return;

    TableEntry_1400412b0* entries = 0;
    uint32_t count = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1400412b0*)(payload + offset);
                    count &= 0x1fffff;
                    goto processEntries;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

processEntries:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_1400412b0* entry = &entries[index];
        FormRecord_1400412b0* record = (FormRecord_1400412b0*)FUN_140152c90(entry->formId);
        if (record == 0 || record->formType != 0x90)
            continue;

        Context_1400412b0* state = *context;
        uint8_t textIndex = entry->unk04;
        void* text = 0;
        void* value = state->unk08;
        if (textIndex != 0)
        {
            char buffer[8];
            FormatTextBuffer(buffer, 8, DAT_142c4bde0, textIndex);
            text = buffer;
        }
        int result = FUN_1402f3290(record, value, text);
        *state->total += result;
    }
}
}   // namespace f4m_1400412b0

// @f4 0x1400413d0
namespace f4m_1400413d0 {
struct TESForm
{
	void* unk00;        // 00
	void* unk08;        // 08
	uint32_t m_flags;   // 10
	uint32_t m_formID;  // 14
	uint16_t unk18;     // 18
	uint8_t m_formType; // 1A

	bool IsFlagged() const { return (m_flags >> 7) & 1; }
};

TESForm* FUN_140152c90(uint32_t a_formID);

struct EntryTarget;
int FUN_14003e7f0(EntryTarget* a_target, TESForm* a_form, uint16_t a_level, uint8_t a_count);

// One entry of the chunk: a form ID and three bytes.
struct ChunkEntry
{
	uint32_t m_formID;   // 0
	uint8_t m_level;     // 4
	uint8_t m_count;     // 5
	uint8_t m_disabled;  // 6
	uint8_t m_pad7;      // 7
};

// A packed block of chunks: the chunk data first, then one 32-bit header per chunk (low 24 bits the chunk's size,
// bits 3-23 its entry count, the top byte its type; type 0xFF ends the list).
struct ChunkBlock
{
	// The chunk of type 0 and its entry count, or none.
	uint32_t GetEntries(ChunkEntry*& a_entries) const
	{
		if (m_base) {
			const uint32_t* header = reinterpret_cast<const uint32_t*>(m_base + m_headerOffset);
			if (header) {
				uint32_t offset = 0;
				for (uint32_t i = 0; i < 1; ++i, ++header) {
					uint8_t type = reinterpret_cast<const uint8_t*>(header)[3];
					if (type == 0) {
						a_entries = reinterpret_cast<ChunkEntry*>(m_base + offset);
						return (*header >> 3) & 0x1FFFFF;
					}
					if (type == 0xFF) {
						break;
					}
					offset += *header & 0xFFFFFF;
				}
			}
		}
		a_entries = 0;
		return 0;
	}

	char* m_base;             // 00
	uint32_t m_headerOffset;  // 08
};

struct EntryVisitorState
{
	bool* m_skipFlagged;    // 00
	EntryTarget* m_target;  // 08
};

struct EntryVisitor
{
	EntryVisitorState* m_state;  // 00
};

struct ChunkOwner
{
	void FUN_1400413d0(EntryVisitor& a_visitor);

	void* unk00;           // 00
	void* unk08;           // 08
	void* unk10;           // 10
	ChunkBlock* m_chunks;  // 18
};

void ChunkOwner::FUN_1400413d0(EntryVisitor& a_visitor)
{
	ChunkBlock* block = m_chunks;
	if (!block) {
		return;
	}

	ChunkEntry* entries;
	uint32_t count = block->GetEntries(entries);

	for (uint32_t i = 0; i < count; ++i) {
		ChunkEntry& entry = entries[i];
		TESForm* form = FUN_140152c90(entry.m_formID);
		if (form && form->m_formType == 0x90) {
			EntryVisitorState* state = a_visitor.m_state;
			if (!entry.m_disabled && (!*state->m_skipFlagged || !form->IsFlagged())) {
				if (!FUN_14003e7f0(state->m_target, form, entry.m_level, entry.m_count)) {
					return;
				}
			}
		}
	}
}
}   // namespace f4m_1400413d0

// @f4 0x140041590
namespace f4m_140041590 {
extern "C" void FUN_140053080(void* entry, void* arg2, void* arg3, void* context, void* arg5);

void FUN_00000000(void* self, void*** context)
{
    unsigned char* object = static_cast<unsigned char*>(self);
    uint32_t* count = reinterpret_cast<uint32_t*>(object + 0x340);
    void** entries = reinterpret_cast<void**>(object + 8);
    uint32_t index = *count;

    if (index != 0) {
        --index;
        while (index != 0) {
            --index;
            FUN_140053080(entries[index], 0, 0, **context, 0);
        }

        for (index = 0; index < *count; ++index) {
            FUN_140053080(entries[index], 0, 0, **context, 0);
        }
    }
}
}   // namespace f4m_140041590

// @f4 0x140041630
namespace f4m_140041630 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_140041630(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140041630

// @f4 0x1400417d0
namespace f4m_1400417d0 {
// Clears a hash map's buckets: runs the entry callback on every chained entry,
// then frees the bucket block when asked to.
// src: reasoned name (hash map clear)

struct MapEntry {
    void* key;       // 0x00
    void* value;     // 0x08
    MapEntry* next;  // 0x10
};

struct HashMap {
    uint32_t unk00;     // 0x00
    uint32_t count;     // 0x04
    uint32_t unk08;     // 0x08
    uint32_t unk0c;     // 0x0c
    uint32_t unk10;     // 0x10
    uint32_t unk14;     // 0x14
    void* allocator;    // 0x18
    MapEntry* buckets;  // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_1400417d0(HashMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1400417d0

// @f4 0x140041870
namespace f4m_140041870 {
// Ordered erase: finds the first element equal to the value, then shifts the
// rest down by one and shrinks the array.
// src: reasoned name (ordered erase by value)

struct PointerList {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

bool FUN_140041870(PointerList* list, void** value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<void**>(list->allocator.data)[i] == *value)
            index = i;
    }

    if (index != ~0u) {
        if (list->base.size == 1) {
            if (list->allocator.data != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(list->allocator.data, index, index + 1,
                                 list->base.size - index - 1, sizeof(void*));
            --list->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace f4m_140041870

// @f4 0x140041920
namespace f4m_140041920 {
// Ordered erase: finds the first element equal to the value, then shifts the
// rest down by one and shrinks the array.
// src: reasoned name (ordered erase by value)

struct PointerList_140041920 {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

bool FUN_140041920(PointerList_140041920* list, void** value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<void**>(list->allocator.data)[i] == *value)
            index = i;
    }

    if (index != ~0u) {
        if (list->base.size == 1) {
            if (list->allocator.data != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(list->allocator.data, index, index + 1,
                                 list->base.size - index - 1, sizeof(void*));
            --list->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace f4m_140041920

// @f4 0x1400419d0
namespace f4m_1400419d0 {
void FUN_140d0a110(void*, uint32_t);

struct S {
    char pad[8];
    char* data;
    uint32_t cap;
    uint32_t pos;
};

void FUN_1400419d0(S* self, uint8_t v)
{
    uint32_t pos = self->pos;
    uint32_t n = pos + 1;
    if (n > self->cap)
        FUN_140d0a110(self, n);
    uint32_t p = self->pos;
    char* data = self->data;
    *(uint8_t*)(p + data) = v;
    self->pos = n;
}
}   // namespace f4m_1400419d0

// @f4 0x140041a20
namespace f4m_140041a20 {
struct ByteBuffer
{
    void* allocator;
    uint8_t* data;
    uint32_t capacity;
    uint32_t length;
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t capacity);

void FUN_140041a20(ByteBuffer* buffer, uint16_t value)
{
    const uint32_t newLength = buffer->length + sizeof(value);
    if (newLength > buffer->capacity)
        FUN_140d0a110(buffer, newLength);
    memcpy(buffer->data + buffer->length, &value, sizeof(value));
    buffer->length = newLength;
}
}   // namespace f4m_140041a20

// @f4 0x140041a70
namespace f4m_140041a70 {
// A growable byte buffer: makes room for one more 32-bit word and stores it.
// src: reasoned name (byte buffer writer)

struct ByteBuffer {
    void* vtable;        // 0x00
    char* data;          // 0x08
    uint32_t size;       // 0x10
    uint32_t position;   // 0x14
};

void FUN_140d0a110(ByteBuffer* buffer, uint32_t newSize);

void FUN_140041a70(ByteBuffer* buffer, uint32_t value)
{
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        FUN_140d0a110(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
}
}   // namespace f4m_140041a70

// @f4 0x140041ac0
namespace f4m_140041ac0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140043780(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140041ac0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140041ac0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140043780(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140041ac0

// @f4 0x140041c30
namespace f4m_140041c30 {
struct Key;
struct Value;
struct HashEntry;

struct HashTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, const Key* key, uint32_t seed);
bool FUN_140041ac0(HashTable* table, HashEntry* entries, uint32_t hash,
                   const Key* const& key, Value* const& value, HashEntry** inserted);
void FUN_140043dc0(HashTable* table);

inline uint32_t HashKey(const Key* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

bool FUN_140041c30(HashTable* table, const Key* const& key, Value* const& value, HashEntry** inserted)
{
    const uint32_t hash = HashKey(key);
    bool success = FUN_140041ac0(table, table->entries, hash, key, value, inserted);
    while (!success)
    {
        FUN_140043dc0(table);
        success = FUN_140041ac0(table, table->entries, hash, key, value, inserted);
    }
    return success;
}
}   // namespace f4m_140041c30

// @f4 0x140041d40
namespace f4m_140041d40 {
void* FUN_141b10d00(BSTArrayBase* base);

// A collection: two pointer members, a counter, and an element array whose
// count lives in its BSTArrayBase.
struct Holder
{
    void* data;         // 0x00
    void** items;       // 0x08
    uint32_t count;     // 0x10
    uint32_t unk14;     // 0x14
    BSTArrayBase base;  // 0x18
};

Holder* FUN_140041d40(Holder* self)
{
    self->data = 0;
    self->items = 0;
    self->count = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140041d40

// @f4 0x140041d70
namespace f4m_140041d70 {
void* FUN_141b10d00(BSTArrayBase* base);

// An object owning a dynamic array: a pointer, the array's allocator block and
// its element count.
struct ListOwner
{
    void* unk00;                       // 0x00
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

ListOwner* FUN_140041d70(ListOwner* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140041d70

// @f4 0x140041da0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140041da0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140041da0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140041da0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140041e10
namespace f4m_140041e10 {
class BSScrapArrayAllocator
{
public:
    void* heap;
    void* storage;
    uint32_t capacity;

};

template <class Allocator>
struct BSTArrayAllocatorFunctor
{
    virtual bool Reserve(uint32_t capacity, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* storage) : allocator(storage) {}
};

struct ArrayCount
{
    uint32_t count;
};

struct ScrapPointerArray : BSScrapArrayAllocator
{
    ArrayCount size;
    ScrapPointerArray* FUN_140041e10(uint32_t capacity);
};

ArrayCount* FUN_141b10d00(ArrayCount* size);
bool FUN_141b10d50(ArrayCount* size, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                  uint32_t capacity, uint32_t elementSize);

ScrapPointerArray* ScrapPointerArray::FUN_140041e10(uint32_t capacity)
{
    heap = 0;
    storage = 0;
    this->capacity = 0;
    FUN_141b10d00(&size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> reserve(this);
    FUN_141b10d50(&size, &reserve, capacity, sizeof(void*));
    return this;
}
}   // namespace f4m_140041e10

// @f4 0x140041e80
namespace f4m_140041e80 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140041e80 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140041e80* FUN_140041e80();
};

extern void FUN_141b10d00(void*);

Cls140041e80* Cls140041e80::FUN_140041e80()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140041e80

// @f4 0x140041eb0
namespace f4m_140041eb0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_140041eb0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140041eb0

// @f4 0x140041ee0
namespace f4m_140041ee0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140041ee0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140041ee0* FUN_140041ee0();
};

extern void FUN_141b10d00(void*);

Cls140041ee0* Cls140041ee0::FUN_140041ee0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140041ee0

// @f4 0x140041f10
namespace f4m_140041f10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140041f10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140041f10* FUN_140041f10();
};

extern void FUN_141b10d00(void*);

Cls140041f10* Cls140041f10::FUN_140041f10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140041f10

// @f4 0x140041f40
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140041f40 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140041f40(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140041f40
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140041fb0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140041fb0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_140041fb0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140041fb0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
