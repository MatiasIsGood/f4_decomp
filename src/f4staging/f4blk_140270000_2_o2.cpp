// src/f4staging/f4blk_140270000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stdexcept>
#include <new>

// @f4 0x140272020
namespace f4m_140272020 {
struct Comp
{
    unsigned char m0;
};

struct Object
{
    const char** first;
    const char** second;
};

void FUN_1402719f0(const char**, const char**, Comp, const char***);
void FUN_140271b40(const char**, const char**, Comp, __int64*, const char***);
void FUN_140272170(const char**, const char**, Comp);
Object FUN_140272320(const char**, const char**, Comp);

void FUN_140272020(const char** _First, const char** _Last, __int64 _Ideal, Comp _Pred)
{
    __int64 _Count = _Last - _First;
    for (; 32 < _Count && 0 < _Ideal; _Count = _Last - _First)
    {
        Object _Mid = FUN_140272320(_First, _Last, _Pred);
        _Ideal /= 2;
        _Ideal += _Ideal / 2;

        if (_Mid.first - _First < _Last - _Mid.second)
        {
            FUN_140272020(_First, _Mid.first, _Ideal, _Pred);
            _First = _Mid.second;
        }
        else
        {
            FUN_140272020(_Mid.second, _Last, _Ideal, _Pred);
            _Last = _Mid.first;
        }
    }
    if (32 < _Count)
    {
        if (1 < _Last - _First)
        {
            FUN_140271b40(_First, _Last, _Pred, 0, 0);
        }
        FUN_140272170(_First, _Last, _Pred);
    }
    else if (1 < _Count)
    {
        FUN_1402719f0(_First, _Last, _Pred, 0);
    }
}
}   // namespace f4m_140272020

// @f4 0x1402722d0
namespace f4m_1402722d0 {
// src: moves a range of eight-byte entries and returns the end of the destination range.
uint64_t* CopyEntryRange(void*, const uint64_t* first, const uint64_t* last, uint64_t* destination)
{
    size_t count = last - first;
    uint64_t* copied = static_cast<uint64_t*>(memmove(destination, first, count * sizeof(*first)));
    return copied + count;
}
}   // namespace f4m_1402722d0

// @f4 0x1402725e0
namespace f4m_1402725e0 {
// src: moves eight-byte entries and returns the end of the copied range.
uint64_t* CopyEntriesForward_1402725e0(const uint64_t* first, const uint64_t* last, uint64_t* destination)
{
    size_t count = last - first;
    uint64_t* copied = static_cast<uint64_t*>(memmove(destination, first, count * sizeof(*first)));
    return copied + count;
}
}   // namespace f4m_1402725e0

// @f4 0x140272610
namespace f4m_140272610 {
// src: moves eight-byte entries and returns the end of the copied range.
uint64_t* CopyEntriesForward_140272610(const uint64_t* first, const uint64_t* last, uint64_t* destination)
{
    size_t count = last - first;
    uint64_t* copied = static_cast<uint64_t*>(memmove(destination, first, count * sizeof(*first)));
    return copied + count;
}
}   // namespace f4m_140272610

// @f4 0x1402726f0
namespace f4m_1402726f0 {
void FUN_140271b40(void* first, void* last, void* extra, uint64_t flags, uint64_t options);

void FUN_1402726f0(uint8_t* first, uint8_t* last, void* extra)
{
    int64_t count = (last - first) & ~7;
    if (count > 8)
        FUN_140271b40(first, last, extra, 0, 0);
}
}   // namespace f4m_1402726f0

// @f4 0x140272720
namespace f4m_140272720 {
struct Elem_140272720 { void* p; };

// Empty comparison functor passed by value (std::sort style predicate).
struct Less_140272720 {
    bool operator()(const Elem_140272720& a, const Elem_140272720& b) const;
};

void FUN_140272020(Elem_140272720* first, Elem_140272720* last, int64_t count, Less_140272720 pred);

void FUN_140272720(Elem_140272720* first, Elem_140272720* last, Less_140272720 pred)
{
    FUN_140272020(first, last, last - first, pred);
}
}   // namespace f4m_140272720

// @f4 0x140272740
namespace f4m_140272740 {
// FUN_140272740: a sort entry point: passes the range and the (empty) comparison object on to FUN_140272170. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_140272740 {
};

void FUN_140272170(void* a_first, void* a_last, Less_140272740 a_pred);

void FUN_140272740(void* a_first, void* a_last, Less_140272740 a_pred)
{
    FUN_140272170(a_first, a_last, a_pred);
}
}   // namespace f4m_140272740

// @f4 0x140272770
namespace f4m_140272770 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// A node of a doubly linked list with a 16-byte value.
struct ListNode_140272770
{
	ListNode_140272770* m_next;  // 00
	ListNode_140272770* m_prev;  // 08
	void*               m_value0; // 10
	void*               m_value1; // 18
};

// A doubly linked list laid out as the runtime's list (head sentinel, size), its nodes from the game's memory manager.
struct List_140272770
{
	ListNode_140272770* m_head;  // 00
	unsigned __int64    m_size;  // 08

	List_140272770* FUN_140272770();
};

// Constructs an empty list: a head sentinel linked to itself, bought from the memory manager (set up first if needed).
List_140272770* List_140272770::FUN_140272770()
{
	m_head = 0;
	m_size = 0;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ListNode_140272770* node = static_cast<ListNode_140272770*>(DAT_1438cc980.Allocate(sizeof(ListNode_140272770), 0, false));
	if (!node)
		std::_Xbad_alloc();
	node->m_next = node;
	new (&node->m_prev) ListNode_140272770*(node);
	m_head = node;
	return this;
}
}   // namespace f4m_140272770

// @f4 0x1402727e0
namespace f4m_1402727e0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// A node of a doubly linked list with a 16-byte value.
struct ListNode_140272770
{
	ListNode_140272770* m_next;  // 00
	ListNode_140272770* m_prev;  // 08
	void*               m_value0; // 10
	void*               m_value1; // 18
};

// A doubly linked list laid out as the runtime's list (head sentinel, size), its nodes from the game's memory manager.
struct List_1402727e0
{
	ListNode_140272770* m_head;  // 00
	unsigned __int64    m_size;  // 08

	List_1402727e0* FUN_1402727e0();
};

// Constructs an empty list: a head sentinel linked to itself, bought from the memory manager (set up first if needed).
List_1402727e0* List_1402727e0::FUN_1402727e0()
{
	m_head = 0;
	m_size = 0;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ListNode_140272770* node = static_cast<ListNode_140272770*>(DAT_1438cc980.Allocate(sizeof(ListNode_140272770), 0, false));
	if (!node)
		std::_Xbad_alloc();
	node->m_next = node;
	new (&node->m_prev) ListNode_140272770*(node);
	m_head = node;
	return this;
}
}   // namespace f4m_1402727e0

// @f4 0x140272860
namespace f4m_140272860 {
struct Object
{
    void* unknown000;
    void* unknown008;
};

void* FUN_1402732d0(Object* object);

Object* FUN_140272860(Object* object)
{
    object->unknown000 = nullptr;
    object->unknown008 = nullptr;
    object->unknown000 = FUN_1402732d0(object);
    return object;
}
}   // namespace f4m_140272860

// @f4 0x140272890
namespace f4m_140272890 {
void* FUN_140273340(void*);

void* FUN_140272890(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_140273340(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272890

// @f4 0x1402728c0
namespace f4m_1402728c0 {
void* FUN_1402732d0(void*);

void* FUN_1402728c0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_1402732d0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1402728c0

// @f4 0x1402728f0
namespace f4m_1402728f0 {
void* FUN_140273340(void*);

void* FUN_1402728f0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_140273340(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1402728f0

// @f4 0x140272920
namespace f4m_140272920 {
void* FUN_1402732d0(void*);

void* FUN_140272920(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_1402732d0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272920

// @f4 0x140272950
namespace f4m_140272950 {
void* FUN_140273340(void*);

void* FUN_140272950(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_140273340(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272950

// @f4 0x140272980
namespace f4m_140272980 {
void* FUN_1402732d0(void*);

void* FUN_140272980(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_1402732d0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272980

// @f4 0x1402729b0
namespace f4m_1402729b0 {
void* FUN_140273340(void*);

void* FUN_1402729b0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_140273340(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1402729b0

// @f4 0x140272ab0
namespace f4m_140272ab0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char DAT_1438cc980[];   // MemoryManager allocation buffer for the node allocator
extern unsigned DAT_1438cce00;          // the buffer's initialization fence

void FUN_141b0f450(void* cbuffer, unsigned* initFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate        // src: PDB 1.10.155

// One list node holding a pair of doubles.  // src: PDB 1.10.155
struct ListNode
{
    ListNode* next;
    ListNode* prev;
    double first;
    double second;
};

// The list object: head node plus element count.  // src: PDB 1.10.155
struct DoubleList
{
    ListNode* head;
    unsigned __int64 size;
};

// Builds an empty list: allocates the head node from the memory manager and
// points its links at itself.  // src: PDB 1.10.155
DoubleList* FUN_140272ab0(DoubleList* self)
{
    self->head = nullptr;
    self->size = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode), 0, false);
    if (node == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    node->next = node;
    ListNode** link = &node->prev;
    if (link != nullptr)
        *link = node;
    self->head = node;
    return self;
}
}   // namespace f4m_140272ab0

// @f4 0x140272b20
namespace f4m_140272b20 {
void* FUN_1402732d0(void*);

void* FUN_140272b20(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_1402732d0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272b20

// @f4 0x140272b50
namespace f4m_140272b50 {
void* FUN_140273340(void*);

void* FUN_140272b50(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_140273340(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272b50

// @f4 0x140272ba0
namespace f4m_140272ba0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140272ba0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272ba0

// @f4 0x140272be0
namespace f4m_140272be0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140272be0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272be0

// @f4 0x140272c20
namespace f4m_140272c20 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter FUN_140273b50(ListNode* firstNode, ListNode* lastNode);
};

void* FUN_140272c20(ListHead* head)
{
    ListNode* node = head->first;
    head->FUN_140273b50(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0f2e0(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_140272c20

// @f4 0x140272c80
namespace f4m_140272c80 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter FUN_140273fc0(ListNode* firstNode, ListNode* lastNode);
};

void* FUN_140272c80(ListHead* head)
{
    ListNode* node = head->first;
    head->FUN_140273fc0(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0f2e0(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_140272c80

// @f4 0x140272ce0
namespace f4m_140272ce0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140272ce0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272ce0

// @f4 0x140272d20
namespace f4m_140272d20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140272d20(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272d20

// @f4 0x140272d60
namespace f4m_140272d60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140272d60(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272d60

// @f4 0x140272da0
namespace f4m_140272da0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140272da0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272da0

// @f4 0x140272de0
namespace f4m_140272de0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140272de0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272de0

// @f4 0x140272e20
namespace f4m_140272e20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140272e20(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272e20

// @f4 0x140272e60
namespace f4m_140272e60 {
struct MemoryManager;
struct ListNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseListNode(ListNode* node)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
}

struct LinkedList
{
    ListNode* sentinel;
    size_t count;

    void FUN_140273a30();
    void FUN_140272e60();
};

void LinkedList::FUN_140272e60()
{
    FUN_140273a30();
    ReleaseListNode(sentinel);
}
}   // namespace f4m_140272e60

// @f4 0x140272eb0
namespace f4m_140272eb0 {
extern "C" void FUN_140273b50(void* self, void* value, void* field, void* node);
extern "C" void FUN_141b0f450(void* manager, void* state);
extern "C" void FUN_141b0f2e0(void* manager, void* object, bool unk);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The node held by the owner.  src: reasoned name
struct Node
{
    void* m_pField00;  // 0x00
};

// The owner being destroyed.  src: reasoned name
struct Owner
{
    Node* m_pField00;  // 0x00
};

// src: reasoned name — finishes the operation and frees the node.
void FUN_140272eb0(Owner* self)
{
    Node* node = self->m_pField00;
    {
        void* value;
        FUN_140273b50(self, &value, node->m_pField00, node);
    }

    Node* object = self->m_pField00;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, object, false);
}
}   // namespace f4m_140272eb0

// @f4 0x140272f10
namespace f4m_140272f10 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter FUN_140273fc0(ListNode* firstNode, ListNode* lastNode);
};

void* FUN_140272f10(ListHead* head)
{
    ListNode* node = head->first;
    head->FUN_140273fc0(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0f2e0(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_140272f10

// @f4 0x140272f70
namespace f4m_140272f70 {
struct Self {
    void* p0;
    void* p8;
    void* p10;
};

struct Cache;

extern void* DAT_142c176f8;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);

// Releases the held entry through the cache, then clears the slot.
void FUN_140272f70(Self* self)
{
    if (self->p0) {
        ((void (*)(Self*))DAT_142c176f8)(self);
        void* entry = self->p0;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, 0);
        self->p0 = 0;
        self->p8 = 0;
        self->p10 = 0;
    }
}
}   // namespace f4m_140272f70
