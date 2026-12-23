// src/f4staging/f4blk_141d40000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <d3d11.h>

// @f4 0x141d4c060
namespace f4m_141d4c060 {
struct TaggedRBNode_141d4c060 {
    TaggedRBNode_141d4c060* left;
    TaggedRBNode_141d4c060* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4c060* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4c060*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4c060* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141d4c850(TaggedRBNode_141d4c060*& root, TaggedRBNode_141d4c060* node);

static inline void RotateInline(TaggedRBNode_141d4c060*& root, TaggedRBNode_141d4c060* node) {
    TaggedRBNode_141d4c060* y = node->left;
    TaggedRBNode_141d4c060* p = node->GetParent();
    TaggedRBNode_141d4c060* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141d4c060(TaggedRBNode_141d4c060*& root, TaggedRBNode_141d4c060*& x, TaggedRBNode_141d4c060*& xParent) {
    TaggedRBNode_141d4c060* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141d4c060* wl = w->right;
    TaggedRBNode_141d4c060* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141d4c850(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        RotateInline(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141d4c060

// @f4 0x141d4c210
namespace f4m_141d4c210 {
struct TaggedRBNode_141d4c210 {
    TaggedRBNode_141d4c210** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode_141d4c210* left;
    TaggedRBNode_141d4c210* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4c210* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4c210*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4c210* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141d4c8b0(TaggedRBNode_141d4c210*& root, TaggedRBNode_141d4c210* node);
extern void FUN_141d4c980(TaggedRBNode_141d4c210*& root, TaggedRBNode_141d4c210* node);

static inline void RotateInline(TaggedRBNode_141d4c210*& root, TaggedRBNode_141d4c210* node) {
    TaggedRBNode_141d4c210* y = node->left;
    TaggedRBNode_141d4c210* p = node->GetParent();
    TaggedRBNode_141d4c210* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141d4c210(TaggedRBNode_141d4c210*& root, TaggedRBNode_141d4c210*& x, TaggedRBNode_141d4c210*& xParent) {
    TaggedRBNode_141d4c210* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141d4c210* wl = w->right;
    TaggedRBNode_141d4c210* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141d4c8b0(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        FUN_141d4c980(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141d4c210

// @f4 0x141d4c350
namespace f4m_141d4c350 {
struct Node_141d4c350
{
    Node_141d4c350* unk00;              
    Node_141d4c350* unk08;              
    uint64_t unk10;                     
    uintptr_t link;                     
};

static inline bool invertedBit_141d4c350(Node_141d4c350* node)
{
    uint8_t bits = (uint8_t)node->link;
    uint8_t inverted = (uint8_t)~bits;
    return (inverted & 1) != 0;
}

static inline Node_141d4c350* parentOf_141d4c350(Node_141d4c350* node)
{
    return (Node_141d4c350*)(node->link & ~(uintptr_t)1);
}

static inline void setParent_141d4c350(Node_141d4c350* node, Node_141d4c350* parent)
{
    node->link = (node->link & 1) | (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141d4c350
bool FUN_141d4c350(Node_141d4c350** root, Node_141d4c350** a, Node_141d4c350** b, Node_141d4c350* node)
{
    Node_141d4c350* right = node->unk08;
    if (right != 0 && invertedBit_141d4c350(right))
    {
        Node_141d4c350* first = *b;
        first->link |= 1;
        right->link |= 1;
        Node_141d4c350* p = parentOf_141d4c350(node);
        *b = p;
        if (p == 0)
            return true;
        *a = node;
        node->link &= ~(uintptr_t)1;
        return (*b)->link & 1;
    }

    Node_141d4c350* cur = *b;
    Node_141d4c350* next = cur->unk08;
    if (*a == next)
    {
        Node_141d4c350* carry = next->unk00;
        uintptr_t bits = cur->link;
        next->unk00 = cur;
        setParent_141d4c350(cur, next);
        Node_141d4c350* p = (Node_141d4c350*)(bits & ~(uintptr_t)1);
        cur->unk08 = carry;
        if (carry != 0)
            setParent_141d4c350(carry, cur);
        if (p == 0)
            *root = next;
        else if (p->unk00 == cur)
            p->unk00 = next;
        else
            p->unk08 = next;
        setParent_141d4c350(next, p);
        Node_141d4c350* oldA = *a;
        Node_141d4c350* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    Node_141d4c350* last = *b;
    last->link |= 1;
    uintptr_t pv = node->link & ~(uintptr_t)1;
    (&node->link)[0] = pv;
    Node_141d4c350* left = (&node->unk00)[0];
    Node_141d4c350* p = (Node_141d4c350*)(pv & ~(uintptr_t)1);
    Node_141d4c350* pAgain = (Node_141d4c350*)((&node->link)[0] & ~(uintptr_t)1);
    Node_141d4c350* inner = left->unk08;
    left->unk08 = node;
    setParent_141d4c350(node, left);
    node->unk00 = inner;
    if (inner != 0)
        setParent_141d4c350(inner, node);
    if (p == 0)
    {
        *root = left;
        setParent_141d4c350(left, pAgain);
        return true;
    }
    if (p->unk08 == node)
    {
        p->unk08 = left;
        setParent_141d4c350(left, p);
        return true;
    }
    p->unk00 = left;
    setParent_141d4c350(left, p);
    return true;
}
}   // namespace f4m_141d4c350

// @f4 0x141d4c490
namespace f4m_141d4c490 {
struct RbNode {
    void* m_f00;            // 0x00
    void* m_f08;            // 0x08
    void* m_f10;            // 0x10
    void* m_f18;            // 0x18
    RbNode* m_left;         // 0x20
    RbNode* m_right;         // 0x28
    void* m_f30;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool FUN_141d4c490(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    node->m_parentColor &= ~(unsigned __int64)1;
    RbNode* l = node->m_left;
    RbNode* lr = l->m_right;
    unsigned __int64 parent2 = node->m_parentColor;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_141d4c490

// @f4 0x141d4c5d0
namespace f4m_141d4c5d0 {
struct Node_141d4c5d0
{
    Node_141d4c5d0* left;
    Node_141d4c5d0* right;
    uint64_t unk10;
    union
    {
        uintptr_t parent;
        uint8_t flag;
    };
};

static inline void SetParent_141d4c5d0(Node_141d4c5d0* node, Node_141d4c5d0* parent)
{
    node->parent &= 1;
    node->parent |= (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141d4c5d0
bool FUN_141d4c5d0(Node_141d4c5d0** result, Node_141d4c5d0** second, Node_141d4c5d0** root, Node_141d4c5d0* node)
{
    Node_141d4c5d0* left = node->left;
    if (left != 0 && ((uint8_t)~left->flag & 1))
    {
        (*root)->parent |= 1;
        left->parent |= 1;
        uintptr_t parentBits = node->parent & ~(uintptr_t)1;
        *root = (Node_141d4c5d0*)parentBits;
        if (parentBits == 0)
            return true;
        *second = node;
        node->parent &= ~(uintptr_t)1;
        return (*root)->parent & 1;
    }

    Node_141d4c5d0* currentRoot = *root;
    Node_141d4c5d0* rootLeft = currentRoot->left;
    if (*second == rootLeft)
    {
        Node_141d4c5d0* pivot = rootLeft;
        Node_141d4c5d0* pivotNext = pivot->right;
        uintptr_t oldParent = currentRoot->parent;
        pivot->right = currentRoot;
        SetParent_141d4c5d0(currentRoot, pivot);
        oldParent &= ~(uintptr_t)1;
        currentRoot->left = pivotNext;
        if (pivotNext != 0)
            SetParent_141d4c5d0(pivotNext, currentRoot);
        if (oldParent == 0)
            *result = pivot;
        else if (((Node_141d4c5d0*)oldParent)->right == currentRoot)
            ((Node_141d4c5d0*)oldParent)->right = pivot;
        else
            ((Node_141d4c5d0*)oldParent)->left = pivot;
        SetParent_141d4c5d0(pivot, (Node_141d4c5d0*)oldParent);

        Node_141d4c5d0* savedSecond = *second;
        Node_141d4c5d0* savedRoot = *root;
        *root = savedSecond;
        *second = savedRoot;
    }

    (*root)->parent |= 1;
    uintptr_t pv = node->parent & ~(uintptr_t)1;
    (&node->parent)[0] = pv;
    Node_141d4c5d0* child = (&node->right)[0];
    uintptr_t parentBits = pv & ~(uintptr_t)1;
    Node_141d4c5d0* parentAgain = (Node_141d4c5d0*)((&node->parent)[0] & ~(uintptr_t)1);
    Node_141d4c5d0* childLeft = child->left;
    child->left = node;
    SetParent_141d4c5d0(node, child);
    node->right = childLeft;
    if (childLeft != 0)
        SetParent_141d4c5d0(childLeft, node);

    if (parentBits == 0)
    {
        *result = child;
        SetParent_141d4c5d0(child, parentAgain);
        return true;
    }
    if (((Node_141d4c5d0*)parentBits)->left == node)
    {
        ((Node_141d4c5d0*)parentBits)->left = child;
        SetParent_141d4c5d0(child, (Node_141d4c5d0*)parentBits);
        return true;
    }
    ((Node_141d4c5d0*)parentBits)->right = child;
    SetParent_141d4c5d0(child, (Node_141d4c5d0*)parentBits);
    return true;
}
}   // namespace f4m_141d4c5d0

// @f4 0x141d4c710
namespace f4m_141d4c710 {
struct RbNode {
    void* m_f00;            // 0x00
    void* m_f08;            // 0x08
    void* m_f10;            // 0x10
    void* m_f18;            // 0x18
    RbNode* m_left;         // 0x20
    RbNode* m_right;         // 0x28
    void* m_f30;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool FUN_141d4c710(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    node->m_parentColor &= ~(unsigned __int64)1;
    RbNode* l = node->m_right;
    RbNode* lr = l->m_left;
    unsigned __int64 parent2 = node->m_parentColor;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_141d4c710

// @f4 0x141d4c850
namespace f4m_141d4c850 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt18(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[1]);
    const uintptr_t oldParentAndColor = node[3];
    const uintptr_t moved = pivot[0];
    pivot[0] = reinterpret_cast<uintptr_t>(node);
    node[3] = (node[3] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[1] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[3] = (child[3] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[0] == original) {
        parent[0] = replacement;
    } else {
        parent[1] = replacement;
    }
    pivot[3] = (pivot[3] & 1) | oldParent;
}
}   // namespace f4m_141d4c850

// @f4 0x141d4c8b0
namespace f4m_141d4c8b0 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt38_141d4c8b0(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[5]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[4];
    pivot[4] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[5] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[4] == original) {
        parent[4] = replacement;
    } else {
        parent[5] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace f4m_141d4c8b0

// @f4 0x141d4c920
namespace f4m_141d4c920 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt18_141d4c920(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[0]);
    const uintptr_t oldParentAndColor = node[3];
    const uintptr_t moved = pivot[1];
    pivot[1] = reinterpret_cast<uintptr_t>(node);
    node[3] = (node[3] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[0] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[3] = (child[3] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[1] == original) {
        parent[1] = replacement;
    } else {
        parent[0] = replacement;
    }
    pivot[3] = (pivot[3] & 1) | oldParent;
}
}   // namespace f4m_141d4c920

// @f4 0x141d4c980
namespace f4m_141d4c980 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38_141d4c980(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[4]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[5];
    pivot[5] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[4] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[5] == original) {
        parent[5] = replacement;
    } else {
        parent[4] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace f4m_141d4c980

// @f4 0x141d4c9f0
namespace f4m_141d4c9f0 {
void* FUN_141d4c9f0(void* value)
{
    return value;
}
}   // namespace f4m_141d4c9f0

// @f4 0x141d4ca00
namespace f4m_141d4ca00 {
void FUN_141d4ca40(void* apThis);

void* FUN_141d4ca00(void* apThis)
{
	FUN_141d4ca40(apThis);
	return apThis;
}
}   // namespace f4m_141d4ca00

// @f4 0x141d4ca20
namespace f4m_141d4ca20 {
void FUN_141d4cbe0(void* apThis);

void* FUN_141d4ca20(void* apThis)
{
	FUN_141d4cbe0(apThis);
	return apThis;
}
}   // namespace f4m_141d4ca20

// @f4 0x141d4ca40
namespace f4m_141d4ca40 {
class BSEventFlag;
namespace BSD3DResourceCreator {
struct CreationRequestPayload {
    uint64_t uiPayload[4];
};
struct Request {
    int32_t RequestId;
    BSEventFlag* pEventToSignal;
    Request* pNext;
    CreationRequestPayload Payload;
};
}  // namespace BSD3DResourceCreator
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141d4ca40
template <>
ObjQueueBase<
    PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>,
    BSD3DResourceCreator::Request,
    4096,
    1>::ObjQueueBase() {
    for (uint32_t i = 0; i < 4096; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_141d4ca40

// @f4 0x141d4cbe0
namespace f4m_141d4cbe0 {
namespace BSD3DResourceCreator {
struct ResourceToEscalatePriority {
    int32_t ResourceId;
    const void* pBuffer;
};
}  // namespace BSD3DResourceCreator
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141d4cbe0
template <>
ObjQueueBase<
    PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>,
    BSD3DResourceCreator::ResourceToEscalatePriority,
    32,
    1>::ObjQueueBase() {
    for (uint32_t i = 0; i < 32; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_141d4cbe0

// @f4 0x141d4cdc0
namespace f4m_141d4cdc0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* FUN_141d4cdc0();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141d4cdc0()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}
}   // namespace f4m_141d4cdc0

// @f4 0x141d4ce00
namespace f4m_141d4ce00 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* FUN_141d4ce00();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141d4ce00()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace f4m_141d4ce00

// @f4 0x141d4ce40
namespace f4m_141d4ce40 {
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage40000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x40000);
    fields[65536] = 0;
    fields[65568] = 0;
    return fields;
}
}   // namespace f4m_141d4ce40

// @f4 0x141d4cec0
namespace f4m_141d4cec0 {
// src: RTTI (??_7?$TLockingUserPool@$0EA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e3b0d8, the vtable installed here).
extern const void* const DAT_142e3b0d8;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by FUN_141b1be00.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void FUN_141b1be00(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d4cec0 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d4cec0* FUN_141d4cec0(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x40-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d4cec0* LockingUserPool_141d4cec0::FUN_141d4cec0(void* a_owner, uint32_t a_flags)
{
	FUN_141b1be00(this, a_owner, 0x40, a_flags);
	m_vtable = &DAT_142e3b0d8;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d4cec0

// @f4 0x141d4cf00
namespace f4m_141d4cf00 {
// src: RTTI (??_7?$TLockingUserPool@$0FA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e3b0e8, the vtable installed here).
extern const void* const DAT_142e3b0e8;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by FUN_141b1be00.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void FUN_141b1be00(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x50, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d4cf00 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d4cf00* FUN_141d4cf00(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x50-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d4cf00* LockingUserPool_141d4cf00::FUN_141d4cf00(void* a_owner, uint32_t a_flags)
{
	FUN_141b1be00(this, a_owner, 0x50, a_flags);
	m_vtable = &DAT_142e3b0e8;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d4cf00

// @f4 0x141d4cf40
namespace f4m_141d4cf40 {
// src: RTTI (??_7?$TLockingUserPool@$0FI@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e3b138, the vtable installed here).
extern const void* const DAT_142e3b138;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by FUN_141b1be00.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void FUN_141b1be00(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d4cf40 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d4cf40* FUN_141d4cf40(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x58-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d4cf40* LockingUserPool_141d4cf40::FUN_141d4cf40(void* a_owner, uint32_t a_flags)
{
	FUN_141b1be00(this, a_owner, 0x58, a_flags);
	m_vtable = &DAT_142e3b138;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d4cf40

// @f4 0x141d4cf80
namespace f4m_141d4cf80 {
class BSSmallBlockAllocator;

// src: reasoned name for the small-block allocator owned by the memory manager.
extern BSSmallBlockAllocator* DAT_1438ccdb0;

namespace BSSmallBlockAllocatorUtil {
struct BlockPage;
}

namespace {
// src: PC_PDB_2019 0x141d4cf80 (pool type and layout).
struct StoreBlockAlloc {
    typedef void* (*DeletingDestructor)(StoreBlockAlloc* pool, unsigned int flags);

    void* FUN_141d4da80();

    // src: reasoned names for the user pool's state and locking word.
    const DeletingDestructor* dispatchTable;
    BSSmallBlockAllocator* allocator;
    BSSmallBlockAllocatorUtil::BlockPage* activePages;
    BSSmallBlockAllocatorUtil::BlockPage* sparePages;
    void* freeBlocks;
    size_t blockSize;
    unsigned int poolID;
    unsigned int blocksInUse;
    unsigned int lockCount;
};

struct StoreBlock;

// src: PC_PDB_2019 type names. Members describe the links used by each index.
struct AddrAccessNode {
    StoreBlock* parent;
    StoreBlock* left;
    StoreBlock* right;
    bool red;
};

struct FreeAccessNode {
    StoreBlock* parent;
    StoreBlock* left;
    StoreBlock* right;
    bool red;
};

struct StoreBlock : AddrAccessNode, FreeAccessNode {
    StoreBlock* previous;
    StoreBlock* next;
    unsigned int offset;
    unsigned int size;
};

// src: reasoned names for the address index and its highest-address block.
struct StoreBlockTree {
    void FUN_141d4ecc0(StoreBlock* block, bool& inserted);
    StoreBlock* root;
};

struct FreeBlockTree {
    StoreBlock* root;
    StoreBlock* smallestBlock;
};
}

// src: RTTI for the locking pool's dispatch table.
extern const StoreBlockAlloc::DeletingDestructor DAT_142e3b138;

// src: reasoned names from the device assignment, wait and buffer creation.
extern ID3D11Device* DAT_14609bf88;
extern ID3D11Device* DAT_146542b90;
extern volatile unsigned int DAT_14609bfa0;

// src: PC_PDB_2019 0x141d4cf80
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        BufferAllocator();

        class D3DBufferHeap {
        public:
            D3DBufferHeap();  // src: PC_PDB_2019 0x141d4d150
            ~D3DBufferHeap(); // src: PC_PDB_2019 0x141d4d360
            void FUN_141d4ef70(StoreBlock* freeBlock);

            // src: reasoned names for the size bins, allocator, block index and backing buffer.
            FreeBlockTree freeBlockBins[16];
            StoreBlockAlloc* blockAllocator;
            size_t allocatedBytes;
            StoreBlockTree blocksByAddress;
            StoreBlock* lastBlock;
            ID3D11Buffer* buffer;
            size_t bufferSize;
        };

    private:
        // src: PC_PDB_2019 0x141d4cf80
        D3DBufferHeap HeapA[8];
        StoreBlockAlloc StoreBlockAllocator;
        unsigned int CurrAllocHeap;
        unsigned int HeapsInUse;
    };
};

static_assert(sizeof(StoreBlock) == 88, "Store block size");
static_assert(sizeof(StoreBlockAlloc) == 64, "Store block allocator size");
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap) == 304, "Buffer heap size");
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator) == 2504, "Buffer allocator size");

namespace {
// src: reasoned name for the initial backing buffer capacity.
const unsigned int heapSize = 128 * 1024 * 1024;
}

extern "C" void FUN_141b1be00(StoreBlockAlloc* pool, BSSmallBlockAllocator* allocator, size_t blockSize,
                            unsigned int poolID);

// src: PC_PDB_2019 0x141d4cf80
BSD3DResourceCreator::BufferAllocator::BufferAllocator()
{
    StoreBlockAlloc* pool = &StoreBlockAllocator;
    MemoryManager::Instance();

    // src: reasoned name for the small-block allocator's pool identifier.
    const unsigned int poolID = 93;
    FUN_141b1be00(pool, DAT_1438ccdb0, sizeof(StoreBlock), poolID);
    // Q14: This layout view exposes the dispatch slot installed by the locking pool.
    pool->dispatchTable = &DAT_142e3b138;
    const unsigned int initialOffset = 0;
    pool->lockCount = initialOffset;
    CurrAllocHeap = initialOffset;
    HeapsInUse = 1;

    D3DBufferHeap* heap = HeapA;
    while (heap != HeapA + sizeof(HeapA) / sizeof(HeapA[0])) {
        heap->blockAllocator = pool;
        StoreBlock* newBlock = static_cast<StoreBlock*>(pool->FUN_141d4da80());
        heap->lastBlock = newBlock;
        newBlock->size = heapSize;
        heap->lastBlock->offset = initialOffset;
        StoreBlock* block = heap->lastBlock;
        bool inserted;
        heap->blocksByAddress.FUN_141d4ecc0(block, inserted);
        StoreBlock* lastBlock = heap->lastBlock;
        if (block->offset > lastBlock->offset)
            heap->lastBlock = block;
        heap->FUN_141d4ef70(heap->lastBlock);
        ++heap;
    }

    DAT_146542b90 = DAT_14609bf88;
    const D3D11_BUFFER_DESC desc = {
        heapSize,
        D3D11_USAGE_DEFAULT,
        D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS,
        0,
        D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS,
        0,
    };
    unsigned int pending = DAT_14609bfa0;
    while (pending != 0) {
        Sleep(1);
        pending = DAT_14609bfa0;
    }
    DAT_146542b90->CreateBuffer(&desc, nullptr, &HeapA[0].buffer);
}
}   // namespace f4m_141d4cf80
