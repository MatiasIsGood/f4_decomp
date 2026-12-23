// src/f4staging/f4blk_142330000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <xmmintrin.h>
#include <string.h>

// @f4 0x14233f150
namespace f4m_14233f150 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    char padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0xf];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeb868[];

Object* FUN_14233f150(Object* apArg1, void* apArg2)
{
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142d274a0;
    (&apArg1->m8)[0] = 1;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    void* ownVtable = DAT_142eeb868;
    apArg1->m0 = ownVtable;
    (&apArg1->m30)[0] = apArg2;
    apArg1->m38 = apArg1;
    Object2* sub;
    sub = (Object2*)&apArg1->m40;
    sub->m0 = &apArg1->m40;
    (&sub->m8)[0] = sub;
    Object3* sub2 = (Object3*)&apArg1->m50;
    sub2->m0 = &apArg1->m50;
    (&sub2->m8)[0] = sub2;
    Object4* sub3 = (Object4*)&apArg1->m60;
    sub3->m0 = &apArg1->m60;
    sub3->m8 = sub3;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    return apArg1;
}
}   // namespace f4m_14233f150

// @f4 0x14233f1c0
namespace f4m_14233f1c0 {
void FUN_14210ead0();

void FUN_14233f1c0(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_14233f1c0

// @f4 0x14233f1d0
namespace f4m_14233f1d0 {
void FUN_14210ead0();

void FUN_14233f1d0(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_14233f1d0

// @f4 0x14233f1e0
namespace f4m_14233f1e0 {
// Does nothing (an empty override or callback).
void FUN_14233f1e0()
{
}
}   // namespace f4m_14233f1e0

// @f4 0x14233f1f0
namespace f4m_14233f1f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    uint8_t pad28[0x38];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    Object3* m68; // +0x68
    uint8_t pad70[0x10];
    void* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object6* DAT_146577eb0;
extern unsigned char DAT_142eeb868[];
void FUN_14210ead0(Object*);

void FUN_14233f1f0(Object* apArg1)
{
    apArg1->m0 = DAT_142eeb868;
    Object2* sub = (Object2*)&apArg1->m60;
    if ((void*)sub->m8 != (void*)sub)
    {
        Object3* value2;
        do
        {
            value2 = apArg1->m68;
            apArg1->m68->m0->m8 = apArg1->m68->m8;
            value2->m8->m0 = value2->m0;
            (*(__int64*)&value2->m0) = -1;
            (*(__int64*)&value2->m8) = -1;
            void* value6 = apArg1->m80;
            apArg1->m18 += -0xfe0;
            --apArg1->m20;
            if (value6 != 0)
            {
                DAT_146577eb0->vf12(value6);
            }
            apArg1->m80 = value2;
        } while ((void*)sub->m8 != (void*)sub);
    }
    if (apArg1->m80 != 0)
    {
        DAT_146577eb0->vf12(apArg1->m80);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_14233f1f0

// @f4 0x14233f2d0
namespace f4m_14233f2d0 {
struct SharedOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int64_t freeBytes;
};

// The header of the block a shared entry lives in.
struct SharedPage {
    void* unk00;
    void* unk08;
    SharedOwner* owner;
    uint16_t unk18;
    uint16_t freeUnits;
};

// A reference-counted entry inside a pooled block.
struct SharedEntry {
    void* text;
    int32_t refCount;
    int16_t pageOffset;
    uint8_t units;

    SharedPage* GetPage() { return reinterpret_cast<SharedPage*>(reinterpret_cast<uint8_t*>(this) + pageOffset); }
};

struct SharedNode {
    SharedEntry* entry;
};

extern SharedNode DAT_143873020;

void FUN_14233f950(void* text);

// A handle to a shared node; the static empty node is not counted.
struct SharedHandle {
    SharedNode* node;

    void FUN_14233f2d0(const SharedHandle& other);
};

// Copies another handle, taking a reference on its entry and dropping the old one.
void SharedHandle::FUN_14233f2d0(const SharedHandle& other) {
    if (other.node != &DAT_143873020)
        ++other.node->entry->refCount;
    if (node != &DAT_143873020) {
        SharedEntry* entry = node->entry;
        if (--entry->refCount == 0) {
            SharedPage* page = entry->GetPage();
            page->freeUnits += static_cast<uint16_t>(entry->units << 4);
            page->owner->freeBytes += entry->units << 4;
            FUN_14233f950(entry->text);
            entry->text = 0;
        }
    }
    node = other.node;
}
}   // namespace f4m_14233f2d0

// @f4 0x14233f370
namespace f4m_14233f370 {
extern "C" {
    int32_t FUN_142936d3e(const void* param1, const void* param2, size_t param3);
}

bool FUN_14233f370(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = FUN_142936d3e(param_rdi, param_rsi, compare_size);

    return (result == 0);
}
}   // namespace f4m_14233f370

// @f4 0x14233f390
namespace f4m_14233f390 {
extern "C" {
    int32_t FUN_142936d3e(const void* param1, const void* param2, size_t param3);
}

bool FUN_14233f390(const void* param_rdi, const void* param_rsi, const void* param_rdx)
{
    uint32_t compare_size = 0x30;
    int32_t result = FUN_142936d3e(param_rdi, param_rsi, compare_size);

    return (result == 0);
}
}   // namespace f4m_14233f390

// @f4 0x14233f3b0
namespace f4m_14233f3b0 {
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

void* FUN_14233f3b0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233f3b0

// @f4 0x14233f3f0
namespace f4m_14233f3f0 {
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

void* FUN_14233f3f0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233f3f0

// @f4 0x14233f430
namespace f4m_14233f430 {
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
void FUN_14233f1f0(void* apThis);

void* FUN_14233f430(void* apThis, unsigned int auiFlags)
{
	FUN_14233f1f0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233f430

// @f4 0x14233f4a0
namespace f4m_14233f4a0 {
struct MatrixPoolListNode
{
    MatrixPoolListNode* pPrev;
    MatrixPoolListNode* pNext;

    bool IsEmpty() const { return pNext == this; }
};

struct MatrixPoolEntryHandle
{
    void* pHeader;
};

struct MatrixPoolHandlePage : MatrixPoolListNode
{
    int UseCount;
    MatrixPoolEntryHandle* pFreeList;
};

struct MatrixPoolEntryHandleTable
{
    char pad0[0x10];
    MatrixPoolListNode FullPages;
    MatrixPoolListNode PartiallyFreePages;
};

extern "C" bool FUN_142340030(MatrixPoolEntryHandleTable* table);

// Scaleform::Render::MatrixPoolImpl::EntryHandleTable::AllocEntry  // src: PDB 1.10.155
MatrixPoolEntryHandle* FUN_14233f4a0(MatrixPoolEntryHandleTable* table, void* header)
{
    if (table->PartiallyFreePages.IsEmpty() && !FUN_142340030(table))
        return nullptr;

    MatrixPoolHandlePage* page = (MatrixPoolHandlePage*)table->PartiallyFreePages.pNext;
    MatrixPoolEntryHandle* freeEntry = (MatrixPoolEntryHandle*)page->pFreeList;
    void* nextHeader = freeEntry->pHeader;
    ++page->UseCount;
    page->pFreeList = (MatrixPoolEntryHandle*)nextHeader;
    if (freeEntry->pHeader == nullptr)
    {
        page->pPrev->pNext = page->pNext;
        page->pNext->pPrev = page->pPrev;
        page->pPrev = (MatrixPoolListNode*)-1;
        page->pNext = (MatrixPoolListNode*)-1;

        page->pPrev = (MatrixPoolListNode*)table->FullPages.pPrev;
        page->pNext = (MatrixPoolListNode*)&table->FullPages;
        table->FullPages.pPrev->pNext = (MatrixPoolListNode*)page;
        table->FullPages.pPrev = (MatrixPoolListNode*)page;
    }
    freeEntry->pHeader = header;
    return freeEntry;
}
}   // namespace f4m_14233f4a0

// @f4 0x14233f540
namespace f4m_14233f540 {
extern "C" void* FUN_142936d6e(void* dest, const void* src, size_t count);

struct Node_14233f540 {
    Node_14233f540* prev;
    uint32_t unk08;
    uint16_t unk0c;
    uint8_t unk0e;
    uint8_t pad0f;
};

extern "C" void FUN_14233f540(Node_14233f540* self, Node_14233f540* dest, Node_14233f540* src)
{
    if (dest == src) {
        return;
    }
    uint32_t size = static_cast<uint32_t>(src->unk0e) << 4;
    FUN_142936d6e(dest, src, static_cast<int64_t>(static_cast<int32_t>(size)));
    Node_14233f540* prev = dest->prev;
    dest->unk0c = static_cast<uint16_t>(reinterpret_cast<uintptr_t>(self) - reinterpret_cast<uintptr_t>(dest));
    *reinterpret_cast<Node_14233f540**>(prev) = dest;
}
}   // namespace f4m_14233f540

// @f4 0x14233f5c0
namespace f4m_14233f5c0 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_142340140(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Arg1* FUN_14233f5c0(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	unsigned __int64 r0 = FUN_142340140(auiArg0, auiArg2, auiArg3, (unsigned int)auiArg4);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace f4m_14233f5c0

// @f4 0x14233f5f0
namespace f4m_14233f5f0 {
extern unsigned char DAT_14386c780[];

// The result object holds the handle returned by the pool.  // src: PDB 1.10.155
typedef void* HMatrix;

// src: PDB 1.10.155
void* FUN_142340140(void* pPool, const void* pMatrix, const unsigned char* pCxform, unsigned int formatBits);

HMatrix* FUN_14233f5f0(void* pPool, HMatrix* pResult, const void* pMatrix, unsigned int formatBits)
{
    *pResult = FUN_142340140(pPool, pMatrix, DAT_14386c780, formatBits);
    return pResult;
}
}   // namespace f4m_14233f5f0

// @f4 0x14233f620
namespace f4m_14233f620 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_142340300(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

Arg1* FUN_14233f620(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	unsigned __int64 r0 = FUN_142340300(auiArg0, auiArg2, auiArg3, (unsigned int)auiArg4);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace f4m_14233f620

// @f4 0x14233f650
namespace f4m_14233f650 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern char DAT_14386c780[];
unsigned __int64 FUN_142340300(unsigned __int64, unsigned __int64, void*);

Arg1* FUN_14233f650(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_142340300(auiArg0, auiArg2, DAT_14386c780);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace f4m_14233f650

// @f4 0x14233f680
namespace f4m_14233f680 {
extern uint8_t DAT_1436d4300[]; // the type descriptor
extern uint8_t DAT_14386c780[]; // the type name

// src: reasoned (a handle returned by value)
struct Handle_14233f680
{
    Handle_14233f680(void* p) : pointer(p) {}

    void* pointer;
};

// src: reasoned
struct Registry_14233f680
{
    Handle_14233f680 FUN_14233f680(uint32_t flags);
    void*            FUN_142340140(void* type, void* name, uint32_t flags);
};

// Looks the registered type up and returns its handle.
Handle_14233f680 Registry_14233f680::FUN_14233f680(uint32_t flags)
{
    return Handle_14233f680(FUN_142340140(DAT_1436d4300, DAT_14386c780, flags));
}
}   // namespace f4m_14233f680

// @f4 0x14233f7d0
namespace f4m_14233f7d0 {
extern "C" bool FUN_142340b60(void* self, void* a, void* b, uint32_t c);

struct Cls_14233f7d0 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[8];
    uint64_t unk28;
    uint8_t unk30[0x38];
    void* unk68;
    uint8_t unk70[8];
    void* unk78;
};

extern "C" bool FUN_14233f7d0(Cls_14233f7d0* self, uint32_t mode)
{
    if (mode != 2) {
        uint64_t r8 = (self->unk18 + self->unk18 * 2) >> 5;
        if (self->unk28 < r8) {
            return false;
        }
    }
    if (mode == 0) {
        void* rdx = self->unk78;
        if (rdx != nullptr) {
            void** r8 = static_cast<void**>(self->unk68);
            if (FUN_142340b60(self, rdx, *r8, 0)) {
                return true;
            }
        }
    }
    void* rdx = self->unk68;
    void* r8 = *static_cast<void**>(rdx);
    return FUN_142340b60(self, rdx, r8, mode);
}
}   // namespace f4m_14233f7d0

// @f4 0x14233f900
namespace f4m_14233f900 {
extern "C" void FUN_14233f950(void* self);

struct FUN_14233f900_Struct {
    void* unk00;
    uint32_t unk08;
    int16_t unk0c;
    uint8_t unk0e;
    uint8_t pad0f;
    uint8_t unk10[0x0a];
    int16_t unk1a;
};

extern "C" void FUN_14233f900(FUN_14233f900_Struct* self)
{
    if (--self->unk08 == 0) {
        uint16_t ax = (uint16_t)self->unk0e << 4;
        int64_t rdx = self->unk0c;
        int16_t* p1 = reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(self) + rdx + 0x1a);
        *p1 += static_cast<int16_t>(ax);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        uint32_t eax = (uint32_t)self->unk0e << 4;
        void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + rdx + 0x10);
        uint64_t* p2 = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x28);
        *p2 += static_cast<int64_t>(static_cast<int32_t>(eax));
        FUN_14233f950(self->unk00);
        self->unk00 = nullptr;
    }
}
}   // namespace f4m_14233f900

// @f4 0x14233f950
namespace f4m_14233f950 {
extern "C" void* DAT_146577eb0;

struct Node_14233f950 {
    Node_14233f950* prev;
    Node_14233f950* next;
    uint32_t count;
    uint32_t unk14;
    Node_14233f950* unk18;
    Node_14233f950* unk20;
};

extern "C" void FUN_14233f950(Node_14233f950* self)
{
    Node_14233f950* r8 = reinterpret_cast<Node_14233f950*>(reinterpret_cast<uintptr_t>(self) & 0xfffffffffffff800ULL);
    Node_14233f950* r9 = self;

    if (r8->unk18 == nullptr) {
        Node_14233f950* rdx = r8->prev;
        Node_14233f950* rax = r8->next;
        rdx->next = rax;
        rax = r8->prev;
        rdx = r8->next;
        rdx->prev = rax;
        Node_14233f950* rcx = r8->unk20;
        r8->prev = reinterpret_cast<Node_14233f950*>(0xffffffffffffffffULL);
        r8->next = reinterpret_cast<Node_14233f950*>(0xffffffffffffffffULL);
        rax = *reinterpret_cast<Node_14233f950**>(reinterpret_cast<uint8_t*>(rcx) + 0x28);
        rcx = reinterpret_cast<Node_14233f950*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        r8->next = rax;
        r8->prev = rcx;
        rax = rcx->next;
        rax->prev = r8;
        rcx->next = r8;
    }

    Node_14233f950* rax = r8->unk18;
    r9->prev = rax;
    --r8->count;
    r8->unk18 = r9;

    if (r8->count != 0) {
        return;
    }

    Node_14233f950* rcx = r8->prev;
    rax = r8->next;
    rcx->next = rax;
    rcx = r8->next;
    rax = r8->prev;
    rcx->prev = rax;
    r8->prev = reinterpret_cast<Node_14233f950*>(0xffffffffffffffffULL);
    r8->next = reinterpret_cast<Node_14233f950*>(0xffffffffffffffffULL);
    rcx = static_cast<Node_14233f950*>(DAT_146577eb0);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    reinterpret_cast<void(*)(void*, Node_14233f950*)>(vtbl[0xc])(rcx, r8);
}
}   // namespace f4m_14233f950

// @f4 0x14233f9f0
namespace f4m_14233f9f0 {
// A node of an intrusive doubly linked list: next at +0, previous at +8.
struct ListNode
{
	ListNode* m_next;
	ListNode* m_prev;

	void FUN_14233f9f0();
};

// Takes the node out of its list and marks its links as unlinked.
void ListNode::FUN_14233f9f0()
{
	m_next->m_prev = m_prev;
	m_prev->m_next = m_next;
	m_next = reinterpret_cast<ListNode*>(-1);
	m_prev = reinterpret_cast<ListNode*>(-1);
}
}   // namespace f4m_14233f9f0

// @f4 0x14233fa20
namespace f4m_14233fa20 {
struct ListNode {
    ListNode* prev;
    ListNode* next;
};

void FUN_14233fa20(ListNode* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = (ListNode*)-1;
    node->next = (ListNode*)-1;
}
}   // namespace f4m_14233fa20

// @f4 0x14233fa50
namespace f4m_14233fa50 {
struct ValueData {
    uint64_t header;
    uint32_t size;
    uint16_t capacity;
    uint8_t subtype;
    uint8_t flags;
};

struct ValueHandle {
    ValueData* data;
};

struct ValuePool;
struct PoolOwner {
    void* allocator;
    ValuePool* pool;
};

struct ValuePage {
    uint8_t pageHeader[0x20];
    PoolOwner* owner;
};

struct VectorPair {
    __m128 first;
    __m128 second;
};

extern const VectorPair DAT_14386c780;
extern const uint8_t DAT_143872fd0[][5];

bool FUN_1421ad9c0(const VectorPair*, const VectorPair*);
void FUN_142340660(ValuePool*, ValueHandle*, uint32_t);

struct ValueBuffer {
    ValueHandle* handle;

    void FUN_14233fa50(const VectorPair& value);
};

void ValueBuffer::FUN_14233fa50(const VectorPair& value)
{
    if (!(handle->data->flags & 1)) {
        if (FUN_1421ad9c0(&value, &DAT_14386c780)) {
            return;
        }

        ValueHandle* current = handle;
        const uint32_t flags = current->data->flags | 1;
        const uintptr_t pageAddress = reinterpret_cast<uintptr_t>(current) & ~uintptr_t(0x7ff);
        ValuePage* page = reinterpret_cast<ValuePage*>(pageAddress);
        FUN_142340660(page->owner->pool, current, flags);
    }

    ValueData* data = handle->data;
    const size_t slot = DAT_143872fd0[data->flags & 0xf][0] + size_t(1);
    __m128* destination = reinterpret_cast<__m128*>(data) + slot;
    destination[0] = value.first;
    destination[1] = value.second;
}
}   // namespace f4m_14233fa50

// @f4 0x14233fc60
namespace f4m_14233fc60 {
struct Block_14233fc60
{
    uint8_t pad[0xf];
    uint8_t type : 4;       // 0xf
    uint8_t dirty : 1;
    uint8_t pad2 : 3;
    uint8_t data[1];        // 0x10
};

struct Mat_14233fc60
{
    uint32_t m[12];

    Mat_14233fc60& operator=(const Mat_14233fc60& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3];
        m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7];
        m[8] = o.m[8]; m[9] = o.m[9]; m[10] = o.m[10]; m[11] = o.m[11];
        return *this;
    }
};

struct Row_14233fc60
{
    uint8_t pad[0x10];
    Mat_14233fc60 mat;
};

struct Context_14233fc60
{
    char pad[8];
    void* owner;            // 0x08
};

struct Page_14233fc60
{
    char pad[0x20];
    Context_14233fc60* context;     // 0x20
};

extern uint8_t DAT_1458d0810[];
extern uint8_t DAT_143872fd4[];

void FUN_142340660(void* owner, Block_14233fc60** slot, uint32_t flags);

struct Holder_14233fc60
{
    Block_14233fc60** slot;

    void FUN_14233fc60(const Mat_14233fc60* src);
};

void Holder_14233fc60::FUN_14233fc60(const Mat_14233fc60* src)
{
    Block_14233fc60** s = slot;
    uint8_t flags = ((uint8_t*)*s)[0xf];
    if (!(flags & 0x10))
    {
        if (memcmp(src, DAT_1458d0810, 0x30) == 0)
            return;
        Page_14233fc60* page = (Page_14233fc60*)((uint64_t)s & 0xfffffffffffff800ull);
        FUN_142340660(page->context->owner, s, flags | 0x10);
    }
    Block_14233fc60* block = *slot;
    Row_14233fc60* row = (Row_14233fc60*)((char*)block + (int)(DAT_143872fd4[block->type * 5] << 4));
    row->mat = *src;
}
}   // namespace f4m_14233fc60

// @f4 0x14233fd50
namespace f4m_14233fd50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233fd50
extern "C" int memcmp(const void* a, const void* b, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    DAT_1436d4300;
    inline void        SetMatrix(const Matrix2x4 &m);
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend bool                operator == (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
        return memcmp(m1.M, m2.M, sizeof(Matrix2x4<T>)) == 0;
	}
};
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class MatrixPool;
}
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
struct HandlePage;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo DAT_143872fd0[Has_TableSize];
};
struct EntryHandle
{
    typedef HMatrixConstants::ElementIndex ElementIndex;
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline HandlePage* GetHandlePage();
    void ReallocToFormat(unsigned formatBits);
    void ReallocAddElement(ElementIndex index);
    inline Matrix2F* GetTextureMatrixPtr(ElementIndex e);
    inline bool      FormatHasElement(ElementIndex index) const;
};
class EntryHandleTable
{
    friend struct EntryHandle;
    MemoryHeap*         pHeap;
    MatrixPool*         pPool;
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    Matrix2F*   GetTextureMatrixPtr(ElementIndex e) { return (Matrix2F*)GetData(e); }
    const ElementsInfo& GetElementInfo() const
    { return DAT_143872fd0[Format & Has_TableMask]; }
    bool FormatHasElement(ElementIndex index)
    {
        return (Format & (1<<index)) != 0;
    }
    unsigned GetFormatBits() const { return (unsigned)Format; }
};
inline Matrix2F* EntryHandle::GetTextureMatrixPtr(ElementIndex e)
{ return pHeader->GetTextureMatrixPtr(e); }
inline bool      EntryHandle::FormatHasElement(ElementIndex index) const
{ return pHeader->FormatHasElement(index); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
    static ElementIndex toTextureElementIndex(unsigned index)
    {
        return (ElementIndex)(Element_T0 + index);
    }
public:
    void            SetTextureMatrix(const Matrix2F& m, unsigned index);
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
    friend struct EntryHandle;
private:
    bool        reallocMatrixData(EntryHandle* handle, unsigned formatBits);
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
enum {
    Pool_HandlePageSize = 2048 - 16,
    Pool_HandlePageAlign= 2048,
    Pool_HandlePageMask = Pool_HandlePageAlign-1,
    Pool_DataPageSize   = 4096,
    Pool_DataPageAlign  = Pool_DataUnitAlign
};
struct HandlePageBase : ListNode<HandlePageBase>
{
    unsigned          UseCount;
    EntryHandle*      pFreeList;
    EntryHandleTable* pTable;
};
struct HandlePage : HandlePageBase
{
};
inline HandlePage* EntryHandle::GetHandlePage()
{
    return (HandlePage*)(UPInt(this) & ~UPInt(Pool_HandlePageMask));
}
void EntryHandle::ReallocToFormat(unsigned formatBits)
{
    GetHandlePage()->pTable->pPool->reallocMatrixData(this, formatBits);
}
void EntryHandle::ReallocAddElement(ElementIndex index)
{
    ReallocToFormat(pHeader->GetFormatBits() | (1 << index));
}
void HMatrix::SetTextureMatrix(const Matrix2F& m, unsigned index)
{
    ElementIndex e = toTextureElementIndex(index);
    if (!pHandle->FormatHasElement(e))
    {
        if (m == Matrix2F::DAT_1436d4300)
            return;
        pHandle->ReallocAddElement(e);
    }
    *pHandle->GetTextureMatrixPtr(e) = m;
}
}}}
}   // namespace f4m_14233fd50

// @f4 0x14233fe50
namespace f4m_14233fe50 {
struct ValueData
{
    uint64_t header;
    uint32_t size;
    union
    {
        uint32_t attributes;
        struct
        {
            uint16_t capacity;
            uint8_t subtype;
            uint8_t flags;
        } fields;
    };
};

struct ValueHandle
{
    ValueData* data;
};

struct ValuePool;
struct PoolOwner
{
    void* allocator;
    ValuePool* pool;
};

struct ValuePage
{
    unsigned char pageHeader[0x20];
    PoolOwner* owner;
};

extern const uint8_t DAT_143872fd3[][5];
void FUN_142340660(ValuePool* pool, ValueHandle* handle, uint32_t flags);

struct ValueBuffer
{
    ValueHandle* handle;

    void FUN_14233fe50(const void* source, size_t size);
};

void ValueBuffer::FUN_14233fe50(const void* source, size_t size)
{
    if (!(handle->data->fields.flags & 8))
    {
        if (!source)
            return;

        const uint32_t flags = (handle->data->attributes >> 24) | 8;
        const uintptr_t pageAddress = reinterpret_cast<uintptr_t>(handle) & ~uintptr_t(0x7ff);
        ValuePage* page = reinterpret_cast<ValuePage*>(pageAddress);
        FUN_142340660(page->owner->pool, handle, flags);
    }

    ValueData* data = handle->data;
    const int offset = DAT_143872fd3[data->fields.flags & 0xf][0] * 16;
    unsigned char* destination = reinterpret_cast<unsigned char*>(data + 1) + offset;
    if (source)
    {
        memcpy(destination, source, size);
        return;
    }
    memset(destination, 0, size);
}
}   // namespace f4m_14233fe50

// @f4 0x14233ff00
namespace f4m_14233ff00 {
extern "C" bool FUN_1423404e0(void* self, uint64_t size);

struct Cls_14233ff00 {
    uint8_t unk00[0x70];
    uint8_t* unk70;
};

extern "C" void* FUN_14233ff00(Cls_14233ff00* self, uint64_t size, void* ptr)
{
    uint8_t* rax = self->unk70;
    uint64_t rdi = size + 0x10;
    if (rax != nullptr) {
        uint16_t v = *reinterpret_cast<uint16_t*>(rax + 0x18);
        if (static_cast<uint64_t>(v) >= rdi) {
            goto alloc;
        }
    }
    if (!FUN_1423404e0(self, rdi)) {
        return nullptr;
    }
alloc:
    {
        uint8_t* rcx = self->unk70;
        uint64_t rbx = size >> 4;
        uint16_t ax = *reinterpret_cast<uint16_t*>(rcx + 0x18);
        uint16_t* r8 = reinterpret_cast<uint16_t*>(rcx + 0x18);
        uint8_t* rdx = rcx - ax + 0x1000;
        uint8_t bl = static_cast<uint8_t>(rbx) + 1;
        uint16_t cx = static_cast<uint16_t>(reinterpret_cast<uintptr_t>(rcx) - reinterpret_cast<uintptr_t>(rdx));
        *reinterpret_cast<uint16_t*>(rdx + 0xc) = cx;
        *reinterpret_cast<void**>(rdx) = ptr;
        *reinterpret_cast<uint32_t*>(rdx + 8) = 1;
        *reinterpret_cast<uint8_t*>(rdx + 0xe) = bl;
        *reinterpret_cast<uint8_t*>(rdx + 0xf) = 0;
        *r8 = static_cast<uint16_t>(*r8 - static_cast<uint16_t>(rdi));
        return rdx;
    }
}
}   // namespace f4m_14233ff00

// @f4 0x14233ffa0
namespace f4m_14233ffa0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MatrixPool.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233ffa0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size, UPInt align)                          { return heap->Alloc(size, align); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class MatrixPool;
}
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
struct DataPage;
struct HandlePage;
struct HandlePageBase;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
};
class EntryHandleTable
{
    MemoryHeap*         pHeap;
    MatrixPool*         pPool;
    List<HandlePage, HandlePageBase> FullPages;
    List<HandlePage, HandlePageBase> PartiallyFreePages;
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
private:
    MemoryHeap* pHeap;
    UPInt       AllocatedSpace;
    UPInt       DataPageCount;
    UPInt       FreedSpace;
    EntryHandleTable HandleTable;
    List<DataPage> DataPages;
    DataPage* pAllocPage;
    DataPage* pSqueezePage;
    DataPage* pLastFreedPage;
    bool        allocDataPage();
};
}}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
enum {
    Pool_HandlePageSize = 2048 - 16,
    Pool_HandlePageAlign= 2048,
    Pool_HandlePageMask = Pool_HandlePageAlign-1,
    Pool_DataPageSize   = 4096,
    Pool_DataPageAlign  = Pool_DataUnitAlign
};
struct DataPage : ListNode<DataPage>
{
    MatrixPool* pPool;
    UInt16      FreeTail;
    UInt16      FreeMiddle;
    static inline UPInt  GetDataSize()
    { return Pool_DataPageSize - sizeof(DataPage); }
    void Init(MatrixPool* pool)
    {
        pPool     = pool;
        FreeTail  = (UInt16)DataPage::GetDataSize();
        FreeMiddle= 0;
    }
};
bool MatrixPool::allocDataPage()
{
    DataPage* page;
    if (!pLastFreedPage)
    {
        page = (DataPage*)Scaleform::Memory::AllocInHeap((pHeap),(Pool_DataPageSize),(Pool_DataPageAlign));
        if (!page) return false;
    }
    else
    {
        page = pLastFreedPage;
        pLastFreedPage = 0;
    }
    page->Init(this);
    DataPages.PushBack(page);
    AllocatedSpace += DataPage::GetDataSize();
    DataPageCount++;
    pAllocPage = page;
    return true;
}
}}}
}   // namespace f4m_14233ffa0
