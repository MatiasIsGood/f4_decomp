// src/f4staging/f4blk_140c30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140c320c0
namespace f4m_140c320c0 {
struct UIntArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool empty() const { return base.size == 0; }
    const uint32_t* begin() const { return empty() ? 0 : static_cast<const uint32_t*>(allocator.data); }
    const uint32_t* end() const { return empty() ? 0 : static_cast<const uint32_t*>(allocator.data) + base.size; }
};

struct Archive {
    void* stream;
};

struct Writer {
    Archive* archive;
};

void FUN_141b0a730(void* stream, const void* data, uint32_t length);

uint32_t FUN_140c320c0(const UIntArray* array, Writer* writer)
{
    const uint32_t* begin = array->begin();
    const uint32_t* end = array->end();
    for (const uint32_t* item = begin; item != end; ++item) {
        FUN_141b0a730(writer->archive->stream, item, sizeof(*item));
    }
    return 1;
}
}   // namespace f4m_140c320c0

// @f4 0x140c32140
namespace f4m_140c32140 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_140c31e90(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_140c32140(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_140c31e90(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_140c32140

// @f4 0x140c321e0
namespace f4m_140c321e0 {
struct Entry_140c321e0 {
    uint64_t key;
    struct Obj_140c321e0* val;
    Entry_140c321e0* next;
};

struct Iter_140c321e0 {
    Entry_140c321e0* cur;
    Entry_140c321e0* end;

    Iter_140c321e0(Entry_140c321e0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_140c321e0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_140c321e0* entries;

    Iter_140c321e0 Begin() const {
        return Iter_140c321e0(entries, cap);
    }

    Entry_140c321e0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Obj_140c321e0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Call3(void* arg, bool flag) = 0;
    uint8_t pad08[5];
    uint8_t b0d;
};
struct Visitor_140c321e0 {
    bool* pFlag;
    void* arg;
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c321e0
void Traverse_140c321e0(Table_140c321e0* table, Visitor_140c321e0* vis) {
    Iter_140c321e0 it = table->Begin();
    Entry_140c321e0* end = table->End();
    while (it.cur != end) {
        Obj_140c321e0* obj = it.cur->val;
        bool f = *vis->pFlag;
        if (f || obj->b0d) {
            obj->Call3(vis->arg, f);
        }
        it.Advance();
    }
}
}   // namespace f4m_140c321e0

// @f4 0x140c32290
namespace f4m_140c32290 {
struct _140c32290_Obj {
    void (**vtbl)(...);
    uint32_t pad08;
    uint8_t bFlag;
    void Call8() {
        reinterpret_cast<void (*)(_140c32290_Obj*)>(vtbl[1])(this);
    }
};
struct _140c32290_Entry {
    uint64_t key;
    _140c32290_Obj* val;
    _140c32290_Entry* next;
};

struct _140c32290_Iter {
    _140c32290_Entry* cur;
    _140c32290_Entry* end;

    _140c32290_Iter(_140c32290_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140c32290_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140c32290_Entry* entries;

    _140c32290_Iter Begin() const {
        return _140c32290_Iter(entries, cap);
    }

    _140c32290_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c32290
void _140c32290_TraverseEntries(_140c32290_Table* table) {
    _140c32290_Iter it = table->Begin();
    _140c32290_Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->val->bFlag) {
            it.cur->val->Call8();
        }
        it.Advance();
    }
}
}   // namespace f4m_140c32290

// @f4 0x140c32320
namespace f4m_140c32320 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_140c32320(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140c32320

// @f4 0x140c323e0
namespace f4m_140c323e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140c323e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140c323e0* m_next;     // 10

	ScatterEntry_140c323e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140c323e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_140c32b70(ScatterEntry_140c323e0* a_entry, ScatterEntry_140c323e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140c323e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140c323e0* m_eolPtr;   // 10

	ScatterEntry_140c323e0* FUN_140c32d10(ScatterEntry_140c323e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140c323e0* Find(ScatterEntry_140c323e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140c323e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_140c323e0(ScatterEntry_140c323e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140c323e0::FUN_140c323e0(ScatterEntry_140c323e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140c323e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140c323e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140c323e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140c323e0* freeEntry = FUN_140c32d10(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140c323e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_140c32b70(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140c323e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140c323e0), entry, sizeof(ScatterEntry_140c323e0));
						prev->m_next = freeEntry;
						FUN_140c32b70(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140c323e0

// @f4 0x140c32550
namespace f4m_140c32550 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c32e60(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c323e0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c32550(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c323e0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c32e60(table);
    }
}
}   // namespace f4m_140c32550

// @f4 0x140c32680
namespace f4m_140c32680 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_140c32680(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140c32680

// @f4 0x140c326b0
namespace f4m_140c326b0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_140c326b0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_140c326b0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_140c326b0

// @f4 0x140c32790
namespace f4m_140c32790 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_140c32e20(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_140c32790(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_140c32e20(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140c32790

// @f4 0x140c32930
namespace f4m_140c32930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140c32930(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c32930

// @f4 0x140c32990
namespace f4m_140c32990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyObject;

void FUN_140c31350(PipboyObject* object);  // PipboyObject's destructor

// src: RTTI (slot 0 of PipboyObject's vtable, .?AVPipboyObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyObject* object, unsigned int flags)
{
    FUN_140c31350(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c32990

// @f4 0x140c329f0
namespace f4m_140c329f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c329f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c329f0

// @f4 0x140c32b70
namespace f4m_140c32b70 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_140c32b70(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140c32b70

// @f4 0x140c32bc0
namespace f4m_140c32bc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c32bc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c32bc0

// @f4 0x140c32d10
namespace f4m_140c32d10 {
// BSTScatterTableEntry<BSFixedString, PipboyValue*>: one slot of the hash table.
struct BSFixedStringPipboyValueEntry {
    void* key;
    void* value;
    BSFixedStringPipboyValueEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values PipboyValue*: the counts of a hash table.
struct BSFixedStringPipboyValueEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringPipboyValueEntry* GetNewEntry(BSFixedStringPipboyValueEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringPipboyValueEntry* BSFixedStringPipboyValueEntryKernel::GetNewEntry(BSFixedStringPipboyValueEntry* entries)
{
    BSFixedStringPipboyValueEntry* entry = nullptr;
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
}   // namespace f4m_140c32d10

// @f4 0x140c32d90
namespace f4m_140c32d90 {
unsigned char FUN_140c32d90(void* self)
{
    return 8;
}
}   // namespace f4m_140c32d90

// @f4 0x140c32da0
namespace f4m_140c32da0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_140c32da0(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c32da0

// @f4 0x140c32dc0
namespace f4m_140c32dc0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_140c32dc0(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c32dc0

// @f4 0x140c32de0
namespace f4m_140c32de0 {
extern "C" uint64_t FUN_140c32de0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140c32de0

// @f4 0x140c32e00
namespace f4m_140c32e00 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_140c32e00(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140c32e00

// @f4 0x140c32e20
namespace f4m_140c32e20 {
// Does nothing (an empty override or callback).
void FUN_140c32e20()
{
}
}   // namespace f4m_140c32e20

// @f4 0x140c32e30
namespace f4m_140c32e30 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_140c32e30(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_140c32e30

// @f4 0x140c32e40
namespace f4m_140c32e40 {
struct Record_140c32e40
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_140c32e40(const Record_140c32e40* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140c32e40

// @f4 0x140c32e50
namespace f4m_140c32e50 {
extern char DAT_143785a04;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c32e50() const;
};

const void* BGSProcedureRangeExecState::FUN_140c32e50() const
{
    return &DAT_143785a04;
}
}   // namespace f4m_140c32e50

// @f4 0x140c32e60
namespace f4m_140c32e60 {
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
extern "C" void FUN_140c33070(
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
    void FUN_140c32e60();
};

void BSTScatterTable::FUN_140c32e60() {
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
                FUN_140c33070(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c32e60

// @f4 0x140c32f70
namespace f4m_140c32f70 {
// FUN_140c32f70: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140c32f70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c31f90(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140c32f70
{
	void*           vtbl;   // 00
	Table_140c32f70 table;  // 08

	void FUN_140c32f70(void* const& a_key, void* a_value);
};
void Owner_140c32f70::FUN_140c32f70(void* const& a_key, void* a_value)
{
	Table_140c32f70* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c31f90(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c32f70

// @f4 0x140c32fd0
namespace f4m_140c32fd0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140c31f90(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140c32fd0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140c31f90(a, b, c, d, &value);
}
}   // namespace f4m_140c32fd0
