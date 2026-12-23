// src/f4staging/f4blk_141300000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1413030a0
namespace f4m_1413030a0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1413030a0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1413030a0

// @f4 0x141303340
namespace f4m_141303340 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize28(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x28);
}
}   // namespace f4m_141303340

// @f4 0x141303370
namespace f4m_141303370 {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(GameScript::`anonymous_namespace'::MagicEffectApplyFilter) */);
}
}   // namespace f4m_141303370

// @f4 0x1413033a0
namespace f4m_1413033a0 {
// Does nothing (an empty override or callback).
void FUN_1413033a0()
{
}
}   // namespace f4m_1413033a0

// @f4 0x1413033b0
namespace f4m_1413033b0 {
// Does nothing (an empty override or callback).
void FUN_1413033b0()
{
}
}   // namespace f4m_1413033b0

// @f4 0x1413033c0
namespace f4m_1413033c0 {
// Does nothing (an empty override or callback).
void FUN_1413033c0()
{
}
}   // namespace f4m_1413033c0

// @f4 0x1413033d0
namespace f4m_1413033d0 {
// Does nothing (an empty override or callback).
void FUN_1413033d0()
{
}
}   // namespace f4m_1413033d0

// @f4 0x1413033e0
namespace f4m_1413033e0 {
// Does nothing (an empty override or callback).
void FUN_1413033e0()
{
}
}   // namespace f4m_1413033e0

// @f4 0x1413033f0
namespace f4m_1413033f0 {
// Does nothing (an empty override or callback).
void FUN_1413033f0()
{
}
}   // namespace f4m_1413033f0

// @f4 0x141303400
namespace f4m_141303400 {
// Returns the pointer the given holder starts with.
void* FUN_141303400(void* const* holder)
{
    return *holder;
}
}   // namespace f4m_141303400

// @f4 0x141303410
namespace f4m_141303410 {
// The object whose first pointer this returns (src: reasoned name).
struct UnkObject_141303410
{
    void* unk00;
};

void* FUN_141303410(UnkObject_141303410* object)
{
    return object->unk00;
}
}   // namespace f4m_141303410

// @f4 0x141303420
namespace f4m_141303420 {
struct Self141303420 {
    void* f00; void* f08; void* f10;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x18 is zero
bool FUN_141303420(Self141303420* self)
{
    return !self->value;
}
}   // namespace f4m_141303420

// @f4 0x141303430
namespace f4m_141303430 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_141303430
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool FUN_141303430() const;
};

// True when the two values are equal (their difference is zero).
bool Counter_141303430::FUN_141303430() const
{
	return m_first - m_second == 0;
}
}   // namespace f4m_141303430

// @f4 0x141303440
namespace f4m_141303440 {
// src: reasoned - negated dword field test at 0x18
bool FUN_141303440(void* self)
{
    return !(*(int*)((char*)self + 0x18));
}
}   // namespace f4m_141303440

// @f4 0x141303450
namespace f4m_141303450 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_141303450
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool FUN_141303450() const;
};

// True when the two values are equal (their difference is zero).
bool Counter_141303450::FUN_141303450() const
{
	return m_first - m_second == 0;
}
}   // namespace f4m_141303450

// @f4 0x141303460
namespace f4m_141303460 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_141303460
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool FUN_141303460() const;
};

// True when the two values are equal (their difference is zero).
bool Counter_141303460::FUN_141303460() const
{
	return m_first - m_second == 0;
}
}   // namespace f4m_141303460

// @f4 0x141303470
namespace f4m_141303470 {
extern char DAT_145adcbb0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141303470() const;
};

const void* BGSProcedureRangeExecState::FUN_141303470() const
{
    return &DAT_145adcbb0;
}
}   // namespace f4m_141303470

// @f4 0x141303480
namespace f4m_141303480 {
void* FUN_141303480(void* value)
{
    return value;
}
}   // namespace f4m_141303480

// @f4 0x141303490
namespace f4m_141303490 {
void* FUN_141303490(void* value)
{
    return value;
}
}   // namespace f4m_141303490

// @f4 0x1413034a0
namespace f4m_1413034a0 {
void* FUN_1413034a0(void* value)
{
    return value;
}
}   // namespace f4m_1413034a0

// @f4 0x1413034b0
namespace f4m_1413034b0 {
void* FUN_1413034b0(void* value)
{
    return value;
}
}   // namespace f4m_1413034b0

// @f4 0x1413034c0
namespace f4m_1413034c0 {
void* FUN_1413034c0(void* value)
{
    return value;
}
}   // namespace f4m_1413034c0

// @f4 0x1413034d0
namespace f4m_1413034d0 {
void* FUN_1413034d0(void* value)
{
    return value;
}
}   // namespace f4m_1413034d0

// @f4 0x1413034e0
namespace f4m_1413034e0 {
void* FUN_1413034e0(void* value)
{
    return value;
}
}   // namespace f4m_1413034e0

// @f4 0x1413034f0
namespace f4m_1413034f0 {
void* FUN_1413034f0(void* value)
{
    return value;
}
}   // namespace f4m_1413034f0

// @f4 0x141303500
namespace f4m_141303500 {
void* FUN_141303500(void* value)
{
    return value;
}
}   // namespace f4m_141303500

// @f4 0x141303510
namespace f4m_141303510 {
void* FUN_141303510(void* value)
{
    return value;
}
}   // namespace f4m_141303510

// @f4 0x141303520
namespace f4m_141303520 {
void* FUN_141303520(void* value)
{
    return value;
}
}   // namespace f4m_141303520

// @f4 0x141303530
namespace f4m_141303530 {
void* FUN_141303530(void* value)
{
    return value;
}
}   // namespace f4m_141303530

// @f4 0x141303540
namespace f4m_141303540 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141303540(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303540

// @f4 0x141303550
namespace f4m_141303550 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141303550(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303550

// @f4 0x141303560
namespace f4m_141303560 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141303560(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303560

// @f4 0x141303570
namespace f4m_141303570 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141303570(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303570

// @f4 0x141303580
namespace f4m_141303580 {
struct FUN_141303580_Range {
    uint8_t base[0xc];
    int32_t end;
    int32_t start;
};

// Returns the length of the range (end minus start).
int32_t FUN_141303580(FUN_141303580_Range* range)
{
    return range->end - range->start;
}
}   // namespace f4m_141303580

// @f4 0x141303590
namespace f4m_141303590 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141303590(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141303590

// @f4 0x1413035a0
namespace f4m_1413035a0 {
struct Record_1413035a0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413035a0(const Record_1413035a0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035a0

// @f4 0x1413035b0
namespace f4m_1413035b0 {
struct Record_1413035b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413035b0(const Record_1413035b0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035b0

// @f4 0x1413035c0
namespace f4m_1413035c0 {
struct Record_1413035c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413035c0(const Record_1413035c0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035c0

// @f4 0x1413035d0
namespace f4m_1413035d0 {
struct Record_1413035d0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413035d0(const Record_1413035d0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035d0

// @f4 0x1413035e0
namespace f4m_1413035e0 {
struct Record_1413035e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413035e0(const Record_1413035e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035e0

// @f4 0x1413035f0
namespace f4m_1413035f0 {
struct Record_1413035f0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413035f0(const Record_1413035f0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413035f0

// @f4 0x141303600
namespace f4m_141303600 {
extern char DAT_14380b50c;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141303600() const;
};

const void* BGSProcedureRangeExecState::FUN_141303600() const
{
    return &DAT_14380b50c;
}
}   // namespace f4m_141303600

// @f4 0x141303610
namespace f4m_141303610 {
extern char DAT_14380b51c;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141303610() const;
};

const void* BGSProcedureRangeExecState::FUN_141303610() const
{
    return &DAT_14380b51c;
}
}   // namespace f4m_141303610

// @f4 0x141303620
namespace f4m_141303620 {
extern char DAT_14380b520;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141303620() const;
};

const void* BGSProcedureRangeExecState::FUN_141303620() const
{
    return &DAT_14380b520;
}
}   // namespace f4m_141303620

// @f4 0x141303630
namespace f4m_141303630 {
extern char DAT_14380b510;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141303630() const;
};

const void* BGSProcedureRangeExecState::FUN_141303630() const
{
    return &DAT_14380b510;
}
}   // namespace f4m_141303630

// @f4 0x141303640
namespace f4m_141303640 {
extern char DAT_14380b514;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141303640() const;
};

const void* BGSProcedureRangeExecState::FUN_141303640() const
{
    return &DAT_14380b514;
}
}   // namespace f4m_141303640

// @f4 0x141303650
namespace f4m_141303650 {
extern char DAT_14380b518;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141303650() const;
};

const void* BGSProcedureRangeExecState::FUN_141303650() const
{
    return &DAT_14380b518;
}
}   // namespace f4m_141303650

// @f4 0x141303660
namespace f4m_141303660 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141303660(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 51, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_141303660

// @f4 0x1413036e0
namespace f4m_1413036e0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413036e0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 21, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413036e0

// @f4 0x141303820
namespace f4m_141303820 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141303820
{
    unsigned __int64 key;
    Entry_FUN_141303820* next;
};

struct Table_FUN_141303820
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141303820* entries;
};

void FUN_1413055a0(Table_FUN_141303820* table, Entry_FUN_141303820* entries, unsigned int hash, Entry_FUN_141303820* source);

void FUN_141303820(Table_FUN_141303820* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141303820* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141303820* entries = (Entry_FUN_141303820*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141303820), 0, false);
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
        Entry_FUN_141303820* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_1413055a0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141303820

// @f4 0x141303930
namespace f4m_141303930 {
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
void FUN_141305740(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141303930(ScatterTable* table)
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
			FUN_141305740(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303930

// @f4 0x141303a40
namespace f4m_141303a40 {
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
void FUN_141305890(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141303a40(ScatterTable* table)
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
			FUN_141305890(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303a40

// @f4 0x141303b50
namespace f4m_141303b50 {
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
void FUN_1413059e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141303b50(ScatterTable* table)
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
			FUN_1413059e0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303b50

// @f4 0x141303c60
namespace f4m_141303c60 {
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
void FUN_141305b30(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141303c60(ScatterTable* table)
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
			FUN_141305b30(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303c60

// @f4 0x141303d70
namespace f4m_141303d70 {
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
void FUN_141305c80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141303d70(ScatterTable* table)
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
			FUN_141305c80(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141303d70

// @f4 0x141303ea0
namespace f4m_141303ea0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_1412f9b80(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_1413033b0(void* item);

// A BSIntrusiveRefCounted container.
struct Shared141303ea0 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_141303ea0(Shared141303ea0* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_1412f9b80(shared->contents, DAT_1413033b0, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141303ea0

// @f4 0x141303f20
namespace f4m_141303f20 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_1412f9d00(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_1413033c0(void* item);

// A BSIntrusiveRefCounted container.
struct Shared141303f20 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_141303f20(Shared141303f20* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_1412f9d00(shared->contents, DAT_1413033c0, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141303f20

// @f4 0x141303f80
namespace f4m_141303f80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1413033a0(void* entry);
void FUN_1412f9a60(void* table, void (*visit)(void* entry), bool clear);

struct Shared_141303f80
{
    volatile long refCount;     // 0x00
    char pad04[0xc];
    char table[0x8];            // 0x10
};

// Drops a reference; the last one clears the table with FUN_1413033a0 and frees the object.
void FUN_141303f80(Shared_141303f80* shared)
{
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_1412f9a60(shared->table, FUN_1413033a0, true);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141303f80

// @f4 0x141303fe0
namespace f4m_141303fe0 {
void FUN_141303fe0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141303fe0
