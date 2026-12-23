// src/f4staging/f4blk_140360000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x140361000
namespace f4m_140361000 {
// An intrusive work item queued on a per-bucket list.  src: reasoned name (the
// list unlinks an item whose forward link lives at offset 0x18).
struct TaskItem {
    uint8_t reserved[0x18];
    TaskItem* next;
};

// One of the 128 locked buckets in the dispatch table.
struct TaskBucket {
    volatile long lock;
    uint32_t reserved;
    TaskItem* head;
    TaskItem** tail;
};

// The dispatch table: buckets followed by the round-robin bucket selector.
struct TaskQueue {
    TaskBucket buckets[128];
    volatile long selector;
};

// First field of the completion context is the object handed to the callback.
struct TaskContext {
    void* receiver;
};

extern "C" void FUN_1400f15a0(void* receiver, TaskItem* item, uint32_t index);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern "C" void FUN_140361000(TaskQueue* queue, TaskContext* context)
{
    uint32_t index;
    do {
        index = (uint32_t)queue->selector;
    } while (_InterlockedCompareExchange(&queue->selector, (long)((index + 1) & 0x7f), (long)index) != (long)index);

    TaskBucket* bucket = &queue->buckets[index];
    TaskItem* item = nullptr;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0) {
            if (spins < 10000u) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }

        _mm_mfence();
        TaskItem* current = bucket->head;
        uint8_t found = (uint8_t)(uintptr_t)current;
        if (current != nullptr) {
            bucket->head = current->next;
            current->next = nullptr;
            item = current;
            found = 1;
            if (bucket->head == nullptr) {
                bucket->tail = &bucket->head;
            }
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);

        if (found == 0) {
            break;
        }
        FUN_1400f15a0(context->receiver, item, index);
    }
}
}   // namespace f4m_140361000

// @f4 0x140361190
namespace f4m_140361190 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1458d08a8;
void FUN_1400ee8d0(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int FUN_140361190(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1458d08a8;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        FUN_1400ee8d0(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_140361190

// @f4 0x140361290
namespace f4m_140361290 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_1400f2bb0(void*, void*, uint32_t);
}
extern void* DAT_1458d08a8;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_140361290(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_1400f2bb0((char*)DAT_1458d08a8 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_140361290

// @f4 0x140361420
namespace f4m_140361420 {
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

extern void FUN_1403619b0(TreeNode** root, TreeNode* node);
extern void FUN_140361940(TreeNode** root, TreeNode* node);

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
bool FUN_140361420(TreeNode** root, TreeNode** node, TreeNode** parent)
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
            FUN_1403619b0(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_140361940(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140361420

// @f4 0x140361560
namespace f4m_140361560 {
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

extern void FUN_140361940(TreeNode** root, TreeNode* node);
extern void FUN_1403619b0(TreeNode** root, TreeNode* node);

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
bool FUN_140361560(TreeNode** root, TreeNode** node, TreeNode** parent)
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
            FUN_140361940(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        FUN_1403619b0(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140361560

// @f4 0x1403616a0
namespace f4m_1403616a0 {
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

bool FUN_1403616a0(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_1403616a0

// @f4 0x1403617f0
namespace f4m_1403617f0 {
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

bool FUN_1403617f0(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_1403617f0

// @f4 0x140361940
namespace f4m_140361940 {
struct TreeNode
{
    uintptr_t key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    void* payload;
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

struct RedBlackTree
{
    TreeNode* root;
};

void FUN_140361940(RedBlackTree* tree, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* parent = node->Parent();
    TreeNode* innerChild = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = innerChild;
    if (innerChild)
    {
        innerChild->SetParent(node);
    }
    if (!parent)
    {
        tree->root = pivot;
    }
    else if (parent->left == node)
    {
        parent->left = pivot;
    }
    else
    {
        parent->right = pivot;
    }
    pivot->SetParent(parent);
}
}   // namespace f4m_140361940

// @f4 0x1403619b0
namespace f4m_1403619b0 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_1403619b0(uintptr_t* root, uintptr_t* node) {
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
}   // namespace f4m_1403619b0

// @f4 0x140361a20
namespace f4m_140361a20 {
struct NiRefObj_140361a20 {
    virtual ~NiRefObj_140361a20();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140361a20 {
    NiRefObj_140361a20* ptr;

    __forceinline NiPtr_140361a20& operator=(const NiPtr_140361a20& other) {
        NiRefObj_140361a20* old = ptr;
        NiRefObj_140361a20* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_140361a20(const NiPtr_140361a20& other) : ptr(other.ptr) {
        NiRefObj_140361a20* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140361a20 {
    uint32_t key;
    NiPtr_140361a20 value;
    ScatterEntry_140361a20* next;

    ScatterEntry_140361a20(const uint32_t& newKey, const NiPtr_140361a20& newValue, ScatterEntry_140361a20* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140361a20;
extern ScatterEntry_140361a20* FUN_14036acd0(ScatterTable_140361a20* table, ScatterEntry_140361a20* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140361a20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140361a20* sentinel;

    bool SetAt(ScatterEntry_140361a20* entries, uint32_t hash, const uint32_t* key, const NiPtr_140361a20* value);
};

// src: PC_PDB_2019 0x140361a20
bool ScatterTable_140361a20::SetAt(ScatterEntry_140361a20* entries, uint32_t hash, const uint32_t* key, const NiPtr_140361a20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140361a20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140361a20(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140361a20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140361a20* freeEntry = FUN_14036acd0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140361a20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140361a20(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140361a20), entry, sizeof(ScatterEntry_140361a20));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140361a20(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140361a20

// @f4 0x140361bf0
namespace f4m_140361bf0 {
struct NiRefObj_140361bf0 {
    virtual ~NiRefObj_140361bf0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140361bf0 {
    NiRefObj_140361bf0* ptr;

    __forceinline NiPtr_140361bf0& operator=(const NiPtr_140361bf0& other) {
        NiRefObj_140361bf0* old = ptr;
        NiRefObj_140361bf0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_140361bf0(const NiPtr_140361bf0& other) : ptr(other.ptr) {
        NiRefObj_140361bf0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140361bf0 {
    uint64_t key;
    NiPtr_140361bf0 value;
    ScatterEntry_140361bf0* next;

    ScatterEntry_140361bf0(const uint64_t& newKey, const NiPtr_140361bf0& newValue, ScatterEntry_140361bf0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140361bf0;
extern ScatterEntry_140361bf0* FUN_14036ad30(ScatterTable_140361bf0* table, ScatterEntry_140361bf0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140361bf0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140361bf0* sentinel;

    bool SetAt(ScatterEntry_140361bf0* entries, uint32_t hash, const uint64_t* key, const NiPtr_140361bf0* value);
};

// src: PC_PDB_2019 0x140361bf0
bool ScatterTable_140361bf0::SetAt(ScatterEntry_140361bf0* entries, uint32_t hash, const uint64_t* key, const NiPtr_140361bf0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140361bf0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140361bf0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140361bf0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140361bf0* freeEntry = FUN_14036ad30(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140361bf0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140361bf0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140361bf0), entry, sizeof(ScatterEntry_140361bf0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140361bf0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140361bf0

// @f4 0x140361dc0
namespace f4m_140361dc0 {
void FUN_140360c60(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_140361dc0(void* first, void* second, void* third, void* fourth)
{
    FUN_140360c60(first, second, third, fourth, 1);
}
}   // namespace f4m_140361dc0

// @f4 0x140361de0
namespace f4m_140361de0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140361a20(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14036e290(Object* object);

// Retries an operation until it succeeds.
void FUN_140361de0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140361a20(object, object->field_20, value, id, arg, extra))
        FUN_14036e290(object);
}
}   // namespace f4m_140361de0

// @f4 0x140361e70
namespace f4m_140361e70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14036e3a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140361bf0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140361e70(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140361bf0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14036e3a0(table);
    }
}
}   // namespace f4m_140361e70

// @f4 0x140361f20
namespace f4m_140361f20 {
extern void* DAT_1458e3f88;
void FUN_14036df80(void* owner, const char* token, uint64_t value);

enum ListState {
    SkipBlanks,
    CopyName,
    Finished
};

// Splits a comma-separated list of names, skipping leading blanks and tabs, and reports each name.
void FUN_140361f20(const char* text, uint64_t** index)
{
    char buffer[260];
    char* out = 0;
    int c = 0;
    int state = SkipBlanks;

    while (state != Finished) {
        switch (state) {
        case SkipBlanks:
            c = *text++;
            if (c == 0) {
                state = Finished;
                break;
            }
            if (c == '\t' || c == ' ')
                break;
            state = CopyName;
            out = buffer;
            break;
        case CopyName:
            if (c == 0) {
                *out = 0;
                FUN_14036df80(DAT_1458e3f88, buffer, **index);
                ++**index;
                state = Finished;
                break;
            }
            if (c != ',') {
                *out++ = static_cast<char>(c);
                c = *text++;
                break;
            }
            *out = 0;
            FUN_14036df80(DAT_1458e3f88, buffer, **index);
            ++**index;
            state = SkipBlanks;
            break;
        }
    }
}
}   // namespace f4m_140361f20

// @f4 0x140361ff0
namespace f4m_140361ff0 {
// BSVisit::TraverseScenegraphGeometries<<lambda_1fdfd57842a6e6bc8ee9d2d490e05701> >
// src: PC_PDB_2019 0x140361ff0
class NiNode;
class BSGeometry;
class BSTriShape;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject {};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

namespace BGSCombinedCellGeometryDB {
class LoadTask
{
public:
    void ProcessTriShape(BSTriShape* apTriShape);
    char pad00[0x34];
    int iState; // +0x34
};
}

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

struct Lambda_140361ff0
{
    BGSCombinedCellGeometryDB::LoadTask* pTask_;
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BGSCombinedCellGeometryDB::LoadTask* pTask = pTask_;
        if (pTask->iState != 6)
        {
            BSTriShape* pTriShape = apGeometry->IsTriShape();
            if (pTriShape)
                pTask->ProcessTriShape(pTriShape);
        }
        BSVisit::BSVisitControl eResult = BSVisit::kContinue;
        if (pTask->iState == 6)
            eResult = BSVisit::kStop;
        return eResult;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<Lambda_140361ff0>(NiAVObject*, Lambda_140361ff0&);
}   // namespace f4m_140361ff0
