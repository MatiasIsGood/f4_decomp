// src/f4staging/f4blk_141350000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141352080
namespace f4m_141352080 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141350360(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_141352080(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141350360(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141352080

// @f4 0x141352120
namespace f4m_141352120 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141352120

// @f4 0x141352180
namespace f4m_141352180 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::`anonymous_namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::`anonymous_namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141352180

// @f4 0x1413521e0
namespace f4m_1413521e0 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1413521e0

// @f4 0x141352240
namespace f4m_141352240 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_141352240

// @f4 0x141352510
namespace f4m_141352510 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10_141352510(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_141352510

// @f4 0x141352540
namespace f4m_141352540 {
// Does nothing (an empty override or callback).
void FUN_141352540()
{
}
}   // namespace f4m_141352540

// @f4 0x141352550
namespace f4m_141352550 {
// Does nothing (an empty override or callback).
void FUN_141352550()
{
}
}   // namespace f4m_141352550

// @f4 0x141352560
namespace f4m_141352560 {
// Does nothing (an empty override or callback).
void FUN_141352560()
{
}
}   // namespace f4m_141352560

// @f4 0x141352570
namespace f4m_141352570 {
// Does nothing (an empty override or callback).
void FUN_141352570()
{
}
}   // namespace f4m_141352570

// @f4 0x141352580
namespace f4m_141352580 {
// src: reasoned - negated dword field test at 0x18
bool FUN_141352580(void* self)
{
    return !(*(int*)((char*)self + 0x18));
}
}   // namespace f4m_141352580

// @f4 0x141352590
namespace f4m_141352590 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_141352590
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool FUN_141352590() const;
};

// True when the two values are equal (their difference is zero).
bool Counter_141352590::FUN_141352590() const
{
	return m_first - m_second == 0;
}
}   // namespace f4m_141352590

// @f4 0x1413525a0
namespace f4m_1413525a0 {
// A global singleton pointer.
extern void* DAT_145adcff0;

// Returns the singleton stored at DAT_145adcff0.
void* FUN_1413525a0()
{
    return DAT_145adcff0;
}
}   // namespace f4m_1413525a0

// @f4 0x1413525b0
namespace f4m_1413525b0 {
// A global singleton pointer.
extern void* DAT_145adcff0;

// Returns the singleton stored at DAT_145adcff0.
void* FUN_1413525b0()
{
    return DAT_145adcff0;
}
}   // namespace f4m_1413525b0

// @f4 0x1413525c0
namespace f4m_1413525c0 {
extern char DAT_145adcff0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1413525c0() const;
};

const void* BGSProcedureRangeExecState::FUN_1413525c0() const
{
    return &DAT_145adcff0;
}
}   // namespace f4m_1413525c0

// @f4 0x1413525d0
namespace f4m_1413525d0 {
void* FUN_1413525d0(void* value)
{
    return value;
}
}   // namespace f4m_1413525d0

// @f4 0x1413525e0
namespace f4m_1413525e0 {
void* FUN_1413525e0(void* value)
{
    return value;
}
}   // namespace f4m_1413525e0

// @f4 0x1413525f0
namespace f4m_1413525f0 {
void* FUN_1413525f0(void* value)
{
    return value;
}
}   // namespace f4m_1413525f0

// @f4 0x141352600
namespace f4m_141352600 {
void* FUN_141352600(void* value)
{
    return value;
}
}   // namespace f4m_141352600

// @f4 0x141352610
namespace f4m_141352610 {
void* FUN_141352610(void* value)
{
    return value;
}
}   // namespace f4m_141352610

// @f4 0x141352620
namespace f4m_141352620 {
void* FUN_141352620(void* value)
{
    return value;
}
}   // namespace f4m_141352620

// @f4 0x141352630
namespace f4m_141352630 {
void* FUN_141352630(void* value)
{
    return value;
}
}   // namespace f4m_141352630

// @f4 0x141352640
namespace f4m_141352640 {
void* FUN_141352640(void* value)
{
    return value;
}
}   // namespace f4m_141352640

// @f4 0x141352650
namespace f4m_141352650 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141352650(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352650

// @f4 0x141352660
namespace f4m_141352660 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141352660(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352660

// @f4 0x141352670
namespace f4m_141352670 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141352670(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352670

// @f4 0x141352680
namespace f4m_141352680 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141352680(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352680

// @f4 0x141352690
namespace f4m_141352690 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141352690(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141352690

// @f4 0x1413526a0
namespace f4m_1413526a0 {
struct Record_1413526a0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413526a0(const Record_1413526a0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526a0

// @f4 0x1413526b0
namespace f4m_1413526b0 {
struct Record_1413526b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413526b0(const Record_1413526b0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526b0

// @f4 0x1413526c0
namespace f4m_1413526c0 {
struct Record_1413526c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413526c0(const Record_1413526c0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526c0

// @f4 0x1413526d0
namespace f4m_1413526d0 {
struct Record_1413526d0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413526d0(const Record_1413526d0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526d0

// @f4 0x1413526e0
namespace f4m_1413526e0 {
struct Record_1413526e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413526e0(const Record_1413526e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413526e0

// @f4 0x1413526f0
namespace f4m_1413526f0 {
unsigned char FUN_1413526f0(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1413526f0

// @f4 0x141352700
namespace f4m_141352700 {
unsigned char FUN_141352700(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352700

// @f4 0x141352710
namespace f4m_141352710 {
unsigned char FUN_141352710(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352710

// @f4 0x141352720
namespace f4m_141352720 {
unsigned char FUN_141352720(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352720

// @f4 0x141352730
namespace f4m_141352730 {
unsigned char FUN_141352730(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352730

// @f4 0x141352740
namespace f4m_141352740 {
unsigned char FUN_141352740(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_141352740

// @f4 0x141352750
namespace f4m_141352750 {
extern char DAT_14381068c;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141352750() const;
};

const void* BGSProcedureRangeExecState::FUN_141352750() const
{
    return &DAT_14381068c;
}
}   // namespace f4m_141352750

// @f4 0x141352760
namespace f4m_141352760 {
extern char DAT_143810690;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141352760() const;
};

const void* BGSProcedureRangeExecState::FUN_141352760() const
{
    return &DAT_143810690;
}
}   // namespace f4m_141352760

// @f4 0x141352770
namespace f4m_141352770 {
extern char DAT_143810688;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141352770() const;
};

const void* BGSProcedureRangeExecState::FUN_141352770() const
{
    return &DAT_143810688;
}
}   // namespace f4m_141352770

// @f4 0x141352780
namespace f4m_141352780 {
extern char DAT_143810684;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141352780() const;
};

const void* BGSProcedureRangeExecState::FUN_141352780() const
{
    return &DAT_143810684;
}
}   // namespace f4m_141352780

// @f4 0x141352790
namespace f4m_141352790 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141352790(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141352790

// @f4 0x1413527a0
namespace f4m_1413527a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413527a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527a0

// @f4 0x1413527b0
namespace f4m_1413527b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413527b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527b0

// @f4 0x1413527c0
namespace f4m_1413527c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413527c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527c0

// @f4 0x1413527d0
namespace f4m_1413527d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413527d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527d0

// @f4 0x1413527e0
namespace f4m_1413527e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413527e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527e0

// @f4 0x1413527f0
namespace f4m_1413527f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1413527f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413527f0

// @f4 0x141352800
namespace f4m_141352800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141352800(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141352800

// @f4 0x141352810
namespace f4m_141352810 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141352810
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141352810* next;
};

struct Table_FUN_141352810
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141352810* entries;
};

void FUN_1413531e0(Table_FUN_141352810* table, Entry_FUN_141352810* entries, unsigned int hash, Entry_FUN_141352810* source);

void FUN_141352810(Table_FUN_141352810* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141352810* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141352810* entries = (Entry_FUN_141352810*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141352810), 0, false);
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
        Entry_FUN_141352810* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_1413531e0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141352810

// @f4 0x141352920
namespace f4m_141352920 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141352920
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141352920* next;
};

struct Table_FUN_141352920
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141352920* entries;
};

void FUN_141353330(Table_FUN_141352920* table, Entry_FUN_141352920* entries, unsigned int hash, Entry_FUN_141352920* source);

void FUN_141352920(Table_FUN_141352920* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141352920* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141352920* entries = (Entry_FUN_141352920*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141352920), 0, false);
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
        Entry_FUN_141352920* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141353330(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141352920

// @f4 0x141352a30
namespace f4m_141352a30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct ScatterEntry
{
    uint32_t key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable;
bool FUN_141353480(ScatterTable* table, ScatterEntry* buckets, uint32_t hash, const ScatterEntry* entry);

struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t nextFree;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* buckets;

    __forceinline void Allocate(uint32_t newCapacity)
    {
        ScatterEntry* newBuckets = static_cast<ScatterEntry*>(
            FUN_141b0efd0(GetMemoryManager(), static_cast<size_t>(newCapacity) * sizeof(ScatterEntry), 0, false));
        capacity = newCapacity;
        freeEntries = newCapacity;
        buckets = newBuckets;
        nextFree = newCapacity;
        if (newBuckets)
        {
            for (; newCapacity; --newCapacity, ++newBuckets)
                newBuckets->next = 0;
        }
    }

    void FUN_141352a30();
};

void ScatterTable::FUN_141352a30()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldBuckets = buckets;
    Allocate(oldCapacity ? oldCapacity * 2 : 8);

    if (oldBuckets)
    {
        ScatterEntry* entry = oldBuckets;
        while (oldCapacity)
        {
            --oldCapacity;
            if (entry->next)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_141353480(this, buckets, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(GetMemoryManager(), oldBuckets, false);
    }
}
}   // namespace f4m_141352a30

// @f4 0x141352b40
namespace f4m_141352b40 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141352b40
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141352b40* next;
};

struct Table_FUN_141352b40
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141352b40* entries;
};

void FUN_1413535d0(Table_FUN_141352b40* table, Entry_FUN_141352b40* entries, unsigned int hash, Entry_FUN_141352b40* source);

void FUN_141352b40(Table_FUN_141352b40* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141352b40* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141352b40* entries = (Entry_FUN_141352b40*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141352b40), 0, false);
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
        Entry_FUN_141352b40* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_1413535d0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141352b40

// @f4 0x141352c50
namespace f4m_141352c50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f6d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141352c50(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            FUN_14134f6d0((arg0 + 0x8));
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_141352c50

// @f4 0x141352ca0
namespace f4m_141352ca0 {
struct FUN_141352ca0_Object {
    volatile long refCount;
    uint8_t reserved0[4];
    uint8_t first[0x20];
    uint8_t second[1];
};

void FUN_1401249a0(void* member);
void FUN_14134f750(void* member);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Drops a reference; at zero destroys the two members and frees the object through the pool.
void FUN_141352ca0(FUN_141352ca0_Object* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        FUN_1401249a0(object->second);
        FUN_14134f750(object->first);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141352ca0

// @f4 0x141352d00
namespace f4m_141352d00 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_14134e1b0(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_141352550(void* item);

// A BSIntrusiveRefCounted container.
struct Shared141352d00 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_141352d00(Shared141352d00* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_14134e1b0(shared->contents, DAT_141352550, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141352d00

// @f4 0x141352d60
namespace f4m_141352d60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_14134f6d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141352d60(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            FUN_14134f6d0((arg0 + 0x8));
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_141352d60

// @f4 0x141352db0
namespace f4m_141352db0 {
struct Ref_141352db0 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct Item_141352db0 {
    uint64_t unk00;
    Ref_141352db0* ptr;
};

struct Arr_141352db0 {
    Item_141352db0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x141352db0
void FUN_141352db0(Arr_141352db0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Item_141352db0* it = arr->data;
        if (it) {
            if (size) {
                Ref_141352db0** pIt = &it->ptr;
                size_t i = size;
                do {
                    Ref_141352db0* p = *pIt;
                    if (p && _InterlockedDecrement(&p->refCount) == 0) {
                        p->Destroy(1);
                    }
                    pIt += 2;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_141352db0* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            Ref_141352db0* p = it->ptr;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_141352db0));
    arr->base.size -= count;
}
}   // namespace f4m_141352db0

// @f4 0x141352ea0
namespace f4m_141352ea0 {
struct UnkMap_141352ea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141352ea0
{
    uint64_t unk00;
    UnkMap_141352ea0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_14134d230(UnkMap_141352ea0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141352ea0(UnkOwner_141352ea0* a_this, const uint32_t* a_key)
{
    UnkMap_141352ea0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_14134d230(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141352ea0

// @f4 0x141352ef0
namespace f4m_141352ef0 {
struct UnkMap_141352ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141352ef0
{
    uint64_t unk00;
    UnkMap_141352ef0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_14134d320(UnkMap_141352ef0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141352ef0(UnkOwner_141352ef0* a_this, const uint32_t* a_key)
{
    UnkMap_141352ef0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_14134d320(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141352ef0

// @f4 0x141352f40
namespace f4m_141352f40 {
struct UnkMap_141352f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141352f40
{
    uint64_t unk00;
    UnkMap_141352f40 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_14134d410(UnkMap_141352f40* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141352f40(UnkOwner_141352f40* a_this, const uint32_t* a_key)
{
    UnkMap_141352f40* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_14134d410(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141352f40

// @f4 0x141352f90
namespace f4m_141352f90 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl FUN_141b107a0(uint32_t* crcOut, uint32_t key, uint32_t init);

// AlwaysMatchFunctor  // src: PDB 1.10.155
struct AlwaysMatchFunctor {
    char unused;
};

// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl FUN_14134d500(void* table, void* pTable, uint32_t crc,
                           const uint32_t* key, AlwaysMatchFunctor* functor);

// BSTDefaultScatterTable<...>  // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTHashMapBase<...>  // src: PDB 1.10.155
struct HashMapBase {
    void* base;
    ScatterTable table;
};

// BSTHashMapBase<...>::Remove  // src: PDB 1.10.155
bool FUN_141352f90(HashMapBase* self, uint32_t* aKey)
{
    ScatterTable* scatterTable = &self->table;
    uint32_t aiCRC;
    FUN_141b107a0(&aiCRC, *aKey, 0);
    AlwaysMatchFunctor functor;
    return FUN_14134d500(scatterTable, scatterTable->pTable, aiCRC, aKey, &functor);
}
}   // namespace f4m_141352f90

// @f4 0x141352fe0
namespace f4m_141352fe0 {
uintptr_t FUN_14134d230(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141352fe0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14134d230(self, a, b, c, scratch);
}
}   // namespace f4m_141352fe0
