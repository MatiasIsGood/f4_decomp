// src/f4staging/f4blk_141b30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdexcept>
#include <string>
#include <functional>
#include <utility>
#include <stdlib.h>

// @f4 0x141b36080
namespace f4m_141b36080 {
// Nothing in the executable names this function, the helper it reaches, or the values that pass through
// them, so all three keep the placeholder names built from their addresses.  The helper is declared and not
// defined: this file is the routine that calls it, not the routine that does the work.
//
// Only the size of this type is evidenced.  It arrives in one register and leaves in the same kind of
// register, untouched, which is what makes it eight bytes; what those eight bytes hold is not visible here,
// and the code that runs after this one is no help either, since the helper only keeps the value and hands
// it on again.
struct Reference
{
    void *value;
};

void FUN_141b36010(void *subject, Reference reference);

// Hands one reference to the helper and keeps nothing for itself: whatever the helper produces is not looked
// at on the way out, so there is no answer to give and the call is the whole of the work.
//
// Three things come in and two go on.  The first goes to the helper exactly as it arrived; the third goes
// to it in the next slot along, which is the only thing this function does to any of them.  The second is
// not used here at all - nothing in the function reads it, so nothing here says what it is - and the pair
// that continues is the pair the helper wants, so no argument is invented to make the call look tidier.
//
// Passing the reference on as the small structure it is, rather than as a number of the same width, is what
// makes this an ordinary call with a frame of its own: the value stays in its register either way, but a
// structure handed over by value is why the call is a call rather than a jump into the helper.
void FUN_141b36080(void *subject, void *unused, Reference reference)
{
    FUN_141b36010(subject, reference);
}
}   // namespace f4m_141b36080

// @f4 0x141b360d0
namespace f4m_141b360d0 {
extern "C" void* DAT_145b67280;
extern "C" void* DAT_142c17af8;

struct String_141b360d0 {
    union {
        char inlineBuf[16];
        char* heapPtr;
    };
    uint64_t length;
    uint64_t capacity;
};

extern "C" void FUN_141b360d0(String_141b360d0* self, void* unused, String_141b360d0* r8)
{
    uint64_t* obj = reinterpret_cast<uint64_t*>(r8);
    if (obj[3] >= 8) {
        void* ptr = reinterpret_cast<void*>(obj[0]);
        void (*dealloc)(void*) = reinterpret_cast<void (*)(void*)>(DAT_145b67280);
        if (dealloc != nullptr) {
            dealloc(ptr);
        } else {
            reinterpret_cast<void (*)(void*)>(DAT_142c17af8)(ptr);
        }
    }
    obj[3] = 7;
    obj[2] = 0;
    *reinterpret_cast<uint16_t*>(obj) = 0;
}
}   // namespace f4m_141b360d0

// @f4 0x141b36110
namespace f4m_141b36110 {
struct WStr;
void FUN_141b36f70(WStr* self, const WStr* src);
struct WStr
{
    unsigned short buf[8];
    unsigned long long uiSize;
    unsigned long long uiRes;
    WStr(const WStr& r)
    {
        uiRes = 7;
        uiSize = 0;
        buf[0] = 0;
        FUN_141b36f70(this, &r);
    }
};
void FUN_141b36110(void* unused0, void* unused1, WStr* pDest, const WStr* pSrc)
{
    new (pDest) WStr(*pSrc);
}
}   // namespace f4m_141b36110

// @f4 0x141b36180
namespace f4m_141b36180 {
// src: FNV red-black insertion reference. FO4 node flags18/19, 64-byte node maximum, external allocation and one-pointer iterator recovered from target.
struct Value{void* field0;void* field8;void* field10;void* field18;};struct Node{Node* left;Node* parent;Node* right;unsigned char color,isnil;unsigned short field1a;unsigned field1c;Value value;};struct TreeIterator{Node* node;TreeIterator(Node* n,const void*):node(n){}TreeIterator(const TreeIterator& other):node(other.node){}};
struct Tree{Node* head;size_t count;size_t max_size()const{return (size_t)-1/sizeof(Node);}Node*& _Root(){return head->parent;}Node*& _Lmost(){return head->left;}Node*& _Rmost(){return head->right;}static Node*& _Left(Node* n){return n->left;}static Node*& _Right(Node* n){return n->right;}static Node*& _Parent(Node* n){return n->parent;}static unsigned char& _Color(Node* n){return n->color;}Node* FUN_141b36010(const Value&);
void RotateLeft(Node* n){Node* p=n->right;n->right=p->left;if(!p->left->isnil)p->left->parent=n;p->parent=n->parent;if(n==head->parent)head->parent=p;else if(n==n->parent->left)n->parent->left=p;else n->parent->right=p;p->left=n;n->parent=p;}
void RotateRight(Node* n){Node* p=n->left;n->left=p->right;if(!p->right->isnil)p->right->parent=n;p->parent=n->parent;if(n==head->parent)head->parent=p;else if(n==n->parent->right)n->parent->right=p;else n->parent->left=p;p->right=n;n->parent=p;}
TreeIterator FUN_141b36180(bool,Node*,const Value&);};
TreeIterator Tree::FUN_141b36180(bool addLeft, Node* parent, const Value& value)
{
    if (max_size() - 1 <= count)
        std::_Xlength_error("map/set<T> too long");
    Node* added = FUN_141b36010(value);
    ++count;added->parent=parent;
    if (parent == head)
    {
        _Root() = added;
        _Lmost() = added;
        _Rmost() = added;
    }
    else if (addLeft)
    {
        _Left(parent) = added;
        if (parent == _Lmost())
            _Lmost() = added;
    }
    else
    {
        _Right(parent) = added;
        if (parent == _Rmost())
            _Rmost() = added;
    }
    for (Node* node = added; _Color(_Parent(node)) == 0;)
    {
        if (_Parent(node) == _Left(_Parent(_Parent(node))))
        {
            parent = _Right(_Parent(_Parent(node)));
            if (_Color(parent) == 0)
            {
                _Color(_Parent(node)) = 1;
                _Color(parent) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                node = _Parent(_Parent(node));
            }
            else
            {
                if (node == _Right(_Parent(node)))
                {
                    node = _Parent(node);
                    RotateLeft(node);
                }
                _Color(_Parent(node)) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                RotateRight(_Parent(_Parent(node)));
            }
        }
        else
        {
            parent = _Left(_Parent(_Parent(node)));
            if (_Color(parent) == 0)
            {
                _Color(_Parent(node)) = 1;
                _Color(parent) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                node = _Parent(_Parent(node));
            }
            else
            {
                if (node == _Left(_Parent(node)))
                {
                    node = _Parent(node);
                    RotateRight(node);
                }
                _Color(_Parent(node)) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                RotateLeft(_Parent(_Parent(node)));
            }
        }
    }
    _Color(_Root()) = 1;
    return TreeIterator(added, this);
}
}   // namespace f4m_141b36180

// @f4 0x141b36450
namespace f4m_141b36450 {
// src: the shared symbol map (std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> >)
template <class T>
class myallocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef myallocator<U> other;
    };

    myallocator() {}
    myallocator(const myallocator&) {}
    template <class U>
    myallocator(const myallocator<U>&) {}
};

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> > MyWString;

// src: the shared symbol map (std::_Tree_buy<WString, std::allocator<WString> >)
struct WString : public MyWString
{
};

// A set of wide strings laid out as the standard library's red-black tree: a head node (left = leftmost,
// parent = root, right = rightmost; isnil set) and the element count.
// src: PC_PDB_2019 0x141b36450 (std::_Tree<std::_Tset_traits<WString, std::less<WString>, std::allocator<WString>, 0> >)
class WStringSet
{
public:
    struct Node
    {
        Node* pLeft;      // 0x00
        Node* pParent;    // 0x08
        Node* pRight;     // 0x10
        char cColor;      // 0x18
        char cIsNil;      // 0x19
        WString kValue;   // 0x20
    };

    // Marks an insert that has no prepared node (the value is copied into a new one).
    struct NoNode
    {
    };

    class iterator
    {
    public:
        iterator(Node* apNode) : pNode(apNode) {}

        bool operator==(const iterator& arRhs) const { return pNode == arRhs.pNode; }

        iterator& operator--()
        {
            if (pNode->cIsNil)
                pNode = pNode->pRight;
            else if (!pNode->pLeft->cIsNil)
            {
                Node* pMax = pNode->pLeft;
                while (!pMax->pRight->cIsNil)
                    pMax = pMax->pRight;
                pNode = pMax;
            }
            else
            {
                Node* pParent;
                while (!(pParent = pNode->pParent)->cIsNil && pNode == pParent->pLeft)
                    pNode = pParent;
                if (!pNode->cIsNil)
                    pNode = pParent;
            }
            return *this;
        }

        Node* pNode;
    };

    typedef std::pair<iterator, bool> InsertResult;

    iterator begin() const { return iterator(pHead->pLeft); }

    InsertResult InsertNoHint(bool abLeftish, const WString& arValue, NoNode aNewNode);

    // Links a new node holding the value next to the found place.
    iterator FUN_141b36180(bool abAddLeft, Node* apWhere, const WString& arValue, NoNode aNewNode);

    Node* pHead;          // 0x00
    std::size_t uiSize;   // 0x08
};

// Inserts a name unless the set already holds it (std::set<WString>::insert without a hint).
WStringSet::InsertResult WStringSet::InsertNoHint(bool abLeftish, const WString& arValue, NoNode aNewNode)
{
    try
    {
        std::less<WString> kLess;
        Node* pTry = pHead->pParent;
        Node* pWhere = pHead;
        bool bAddLeft = true;

        // Walk down to the leaf the value belongs under (leftish: before equal elements).
        while (!pTry->cIsNil)
        {
            pWhere = pTry;
            if (abLeftish)
                bAddLeft = !kLess(pTry->kValue, arValue);
            else
                bAddLeft = kLess(arValue, pTry->kValue);
            pTry = bAddLeft ? pTry->pLeft : pTry->pRight;
        }

        // A duplicate would sit just before the place found: check against the previous element.
        iterator kWhere(pWhere);
        if (bAddLeft)
        {
            if (kWhere == begin())
                return InsertResult(FUN_141b36180(true, pWhere, arValue, aNewNode), true);
            --kWhere;
        }

        if (kLess(kWhere.pNode->kValue, arValue))
            return InsertResult(FUN_141b36180(bAddLeft, pWhere, arValue, aNewNode), true);
        return InsertResult(kWhere, false);
    }
    catch (...)
    {
        // A prepared node would be freed here; without one there is nothing to undo.
        throw;
    }
}
}   // namespace f4m_141b36450

// @f4 0x141b36770
namespace f4m_141b36770 {
struct WStr
{
    wchar_t buf[8];
    unsigned long long size;
    unsigned long long cap;
    WStr(WStr&& o);
};
void FUN_141b36f70(WStr*, WStr*);
WStr::WStr(WStr&& o)
{
    cap = 7;
    size = 0;
    buf[0] = 0;
    FUN_141b36f70(this, &o);
}
struct Alloc { void FUN_141b36770(WStr* p, WStr&& v); };
void Alloc::FUN_141b36770(WStr* p, WStr&& v)
{
    ::new ((void*)p) WStr((WStr&&)v);
}
}   // namespace f4m_141b36770

// @f4 0x141b367f0
namespace f4m_141b367f0 {
struct WorkItem_141b367f0
{
    uint16_t unk00;              
    uint16_t unk02;              
    uint32_t unk04;              
    uint64_t unk08;              
    void* unk10;                 
    uint64_t unk18;

    WorkItem_141b367f0(void* context);
};

void FUN_141b36f70(WorkItem_141b367f0* item, void* context);

inline WorkItem_141b367f0::WorkItem_141b367f0(void* context)
{
    unk18 = 7;
    unk10 = 0;
    unk00 = 0;
    FUN_141b36f70(this, context);
}

void FUN_141b367f0(void* owner, WorkItem_141b367f0* item, void* context)
{
    ::new (item) WorkItem_141b367f0(context);
}
}   // namespace f4m_141b367f0

// @f4 0x141b368a0
namespace f4m_141b368a0 {
// Optional replacement for free used by the wide-string allocator.
extern void (*DAT_145b67280)(void* memory);

// Wide string storage (small-buffer layout: eight characters inline, else a heap pointer).
struct WideStringData
{
    union
    {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    size_t size;      // 0x10
    size_t capacity;  // 0x18
};

// Allocator side of the wide string.
struct WideStringAllocator
{
    void FUN_141b368a0(WideStringData* string);
};

// Frees the string's heap buffer (if any) and resets it to an empty inline string.
void WideStringAllocator::FUN_141b368a0(WideStringData* string)
{
    if (string->capacity >= 8)
    {
        if (DAT_145b67280)
            DAT_145b67280(string->pointer);
        else
            free(string->pointer);
    }
    string->capacity = 7;
    string->size = 0;
    string->buffer[0] = 0;
}
}   // namespace f4m_141b368a0

// @f4 0x141b368e0
namespace f4m_141b368e0 {
extern "C" void* DAT_145b67280;
extern "C" void* DAT_142c17af8;

struct Cls_141b368e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_141b368e0(void* a, Cls_141b368e0* self)
{
    if (self->unk18 >= 8) {
        void* p = reinterpret_cast<void*>(self->unk00);
        void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(DAT_145b67280);
        if (fn != nullptr) {
            fn(p);
        } else {
            reinterpret_cast<void (*)(void*)>(DAT_142c17af8)(p);
        }
    }
    self->unk18 = 7;
    self->unk10 = 0;
    *reinterpret_cast<uint16_t*>(self) = 0;
}
}   // namespace f4m_141b368e0

// @f4 0x141b36920
namespace f4m_141b36920 {
extern void (*DAT_145b67280)(void*);

struct WString_141b36920
{
    union
    {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    uint64_t size;        // 0x10
    uint64_t capacity;    // 0x18
};

void FUN_141b36920(void* unused, WString_141b36920* s)
{
    if (s->capacity >= 8)
    {
        void* p = s->ptr;
        if (DAT_145b67280)
            DAT_145b67280(p);
        else
            free(p);
    }
    s->capacity = 7;
    s->size = 0;
    s->buf[0] = 0;
}
}   // namespace f4m_141b36920

// @f4 0x141b369d0
namespace f4m_141b369d0 {
void* FUN_141b36fe0(void*);

void* FUN_141b369d0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_141b36fe0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b369d0

// @f4 0x141b36a00
namespace f4m_141b36a00 {
void* FUN_141b36fe0(void*);

void* FUN_141b36a00(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_141b36fe0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b36a00

// @f4 0x141b36a30
namespace f4m_141b36a30 {
void* FUN_141b36fe0(void*);

void* FUN_141b36a30(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_141b36fe0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b36a30

// @f4 0x141b36a60
namespace f4m_141b36a60 {
void* FUN_141b36fe0(void*);

void* FUN_141b36a60(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_141b36fe0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b36a60

// @f4 0x141b36b10
namespace f4m_141b36b10 {
struct Object
{
	volatile unsigned short u0;
	char pad02[0xe];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void FUN_141b36f70(Object* apThis);

Object* FUN_141b36b10(Object* apThis)
{
	apThis->u18 = 7;
	apThis->u10 = 0;
	apThis->u0 = 0;
	FUN_141b36f70(apThis);
	return apThis;
}
}   // namespace f4m_141b36b10

// @f4 0x141b36b40
namespace f4m_141b36b40 {
extern "C" void FUN_141b38a20(void* self, const uint16_t* str, uint64_t len);

struct Str_141b36b40 {
    uint16_t unk00;
    uint8_t unk02[6];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" Str_141b36b40* FUN_141b36b40(Str_141b36b40* self, const uint16_t* str)
{
    uint64_t len = 0;
    self->unk18 = 7;
    self->unk10 = 0;
    self->unk00 = 0;
    if (str[0] != 0) {
        len = 0xFFFFFFFFFFFFFFFFULL;
        do {
            ++len;
        } while (str[len] != 0);
    }
    FUN_141b38a20(self, str, len);
    return self;
}
}   // namespace f4m_141b36b40

// @f4 0x141b36bc0
namespace f4m_141b36bc0 {
void* FUN_141b36fe0(void*);

void* FUN_141b36bc0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_141b36fe0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b36bc0

// @f4 0x141b36bf0
namespace f4m_141b36bf0 {
// The iterator the erase writes.  src: reasoned name
struct Iterator
{
    void* m_pNode;   // 0x00
    Iterator() {}
};

// Erases a range and writes the resulting iterator.  src: reasoned name
extern "C" void* FUN_141b3a690(void* aTree, Iterator&& aOut, void* aFirst, void* aLast);

// The engine's deallocator hook.  src: reasoned name
extern "C" void (*DAT_145b67280)(void* aObj);

// The CRT free.  src: CRT
extern "C" __declspec(dllimport) void free(void* aObj);

// The tree.  src: reasoned name
struct Self
{
    void* m_pHead;   // 0x00
};

// Erases every node and frees the head.
// src: reasoned name
void FUN_141b36bf0(Self* self)
{
    FUN_141b3a690(self, Iterator(), *(void**)self->m_pHead, self->m_pHead);

    void (*dealloc)(void*) = DAT_145b67280;
    if (dealloc)
        dealloc(self->m_pHead);
    else
        free(self->m_pHead);
}
}   // namespace f4m_141b36bf0

// @f4 0x141b36c90
namespace f4m_141b36c90 {
extern void (*DAT_145b67280)(void *memory);

void FUN_141b36c90(void *object) {
  char *bytes = static_cast<char *>(object);
  if (*reinterpret_cast<uint64_t *>(bytes + 0x18) >= 8) {
    void *memory = *reinterpret_cast<void **>(bytes);
    if (DAT_145b67280) {
      DAT_145b67280(memory);
    } else {
      free(memory);
    }
  }
  *reinterpret_cast<uint64_t *>(bytes + 0x18) = 7;
  *reinterpret_cast<uint64_t *>(bytes + 0x10) = 0;
  *reinterpret_cast<uint16_t *>(bytes) = 0;
}
}   // namespace f4m_141b36c90

// @f4 0x141b36cd0
namespace f4m_141b36cd0 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct Tree
{
    TreeNode* sentinel;
    size_t size;

    void FUN_141b3a690(TreeNode** next, TreeNode* first, TreeNode* last);
    void FUN_141b36cd0();
};

extern void (*DAT_145b67280)(void* block);

inline void ReleaseTreeNode(TreeNode* node)
{
    if (DAT_145b67280)
        return DAT_145b67280(node);
    return free(node);
}

void Tree::FUN_141b36cd0()
{
    {
        TreeNode* next;
        TreeNode* last = sentinel;
        FUN_141b3a690(&next, last->left, last);
    }
    return ReleaseTreeNode(sentinel);
}
}   // namespace f4m_141b36cd0

// @f4 0x141b36e50
namespace f4m_141b36e50 {
void FUN_141b36e70();

void *FUN_141b36e50(void *object) {
  FUN_141b36e70();
  return object;
}
}   // namespace f4m_141b36e50

// @f4 0x141b36e70
namespace f4m_141b36e70 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode_141b36e70 {
    TreeNode_141b36e70* left;
    TreeNode_141b36e70* parent;
    TreeNode_141b36e70* right;
    char color;
    char isNil;
};

struct TreeIterator_141b36e70 {
    TreeNode_141b36e70* ptr;

    TreeIterator_141b36e70& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator_141b36e70& TreeIterator_141b36e70::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode_141b36e70* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode_141b36e70* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace f4m_141b36e70

// @f4 0x141b36ef0
namespace f4m_141b36ef0 {
int FUN_141b39950(void* a, void* b);

// src: reasoned; true when FUN_141b39950 on the last two arguments is negative (a less-than functor). Name unknown.
bool FUN_141b36ef0(void* unused, void* a, void* b)
{
    return FUN_141b39950(a, b) < 0;
}
}   // namespace f4m_141b36ef0

// @f4 0x141b36f10
namespace f4m_141b36f10 {
struct WideString
{
    union
    {
        wchar_t* heap;
        wchar_t inlineText[8];
    };
    size_t length;
    size_t capacity;

    WideString* FUN_141b36f10(uint32_t deletionFlags);
};

extern void (*DAT_145b67280)(void*);
void FUN_140003110(void* storage);

inline void ReleaseStringBuffer(void* buffer)
{
    if (DAT_145b67280)
        DAT_145b67280(buffer);
    else
        free(buffer);
}

WideString* WideString::FUN_141b36f10(uint32_t deletionFlags)
{
    if (capacity >= 8)
        ReleaseStringBuffer(heap);
    capacity = 7;
    length = 0;
    inlineText[0] = L'\0';
    if (deletionFlags & 1)
        FUN_140003110(this);
    return this;
}
}   // namespace f4m_141b36f10

// @f4 0x141b36fe0
namespace f4m_141b36fe0 {
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* ptr);

extern unsigned __int64 DAT_145b67288;
extern unsigned __int64 DAT_145b67280;

struct TreeNode
{
    TreeNode* parent;
    TreeNode* left;
    TreeNode* right;
    unsigned char color;
    unsigned char isNil;
};

struct TreeAllocator
{
    // std::_Tree_alloc::_Buyheadnode // src: PDB 1.10.155
    TreeNode* FUN_141b36fe0();
};

TreeNode* TreeAllocator::FUN_141b36fe0()
{
    TreeNode* node;
    if (DAT_145b67288 != 0)
        node = (TreeNode*)(*(void* (__cdecl*)(size_t))DAT_145b67288)(0x40);
    else
        node = (TreeNode*)malloc(0x40);

    try
    {
        if (&node->parent != nullptr)
            node->parent = node;
        if (&node->left != nullptr)
            node->left = node;
        if (&node->right != nullptr)
            node->right = node;
    }
    catch (...)
    {
        if (DAT_145b67280 != 0)
            (*(void (__cdecl*)(void*))DAT_145b67280)(node);
        else
            free(node);
        throw;
    }

    node->color = 1;
    node->isNil = 1;
    return node;
}
}   // namespace f4m_141b36fe0
