// src/f4staging/f4blk_140270000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include <stdint.h>

// @f4 0x140273340
namespace f4m_140273340 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(uint64_t*,int*);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node_140273340 {
    void* unk00;                
    void* unk08;                
    void* unk10;                
    uint8_t unk18;
    uint8_t unk18_hi;             
};

static inline void linkSelf_140273340(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

Node_140273340* FUN_140273340()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, (int*)&DAT_1438cce00);

    Node_140273340* node = static_cast<Node_140273340*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, 0));
    if (!node)
        std::_Xbad_alloc();

    linkSelf_140273340(&node->unk00, node);
    linkSelf_140273340(&node->unk08, node);
    linkSelf_140273340(&node->unk10, node);
    node->unk18 = 0x1; node->unk18_hi = 0x1;
    return node;
}
}   // namespace f4m_140273340

// @f4 0x1402733d0
namespace f4m_1402733d0 {
struct OrderedTree;

struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool isSentinel;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

inline void FreeTreeNode(TreeNode* node)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, node, false);
}

void FUN_1402733d0(OrderedTree* tree, TreeNode* root)
{
    for (TreeNode* node = root; !node->isSentinel; root = node)
    {
        FUN_1402733d0(tree, node->right);
        node = node->left;
        FreeTreeNode(root);
    }
}
}   // namespace f4m_1402733d0

// @f4 0x140273450
namespace f4m_140273450 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct TreeNode_140273450
{
    TreeNode_140273450* left;     // 0x00
    TreeNode_140273450* parent;   // 0x08
    TreeNode_140273450* right;    // 0x10
    char color;                   // 0x18
    char isNil;                   // 0x19
};

struct Tree_140273450
{
    void FUN_140273450(TreeNode_140273450* root);
};

// Frees the subtree rooted at root (right subtrees recursively, then walking left).
void Tree_140273450::FUN_140273450(TreeNode_140273450* root)
{
    for (TreeNode_140273450* node = root; !node->isNil; root = node)
    {
        FUN_140273450(node->right);
        node = node->left;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, root, false);
    }
}
}   // namespace f4m_140273450

// @f4 0x1402734d0
namespace f4m_1402734d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402734d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402734d0

// @f4 0x140273510
namespace f4m_140273510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140273510(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140273510

// @f4 0x140273550
namespace f4m_140273550 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140273550(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140273550

// @f4 0x140273610
namespace f4m_140273610 {
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
    __declspec(dllimport, noreturn) void _Xbad_alloc(void);
    template <class T> class allocator;
    template <class T, class A> class vector;
}

class MemoryManager {
    friend class std::vector<char const*, std::allocator<char const*> >;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
public:
    void* Allocate(unsigned __int64 bytes, unsigned int align, bool clear);
    void Deallocate(void* block, bool aligned);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace std {
    template <class T, class A> class vector : public _Container_base0 {
    protected:
        void _Reallocate(unsigned __int64 count);
    public:
        char* first_;
        char* last_;
        char* end_;
    };
}

// src: PC_PDB_2019 0x140273610
void std::vector<char const*, std::allocator<char const*> >::_Reallocate(unsigned __int64 count)
{
    MemoryManager* manager = reinterpret_cast<MemoryManager*>(DAT_1438cc980);

    char const** fresh = nullptr;
    if (count != 0) {
        if (count <= 0x1fffffffffffffffull) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            fresh = static_cast<char const**>(manager->Allocate(count * 8, 0, false));
        }
        if (!fresh)
            std::_Xbad_alloc();
    }

    size_t oldBytes = (size_t)(last_ - first_);
    memmove(fresh, first_, oldBytes & ~(size_t)7);

    char* oldFirst = first_;
    ptrdiff_t oldCount = (last_ - first_) >> 3;
    if (oldFirst) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        manager->Deallocate(oldFirst, false);
    }

    _Orphan_all();
    end_ = reinterpret_cast<char*>(fresh + count);
    first_ = reinterpret_cast<char*>(fresh);
    last_ = reinterpret_cast<char*>(fresh + oldCount);
}
}   // namespace f4m_140273610

// @f4 0x140273720
namespace f4m_140273720 {
// The engine's vector of eight-byte elements: first, last and end.
// src: reasoned STL vector layout
struct OctetVector {
    void** first;   // +0x00
    void** last;    // +0x08
    void** end;     // +0x10

    size_t unusedCapacity() const { return (size_t)(end - last); }
    size_t size() const { return (size_t)(last - first); }
    size_t capacity() const { return (size_t)(end - first); }
    size_t maxSize() const { return 0x1fffffffffffffff; }

    // Grows by half or at least to the requested count.
    size_t growTo(size_t count) const
    {
        size_t grown = capacity();
        grown = maxSize() - grown / 2 < grown ? 0 : grown + grown / 2;
        if (grown < count)
            grown = count;
        return grown;
    }
};

void FUN_140273610(OctetVector* self, size_t capacity);

namespace std {
__declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char*);
}

// The STL's length-error text, addressed by its placeholder.  src: STRING
extern "C" char DAT_142c67f50[];

// Makes room for the given number of extra elements, reallocating when the
// vector has to grow.  src: reasoned STL member
void FUN_140273720(OctetVector* self, size_t count)
{
    if (self->unusedCapacity() < count) {
        if (self->maxSize() - self->size() < count)
            std::_Xlength_error(DAT_142c67f50);

        return FUN_140273610(self, self->growTo(self->size() + count));
    }
}
}   // namespace f4m_140273720

// @f4 0x1402737b0
namespace f4m_1402737b0 {
struct TreeContainer;
struct TreeNode;

// A node position in the tree.  src: reasoned name
struct TreeIterator
{
    TreeNode* m_pNode;  // 0x00
};

// Erases the node range [first, last) and stores the following position in
// result.  src: reasoned name
extern "C" TreeIterator* FUN_140273b50(TreeContainer* self, TreeIterator* result,
                                       TreeNode* first, TreeNode* last);

// One red-black tree node.  src: reasoned name
struct TreeNode
{
    TreeNode* m_pLeft;         // 0x00
    uint8_t m_auRemainder[0x19];
};

// The tree, whose header node anchors the node chain.  src: reasoned name
struct TreeContainer
{
    TreeNode* m_pHead;  // 0x00
};

// src: reasoned name — erases every node in the tree.
void FUN_1402737b0(TreeContainer* self)
{
    TreeIterator next;
    TreeNode* head = self->m_pHead;
    FUN_140273b50(self, &next, head->m_pLeft, head);
}
}   // namespace f4m_1402737b0

// @f4 0x1402737d0
namespace f4m_1402737d0 {
// Stand-in for the intrusive node type shared with FUN_140273fc0.
struct ListNode {
    ListNode* link;   // +0x00
};

// Stand-in for the owner object; its first member is the list head.
struct ListOwner {
    ListNode* head;   // +0x00
};

void FUN_140273fc0(ListOwner* owner, ListNode** result, ListNode* node, ListNode* head);

void FUN_1402737d0(ListOwner* owner) {
    ListNode* head = owner->head;
    ListNode* node = head->link;
    ListNode* result;
    FUN_140273fc0(owner, &result, node, head);
}
}   // namespace f4m_1402737d0

// @f4 0x140273800
namespace f4m_140273800 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140273800(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140273800

// @f4 0x140273890
namespace f4m_140273890 {
// src: the executable passes "vector<T> too long" to the Visual C++ runtime.
void ReportVectorLengthError()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_140273890

// @f4 0x1402738b0
namespace f4m_1402738b0 {
// FUN_1402738b0: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1402738b0 {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1402738b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1402738b0 {
    Item_1402738b0* FUN_1402738b0(size_t a_count);
};

Item_1402738b0* Allocator_1402738b0::FUN_1402738b0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1402738b0) < a_count ||
               (block = HeapAllocate_1402738b0(a_count * sizeof(Item_1402738b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1402738b0*>(block);
}
}   // namespace f4m_1402738b0

// @f4 0x140273920
namespace f4m_140273920 {
// FUN_140273920: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140273920 {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140273920(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140273920 {
    Item_140273920* FUN_140273920(size_t a_count);
};

Item_140273920* Allocator_140273920::FUN_140273920(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140273920) < a_count ||
               (block = HeapAllocate_140273920(a_count * sizeof(Item_140273920))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140273920*>(block);
}
}   // namespace f4m_140273920

// @f4 0x1402739b0
namespace f4m_1402739b0 {
extern "C" void FUN_1402733d0(void* self, void* node);

struct List_1402739b0 {
    void* head;
    uint64_t count;
};

extern "C" void FUN_1402739b0(List_1402739b0* self)
{
    void* node = self->head;
    FUN_1402733d0(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace f4m_1402739b0

// @f4 0x1402739f0
namespace f4m_1402739f0 {
extern "C" void FUN_140273450(void* self, void* node);

struct List_1402739b0 {
    void* head;
    uint64_t count;
};

extern "C" void FUN_1402739f0(List_1402739b0* self)
{
    void* node = self->head;
    FUN_140273450(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace f4m_1402739f0

// @f4 0x140273a30
namespace f4m_140273a30 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_140273a30(int64_t *argument1)

{
  int64_t *destination1;
  int64_t *value2;
  
  destination1 = (int64_t *)*argument1;
  value2 = (int64_t *)*destination1;
  *destination1 = (int64_t)destination1;
  *(int64_t *)(*argument1 + 8) = *argument1;
  argument1[1] = 0;
  if (value2 != (int64_t *)*argument1) {
    do {
      destination1 = (int64_t *)*value2;
      if (DAT_1438cce00 != 2) {
        FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
      }
      FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
      value2 = destination1;
    } while (destination1 != (int64_t *)*argument1);
  }
  return;
}
}   // namespace f4m_140273a30

// @f4 0x140273ac0
namespace f4m_140273ac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140273ac0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140273ac0

// @f4 0x140273b00
namespace f4m_140273b00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140273b00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140273b00

// @f4 0x140273b50
namespace f4m_140273b50 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void FUN_1402733d0(TreeNode* node);
    TreeIterator FUN_140273c50(TreeIterator position);
    TreeIterator FUN_140273b50(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::FUN_140273b50(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        FUN_1402733d0(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        FUN_140273c50(first++);
    return first;
}
}   // namespace f4m_140273b50

// @f4 0x140273c50
namespace f4m_140273c50 {
namespace std {__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char*);}
extern const char DAT_142c67fd8[];
extern int DAT_1438cce00;
struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};
extern Allocator DAT_1438cc980;
struct EraseNode{EraseNode* _Left;EraseNode* _Parent;EraseNode* _Right;char _Color;char _Isnil;};
template<class T> void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
struct EraseTree{
 typedef EraseNode* _Nodeptr;
 EraseNode* _Myhead;size_t _Mysize;
 enum {_Red,_Black};
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }

 struct const_iterator {
  _Nodeptr _Ptr;
  const_iterator():_Ptr(0){} const_iterator(_Nodeptr p,const EraseTree*):_Ptr(p){}
  _Nodeptr _Mynode()const{return _Ptr;}
  void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{_Nodeptr p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}
 };
 struct iterator:const_iterator{iterator(_Nodeptr p,const EraseTree* t):const_iterator(p,t){}};
 iterator _Make_iter(const_iterator p)const{return iterator(p._Ptr,this);}
 void FUN_14025d170(_Nodeptr);void FUN_14025d3e0(_Nodeptr);
 iterator FUN_140273c50(const_iterator);
};
EraseTree::iterator EraseTree::FUN_140273c50(const_iterator _Where)

{  // erase element at _Where

    if (_Isnil(_Where._Mynode()))
        std::_Xout_of_range(DAT_142c67fd8);
    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase
    _Where.Increment();                       // save successor iterator for return

    _Nodeptr _Fixnode;        // the node to recolor as needed
    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)
    _Nodeptr _Pnode = _Erasednode;

    if (_Isnil(_Left(_Pnode)))
        _Fixnode = _Right(_Pnode);  // must stitch up right subtree
    else if (_Isnil(_Right(_Pnode)))
        _Fixnode = _Left(_Pnode);  // must stitch up left subtree
    else
    {                               // two subtrees, must lift successor node to replace erased
        _Pnode = _Where._Mynode();  // _Pnode is successor node
        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree
    }

    if (_Pnode == _Erasednode)
    {  // at most one subtree, relink it
        _Fixnodeparent = _Parent(_Erasednode);
        if (!_Isnil(_Fixnode))
            _Parent(_Fixnode) = _Fixnodeparent;  // link up

        if (_Root() == _Erasednode)
            _Root() = _Fixnode;  // link down from root
        else if (_Left(_Fixnodeparent) == _Erasednode)
            _Left(_Fixnodeparent) = _Fixnode;  // link down to left
        else
            _Right(_Fixnodeparent) = _Fixnode;  // link down to right

        if (_Lmost() == _Erasednode)
            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node
                                        : _Min(_Fixnode);  // smallest in relinked subtree

        if (_Rmost() == _Erasednode)
            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node
                                        : _Max(_Fixnode);  // largest in relinked subtree
    }
    else
    {                                          // erased has two subtrees, _Pnode is successor to erased
        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up
        _Left(_Pnode) = _Left(_Erasednode);    // link successor down

        if (_Pnode == _Right(_Erasednode))
            _Fixnodeparent = _Pnode;  // successor is next to erased
        else
        {                                      // successor further down, link in place of erased
            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's
            if (!_Isnil(_Fixnode))
                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up
            _Left(_Fixnodeparent) = _Fixnode;        // link fix down
            _Right(_Pnode) = _Right(_Erasednode);    // link successor down
            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up
        }

        if (_Root() == _Erasednode)
            _Root() = _Pnode;  // link down from root
        else if (_Left(_Parent(_Erasednode)) == _Erasednode)
            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left
        else
            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right

        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up
        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it
    }

    if (_Color(_Erasednode) == _Black)
    {  // erasing black link, must recolor/rebalance tree
        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))
            if (_Fixnode == _Left(_Fixnodeparent))
            {  // fixup left subtree
                _Pnode = _Right(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from right subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    FUN_14025d170(_Fixnodeparent);
                    _Pnode = _Right(_Fixnodeparent);
                }

                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)
                {  // redden right subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange right subtree
                    if (_Color(_Right(_Pnode)) == _Black)
                    {  // rotate red up from left sub-subtree
                        _Color(_Left(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        FUN_14025d3e0(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    FUN_14025d170(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }
            else
            {  // fixup right subtree
                _Pnode = _Left(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from left subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    FUN_14025d3e0(_Fixnodeparent);
                    _Pnode = _Left(_Fixnodeparent);
                }
                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)
                {  // redden left subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange left subtree
                    if (_Color(_Left(_Pnode)) == _Black)
                    {  // rotate red up from right sub-subtree
                        _Color(_Right(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        FUN_14025d170(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    FUN_14025d3e0(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black
    }

    if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    DAT_1438cc980.FUN_141b0f2e0(_Erasednode,false);

    if (0 < _Mysize)
        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator
}
}   // namespace f4m_140273c50

// @f4 0x140273fc0
namespace f4m_140273fc0 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void FUN_140273450(TreeNode* node);
    TreeIterator FUN_1402740c0(TreeIterator position);
    TreeIterator FUN_140273fc0(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::FUN_140273fc0(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        FUN_140273450(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        FUN_1402740c0(first++);
    return first;
}
}   // namespace f4m_140273fc0
