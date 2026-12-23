// src/f4staging/f4blk_141000000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141007000
namespace f4m_141007000 {
struct CombatCoverReservation;  // CombatCoverReservation
class ScrapHeap;

// BSTArray<CombatCoverReservation*, BSScrapArrayAllocator>
struct CombatCoverReservationPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverReservationPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatCoverReservation*));
}
}   // namespace f4m_141007000

// @f4 0x141007040
namespace f4m_141007040 {
struct CombatCoverSegment;  // CombatCoverSegment

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverSegmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CombatCoverSegment) */);
}
}   // namespace f4m_141007040

// @f4 0x141007080
namespace f4m_141007080 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141007080(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141007080

// @f4 0x141007150
namespace f4m_141007150 {
struct SmallArray_141007150 {
    uint32_t capacity;    // 0x00: high bit = inline storage
    uint32_t pad04;
    void* heap;           // 0x08
    char pad10[0x88 - 0x10];
    uint32_t size;        // 0x88

    void* GetData() { return (capacity & 0x80000000) ? (void*)&heap : heap; }
    void FUN_141007150(bool clear);
};

void FUN_141b11be0(SmallArray_141007150* self, bool clear);

void SmallArray_141007150::FUN_141007150(bool clear)
{
    if (GetData()) {
        if (clear)
            FUN_141b11be0(this, clear);
        size = 0;
    }
}
}   // namespace f4m_141007150

// @f4 0x141007190
namespace f4m_141007190 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141007190(bool enable);
};

void NiCamera::FUN_141007190(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141007190

// @f4 0x1410071c0
namespace f4m_1410071c0 {
struct CombatCoverSegment;  // CombatCoverSegment

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverSegmentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1410071c0

// @f4 0x141007210
namespace f4m_141007210 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141007210(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141007210

// @f4 0x141007310
namespace f4m_141007310 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141007310(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141007310(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141007310

// @f4 0x141007370
namespace f4m_141007370 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141007370
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141007370* next;
};

struct HashMap_141007370
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141007370* sentinel;
    uint64_t unk18;
    HashMapEntry_141007370* entries;
};

bool FUN_141007370(const HashMap_141007370* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_141007370* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141007370* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_141007370

// @f4 0x141007440
namespace f4m_141007440 {
// BSTScatterTableEntry<uint, CombatCoverReservation*>: one slot of the hash table.
struct UintCombatCoverReservationEntry {
    uint32_t key;
    void* value;
    UintCombatCoverReservationEntry* next;
};

// BSTScatterTableKernel for keys uint and values CombatCoverReservation*: the counts of a hash table.
struct UintCombatCoverReservationEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintCombatCoverReservationEntry* GetNewEntry(UintCombatCoverReservationEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintCombatCoverReservationEntry* UintCombatCoverReservationEntryKernel::GetNewEntry(UintCombatCoverReservationEntry* entries)
{
    UintCombatCoverReservationEntry* entry = nullptr;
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
}   // namespace f4m_141007440

// @f4 0x141007570
namespace f4m_141007570 {
// FUN_141007570: inserts a 16-byte element at a given index of an engine array.
// src: RTTI (?$BSTArrayAllocatorFunctor@VBSTArrayHeapAllocator@@@@6B@)

struct ArrayElement {
    void* first;
    void* second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_141007570(ElementArray* array, uint32_t index, const ArrayElement& value)
{
    void* data = array->allocator.data;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = FUN_141b10e10(&array->base, &functor, data, capacity, index, sizeof(ArrayElement));
    if (inserted) {
        ArrayElement* slot = static_cast<ArrayElement*>(array->allocator.data) + index;
        if (slot)
            *slot = value;
    }
    return inserted;
}
}   // namespace f4m_141007570

// @f4 0x1410075f0
namespace f4m_1410075f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1410075f0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1410075f0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_1410075f0

// @f4 0x141007630
namespace f4m_141007630 {
struct CombatCoverSegment;  // CombatCoverSegment

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatCoverSegmentArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(CombatCoverSegment) */);
}
}   // namespace f4m_141007630

// @f4 0x141007660
namespace f4m_141007660 {
// Does nothing (an empty override or callback).
void FUN_141007660()
{
}
}   // namespace f4m_141007660

// @f4 0x141007670
namespace f4m_141007670 {
// FUN_141007670: returns the 32-bit handle at +0xA4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_141007670 {
    Handle_141007670(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_141007670 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint32_t unkA0;  // A0
    uint32_t handle;  // A4

    Handle_141007670 FUN_141007670();
};

Handle_141007670 Object_141007670::FUN_141007670()
{
    return Handle_141007670(handle);
}
}   // namespace f4m_141007670

// @f4 0x141007680
namespace f4m_141007680 {
// An object holding a float value at +0x18.
struct ScaledValueObject_141007680
{
	void* unk00;
	void* unk08;
	void* unk10;
	float m_value;  // 18

	float FUN_141007680() const;
};

// Returns twice the value at +0x18.
float ScaledValueObject_141007680::FUN_141007680() const
{
	return m_value * 2.0f;
}
}   // namespace f4m_141007680

// @f4 0x141007690
namespace f4m_141007690 {
void* FUN_141007690(void* value)
{
    return value;
}
}   // namespace f4m_141007690

// @f4 0x1410076a0
namespace f4m_1410076a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t unk68;
};

void* FUN_1410076a0(UnkObject* self) {
    return &self->unk68;
}
}   // namespace f4m_1410076a0

// @f4 0x1410076b0
namespace f4m_1410076b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
};
int FUN_1410076b0(const UnknownRecord* record)
{
    return record->unk5c;
}
}   // namespace f4m_1410076b0

// @f4 0x1410076c0
namespace f4m_1410076c0 {
__int64 FUN_1410076c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1410076c0

// @f4 0x1410076d0
namespace f4m_1410076d0 {
struct Self1410076d0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8;
    float value;
};

// src: reasoned - field accessor at offset 0xb0
float FUN_1410076d0(Self1410076d0* self)
{
    return self->value;
}
}   // namespace f4m_1410076d0

// @f4 0x1410076e0
namespace f4m_1410076e0 {
struct Self1410076e0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160;
    float value;
};

// src: reasoned - field accessor at offset 0x168
float FUN_1410076e0(Self1410076e0* self)
{
    return self->value;
}
}   // namespace f4m_1410076e0

// @f4 0x1410076f0
namespace f4m_1410076f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3C;
};

void* FUN_1410076f0(UnkObject* self) {
    return &self->unk3C;
}
}   // namespace f4m_1410076f0

// @f4 0x141007700
namespace f4m_141007700 {
// The object whose third float member is read.
struct FloatHolder
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    float value;
};

float FUN_141007700(FloatHolder* self)
{
    return self->value;
}
}   // namespace f4m_141007700

// @f4 0x141007710
namespace f4m_141007710 {
// FUN_141007710: true if any mask bit is set in the word at 0x6.
// src: reasoned â€” test/setne pair is a bool bit test (Q4).
bool FUN_141007710(void* self, unsigned short mask) {
    return (*(unsigned short*)((char*)self + 6) & mask) != 0;
}
}   // namespace f4m_141007710

// @f4 0x141007720
namespace f4m_141007720 {
struct Self141007720 {
    void* value;
};

// src: reasoned — true when the pointer field is null
bool FUN_141007720(Self141007720* self)
{
    return !self->value;
}
}   // namespace f4m_141007720

// @f4 0x141007730
namespace f4m_141007730 {
extern char DAT_145ad73f0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141007730() const;
};

const void* BGSProcedureRangeExecState::FUN_141007730() const
{
    return &DAT_145ad73f0;
}
}   // namespace f4m_141007730

// @f4 0x141007740
namespace f4m_141007740 {
void* FUN_141007740(void* value)
{
    return value;
}
}   // namespace f4m_141007740

// @f4 0x141007750
namespace f4m_141007750 {
void* FUN_141007750(void* value)
{
    return value;
}
}   // namespace f4m_141007750

// @f4 0x141007760
namespace f4m_141007760 {
// FUN_141007760: low bit of the signed word at 0x6.
// src: reasoned â€” movsx of a signed short field (Q4).
int FUN_141007760(void* self) {
    return (*(short*)((char*)self + 6)) & 1;
}
}   // namespace f4m_141007760

// @f4 0x141007770
namespace f4m_141007770 {
// The object whose float at 0x48 is read.
struct WideFloatHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float value;
};

float FUN_141007770(WideFloatHolder* self)
{
    return self->value;
}
}   // namespace f4m_141007770

// @f4 0x141007780
namespace f4m_141007780 {
// An object holding a float interval at +0x8 (start) and +0xC (end).
struct FloatInterval
{
	void* unk00;
	float m_start;  // 08
	float m_end;    // 0C

	float FUN_141007780() const;
};

// Returns the length of the interval, end minus start.
float FloatInterval::FUN_141007780() const
{
	return m_end - m_start;
}
}   // namespace f4m_141007780

// @f4 0x141007790
namespace f4m_141007790 {
// An object with a signed 16-bit flag word at +0x6 (its earlier fields are not known here).
struct ShortFlagObject_141007790
{
	int unk00;
	short unk04;
	short m_flags;  // 06

	unsigned int FUN_141007790() const;
};

// Bit 2 of the flag word, as 0 or 1.
unsigned int ShortFlagObject_141007790::FUN_141007790() const
{
	return (m_flags & 4u) >> 2;
}
}   // namespace f4m_141007790

// @f4 0x1410077a0
namespace f4m_1410077a0 {
struct Self1410077a0 {
    void* f00;
    float value;
};

// src: reasoned — indexed float array read
float FUN_1410077a0(Self1410077a0* self, unsigned int index)
{
    return (&self->value)[index];
}
}   // namespace f4m_1410077a0

// @f4 0x1410077b0
namespace f4m_1410077b0 {
struct Record_1410077b0
{
    unsigned int field00;
    unsigned short field04;
    short flags;
};

// src: reasoned - extracts bit one from the signed 16-bit flag field.
int GetShortSecondFlag(const Record_1410077b0* record)
{
    return (static_cast<unsigned int>(record->flags) & 2u) >> 1;
}
}   // namespace f4m_1410077b0

// @f4 0x1410077c0
namespace f4m_1410077c0 {
struct C {
    long long unk00;
    float unk08;
};

float FUN_1410077c0(C* self)
{
    return self->unk08;
}
}   // namespace f4m_1410077c0

// @f4 0x1410077d0
namespace f4m_1410077d0 {
extern char DAT_1437b50a0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1410077d0() const;
};

const void* BGSProcedureRangeExecState::FUN_1410077d0() const
{
    return &DAT_1437b50a0;
}
}   // namespace f4m_1410077d0

// @f4 0x1410077e0
namespace f4m_1410077e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410077e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410077e0

// @f4 0x1410077f0
namespace f4m_1410077f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410077f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410077f0

// @f4 0x141007800
namespace f4m_141007800 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_141007b80(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_141007800();
};

void BSTScatterTable::FUN_141007800() {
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
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_141007b80(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_141007800

// @f4 0x141007910
namespace f4m_141007910 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void FUN_141007910(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141007910

// @f4 0x141007970
namespace f4m_141007970 {
struct UnkMap_141007970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141007970
{
    uint64_t unk00;
    UnkMap_141007970 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_141005ec0(UnkMap_141007970* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141007970(UnkOwner_141007970* a_this, const uint32_t* a_key)
{
    UnkMap_141007970* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_141005ec0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141007970

// @f4 0x1410079c0
namespace f4m_1410079c0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_141005ec0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1410079c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_141005ec0(table, entries, count, key, &removed);
}
}   // namespace f4m_1410079c0

// @f4 0x1410079e0
namespace f4m_1410079e0 {
void FUN_141007a00(void*, void*);

void* FUN_1410079e0(void* apArg1, void* apArg2)
{
    FUN_141007a00(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1410079e0

// @f4 0x141007a00
namespace f4m_141007a00 {
// FUN_141007a00: erases the entry an iterator points at from a scatter table keyed by 32-bit values and returns the
// iterator to the next entry. At the end of a chain the entry is unlinked from its predecessor; otherwise its
// successor is moved into its slot (and visited again when it came from a later slot); then the iterator skips the
// unused entries. A private stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words until
// include/ has the type.

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator(Entry* entry, Entry* end) : entry(entry), end(end) {}

        Entry* entry;
        Entry* end;
    };

    Iterator FUN_141007a00(Iterator position);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

ScatterTable::Iterator ScatterTable::FUN_141007a00(Iterator position)
{
    Entry* entry = position.entry;
    if (entry)
    {
        if (entry->next)
        {
            Entry* freed;
            if (entry->next == sentinel)
            {
                Entry* previous = &entries[HashKey(entry->key) & (capacity - 1)];
                if (previous != entry)
                {
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = sentinel;
                }
                freed = entry;
                ++entry;
            }
            else
            {
                Entry* next = entry->next;
                entry->key = next->key;
                entry->value = next->value;
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                freed = next;
            }
            freed->next = 0;
            ++freeCount;
        }
        while (IsEmptySlot(entry, position.end))
            ++entry;
    }
    return Iterator(entry, position.end);
}
}   // namespace f4m_141007a00

// @f4 0x141007b00
namespace f4m_141007b00 {
struct UnkMap_141007b00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_141005ec0(UnkMap_141007b00* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141007b00(UnkMap_141007b00* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_141005ec0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141007b00

// @f4 0x141007b80
namespace f4m_141007b80 {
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

extern ScatterEntry* FUN_141007440(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141007b80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141007440(table, entries);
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
}   // namespace f4m_141007b80

// @f4 0x141007cd0
namespace f4m_141007cd0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141007cd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1410063d0(HashMap_141007cd0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141007800(HashMap_141007cd0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141007cd0(HashMap_141007cd0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1410063d0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141007800(map);
    }
}
}   // namespace f4m_141007cd0

// @f4 0x141007f70
namespace f4m_141007f70 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141007f70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141007f70

// @f4 0x141007fc0
namespace f4m_141007fc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141007fc0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141007fc0
