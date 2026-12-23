// src/f4staging/f4blk_1410c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x1410c3000
namespace f4m_1410c3000 {
struct HashMap_1410c3000
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1410c1140(HashMap_1410c3000* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1410c3000(HashMap_1410c3000* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1410c1140(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1410c3000

// @f4 0x1410c3060
namespace f4m_1410c3060 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1410c3060(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1410c3060(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1410c3060

// @f4 0x1410c30c0
namespace f4m_1410c30c0 {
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

extern ScatterEntry* FUN_1410c28e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1410c30c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1410c28e0(table, entries);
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
}   // namespace f4m_1410c30c0

// @f4 0x1410c3210
namespace f4m_1410c3210 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* FUN_1410c2940(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1410c3210(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1410c2940(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1410c3210

// @f4 0x1410c3360
namespace f4m_1410c3360 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1410c3360
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1410c1650(HashMap_1410c3360* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1410c2d50(HashMap_1410c3360* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1410c3360(HashMap_1410c3360* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1410c1650(map, map->entries, hash, key, value, &existed))
    {
        FUN_1410c2d50(map);
    }
}
}   // namespace f4m_1410c3360

// @f4 0x1410c33f0
namespace f4m_1410c33f0 {
struct HashMap_1410c33f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1410c17c0(HashMap_1410c33f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1410c2e20(HashMap_1410c33f0* map);

void FUN_1410c33f0(HashMap_1410c33f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1410c17c0(map, map->entries, keyHash, key, value, &result))
        FUN_1410c2e20(map);
}
}   // namespace f4m_1410c33f0

// @f4 0x1410c3480
namespace f4m_1410c3480 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1410c3480 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1410c3480(PointerArray_1410c3480* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1410c3480

// @f4 0x1410c35e0
namespace f4m_1410c35e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c35e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c35e0

// @f4 0x1410c3630
namespace f4m_1410c3630 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410c3630 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410c3630 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410c3630* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1410c3630* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1410c3630(void* context, Entry1410c3630** item)
{
    EntryManager1410c3630* manager = DAT_1458cd0a0;
    Entry1410c3630* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410c3630

// @f4 0x1410c3680
namespace f4m_1410c3680 {
// src: PDB 1.10.155 (CombatBehaviorSequence : CombatBehaviorNode)
struct CombatBehaviorSequence
{
    unsigned int uiCurrentChild;

    void Enter();
};

struct CombatBehaviorThread;

// Per-thread current combat behavior thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern void __fastcall FUN_1410c7c40(CombatBehaviorThread* thread, unsigned int childIndex);

void __fastcall CombatBehaviorSequence::Enter() // src: PDB 1.10.155
{
    FUN_1410c7c40(DAT_146a8c8f0, this->uiCurrentChild);
}
}   // namespace f4m_1410c3680

// @f4 0x1410c36b0
namespace f4m_1410c36b0 {
// The behavior tree node a thread is currently running.
struct CombatBehaviorNodeInfo_1410c36b0 {
    char unk00[0x20];
    uint32_t childCount;
};

// src: PC_PDB_2019 0x1410c7be0
struct CombatBehaviorThread {
    void Ascend();  // src: PC_PDB_2019 0x1410c7be0

    char unk000[0x138];
    CombatBehaviorNodeInfo_1410c36b0* currentNode;
    char unk140[0x8];
    int32_t status;
};

// src: PC_PDB_2019 class CombatBehaviorNode
class CombatBehaviorNode {
};

// src: PC_PDB_2019 class CombatBehaviorSequence
class CombatBehaviorSequence : public CombatBehaviorNode {
public:
    void Update();

    unsigned int uiCurrentChild;
};

void FUN_1410c7c40(CombatBehaviorThread*, uint32_t);

// The behavior thread being updated on this thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 0x1410c36b0
void CombatBehaviorSequence::Update()
{
    CombatBehaviorNodeInfo_1410c36b0* node = DAT_146a8c8f0->currentNode;
    ++uiCurrentChild;
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    if (thread->status != 1 && uiCurrentChild < node->childCount) {
        FUN_1410c7c40(thread, uiCurrentChild);
    } else {
        thread->Ascend();
    }
}
}   // namespace f4m_1410c36b0

// @f4 0x1410c37b0
namespace f4m_1410c37b0 {
extern __declspec(thread) uint32_t DAT_146a8c8f0;
extern void FUN_140d06d40(uint64_t, uint64_t);
extern uint32_t FUN_1410cbb80(uint64_t, uint64_t);
extern void FUN_141b41ca0(uint64_t);
extern void FUN_141b41e60(uint64_t);

void FUN_1410c37b0(uint32_t *argument1,uint64_t argument2)
{
  uint64_t value1;
  uint32_t value2;
  uint8_t buffer8 [8];

  value1 = *(uint64_t *)
           (*(int64_t *)
             &DAT_146a8c8f0 + 0x138);
  FUN_141b41ca0((uint64_t)(buffer8));
  FUN_140d06d40((uint64_t)(argument2), (uint64_t)(buffer8));
  value2 = FUN_1410cbb80((uint64_t)(value1), (uint64_t)(buffer8));
  *argument1 = value2;
  FUN_141b41e60((uint64_t)(buffer8));
  return;
}
}   // namespace f4m_1410c37b0

// @f4 0x1410c3830
namespace f4m_1410c3830 {
class Entry_1410c3830
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual const uint64_t* GetKey();      // 0x48
};

class Owner_1410c3830
{
public:
    bool FUN_1410c3830(const uint64_t* key);

    char pad00[0x18];
    Entry_1410c3830** data;             // 0x18
    uint32_t size;                      // 0x20
};

bool Owner_1410c3830::FUN_1410c3830(const uint64_t* key)
{
    bool result = true;
    for (uint32_t i = 0; i < size; ++i)
    {
        const uint64_t* p = data[i]->GetKey();
        if (*p != *key)
            result = false;
    }
    return result;
}
}   // namespace f4m_1410c3830

// @f4 0x1410c38b0
namespace f4m_1410c38b0 {
struct FUN_1410c38b0_Array
{
    uint8_t  unk00[0x20];
    uint32_t size; // 0x20
};

// Reasoned: the index after i, or -1 at the end (the iterator itself is not used).
struct FUN_1410c38b0_Iterator
{
    uint32_t FUN_1410c38b0(const FUN_1410c38b0_Array* array, uint32_t index) const;
};

uint32_t FUN_1410c38b0_Iterator::FUN_1410c38b0(const FUN_1410c38b0_Array* array, uint32_t index) const
{
    uint32_t next = index + 1;
    return next >= array->size ? 0xFFFFFFFF : next;
}
}   // namespace f4m_1410c38b0

// @f4 0x1410c38d0
namespace f4m_1410c38d0 {
// src: RTTI
class Candidate
{
public:
    virtual int Pad0() = 0;
    virtual int Pad1() = 0;
    virtual int Pad2() = 0;
    virtual int Pad3() = 0;
    virtual int Pad4() = 0;
    virtual int Pad5() = 0;
    virtual int Pad6() = 0;
    virtual int Pad7() = 0;
    virtual int Pad8() = 0;
    virtual int Pad9() = 0;
    virtual unsigned int GetScore() = 0;
};

struct CandidateList
{
    char pad[0x18];
    Candidate** items;
    unsigned int count;
};

int FUN_1410c38d0(void* unused, CandidateList* list, unsigned int start)
{
    int best = 0;
    int bestIndex = -1;
    for (unsigned int i = start + 1; i < list->count; ++i)
    {
        Candidate* c = list->items[i];
        unsigned int score = c->GetScore();
        if (score > (unsigned int)best)
        {
            best = (int)score;
            bestIndex = (int)i;
            if (score == 100)
                break;
        }
    }
    return bestIndex;
}
}   // namespace f4m_1410c38d0

// @f4 0x1410c3940
namespace f4m_1410c3940 {
extern "C" void* FUN_140871540(void* param);
extern "C" void FUN_1410c3830(void* param, void* param2);

void FUN_1410c3940(void* param)
{
    void* result = FUN_140871540(param);
    FUN_1410c3830(param, result);
}
}   // namespace f4m_1410c3940

// @f4 0x1410c3af0
namespace f4m_1410c3af0 {
extern "C" void FUN_140d0a110(void* self, uint32_t newCapacity);

struct Buffer_1402abb20 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1410c3af0(uint32_t* value, Buffer_1402abb20* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        FUN_140d0a110(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace f4m_1410c3af0

// @f4 0x1410c3b40
namespace f4m_1410c3b40 {
void FUN_140d06e20(void*, void*, int, int);

void FUN_1410c3b40(void* apArg1, void* apArg2)
{
    FUN_140d06e20(apArg2, apArg1, 4, 4);
}
}   // namespace f4m_1410c3b40

// @f4 0x1410c3b60
namespace f4m_1410c3b60 {
extern "C" void* FUN_140871640(void* param);
extern "C" void FUN_1410c3830(void* param, void* param2);

void FUN_1410c3b60(void* param)
{
    void* result = FUN_140871640(param);
    FUN_1410c3830(param, result);
}
}   // namespace f4m_1410c3b60

// @f4 0x1410c3d70
namespace f4m_1410c3d70 {
class ByteWriter_1410c3d70
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void FUN_140d0a110(ByteWriter_1410c3d70* writer, uint32_t newCapacity);

// Appends a 32-bit value, growing the buffer when it is full.
void FUN_1410c3d70(const uint32_t* value, ByteWriter_1410c3d70* writer)
{
    uint32_t v = *value;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(uint32_t*)&writer->data[writer->size] = v;
    writer->size = newSize;
}
}   // namespace f4m_1410c3d70

// @f4 0x1410c3dc0
namespace f4m_1410c3dc0 {
void FUN_140d06e20(void*, void*, int, int);

void FUN_1410c3dc0(void* apArg1, void* apArg2)
{
    FUN_140d06e20(apArg2, apArg1, 4, 4);
}
}   // namespace f4m_1410c3dc0

// @f4 0x1410c3de0
namespace f4m_1410c3de0 {
extern "C" void* FUN_140871640(void* param);
extern "C" void FUN_1410c3830(void* param, void* param2);

void FUN_1410c3de0(void* param)
{
    void* result = FUN_140871640(param);
    FUN_1410c3830(param, result);
}
}   // namespace f4m_1410c3de0

// @f4 0x1410c3e10
namespace f4m_1410c3e10 {
// An indexed entry whose compared value is exposed through its virtual table.
struct SearchEntry {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual uint32_t getValue() = 0;
};

// The searched collection: a virtual table, a pointer to the entry array and a count.
struct SearchList {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual uint32_t getTarget() = 0;

    char reserved[0x10];
    SearchEntry** entries;
    uint32_t count;
};

// Returns the first index after `start` whose entry matches the list's target value.
int FUN_1410c3e10(void*, SearchList* list, uint32_t start) {
    uint32_t target = list->getTarget();
    for (uint32_t i = start + 1; i < list->count; ++i) {
        if (list->entries[i]->getValue() == target)
            return i;
    }
    return -1;
}
}   // namespace f4m_1410c3e10

// @f4 0x1410c3e90
namespace f4m_1410c3e90 {
extern "C" BSFixedString* FUN_140871540();

struct CombatBehaviorTreeNode
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual BSFixedString* GetType() = 0;

    unsigned char pad0[0x10];
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;
};

// ValueChildSelector::Validate  // src: PDB 1.10.155
bool FUN_1410c3e90(CombatBehaviorTreeNode* node)
{
    bool bValid = true;
    bool bNodeTypeValid = bValid;
    const BSFixedString* pValueType = FUN_140871540();
    if (node->GetType()->pData != pValueType->pData)
        bNodeTypeValid = false;

    const BSFixedString* pChildType = FUN_140871540();
    bool bChildrenValid = bValid;
    unsigned int index = 0;

    if (node->uiChildCount > 0)
    {
        do
        {
            CombatBehaviorTreeNode* child = node->pChildArray[index];
            if (child->GetType()->pData != pChildType->pData)
                bChildrenValid = false;
            ++index;
        } while (index < node->uiChildCount);

        bool result = bNodeTypeValid;
        if (!bChildrenValid)
            result = false;
        return result;
    }
    return bNodeTypeValid;
}
}   // namespace f4m_1410c3e90

// @f4 0x1410c3f50
namespace f4m_1410c3f50 {
// src: PC_PDB_2019 0x1410c3f50
class CombatBehaviorTreeNode {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual int Validate() const;

    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;
};
class ChildSelectorBase {};
class ConditionalChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(CombatBehaviorTreeNode const* apNode, unsigned int auiCurrentChild) const;
};

unsigned int ConditionalChildSelector::SelectChild(CombatBehaviorTreeNode const* apNode, unsigned int auiCurrentChild) const
{
    unsigned int uiResult = 0xFFFFFFFF;
    for (unsigned int i = auiCurrentChild + 1; i < apNode->uiChildCount; ++i) {
        if (apNode->pChildArray[i]->Validate()) {
            uiResult = i;
            break;
        }
    }
    return uiResult;
}
}   // namespace f4m_1410c3f50

// @f4 0x1410c3fb0
namespace f4m_1410c3fb0 {
struct BehaviorNodeGroup;
struct FixedString;

const FixedString* FUN_140871540();
bool FUN_1410c3830(const BehaviorNodeGroup* group, const FixedString* nodeType);

bool FUN_1410c3fb0(const BehaviorNodeGroup* group)
{
    return FUN_1410c3830(group, FUN_140871540());
}
}   // namespace f4m_1410c3fb0

// @f4 0x1410c3fe0
namespace f4m_1410c3fe0 {
// FUN_1410c3fe0: calls virtual function 10 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_1410c3fe0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();  // 50
};

struct Object_1410c3fe0 {
    uint64_t unk00;  // 00

    void FUN_1410c3fe0(Inner_1410c3fe0* a_object);
};

void Object_1410c3fe0::FUN_1410c3fe0(Inner_1410c3fe0* a_object)
{
    a_object->Unk0A();
}
}   // namespace f4m_1410c3fe0

// @f4 0x1410c3ff0
namespace f4m_1410c3ff0 {
struct Value
{
    uint64_t unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual Value* unknown048();
};

Value* FUN_140871540(Object* object);

bool FUN_1410c3ff0(Object* object)
{
    bool result = true;
    Value* expected = FUN_140871540(object);
    Value* actual = object->unknown048();
    if (actual->unknown000 != expected->unknown000)
        result = false;
    return result;
}
}   // namespace f4m_1410c3ff0
