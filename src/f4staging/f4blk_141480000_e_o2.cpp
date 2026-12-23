// src/f4staging/f4blk_141480000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <stdexcept>
#include <cstdint>

// @f4 0x14148e030
namespace f4m_14148e030 {
struct Node_14025d170 {
    Node_14025d170* left;
    Node_14025d170* parent;
    Node_14025d170* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree_14025d170 {
    Node_14025d170* root;
};

extern "C" void FUN_14148e030(Tree_14025d170* self, Node_14025d170* node)
{
    Node_14025d170* successor = node->right;
    node->right = successor->left;
    Node_14025d170* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node_14025d170* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node_14025d170* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace f4m_14148e030

// @f4 0x14148e090
namespace f4m_14148e090 {
struct MapTreeNode14148e090 {
    MapTreeNode14148e090* left;
    MapTreeNode14148e090* parent;
    MapTreeNode14148e090* right;
    char color;
    char isNil;
};

struct MapTree14148e090 {
    MapTreeNode14148e090* head;
};

// Red-black tree left rotation about the given node (std::_Tree::_Lrotate shape).
void FUN_14148e090(MapTree14148e090* tree, MapTreeNode14148e090* where)
{
    MapTreeNode14148e090* pivot = where->right;
    where->right = pivot->left;
    if (!pivot->left->isNil)
        pivot->left->parent = where;
    pivot->parent = where->parent;
    if (where == tree->head->parent)
        tree->head->parent = pivot;
    else if (where == where->parent->left)
        where->parent->left = pivot;
    else
        where->parent->right = pivot;
    pivot->left = where;
    where->parent = pivot;
}
}   // namespace f4m_14148e090

// @f4 0x14148e8f0
namespace f4m_14148e8f0 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void FUN_14148e330(std::vector<void*>* vec, unsigned __int64 newCapacity);

void FUN_14148e8f0(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        FUN_14148e330(vec, cap);
    }
}
}   // namespace f4m_14148e8f0

// @f4 0x14148e980
namespace f4m_14148e980 {
// std::vector<Json::OurReader::StructuredError>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_OurReader_StructuredError_Vector {
    // Json::OurReader::StructuredError: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_14148d710(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_14148e400(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_OurReader_StructuredError_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_14148e400(FUN_14148d710(size() + count));
    }
}
}   // namespace f4m_14148e980

// @f4 0x14148ea20
namespace f4m_14148ea20 {
// std::vector<Json::Reader::StructuredError>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_Reader_StructuredError_Vector {
    // Json::Reader::StructuredError: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_14148d770(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_14148e550(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_Reader_StructuredError_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_14148e550(FUN_14148d770(size() + count));
    }
}
}   // namespace f4m_14148ea20

// @f4 0x14148eac0
namespace f4m_14148eac0 {
extern "C" void FUN_14148e6a0(void* vec, uint64_t newCap);

struct _14148eac0_Elem { uint8_t bytes[32]; };

struct _VectorBuffer_14148eac0 {
    _14148eac0_Elem* first;
    _14148eac0_Elem* last;
    _14148eac0_Elem* end;

    void ReserveCapacity_14148eac0(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_14148eac0::ReserveCapacity_14148eac0(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x7ffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x7ffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        FUN_14148e6a0(this, cap);
    }
}
}   // namespace f4m_14148eac0

// @f4 0x14148eb50
namespace f4m_14148eb50 {
// std::vector<Json::PathArgument>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_PathArgument_Vector {
    // Json::PathArgument: 40 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[40];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_14148d810(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_14148e7c0(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_PathArgument_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_14148e7c0(FUN_14148d810(size() + count));
    }
}
}   // namespace f4m_14148eb50

// @f4 0x14148ec50
namespace f4m_14148ec50 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void FUN_14148ec50(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_14148ec50

// @f4 0x14148ecb0
namespace f4m_14148ecb0 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void FUN_14148ecb0(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_14148ecb0

// @f4 0x14148ed10
namespace f4m_14148ed10 {
extern "C" __declspec(dllimport) void __stdcall FUN_142c17858(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall FUN_142c17860(void* lock);

extern "C" void FUN_14148ed10(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        FUN_142c17858(lock, 3);
        FUN_142c17860(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace f4m_14148ed10

// @f4 0x14148ed50
namespace f4m_14148ed50 {
extern "C" __declspec(dllimport) void __stdcall FUN_142c17858(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall FUN_142c17860(void* lock);

extern "C" void FUN_14148ed50(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        FUN_142c17858(lock, 3);
        FUN_142c17860(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace f4m_14148ed50

// @f4 0x14148ed90
namespace f4m_14148ed90 {
extern "C" __declspec(dllimport) void __stdcall FUN_142c17858(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall FUN_142c17860(void* lock);

extern "C" void FUN_14148ed90(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        FUN_142c17858(lock, 3);
        FUN_142c17860(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace f4m_14148ed90

// @f4 0x14148edd0
namespace f4m_14148edd0 {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edd0 {
    Node_14148edd0* next;  // 00
};

struct List_14148edd0 {
    Node_14148edd0* head;  // 00
};

void FUN_141494f90(List_14148edd0* list, void** result, Node_14148edd0* first, Node_14148edd0* last);

// src: reasoned; FUN_141494f90 over [head->next, head) into a discarded result (like clear() via erase(begin, end)). Name unknown.
void FUN_14148edd0(List_14148edd0* list)
{
    void* result;
    FUN_141494f90(list, &result, list->head->next, list->head);
}
}   // namespace f4m_14148edd0

// @f4 0x14148edf0
namespace f4m_14148edf0 {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edf0 {
    Node_14148edf0* next;  // 00
};

struct List_14148edf0 {
    Node_14148edf0* head;  // 00
};

void FUN_1414954a0(List_14148edf0* list, void** result, Node_14148edf0* first, Node_14148edf0* last);

// src: reasoned; FUN_1414954a0 over [head->next, head) into a discarded result (a second list type). Name unknown.
void FUN_14148edf0(List_14148edf0* list)
{
    void* result;
    FUN_1414954a0(list, &result, list->head->next, list->head);
}
}   // namespace f4m_14148edf0

// @f4 0x14148eed0
namespace f4m_14148eed0 {
extern "C" {
    void FUN_140003110(void* param);
}

struct TargetStruct {
    void* ptr_0;
    void* ptr_8;
    void* ptr_10;
};

void FUN_14148eed0(TargetStruct* self) {
    void* sub_ptr = self->ptr_0;
    if (sub_ptr != nullptr) {
        FUN_140003110(sub_ptr);
        self->ptr_0 = nullptr;
        self->ptr_8 = nullptr;
        self->ptr_10 = nullptr;
    }
}
}   // namespace f4m_14148eed0
