// src/f4staging/f4blk_142470000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142476140
namespace f4m_142476140 {
// src: modding community (Scaleform heap interface)
struct AllocInfo {
    uint32_t statId;
};

// The unmodeled methods preserve the positions of the two heap operations.
class MemoryHeap {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void* allocation) = 0;
    virtual void Slot13() = 0;
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info) = 0;
};

extern MemoryHeap* DAT_146577eb0;

// src: reasoned names from the composite key and the rehash loop
struct HashKey {
    uint64_t identity;
    uint16_t part0;
    uint16_t part1;
    uint16_t part2;
    uint16_t part3;
    uint16_t part4;
    uint16_t part5;
};

struct HashEntry {
    int64_t next;
    size_t hash;
    const HashKey* key;
    void* value;
};

struct HashTable {
    size_t count;
    size_t mask;
    HashEntry entries[1]; // The allocation reserves space for all entries.
};

struct HashSet {
    HashTable* table;
};

extern unsigned FUN_142040390(size_t value);
extern void FUN_142472aa0(HashSet* set, const void* owner, const HashKey* const* key, size_t hash);
extern void FUN_142473b20(HashSet* set, const void* owner);

// src: reasoned name from the allocation and reinsertion of occupied entries
void RehashSet(HashSet* set, const void* owner, size_t requestedCapacity)
{
    if (requestedCapacity == 0) {
        FUN_142473b20(set, owner);
        return;
    }

    size_t capacity;
    if (requestedCapacity < 8) {
        capacity = 8;
    } else {
        capacity = size_t(1) << (FUN_142040390(requestedCapacity - 1) + 1);
    }

    AllocInfo info = {75};
    HashSet replacement = {0};
    replacement.table = static_cast<HashTable*>(
        DAT_146577eb0->AllocAutoHeap(owner, sizeof(size_t) * 2 + capacity * sizeof(HashEntry), &info));
    replacement.table->count = 0;
    replacement.table->mask = capacity - 1;
    for (size_t i = 0; i < capacity; ++i) {
        replacement.table->entries[i].next = -2;
    }

    if (set->table) {
        const size_t mask = set->table->mask;
        for (size_t i = 0; i <= mask; ++i) {
            HashTable* oldTable = set->table;
            HashEntry& entry = oldTable->entries[i];
            if (entry.next != -2) {
                const HashKey& key = *entry.key;
                size_t hash = (size_t(key.part4) * 2) ^ key.part5 ^ key.part3 ^ key.part2 ^
                              key.part1 ^ key.part0 ^ (key.identity >> 6) ^ key.identity;
                FUN_142472aa0(&replacement, owner, &entry.key, hash);
                entry.next = -2;
            }
        }
        DAT_146577eb0->Free(set->table);
    }
    set->table = replacement.table;
}
}   // namespace f4m_142476140

// @f4 0x1424762c0
namespace f4m_1424762c0 {
namespace Scaleform { namespace Render {

struct GlyphNode
{
    uint8_t pad00[0x30];
    uint16_t x;     // 0x30
    uint16_t y;     // 0x32
    uint16_t w;     // 0x34
};

struct GlyphBand;

struct GlyphSlot;
struct ListNode
{
    GlyphSlot* pNext;
    GlyphSlot* pPrev;
};

struct GlyphSlot
{
    GlyphSlot* pNext;               // 0x00 (ListNode)
    GlyphSlot* pPrev;               // 0x08
    GlyphNode* pRoot;               // 0x10
    GlyphSlot* pPrevInBand;         // 0x18
    GlyphSlot* pNextInBand;         // 0x20
    GlyphSlot* pPrevActive;         // 0x28
    GlyphSlot* pNextActive;         // 0x30
    GlyphBand* pBand;               // 0x38
    uint16_t TextureId;             // 0x40
    uint16_t x;                     // 0x42
    uint16_t w;                     // 0x44
};

struct SlotList
{
    ListNode Root;
    void PushBack(GlyphSlot* n)
    {
        n->pPrev = Root.pPrev;
        n->pNext = (GlyphSlot*)&Root;
        Root.pPrev->pNext = n;
        Root.pPrev = n;
    }
};

struct ActiveList
{
    GlyphSlot Root;
    void PushBack(GlyphSlot* n)
    {
        n->pNextActive = Root.pNextActive;
        n->pPrevActive = &Root;
        Root.pNextActive->pPrevActive = n;
        Root.pNextActive = n;
    }
};

class GlyphQueue
{
private:
    void splitGlyph(GlyphSlot* slot, bool left, unsigned int w);
    GlyphSlot* initNewSlot(GlyphBand* pband, unsigned int x, unsigned int w);

public:
    uint8_t pad00[0x48];
    SlotList SlotQueue;             // 0x48
    unsigned int SlotQueueSize;     // 0x58
    uint8_t pad5c[0x04];
    ActiveList ActiveSlots;         // 0x60
};

// src: PC_PDB_2019 0x1424762c0
void GlyphQueue::splitGlyph(GlyphSlot* slot, bool left, unsigned int w)
{
    GlyphNode* node = slot->pRoot;
    GlyphBand* band = slot->pBand;
    unsigned int rest = node->w - w;
    GlyphSlot* newSlot;
    if (left) {
        newSlot = initNewSlot(band, node->x, rest);
        GlyphSlot* prev = slot->pPrevInBand;
        newSlot->pNextInBand = slot;
        newSlot->pPrevInBand = prev;
        prev->pNextInBand = newSlot;
        slot->x += rest;
        slot->pPrevInBand = newSlot;
        node->x = slot->x;
    } else {
        newSlot = initNewSlot(band, node->x + w, rest);
        GlyphSlot* next = slot->pNextInBand;
        newSlot->pNextInBand = next;
        newSlot->pPrevInBand = slot;
        next->pPrevInBand = newSlot;
        slot->pNextInBand = newSlot;
    }
    node->w = w;
    slot->w -= rest;

    SlotQueue.PushBack(newSlot);
    SlotQueueSize++;
    ActiveSlots.PushBack(newSlot);
}

}}
}   // namespace f4m_1424762c0

// @f4 0x1424763b0
namespace f4m_1424763b0 {
struct Glyph_1424763b0
{
    char pad00[0x34];
    uint16_t width;                 // 0x34
};

struct Slot_1424763b0
{
    Slot_1424763b0* prev;           // 0x00: free/used list links
    Slot_1424763b0* next;           // 0x08
    Glyph_1424763b0* glyph;         // 0x10
    Slot_1424763b0* prevInBand;     // 0x18
    Slot_1424763b0* nextInBand;     // 0x20
    Slot_1424763b0* prevActive;     // 0x28
    Slot_1424763b0* nextActive;     // 0x30
    void* band;                     // 0x38
    uint16_t pad40;
    uint16_t x;                     // 0x42
    uint16_t width;                 // 0x44
};

// Intrusive list root (links at +0/+8 of the slot).
struct SlotList_1424763b0
{
    void PushFront(Slot_1424763b0* slot)
    {
        slot->next = next;
        slot->prev = (Slot_1424763b0*)this;
        next->prev = slot;
        next = slot;
    }

    Slot_1424763b0* prev;           // 0x00
    Slot_1424763b0* next;           // 0x08
};

// Intrusive list whose root is a slot (links at +0x28/+0x30).
struct ActiveSlotList_1424763b0
{
    void PushFront(Slot_1424763b0* slot)
    {
        slot->nextActive = root.nextActive;
        slot->prevActive = &root;
        root.nextActive->prevActive = slot;
        root.nextActive = slot;
    }

    Slot_1424763b0 root;
};

class GlyphSlotManager_1424763b0
{
public:
    Slot_1424763b0* FUN_142475810(void* band, uint32_t x, uint32_t width);
    void FUN_1424763b0(Slot_1424763b0* slot, uint32_t width);

    char pad00[0x48];
    SlotList_1424763b0 slots;       // 0x48
    uint32_t slotCount;             // 0x58
    uint32_t pad5C;
    ActiveSlotList_1424763b0 active;    // 0x60
};

// Shrinks the slot to width, putting the remainder in a new slot after it in the band and at the front of both lists.
void GlyphSlotManager_1424763b0::FUN_1424763b0(Slot_1424763b0* slot, uint32_t width)
{
    Slot_1424763b0* rest = FUN_142475810(slot->band, slot->x + width, slot->width - width);
    slot->width = (uint16_t)width;
    slot->glyph->width = (uint16_t)width;

    slots.PushFront(rest);
    ++slotCount;

    Slot_1424763b0* following = slot->nextInBand;
    rest->prevInBand = slot;
    rest->nextInBand = following;
    following->prevInBand = rest;
    slot->nextInBand = rest;

    active.PushFront(rest);
}
}   // namespace f4m_1424763b0

// @f4 0x1424764d0
namespace f4m_1424764d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    __int64 m18; // +0x18
    uint8_t pad20[0x18];
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    void* me8; // +0xe8
    void* mf0; // +0xf0
    uint8_t padf8[0x18];
    void* m110; // +0x110
    void* m118; // +0x118
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_14302b4c0[];

Object* FUN_1424764d0(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m8 = apArg3;
    apArg1->m0 = DAT_14302b4c0;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m18)[0] = 0x2000;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->m10 = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    apArg1->m38 = sub;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = sub;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = sub;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->ma0)[0] = sub;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    (&apArg1->mc8)[0] = sub;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    (&apArg1->me0)[0] = sub;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->m110 = 0;
    apArg1->m118 = 0;
    return apArg1;
}
}   // namespace f4m_1424764d0

// @f4 0x1424765a0
namespace f4m_1424765a0 {
// Eight-byte queue element.
struct QueueSlot
{
    uint64_t value;
};

// Queue stored in blocks of four slots; the block table sits at 0x20.
struct BlockedQueue
{
    uint8_t headerData[0x20];
    QueueSlot** blocks;  // 0x20
};

// Address of the slot at index.
QueueSlot* FUN_1424765a0(BlockedQueue* queue, size_t index)
{
    return &queue->blocks[index >> 2][index & 3];
}
}   // namespace f4m_1424765a0

// @f4 0x1424765c0
namespace f4m_1424765c0 {
uint64_t FUN_1424765c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + ((arg2 >> 4) * 8));
    return value2 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) & 15)) * 4);
}
}   // namespace f4m_1424765c0

// @f4 0x1424765e0
namespace f4m_1424765e0 {
// A small record whose third field holds a base value callers offset into.
struct UnkRecord1424765e0 {
    void* unk00;
    void* unk08;
    uint64_t unk10;
};

// Returns the record's base value plus the caller's offset.
uint64_t FUN_1424765e0(UnkRecord1424765e0* record, uint64_t offset) {
    return record->unk10 + offset;
}
}   // namespace f4m_1424765e0

// @f4 0x1424765f0
namespace f4m_1424765f0 {
extern uint8_t DAT_142eeade0[];
void FUN_14213f3f0(uint64_t);
void FUN_140003110(uint64_t);

uint64_t * FUN_1424765f0(uint64_t *argument1,uint32_t argument2)

{
  FUN_14213f3f0((uint64_t)(argument1 + 2));
  *argument1 = (uint64_t)DAT_142eeade0;
  if ((argument2 & 1) != 0) {
    FUN_140003110((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1424765f0

// @f4 0x142476630
namespace f4m_142476630 {
void FUN_1424769d0();

void FUN_142476630(void)
{
    FUN_1424769d0();
    return;
}
}   // namespace f4m_142476630

// @f4 0x142476640
namespace f4m_142476640 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t count008;
    uint8_t unknown010[0x10];
    uint64_t** unknown020;
};

uint64_t* FUN_142476640(Object* object)
{
    uint64_t index = object->count008 - 1;
    uint64_t bucket = index >> 2;
    uint64_t slot = index & 3;
    return object->unknown020[bucket] + slot;
}
}   // namespace f4m_142476640

// @f4 0x142476660
namespace f4m_142476660 {
struct SegmentedStack
{
    void* allocator;
    size_t size;
    size_t capacity;
    size_t blockCapacity;
    uint32_t** blocks;
};

uint32_t* FUN_142476660(SegmentedStack* stack)
{
    const size_t index = stack->size - 1;
    return &stack->blocks[index / 16][index % 16];
}
}   // namespace f4m_142476660

// @f4 0x142476680
namespace f4m_142476680 {
void FUN_142476680(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_142476680

// @f4 0x142476690
namespace f4m_142476690 {
struct Block_142476690
{
    char pad00[0x30];
    uint64_t f30, f38, f40, f48;
    uint64_t f50;
    uint64_t f58, f60, f68, f70;
    uint64_t f78;
    uint64_t f80, f88;
    uint64_t f90;
    uint64_t f98, fa0, fa8, fb0;
    uint64_t fb8;
    uint64_t fc0, fc8;
    uint64_t fd0;
    uint64_t fd8, fe0;
};

void FUN_14213f3f0(Block_142476690* block);

struct Owner_142476690 { char pad[0x10]; Block_142476690 block; };
void FUN_142476690(Owner_142476690* self)
{
    
    self->block.f40 = 0;
    self->block.f38 = 0;
    self->block.f30 = 0;
    self->block.f48 = 0;
    self->block.f68 = 0;
    self->block.f60 = 0;
    self->block.f58 = 0;
    self->block.f70 = 0;
    self->block.f80 = 0;
    self->block.f88 = 0;
    self->block.fa8 = 0;
    self->block.fa0 = 0;
    self->block.f98 = 0;
    self->block.fb0 = 0;
    self->block.fc0 = 0;
    self->block.fc8 = 0;
    self->block.fd8 = 0;
    self->block.fe0 = 0;
    FUN_14213f3f0(&self->block);
}
}   // namespace f4m_142476690

// @f4 0x142476710
namespace f4m_142476710 {
class StandInClass {
public:
    void FUN_142476710();
};

void StandInClass::FUN_142476710()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142476710

// @f4 0x142476730
namespace f4m_142476730 {
class StandInClass {
public:
    void FUN_142476730();
};

void StandInClass::FUN_142476730()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142476730

// @f4 0x142476750
namespace f4m_142476750 {
struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};


void FUN_142476750(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
}
}   // namespace f4m_142476750

// @f4 0x142476760
namespace f4m_142476760 {
// FUN_142476760: clears the two pointers at +8 and +0x10.

struct PointerPairHolder
{
    void FUN_142476760();

    void* unk00;
    void* first;
    void* second;
};

void PointerPairHolder::FUN_142476760()
{
    first = 0;
    second = 0;
}
}   // namespace f4m_142476760

// @f4 0x142476770
namespace f4m_142476770 {
struct Sizer {
    char pad[0x110]; float x, y, lastX, lastY;
    void FUN_1424769d0(float, float);
    void FUN_142476770();
};
void Sizer::FUN_142476770() {
    if (lastX != x || lastY != y) FUN_1424769d0(x, y);
}
}   // namespace f4m_142476770

// @f4 0x1424767b0
namespace f4m_1424767b0 {
// Does nothing (an empty override or callback).
void FUN_1424767b0()
{
}
}   // namespace f4m_1424767b0

// @f4 0x142476920
namespace f4m_142476920 {
// Scaleform::Render::GlyphFitter // src: PDB 1.10.155
struct GlyphFitter {
    char pad[0x118];
    float LastXf; // src: PDB 1.10.155
};

float FUN_142476920(GlyphFitter* pGlyphFitter) // src: PDB 1.10.155
{
    return pGlyphFitter->LastXf;
}
}   // namespace f4m_142476920

// @f4 0x142476930
namespace f4m_142476930 {
// FUN_142476930: returns the float at +0x11C.
// src: reasoned (name unknown)
struct Object_142476930 {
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
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint32_t unk118;  // 118
    float    value;  // 11C

    float FUN_142476930();
};

float Object_142476930::FUN_142476930()
{
    return value;
}
}   // namespace f4m_142476930

// @f4 0x142476940
namespace f4m_142476940 {
// Does nothing (an empty override or callback).
void FUN_142476940()
{
}
}   // namespace f4m_142476940

// @f4 0x142476950
namespace f4m_142476950 {
// Returns a null value for this interface slot.
int FUN_142476950()
{
    return 0;
}
}   // namespace f4m_142476950

// @f4 0x142476960
namespace f4m_142476960 {
// FUN_142476960: returns zero; no arguments, no calls.
int FUN_142476960()
{
    return 0;
}
}   // namespace f4m_142476960

// @f4 0x142476970
namespace f4m_142476970 {
int FUN_142476970()
{
    return 0;
}
}   // namespace f4m_142476970

// @f4 0x142476980
namespace f4m_142476980 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142476980(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142476980

// @f4 0x142476990
namespace f4m_142476990 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142476990(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142476990

// @f4 0x1424769a0
namespace f4m_1424769a0 {
// Does nothing (an empty override or callback).
void FUN_1424769a0()
{
}
}   // namespace f4m_1424769a0

// @f4 0x1424769b0
namespace f4m_1424769b0 {
// Name unknown: trivial zero-returning leaf.
int FUN_1424769b0() { return 0; }
}   // namespace f4m_1424769b0

// @f4 0x1424769c0
namespace f4m_1424769c0 {
// Returns zero.
int FUN_1424769c0() { return 0; }
}   // namespace f4m_1424769c0

// @f4 0x1424769d0
namespace f4m_1424769d0 {
namespace Scaleform {
namespace Render {

struct GlyphVertex
{
    int16_t x;
    int16_t y;
};

struct ContourRecord
{
    char pad00[4];
    uint32_t numVertices;
};

struct ContourArray
{
    char pad00[8];
    uint64_t size;               // 0x08
    uint64_t numPages;           // 0x10
    char pad18[0x20 - 0x18];
    ContourRecord** pages;       // 0x20
};

struct VertexArray
{
    char pad00[8];
    uint64_t size;               // 0x08
    uint64_t numPages;           // 0x10
    char pad18[0x20 - 0x18];
    GlyphVertex** pages;         // 0x20
};

void FUN_142476e70(void* vertices, uint64_t block);

class GlyphFitter
{
public:
    void LineTo(float x, float y);

private:
    char pad00[0x38];
    ContourArray contours;       // 0x38
    VertexArray vertices;        // 0x60
    char pad88[0x118 - 0x88];
    float lastXf;                // 0x118
    float lastYf;                // 0x11c
};

// src: PC_PDB_2019 0x1424769d0
void GlyphFitter::LineTo(float x, float y)
{
    VertexArray* pVertices = &vertices;
    uint64_t size = pVertices->size;
    GlyphVertex* last = &pVertices->pages[(size - 1) >> 4][(size - 1) & 0xf];

    GlyphVertex tv;
    tv.x = (int16_t)x;
    tv.y = (int16_t)y;
    if (tv.x != last->x || tv.y != last->y)
    {
        uint64_t block = size >> 4;
        if (block >= pVertices->numPages)
            FUN_142476e70(pVertices, block);
        pVertices->pages[block][pVertices->size & 0xf] = tv;
        ++pVertices->size;

        ContourArray* pContours = &contours;
        uint64_t contourIndex = pContours->size - 1;
        ++pContours->pages[contourIndex >> 2][contourIndex & 3].numVertices;
    }

    lastXf = x;
    lastYf = y;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1424769d0

// @f4 0x142476ab0
namespace f4m_142476ab0 {
struct PathCommand
{
	uint32_t index;  // 00
	uint32_t type;   // 04
};

struct PathVertex
{
	int16_t x;  // 00
	int16_t y;  // 02
};

struct HashTbl_142476dd0
{
	void PushBack(const PathCommand& a_value);

	uint64_t      unk00;     // 00
	size_t        size;      // 08
	size_t        numPages;  // 10
	uint64_t      unk18;     // 18
	PathCommand** pages;     // 20
};

struct HashTbl_142476e70
{
	void PushBack(const PathVertex& a_value);

	uint64_t     unk00;     // 00
	size_t       size;      // 08
	size_t       numPages;  // 10
	uint64_t     unk18;     // 18
	PathVertex** pages;     // 20
};

void* ReserveSlot_142476dd0(HashTbl_142476dd0* a_table, size_t a_page);
void* ReserveSlot_142476e70(HashTbl_142476e70* a_table, size_t a_page);

inline void HashTbl_142476dd0::PushBack(const PathCommand& a_value)
{
	size_t page = size >> 2;
	if (page >= numPages)
		ReserveSlot_142476dd0(this, page);
	pages[page][size & 3] = a_value;
	++size;
}

inline void HashTbl_142476e70::PushBack(const PathVertex& a_value)
{
	size_t page = size >> 4;
	if (page >= numPages)
		ReserveSlot_142476e70(this, page);
	pages[page][size & 0xF] = a_value;
	++size;
}

class PathBuilder
{
public:
	void FUN_142476ab0(float a_x, float a_y);

	uint8_t           unk000[0x38];
	HashTbl_142476dd0 commands;  // 38
	HashTbl_142476e70 vertices;  // 60
	uint8_t           unk088[0x88];
	float             lastX;     // 110
	float             lastY;     // 114
	float             startX;    // 118
	float             startY;    // 11C
};

void PathBuilder::FUN_142476ab0(float a_x, float a_y)
{
	PathCommand command;
	command.index = static_cast<uint32_t>(vertices.size);
	command.type = 1;
	PathVertex vertex;
	vertex.x = static_cast<int16_t>(a_x);
	vertex.y = static_cast<int16_t>(a_y);
	commands.PushBack(command);
	vertices.PushBack(vertex);
	lastX = a_x;
	lastY = a_y;
	startX = a_x;
	startY = a_y;
}
}   // namespace f4m_142476ab0

// @f4 0x142476bc0
namespace f4m_142476bc0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    uint64_t** blocks;
};

void FUN_142476dd0(Object* object, uint64_t blockIndex);

void FUN_142476bc0(Object* object, uint64_t* value)
{
    uint64_t blockIndex = object->count >> 2;
    if (blockIndex >= object->capacity)
        FUN_142476dd0(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 3;
    object->blocks[blockIndex][slot] = *value;
    ++object->count;
}
}   // namespace f4m_142476bc0

// @f4 0x142476c20
namespace f4m_142476c20 {
uint64_t FUN_142476e70(uint64_t, uint64_t);

uint32_t FUN_142476c20(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!((value151 >> 4) < value291)) {
        FUN_142476e70(arg1, (value151 >> 4));
    }
    const uint32_t value431 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value461 + ((value151 >> 4) * 8));
    *reinterpret_cast<uint32_t*>(value521 + (static_cast<uint64_t>((value431 & 15)) * 4)) = value501;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + 1);
    return value501;
}
}   // namespace f4m_142476c20

// @f4 0x142476c80
namespace f4m_142476c80 {
struct Heap;
void* FUN_14207ffe0(Heap* heap, size_t size);

// A zero-filled byte buffer that only grows; its storage comes from a heap that is released as a whole.
struct GrowBuffer {
    void FUN_142476c80(size_t newSize);

    Heap* heap;
    size_t size;
    void* data;
};

// Sets the buffer's size. Growing allocates a new zeroed block and copies the old contents into it.
void GrowBuffer::FUN_142476c80(size_t newSize)
{
    if (newSize > size) {
        void* newData = FUN_14207ffe0(heap, newSize);
        memset(newData, 0, newSize);
        if (data && size) {
            memcpy(newData, data, size);
        }
        data = newData;
        size = newSize;
    } else {
        size = newSize;
    }
}
}   // namespace f4m_142476c80

// @f4 0x142476d00
namespace f4m_142476d00 {
// Scaleform::Render::LinearHeap::Alloc  // src: PDB 1.10.155
extern "C" void* FUN_14207ffe0(void* pHeap, __int64 size);

// memset_0  // src: PDB 1.10.155
extern "C" void* FUN_142936d38(void* dest, int c, __int64 count);

// memcpy_0  // src: PDB 1.10.155
extern "C" void* FUN_142936d44(void* dest, const void* src, __int64 count);

// Scaleform::Render::ArrayUnsafe<short>  // src: PDB 1.10.155
struct ArrayUnsafe_short {
    void* pHeap;        // +0x00
    unsigned __int64 Size;       // +0x08
    short* Array;       // +0x10
};

// Scaleform::Render::ArrayUnsafe<short>::Resize  // src: PDB 1.10.155
void FUN_142476d00(ArrayUnsafe_short* thisPtr, unsigned __int64 size) {
    if (size > thisPtr->Size) {
        unsigned __int64 byteSize = size * 2;
        void* pNew = FUN_14207ffe0(thisPtr->pHeap, byteSize);
        FUN_142936d38(pNew, 0, byteSize);
        short* pOld = thisPtr->Array;
        if (pOld != nullptr) {
            unsigned __int64 oldSize = thisPtr->Size;
            if (oldSize != 0) {
                FUN_142936d44(pNew, pOld, oldSize * 2);
            }
        }
        thisPtr->Array = (short*)pNew;
        thisPtr->Size = size;
    } else {
        thisPtr->Size = size;
    }
}
}   // namespace f4m_142476d00

// @f4 0x142476d90
namespace f4m_142476d90 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* FUN_142476d90(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142476d90

// @f4 0x142476db0
namespace f4m_142476db0 {
// Does nothing (an empty override or callback).
void FUN_142476db0()
{
}
}   // namespace f4m_142476db0

// @f4 0x142476dc0
namespace f4m_142476dc0 {
// A byte buffer with its length.  src: reasoned name
struct ByteBuffer
{
    char m_auGap00[8];  // +0x00
    size_t m_uLength;   // +0x08
    void* m_pData;      // +0x10
};

// Clears the buffer's payload.  src: reasoned name
void FUN_142476dc0(ByteBuffer* self)
{
    memset(self->m_pData, 0, self->m_uLength);
}
}   // namespace f4m_142476dc0

// @f4 0x142476dd0
namespace f4m_142476dd0 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_142476dd0 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_142476dd0(HashTbl_142476dd0* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x4;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x20);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0x20);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_142476dd0

// @f4 0x142476e70
namespace f4m_142476e70 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_142476e70 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_142476e70(HashTbl_142476e70* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x10;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x80);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0x40);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_142476e70

// @f4 0x142476f10
namespace f4m_142476f10 {
// src: PC_PDB_2019 0x142476f10
// Scaleform/Render/Render_GlyphFitter.cpp

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned char UByte;

namespace Render
{
class MemoryHeap;

class LinearHeap
{
public:
    struct PageType;

    MemoryHeap* pHeap;
    PageType* pPagePool;
    PageType* pLastPage;
    UPInt MaxPages;
    UPInt Granularity;
};

template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageSh][i & PageMask]; }

private:
    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T>
class ArrayUnsafe
{
public:
    LinearHeap* pHeap;
    UPInt Size;
    T* Data;
};

class TessBase
{
public:
    virtual ~TessBase() {}
};

class GlyphFitter : public TessBase
{
public:
    enum DirType
    {
        DirCW = 1,
        DirCCW = 2
    };

    struct ContourType
    {
        unsigned StartVertex;
        unsigned NumVertices;
    };

    struct VertexType
    {
        SInt16 x, y;
    };

    void computeBounds();

    int NominalFontHeight;
    LinearHeap LHeap;
    ArrayPaged<ContourType, 2, 4> Contours;
    ArrayPaged<VertexType, 4, 16> Vertices;
    ArrayUnsafe<UByte> Events;
    ArrayPaged<VertexType, 4, 16> LerpPairs;
    ArrayUnsafe<SInt16> LerpRampX;
    ArrayUnsafe<SInt16> LerpRampY;
    SInt16 MinX;
    SInt16 MinY;
    SInt16 MaxX;
    SInt16 MaxY;
    DirType Direction;
    int UnitsPerPixelX;
    int UnitsPerPixelY;
    int SnappedHeight;
    float StartX;
    float StartY;
    float LastXf;
    float LastYf;
};

void GlyphFitter::computeBounds()
{
    MinX = 32767;
    MinY = 32767;
    MaxX = -32767;
    MaxY = -32767;

    SInt16 minX = MinX;
    SInt16 minY = MinY;
    SInt16 maxX = MaxX;
    SInt16 maxY = MaxY;

    for (UPInt i = 0; i < Contours.GetSize(); ++i)
    {
        const ContourType& c = Contours[i];
        if (c.NumVertices > 2)
        {
            int sum = 0;
            VertexType v1 = Vertices[c.StartVertex + c.NumVertices - 1];
            for (UPInt j = 0; j < c.NumVertices; ++j)
            {
                const VertexType& v2 = Vertices[c.StartVertex + j];
                if (v2.x < minX) minX = v2.x;
                if (v2.y < minY) minY = v2.y;
                if (v2.x > maxX) maxX = v2.x;
                if (v2.y > maxY) maxY = v2.y;
                sum += v1.x * v2.y - v1.y * v2.x;
                v1 = v2;
            }
            if (minX < MinX || minY < MinY || maxX > MaxX || maxY > MaxY)
            {
                MinX = minX;
                MinY = minY;
                MaxX = maxX;
                MaxY = maxY;
                Direction = (sum > 0) ? DirCCW : DirCW;
            }
        }
    }
}
}
}
}   // namespace f4m_142476f10
