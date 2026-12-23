// src/f4staging/f4blk_1427b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1427b7310
namespace f4m_1427b7310 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28_1427b7310(const uintptr_t* node) {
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
}   // namespace f4m_1427b7310

// @f4 0x1427b7380
namespace f4m_1427b7380 {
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

void FUN_140005de0(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_1427b7380(SlotRing* ring, NodeSink* sink)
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
        FUN_140005de0(sink->target, node, index);
    }
}
}   // namespace f4m_1427b7380

// @f4 0x1427b7470
namespace f4m_1427b7470 {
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

extern void FUN_1427b7a00(TreeNode** root, TreeNode* node);
extern void FUN_1427b7990(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool FUN_1427b7470(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_1427b7a00(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_1427b7990(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1427b7470

// @f4 0x1427b75b0
namespace f4m_1427b75b0 {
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

extern void FUN_1427b7990(TreeNode** root, TreeNode* node);
extern void FUN_1427b7a00(TreeNode** root, TreeNode* node);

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
bool FUN_1427b75b0(TreeNode** root, TreeNode** node, TreeNode** parent)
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
            FUN_1427b7990(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        FUN_1427b7a00(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1427b75b0

// @f4 0x1427b76f0
namespace f4m_1427b76f0 {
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

bool FUN_1427b76f0(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_1427b76f0

// @f4 0x1427b7840
namespace f4m_1427b7840 {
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

bool FUN_1427b7840(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_1427b7840

// @f4 0x1427b7990
namespace f4m_1427b7990 {
struct TaggedTreeNo1427b7990 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNo1427b7990* left;
    TaggedTreeNo1427b7990* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1427b7990(TaggedTreeNo1427b7990*& root, TaggedTreeNo1427b7990* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNo1427b7990* pivot = node->right;
    TaggedTreeNo1427b7990* parent = reinterpret_cast<TaggedTreeNo1427b7990*>(node->parentAndColor & ~colorMask);
    TaggedTreeNo1427b7990* middle = pivot->left;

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
}   // namespace f4m_1427b7990

// @f4 0x1427b7a00
namespace f4m_1427b7a00 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_1427b7a00(uintptr_t* root, uintptr_t* node) {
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
}   // namespace f4m_1427b7a00

// @f4 0x1427b7a70
namespace f4m_1427b7a70 {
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

    void* FUN_1427b7a70();
};

// The part's value, or null when there is no part.
void* Owner::FUN_1427b7a70()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1427b7a70

// @f4 0x1427b7a90
namespace f4m_1427b7a90 {
void* FUN_1427b7a90(void* self) {
    return self;
}
}   // namespace f4m_1427b7a90

// @f4 0x1427b7aa0
namespace f4m_1427b7aa0 {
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

void* FUN_1427b7aa0(void* apArg1)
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
}   // namespace f4m_1427b7aa0

// @f4 0x1427b7b50
namespace f4m_1427b7b50 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_1427b7b50(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1427b7b50

// @f4 0x1427b7bb0
namespace f4m_1427b7bb0 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_1427b7c20(void* p);
extern "C" uint8_t DAT_1430837b8[];

struct _1427b7bb0_Derived;
extern "C" _1427b7bb0_Derived* DAT_145975e20;

struct _1427b7bb0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1427b7bb0_Base0() { FUN_141b6d0f0(this); }
};

struct _1427b7bb0_Base1 {
    uint8_t pad[0x2980];
    _1427b7bb0_Base1() { FUN_1427b7c20(this); }
};

struct _1427b7bb0_Base2 {
    uint64_t val;
};

struct _1427b7bb0_Derived : public _1427b7bb0_Base0, public _1427b7bb0_Base1, public _1427b7bb0_Base2 {
    // src: reasoned name
    _1427b7bb0_Derived();
};

_1427b7bb0_Derived::_1427b7bb0_Derived() {
    _1427b7bb0_Base2* b = (_1427b7bb0_Base2*)((char*)this + 0x2a80);
    DAT_145975e20 = b ? (_1427b7bb0_Derived*)((char*)b - 0x2a80) : 0;
    vtbl = DAT_1430837b8;
}
}   // namespace f4m_1427b7bb0

// @f4 0x1427b7c20
namespace f4m_1427b7c20 {
extern "C" {
void* FUN_141b7db90(uint64_t size);
void* FUN_142936d38(void* dst, int val, uint64_t size);
void FUN_1427b7fe0(void* streamer);
}

namespace BSResource {

struct VolInt_1427b7c20 {
    volatile uint32_t v;
    explicit VolInt_1427b7c20(uint32_t x) : v(x) {}
};

struct Queue_1427b7c20 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_1427b7c20() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_1427b7c20 {
    VolInt_1427b7c20 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_1427b7c20() : kLock(VolInt_1427b7c20(0).v) {
        void* tbl = FUN_141b7db90(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        FUN_142936d38(tbl, 0, 0x200);
    }
};

struct Streamer_1427b7c20 {
    uint8_t raw[0x2500];
    Streamer_1427b7c20() { FUN_1427b7fe0(this); }
};

struct EntryDBBase_1427b7c20 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_1427b7c20 kCache;
    uint8_t padA8[0x58];
    Streamer_1427b7c20 kStreamer;
    Queue_1427b7c20 aQueues[32];
    uint32_t uiCur;

    EntryDBBase_1427b7c20();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x1427b7c20
EntryDBBase_1427b7c20::EntryDBBase_1427b7c20()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_1427b7c20

// @f4 0x1427b7d00
namespace f4m_1427b7d00 {
void FUN_1427b7d20(void* apThis);

void* FUN_1427b7d00(void* apThis)
{
	FUN_1427b7d20(apThis);
	return apThis;
}
}   // namespace f4m_1427b7d00

// @f4 0x1427b7d20
namespace f4m_1427b7d20 {
namespace VisibilityStreaming {

struct StreamRequest {
    unsigned __int64 keyHigh, keyLow;
    StreamRequest *left, *right, **root;
    unsigned __int64 parentAndBlack;
    StreamRequest** tableSlot;
    void* entry;
    StreamRequest() : keyHigh(-1), keyLow(-1), left(0), right(0), root(0),
        parentAndBlack(0), tableSlot(0), entry(0) {}
};

struct PointerQueue {
    StreamRequest* entries[128];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    PointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_1427b8a50(PointerQueue*, StreamRequest*);

struct VisibilityRequestQueue {
    StreamRequest storage[64];
    PointerQueue queued;
    PointerQueue free;

    VisibilityRequestQueue();
};

// src: INFERRED fixed storage and paired producer-consumer queues
VisibilityRequestQueue::VisibilityRequestQueue() {
    for (unsigned i = 0; i < 64; ++i)
        FUN_1427b8a50(&free, &storage[i]);
}

}
}   // namespace f4m_1427b7d20

// @f4 0x1427b7f30
namespace f4m_1427b7f30 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* FUN_1427b7f30(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_1427b7f30

// @f4 0x1427b7f70
namespace f4m_1427b7f70 {
void* FUN_141b7db90(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable1427b7f70 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable1427b7f70();
};

SlotTable1427b7f70::SlotTable1427b7f70()
    : counter(CounterInit(0))
{
    slots = (void**)FUN_141b7db90(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_1427b7f70

// @f4 0x1427b7fe0
namespace f4m_1427b7fe0 {
// One eight-byte slot of the element arrays.  src: reasoned name
struct Element {
    void* data; // +0x00
};

// An array entry: a key word and the element it owns.  src: reasoned name
struct Entry {
    uint64_t key;  // +0x00
    Element value; // +0x08
};

// A pair of handles, -1 while unset.  src: reasoned name
struct HandlePair {
    int64_t first;  // +0x00
    int64_t second; // +0x08
};

// The object being initialised.  src: reasoned name
struct BigObject {
    uint8_t buffer[0x400]; // +0x0000
    uint8_t sub[0x400];    // +0x0400
    uint8_t gap0800[0x2000 - 0x800];
    Entry entries[64];   // +0x2000
    uint32_t field2400;  // +0x2400
    uint8_t pad2404[0x2440 - 0x2404];
    HandlePair handles; // +0x2440
    void* list0;        // +0x2450
    void* list1;        // +0x2458
    void* list2;        // +0x2460
    void* list3;        // +0x2468
    void* list4;        // +0x2470
    void* list5;        // +0x2478
    uint32_t field2480; // +0x2480
    uint8_t pad2484[4];
    void* field2488;  // +0x2488
    void* field2490;  // +0x2490
    void* classDesc;  // +0x2498
    uint32_t field24a0; // +0x24a0
};

// Initialises the array member at +0x400.  src: reasoned name
extern "C" void FUN_1427b7d20(void* array);

// Initialises one element.  src: reasoned name
extern "C" void FUN_141b41ca0(void* element);

// The class descriptor recorded at +0x2498.  src: reasoned name
extern "C" uint8_t DAT_1438c4290[];

// Builds the object: the two element arrays, the bookkeeping fields, the class
// descriptor and finally the zeroed buffer.  src: reasoned name
BigObject* InitBigObject(BigObject* self)
{
    FUN_1427b7d20(self->sub);

    Entry* entry = self->entries;
    int32_t i = 63;
    do {
        FUN_141b41ca0(&entry->value);
        ++entry;
    } while (--i >= 0);

    self->field2400 = 0;
    self->list0 = NULL;
    self->list1 = NULL;
    self->list2 = NULL;
    self->list3 = NULL;
    self->list4 = NULL;
    self->list5 = NULL;

    HandlePair* handles = &self->handles;
    handles->first = -1;
    handles->second = -1;

    self->classDesc = DAT_1438c4290;

    self->field2480 = 0;
    self->field2488 = NULL;
    self->field2490 = NULL;
    self->field24a0 = 0;

    self->handles.first = 0;
    self->handles.second = 0;

    memset(self->buffer, 0, sizeof(self->buffer));

    return self;
}
}   // namespace f4m_1427b7fe0
