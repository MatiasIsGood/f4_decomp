// src/f4staging/f4blk_142330000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x14233c4b0
namespace f4m_14233c4b0 {
struct Resource_14233c4b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void Release() = 0;
};

struct Registration_14233c4b0
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Slot120_14233c4b0
{
    Resource_14233c4b0* resource;
    uint8_t unk08[0x70];
};

struct Slot128_14233c4b0
{
    Resource_14233c4b0* resource;
    uint8_t unk08[0x78];
};

struct Allocator_14233c4b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void Deallocate(void* object) = 0;
};

struct ListNode_14233c4b0
{
    ListNode_14233c4b0* next;
};

struct Item_14233c4b0
{
    void* object;
    uint8_t unk08[0x20];
};

struct Node2_14233c4b0
{
    Node2_14233c4b0* next;
    uint32_t count;
    uint8_t unk0c[0x24];
    Item_14233c4b0 items[1];
};

template <class T>
struct Ptr_14233c4b0
{
    T* pObject;
    Ptr_14233c4b0& operator=(T* p)
    {
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
};

struct Holder_14233c4b0
{
    void* unk00;
    ListNode_14233c4b0* list1Head;
    ListNode_14233c4b0* list1Tail;
    Node2_14233c4b0* list2Head;
    Node2_14233c4b0* list2Tail;
    uint8_t unk28[0x18];
    Slot128_14233c4b0 slots2[0x507];
    union
    {
        Slot120_14233c4b0 slots1[0x1fb];
        struct
        {
            uint8_t unk283c0[0xeda0];
            Ptr_14233c4b0<Resource_14233c4b0> special;
        } tail;
    };
};

extern Registration_14233c4b0* DAT_143877ee0[0x1fb];
extern Registration_14233c4b0* DAT_143873060[0x507];
extern Allocator_14233c4b0* DAT_146577eb0;

extern "C" void FUN_14210ec90(void* item);

namespace Scaleform { namespace Render { namespace D3D1x {

class ShaderManager
{
public:
    void Reset();
};

// src: PC_PDB_2019 0x14233c4b0
void ShaderManager::Reset()
{
    Holder_14233c4b0* holder = (Holder_14233c4b0*)this;

    for (uint32_t i = 0; i < 0x1fb; ++i)
    {
        Registration_14233c4b0* registration = DAT_143877ee0[i];
        if (registration && registration->unk10)
        {
            Resource_14233c4b0* resource = holder->slots1[i].resource;
            if (resource)
                resource->Release();
            holder->slots1[i].resource = 0;
        }
    }

    for (uint32_t i = 0; i < 0x507; ++i)
    {
        Registration_14233c4b0* registration = DAT_143873060[i];
        if (registration && registration->unk10)
        {
            Resource_14233c4b0* resource = holder->slots2[i].resource;
            if (resource)
                resource->Release();
            holder->slots2[i].resource = 0;
        }
    }

    holder->tail.special = 0;

    ListNode_14233c4b0* node = holder->list1Head;
    ListNode_14233c4b0* previous = 0;
    while (node)
    {
        if (previous)
            DAT_146577eb0->Deallocate(previous);
        previous = node;
        node = node->next;
    }
    if (previous)
    {
        DAT_146577eb0->Deallocate(previous);
        previous = 0;
    }
    ListNode_14233c4b0** ppHead = &holder->list1Head;
    ppHead[0] = previous;
    ppHead[1] = previous;

    Node2_14233c4b0* current = holder->list2Head;
    Node2_14233c4b0* last = 0;
    while (current)
    {
        for (uint32_t index = 0; index < current->count; ++index)
        {
            void* item = current->items[index].object;
            if (item)
                FUN_14210ec90(item);
        }
        if (last)
            DAT_146577eb0->Deallocate(last);
        last = current;
        current = current->next;
    }
    if (last)
    {
        DAT_146577eb0->Deallocate(last);
        last = 0;
    }
    holder->list2Head = last;
    holder->list2Tail = last;
}

}}}
}   // namespace f4m_14233c4b0

// @f4 0x14233c670
namespace f4m_14233c670 {
// 16-byte key hashed byte by byte.
struct HashKey16
{
    uint64_t low;
    uint64_t high;
};

// 24-byte mapped value.
struct HashValue24
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// Key/value reference pair handed to the set.
struct HashNodeRef
{
    const HashKey16* first;
    const HashValue24* second;
};

// Open-addressing set of key/value nodes.
struct HashNodeSet
{
    void* table;

    void FUN_14233a070(void* memAddr, const HashNodeRef& node);
};

// Hash map wrapper around the node set.
struct HashMap16
{
    HashNodeSet nodes;

    void FUN_14233c670(const HashKey16& key, const HashValue24& value);
};

// Adds the pair or replaces the value stored for the key.
void HashMap16::FUN_14233c670(const HashKey16& key, const HashValue24& value)
{
    HashNodeRef node = {&key, &value};
    nodes.FUN_14233a070(&nodes, node);
}
}   // namespace f4m_14233c670

// @f4 0x14233c6a0
namespace f4m_14233c6a0 {
#pragma warning(disable:4800)

struct Element1_14233c6a0
{
    void* value;
    void* unk08;
    uint8_t unk10[0x68];
};

struct Element2_14233c6a0
{
    void* value;
    void* unk08;
    uint8_t unk10[0x70];
};

struct State_14233c6a0
{
    uint8_t unk000[0x390];
    Element2_14233c6a0 arr390[1];
    uint8_t unk410[0x28710 - 0x410];
    Element1_14233c6a0 arr28710[1];
    uint8_t unk28788[0x374c0 - 0x28788];
    uint32_t count;
    uint8_t unk374c4[0x38688 - 0x374c4];
    void* unk38688;
};

struct Thing_14233c6a0
{
    uint8_t unk00[0x10];
    void* ptr;
};

struct Self_14233c6a0
{
    uint8_t unk000[0x1148];
    State_14233c6a0* state;
    Element1_14233c6a0* elem1;
    void* value1;
    Element2_14233c6a0* elem2;
    void* value2;
    Thing_14233c6a0* thing;
};

struct Allocator_14233c6a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t size, uint32_t flags);
};

extern "C" Allocator_14233c6a0* DAT_146577eb0;

extern "C" int FUN_142343c30(uint32_t index, uint32_t count);
extern "C" int FUN_142341020(uint32_t index, uint32_t count);
extern "C" void* FUN_14233aa30(void* allocator, void* source, Thing_14233c6a0* thing, void* value);
extern "C" void FUN_14210ec90(void* ptr);

bool FUN_14233c6a0(Self_14233c6a0* self, uint32_t index, Thing_14233c6a0* thing)
{
    State_14233c6a0* state = self->state;
    self->thing = thing;

    int first = FUN_142343c30(index, state->count);
    Element1_14233c6a0* elem1 = &state->arr28710[first];
    self->elem1 = elem1;
    self->value1 = elem1->value;

    int second = FUN_142341020(index, state->count);
    Element2_14233c6a0* elem2 = &self->state->arr390[second];
    self->elem2 = elem2;
    self->value2 = elem2->value;

    if (thing != 0 && thing->ptr == 0)
    {
        Allocator_14233c6a0* allocator = DAT_146577eb0;
        void* block = allocator->unk50(0x120, 0);
        void* newValue;
        if (block != 0)
        {
            State_14233c6a0* currentState = self->state;
            void* src = currentState->unk38688;
            newValue = FUN_14233aa30(block, src, thing, self->elem1->value);
        }
        else
        {
            newValue = 0;
        }
        void* oldValue = thing->ptr;
        if (oldValue != 0)
            FUN_14210ec90(oldValue);
        thing->ptr = newValue;
    }

    struct E1R { Element1_14233c6a0* p; } e1 = { self->elem1 };
    if ((bool)e1.p && (bool)self->elem2 && (bool)e1.p->unk08 && (bool)self->elem2->unk08 && (bool)self->thing) {
        return true;
    } else {
        return false;
    }
}
}   // namespace f4m_14233c6a0

// @f4 0x14233c7e0
namespace f4m_14233c7e0 {
struct Object;
class Arg3;
struct Type2_1168;
struct Type3_20;

struct Object
{
	char pad00[0x1168];
	Type2_1168* p1168;
};

class Arg3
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
	virtual void V12(unsigned int, unsigned __int64);
};

struct Type2_1168
{
	char pad00[0x20];
	Type3_20* p20;
};

struct Type3_20
{
	short a0[1];
};



void FUN_14233c7e0(Object* apThis, void*, unsigned int auiArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned int auiArg5)
{
	apArg3->V12(apThis->p1168->p20->a0[(unsigned __int64)((unsigned int)auiArg2) * 5] + (unsigned int)auiArg5, auiArg4);
}
}   // namespace f4m_14233c7e0

// @f4 0x14233c810
namespace f4m_14233c810 {
struct Allocator_14233c810 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Array_14233c810 {
    uint32_t size;
    Allocator_14233c810* allocator;
};

void FUN_14233c810(Array_14233c810* array)
{
    if (array->allocator != 0)
        array->allocator->unk10();
    array->allocator = 0;
}
}   // namespace f4m_14233c810

// @f4 0x14233c840
namespace f4m_14233c840 {
class DispatchInterface14233c840_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14233c840(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface14233c840_15*>(value1)->Invoke();
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    return;
}
}   // namespace f4m_14233c840

// @f4 0x14233c890
namespace f4m_14233c890 {
class DeviceContext {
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual int32_t Map(void* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, void* mapped);
};

struct Renderer {
    uint8_t unk00000[0x38690];
    DeviceContext* context;
};

void* FUN_142155300(Renderer* renderer);

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct DynamicBuffer {
    void FUN_14233c890(int32_t offset, int32_t count, int32_t firstSource);

    uint32_t* source;
    MappedResource mapped;
    void* resource;
    Renderer* renderer;
};

// Copies source values into the mapped buffer, mapping it on first use.
void DynamicBuffer::FUN_14233c890(int32_t offset, int32_t count, int32_t firstSource) {
    if (offset < 0) {
        return;
    }
    if (!resource) {
        resource = FUN_142155300(renderer);
        renderer->context->Map(resource, 0, 4, 0, &mapped);
    }
    memcpy(static_cast<uint32_t*>(mapped.data) + static_cast<size_t>(offset) / 4, source + firstSource, count * sizeof(uint32_t));
}
}   // namespace f4m_14233c890

// @f4 0x14233c940
namespace f4m_14233c940 {
class DispatchInterface14233c940_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint32_t) = 0;
};
class DispatchInterface14233c940_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint32_t) = 0;
};

extern uint64_t DAT_146577eb0;

void FUN_14233c940(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 != 0)) {
        const uint64_t value2 = DAT_146577eb0;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface14233c940_2c*>(value2)->Invoke(arg1, 0x150, 0);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value8 + 0x8) = 0;
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    if (!((value2 + static_cast<uint32_t>(arg2)) <= 8)) {
        const uint64_t value3 = DAT_146577eb0;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface14233c940_58*>(value3)->Invoke(arg1, 0x150, 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(value1) = callResult1;
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(value8) = static_cast<uint64_t>(0);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value10 + 0x8) = 0;
        return;
    }
    return;
}
}   // namespace f4m_14233c940

// @f4 0x14233c9c0
namespace f4m_14233c9c0 {
struct Allocator_14233c9c0
{
    virtual void  unk00();
    virtual void  unk01();
    virtual void  unk02();
    virtual void  unk03();
    virtual void  unk04();
    virtual void  unk05();
    virtual void  unk06();
    virtual void  unk07();
    virtual void  unk08();
    virtual void  unk09();
    virtual void  unk0A();
    virtual void  unk0B();
    virtual void  unk0C();
    virtual void  unk0D();
    virtual void* Allocate(void* owner, uint32_t size, uint32_t flags); // slot 14
};

extern Allocator_14233c9c0* DAT_146577eb0;

// One block of the list: room for 0x20 items.
struct Block_14233c9c0
{
    Block_14233c9c0* next;  // 0x00
    uint32_t         count; // 0x08
    uint8_t          items[0x100];
};

struct BlockList_14233c9c0
{
    void FUN_14233c9c0(uint32_t count);

    Block_14233c9c0* first; // 0x00
    Block_14233c9c0* last;  // 0x08
};

// Makes sure the last block has room for count more items, starting a new block when it does not.
void BlockList_14233c9c0::FUN_14233c9c0(uint32_t count)
{
    Block_14233c9c0* block = last;
    if (!block)
    {
        first = static_cast<Block_14233c9c0*>(DAT_146577eb0->Allocate(this, sizeof(Block_14233c9c0), 0));
        last = first;
        last->next = NULL;
        last->count = 0;
        return;
    }
    else
    {
        if (block->count + count <= 0x20)
        {
            return;
        }
        last = static_cast<Block_14233c9c0*>(DAT_146577eb0->Allocate(this, sizeof(Block_14233c9c0), 0));
        block->next = last;
    }
    last->next = NULL;
    last->count = 0;
}
}   // namespace f4m_14233c9c0

// @f4 0x14233ca40
namespace f4m_14233ca40 {
struct AllocInfo_14233ca40 {
    uint32_t StatId;
};

struct MemoryHeap_14233ca40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(uintptr_t size, const AllocInfo_14233ca40* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo_14233ca40* info);
};

extern MemoryHeap_14233ca40* DAT_146577eb0;
extern uint8_t FUN_142040390(uintptr_t v);

struct Val_14233ca40 { uint8_t First[0x10]; uint8_t Second[0x18]; };
__forceinline uintptr_t SdbmHash_14233ca40(const uint8_t* p) {
    uintptr_t h = 5381;
    uintptr_t sz = 16;
    while (sz) {
        sz--;
        h = (h * 65599) + p[sz];
    }
    return h;
}

struct Entry_14233ca40 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Val_14233ca40 Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        
        NextInChain = -2;
    }
};

struct TableType_14233ca40 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_14233ca40 {
    TableType_14233ca40* pTable;

    __forceinline Entry_14233ca40& E(uintptr_t index) {
        return *(((Entry_14233ca40*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void FUN_14233b210(HashSetBase_14233ca40* self);
extern void FUN_14233a140(HashSetBase_14233ca40* self, void* pmemAddr, const Val_14233ca40& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x14233ca40
void HashSetBase_14233ca40::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        FUN_14233b210(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (FUN_142040390(newSize - 1) + 1);
    }

    HashSetBase_14233ca40 newHash;
    newHash.pTable = 0;
    AllocInfo_14233ca40 info;
    info.StatId = 2u;
    newHash.pTable = (TableType_14233ca40*)DAT_146577eb0->AllocAutoHeap(pmemAddr, sizeof(TableType_14233ca40) + sizeof(Entry_14233ca40) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry_14233ca40* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = SdbmHash_14233ca40(e->Value.First);
                FUN_14233a140(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_14233ca40

// @f4 0x14233cc70
namespace f4m_14233cc70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    void* volatile m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    void* volatile m10; // +0x10
    void* volatile m18; // +0x18
    void* volatile m20; // +0x20
    void* volatile m28; // +0x28
    void* volatile m30; // +0x30
    volatile int m38; // +0x38
    volatile unsigned char m3c; // +0x3c
    uint8_t pad3d[0x3];
    volatile int m40; // +0x40
    uint8_t pad44[0x4];
    volatile unsigned char m48; // +0x48
};

struct Object2
{
    void* volatile m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    void* m68; // +0x68
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

struct Object8
{
    void* m0; // +0x0
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeb7c0[];

void* FUN_14233cc70(Object* apArg1, int apArg2, void* apArg3, void* apArg4)
{
    apArg1->m0 = DAT_142d274a0;
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142eeb7c0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m3c = 0;
    (&apArg1->m18)[0] = apArg3;
    apArg1->m28 = apArg4;
    apArg1->m40 = apArg2;
    Object2* sub = (Object2*)&apArg1->m48;
    Object3* sub2 = (Object3*)&sub->m10;
    sub2->m0 = &sub->m10;
    sub->m18 = sub2;
    Object4* sub3 = (Object4*)&sub->m20;
    sub3->m0 = &sub->m20;
    sub->m28 = sub3;
    Object5* sub4 = (Object5*)&sub->m30;
    sub4->m0 = &sub->m30;
    sub->m38 = sub4;
    Object6* sub5 = (Object6*)&sub->m40;
    sub5->m0 = &sub->m40;
    sub->m48 = sub5;
    Object7* sub6 = (Object7*)&sub->m50;
    sub6->m0 = &sub->m50;
    sub->m58 = sub6;
    Object8* sub7 = (Object8*)&sub->m60;
    sub7->m0 = &sub->m60;
    sub->m68 = sub7;
    sub->m0 = sub;
    sub->m8 = sub;
    return apArg1;
}
}   // namespace f4m_14233cc70

// @f4 0x14233cd00
namespace f4m_14233cd00 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
};
extern void* DAT_142d274a0[];
extern void* DAT_142eeb770[];

Object* FUN_14233cd00(Object* apThis)
{
	apThis->pVtable = DAT_142d274a0;
	apThis->u8 = 1;
	apThis->pVtable = DAT_142eeb770;
	return apThis;
}
}   // namespace f4m_14233cd00

// @f4 0x14233cdb0
namespace f4m_14233cdb0 {
struct FUN_14233cdb0_Object;
void FUN_14210ec90(FUN_14233cdb0_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct FUN_14233cdb0_Ptr
{
    FUN_14233cdb0_Object* object;
    void FUN_14233cdb0();
};

void FUN_14233cdb0_Ptr::FUN_14233cdb0()
{
    if (object)
        FUN_14210ec90(object);
}
}   // namespace f4m_14233cdb0

// @f4 0x14233cdc0
namespace f4m_14233cdc0 {
void FUN_14210ead0();

void FUN_14233cdc0(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_14233cdc0

// @f4 0x14233cdd0
namespace f4m_14233cdd0 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_142ebb990;

struct Cls_14233cdd0 {
    void* vtable;
    uint8_t unk08[0x18];
    void* ptr20;
    uint8_t unk28[0x30];
    void* ptr58;
};

extern "C" void FUN_14233cdd0(Cls_14233cdd0* self)
{
    if (self->ptr58 != nullptr) {
        FUN_14210ec90(self->ptr58);
    }
    void* p = self->ptr20;
    self->vtable = &DAT_142ebb990;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
        self->ptr20 = nullptr;
    }
    FUN_14210ead0(self);
}
}   // namespace f4m_14233cdd0

// @f4 0x14233ce20
namespace f4m_14233ce20 {
// src: PC_PDB_2019 0x14233ce20

extern void* DAT_142eeb7c0[];
extern void* DAT_142eeb770[];
extern void FUN_14210ec90(void* pObject);
extern void FUN_14210ead0(void* pSelf);

class RenderBufferManager;
extern void (*DAT_142eeb7e8)(RenderBufferManager*);

struct TextureManagerPtr {
    void* pObject;

    void Clear() {
        if (pObject) {
            FUN_14210ec90(pObject);
        }
        pObject = nullptr;
    }
};

class RenderBufferManager {
public:
    void** vftable;
    uint32_t refCount;
    uint32_t pad0c;
    TextureManagerPtr pTextureManager;
    uint64_t CtorReuseLimit;
    uint64_t ReuseLimit;
    uint64_t AbsoluteLimit;
    uint64_t AllocSize;
    uint32_t DefImageFormat;

    void Destroy() {
        DAT_142eeb7e8(this);
        DefImageFormat = 0;
        pTextureManager.Clear();
    }

    void FUN_14233ce20();
};

void RenderBufferManager::FUN_14233ce20() {
    vftable = DAT_142eeb7c0;
    Destroy();
    vftable = DAT_142eeb770;
    FUN_14210ead0(this);
}
}   // namespace f4m_14233ce20

// @f4 0x14233ce80
namespace f4m_14233ce80 {
// The vtable installed on this object during destruction (src: RTTI/vtable reference).
extern "C" char DAT_142ebb990;

// Scaleform RefCount release (bound by address in the shared symbol map).
extern "C" void FUN_14210ec90(void* object);
// Scaleform RefCountImplCore destructor (bound by address).
extern "C" void FUN_14210ead0(void* object);

// A reference-counted Scaleform object: the first virtual slot is its destructor.
// src: Scaleform vtable layout.
struct RefCounted {
    virtual void destroy(int flag) = 0;  // slot 0: virtual destructor, flag 1 = delete
};

// The target object. Named fields are placed at their real offsets.
// src: RTTI / vtable references in the executable.
struct Holder {
    void* vptr;                 // 0x00
    uint64_t field08;           // 0x08
    uint64_t field10;           // 0x10
    uint64_t field18;           // 0x18
    RefCounted* child;          // 0x20
    uint64_t field28;           // 0x28
    uint64_t field30;           // 0x30
    uint64_t field38;           // 0x38
    uint64_t field40;           // 0x40
    uint64_t field48;           // 0x48
    uint64_t field50;           // 0x50
    uint64_t field58;           // 0x58
    uint64_t field60;           // 0x60
    RefCounted* member;         // 0x68
};

// Release the owned references and install this object's vtable before the
// base RefCountImplCore destructor runs.
void FUN_14233ce80(Holder* self)
{
    RefCounted* member = self->member;
    if (member)
        FUN_14210ec90(member);

    RefCounted* child = self->child;
    self->vptr = &DAT_142ebb990;
    if (child) {
        child->destroy(1);
        self->child = 0;
    }
    FUN_14210ead0(self);
}
}   // namespace f4m_14233ce80

// @f4 0x14233ced0
namespace f4m_14233ced0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14233ced0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_14233ced0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14233ced0

// @f4 0x14233cf20
namespace f4m_14233cf20 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_14233cf20(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233cf20

// @f4 0x14233cf60
namespace f4m_14233cf60 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_142ebb990;
extern "C" void* DAT_146577eb0;

struct FUN_14233cf60_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

extern "C" FUN_14233cf60_Struct* FUN_14233cf60(FUN_14233cf60_Struct* self, uint32_t flags)
{
    void* p58 = self->unk58;
    if (p58 != nullptr) {
        FUN_14210ec90(p58);
    }
    void* p20 = self->unk20;
    self->vtable = &DAT_142ebb990;
    if (p20 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p20);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p20, 1);
        self->unk20 = nullptr;
    }
    FUN_14210ead0(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_14233cf60

// @f4 0x14233cfd0
namespace f4m_14233cfd0 {
// Scaleform::Render::RBGenericImpl::RenderBufferManager::`scalar deleting destructor'  // src: PC_PDB_2019 0x14233cfd0

extern "C" {
extern const unsigned char DAT_142eeb770[];  // RenderBufferManager vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142eeb7c0[];  // RBGenericImpl::RenderBufferManager vftable  // src: PDB 1.10.155
extern void (*DAT_142eeb7e8)(void* manager); // Reset  // src: PDB 1.10.155
extern void FUN_14210ec90(void* object);     // Scaleform::RefCountVImpl::Release  // src: PDB 1.10.155
extern void FUN_14210ead0(void* manager);    // ~RefCountImplCore  // src: PDB 1.10.155
}

struct GlobalHeapVtbl {
    void* reserved[12];
    void (*Free)(void* heap, void* object);  // src: reasoned
};

struct GlobalHeap {
    GlobalHeapVtbl* vtbl;
};

extern "C" GlobalHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

struct RenderBufferManager {
    void** volatile vftable;          // 0x00
    void* unk08;                      // 0x08
    void* volatile textureManager;    // 0x10
    unsigned __int64 ctorReuseLimit;  // 0x18
    unsigned __int64 reuseLimit;      // 0x20
    unsigned __int64 absoluteLimit;   // 0x28
    unsigned __int64 allocSize;       // 0x30
    volatile int defImageFormat;      // 0x38
};

RenderBufferManager* FUN_14233cfd0(RenderBufferManager* manager, unsigned int flags)
{
    manager->vftable = (void**)DAT_142eeb7c0;
    DAT_142eeb7e8(manager);
    manager->defImageFormat = 0;
    void* texture = manager->textureManager;
    if (texture)
        FUN_14210ec90(texture);
    manager->textureManager = nullptr;
    manager->vftable = (void**)DAT_142eeb770;
    FUN_14210ead0(manager);
    if ((unsigned char)flags & 1)
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, manager);
    return manager;
}
}   // namespace f4m_14233cfd0
