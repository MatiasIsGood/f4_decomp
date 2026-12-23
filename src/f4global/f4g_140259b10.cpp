#include "f4_common.h"

// addr: 0x140259b10
// src: PC_PDB_2019 0x140259b10
// src: public symbol name, PC_PDB_2019 0x140259b10

inline void* operator new(unsigned __int64, void* _Where) { return _Where; }
inline void operator delete(void*, void*) {}

// std::pair<char const*, double>
struct Pair_140259b10
{
    const char* first;
    double second;
};

// std::pair<char const* const, double>
struct CPair_140259b10
{
    const char* const first;
    double second;

    CPair_140259b10(Pair_140259b10&& _Right) : first(_Right.first), second(_Right.second) {}
};

// std::_Tree_node
struct Node_140259b10
{
    Node_140259b10* _Left;
    Node_140259b10* _Parent;
    Node_140259b10* _Right;
    char _Color;
    char _Isnil;
    CPair_140259b10 _Myval;
};

// std::_Tree_const_iterator / _Tree_iterator
struct Iter_140259b10
{
    Node_140259b10* _Ptr;
};

// std::_Tree<std::_Tmap_traits<char const*, double, ...>>
class Tree_140259b10
{
public:
    // _Buynode0
    Node_140259b10* FUN_14025cd80();
    // _Insert_hint
    Iter_140259b10 FUN_140258e20(Iter_140259b10 _Where, CPair_140259b10& _Val, Node_140259b10* _Node);

    Node_140259b10* _Buynode(Pair_140259b10&& _Val)
    {
        Node_140259b10* _Pnode = FUN_14025cd80();
        _Pnode->_Color = 0;
        _Pnode->_Isnil = 0;
        new ((void*)&_Pnode->_Myval) CPair_140259b10(static_cast<Pair_140259b10&&>(_Val));
        return _Pnode;
    }

    // insert
    Iter_140259b10 FUN_140259b10(Iter_140259b10 _Where, Pair_140259b10&& _Val);
};

Iter_140259b10 Tree_140259b10::FUN_140259b10(Iter_140259b10 _Where, Pair_140259b10&& _Val)
{
    Node_140259b10* _Newnode = _Buynode(static_cast<Pair_140259b10&&>(_Val));
    return FUN_140258e20(_Where, _Newnode->_Myval, _Newnode);
}
