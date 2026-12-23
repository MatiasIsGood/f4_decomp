// src/f4staging/f4blk_141b00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x141b0c190
namespace f4m_141b0c190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b0c190()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 40, 0, false);
}
}   // namespace f4m_141b0c190

// @f4 0x141b0c1d0
namespace f4m_141b0c1d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b0c1d0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 56, 0, false);
}
}   // namespace f4m_141b0c1d0

// @f4 0x141b0c230
namespace f4m_141b0c230 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0c230(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_141b0c230

// @f4 0x141b0c2b0
namespace f4m_141b0c2b0 {
extern "C" void FUN_14148a8b0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Node_141b0c2b0 {
    Node_141b0c2b0* next;
    Node_141b0c2b0* prev;
    uint64_t unk10;
    uint64_t unk18;
};

struct List_141b0c2b0 {
    Node_141b0c2b0* head;
};

extern "C" void FUN_141b0c2b0(List_141b0c2b0* self)
{
    Node_141b0c2b0* head = self->head;
    if (head != nullptr) {
        Node_141b0c2b0* node = head->next;
        if (node != head) {
            do {
                Node_141b0c2b0* next = node->next;
                FUN_14148a8b0(&node->unk10);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, node, false);
                node = next;
            } while (node != self->head);
        }
        Node_141b0c2b0* h = self->head;
        h->prev = h;
        Node_141b0c2b0* h2 = self->head;
        h2->next = h2;
    }
}
}   // namespace f4m_141b0c2b0

// @f4 0x141b0c370
namespace f4m_141b0c370 {
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t a, uint32_t b);

struct Node_141b0c370 {
    Node_141b0c370* next;
    Node_141b0c370* prev;
};

struct List_141b0c370 {
    Node_141b0c370* head;
};

extern "C" bool FUN_141b0c370(List_141b0c370* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node_141b0c370* node = static_cast<Node_141b0c370*>(FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, 0));
    self->head = node;
    if (node != nullptr) {
        node->next = node;
        Node_141b0c370* head = self->head;
        head->prev = head;
    }
    return self->head != nullptr;
}
}   // namespace f4m_141b0c370

// @f4 0x141b0c3d0
namespace f4m_141b0c3d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ListLink
{
    ListLink* next;
    ListLink* previous;
};

struct LinkedList
{
    ListLink* sentinel;

    int32_t FUN_141b0c3d0();
};

int32_t LinkedList::FUN_141b0c3d0()
{
    const size_t nodeSize = 56;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    sentinel = static_cast<ListLink*>(FUN_141b0efd0(&DAT_1438cc980, nodeSize, 0, false));
    if (sentinel)
    {
        sentinel->next = sentinel;
        sentinel->previous = sentinel;
    }
    return sentinel != 0 ? 1 : 0;
}
}   // namespace f4m_141b0c3d0

// @f4 0x141b0c430
namespace f4m_141b0c430 {
// src: reasoned name (std::list _Buynode shape with the engine allocator): allocates a list node from the
// MemoryManager and copy-constructs the 24-byte value into it; the links are set by the caller.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

struct Value141b0c430
{
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
};

struct Node141b0c430
{
    Node141b0c430* next;    // 00
    Node141b0c430* prev;    // 08
    Value141b0c430 value;   // 10
};

class List141b0c430
{
public:
    Node141b0c430* BuyNode(const Value141b0c430& value);
};

Node141b0c430* List141b0c430::BuyNode(const Value141b0c430& value)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node141b0c430* node = (Node141b0c430*)DAT_1438cc980.Allocate(sizeof(Node141b0c430), 0, false);
    if (node)
        ::new ((void*)&node->value) Value141b0c430(value);
    return node;
}
}   // namespace f4m_141b0c430

// @f4 0x141b0c4a0
namespace f4m_141b0c4a0 {
struct Result1;

struct Member10_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0x10];
	Member10_Result1 k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141489a10(void*, unsigned __int64);

Result1* FUN_141b0c4a0(void*, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	if (&r1->k10)
	{
	FUN_141489a10(&r1->k10, auiArg1);
	}
	}
	return r1;
}
}   // namespace f4m_141b0c4a0

// @f4 0x141b0c510
namespace f4m_141b0c510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b0c510(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b0c510

// @f4 0x141b0c550
namespace f4m_141b0c550 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b0c550(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b0c550

// @f4 0x141b0c590
namespace f4m_141b0c590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141b0c590(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_141b0c590

// @f4 0x141b0c5e0
namespace f4m_141b0c5e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141b0c5e0(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_141b0c5e0

// @f4 0x141b0c740
namespace f4m_141b0c740 {
struct ListNode
{
    ListNode* previous;
    ListNode* next;
};

struct NodeList
{
    ListNode* head;
};

struct Object
{
    NodeList* list;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);

void FUN_141b0c740(Object* object)
{
    NodeList* list = object->list;
    ListNode* node = list->head;

    node->next->previous = node->previous;
    node->previous->next = node->next;
    node->next = NULL;
    node->previous = NULL;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    DAT_1438cc980.Deallocate(node, false);
}
}   // namespace f4m_141b0c740

// @f4 0x141b0c7a0
namespace f4m_141b0c7a0 {
extern "C" void FUN_14148a8b0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Node_141b0c7a0 {
    Node_141b0c7a0* next;
    Node_141b0c7a0* prev;
    uint8_t unk10[0x10];
};

struct List_141b0c7a0 {
    Node_141b0c7a0* head;
};

extern "C" void FUN_141b0c7a0(List_141b0c7a0* self)
{
    Node_141b0c7a0* node = self->head->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = nullptr;
    node->next = nullptr;
    FUN_14148a8b0(&node->unk10);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
}
}   // namespace f4m_141b0c7a0

// @f4 0x141b0c810
namespace f4m_141b0c810 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142e0a6a8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_141b0c810(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142e0a6a8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_141b0c810

// @f4 0x141b0c880
namespace f4m_141b0c880 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6bb2d850...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambda6bb2d850FuncImpl
{
    virtual Lambda6bb2d850FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6bb2d850FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6bb2d850FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda6bb2d850FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141b0c880

// @f4 0x141b0c8e0
namespace f4m_141b0c8e0 {
class Target_141b0c8e0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void* Slot06(void* a, void* b);
};

struct Holder_141b0c8e0 {
    void* unk00;               // 00
    Target_141b0c8e0* target;  // 08
};

// src: reasoned; slot 6 of the held target with the two values the arguments point to. Name unknown.
void* FUN_141b0c8e0(const Holder_141b0c8e0* holder, void* const* a, void* const* b)
{
    return holder->target->Slot06(*a, *b);
}
}   // namespace f4m_141b0c8e0

// @f4 0x141b0c900
namespace f4m_141b0c900 {
void* FUN_141b0c900(void* value)
{
    return value;
}
}   // namespace f4m_141b0c900

// @f4 0x141b0c910
namespace f4m_141b0c910 {
void* FUN_141b0c910(void* value)
{
    return value;
}
}   // namespace f4m_141b0c910

// @f4 0x141b0c920
namespace f4m_141b0c920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141b0c920(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b0c920

// @f4 0x141b0c930
namespace f4m_141b0c930 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_142e0a6a8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_141b0c930(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_142e0a6a8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_141b0c930

// @f4 0x141b0c9a0
namespace f4m_141b0c9a0 {
struct Node
{
    virtual Node* unknown000(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void FUN_141b0c9a0(Node* object, Node* source)
{
    Node* owner = source->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == source)
        object->unknown018 = owner->unknown000(object);
    else
        object->unknown018 = owner->unknown000(NULL);
}
}   // namespace f4m_141b0c9a0

// @f4 0x141b0ca10
namespace f4m_141b0ca10 {
// src: reasoned name

extern unsigned char DAT_1438440a0[];

void* FUN_141b0ca10()
{
    return DAT_1438440a0;
}
}   // namespace f4m_141b0ca10

// @f4 0x141b0ca20
namespace f4m_141b0ca20 {
class MemoryManager;
class GameAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements_141b0ca20(GameAllocator*, size_t count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            memory = FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace f4m_141b0ca20

// @f4 0x141b0ca90
namespace f4m_141b0ca90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b0ca90(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b0ca90

// @f4 0x141b0cad0
namespace f4m_141b0cad0 {
void* FUN_141b0cad0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141b0cad0

// @f4 0x141b0cae0
namespace f4m_141b0cae0 {
void FUN_141b0a730(void* object, void* data, unsigned long long size);

struct Holder_141b0cae0 {
    void* object;  // 00
};

// src: reasoned; FUN_141b0a730 with one more byte than the length (the terminator), returning that size. Name unknown.
unsigned long long FUN_141b0cae0(const Holder_141b0cae0* holder, void* data, unsigned long long length)
{
    unsigned long long size = length + 1;
    FUN_141b0a730(holder->object, data, size);
    return size;
}
}   // namespace f4m_141b0cae0

// @f4 0x141b0cb80
namespace f4m_141b0cb80 {
uint64_t FUN_141b67100(uint64_t);
uint64_t FUN_141b67140(uint64_t);
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_141b09b80(uint64_t);

extern unsigned char DAT_142e0a838[];

uint64_t FUN_141b0cb80(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142e0a838);
    FUN_141b67100((arg1 + 8));
    FUN_141b67140(arg1 + 0x8);
    FUN_141b41e60(arg1 + 0x18);
    return FUN_141b09b80(arg1);
}
}   // namespace f4m_141b0cb80

// @f4 0x141b0cbd0
namespace f4m_141b0cbd0 {
struct Object;
struct Local10;
struct Local8;
struct Arg1;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

struct Local10
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned int u0;
};

struct Arg1
{
	unsigned char u0;
};

extern unsigned int DAT_145c05e64;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_143847004;
void FUN_141b678d0(void*, void*, void*);
void FUN_141b0f450(void*, void*);
unsigned int FUN_141b0cd30(unsigned __int64, unsigned __int64);
void FUN_141b678a0(void*);

unsigned int FUN_141b0cbd0(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Local10 kLocal10;
	kLocal10.u0 = 0xffffffffffffffff;
	FUN_141b678d0(&apThis->k8, &kLocal8, &kLocal10);
	unsigned int v0 = kLocal8.u0;
	apArg1->u0 = 0;
	if (DAT_145c05e64 == v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x108, 0, false);
	if (!r2)
	{
	return 0;
	}
	unsigned int r3 = FUN_141b0cd30(r2, kLocal10.u0);
	return (unsigned int)r3;
	}
	if (DAT_143847004 == v0)
	{
	FUN_141b678a0(&apThis->k8);
	apArg1->u0 = 1;
	}
	return 0;
}
}   // namespace f4m_141b0cbd0

// @f4 0x141b0cca0
namespace f4m_141b0cca0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0a838[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b09b80(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141b67100(void*, int);
void* FUN_141b67140(void*);

void* FUN_141b0cca0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0a838;
    FUN_141b67100(&apArg1->m8, apArg2);
    FUN_141b67140(&apArg1->m8);
    FUN_141b41e60(&apArg1->m18);
    FUN_141b09b80(apArg1);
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
}   // namespace f4m_141b0cca0

// @f4 0x141b0cd30
namespace f4m_141b0cd30 {
struct Object;

struct Member98_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x90];
	Member98_Object k98;
};

extern void* DAT_142e0a878[];
void FUN_141b0ab70();
void FUN_141b0cf80(void*, unsigned __int64);

Object* FUN_141b0cd30(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b0ab70();
	apThis->pVtable = DAT_142e0a878;
	FUN_141b0cf80(&apThis->k98, auiArg1);
	return apThis;
}
}   // namespace f4m_141b0cd30

// @f4 0x141b0cd80
namespace f4m_141b0cd80 {
struct Member98
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x90];
	Member98 k98;
};
extern void* DAT_142e0a878[];
void FUN_141b0d020(void* apThis);
void FUN_141b0ac70(Object* apThis);

void FUN_141b0cd80(Object* apThis)
{
	apThis->pVtable = DAT_142e0a878;
	FUN_141b0d020(&apThis->k98);
	FUN_141b0ac70(apThis);
}
}   // namespace f4m_141b0cd80

// @f4 0x141b0cdc0
namespace f4m_141b0cdc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141b0d060(void*);

void FUN_141b0cdc0(Object* apArg1)
{
    FUN_141b0d060(&apArg1->m98);
}
}   // namespace f4m_141b0cdc0

// @f4 0x141b0cde0
namespace f4m_141b0cde0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141b0d070(void*);

void FUN_141b0cde0(Object* apArg1)
{
    FUN_141b0d070(&apArg1->m98);
}
}   // namespace f4m_141b0cde0

// @f4 0x141b0ce00
namespace f4m_141b0ce00 {
class DispatchInterface141b0ce00_27 {
public:

    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface141b0ce00_3b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t DAT_145c05e64;

void FUN_141b0ce00(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    if (!(arg2 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>((arg1 + 0x98));
            reinterpret_cast<DispatchInterface141b0ce00_27*>((arg1 + 0x98))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3);
            const uint32_t value411 = outputValue1;
            const uint32_t value451 = DAT_145c05e64;
            if (!(value451 == value411)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg1);
                reinterpret_cast<DispatchInterface141b0ce00_3b*>(arg1)->Invoke();
            }
        }
    }
}
}   // namespace f4m_141b0ce00

// @f4 0x141b0ce50
namespace f4m_141b0ce50 {
class DispatchInterface141b0ce50_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface141b0ce50_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint32_t DAT_145c05e64;
extern uint32_t DAT_143847000;
extern uint32_t DAT_143846ff4;

uint64_t FUN_141b0ce50(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0ce50_2a*>((arg1 + 0x98))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3, arg4);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4);
    if (value3 <= 0) {
        return callResult1;
    }
    const uint32_t value4 = outputValue1;
    const uint32_t value5 = DAT_145c05e64;
    if (value5 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint32_t value6 = DAT_143847000;
    if (value6 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint32_t value7 = DAT_143846ff4;
    if (value7 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141b0ce50_55*>(arg1)->Invoke();
    return callResult2;
}
}   // namespace f4m_141b0ce50

// @f4 0x141b0cec0
namespace f4m_141b0cec0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141b67100(void*);

void FUN_141b0cec0(Object* apArg1)
{
    FUN_141b67100(&apArg1->m98);
}
}   // namespace f4m_141b0cec0

// @f4 0x141b0ced0
namespace f4m_141b0ced0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Member_FUN_141b0d020
{
public:
    ~Member_FUN_141b0d020() throw();

    uint8_t data[0x20];
};

class Base_FUN_141b0ac70
{
public:
    virtual ~Base_FUN_141b0ac70() throw();

    uint8_t data[0x90];
};

class BSCompanionDirectConnection : public Base_FUN_141b0ac70
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    virtual ~BSCompanionDirectConnection() throw() {}
    void* FUN_141b0ced0(uint32_t flags);

    Member_FUN_141b0d020 member;    // 0x98
};

void* BSCompanionDirectConnection::FUN_141b0ced0(uint32_t flags)
{
    this->BSCompanionDirectConnection::~BSCompanionDirectConnection();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141b0ced0

// @f4 0x141b0cf50
namespace f4m_141b0cf50 {
// movzx eax, byte ptr [rcx + 0x100]. // src: reasoned name

unsigned char FUN_141b0cf50(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x100);
}
}   // namespace f4m_141b0cf50

// @f4 0x141b0cf60
namespace f4m_141b0cf60 {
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

unsigned int FUN_141b0cf60(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_141b0cf60

// @f4 0x141b0cf70
namespace f4m_141b0cf70 {
class BSCompanionDirectConnection;

bool FUN_141b0cf70(const BSCompanionDirectConnection*)
{
    return true;
}
}   // namespace f4m_141b0cf70
