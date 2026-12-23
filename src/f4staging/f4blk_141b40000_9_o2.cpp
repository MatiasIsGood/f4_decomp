// src/f4staging/f4blk_141b40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x141b49050
namespace f4m_141b49050 {
struct TaggedRBNode_141b49050 {
    TaggedRBNode_141b49050* left;
    TaggedRBNode_141b49050* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode_141b49050* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b49050*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b49050* p) {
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

extern void FUN_141b49770(TaggedRBNode_141b49050*& root, TaggedRBNode_141b49050* node);

static inline void RotateInline(TaggedRBNode_141b49050*& root, TaggedRBNode_141b49050* node) {
    TaggedRBNode_141b49050* y = node->left;
    TaggedRBNode_141b49050* p = node->GetParent();
    TaggedRBNode_141b49050* yl = y->right;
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
bool FixupTaggedRBDeleteRight_141b49050(TaggedRBNode_141b49050*& root, TaggedRBNode_141b49050*& x, TaggedRBNode_141b49050*& xParent) {
    TaggedRBNode_141b49050* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141b49050* wl = w->right;
    TaggedRBNode_141b49050* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141b49770(root, w);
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
}   // namespace f4m_141b49050

// @f4 0x141b49200
namespace f4m_141b49200 {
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

bool FUN_141b49200(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_141b49200

// @f4 0x141b49340
namespace f4m_141b49340 {
struct Node_141b49340
{
    Node_141b49340* unk00;              
    Node_141b49340* unk08;              
    uint64_t unk10;                     
    uintptr_t link;                     
};

static inline bool invertedBit_141b49340(Node_141b49340* node)
{
    uint8_t bits = (uint8_t)node->link;
    uint8_t inverted = (uint8_t)~bits;
    return (inverted & 1) != 0;
}

static inline Node_141b49340* parentOf_141b49340(Node_141b49340* node)
{
    return (Node_141b49340*)(node->link & ~(uintptr_t)1);
}

static inline void setParent_141b49340(Node_141b49340* node, Node_141b49340* parent)
{
    node->link = (node->link & 1) | (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141b49340
bool FUN_141b49340(Node_141b49340** root, Node_141b49340** a, Node_141b49340** b, Node_141b49340* node)
{
    Node_141b49340* right = node->unk08;
    if (right != 0 && invertedBit_141b49340(right))
    {
        Node_141b49340* first = *b;
        first->link |= 1;
        right->link |= 1;
        Node_141b49340* p = parentOf_141b49340(node);
        *b = p;
        if (p == 0)
            return true;
        *a = node;
        node->link &= ~(uintptr_t)1;
        return (*b)->link & 1;
    }

    Node_141b49340* cur = *b;
    Node_141b49340* next = cur->unk08;
    if (*a == next)
    {
        Node_141b49340* carry = next->unk00;
        uintptr_t bits = cur->link;
        next->unk00 = cur;
        setParent_141b49340(cur, next);
        Node_141b49340* p = (Node_141b49340*)(bits & ~(uintptr_t)1);
        cur->unk08 = carry;
        if (carry != 0)
            setParent_141b49340(carry, cur);
        if (p == 0)
            *root = next;
        else if (p->unk00 == cur)
            p->unk00 = next;
        else
            p->unk08 = next;
        setParent_141b49340(next, p);
        Node_141b49340* oldA = *a;
        Node_141b49340* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    Node_141b49340* last = *b;
    last->link |= 1;
    uintptr_t pv = node->link & ~(uintptr_t)1;
    (&node->link)[0] = pv;
    Node_141b49340* left = (&node->unk00)[0];
    Node_141b49340* p = (Node_141b49340*)(pv & ~(uintptr_t)1);
    Node_141b49340* pAgain = (Node_141b49340*)((&node->link)[0] & ~(uintptr_t)1);
    Node_141b49340* inner = left->unk08;
    left->unk08 = node;
    setParent_141b49340(node, left);
    node->unk00 = inner;
    if (inner != 0)
        setParent_141b49340(inner, node);
    if (p == 0)
    {
        *root = left;
        setParent_141b49340(left, pAgain);
        return true;
    }
    if (p->unk08 == node)
    {
        p->unk08 = left;
        setParent_141b49340(left, p);
        return true;
    }
    p->unk00 = left;
    setParent_141b49340(left, p);
    return true;
}
}   // namespace f4m_141b49340

// @f4 0x141b49480
namespace f4m_141b49480 {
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

bool FUN_141b49480(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_141b49480

// @f4 0x141b495c0
namespace f4m_141b495c0 {
struct Node_141b495c0
{
    Node_141b495c0* left;
    Node_141b495c0* right;
    uint64_t unk10;
    union
    {
        uintptr_t parent;
        uint8_t flag;
    };
};

static inline void SetParent_141b495c0(Node_141b495c0* node, Node_141b495c0* parent)
{
    node->parent &= 1;
    node->parent |= (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141b495c0
bool FUN_141b495c0(Node_141b495c0** result, Node_141b495c0** second, Node_141b495c0** root, Node_141b495c0* node)
{
    Node_141b495c0* left = node->left;
    if (left != 0 && ((uint8_t)~left->flag & 1))
    {
        (*root)->parent |= 1;
        left->parent |= 1;
        uintptr_t parentBits = node->parent & ~(uintptr_t)1;
        *root = (Node_141b495c0*)parentBits;
        if (parentBits == 0)
            return true;
        *second = node;
        node->parent &= ~(uintptr_t)1;
        return (*root)->parent & 1;
    }

    Node_141b495c0* currentRoot = *root;
    Node_141b495c0* rootLeft = currentRoot->left;
    if (*second == rootLeft)
    {
        Node_141b495c0* pivot = rootLeft;
        Node_141b495c0* pivotNext = pivot->right;
        uintptr_t oldParent = currentRoot->parent;
        pivot->right = currentRoot;
        SetParent_141b495c0(currentRoot, pivot);
        oldParent &= ~(uintptr_t)1;
        currentRoot->left = pivotNext;
        if (pivotNext != 0)
            SetParent_141b495c0(pivotNext, currentRoot);
        if (oldParent == 0)
            *result = pivot;
        else if (((Node_141b495c0*)oldParent)->right == currentRoot)
            ((Node_141b495c0*)oldParent)->right = pivot;
        else
            ((Node_141b495c0*)oldParent)->left = pivot;
        SetParent_141b495c0(pivot, (Node_141b495c0*)oldParent);

        Node_141b495c0* savedSecond = *second;
        Node_141b495c0* savedRoot = *root;
        *root = savedSecond;
        *second = savedRoot;
    }

    (*root)->parent |= 1;
    uintptr_t pv = node->parent & ~(uintptr_t)1;
    (&node->parent)[0] = pv;
    Node_141b495c0* child = (&node->right)[0];
    uintptr_t parentBits = pv & ~(uintptr_t)1;
    Node_141b495c0* parentAgain = (Node_141b495c0*)((&node->parent)[0] & ~(uintptr_t)1);
    Node_141b495c0* childLeft = child->left;
    child->left = node;
    SetParent_141b495c0(node, child);
    node->right = childLeft;
    if (childLeft != 0)
        SetParent_141b495c0(childLeft, node);

    if (parentBits == 0)
    {
        *result = child;
        SetParent_141b495c0(child, parentAgain);
        return true;
    }
    if (((Node_141b495c0*)parentBits)->left == node)
    {
        ((Node_141b495c0*)parentBits)->left = child;
        SetParent_141b495c0(child, (Node_141b495c0*)parentBits);
        return true;
    }
    ((Node_141b495c0*)parentBits)->right = child;
    SetParent_141b495c0(child, (Node_141b495c0*)parentBits);
    return true;
}
}   // namespace f4m_141b495c0

// @f4 0x141b49700
namespace f4m_141b49700 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt38(uintptr_t* root, uintptr_t* node) {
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
}   // namespace f4m_141b49700

// @f4 0x141b49770
namespace f4m_141b49770 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* right;
    void* value;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void FUN_141b49770(Tree* tree, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* parent = node->Parent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!parent)
        tree->root = pivot;
    else if (parent->left == node)
        parent->left = pivot;
    else
        parent->right = pivot;
    pivot->SetParent(parent);
}
}   // namespace f4m_141b49770

// @f4 0x141b497d0
namespace f4m_141b497d0 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38(uintptr_t* root, uintptr_t* node) {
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
}   // namespace f4m_141b497d0

// @f4 0x141b49840
namespace f4m_141b49840 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt18(uintptr_t* root, uintptr_t* node) {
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
}   // namespace f4m_141b49840

// @f4 0x141b498a0
namespace f4m_141b498a0 {
struct KeyObj_141b498a0 { void* pData; };
extern "C" void FUN_141b41d70(KeyObj_141b498a0* dst, const KeyObj_141b498a0* src);

struct ScatterEntry_141b498a0;
extern "C" void FUN_141b4ae90(ScatterEntry_141b498a0* dst, ScatterEntry_141b498a0* next, const KeyObj_141b498a0* key, const uint32_t* value);

struct ScatterEntry_141b498a0 {
    KeyObj_141b498a0 key;
    uint32_t value;
    ScatterEntry_141b498a0* next;
    __forceinline ScatterEntry_141b498a0(ScatterEntry_141b498a0* nextEntry, const KeyObj_141b498a0& newKey, const uint32_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_141b498a0;
extern ScatterEntry_141b498a0* FUN_141b4baa0(ScatterTable_141b498a0* table, ScatterEntry_141b498a0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141b498a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141b498a0* sentinel;
    int SetAtIfNotPresent(ScatterEntry_141b498a0* entries, uint32_t hash, const KeyObj_141b498a0* key, const uint32_t* value, uint32_t* prevVal);
};

// src: PC_PDB_2019 0x141b498a0
int ScatterTable_141b498a0::SetAtIfNotPresent(ScatterEntry_141b498a0* entries, uint32_t hash, const KeyObj_141b498a0* key, const uint32_t* value, uint32_t* prevVal) {
    int result = 0;
    if (entries) {
        ScatterEntry_141b498a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141b498a0(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141b498a0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    *prevVal = cur->value;
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141b498a0* freeEntry = FUN_141b4baa0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141b498a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_141b4ae90(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141b498a0), entry, sizeof(ScatterEntry_141b498a0));
                        home->next = freeEntry;
                        FUN_141b4ae90(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141b498a0

// @f4 0x141b49a10
namespace f4m_141b49a10 {
void FUN_141b10830(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_141b49a10
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int FUN_141b498a0(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void FUN_141b4c7d0();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool FUN_141b49a10(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_141b49a10::FUN_141b49a10(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = FUN_141b498a0(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        FUN_141b4c7d0();
        result = FUN_141b498a0(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_141b49a10

// @f4 0x141b49b60
namespace f4m_141b49b60 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8_141b49b60(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace f4m_141b49b60

// @f4 0x141b49b90
namespace f4m_141b49b90 {
extern void* FUN_141b41d70(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner_141b49b90(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    FUN_141b41d70(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace f4m_141b49b90

// @f4 0x141b49c10
namespace f4m_141b49c10 {
void FUN_141b49c30(void* apThis);

void* FUN_141b49c10(void* apThis)
{
	FUN_141b49c30(apThis);
	return apThis;
}
}   // namespace f4m_141b49c10

// @f4 0x141b49c30
namespace f4m_141b49c30 {
class BSEventFlag;
class BSSystemFile;
namespace BSSystemFileStreamer {
struct ControlRequestTreeNode {
    void* pLeft;
    void* pRight;
    void** ppRoot;
    uint64_t uiParentAndBlack;
};
struct ControlRequest {
    ControlRequestTreeNode TRPrio;
    ControlRequestTreeNode TRFile;
    BSEventFlag* pEventFlag;
    uint64_t uiSize;
    uint64_t uiOffset;
    ControlRequest* pLeft;
    ControlRequest* pRight;
    const BSSystemFile* pFile;
    volatile uint32_t* puiSignal;
    uint64_t* puiRead;
    void* pDest;
    uint32_t uiID;
    uint32_t uiPriority;
    uint32_t ArrivalID;
    bool bCache;
    bool bFileTreeNode;
};
}  // namespace BSSystemFileStreamer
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

// src: PC_PDB_2019 0x141b49c30
template <>
ObjQueueBase<
    PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>,
    BSSystemFileStreamer::ControlRequest,
    8192,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 8192; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_141b49c30

// @f4 0x141b49de0
namespace f4m_141b49de0 {
class BSSystemFile;
namespace BSSystemFileStreamer {
struct Entry;
struct ControlRequest;
struct PhysicalRequest {
    uint64_t uiOffset;
    const BSSystemFile* pFile;
    Entry* pEntry;
    ControlRequest* pReq;
    uint32_t uiID;
};
}  // namespace BSSystemFileStreamer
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

// src: PC_PDB_2019 0x141b49de0
template <>
ObjQueueBase<
    PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>,
    BSSystemFileStreamer::PhysicalRequest,
    4,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 4; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_141b49de0

// @f4 0x141b49fc0
namespace f4m_141b49fc0 {
void FUN_141b49de0(void* apThis);

void* FUN_141b49fc0(void* apThis)
{
	FUN_141b49de0(apThis);
	return apThis;
}
}   // namespace f4m_141b49fc0

// @f4 0x141b49fe0
namespace f4m_141b49fe0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t count20080;
    char unknown20084[0x7c];
    uint32_t count20100;
    char unknown20104[0x7c];
    uint32_t count20180;

    Buffers* FUN_141b49fe0();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141b49fe0()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}
}   // namespace f4m_141b49fe0
