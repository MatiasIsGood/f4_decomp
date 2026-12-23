// src/f4staging/f4blk_140160000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1401660f0
namespace f4m_1401660f0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1401660f0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1401660f0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1401660f0

// @f4 0x140166190
namespace f4m_140166190 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140166560(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140166190 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140166190* FUN_140166190(int flags);
};

Cls140166190* Cls140166190::FUN_140166190(int flags)
{
    FUN_140166560(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140166190

// @f4 0x1401661f0
namespace f4m_1401661f0 {
// FUN_1401661f0: TESReactionForm, virtual function slot 0 (the deleting destructor). Clears
// the reactions, destroys the reaction list, unwinds to BaseFormComponent, then returns the
// object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct ReactionList;

void FUN_1401660f0(ReactionList* a_list) throw();

struct ReactionList
{
    ~ReactionList() throw()
    {
        FUN_1401660f0(this);
    }

    void* head;
    void* next;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
};

class TESReactionForm : public BaseFormComponent
{
public:
    virtual ~TESReactionForm() throw()
    {
        FUN_140165600();
    }

    void FUN_140165600() throw();

    TESReactionForm* FUN_1401661f0(unsigned int a_flags);

    ReactionList reactions;
};

TESReactionForm* TESReactionForm::FUN_1401661f0(unsigned int a_flags)
{
    this->TESReactionForm::~TESReactionForm();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1401661f0

// @f4 0x140166270
namespace f4m_140166270 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140166270(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140166270

// @f4 0x140166310
namespace f4m_140166310 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Singly linked list whose head node is stored inline (BSSimpleList).
struct ListNode
{
    void* item;
    ListNode* next;  // 0x08

    ListNode(void* newItem) : item(newItem), next(0) {}
};

typedef ListNode* (*NodeFactory)(void* item, void* context);

// Appends item at the end of the list; the factory, when given, makes the new node.
void FUN_140166310(ListNode* list, void* const* item, NodeFactory factory, void* context)
{
    if (*item)
    {
        ListNode* node = list;
        while (node->next)
            node = node->next;

        if (node->item)
        {
            if (factory)
            {
                node->next = factory(*item, context);
            }
            else
            {
                void* memory = GameHeapAlloc(sizeof(ListNode));
                node->next = memory ? new (memory) ListNode(*item) : 0;
            }
        }
        else
        {
            node->item = *item;
        }
    }
}
}   // namespace f4m_140166310

// @f4 0x140166430
namespace f4m_140166430 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_140166560(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_140166430(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_140166560(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_140166560(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140166430

// @f4 0x140166560
namespace f4m_140166560 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Singly linked list node; the list head is a node too.
struct ListNode
{
    typedef void (*RemoveCallback)(ListNode* node, void* context);

    void* item;      // 0x00
    ListNode* next;  // 0x08

    ~ListNode() { FUN_140166560(0, 0); }
    static void operator delete(void* memory) { GameHeapFree(memory); }

    void FUN_140166560(RemoveCallback callback, void* context);
};

// Unlinks every node after this one, handing each to the callback or freeing it (with its own tail), then clears the item.
void ListNode::FUN_140166560(RemoveCallback callback, void* context)
{
    while (next)
    {
        ListNode* following = next->next;
        next->next = 0;
        if (callback)
        {
            callback(next, context);
        }
        else
        {
            delete next;
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_140166560

// @f4 0x140166630
namespace f4m_140166630 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_140166560(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140166630(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_140166560(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_140166630

// @f4 0x140166730
namespace f4m_140166730 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140166730(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140166730

// @f4 0x140166780
namespace f4m_140166780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140166780(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140166780

// @f4 0x1401667d0
namespace f4m_1401667d0 {
extern void* DAT_142c5a3d8[];

void** FUN_1401667d0(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c5a3d8;
	return apThis;
}
}   // namespace f4m_1401667d0

// @f4 0x1401667f0
namespace f4m_1401667f0 {
struct SpellListData;

struct TESSpellList
{
    const void* dispatch;
    SpellListData* data;
};

struct MemoryManager;

extern const char DAT_142c4bf38;
extern const char DAT_142c5a3d8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140168b20(SpellListData* data);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_1401667f0(TESSpellList* list)
{
    list->dispatch = &DAT_142c5a3d8;
    SpellListData* data = list->data;
    if (data)
    {
        FUN_140168b20(data);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, data, false);
        list->data = 0;
    }
    list->dispatch = &DAT_142c4bf38;
}
}   // namespace f4m_1401667f0

// @f4 0x140166880
namespace f4m_140166880 {
// Does nothing (an empty override or callback).
void FUN_140166880()
{
}
}   // namespace f4m_140166880

// @f4 0x140166890
namespace f4m_140166890 {
extern "C" void FUN_140168b20(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140166890 {
    uint64_t unk00;
    void* ptr08;
};

extern "C" void FUN_140166890(Cls_140166890* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        FUN_140168b20(p);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
        self->ptr08 = nullptr;
    }
}
}   // namespace f4m_140166890
