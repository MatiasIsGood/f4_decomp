// src/f4staging/f4blk_141480000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstddef>
#include <map>

// @f4 0x141483090
namespace f4m_141483090 {
struct Reference { void *value; };
void FUN_141482fd0(void *a, void *source);

void FUN_141483090(void *a, Reference unused, void *source)
{
    FUN_141482fd0(a, source);
}
}   // namespace f4m_141483090

// @f4 0x1414830b0
namespace f4m_1414830b0 {
struct Node_1414830b0 {
    Node_1414830b0* unk00;   
    Node_1414830b0* unk08;   
    Node_1414830b0* unk10;   
    uint8_t unk18;           
    uint8_t unk19;           
};

struct Object_1414830b0 {
    Node_1414830b0* unk00;   
    Node_1414830b0* unk08;   
};

struct Context_1414830b0 {
    Node_1414830b0* unk00;   
    Node_1414830b0* unk08;   
};

Node_1414830b0* FUN_141483160(Object_1414830b0* tree, Node_1414830b0* node, Node_1414830b0* root, uint32_t flag);

void FUN_1414830b0(Object_1414830b0* tree, Context_1414830b0* context, bool flag)
{
    Node_1414830b0* root = tree->unk00;
    root->unk08 = FUN_141483160(tree, context->unk00->unk08, root, flag);
    tree->unk08 = context->unk08;

    Node_1414830b0* node = tree->unk00;
    Node_1414830b0* current = node->unk08;
    if (current->unk19 == 0) {
        Node_1414830b0* next = current->unk00;
        while (next->unk19 == 0) {
            current = next;
            next = next->unk00;
        }
        node->unk00 = current;

        node = tree->unk00;
        current = node->unk08;
        next = current->unk10;
        while (next->unk19 == 0) {
            current = next;
            next = next->unk10;
        }
        node->unk10 = current;
        return;
    }

    tree->unk00->unk00 = tree->unk00;
    tree->unk00->unk10 = tree->unk00;
}
}   // namespace f4m_1414830b0

// @f4 0x141483160
namespace f4m_141483160 {
// src: PC_PDB_2019 0x141483160
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,
//   std::less<Json::Value::CZString>,
//   std::allocator<std::pair<Json::Value::CZString const,Json::Value> >,0>
// >::_Copy_nodes<std::integral_constant<bool,0> >
// Original source file: CRT/lib_json/jsoncpp.cpp

typedef struct {
    void* _Left;     // +0x00
    void* _Parent;   // +0x08
    void* _Right;    // +0x10
    char  _Color;    // +0x18
    char  _Isnil;    // +0x19
    char  _pad[6];
    char  _Myval[8]; // +0x20
} TreeNode;

extern "C" void* FUN_141482ef0(void* self, void* value);
extern "C" void  FUN_14148d480(void* self, void* root);

void* FUN_141483160(void* self, void* rootnode, void* wherenode, char movefl)
{
    void* newroot = *(void**)self;
    TreeNode* root = (TreeNode*)rootnode;
    if (root->_Isnil == 0)
    {
        void* pnode = FUN_141482ef0(self, &root->_Myval);
        TreeNode* pn = (TreeNode*)pnode;
        pn->_Parent = wherenode;
        pn->_Color = root->_Color;
        if (((TreeNode*)newroot)->_Isnil)
            newroot = pnode;
        try
        {
            pn->_Left = FUN_141483160(self, root->_Left, pnode, movefl);
            pn->_Right = FUN_141483160(self, root->_Right, pnode, movefl);
        }
        catch (...)
        {
            FUN_14148d480(self, newroot);
            throw;
        }
    }
    return newroot;
}
}   // namespace f4m_141483160

// @f4 0x141483200
namespace f4m_141483200 {
struct Source { void *value; };
struct Owner { void *slot[4]; Source source; };
struct Handle { Owner *owner; };
void FUN_141482ef0(void *a, Source *source);

void FUN_141483200(void *a, Handle handle)
{
    FUN_141482ef0(a, &handle.owner->source);
}
}   // namespace f4m_141483200

// @f4 0x1414832a0
namespace f4m_1414832a0 {
extern "C" void FUN_140003110(void* ptr);

struct Element_1414832a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void FUN_1414832a0(uint8_t* self, uint8_t* end)
{
    if (self == end) {
        return;
    }
    uint8_t* p = self + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            FUN_140003110(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != end);
}
}   // namespace f4m_1414832a0

// @f4 0x141483300
namespace f4m_141483300 {
extern "C" void FUN_140003110(void* ptr);

struct Element_1414832a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void FUN_141483300(uint8_t* self, uint8_t* end)
{
    if (self == end) {
        return;
    }
    uint8_t* p = self + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            FUN_140003110(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != end);
}
}   // namespace f4m_141483300

// @f4 0x141483360
namespace f4m_141483360 {
extern "C" void FUN_140003110(void* ptr);

struct Element_1414832a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void FUN_141483360(uint8_t* self, uint8_t* end)
{
    if (self == end) {
        return;
    }
    uint8_t* p = self + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            FUN_140003110(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != end);
}
}   // namespace f4m_141483360

// @f4 0x1414833c0
namespace f4m_1414833c0 {
extern "C" void FUN_140003110(void* ptr);

struct Element_1414832a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void FUN_1414833c0(uint8_t* self, uint8_t* end)
{
    if (self == end) {
        return;
    }
    uint8_t* p = self + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            FUN_140003110(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != end);
}
}   // namespace f4m_1414833c0

// @f4 0x141483420
namespace f4m_141483420 {
void FreeDefaultAlignedAllocation(void* memory);

// A std::string-like value with 16-byte inline storage.
struct InlineString {
    ~InlineString() {
        if (capacity >= 16) {
            FreeDefaultAlignedAllocation(storage.pointer);
        }
        capacity = 15;
        size = 0;
        storage.buffer[0] = 0;
    }

    union {
        char buffer[16];
        char* pointer;
    } storage;
    size_t size;
    size_t capacity;
};

// Destroys the strings in [first, last).
void FUN_141483420(InlineString* first, InlineString* last) {
    for (; first != last; ++first) {
        first->~InlineString();
    }
}
}   // namespace f4m_141483420

// @f4 0x141483480
namespace f4m_141483480 {
void FreeDefaultAlignedAllocation(void* p);

struct String_141483480
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;          // 0x10
    uint64_t capacity;      // 0x18

    void Tidy()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(ptr);
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

void FUN_141483480(String_141483480* first, String_141483480* last)
{
    for (; first != last; ++first)
        first->Tidy();
}
}   // namespace f4m_141483480

// @f4 0x1414834e0
namespace f4m_1414834e0 {
extern "C" void FUN_140003110(void* ptr);

struct Str_1414834e0 {
    void* data;
    uint64_t unk08;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_1414834e0(Str_1414834e0* begin, Str_1414834e0* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin->capacity >= 0x10) {
            FUN_140003110(begin->data);
        }
        begin->capacity = 0xF;
        begin->size = 0;
        *reinterpret_cast<char*>(begin) = 0;
        begin = reinterpret_cast<Str_1414834e0*>(reinterpret_cast<uint8_t*>(begin) + 0x28);
    } while (begin != end);
}
}   // namespace f4m_1414834e0

// @f4 0x141483540
namespace f4m_141483540 {
extern "C" void FUN_140003110(void* ptr);

struct Str_1414834e0 {
    void* data;
    uint64_t unk08;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_141483540(Str_1414834e0* begin, Str_1414834e0* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin->capacity >= 0x10) {
            FUN_140003110(begin->data);
        }
        begin->capacity = 0xF;
        begin->size = 0;
        *reinterpret_cast<char*>(begin) = 0;
        begin = reinterpret_cast<Str_1414834e0*>(reinterpret_cast<uint8_t*>(begin) + 0x28);
    } while (begin != end);
}
}   // namespace f4m_141483540

// @f4 0x1414835a0
namespace f4m_1414835a0 {
struct Node {
    Node* _Left;
    Node* _Parent;
    Node* _Right;
    unsigned char _Color;
    unsigned char _Isnil;
};

static inline bool IsNil(Node* p) { return p->_Isnil != 0; }

static inline Node* Min(Node* p) {
    while (!IsNil(p->_Left))
        p = p->_Left;
    return p;
}

struct Iter {
    Node* _Ptr;
    Iter& operator++() {
        if (IsNil(_Ptr))
            ; // end() shouldn't be incremented, don't move
        else if (!IsNil(_Ptr->_Right))
            _Ptr = Min(_Ptr->_Right); // smallest of right subtree
        else {
            Node* _Pnode;
            while (!IsNil(_Pnode = _Ptr->_Parent) && _Ptr == _Pnode->_Right)
                _Ptr = _Pnode; // parent while right subtree
            _Ptr = _Pnode; // parent (head if end())
        }
        return *this;
    }
};

// src: PC_PDB_2019 0x1414835a0
void FUN_1414835a0(Iter _First, Iter _Last, unsigned __int64& _Off, int) {
    for (; _First._Ptr != _Last._Ptr; ++_First)
        ++_Off;
}
}   // namespace f4m_1414835a0

// @f4 0x141483620
namespace f4m_141483620 {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            const char* cstr_;
            int index_;
        };
        char data[0x18];
    };
}

typedef std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > > ObjectIterator;

// src: PC_PDB_2019 0x141483620
template void std::_Distance<ObjectIterator, unsigned __int64>(ObjectIterator _First, ObjectIterator _Last, unsigned __int64& _Off);
}   // namespace f4m_141483620

// @f4 0x141483640
namespace f4m_141483640 {
// Node of the map that backs a JSON object. Only the fields the comparison
// touches are named; the mapped value is passed around by address.
struct JsonMapNode {
    JsonMapNode* left;       // +0x00
    JsonMapNode* parent;     // +0x08
    JsonMapNode* right;      // +0x10
    unsigned char color;     // +0x18
    unsigned char isNil;     // +0x19
    unsigned short pad0;     // +0x1a
    const char* cstr;        // +0x20  key text (null for integer keys)
    union {
        unsigned index;      // +0x28  integer key when cstr is null
        struct {
            unsigned policy : 2;
            unsigned length : 30;
        } bits;
    } storage;
    unsigned pad1;           // +0x2c
    char value[0x40];        // +0x30  mapped value

    unsigned keyLength() const { return storage.bits.length; }
};

struct TreeIter {
    JsonMapNode* ptr;
};

extern "C" int FUN_142936d3e(__int64, __int64, unsigned __int64);
extern "C" bool FUN_14148aef0(void*, void*);

static inline void advance(JsonMapNode*& cur)
{
    if (cur->isNil == 0)
    {
        if (cur->right->isNil == 0)
        {
            JsonMapNode* p = cur->right;
            JsonMapNode* n = p->left;
            while (n->isNil == 0)
            {
                p = n;
                n = n->left;
            }
            cur = p;
        }
        else
        {
            JsonMapNode* parent = cur->parent;
            while (parent->isNil == 0 && cur == parent->right)
            {
                cur = parent;
                parent = parent->parent;
            }
            cur = parent;
        }
    }
}

// std::_Equal over the JSON object map's key/value pairs.
// src: PC_PDB_2019 0x141483640
bool FUN_141483640(TreeIter first1, TreeIter last1, TreeIter first2)
{
    while (first1.ptr != last1.ptr)
    {
        JsonMapNode* node1 = first1.ptr;
        JsonMapNode* node2 = first2.ptr;

        const char* keyText = node1->cstr;
        unsigned otherStorage = node2->storage.index;
        bool keysEqual;
        if (keyText == nullptr)
        {
            keysEqual = (node1->storage.index == otherStorage);
        }
        else
        {
            unsigned length = node1->keyLength();
            if (length != (otherStorage >> 2))
                return false;
            keysEqual = (FUN_142936d3e((__int64)keyText, (__int64)node2->cstr, (__int64)length) == 0);
        }
        if (!keysEqual)
            return false;
        if (!FUN_14148aef0(&node1->value, &node2->value))
            return false;

        advance(first1.ptr);
        advance(first2.ptr);
    }
    return true;
}
}   // namespace f4m_141483640
