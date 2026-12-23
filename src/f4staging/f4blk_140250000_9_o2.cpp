// src/f4staging/f4blk_140250000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <windows.h>

// @f4 0x1402592c0
namespace f4m_1402592c0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// A red-black tree node of a std::map-style container keyed by a 64-bit unsigned value (the Visual C++ 2012 _Tree
// node layout: left, parent, right, colour, nil flag, then the value).
struct TreeValue_1402592c0
{
	unsigned long long m_key;
};

struct TreeNode_1402592c0
{
	TreeNode_1402592c0* m_left;    // 00
	TreeNode_1402592c0* m_parent;  // 08
	TreeNode_1402592c0* m_right;   // 10
	char                m_color;   // 18
	char                m_isNil;   // 19
	TreeValue_1402592c0 m_value;   // 20
};

struct TreeIterator_1402592c0
{
	TreeNode_1402592c0* m_node;

	TreeIterator_1402592c0(TreeNode_1402592c0* a_node) : m_node(a_node) {}

	void Decrement()
	{
		if (m_node->m_isNil)
			m_node = m_node->m_right;
		else if (!m_node->m_left->m_isNil)
		{
			TreeNode_1402592c0* node = m_node->m_left;
			while (!node->m_right->m_isNil)
				node = node->m_right;
			m_node = node;
		}
		else
		{
			TreeNode_1402592c0* parent;
			while (!(parent = m_node->m_parent)->m_isNil && m_node == parent->m_left)
				m_node = parent;
			if (!m_node->m_isNil)
				m_node = parent;
		}
	}
};

struct TreeInsertResult_1402592c0
{
	TreeIterator_1402592c0 m_where;
	bool                   m_inserted;

	TreeInsertResult_1402592c0(const TreeIterator_1402592c0& a_where, bool a_inserted) :
		m_where(a_where), m_inserted(a_inserted) {}
};

// The tree itself: the head (sentinel) node, then the element count.
struct Tree_1402592c0
{
	TreeNode_1402592c0* m_head;  // 00
	unsigned long long  m_size;  // 08

	TreeIterator_1402592c0 FUN_140258880(bool a_addLeft, TreeNode_1402592c0* a_where, TreeValue_1402592c0& a_value,
		TreeNode_1402592c0* a_node);

	void FreeNode(TreeNode_1402592c0* a_node)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(a_node, false);
	}

	TreeInsertResult_1402592c0 FUN_1402592c0(bool a_leftish, TreeValue_1402592c0& a_value, TreeNode_1402592c0* a_node);
};

// Inserts a node unless its key is already present (std::_Tree::_Insert_nohint of a unique-key tree); a duplicate's
// node is freed through the memory manager.
TreeInsertResult_1402592c0 Tree_1402592c0::FUN_1402592c0(bool a_leftish, TreeValue_1402592c0& a_value,
	TreeNode_1402592c0* a_node)
{
	TreeNode_1402592c0* tryNode = m_head->m_parent;
	TreeNode_1402592c0* whereNode = m_head;
	bool addLeft = true;

	while (!tryNode->m_isNil)
	{
		whereNode = tryNode;
		if (a_leftish)
			addLeft = !(tryNode->m_value.m_key < a_value.m_key);
		else
			addLeft = a_value.m_key < tryNode->m_value.m_key;
		tryNode = addLeft ? tryNode->m_left : tryNode->m_right;
	}

	TreeIterator_1402592c0 where(whereNode);
	if (!addLeft)
		;
	else if (where.m_node == m_head->m_left)
		return TreeInsertResult_1402592c0(FUN_140258880(true, whereNode, a_value, a_node), true);
	else
		where.Decrement();

	if (where.m_node->m_value.m_key < a_value.m_key)
		return TreeInsertResult_1402592c0(FUN_140258880(addLeft, whereNode, a_value, a_node), true);

	FreeNode(a_node);
	return TreeInsertResult_1402592c0(where, false);
}
}   // namespace f4m_1402592c0

// @f4 0x140259430
namespace f4m_140259430 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// A red-black tree node of a std::map-style container keyed by a 64-bit unsigned value (the Visual C++ 2012 _Tree
// node layout: left, parent, right, colour, nil flag, then the value).
struct TreeValue_140259430
{
	unsigned long long m_key;
};

struct TreeNode_140259430
{
	TreeNode_140259430* m_left;    // 00
	TreeNode_140259430* m_parent;  // 08
	TreeNode_140259430* m_right;   // 10
	char                m_color;   // 18
	char                m_isNil;   // 19
	TreeValue_140259430 m_value;   // 20
};

struct TreeIterator_140259430
{
	TreeNode_140259430* m_node;

	TreeIterator_140259430(TreeNode_140259430* a_node) : m_node(a_node) {}

	void Decrement()
	{
		if (m_node->m_isNil)
			m_node = m_node->m_right;
		else if (!m_node->m_left->m_isNil)
		{
			TreeNode_140259430* node = m_node->m_left;
			while (!node->m_right->m_isNil)
				node = node->m_right;
			m_node = node;
		}
		else
		{
			TreeNode_140259430* parent;
			while (!(parent = m_node->m_parent)->m_isNil && m_node == parent->m_left)
				m_node = parent;
			if (!m_node->m_isNil)
				m_node = parent;
		}
	}
};

struct TreeInsertResult_140259430
{
	TreeIterator_140259430 m_where;
	bool                   m_inserted;

	TreeInsertResult_140259430(const TreeIterator_140259430& a_where, bool a_inserted) :
		m_where(a_where), m_inserted(a_inserted) {}
};

// The tree itself: the head (sentinel) node, then the element count.
struct Tree_140259430
{
	TreeNode_140259430* m_head;  // 00
	unsigned long long  m_size;  // 08

	TreeIterator_140259430 FUN_140258b50(bool a_addLeft, TreeNode_140259430* a_where, TreeValue_140259430& a_value,
		TreeNode_140259430* a_node);

	void FreeNode(TreeNode_140259430* a_node)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(a_node, false);
	}

	TreeInsertResult_140259430 FUN_140259430(bool a_leftish, TreeValue_140259430& a_value, TreeNode_140259430* a_node);
};

// Inserts a node unless its key is already present (std::_Tree::_Insert_nohint of a unique-key tree); a duplicate's
// node is freed through the memory manager.
TreeInsertResult_140259430 Tree_140259430::FUN_140259430(bool a_leftish, TreeValue_140259430& a_value,
	TreeNode_140259430* a_node)
{
	TreeNode_140259430* tryNode = m_head->m_parent;
	TreeNode_140259430* whereNode = m_head;
	bool addLeft = true;

	while (!tryNode->m_isNil)
	{
		whereNode = tryNode;
		if (a_leftish)
			addLeft = !(tryNode->m_value.m_key < a_value.m_key);
		else
			addLeft = a_value.m_key < tryNode->m_value.m_key;
		tryNode = addLeft ? tryNode->m_left : tryNode->m_right;
	}

	TreeIterator_140259430 where(whereNode);
	if (!addLeft)
		;
	else if (where.m_node == m_head->m_left)
		return TreeInsertResult_140259430(FUN_140258b50(true, whereNode, a_value, a_node), true);
	else
		where.Decrement();

	if (where.m_node->m_value.m_key < a_value.m_key)
		return TreeInsertResult_140259430(FUN_140258b50(addLeft, whereNode, a_value, a_node), true);

	FreeNode(a_node);
	return TreeInsertResult_140259430(where, false);
}
}   // namespace f4m_140259430

// @f4 0x140259800
namespace f4m_140259800 {
// Does nothing (an empty override or callback).
void FUN_140259800()
{
}
}   // namespace f4m_140259800

// @f4 0x140259810
namespace f4m_140259810 {
// Does nothing (an empty override or callback).
void FUN_140259810()
{
}
}   // namespace f4m_140259810

// @f4 0x140259820
namespace f4m_140259820 {
// Does nothing (an empty override or callback).
void FUN_140259820()
{
}
}   // namespace f4m_140259820

// @f4 0x140259830
namespace f4m_140259830 {
// Does nothing (an empty override or callback).
void FUN_140259830()
{
}
}   // namespace f4m_140259830

// @f4 0x140259840
namespace f4m_140259840 {
// Does nothing (an empty override or callback).
void FUN_140259840()
{
}
}   // namespace f4m_140259840

// @f4 0x140259850
namespace f4m_140259850 {
// Does nothing (an empty override or callback).
void FUN_140259850()
{
}
}   // namespace f4m_140259850

// @f4 0x140259860
namespace f4m_140259860 {
// Does nothing (an empty override or callback).
void FUN_140259860()
{
}
}   // namespace f4m_140259860

// @f4 0x140259870
namespace f4m_140259870 {
// Does nothing (an empty override or callback).
void FUN_140259870()
{
}
}   // namespace f4m_140259870

// @f4 0x140259880
namespace f4m_140259880 {
// Does nothing (an empty override or callback).
void FUN_140259880()
{
}
}   // namespace f4m_140259880

// @f4 0x140259890
namespace f4m_140259890 {
void FUN_140259890()
{
}
}   // namespace f4m_140259890

// @f4 0x1402598a0
namespace f4m_1402598a0 {
// Does nothing (an empty override or callback).
void FUN_1402598a0()
{
}
}   // namespace f4m_1402598a0

// @f4 0x1402598b0
namespace f4m_1402598b0 {
// Does nothing (an empty override or callback).
void FUN_1402598b0()
{
}
}   // namespace f4m_1402598b0

// @f4 0x1402598c0
namespace f4m_1402598c0 {
// Does nothing (an empty override or callback).
void FUN_1402598c0()
{
}
}   // namespace f4m_1402598c0

// @f4 0x1402598d0
namespace f4m_1402598d0 {
// Does nothing (an empty override or callback).
void FUN_1402598d0()
{
}
}   // namespace f4m_1402598d0

// @f4 0x1402598e0
namespace f4m_1402598e0 {
// Does nothing (an empty override or callback).
void FUN_1402598e0()
{
}
}   // namespace f4m_1402598e0

// @f4 0x1402598f0
namespace f4m_1402598f0 {
// Does nothing (an empty override or callback).
void FUN_1402598f0()
{
}
}   // namespace f4m_1402598f0

// @f4 0x140259900
namespace f4m_140259900 {
// Does nothing (an empty override or callback).
void FUN_140259900()
{
}
}   // namespace f4m_140259900

// @f4 0x140259910
namespace f4m_140259910 {
// Does nothing (an empty override or callback).
void FUN_140259910()
{
}
}   // namespace f4m_140259910

// @f4 0x140259920
namespace f4m_140259920 {
// Does nothing (an empty override or callback).
void FUN_140259920()
{
}
}   // namespace f4m_140259920

// @f4 0x140259930
namespace f4m_140259930 {
// Returns the object itself.
void* FUN_140259930(void* self) { return self; }
}   // namespace f4m_140259930

// @f4 0x140259940
namespace f4m_140259940 {
// Returns the object itself.
void* FUN_140259940(void* self) { return self; }
}   // namespace f4m_140259940

// @f4 0x140259950
namespace f4m_140259950 {
// Returns the object itself.
void* FUN_140259950(void* self) { return self; }
}   // namespace f4m_140259950

// @f4 0x140259960
namespace f4m_140259960 {
// Returns the object itself.
void* FUN_140259960(void* self) { return self; }
}   // namespace f4m_140259960

// @f4 0x140259970
namespace f4m_140259970 {
void *FUN_140259970(void *self)
{
    return self;
}
}   // namespace f4m_140259970

// @f4 0x140259980
namespace f4m_140259980 {
void *FUN_140259980(void *self)
{
    return self;
}
}   // namespace f4m_140259980

// @f4 0x140259990
namespace f4m_140259990 {
void *FUN_140259990(void *self)
{
    return self;
}
}   // namespace f4m_140259990

// @f4 0x1402599a0
namespace f4m_1402599a0 {
// Returns the object itself.
void* FUN_1402599a0(void* self) { return self; }
}   // namespace f4m_1402599a0

// @f4 0x1402599b0
namespace f4m_1402599b0 {
// Returns the object itself.
void* FUN_1402599b0(void* self) { return self; }
}   // namespace f4m_1402599b0

// @f4 0x1402599c0
namespace f4m_1402599c0 {
// Returns the object itself.
void* FUN_1402599c0(void* self) { return self; }
}   // namespace f4m_1402599c0

// @f4 0x1402599d0
namespace f4m_1402599d0 {
// Returns the object itself.
void* FUN_1402599d0(void* self) { return self; }
}   // namespace f4m_1402599d0

// @f4 0x1402599e0
namespace f4m_1402599e0 {
// Returns the object itself.
void* FUN_1402599e0(void* self) { return self; }
}   // namespace f4m_1402599e0

// @f4 0x1402599f0
namespace f4m_1402599f0 {
// Returns the object itself.
void* FUN_1402599f0(void* self) { return self; }
}   // namespace f4m_1402599f0

// @f4 0x140259a00
namespace f4m_140259a00 {
// Returns the object itself.
void* FUN_140259a00(void* self) { return self; }
}   // namespace f4m_140259a00

// @f4 0x140259a10
namespace f4m_140259a10 {
// Returns the object itself.
void* FUN_140259a10(void* self) { return self; }
}   // namespace f4m_140259a10

// @f4 0x140259a20
namespace f4m_140259a20 {
// Returns the object itself.
void* FUN_140259a20(void* self) { return self; }
}   // namespace f4m_140259a20

// @f4 0x140259a30
namespace f4m_140259a30 {
// Returns the object itself.
void* FUN_140259a30(void* self) { return self; }
}   // namespace f4m_140259a30

// @f4 0x140259a40
namespace f4m_140259a40 {
// Returns the object itself.
void* FUN_140259a40(void* self) { return self; }
}   // namespace f4m_140259a40

// @f4 0x140259a50
namespace f4m_140259a50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* FUN_140259a50(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_140259a50

// @f4 0x140259aa0
namespace f4m_140259aa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

struct ThreadScratchAllocator;
extern void FUN_141507190(ThreadScratchAllocator* allocator, void* memory, int alignedBytes);

struct ThreadScratchAllocator
{
    void* owner;
    void* backingAllocator;
    int smallAllocationLimit;
    unsigned int flags;
    char* top;
    void* storage;
    char* base;

    void Release(void* memory, int bytes)
    {
        int alignedBytes = (bytes + 15) & ~15;
        if (bytes <= smallAllocationLimit &&
            static_cast<char*>(memory) + alignedBytes == top &&
            base != memory) {
            top = static_cast<char*>(memory);
            return;
        }
        FUN_141507190(this, memory, alignedBytes);
    }
};

// src: reasoned name; returns the latest rounded wide-character allocation to thread scratch storage.
void ReleaseWideCharacterScratch(void* memory, int characterCount)
{
    int bytes = (characterCount * 2 + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(
        TlsGetValue(DAT_145b02960));
    allocator->Release(memory, bytes);
}
}   // namespace f4m_140259aa0

// @f4 0x140259b80
namespace f4m_140259b80 {
// The 0x18-byte value copied into a fresh node.  src: reasoned name
typedef struct
{
    void* p0;       // 0x00
    uint32_t v8;    // 0x08
    void* p10;      // 0x10
} NodeBlock;

// A source entry handed to the insert helper.  src: reasoned name
typedef struct
{
    void* v;        // 0x00
} SourceEntry;

typedef struct
{
    char pad0[0x18];
    uint8_t flag18;   // 0x18
    uint8_t flag19;   // 0x19
    char pad1[6];
    NodeBlock block;  // 0x20
} Node;

void* FUN_14025ce00(void* a, void* b, SourceEntry c);
void FUN_140259070(void* a, void* b, SourceEntry c, void* d, void* e);

// Creates a node, fills in its copied value and links it through the helper.
// src: reasoned name - the table it builds is not identified yet
void* LinkNode(void* a, void* b, SourceEntry c, NodeBlock* d)
{
    Node* node = (Node*)FUN_14025ce00(a, b, c);
    node->flag18 = 0;
    node->flag19 = 0;
    NodeBlock* blk = &node->block;
    if (blk != 0)
    {
        blk->p0 = d->p0;
        blk->v8 = d->v8;
        blk->p10 = d->p10;
    }
    FUN_140259070(a, b, c, blk, node);
    return b;
}
}   // namespace f4m_140259b80

// @f4 0x140259cd0
namespace f4m_140259cd0 {
extern uint8_t DAT_1436de530;
extern uint8_t DAT_1458e1380;
extern int DAT_1438cce00;

struct Node_140259cd0 {
    Node_140259cd0* prev;    
    Node_140259cd0* next;    
    double accumulated;      
    double timestamp;        
};

extern Node_140259cd0* DAT_1458e13c8;
extern uint64_t DAT_1458e13d0;
extern CRITICAL_SECTION DAT_1458e1298;

extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* heap, int* state);
double FUN_140271510();
void FUN_1402714c0();

extern "C" __declspec(dllimport) void nvtxRangePushA(const char* name);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
}

struct Scope_140259cd0 {
    const char* name;    
    double time;         
    uint8_t flag;        
};

// src: PC_PDB_2019 0x140259cd0
Scope_140259cd0* FUN_140259cd0(Scope_140259cd0* scope, const char* name)
{
    scope->name = name;
    scope->flag = DAT_1436de530;
    nvtxRangePushA(name);

    if (scope->flag == 0)
    {
        scope->time = FUN_140271510();
        if (DAT_1458e1380 == 0)
        {
            FUN_1402714c0();
            DAT_1458e1380 = 1;
        }
        if (DAT_1458e13d0 != 0)
        {
            Node_140259cd0* head = DAT_1458e13c8;
            double value = scope->time;
            Node_140259cd0* node = head->next;
            node->accumulated += value - node->timestamp;
        }

        EnterCriticalSection(&DAT_1458e1298);

        Node_140259cd0* head = DAT_1458e13c8;
        double value = scope->time;
        Node_140259cd0* oldNext = head->next;

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        Node_140259cd0* node = static_cast<Node_140259cd0*>(DAT_1438cc980.Allocate(0x20, 0, false));
        if (node == 0)
            std::_Xbad_alloc();

        Node_140259cd0** nextSlot = &node->next;
        node->prev = head;
        if (nextSlot != 0)
            *nextSlot = oldNext;

        double* valueSlot = &node->accumulated;
        if (valueSlot != 0)
        {
            valueSlot[1] = value;
            valueSlot[0] = 0.0;
        }

        if (0x7fffffffffffffeULL - DAT_1458e13d0 < 1)
            std::_Xlength_error("list<T> too long");
        ++DAT_1458e13d0;

        head->next = node;
        node->next->prev = node;

        LeaveCriticalSection(&DAT_1458e1298);
    }
    return scope;
}
}   // namespace f4m_140259cd0

// @f4 0x140259f10
namespace f4m_140259f10 {
// Returns the object it is given, unchanged.
void* FUN_140259f10(void* object)
{
    return object;
}
}   // namespace f4m_140259f10

// @f4 0x140259f20
namespace f4m_140259f20 {
// Returns the object itself.
void* FUN_140259f20(void* self) { return self; }
}   // namespace f4m_140259f20

// @f4 0x140259f30
namespace f4m_140259f30 {
uint64_t FUN_140259f30(uint64_t value)
{
    return value;
}
}   // namespace f4m_140259f30

// @f4 0x140259f40
namespace f4m_140259f40 {
// Returns the object itself.
void* FUN_140259f40(void* self) { return self; }
}   // namespace f4m_140259f40

// @f4 0x140259f50
namespace f4m_140259f50 {
// Returns the object itself.
void* FUN_140259f50(void* self) { return self; }
}   // namespace f4m_140259f50

// @f4 0x140259f60
namespace f4m_140259f60 {
// Returns the object itself.
void* FUN_140259f60(void* self) { return self; }
}   // namespace f4m_140259f60

// @f4 0x140259f70
namespace f4m_140259f70 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* FUN_140259f70(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_140259f70

// @f4 0x140259f90
namespace f4m_140259f90 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* FUN_140259f90(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_140259f90

// @f4 0x140259fb0
namespace f4m_140259fb0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_140259fb0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

// src: PC_PDB_2019 0x140259fb0 (hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>)
typedef short hknpShapeInstanceId_140259fb0;

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>, 32 bytes)
struct hkLocalArray_140259fb0 {
    hknpShapeInstanceId_140259fb0* m_data;          // src: reasoned (hkArray)
    int m_size;                                     // src: reasoned (hkArray)
    int m_capacityAndFlags;                         // src: reasoned (hkArray)
    hknpShapeInstanceId_140259fb0* m_localMemory;   // src: PC_PDB_2019 0x140259fb0
    int m_initialCapacity;                          // src: PC_PDB_2019 0x140259fb0

    hkLocalArray_140259fb0* FUN_140259fb0(int capacity);
};

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>::hkLocalArray(capacity))
hkLocalArray_140259fb0* hkLocalArray_140259fb0::FUN_140259fb0(int capacity) {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = (int)0x80000000;
    m_initialCapacity = capacity;
    hknpShapeInstanceId_140259fb0* memory = 0;
    if (capacity) {
        hkLifoAllocator_140259fb0* stack = (hkLifoAllocator_140259fb0*)TlsGetValue(DAT_145b02960);
        memory = (hknpShapeInstanceId_140259fb0*)stack->fastBlockAlloc(capacity * (int)sizeof(hknpShapeInstanceId_140259fb0));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | (int)0x80000000;
    return this;
}
}   // namespace f4m_140259fb0
