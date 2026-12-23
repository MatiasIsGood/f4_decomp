// src/f4staging/f4blk_1400b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1400b3010
namespace f4m_1400b3010 {
// Returns the object it is given unchanged.
void* FUN_1400b3010(void* object)
{
    return object;
}
}   // namespace f4m_1400b3010

// @f4 0x1400b3020
namespace f4m_1400b3020 {
void* FUN_1400b3020(void* value)
{
    return value;
}
}   // namespace f4m_1400b3020

// @f4 0x1400b3030
namespace f4m_1400b3030 {
// Returns the object itself.
void* FUN_1400b3030(void* self) { return self; }
}   // namespace f4m_1400b3030

// @f4 0x1400b3040
namespace f4m_1400b3040 {
// Returns the object itself.
void* FUN_1400b3040(void* self) { return self; }
}   // namespace f4m_1400b3040

// @f4 0x1400b3050
namespace f4m_1400b3050 {
// Returns the object itself.
void* FUN_1400b3050(void* self) { return self; }
}   // namespace f4m_1400b3050

// @f4 0x1400b3060
namespace f4m_1400b3060 {
// Returns the object itself.
void* FUN_1400b3060(void* self) { return self; }
}   // namespace f4m_1400b3060

// @f4 0x1400b3070
namespace f4m_1400b3070 {
struct Flags
{
	char pad00[0x20];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool FUN_1400b3070(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1400b3070

// @f4 0x1400b3080
namespace f4m_1400b3080 {
extern __declspec(thread) uint32_t DAT_146a8c8bc;

bool FUN_1400b3080()
{
    return ((DAT_146a8c8bc >> 3) & 1) ? true : false;
}
}   // namespace f4m_1400b3080

// @f4 0x1400b30b0
namespace f4m_1400b30b0 {
struct Slot { uint64_t value; uint64_t key; };
struct Table { uint32_t unk00; uint32_t mask; int32_t count; uint32_t index; };
Slot* FUN_1400b30b0(Table* self, Slot* table) {
  int n = self->count;
  Slot* result = nullptr;
  if (n) {
    uint32_t mask = self->mask - 1;
    do {
      self->index = (self->index - 1) & mask;
      Slot* s = &table[self->index];
      if (s->key == 0) result = s;
    } while (!result);
    self->count = n - 1;
  }
  return result;
}
}   // namespace f4m_1400b30b0

// @f4 0x1400b3100
namespace f4m_1400b3100 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1400b3100(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1400b3100

// @f4 0x1400b3110
namespace f4m_1400b3110 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1400b3110(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1400b3110

// @f4 0x1400b3120
namespace f4m_1400b3120 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1400b3120(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1400b3120

// @f4 0x1400b3130
namespace f4m_1400b3130 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1400b3130(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1400b3130

// @f4 0x1400b3140
namespace f4m_1400b3140 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1400b3140(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1400b3140

// @f4 0x1400b3150
namespace f4m_1400b3150 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1400b3150(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1400b3150

// @f4 0x1400b3160
namespace f4m_1400b3160 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1400b3160(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1400b3160

// @f4 0x1400b3170
namespace f4m_1400b3170 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    int8_t unk24;
};

int FUN_1400b3170(UnkObject* self) {
    return self->unk24;
}
}   // namespace f4m_1400b3170

// @f4 0x1400b3180
namespace f4m_1400b3180 {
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
    uint8_t unk50;
};

void* FUN_1400b3180(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_1400b3180

// @f4 0x1400b3190
namespace f4m_1400b3190 {
// A record whose first field is a pointer.
struct PointerFirstRecord
{
    void* first;                     // 0x00
};

// Returns the record's first pointer.
void* FUN_1400b3190(const PointerFirstRecord* record)
{
    return record->first;
}
}   // namespace f4m_1400b3190

// @f4 0x1400b31a0
namespace f4m_1400b31a0 {
struct Flags
{
	char pad00[0x20];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool FUN_1400b31a0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1400b31a0

// @f4 0x1400b31b0
namespace f4m_1400b31b0 {
extern __declspec(thread) uint32_t DAT_146a8c8bc;

bool FUN_1400b31b0()
{
    return ((DAT_146a8c8bc >> 2) & 1) ? true : false;
}
}   // namespace f4m_1400b31b0

// @f4 0x1400b31e0
namespace f4m_1400b31e0 {
struct Obj {
    char m_pad_0x0[0xf50];
    void* m_value;
};

void* FUN_1400b31e0(Obj* self) { return self->m_value; }
}   // namespace f4m_1400b31e0

// @f4 0x1400b31f0
namespace f4m_1400b31f0 {
struct Object_1400b31f0
{
    char pad00[0x360];
    uint32_t flags;     // 0x360
};

// Tests flag bit 1 of the object's flags word.
bool FUN_1400b31f0(Object_1400b31f0* o)
{
    return o->flags & 2 ? true : false;
}
}   // namespace f4m_1400b31f0

// @f4 0x1400b3200
namespace f4m_1400b3200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* FUN_141b41fe0(void*);

void FUN_1400b3200(Object* apArg1)
{
    FUN_141b41fe0(&apArg1->m8);
}
}   // namespace f4m_1400b3200

// @f4 0x1400b3210
namespace f4m_1400b3210 {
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
    uint8_t unk60;
};

void* FUN_1400b3210(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_1400b3210

// @f4 0x1400b3220
namespace f4m_1400b3220 {
struct Table3220 {
    uint32_t   unk00; // 0x0
    uint32_t   capacity; // 0x4
};


uint8_t* FUN_1400b3220(Table3220* self, uint8_t* table, unsigned int index)
{
    size_t mask = self->capacity - 1;
    return table + ((mask & (size_t)index) * 16);
}
}   // namespace f4m_1400b3220

// @f4 0x1400b3240
namespace f4m_1400b3240 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1400b3240(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1400b3240

// @f4 0x1400b3250
namespace f4m_1400b3250 {
void FUN_1400b3250(BSSpinLock* lock)
{
    _InterlockedIncrement((long*)&lock->lockCount);
}
}   // namespace f4m_1400b3250

// @f4 0x1400b3260
namespace f4m_1400b3260 {
// The compiler lowers a call to this function to a locked 32-bit increment;
// the new value is unused here.
extern "C" long _InterlockedIncrement(volatile long* Addend);

// The object type here is not identified; the stand-in models only the
// counter word at offset 0x14.
struct StandIn1400b3260 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    volatile long counter14;
};

static_assert(offsetof(StandIn1400b3260, counter14) == 0x14, "");

// Atomically increases the object's counter.
void FUN_1400b3260(StandIn1400b3260* object) {
    _InterlockedIncrement(&object->counter14);
}
}   // namespace f4m_1400b3260

// @f4 0x1400b3270
namespace f4m_1400b3270 {
extern "C" void FUN_141b10d50(void* base, void* functor, uint32_t cap, uint32_t itemSize);
extern "C" void* DAT_142c4a948;
struct Functor { void* vtbl; void* alloc; };
void FUN_1400b3270(void* self, uint32_t cap)
{
    Functor f;
    f.vtbl = &DAT_142c4a948;
    f.alloc = self;
    FUN_141b10d50((char*)self + 0x10, &f, cap, 4);
}
}   // namespace f4m_1400b3270

// @f4 0x1400b32d0
namespace f4m_1400b32d0 {
class MagicCaster;

// src: RTTI slot 9. InterruptCastImpl is inferred from the corresponding casting hooks.
extern "C" void FUN_1400b32d0(MagicCaster*, bool /* depleteEnergy */)
{
}
}   // namespace f4m_1400b32d0

// @f4 0x1400b33c0
namespace f4m_1400b33c0 {
// Tests whether both fields of a small object are null. // src: reasoned name

struct PairTest {
    void* first;
    void* second;
};

bool PairTest_IsEmpty(PairTest* self)
{
    return self->second == 0 && self->first == 0;
}
}   // namespace f4m_1400b33c0

// @f4 0x1400b33e0
namespace f4m_1400b33e0 {
struct Pair {
    uint64_t   first; // 0x0
    uint64_t   second; // 0x8
};


bool FUN_1400b33e0(Pair* self)
{
    return self->second == 0 && self->first == 0;
}
}   // namespace f4m_1400b33e0

// @f4 0x1400b3400
namespace f4m_1400b3400 {
struct Pair {
    uint64_t   first; // 0x0
    uint64_t   second; // 0x8
};


bool FUN_1400b3400(Pair* self)
{
    return self->second == 0 && self->first == 0;
}
}   // namespace f4m_1400b3400

// @f4 0x1400b3420
namespace f4m_1400b3420 {
// Tests whether a small object has no pointer and no flag set. // src: reasoned name

struct EmptyTest {
    int flag;
    int unused04;
    void* pointer;
};

bool EmptyTest_IsEmpty(EmptyTest* self)
{
    return self->pointer == 0 && self->flag == 0;
}
}   // namespace f4m_1400b3420

// @f4 0x1400b3440
namespace f4m_1400b3440 {
struct Obj {
    char m_pad_0x0[0x28];
    int m_value;
};

bool FUN_1400b3440(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1400b3440

// @f4 0x1400b3450
namespace f4m_1400b3450 {
struct Obj {
    char m_pad_0x0[0x28];
    int m_value;
};

bool FUN_1400b3450(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1400b3450

// @f4 0x1400b3460
namespace f4m_1400b3460 {
struct Obj {
    char m_pad_0x0[0x30];
    int m_value;
};

bool FUN_1400b3460(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1400b3460

// @f4 0x1400b3470
namespace f4m_1400b3470 {
struct Node {
    uint64_t   value; // 0x0
    void*      next; // 0x8
};


bool FUN_1400b3470(Node* self, Node* key)
{
    if (self) {
        uint64_t value = key->value;
        do {
            if (self->value == value) break;
            self = (Node*)self->next;
        } while (self);
    }
    return self != nullptr;
}
}   // namespace f4m_1400b3470

// @f4 0x1400b3490
namespace f4m_1400b3490 {
struct Node {
    uint64_t   value; // 0x0
    void*      next; // 0x8
};


bool FUN_1400b3490(Node* self, Node* key)
{
    if (self) {
        uint64_t value = key->value;
        do {
            if (self->value == value) break;
            self = (Node*)self->next;
        } while (self);
    }
    return self != nullptr;
}
}   // namespace f4m_1400b3490

// @f4 0x1400b34b0
namespace f4m_1400b34b0 {
struct Node {
    uint64_t   value; // 0x0
    void*      next; // 0x8
};


bool FUN_1400b34b0(Node* self, Node* key)
{
    if (self) {
        uint64_t value = key->value;
        do {
            if (self->value == value) break;
            self = (Node*)self->next;
        } while (self);
    }
    return self != nullptr;
}
}   // namespace f4m_1400b34b0

// @f4 0x1400b34d0
namespace f4m_1400b34d0 {
struct Node {
    uint32_t   value; // 0x0
    uint32_t unk004;
    void*      next; // 0x8
};


bool FUN_1400b34d0(Node* self, Node* key)
{
    if (self) {
        uint32_t value = key->value;
        do {
            if (self->value == value) break;
            self = (Node*)self->next;
        } while (self);
    }
    return self != nullptr;
}
}   // namespace f4m_1400b34d0

// @f4 0x1400b34f0
namespace f4m_1400b34f0 {
struct Self1400b34f0 {
    void* f000; void* f008; void* f010;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x18
bool FUN_1400b34f0(Self1400b34f0* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_1400b34f0

// @f4 0x1400b3500
namespace f4m_1400b3500 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_1400b3500(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 1);
}
}   // namespace f4m_1400b3500

// @f4 0x1400b3510
namespace f4m_1400b3510 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_1400b3510(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 2);
}
}   // namespace f4m_1400b3510

// @f4 0x1400b3520
namespace f4m_1400b3520 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSLocationRefTypePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSLocationRefType*));
}
}   // namespace f4m_1400b3520

// @f4 0x1400b3550
namespace f4m_1400b3550 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFormPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESForm*));
}
}   // namespace f4m_1400b3550

// @f4 0x1400b3580
namespace f4m_1400b3580 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSKeywordPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSKeyword*));
}
}   // namespace f4m_1400b3580

// @f4 0x1400b35b0
namespace f4m_1400b35b0 {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraPowerLinks_ElementArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(ExtraPowerLinks::Element) */);
}
}   // namespace f4m_1400b35b0

// @f4 0x1400b35e0
namespace f4m_1400b35e0 {
struct FACTION_RANK;  // FACTION_RANK

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void FACTION_RANKArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(FACTION_RANK) */);
}
}   // namespace f4m_1400b35e0

// @f4 0x1400b3610
namespace f4m_1400b3610 {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraFollower_FollowerInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(ExtraFollower::FollowerInfo) */);
}
}   // namespace f4m_1400b3610

// @f4 0x1400b3640
namespace f4m_1400b3640 {
struct ExtraLinkedRefChildren_LinkedRefChild;  // ExtraLinkedRefChildren::LinkedRefChild

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRefChildren_LinkedRefChildArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraLinkedRefChildren_LinkedRefChildArraySmall16::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 16  /* sizeof(ExtraLinkedRefChildren::LinkedRefChild) */);
}
}   // namespace f4m_1400b3640

// @f4 0x1400b3680
namespace f4m_1400b3680 {
struct BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1400b3680

// @f4 0x1400b36b0
namespace f4m_1400b36b0 {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void FUN_1400b36b0(ParallelTable* dest, uint32_t destIndex, ParallelTable* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0)
    {
        memcpy_s(&dest->words[destIndex], count * sizeof(uint32_t), &source->words[sourceIndex], count * sizeof(uint32_t));
        memcpy_s(&dest->entries[destIndex], count * sizeof(uint64_t), &source->entries[sourceIndex], count * sizeof(uint64_t));
    }
}
}   // namespace f4m_1400b36b0

// @f4 0x1400b3740
namespace f4m_1400b3740 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1400b3740(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1400b3740

// @f4 0x1400b3790
namespace f4m_1400b3790 {
// Does nothing (an empty override or callback).
void FUN_1400b3790()
{
}
}   // namespace f4m_1400b3790

// @f4 0x1400b37a0
namespace f4m_1400b37a0 {
// Does nothing (an empty override or callback).
void FUN_1400b37a0()
{
}
}   // namespace f4m_1400b37a0

// @f4 0x1400b37b0
namespace f4m_1400b37b0 {
// Does nothing (an empty override or callback).
void FUN_1400b37b0()
{
}
}   // namespace f4m_1400b37b0

// @f4 0x1400b37c0
namespace f4m_1400b37c0 {
// Does nothing (an empty override or callback).
void FUN_1400b37c0()
{
}
}   // namespace f4m_1400b37c0

// @f4 0x1400b37d0
namespace f4m_1400b37d0 {
void FUN_1400b37d0()
{
}
}   // namespace f4m_1400b37d0

// @f4 0x1400b37e0
namespace f4m_1400b37e0 {
void* FUN_1400b37e0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1400b37e0

// @f4 0x1400b37f0
namespace f4m_1400b37f0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1400b37f0(Obj* self) { return (Obj*)((char*)self + 0xe00); }
}   // namespace f4m_1400b37f0

// @f4 0x1400b3800
namespace f4m_1400b3800 {
void* FUN_1400b3800(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1400b3800

// @f4 0x1400b3810
namespace f4m_1400b3810 {
// FUN_1400b3810: returns the 32-bit handle at +0x10 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1400b3810 {
    Handle_1400b3810(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1400b3810 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t handle;  // 10

    Handle_1400b3810 FUN_1400b3810();
};

Handle_1400b3810 Object_1400b3810::FUN_1400b3810()
{
    return Handle_1400b3810(handle);
}
}   // namespace f4m_1400b3810

// @f4 0x1400b3820
namespace f4m_1400b3820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1400b3820(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1400b3820

// @f4 0x1400b3830
namespace f4m_1400b3830 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400b3830 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1400b3830(Owner_1400b3830* p) { return p->value; }
}   // namespace f4m_1400b3830

// @f4 0x1400b3840
namespace f4m_1400b3840 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400b3840 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1400b3840(Owner_1400b3840* p) { return p->value; }
}   // namespace f4m_1400b3840

// @f4 0x1400b3850
namespace f4m_1400b3850 {
unsigned int FUN_1400b3850(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1400b3850

// @f4 0x1400b3860
namespace f4m_1400b3860 {
unsigned int FUN_1400b3860(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1400b3860

// @f4 0x1400b3870
namespace f4m_1400b3870 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400b3870 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int FUN_1400b3870(Owner_1400b3870* p) { return p->value; }
}   // namespace f4m_1400b3870

// @f4 0x1400b3880
namespace f4m_1400b3880 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1400b3880(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1400b3880

// @f4 0x1400b3890
namespace f4m_1400b3890 {
// FUN_1400b3890: whether the 32-bit value at +0x18 is not zero.
// src: reasoned (name unknown)
struct Object_1400b3890 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t value;  // 18

    bool FUN_1400b3890();
};

bool Object_1400b3890::FUN_1400b3890()
{
    return value != 0;
}
}   // namespace f4m_1400b3890

// @f4 0x1400b38a0
namespace f4m_1400b38a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400b38a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1400b38a0(Owner_1400b38a0* p) { return p->value; }
}   // namespace f4m_1400b38a0

// @f4 0x1400b38b0
namespace f4m_1400b38b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1400b38b0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1400b38b0();
};

void* Cls1400b38b0::FUN_1400b38b0()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1400b38b0

// @f4 0x1400b38d0
namespace f4m_1400b38d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1400b38d0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1400b38d0();
};

void* Cls1400b38d0::FUN_1400b38d0()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1400b38d0

// @f4 0x1400b38f0
namespace f4m_1400b38f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1400b38f0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1400b38f0();
};

void* Cls1400b38f0::FUN_1400b38f0()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1400b38f0

// @f4 0x1400b3910
namespace f4m_1400b3910 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1400b3910 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1400b3910();
};

void* Cls1400b3910::FUN_1400b3910()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1400b3910

// @f4 0x1400b3930
namespace f4m_1400b3930 {
struct S_1400b3930 {
    unsigned char unk00[0x20];
    void* a;   // 0x20
    void* b;   // 0x28
};

bool FUN_1400b3930(S_1400b3930* self)
{
    return self->a == nullptr && self->b == nullptr;
}
}   // namespace f4m_1400b3930

// @f4 0x1400b3950
namespace f4m_1400b3950 {
// FUN_1400b3950: returns the 32-bit handle at +0x1C by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1400b3950 {
    Handle_1400b3950(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1400b3950 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t handle;  // 1C

    Handle_1400b3950 FUN_1400b3950();
};

Handle_1400b3950 Object_1400b3950::FUN_1400b3950()
{
    return Handle_1400b3950(handle);
}
}   // namespace f4m_1400b3950

// @f4 0x1400b3960
namespace f4m_1400b3960 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400b3960 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int FUN_1400b3960(Owner_1400b3960* p) { return p->value; }
}   // namespace f4m_1400b3960

// @f4 0x1400b3970
namespace f4m_1400b3970 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_1400b3970(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1400b3970

// @f4 0x1400b3980
namespace f4m_1400b3980 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1400b3980 {
    uint8_t unknown0[12];
    int value;
};

// Reads the value through argument 1.
int FUN_1400b3980(Owner_1400b3980* p) { return p->value; }
}   // namespace f4m_1400b3980

// @f4 0x1400b3990
namespace f4m_1400b3990 {
class NiAVObject {
public:
    bool FUN_1400b3990();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_1400b3990()
{
    return flags == 0;
}
}   // namespace f4m_1400b3990

// @f4 0x1400b39a0
namespace f4m_1400b39a0 {
struct Object
{
    uint64_t unknown000;
};

bool FUN_1400b39a0(Object* object)
{
    return object->unknown000 == 0;
}
}   // namespace f4m_1400b39a0

// @f4 0x1400b39b0
namespace f4m_1400b39b0 {
struct Obj {
    char m_pad_0x0[0x28];
    int m_value;
};

bool FUN_1400b39b0(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1400b39b0

// @f4 0x1400b39c0
namespace f4m_1400b39c0 {
extern int DAT_1458d0698;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0690[];
void FUN_1401b2d50(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b543e0();

void* FUN_1400b39c0()
{
    if ((DAT_1458d0698 & 1) == 0)
    {
        DAT_1458d0698 = DAT_1458d0698 | 1;
        FUN_1401b2d50(DAT_1458d0690, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b543e0);
    }
    return DAT_1458d0690;
}
}   // namespace f4m_1400b39c0

// @f4 0x1400b3a20
namespace f4m_1400b3a20 {
extern int DAT_1458d0688;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0680[];
void FUN_141b42740(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b543f0();

void* FUN_1400b3a20()
{
    if ((DAT_1458d0688 & 1) == 0)
    {
        DAT_1458d0688 = DAT_1458d0688 | 1;
        FUN_141b42740(DAT_1458d0680, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b543f0);
    }
    return DAT_1458d0680;
}
}   // namespace f4m_1400b3a20

// @f4 0x1400b3e50
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400b3e50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1400b5a30(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1400b3e50(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_1400b5a30(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1400b3e50
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400b3fa0
namespace f4m_1400b3fa0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
uint32_t FUN_141b22460(void*);

void FUN_1400b3fa0(void* object)
{
    if (object != 0) {
        if (FUN_141b22460(object) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1400b3fa0

// @f4 0x1400b3ff0
namespace f4m_1400b3ff0 {
class MemoryManager;

struct ReferencedResourceStorage1400b3ff0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1401bdc10(ReferencedResourceStorage1400b3ff0* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1400b3ff0(ReferencedResourceStorage1400b3ff0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1401bdc10(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1400b3ff0
