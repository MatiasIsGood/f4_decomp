// src/f4staging/f4blk_142470000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1424730e0
namespace f4m_1424730e0 {
struct Object;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    __int64 m0;
    void* m8;
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    void* m38;
    uint8_t pad40[0x8];
    unsigned char m48;
    uint8_t pad49[0xf];
    int m58;
    uint8_t pad5c[0x4];
    unsigned char m60;
    uint8_t pad61[0x67];
    unsigned char mc8;
    uint8_t padc9[0x27];
    void* mf0;
    void* mf8;
    void* m100;
    void* m108;
    int m110;
    uint8_t pad114[0x4];
    unsigned char m118;
    uint8_t pad119[0x27];
    void* m140;
};

struct Object3
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object4
{
    uint8_t pad0[0x28];
    void* m28;
    void* m30;
    uint8_t pad38[0x18];
    unsigned char m50;
    uint8_t pad51[0xf];
    void* m60;
};

struct Object5
{
    void* m0;
    void* m8;
};

struct Object6
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
};

struct Object7
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
};

Object* FUN_1424730e0(Object* apArg1)
{
    apArg1->m0 = 0xa;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0x7f;
    apArg1->m38 = 0;
    Object3* sub = (Object3*)&apArg1->m20;
    sub->m20 = sub;
    Object3* sub2 = (Object3*)&apArg1->m48;
    sub2->m0 = &apArg1->m48;
    sub2->m8 = sub2;
    apArg1->m58 = 0;
    Object4* sub3 = (Object4*)&apArg1->m60;
    Object5* sub4 = (Object5*)&sub3->m50;
    sub4->m0 = &sub3->m50;
    sub4->m8 = sub4;
    sub3->m60 = 0;
    sub3->m28 = sub3;
    sub3->m30 = sub3;
    Object6* sub5 = (Object6*)&apArg1->mc8;
    sub5->m0 = 0;
    sub5->m8 = 0;
    sub5->m10 = 0x7f;
    sub5->m18 = 0;
    sub5->m20 = sub5;
    (&apArg1->mf0)[0] = 0;
    (&apArg1->mf8)[0] = 0;
    (&apArg1->m100)[0] = 0;
    (&apArg1->m108)[0] = 0;
    apArg1->m110 = 0;
    Object7* sub6 = (Object7*)&apArg1->m118;
    sub6->m0 = 0;
    sub6->m8 = 0;
    sub6->m10 = 0x7f;
    sub6->m18 = 0;
    sub6->m20 = sub6;
    apArg1->m140 = 0;
    return apArg1;
}
}   // namespace f4m_1424730e0

// @f4 0x1424731b0
namespace f4m_1424731b0 {
struct Object;

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned short u4;
	unsigned short u6;
};



Object* FUN_1424731b0(Object* apThis, unsigned short auiArg1, unsigned short auiArg2, unsigned short auiArg3, unsigned short auiArg4)
{
	apThis->u0 = (unsigned short)auiArg1;
	apThis->u2 = (unsigned short)auiArg2;
	apThis->u6 = (unsigned short)((unsigned short)auiArg4);
	apThis->u4 = (unsigned short)auiArg3;
	return apThis;
}
}   // namespace f4m_1424731b0

// @f4 0x1424731d0
namespace f4m_1424731d0 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

class Object
{
public:
    Object* FUN_1424731d0();

    uint8_t unknown000[0x50];
    ListNode nodes;
    void* unknown060;
};

Object* Object::FUN_1424731d0()
{
    ListNode* node = &nodes;
    node->next = node;
    node->prev = node;
    unknown060 = nullptr;
    return this;
}
}   // namespace f4m_1424731d0

// @f4 0x1424731f0
namespace f4m_1424731f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1424731f0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1424731f0

// @f4 0x142473200
namespace f4m_142473200 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_142473200(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_142473200

// @f4 0x142473210
namespace f4m_142473210 {
struct Arg1;
struct Type1_0;
struct Object;
struct Type3_8;

struct Arg1
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Type3_8
{
	unsigned __int64 u0;
};



void FUN_142473210(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->p0->u0;
	Type3_8* v0 = apArg1->p8;
	apThis->u8 = apArg1->p8->u0;
}
}   // namespace f4m_142473210

// @f4 0x142473230
namespace f4m_142473230 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
};



Object* FUN_142473230(Object* apThis, Arg1* apArg1)
{
	unsigned short v0 = apArg1->u2;
	apThis->u0 = (unsigned short)apArg1->u0;
	apThis->u2 = (unsigned short)v0;
	return apThis;
}
}   // namespace f4m_142473230

// @f4 0x142473250
namespace f4m_142473250 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
};



Object* FUN_142473250(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	unsigned short v0 = apArg1->u3a;
	apThis->u38 = (unsigned short)apArg1->u38;
	apThis->u3a = (unsigned short)v0;
	apThis->u3c = apArg1->u3c;
	return apThis;
}
}   // namespace f4m_142473250

// @f4 0x1424732b0
namespace f4m_1424732b0 {
// src: PC_PDB_2019 0x1424732b0

struct ChainNode
{
    long long reserved[1];
    long long key;
};

struct Iter
{
    ChainNode** holder;
    long long index;
};

bool FUN_1424732b0(const Iter* self, const Iter* other)
{
    ChainNode** const a = self->holder;
    if (a != nullptr && *a != nullptr && self->index <= (*a)->key)
    {
        // This iterator still points at a live entry.
    }
    else
    {
        ChainNode** const b = other->holder;
        if (b == nullptr || *b == nullptr || other->index > (*b)->key)
            return true;
    }
    return a == other->holder && self->index == other->index;
}
}   // namespace f4m_1424732b0

// @f4 0x142473300
namespace f4m_142473300 {
struct KeyData_142473300 {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint16_t unk0c;
    uint16_t unk0e;
    uint16_t unk10;
    uint16_t unk12;
};

bool FUN_142473300(KeyData_142473300** lhs, KeyData_142473300** rhs)
{
    KeyData_142473300* b = *rhs;
    KeyData_142473300* a = *lhs;

    return a->unk00 == b->unk00
        && a->unk08 == b->unk08
        && a->unk0a == b->unk0a
        && a->unk0c == b->unk0c
        && a->unk0e == b->unk0e
        && a->unk10 == b->unk10
        && a->unk12 == b->unk12;
}
}   // namespace f4m_142473300

// @f4 0x142473360
namespace f4m_142473360 {
struct Block_142473360
{
    char pad00[8];
    int64_t limit;              // 0x08
};

struct Iterator_142473360
{
    Block_142473360** owner;    // 0x00
    int64_t index;              // 0x08

    bool IsValid() const
    {
        return owner && *owner && index <= (*owner)->limit;
    }

    bool operator==(const Iterator_142473360& other) const
    {
        if (!IsValid() && !other.IsValid())
            return true;
        return owner == other.owner && index == other.index;
    }
};

bool FUN_142473360(const Iterator_142473360* a, const Iterator_142473360* b)
{
    return !(*a == *b);
}
}   // namespace f4m_142473360

// @f4 0x1424733c0
namespace f4m_1424733c0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



unsigned __int64 FUN_1424733c0(Object* apThis, unsigned __int64 auiArg1)
{

	return (auiArg1 * 0x70) + apThis->u0;
}
}   // namespace f4m_1424733c0

// @f4 0x1424733d0
namespace f4m_1424733d0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

struct Type1_0
{
	unsigned __int64 u0;
};



unsigned __int64 FUN_1424733d0(Object* apThis)
{

	return ((apThis->u8 + 1) << 5) + apThis->p0->u0;
}
}   // namespace f4m_1424733d0

// @f4 0x1424733f0
namespace f4m_1424733f0 {
// src: PC_PDB_2019 0x1424733f0

struct GlyphNodeEntry {
    int64_t hashKey;       // +0x00
    uint64_t reserved08;   // +0x08
    uint64_t reserved10;   // +0x10
    uint64_t reserved18;   // +0x18
};

struct GlyphHashSetTable {
    uint64_t reserved00;          // +0x00
    size_t count;                 // +0x08
    GlyphNodeEntry entries[1];    // +0x10
};

struct GlyphHashSet {
    GlyphHashSetTable* table;     // +0x00
};

struct GlyphHashSetConstIterator {
    GlyphHashSet* set;            // +0x00
    size_t index;                 // +0x08
};

void FUN_1424733f0(GlyphHashSetConstIterator* it)
{
    GlyphHashSet* p1 = it->set;
    GlyphHashSet* p2 = it->set;
    if ((int64_t)it->index > (int64_t)p1->table->count)
        return;
    ++it->index;
    if (it->index > p2->table->count)
        return;
    do {
        if (p1->table->entries[it->index].hashKey != -2)
            return;
        ++it->index;
    } while (it->index <= p2->table->count);
}
}   // namespace f4m_1424733f0

// @f4 0x142473450
namespace f4m_142473450 {
struct HashNode_142473450
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint16_t unk0c;
    uint16_t unk0e;
    uint16_t unk10;
    uint16_t unk12;
};

uint64_t FUN_142473450(void* unused, HashNode_142473450** nodePtr)
{
    HashNode_142473450* node = *nodePtr;

    uint64_t hash = node->unk12;
    hash ^= (uint64_t)node->unk10 * 2;
    hash ^= node->unk0e;
    hash ^= node->unk0c;
    hash ^= node->unk0a;
    hash ^= node->unk08;
    hash ^= node->unk00 >> 6;
    hash ^= node->unk00;

    return hash;
}
}   // namespace f4m_142473450

// @f4 0x1424734a0
namespace f4m_1424734a0 {
uint64_t FUN_142472be0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1424734a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg3;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    localState1.value1 = arg2;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(value2 + 0x12);
    const uint16_t value5 = *reinterpret_cast<const uint16_t*>(value2 + 0x10);
    const uint16_t value6 = *reinterpret_cast<const uint16_t*>(value2 + 0xe);
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(value2 + 0xc);
    const uint16_t value8 = *reinterpret_cast<const uint16_t*>(value2 + 0xa);
    const uint16_t value9 = *reinterpret_cast<const uint16_t*>(value2 + 0x8);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value2);
    FUN_142472be0(arg1, arg1, reinterpret_cast<uintptr_t>(&localState1), ((((((((static_cast<uint64_t>(static_cast<uint32_t>(value5)) + static_cast<uint64_t>(static_cast<uint32_t>(value5))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value4))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value6))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value7))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value8))) ^ static_cast<uint64_t>(static_cast<uint32_t>(value9))) ^ (value10 >> 6)) ^ value11));
    return;
}
}   // namespace f4m_1424734a0

// @f4 0x142473500
namespace f4m_142473500 {
struct DispatchKind
{
    int kind;      // 00
    int pad04;
    void* data;    // 08
};

class DispatchTarget
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void* Dispatch(void* first, void* second, DispatchKind* kind);  // 70
};

extern DispatchTarget* DAT_146577eb0;

// Forwards both arguments to the global object's dispatch entry with kind 0x4b.
void* FUN_142473500(void* first, void* second)
{
    DispatchKind kind;
    kind.kind = 0x4b;
    return DAT_146577eb0->Dispatch(first, second, &kind);
}
}   // namespace f4m_142473500

// @f4 0x142473530
namespace f4m_142473530 {
extern uint64_t FUN_142474f00(void);

struct glyph_head {
  uint64_t words[7];
};

uint64_t * FUN_142473530(uint64_t argument1,uint64_t *argument2)
{
  uint16_t value1;
  uint16_t value3;
  uint64_t *value2;

  value2 = (uint64_t *)FUN_142474f00();
  *(glyph_head *)value2 = *(glyph_head *)argument2;
  value1 = *(uint16_t *)((int64_t)argument2 + 0x38);
  value3 = *(uint16_t *)((int64_t)argument2 + 0x3a);
  *(uint16_t *)(value2 + 7) = value1;
  *(uint16_t *)((int64_t)value2 + 0x3a) = value3;
  *(uint32_t *)((int64_t)value2 + 0x3c) = *(uint32_t *)((int64_t)argument2 + 0x3c);
  return value2;
}
}   // namespace f4m_142473530

// @f4 0x1424738a0
namespace f4m_1424738a0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_142476140(Container* object, void* context, uint64_t size);

void FUN_1424738a0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_142476140(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_142476140(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1424738a0

// @f4 0x1424738f0
namespace f4m_1424738f0 {
struct TreeNode_1424738f0
{
    uint64_t key;                   // 0x00
    char pad08[0x20 - 0x08];
    TreeNode_1424738f0* left;       // 0x20
    TreeNode_1424738f0* right;      // 0x28

    TreeNode_1424738f0* Find(uint64_t k);
};

TreeNode_1424738f0* FUN_142475660(TreeNode_1424738f0* node, uint64_t key);

inline TreeNode_1424738f0* TreeNode_1424738f0::Find(uint64_t k)
{
    TreeNode_1424738f0* result = FUN_142475660(left, k);
    if (!result)
        result = FUN_142475660(right, k);
    return result;
}

struct Resource_1424738f0
{
    void* object;                   // 0x00
    char pad08[0x0a - 0x08];
    uint8_t owned;                  // 0x0a
};

struct Entry_1424738f0
{
    Entry_1424738f0* prev;          // 0x00
    Entry_1424738f0* next;          // 0x08
    TreeNode_1424738f0* root;       // 0x10
    char pad18[0x48 - 0x18];
    uint32_t useCount;              // 0x48
    char pad4c[0x60 - 0x4c];
    Resource_1424738f0* resource;   // 0x60
};

struct EntryList_1424738f0
{
    Entry_1424738f0* prev;          // 0x00
    Entry_1424738f0* next;          // 0x08
};

TreeNode_1424738f0* FUN_142475660(TreeNode_1424738f0* node, uint64_t key);
void FUN_1423274e0(void* object, int flags);
void FUN_1423271e0(Resource_1424738f0* resource);

struct Cache_1424738f0
{
    char pad00[0x48];
    EntryList_1424738f0 entries;    // 0x48

    void FUN_1424738f0(uint64_t key);
};

void FUN_142475f20(Cache_1424738f0* cache, Entry_1424738f0* entry);

// Releases resources of entries whose tree contains key and moves them to the front.
void Cache_1424738f0::FUN_1424738f0(uint64_t key)
{
    Entry_1424738f0* sentinel = (Entry_1424738f0*)&entries;
    Entry_1424738f0* entry = entries.next;
    while (entry != sentinel)
    {
        Entry_1424738f0* next = entry->next;
        TreeNode_1424738f0* node = entry->root;
        if (node)
        {
            TreeNode_1424738f0* found = node->key == key ? node : node->Find(key);
            if (found)
            {
                if (!(entry->useCount > 0))
                {
                    Resource_1424738f0* resource = entry->resource;
                    if (resource && resource->owned && resource->object)
                        FUN_1423274e0(resource->object, 1);
                    if (entry->resource)
                        FUN_1423271e0(entry->resource);
                    entry->resource = 0;
                }
                FUN_142475f20(this, entry);
                entry->prev->next = entry->next;
                entry->next->prev = entry->prev;
                Entry_1424738f0* first = sentinel->next;
                entry->prev = sentinel;
                entry->next = first;
                sentinel->next->prev = entry;
                sentinel->next = entry;
            }
        }
        entry = next;
    }
}
}   // namespace f4m_1424738f0

// @f4 0x142473a10
namespace f4m_142473a10 {
// src: PC_PDB_2019 0x142473a10 Scaleform::Render::GlyphQueue::CleanUpTexture
namespace Scaleform {
namespace Render {

struct GlyphSlot {
    GlyphSlot* pPrev;
    GlyphSlot* pNext;
    char pad[0x30];
    unsigned short TextureIdAndFlag;
};

struct SlotRoot {
    GlyphSlot* pPrev;
    GlyphSlot* pNext;
};

class GlyphQueue {
public:
    void CleanUpTexture(unsigned int textureId);
    void MergeEmptySlots();
private:
    void releaseSlot(GlyphSlot* slot);

    char pad[0x48];
    SlotRoot SlotQueue;
};

void GlyphQueue::CleanUpTexture(unsigned int textureId)
{
    GlyphSlot* root = (GlyphSlot*)&SlotQueue;
    GlyphSlot* slot = SlotQueue.pNext;
    while (slot != root) {
        GlyphSlot* next = slot->pNext;
        if (((unsigned int)slot->TextureIdAndFlag & ~0x8000u) == textureId) {
            releaseSlot(slot);
            slot->pPrev->pNext = slot->pNext;
            slot->pNext->pPrev = slot->pPrev;
            GlyphSlot* first = root->pNext;
            slot->pPrev = root;
            slot->pNext = first;
            root->pNext->pPrev = slot;
            root->pNext = slot;
        }
        slot = next;
    }
    MergeEmptySlots();
}

}
}
}   // namespace f4m_142473a10

// @f4 0x142473ac0
namespace f4m_142473ac0 {
struct Allocator142432330_142473ac0
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330_142473ac0* DAT_146577eb0;

struct Slot142432330_142473ac0
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330_142473ac0
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330_142473ac0 slots[1];
};

struct Owner142432330_142473ac0
{
    Table142432330_142473ac0* table;
};

void FUN_142473ac0(Owner142432330_142473ac0* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        DAT_146577eb0->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142473ac0

// @f4 0x142473b20
namespace f4m_142473b20 {
struct Allocator142432330_142473b20
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern Allocator142432330_142473b20* DAT_146577eb0;

struct Slot142432330_142473b20
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table142432330_142473b20
{
    uint64_t unk00;
    uint64_t mask;
    Slot142432330_142473b20 slots[1];
};

struct Owner142432330_142473b20
{
    Table142432330_142473b20* table;
};

void FUN_142473b20(Owner142432330_142473b20* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        DAT_146577eb0->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace f4m_142473b20

// @f4 0x142473bc0
namespace f4m_142473bc0 {
void FUN_1423271e0(void* object);

struct ObjectSlot
{
    void* object;
};

void FUN_142473bc0(ObjectSlot* slot)
{
    void* object = slot->object;
    if (object)
        FUN_1423271e0(object);
    slot->object = 0;
}
}   // namespace f4m_142473bc0

// @f4 0x142473bf0
namespace f4m_142473bf0 {
namespace Scaleform
{
typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class SysAllocPaged;
class MemoryHeap;
struct AllocInfo;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Render
{
class Font;
struct GlyphSlot;
struct GlyphBand;
class TextMeshProvider;

template <class T>
struct List
{
    bool IsEmpty() const { return pNext == reinterpret_cast<const T*>(this); }
    void Clear()
    {
        pPrev = reinterpret_cast<T*>(this);
        pNext = reinterpret_cast<T*>(this);
    }
    void Remove(T* node)
    {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
    }
    void BringToFront(T* node)
    {
        Remove(node);
        PushFront(node);
    }
    void PushFront(T* node)
    {
        node->pNext = pNext;
        node->pPrev = reinterpret_cast<T*>(this);
        pNext->pPrev = node;
        pNext = node;
    }

    T* pPrev;
    T* pNext;
};

struct TextNotifier
{
    TextNotifier* pPrev;
    TextNotifier* pNext;
    TextMeshProvider* pText;
};

class GlyphEvictNotifier
{
public:
    virtual ~GlyphEvictNotifier();
    virtual void Evict(TextMeshProvider* text) = 0;
};

struct GlyphParam
{
    Font* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
    UInt16 Outline;
};

struct GlyphRect
{
    UInt16 x, y, w, h;
};

template <class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<short> Origin;
    float Scale;
};

struct GlyphBand;

struct GlyphSlot
{
    enum { FullFlag = 0x8000 };

    GlyphSlot* pPrev;
    GlyphSlot* pNext;
    GlyphNode* pRoot;
    GlyphSlot* pPrevBand;
    GlyphSlot* pNextBand;
    GlyphSlot* pPrev2;
    GlyphSlot* pNext2;
    GlyphBand* pBand;
    UInt16 TextureId;
    UInt16 x;
    UInt16 w;
    UInt16 Failures;
    unsigned PinCount;
    List<TextNotifier> TextFields;
    void* pCacheData;
};

template <class T, int PageSize, int SID>
struct ListAllocLH_POD
{
    struct Page
    {
        T Elements[PageSize];
        Page* pNext;
    };

    void ClearAndRelease()
    {
        Page* page = pFirstPage;
        while (page)
        {
            Page* next = page->pNext;
            DAT_146577eb0->Free(page);
            page = next;
        }
        pFirstPage = 0;
        pLastPage = 0;
        NumElementsInPage = PageSize;
        pFirstEmptySlot = 0;
    }

    void Free(T* element)
    {
        *reinterpret_cast<T**>(element) = pFirstEmptySlot;
        pFirstEmptySlot = element;
    }

    Page* pFirstPage;
    Page* pLastPage;
    unsigned NumElementsInPage;
    T* pFirstEmptySlot;
    void* pHeap;
};

struct GlyphSlotBandList
{
    void Clear()
    {
        Root.pPrevBand = &Root;
        Root.pNextBand = &Root;
    }
    GlyphSlot Root;
};

struct GlyphBand
{
    UInt16 TextureId;
    UInt16 y;
    UInt16 h;
    UInt16 RightSpace;
    GlyphSlotBandList Slots;
};

template <class T, int SID>
struct ArrayUnsafeLH_POD
{
    T& operator[](UPInt i) { return Data[i]; }
    T* Data;
    UPInt Size;
    UPInt Policy;
};


template <class T>
struct List2
{
    void Clear()
    {
        Root.pPrev2 = &Root;
        Root.pNext2 = &Root;
    }
    T Root;
};

struct GlyphParamHash
{
    GlyphParam* pParam;
};

struct GlyphHashLH
{
    struct Entry
    {
        SPInt NextInChain;
        UPInt HashValue;
        GlyphParamHash First;
        GlyphNode* Second;

        bool IsEmpty() const { return NextInChain == -2; }
        void Clear() { NextInChain = -2; }
    };
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
        Entry Entries[1];
    };

    void Clear()
    {
        if (pTable)
        {
            UPInt n = pTable->SizeMask;
            for (UPInt i = 0; i <= n; i++)
            {
                Entry* e = &pTable->Entries[i];
                if (!e->IsEmpty())
                    e->Clear();
            }
            DAT_146577eb0->Free(pTable);
            pTable = 0;
        }
    }

    TableType* pTable;
};

class GlyphQueue
{
public:
    enum { MaxSlotFailures = 16 };

    GlyphNode* findSpaceInSlots(unsigned w, unsigned h);
    void MergeEmptySlots();
    void Clear();

private:
    void releaseSlot(GlyphSlot* slot);
    void splitSlot(GlyphSlot* slot, unsigned w);
    void splitGlyph(GlyphSlot* slot, bool left, unsigned w);
    GlyphNode* packGlyph(unsigned w, unsigned h, GlyphNode* root);

    unsigned MinSlotSpace;
    unsigned FirstTexture;
    unsigned NumTextures;
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned MaxSlotHeight;
    unsigned NumBandsInTexture;
    bool FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, 75> Slots;
    List<GlyphSlot> SlotQueue;
    unsigned SlotQueueSize;
    List2<GlyphSlot> ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, 75> Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, 75> Bands;
    GlyphHashLH GlyphHTable;
    unsigned NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, 75> Notifiers;
    GlyphEvictNotifier* pEvictNotifier;
};

// src: PC_PDB_2019 0x142473bf0
void GlyphQueue::Clear()
{
    GlyphSlot* slot = SlotQueue.pNext;
    while (slot != reinterpret_cast<GlyphSlot*>(&SlotQueue))
    {
        while (!slot->TextFields.IsEmpty())
            pEvictNotifier->Evict(slot->TextFields.pNext->pText);
        slot = slot->pNext;
    }
    GlyphHTable.Clear();
    SlotQueue.Clear();
    ActiveSlots.Clear();
    for (unsigned i = 0; i < NumUsedBands; ++i)
        Bands[i].Slots.Clear();
    Slots.ClearAndRelease();
    Glyphs.ClearAndRelease();
    SlotQueueSize = 0;
    NumUsedBands = 0;
}
}
}
}   // namespace f4m_142473bf0

// @f4 0x142473d90
namespace f4m_142473d90 {
// src: reasoned name
struct Node
{
    uint8_t m_auGap000[0x1fc0];
    Node* m_pNext;  // 0x1fc0
};

// src: reasoned name
struct Allocator
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Release(void* block);  // slot 12
};

extern "C" Allocator* DAT_146577eb0;

// src: reasoned name
struct NodeList
{
    Node* m_pHead;       // 0x00
    void* m_pTail;       // 0x08
    uint32_t m_uCapacity;  // 0x10
    uint32_t m_uPad14;
    void* m_pExtra;      // 0x18
};

// Releases every node of the list and resets it to its empty state.  src: reasoned name
void FUN_142473d90(NodeList* list)
{
    Node* node = list->m_pHead;
    while (node)
    {
        Node* next = node->m_pNext;
        DAT_146577eb0->Release(node);
        node = next;
    }
    list->m_pHead = nullptr;
    list->m_pTail = nullptr;
    list->m_uCapacity = 0x7f;
    list->m_pExtra = nullptr;
}
}   // namespace f4m_142473d90

// @f4 0x142473df0
namespace f4m_142473df0 {
struct Object;
struct Type1_0;
class Type_146577eb0;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

struct Type1_0
{
	char pad00[0x3398];
	unsigned __int64 u3398;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Type1_0*);
};

extern Type_146577eb0* DAT_146577eb0;

void FUN_142473df0(Object* apThis)
{
	Type1_0* v0 = (Type1_0*)apThis->p0;
	if (v0)
	{
	Type1_0* v1;
	v1 = (Type1_0*)v0;
	do
	{
	unsigned __int64 v2 = v1->u3398;
	DAT_146577eb0->V12(v1);
	v1 = (Type1_0*)v2;
	} while (v1);
	}
	apThis->u10 = 0x7f;
	apThis->p0 = 0;
	apThis->u8 = 0;
	apThis->u18 = 0;
}
}   // namespace f4m_142473df0

// @f4 0x142473e50
namespace f4m_142473e50 {
struct ListEntry_142473e50
{
    void* unk00;                            
    ListEntry_142473e50* next;              
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
    uint64_t unk40;                         
};

struct Texture_142473e50
{
    void* unk00;                            
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    void* unk20;                            
    void* unk28;                            
    uint32_t unk30;                         
    uint16_t unk34;                         
    uint16_t unk36;                         
};

struct Owner_142473e50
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
    ListEntry_142473e50* head;              
    ListEntry_142473e50* first;             
};

void FUN_142475280(Owner_142473e50* owner, void* resource, uint32_t* size);

uint32_t FUN_142473e50(Owner_142473e50* owner)
{
    ListEntry_142473e50* sentinel = (ListEntry_142473e50*)&owner->head;
    ListEntry_142473e50* entry = owner->first;
    uint32_t total = 0;

    while (entry != sentinel)
    {
        uint32_t size = 0;
        Texture_142473e50* texture = (Texture_142473e50*)entry->unk10;
        if (texture != 0)
        {
            if (texture->unk00 != 0)
                size = (uint32_t)texture->unk36 * texture->unk34;

            FUN_142475280(owner, texture->unk20, &size);
            FUN_142475280(owner, texture->unk28, &size);
            size = size;
        }
        entry = entry->next;
        total += size;
    }
    return total;
}
}   // namespace f4m_142473e50

// @f4 0x142473f90
namespace f4m_142473f90 {
uint64_t FUN_142475040(uint64_t);

uint64_t FUN_142473f90(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    if (!(value2 == value1 + 0x50)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x10);
        if (!(arg3 != value3)) {
            return static_cast<uint64_t>(0);
        }
        const uint64_t callResult1 = FUN_142475040((arg1 + 0x118));
        *reinterpret_cast<uint64_t*>(callResult1 + 0x18) = value1;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = arg3;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = value1 + 0x50;
        *reinterpret_cast<uint64_t*>(callResult1) = value7;
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
        *reinterpret_cast<uint64_t*>(value10 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(value1 + 0x50) = callResult1;
        return callResult1;
    }
    const uint64_t callResult1 = FUN_142475040((arg1 + 0x118));
    *reinterpret_cast<uint64_t*>(callResult1 + 0x18) = value1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = arg3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = value1 + 0x50;
    *reinterpret_cast<uint64_t*>(callResult1) = value6;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = callResult1;
    *reinterpret_cast<uint64_t*>(value1 + 0x50) = callResult1;
    return callResult1;
}
}   // namespace f4m_142473f90
