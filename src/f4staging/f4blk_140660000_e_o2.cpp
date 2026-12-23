// src/f4staging/f4blk_140660000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x14066e070
namespace f4m_14066e070 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_14066e070(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_14066e070(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_14066e070(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_140670ec0(void* extra, StatefulObject* object);
uint32_t FUN_140671370(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d434c;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_14066e070(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d434c && TryAcquire_14066e070(object)) {
            StatefulObject* current = objects->data[i];
            FUN_140670ec0(context->extra, current);
            result = FUN_140671370(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_14066e070

// @f4 0x14066e160
namespace f4m_14066e160 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_14066e160(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_14066e160

// @f4 0x14066e1d0
namespace f4m_14066e1d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_1400f18b0(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_14066e1d0(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_1400f18b0(sink->target, node, index);
    }
}
}   // namespace f4m_14066e1d0

// @f4 0x14066e2c0
namespace f4m_14066e2c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_1400f1b80(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_14066e2c0(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_1400f1b80(sink->target, node, index);
    }
}
}   // namespace f4m_14066e2c0

// @f4 0x14066e3b0
namespace f4m_14066e3b0 {
// A red-black tree node: the parent pointer and the colour share one word (bit 0 set = black).
struct TreeNode {
    void* unk00;
    void* unk08;
    TreeNode* left;         // 10
    TreeNode* right;        // 18
    void* unk20;
    uintptr_t parentColor;  // 28

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentColor & ~static_cast<uintptr_t>(1)); }
    void SetParent(TreeNode* parent)
    {
        parentColor &= 1;
        parentColor |= reinterpret_cast<uintptr_t>(parent);
    }
    bool IsBlack() const { return (parentColor & 1) != 0; }
    bool IsRed() const { return !IsBlack(); }
    void SetBlack() { parentColor |= 1; }
    void SetRed() { parentColor &= ~static_cast<uintptr_t>(1); }
    void SetColor(bool black) { parentColor = black ? (parentColor | 1) : (parentColor & ~static_cast<uintptr_t>(1)); }
};

struct RBTree {
    TreeNode* root;

    void RotateLeft(TreeNode* node)
    {
        TreeNode* pivot = node->right;
        TreeNode* parent = node->GetParent();
        TreeNode* inner = pivot->left;
        pivot->left = node;
        node->SetParent(pivot);
        node->right = inner;
        if (inner)
            inner->SetParent(node);
        if (!parent)
            root = pivot;
        else if (parent->left == node)
            parent->left = pivot;
        else
            parent->right = pivot;
        pivot->SetParent(parent);
    }

    void FUN_14066e8d0(TreeNode* node);  // rotate left
    void FUN_14066e940(TreeNode* node);  // rotate right
    bool FUN_14066e3b0(TreeNode** node, TreeNode** parent);
};

// One step of the delete fixup when the node is its parent's left child; returns true once balanced.
bool RBTree::FUN_14066e3b0(TreeNode** node, TreeNode** parent)
{
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(*parent);
        sibling = (*parent)->right;
    }
    TreeNode* nearChild = sibling->left;
    TreeNode* farChild = sibling->right;
    bool done = false;
    if ((!nearChild || nearChild->IsBlack()) && (!farChild || farChild->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!farChild || farChild->IsBlack()) {
            nearChild->SetBlack();
            sibling->SetRed();
            FUN_14066e940(sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_14066e8d0(*parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_14066e3b0

// @f4 0x14066e4f0
namespace f4m_14066e4f0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_14066e8d0(TreeNode** root, TreeNode* node);
extern void FUN_14066e940(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool FUN_14066e4f0(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_14066e8d0(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        FUN_14066e940(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_14066e4f0

// @f4 0x14066e630
namespace f4m_14066e630 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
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

bool FUN_14066e630(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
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
}   // namespace f4m_14066e630

// @f4 0x14066e780
namespace f4m_14066e780 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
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

bool FUN_14066e780(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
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
}   // namespace f4m_14066e780

// @f4 0x14066e8d0
namespace f4m_14066e8d0 {
struct TaggedTreeNode14066e8d0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode14066e8d0* left;
    TaggedTreeNode14066e8d0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_14066e8d0(TaggedTreeNode14066e8d0*& root, TaggedTreeNode14066e8d0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode14066e8d0* pivot = node->right;
    TaggedTreeNode14066e8d0* parent = reinterpret_cast<TaggedTreeNode14066e8d0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode14066e8d0* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}
}   // namespace f4m_14066e8d0

// @f4 0x14066e940
namespace f4m_14066e940 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_14066e940(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace f4m_14066e940

// @f4 0x14066e9b0
namespace f4m_14066e9b0 {
struct Resource;
struct ResourceData;

struct ResourceDispatch
{
    std::aligned_storage<0x18, 8>::type resourceMethods;
    ResourceData* (*getData)(Resource* resource);
};

struct Resource
{
    const ResourceDispatch* dispatch;
};

struct ResourceView
{
    const void* dispatch;
    void* context;
    Resource* resource;
};

ResourceData* FUN_14066e9b0(const ResourceView* view)
{
    Resource* resource = view->resource;
    if (resource)
        return resource->dispatch->getData(resource);
    return 0;
}
}   // namespace f4m_14066e9b0

// @f4 0x14066e9d0
namespace f4m_14066e9d0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_14066e9d0();
};

// The part's value, or null when there is no part.
void* Owner::FUN_14066e9d0()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_14066e9d0

// @f4 0x14066e9f0
namespace f4m_14066e9f0 {
// Does nothing (an empty override or callback).
void FUN_14066e9f0()
{
}
}   // namespace f4m_14066e9f0

// @f4 0x14066ea00
namespace f4m_14066ea00 {
// Does nothing (an empty override or callback).
void FUN_14066ea00()
{
}
}   // namespace f4m_14066ea00

// @f4 0x14066ea10
namespace f4m_14066ea10 {
// Does nothing (an empty override or callback).
void FUN_14066ea10()
{
}
}   // namespace f4m_14066ea10

// @f4 0x14066ea20
namespace f4m_14066ea20 {
// Does nothing (an empty override or callback).
void FUN_14066ea20()
{
}
}   // namespace f4m_14066ea20

// @f4 0x14066ea30
namespace f4m_14066ea30 {
extern "C" void FUN_1406709f0(void* element);

// src: reasoned name — destroys the elements of a [begin, end) range of 0x88-byte objects.
void FUN_14066ea30(void* begin, void* end)
{
    if (begin == end)
        return;

    do
    {
        FUN_1406709f0(begin);
        begin = (uint8_t*)begin + 0x88;
    } while (begin != end);
}
}   // namespace f4m_14066ea30

// @f4 0x14066ea70
namespace f4m_14066ea70 {
extern "C" void FUN_1406709f0(void* self);

extern "C" void FUN_14066ea70(void* first, void* last)
{
    if (first == last) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(first);
    do {
        FUN_1406709f0(p);
        p += 0x88;
    } while (p != last);
}
}   // namespace f4m_14066ea70

// @f4 0x14066eb40
namespace f4m_14066eb40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14066eb40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14066eb40

// @f4 0x14066eb60
namespace f4m_14066eb60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14066eb60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14066eb60

// @f4 0x14066eb80
namespace f4m_14066eb80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14066eb80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14066eb80

// @f4 0x14066eba0
namespace f4m_14066eba0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_14066eba0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14066eba0

// @f4 0x14066ebe0
namespace f4m_14066ebe0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_14066ebe0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14066ebe0

// @f4 0x14066ed20
namespace f4m_14066ed20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14066ed20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14066ed20

// @f4 0x14066ed40
namespace f4m_14066ed40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14066ed40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14066ed40

// @f4 0x14066ed60
namespace f4m_14066ed60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14066ed60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14066ed60

// @f4 0x14066ed80
namespace f4m_14066ed80 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_14066ed80(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_14066ed80

// @f4 0x14066edb0
namespace f4m_14066edb0 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_14066edb0(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_14066edb0

// @f4 0x14066ee40
namespace f4m_14066ee40 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_14066ef20(void* p);
extern "C" uint8_t DAT_142cea5f8[];

struct _14066ee40_Derived;
extern "C" _14066ee40_Derived* DAT_1459de828;

struct _14066ee40_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _14066ee40_Base0() { FUN_141b6d0f0(this); }
};

struct _14066ee40_Base1 {
    uint8_t pad[0x10980];
    _14066ee40_Base1() { FUN_14066ef20(this); }
};

struct _14066ee40_Base2 {
    uint64_t val;
};

struct _14066ee40_Derived : public _14066ee40_Base0, public _14066ee40_Base1, public _14066ee40_Base2 {
    // src: reasoned name
    _14066ee40_Derived();
};

_14066ee40_Derived::_14066ee40_Derived() {
    _14066ee40_Base2* b = (_14066ee40_Base2*)((char*)this + 0x10a80);
    DAT_1459de828 = b ? (_14066ee40_Derived*)((char*)b - 0x10a80) : 0;
    vtbl = DAT_142cea5f8;
}
}   // namespace f4m_14066ee40

// @f4 0x14066eeb0
namespace f4m_14066eeb0 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_14066efe0(void* p);
extern "C" uint8_t DAT_142cea5c0[];

struct _14066eeb0_Derived;
extern "C" _14066eeb0_Derived* DAT_1458d08a0;

struct _14066eeb0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _14066eeb0_Base0() { FUN_141b6d0f0(this); }
};

struct _14066eeb0_Base1 {
    uint8_t pad[0x11980];
    _14066eeb0_Base1() { FUN_14066efe0(this); }
};

struct _14066eeb0_Base2 {
    uint64_t val;
};

struct _14066eeb0_Derived : public _14066eeb0_Base0, public _14066eeb0_Base1, public _14066eeb0_Base2 {
    // src: reasoned name
    _14066eeb0_Derived();
};

_14066eeb0_Derived::_14066eeb0_Derived() {
    _14066eeb0_Base2* b = (_14066eeb0_Base2*)((char*)this + 0x11a80);
    DAT_1458d08a0 = b ? (_14066eeb0_Derived*)((char*)b - 0x11a80) : 0;
    vtbl = DAT_142cea5c0;
}
}   // namespace f4m_14066eeb0

// @f4 0x14066ef20
namespace f4m_14066ef20 {
// addr: 0x14066ef20
// src: PC_PDB_2019 0x14066ef20
// src: public symbol name, PC_PDB_2019 0x14066ef20

void* FUN_141b7db90(uint32_t size);

// BSTAtomicValue
struct AtomicValue_14066ef20
{
    AtomicValue_14066ef20(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_14066ef20& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// BSResource::REntryCache
struct EntryCache_14066ef20
{
    void Init()
    {
        lock = AtomicValue_14066ef20(0);
        void* mem = FUN_141b7db90(0x200);
        capacity = 0x40;
        tombstones = 0;
        count = 0;
        buckets = mem;
        growAt = 0x10;
        reserved = 0;
        memset(mem, 0, 0x200);
    }

    AtomicValue_14066ef20 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

// BSResource::Streamer
struct Streamer_14066ef20
{
    Streamer_14066ef20* FUN_14066f6b0();
    uint8_t pad[0x10500];
};

// BSResource::EntryQueue
struct EntryQueue_14066ef20
{
    void Init() { uiLock = 0; pHead = 0; ppTail = &pHead; }

    uint32_t uiLock;
    void* pHead;
    void** ppTail;
};

// BSResource::EntryDBBase
struct EntryDBBase_14066ef20
{
    EntryDBBase_14066ef20* FUN_14066ef20();

    void* pHead;                    // 0x00
    uint32_t uiSize;                // 0x08
    bool bFlag;                     // 0x0c
    uint8_t pad0d[0x80 - 0x0d];
    EntryCache_14066ef20 cache;     // 0x80
    uint8_t pada8[0x100 - 0xa8];
    Streamer_14066ef20 streamer;    // 0x100
    EntryQueue_14066ef20 queues[32]; // 0x10600
    uint32_t uiQueueIndex;          // 0x10900
};

EntryDBBase_14066ef20* EntryDBBase_14066ef20::FUN_14066ef20()
{
    uiSize = 8;
    pHead = 0;
    bFlag = false;
    cache.Init();
    streamer.FUN_14066f6b0();
    for (int i = 31, j = 0; i >= 0; --i, ++j)
        queues[j].Init();
    uiQueueIndex = 0;
    return this;
}
}   // namespace f4m_14066ef20

// @f4 0x14066efe0
namespace f4m_14066efe0 {
struct AtomicValue
{
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct QueueNode;

struct NodeList
{
    uint32_t count;
    uint32_t unk04;
    QueueNode* head;
    QueueNode** tail;

    void Init()
    {
        count = 0;
        head = 0;
        tail = &head;
    }
};

void* FUN_141b7db90(uint32_t size);
void FUN_14066f7a0(void* tables);

struct TaskQueue
{
    void* unk00;
    uint32_t unk08;
    bool unk0C;
    uint8_t unk0D;
    uint16_t unk0E;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    AtomicValue lock;
    uint32_t unk84;
    void** slots;
    uint32_t capacity;
    uint32_t unk94;
    uint32_t used;
    uint32_t growBy;
    uint32_t unkA0;

    TaskQueue* FUN_14066efe0();
};

TaskQueue* TaskQueue::FUN_14066efe0()
{
    unk00 = 0;
    unk08 = 8;
    unk0C = false;
    lock = AtomicValue(0);
    void** memory = static_cast<void**>(FUN_141b7db90(0x200));
    capacity = 0x40;
    unk94 = 0;
    used = 0;
    slots = memory;
    growBy = 0x10;
    unkA0 = 0;
    memset(memory, 0, 0x200);
    FUN_14066f7a0(reinterpret_cast<uint8_t*>(this) + 0x100);
    NodeList* lists = reinterpret_cast<NodeList*>(reinterpret_cast<uint8_t*>(this) + 0x11600);
    int remaining = 31;
    int i = 0;
    do
    {
        lists[i].Init();
        ++i;
    } while (--remaining >= 0);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x11900) = 0;
    return this;
}
}   // namespace f4m_14066efe0
