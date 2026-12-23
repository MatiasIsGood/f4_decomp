// src/f4staging/f4blk_141b30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>
#include <stdlib.h>
#include <string.h>
#include <string>

// @f4 0x141b3a690
namespace f4m_141b3a690 {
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

    void FUN_141b37210(TreeNode* node);
    TreeIterator FUN_141b3a790(TreeIterator position);
    TreeIterator FUN_141b3a690(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::FUN_141b3a690(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        FUN_141b37210(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        FUN_141b3a790(first++);
    return first;
}
}   // namespace f4m_141b3a690

// @f4 0x141b3a790
namespace f4m_141b3a790 {
// Reference: FNV idvspline_ob1_variant.cpp; target red-black layout and wide-string payload cleanup.
extern void (*DAT_145b67280)(void*);
inline void FreeTreeMemory(void* p){if(DAT_145b67280)DAT_145b67280(p);else free(p);}
struct String {union {wchar_t buffer[8];wchar_t* pointer;};size_t size,capacity;};
struct EraseNode {EraseNode *_Left,*_Parent,*_Right;char _Color,_Isnil;unsigned short field1a;unsigned int field1c;String text;};
template<class T> inline void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
struct EraseTree {typedef EraseNode* _Nodeptr;EraseNode* _Myhead;size_t _Mysize;
    enum
    {
        _Red,
        _Black
    };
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
struct const_iterator {_Nodeptr _Ptr;_Nodeptr _Mynode()const{return _Ptr;} void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{EraseNode* p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}};
struct iterator {_Nodeptr _Ptr;iterator(_Nodeptr p):_Ptr(p){}};
iterator _Make_iter(const_iterator where)const {return iterator(where._Ptr);}
void FUN_141b37540(_Nodeptr);void FUN_141b37670(_Nodeptr);
iterator FUN_141b3a790(const_iterator);
};
EraseTree::iterator EraseTree::FUN_141b3a790(const_iterator _Where)
{  // erase element at _Where



    if (_Isnil(_Where._Mynode()))

        std::_Xout_of_range("invalid map/set<T> iterator");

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

                    FUN_141b37540(_Fixnodeparent);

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

                        FUN_141b37670(_Pnode);

                        _Pnode = _Right(_Fixnodeparent);

                    }



                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Right(_Pnode)) = _Black;

                    FUN_141b37540(_Fixnodeparent);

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

                    FUN_141b37670(_Fixnodeparent);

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

                        FUN_141b37540(_Pnode);

                        _Pnode = _Left(_Fixnodeparent);

                    }



                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Left(_Pnode)) = _Black;

                    FUN_141b37670(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }



        _Color(_Fixnode) = _Black;  // ensure stopping node is black

    }



    void (*deallocate)(void*);
    if(_Erasednode->text.capacity>=8){deallocate=DAT_145b67280;
        if(deallocate){deallocate(_Erasednode->text.pointer);deallocate=DAT_145b67280;}
        else free(_Erasednode->text.pointer);
    }else deallocate=DAT_145b67280;
    _Erasednode->text.capacity=7;
    _Erasednode->text.size=0;
    _Erasednode->text.buffer[0]=0;
    if(deallocate)deallocate(_Erasednode);else free(_Erasednode);



    if (0 < _Mysize)

        --_Mysize;



    return (_Make_iter(_Where));  // return successor iterator

}
}   // namespace f4m_141b3a790

// @f4 0x141b3ab20
namespace f4m_141b3ab20 {
struct WideString
{
    union
    {
        wchar_t inlineBuffer[8];
        wchar_t* heapBuffer;
    } storage;
    size_t size;
    size_t capacity;

    wchar_t* Data()
    {
        return capacity >= 8 ? storage.heapBuffer : storage.inlineBuffer;
    }

    void SetSize(size_t length)
    {
        size = length;
        Data()[length] = L'\0';
    }
};

WideString& FUN_141b3ab20(WideString& text, size_t offset, size_t count)
{
    size_t oldSize = text.size;
    if (oldSize < offset)
        std::_Xout_of_range("invalid string position");

    if (oldSize - offset <= count)
        text.SetSize(offset);
    else if (count > 0)
    {
        wchar_t* destination = text.Data() + offset;
        size_t newSize = oldSize - count;
        size_t remaining = newSize - offset;
        if (remaining)
            memmove(destination, destination + count, remaining * sizeof(wchar_t));
        text.SetSize(newSize);
    }
    return text;
}
}   // namespace f4m_141b3ab20

// @f4 0x141b3ac20
namespace f4m_141b3ac20 {
// Wide string value stored in the set's tree nodes.
struct WideString {
    char opaque[0x20];
};

// A tree node; the stored value begins at offset 0x20.
struct SetNode {
    char opaque[0x20];
    WideString value;
};

// An iterator over the set, holding the node it points at.
struct TreeIterator {
    SetNode* ptr;
    TreeIterator(SetNode* node) : ptr(node) {}
};

struct SetTree {
    SetNode* head;
    TreeIterator FUN_141b3ac20(WideString* key);
};

extern "C" {
// Returns the lower-bound node for a key, or the sentinel node.
SetNode* FUN_141b37450(SetTree* tree, WideString* key);
// Compares two wide strings; negative when the first is less than the second.
int FUN_141b39950(WideString* lhs, WideString* rhs);
}

// std::_Tree<std::_Tset_traits<std::basic_string<wchar_t> > >::find  // src: PDB 1.10.155
TreeIterator SetTree::FUN_141b3ac20(WideString* key)
{
    SetNode* node = FUN_141b37450(this, key);
    TreeIterator result = (node == head || FUN_141b39950(key, &node->value) < 0)
        ? TreeIterator(head) : TreeIterator(node);
    return result;
}
}   // namespace f4m_141b3ac20

// @f4 0x141b3acf0
namespace f4m_141b3acf0 {
struct KeyRecord
{
    void* pActive;                 // 0x00
    char pad08[0x20 - 0x08];
    uint16_t idA;                  // 0x20
    uint16_t idB;                  // 0x22
    uint32_t idC;                  // 0x24
    char pad28;
    uint8_t key[0x1e8 - 0x29];     // 0x29
};

extern KeyRecord DAT_145b65d60[8];

bool FUN_141b355a0(uint16_t a, uint16_t b, uint32_t c);

KeyRecord* FUN_141b3acf0(const uint8_t* key, uint8_t keyLen)
{
    uint8_t i = 0;
    while (i < keyLen && key[i] == 0)
        i++;
    if (i == keyLen)
        return 0;
    for (int n = 0; n < 8; n++)
    {
        KeyRecord* rec = &DAT_145b65d60[n];
        if (rec->pActive && FUN_141b355a0(rec->idA, rec->idB, rec->idC))
        {
            uint8_t j = 0;
            while (j < keyLen && rec->key[j] == key[j])
                j++;
            if (j == keyLen)
                return rec;
        }
    }
    return 0;
}
}   // namespace f4m_141b3acf0

// @f4 0x141b3add0
namespace f4m_141b3add0 {
struct NamedEntry {
    void* value;
    const wchar_t* name;
};

// Four-entry table of named values.
extern NamedEntry DAT_145b66ce0[4];

// Returns the table entry whose name equals the given wide string, or null.
NamedEntry* FUN_141b3add0(const wchar_t* name)
{
    for (int i = 0; i < 4; ++i) {
        NamedEntry* entry = &DAT_145b66ce0[i];
        if (entry->name && wcscmp(entry->name, name) == 0)
            return entry;
    }
    return 0;
}
}   // namespace f4m_141b3add0

// @f4 0x141b3ae30
namespace f4m_141b3ae30 {
// One line of a four-entry name table: a byte that is not compared, a name of up to seven bytes, and a flag
// that says whether the line is in use.
struct Entry
{
    uint8_t code;
    uint8_t name[7];
    uint64_t unk08;
};

extern Entry DAT_145b66ce0[4];

// Finds the table line whose name equals the text. The leading zero bytes of the text are skipped first.
Entry* FUN_141b3ae30(const uint8_t* str, uint8_t length)
{
    uint8_t index = 0;

    while (index < length && str[index] == 0)
        ++index;

    if (index == length)
        return nullptr;

    for (int i = 0; i < 4; ++i)
    {
        Entry* e = &DAT_145b66ce0[i];

        if (e->unk08 != 0)
        {
            index = 0;
            while (index < length && e->name[index] == str[index])
                ++index;
        }

        if (index == length)
            return e;
    }

    return nullptr;
}
}   // namespace f4m_141b3ae30
