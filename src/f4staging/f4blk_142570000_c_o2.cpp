// src/f4staging/f4blk_142570000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"

// @f4 0x14257c020
namespace f4m_14257c020 {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edd0 {
    Node_14148edd0* next;  // 00
};

struct List_14148edd0 {
    Node_14148edd0* head;  // 00
};

void FUN_14257c3b0(List_14148edd0* list, void** result, Node_14148edd0* first, Node_14148edd0* last);

// src: reasoned; FUN_14257c3b0 over [head->next, head) into a discarded result (like clear() via erase(begin, end)). Name unknown.
void FUN_14257c020(List_14148edd0* list)
{
    void* result;
    FUN_14257c3b0(list, &result, list->head->next, list->head);
}
}   // namespace f4m_14257c020

// @f4 0x14257c040
namespace f4m_14257c040 {
// FUN_14257c040: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14257c040 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14257c040(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14257c040 {
    Item_14257c040* FUN_14257c040(size_t a_count);
};

Item_14257c040* Allocator_14257c040::FUN_14257c040(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14257c040) < a_count ||
               (block = HeapAllocate_14257c040(a_count * sizeof(Item_14257c040))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14257c040*>(block);
}
}   // namespace f4m_14257c040

// @f4 0x14257c0b0
namespace f4m_14257c0b0 {
// FUN_14257c0b0: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14257c0b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14257c0b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14257c0b0 {
    Item_14257c0b0* FUN_14257c0b0(size_t a_count);
};

Item_14257c0b0* Allocator_14257c0b0::FUN_14257c0b0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14257c0b0) < a_count ||
               (block = HeapAllocate_14257c0b0(a_count * sizeof(Item_14257c0b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14257c0b0*>(block);
}
}   // namespace f4m_14257c0b0

// @f4 0x14257c1e0
namespace f4m_14257c1e0 {
extern "C" void FUN_14257b560(void* self, void* node);

struct List_1402739b0 {
    void* head;
    uint64_t count;
};

extern "C" void FUN_14257c1e0(List_1402739b0* self)
{
    void* node = self->head;
    FUN_14257b560(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace f4m_14257c1e0

// @f4 0x14257c2f0
namespace f4m_14257c2f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14257c2f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257c2f0

// @f4 0x14257c330
namespace f4m_14257c330 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14257c330(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14257c330

// @f4 0x14257c3b0
namespace f4m_14257c3b0 {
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

    void FUN_14257b560(TreeNode* node);
    TreeIterator FUN_14257c4b0(TreeIterator position);
    TreeIterator FUN_14257c3b0(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::FUN_14257c3b0(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        FUN_14257b560(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        FUN_14257c4b0(first++);
    return first;
}
}   // namespace f4m_14257c3b0

// @f4 0x14257c4b0
namespace f4m_14257c4b0 {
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
 void FUN_14257b7f0(_Nodeptr);void FUN_14257bcc0(_Nodeptr);
 iterator FUN_14257c4b0(const_iterator);
};
EraseTree::iterator EraseTree::FUN_14257c4b0(const_iterator _Where)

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
                    FUN_14257b7f0(_Fixnodeparent);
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
                        FUN_14257bcc0(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    FUN_14257b7f0(_Fixnodeparent);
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
                    FUN_14257bcc0(_Fixnodeparent);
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
                        FUN_14257b7f0(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    FUN_14257bcc0(_Fixnodeparent);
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
}   // namespace f4m_14257c4b0

// @f4 0x14257ca00
namespace f4m_14257ca00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14257ca00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14257ca00

// @f4 0x14257ca40
namespace f4m_14257ca40 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14257ca40(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14257ca40

// @f4 0x14257ca80
namespace f4m_14257ca80 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14257ca80(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14257ca80

// @f4 0x14257cac0
namespace f4m_14257cac0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14257cac0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14257cac0

// @f4 0x14257cb00
namespace f4m_14257cb00 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_14257cb00(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_14257cb00

// @f4 0x14257cbc0
namespace f4m_14257cbc0 {
namespace BSPlatform {

class BSBethesdaPlatform;
class BSBNetAccountManager;

void FUN_141b10d00(void* apArray);
void FUN_141b10fd0(void* apAllocator);

struct Alloc14257cbc0
{
    void* data;
    unsigned int capacity;

    Alloc14257cbc0() { FUN_141b10fd0(this); }
    ~Alloc14257cbc0();
};

struct Count14257cbc0
{
    unsigned int size;

    Count14257cbc0() { FUN_141b10d00(this); }
    ~Count14257cbc0();
};

struct Array14257cbc0
{
    Alloc14257cbc0 allocator;
    Count14257cbc0 count;
};

class BSModsManager
{
public:
    // src: PC_PDB_2019 0x14257cbc0
    BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
    Array14257cbc0 CachedCategories;
};

BSModsManager::BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager)
    : pParent(apParent)
    , pAccountManager(apAccountManager)
    , uiUploadBufferSize(0x3200000)
    , uiDownloadBufferSize(0x100000)
{
}

}
}   // namespace f4m_14257cbc0

// @f4 0x14257cc20
namespace f4m_14257cc20 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* FUN_140b5a940(void*);

void FUN_14257cc20(Object* apArg1)
{
    FUN_140b5a940(&apArg1->m20);
}
}   // namespace f4m_14257cc20

// @f4 0x14257cc30
namespace f4m_14257cc30 {
extern uint32_t DAT_1438add60;
extern uint32_t DAT_1438add78;

// Reasoned: applies the configured overrides when set.
struct FUN_14257cc30_Settings
{
    void FUN_14257cc30();

    uint8_t  unk00[0x10];
    uint64_t first;  // 0x10
    uint64_t second; // 0x18
};

void FUN_14257cc30_Settings::FUN_14257cc30()
{
    uint64_t value = DAT_1438add60;
    if (value)
        first = value;
    value = DAT_1438add78;
    if (value)
        second = value;
}
}   // namespace f4m_14257cc30

// @f4 0x14257cc60
namespace f4m_14257cc60 {
// Does nothing (an empty override or callback).
void FUN_14257cc60()
{
}
}   // namespace f4m_14257cc60

// @f4 0x14257cc70
namespace f4m_14257cc70 {
// Does nothing (an empty override or callback).
void FUN_14257cc70()
{
}
}   // namespace f4m_14257cc70

// @f4 0x14257cc80
namespace f4m_14257cc80 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool FUN_14257cc80(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_14257cc80

// @f4 0x14257cca0
namespace f4m_14257cca0 {
extern "C" bool FUN_1425b28d0(void* self, uint8_t flag);

struct FUN_14257cca0_Struct {
    uint8_t* unk00;
    void* unk08;
};

extern "C" bool FUN_14257cca0(FUN_14257cca0_Struct* self)
{
    uint8_t* p = self->unk00;
    if (p != nullptr && p[0xA] != 0) {
        void* q = self->unk08;
        if (q != nullptr && FUN_1425b28d0(q, 1)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14257cca0
