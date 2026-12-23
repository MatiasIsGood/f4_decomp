// src/f4staging/f4blk_141490000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <deque>

// @f4 0x1414954a0
namespace f4m_1414954a0 {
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

    void FUN_14148d510(TreeNode* node);
    TreeIterator FUN_1414955a0(TreeIterator position);
    TreeIterator FUN_1414954a0(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::FUN_1414954a0(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        FUN_14148d510(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        FUN_1414955a0(first++);
    return first;
}
}   // namespace f4m_1414954a0

// @f4 0x1414955a0
namespace f4m_1414955a0 {
namespace std {__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char*);}
extern const char DAT_142c67fd8[];
void FUN_140003110(void*);
struct SmallString{union{char buffer[16];char* pointer;};size_t size,capacity;~SmallString(){if(capacity>=16)FUN_140003110(pointer);capacity=15;size=0;buffer[0]=0;}};
struct EraseNode{EraseNode* _Left;EraseNode* _Parent;EraseNode* _Right;char _Color;char _Isnil;SmallString value;};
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
 void FUN_14148e090(_Nodeptr);void FUN_14148ecb0(_Nodeptr);
 iterator FUN_1414955a0(const_iterator);
};
EraseTree::iterator EraseTree::FUN_1414955a0(const_iterator _Where)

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
                    FUN_14148e090(_Fixnodeparent);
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
                        FUN_14148ecb0(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    FUN_14148e090(_Fixnodeparent);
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
                    FUN_14148ecb0(_Fixnodeparent);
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
                        FUN_14148e090(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    FUN_14148ecb0(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black
    }

    _Erasednode->~EraseNode();
    FUN_140003110(_Erasednode);

    if (0 < _Mysize)
        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator
}
}   // namespace f4m_1414955a0

// @f4 0x141495910
namespace f4m_141495910 {
// src: PC_PDB_2019 0x141495910
// src: Visual C++ 2012 <deque> (std::deque::erase(first, last)), element type from jsoncpp 1.6.2 json_reader.cpp OurReader::ErrorInfo

namespace Json {
class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType {
    tokenEndOfStream = 0, tokenObjectBegin, tokenObjectEnd, tokenArrayBegin, tokenArrayEnd, tokenString,
    tokenNumber, tokenTrue, tokenFalse, tokenNull, tokenArraySeparator, tokenMemberSeparator, tokenComment, tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
};
}

struct ErrorInfoDeque : public std::deque<Json::OurReader::ErrorInfo> {
  iterator FUN_141491460() _NOEXCEPT;
  iterator FUN_141495910(const_iterator firstArg, const_iterator lastArg);
};

ErrorInfoDeque::iterator ErrorInfoDeque::FUN_141495910(const_iterator firstArg, const_iterator lastArg) {
  iterator first = _Make_iter(firstArg);
  iterator last = _Make_iter(lastArg);
  size_type off = first - FUN_141491460();
  size_type count = last - first;

  if (off < static_cast<size_type>(end() - last)) {
    std::_Move_backward(FUN_141491460(), first, last);
    for (; 0 < count; --count)
      pop_front();
  } else {
    std::_Move(last, end(), first);
    for (; 0 < count; --count)
      pop_back();
  }

  return FUN_141491460() + off;
}
}   // namespace f4m_141495910

// @f4 0x141495c60
namespace f4m_141495c60 {
// body dedupe: copied from verified 0x141495910 (identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141495910
// src: Visual C++ 2012 <deque> (std::deque::erase(first, last)), element type from jsoncpp 1.6.2 json_reader.cpp Reader::ErrorInfo

namespace Json {
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType {
    tokenEndOfStream = 0, tokenObjectBegin, tokenObjectEnd, tokenArrayBegin, tokenArrayEnd, tokenString,
    tokenNumber, tokenTrue, tokenFalse, tokenNull, tokenArraySeparator, tokenMemberSeparator, tokenComment, tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    Location extra_;
  };
};
}

struct ErrorInfoDeque : public std::deque<Json::Reader::ErrorInfo> {
  iterator FUN_1414914a0() _NOEXCEPT;
  iterator FUN_141494e70() _NOEXCEPT;
  iterator FUN_141495c60(const_iterator firstArg, const_iterator lastArg);
};

ErrorInfoDeque::iterator ErrorInfoDeque::FUN_141495c60(const_iterator firstArg, const_iterator lastArg) {
  iterator first = _Make_iter(firstArg);
  iterator last = _Make_iter(lastArg);
  size_type off = first - FUN_1414914a0();
  size_type count = last - first;

  if (off < static_cast<size_type>(FUN_141494e70() - last)) {
    std::_Move_backward(FUN_1414914a0(), first, last);
    for (; 0 < count; --count)
      pop_front();
  } else {
    std::_Move(last, FUN_141494e70(), first);
    for (; 0 < count; --count)
      pop_back();
  }

  return FUN_1414914a0() + off;
}
}   // namespace f4m_141495c60
