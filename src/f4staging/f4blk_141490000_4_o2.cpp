// src/f4staging/f4blk_141490000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141494d70
namespace f4m_141494d70 {
unsigned int FUN_14149fe80(void* object);

// src: modding community (jsoncpp Json::Value layout: the type byte at +8)
struct Value_141494d70 {
    void* value;         // 00
    unsigned char type;  // 08
};

// src: modding community (Json::Value::empty shape): null, arrays and objects are empty when they have no members. Name unknown.
bool FUN_141494d70(Value_141494d70* value)
{
    unsigned char type = value->type;
    if (type == 0 || (unsigned char)(type - 6) <= 1) {
        return FUN_14149fe80(value) == 0;
    }
    return false;
}
}   // namespace f4m_141494d70

// @f4 0x141494eb0
namespace f4m_141494eb0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_141494eb0(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_141494eb0

// @f4 0x141494ec0
namespace f4m_141494ec0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_141494ec0(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_141494ec0

// @f4 0x141494ed0
namespace f4m_141494ed0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_141494ed0(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_141494ed0

// @f4 0x141494ee0
namespace f4m_141494ee0 {
struct Self
{
    void** m_pField0;   // 0x00
    int8_t m_iField8;   // 0x08
};

struct Result
{
    void*   m_pField0;  // 0x00
    uint8_t m_uField8;  // 0x08
};

Result* FUN_141494ee0(Self* self, Result* out)
{
    int v = self->m_iField8;
    if (v == 6 || v == 7)
    {
        void** p = self->m_pField0;
        if (p)
        {
            out->m_pField0 = *p;
            out->m_uField8 = 0;
            return out;
        }
    }
    out->m_pField0 = NULL;
    uint8_t* slot = &out->m_uField8;
    *slot = 1;
    return out;
}
}   // namespace f4m_141494ee0

// @f4 0x141494f20
namespace f4m_141494f20 {
// The result object: a pointer plus a status byte.  src: reasoned name
struct Result {
    void* m_pField00;    // +0x00
    uint8_t m_ucField08; // +0x08
};

// The source object.  src: reasoned name
struct Self {
    void* m_pField00;   // +0x00
    int8_t m_cField08;  // +0x08
};

// Fills the result from the source, or marks it as failed.
// src: reasoned name
//
// The two-equality spelling makes cl emit `add eax,-6; cmp eax,1; ja`, and
// the byte-store pointer is what schedules the return pointer between the two
// fail stores.
Result* FUN_141494f20(Self* self, Result* pResult)
{
    int iValue = self->m_cField08;

    if (iValue == 6 || iValue == 7) {
        void* pValue = self->m_pField00;
        if (!pValue)
            goto fail;

        pResult->m_pField00 = *(void**)pValue;
        pResult->m_ucField08 = 0;
        return pResult;
    }

fail:
    pResult->m_pField00 = 0;
    uint8_t* pSlot = &pResult->m_ucField08;
    *pSlot = 1;
    return pResult;
}
}   // namespace f4m_141494f20

// @f4 0x141494f60
namespace f4m_141494f60 {
// The pair that is copied out.
struct Pair
{
    void* first;
    void* second;
};

extern "C" Pair* FUN_14148d310(void* key, void* temporary, void* extra);

// Looks the pair up and copies it to the output.
extern "C" Pair* FUN_141494f60(void* key, Pair* out, void* extra)
{
    unsigned char temporary[16];
    Pair* found = FUN_14148d310(key, temporary, extra);
    void* first = found->first;
    void* second = found->second;
    out->second = second;
    out->first = first;
    return out;
}
}   // namespace f4m_141494f60

// @f4 0x141494f90
namespace f4m_141494f90 {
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

    void FUN_14148d480(TreeNode* node);
    TreeIterator FUN_141495090(TreeIterator position);
    TreeIterator FUN_141494f90(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::FUN_141494f90(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        FUN_14148d480(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        FUN_141495090(first++);
    return first;
}
}   // namespace f4m_141494f90
