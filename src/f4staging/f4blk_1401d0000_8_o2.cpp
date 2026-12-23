// src/f4staging/f4blk_1401d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1401d8100
namespace f4m_1401d8100 {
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

extern void FUN_1401d84e0(TreeNode** root, TreeNode* node);
extern void FUN_1401d8550(TreeNode** root, TreeNode* node);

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
bool FUN_1401d8100(TreeNode** root, TreeNode** node, TreeNode** parent)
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
            FUN_1401d84e0(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        FUN_1401d8550(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1401d8100

// @f4 0x1401d8240
namespace f4m_1401d8240 {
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

bool FUN_1401d8240(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_1401d8240

// @f4 0x1401d8390
namespace f4m_1401d8390 {
struct TreeNode
{
    uintptr_t key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t ordering;
    uintptr_t parentAndColor;

    TreeNode* Parent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1)); }
    void SetParent(TreeNode* parent)
    {
        parentAndColor = (parentAndColor & 1) | reinterpret_cast<uintptr_t>(parent);
    }

    uint8_t Color() const { return static_cast<uint8_t>(parentAndColor & 1); }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~uintptr_t(1); }
};

struct OrderedTree
{
    TreeNode* root;
};

uint8_t FUN_1401d8390(OrderedTree* tree, TreeNode*& node, TreeNode*& parent, TreeNode* grandparent)
{
    TreeNode* uncle = grandparent->left;
    if (uncle && uncle->IsRed())
    {
        parent->SetBlack();
        uncle->SetBlack();
        parent = grandparent->Parent();
        if (parent)
        {
            node = grandparent;
            grandparent->SetRed();
            return parent->Color();
        }
        return true;
    }

    if (node == parent->left)
    {
        // Rotate the parent right when the inserted node is on the inside.
        TreeNode* previousRoot = parent;
        TreeNode* child = previousRoot->left;
        TreeNode* subtree = child->right;
        TreeNode* ancestor = previousRoot->Parent();
        child->right = previousRoot;
        previousRoot->SetParent(child);
        previousRoot->left = subtree;
        if (subtree)
            subtree->SetParent(previousRoot);
        if (!ancestor)
            tree->root = child;
        else if (ancestor->right == previousRoot)
            ancestor->right = child;
        else
            ancestor->left = child;
        child->SetParent(ancestor);
        TreeNode* previousParent = parent;
        parent = node;
        node = previousParent;
    }

    parent->SetBlack();
    // Recolor the grandparent before rotating it left.
    uintptr_t tag = grandparent->parentAndColor;
    TreeNode* child = grandparent->right;
    tag &= ~uintptr_t(1);
    grandparent->parentAndColor = tag;
    TreeNode* subtree = child->left;
    TreeNode* ancestor = reinterpret_cast<TreeNode*>(tag & ~uintptr_t(1));
    child->left = grandparent;
    grandparent->SetParent(child);
    grandparent->right = subtree;
    if (subtree)
        subtree->SetParent(grandparent);
    if (!ancestor)
        tree->root = child;
    else if (ancestor->left == grandparent)
        ancestor->left = child;
    else
        ancestor->right = child;
    child->SetParent(ancestor);
    return true;
}
}   // namespace f4m_1401d8390

// @f4 0x1401d84e0
namespace f4m_1401d84e0 {
struct TaggedTreeNode1401d84e0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode1401d84e0* left;
    TaggedTreeNode1401d84e0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1401d84e0(TaggedTreeNode1401d84e0*& root, TaggedTreeNode1401d84e0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode1401d84e0* pivot = node->right;
    TaggedTreeNode1401d84e0* parent = reinterpret_cast<TaggedTreeNode1401d84e0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode1401d84e0* middle = pivot->left;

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
}   // namespace f4m_1401d84e0

// @f4 0x1401d8550
namespace f4m_1401d8550 {
// Right rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode_1401d8550
{
	void* unk00;
	void* unk08;
	TreeNode_1401d8550* left;
	TreeNode_1401d8550* right;
	void* unk20;
	uintptr_t parentAndColor;

	TreeNode_1401d8550* GetParent() const { return reinterpret_cast<TreeNode_1401d8550*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode_1401d8550* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct Tree_1401d8550
{
	TreeNode_1401d8550* root;

	void FUN_1401d8550(TreeNode_1401d8550* a_node);
};

void Tree_1401d8550::FUN_1401d8550(TreeNode_1401d8550* a_node)
{
	TreeNode_1401d8550* pivot = a_node->left;
	TreeNode_1401d8550* parent = a_node->GetParent();
	TreeNode_1401d8550* inner = pivot->right;
	pivot->right = a_node;
	a_node->SetParent(pivot);
	a_node->left = inner;
	if (inner)
		inner->SetParent(a_node);
	if (!parent)
		root = pivot;
	else if (parent->right == a_node)
		parent->right = pivot;
	else
		parent->left = pivot;
	pivot->SetParent(parent);
}
}   // namespace f4m_1401d8550

// @f4 0x1401d85c0
namespace f4m_1401d85c0 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018();
};

struct Object
{
    uint8_t unknown000[0x10];
    SubObject* subObject;
};

void* FUN_1401d85c0(Object* object)
{
    SubObject* subObject = object->subObject;
    if (subObject != nullptr)
        return subObject->unknown018();
    return nullptr;
}
}   // namespace f4m_1401d85c0

// @f4 0x1401d85e0
namespace f4m_1401d85e0 {
// Returns the object itself.
void* FUN_1401d85e0(void* self) { return self; }
}   // namespace f4m_1401d85e0

// @f4 0x1401d85f0
namespace f4m_1401d85f0 {
struct S { volatile unsigned int value; };

S* FUN_1401d85f0(S* self, S value, unsigned int a3, unsigned int a4, unsigned int a5)
{
    self->value = value.value;
    return self;
}
}   // namespace f4m_1401d85f0

// @f4 0x1401d8600
namespace f4m_1401d8600 {
// A record whose first field is a 32-bit value.
struct IntRecord {
    int unk00;
};

// Stores value in the record's first field and returns the record.
IntRecord* FUN_1401d8600(IntRecord* record, int value)
{
    record->unk00 = value;
    return record;
}
}   // namespace f4m_1401d8600

// @f4 0x1401d8610
namespace f4m_1401d8610 {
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

void* FUN_1401d8610(void* apArg1)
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
}   // namespace f4m_1401d8610

// @f4 0x1401d86c0
namespace f4m_1401d86c0 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_1401d86c0(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1401d86c0

// @f4 0x1401d8720
namespace f4m_1401d8720 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_1401d8790(void* p);
extern "C" uint8_t DAT_142c5f940[];

struct _1401d8720_Derived;
extern "C" _1401d8720_Derived* DAT_1458d0790;

struct _1401d8720_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1401d8720_Base0() { FUN_141b6d0f0(this); }
};

struct _1401d8720_Base1 {
    uint8_t pad[0x2680];
    _1401d8720_Base1() { FUN_1401d8790(this); }
};

struct _1401d8720_Base2 {
    uint64_t val;
};

struct _1401d8720_Derived : public _1401d8720_Base0, public _1401d8720_Base1, public _1401d8720_Base2 {
    // src: reasoned name
    _1401d8720_Derived();
};

_1401d8720_Derived::_1401d8720_Derived() {
    _1401d8720_Base2* b = (_1401d8720_Base2*)((char*)this + 0x2780);
    DAT_1458d0790 = b ? (_1401d8720_Derived*)((char*)b - 0x2780) : 0;
    vtbl = DAT_142c5f940;
}
}   // namespace f4m_1401d8720

// @f4 0x1401d8790
namespace f4m_1401d8790 {
// addr: 0x1401d8790
// src: public symbol name, PC_PDB_2019 0x1401d8790

void* FUN_141b7db90(uint32_t size);

// BSTAtomicValue
struct AtomicValue_1401d8790
{
    AtomicValue_1401d8790(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_1401d8790& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// BSResource::REntryCache
struct EntryCache_1401d8790
{
    void Init()
    {
        lock = AtomicValue_1401d8790(0);
        void* mem = FUN_141b7db90(0x200);
        capacity = 0x40;
        tombstones = 0;
        count = 0;
        buckets = mem;
        growAt = 0x10;
        reserved = 0;
        memset(mem, 0, 0x200);
    }

    AtomicValue_1401d8790 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

// BSResource::Streamer
struct Streamer_1401d8790
{
    Streamer_1401d8790* FUN_1401d8b50();
    uint8_t pad[0x2500];
};

// BSResource::EntryQueue
struct EntryQueue_1401d8790
{
    void Init() { uiLock = 0; ppTail = &pHead; pHead = 0; }

    uint32_t uiLock;
    void* pHead;
    void** ppTail;
};

// BSResource::EntryDBBase
struct EntryDBBase_1401d8790
{
    EntryDBBase_1401d8790* FUN_1401d8790();

    void* pHead;                        // 0x00
    uint32_t uiSize;                    // 0x08
    bool bFlag;                         // 0x0c
    uint8_t pad0d[0x80 - 0x0d];
    EntryCache_1401d8790 cache;         // 0x80
    uint8_t pada8[0x100 - 0xa8];
    Streamer_1401d8790 streamer;        // 0x100
    EntryQueue_1401d8790 queues[2];     // 0x2600
    uint32_t uiQueueIndex;              // 0x2630
};

EntryDBBase_1401d8790* EntryDBBase_1401d8790::FUN_1401d8790()
{
    uiSize = 8;
    pHead = 0;
    bFlag = false;
    cache.Init();
    streamer.FUN_1401d8b50();
    for (int i = 1, j = 0; i >= 0; --i, ++j)
        queues[j].Init();
    uiQueueIndex = 0;
    return this;
}
}   // namespace f4m_1401d8790

// @f4 0x1401d8870
namespace f4m_1401d8870 {
void FUN_1401d8890(void* apThis);

void* FUN_1401d8870(void* apThis)
{
	FUN_1401d8890(apThis);
	return apThis;
}
}   // namespace f4m_1401d8870

// @f4 0x1401d8890
namespace f4m_1401d8890 {
typedef __declspec(align(64)) uint32_t AlignedQueueCounter;

// Queue entry for BSResource::EntryDB<LipSynchAnimDB::DBTraits>.
// src: RTTI (??_7?$EntryDB@UDBTraits@LipSynchAnimDB@@@BSResource@@6B@)
struct LipSynchAnimQueueEntry {
    int64_t nameHash;
    int64_t pathHash;
    uint64_t data0;
    uint64_t data1;
    uint64_t data2;
    uint64_t data3;
    uint64_t data4;
    uint64_t data5;

    LipSynchAnimQueueEntry()
        : nameHash(-1),
          pathHash(-1),
          data0(0),
          data1(0),
          data2(0),
          data3(0),
          data4(0),
          data5(0) {}
};

template <class T, uint32_t SIZE>
struct LipSynchAnimPtrMultiProdCons {
    T* data[SIZE];
    volatile AlignedQueueCounter start;
    uint8_t padStart[64];
    volatile AlignedQueueCounter fetched;
    uint8_t padFetched[64];
    volatile AlignedQueueCounter end;
    uint8_t padEnd[64];
    volatile AlignedQueueCounter allocated;
    uint8_t padAllocated[64];

    LipSynchAnimPtrMultiProdCons() {
        memset(data, 0, sizeof(data));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern "C" void FUN_1401d97f0(LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128>* queue,
                              LipSynchAnimQueueEntry* item);

// Lockless object queue base used by BSResource::EntryDB<LipSynchAnimDB::DBTraits>.
// src: RTTI (??_7?$EntryDB@UDBTraits@LipSynchAnimDB@@@BSResource@@6B@)
struct LipSynchAnimObjQueueBase {
    LipSynchAnimQueueEntry entries[64];
    LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128> queued;
    LipSynchAnimPtrMultiProdCons<LipSynchAnimQueueEntry, 128> freeList;

    LipSynchAnimObjQueueBase();
};

LipSynchAnimObjQueueBase::LipSynchAnimObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        FUN_1401d97f0(&freeList, &entries[i]);
    }
}
}   // namespace f4m_1401d8890

// @f4 0x1401d8aa0
namespace f4m_1401d8aa0 {
struct Object
{
    uint8_t unknown000[0x400];
    uint32_t unknown400;
    uint8_t unknown404[0x7C];
    uint32_t unknown480;
    uint8_t unknown484[0x7C];
    uint32_t unknown500;
    uint8_t unknown504[0x7C];
    uint32_t unknown580;
};

extern "C" void* memset(void* destination, int value, uint64_t count);

Object* FUN_1401d8aa0(Object* object)
{
    memset(object, 0, 0x400);
    object->unknown400 = 0;
    object->unknown500 = 0;
    object->unknown480 = 0;
    object->unknown580 = 0;
    return object;
}
}   // namespace f4m_1401d8aa0

// @f4 0x1401d8ae0
namespace f4m_1401d8ae0 {
// addr: 0x1401d8ae0
// src: reasoned constructor for BSResource::REntryCache

extern "C" void* FUN_141b7db90(uint32_t size);

struct Ctrl_1401d8ae0
{
    volatile uint32_t value;
};

struct Cache_1401d8ae0
{
    Ctrl_1401d8ae0 ctrl;
    uint32_t pad04;
    void** table;
    uint32_t capacity;
    uint32_t tombstones;
    uint32_t count;
    uint32_t growThreshold;
    uint32_t totalCount;
};

Cache_1401d8ae0* FUN_1401d8ae0(Cache_1401d8ae0* self)
{
    Ctrl_1401d8ae0 init = { 0 };
    self->ctrl.value = init.value;
    self->ctrl.value;
    void* buf = FUN_141b7db90(0x200);
    self->capacity = 0x40;
    self->tombstones = 0;
    self->count = 0;
    self->table = (void**)buf;
    self->growThreshold = 0x10;
    self->totalCount = 0;
    memset(buf, 0, 0x200);
    return self;
}
}   // namespace f4m_1401d8ae0

// @f4 0x1401d8b50
namespace f4m_1401d8b50 {
class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

class LipSynchAnim;
namespace LipSynchAnimDB {
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
    };
};
}

class LipSynchAnimObjQueueBase {
public:
    uint8_t unk00[0x1c00];
    LipSynchAnimObjQueueBase();
};

extern "C" uint8_t DAT_1436da154[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<LipSynchAnimDB::DBTraits> > TargetHandle;
typedef EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {
            KeyHigh = 0xffffffffffffffffULL;
            KeyLow = 0xffffffffffffffffULL;
        }
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];
    LipSynchAnimObjQueueBase Queue;
    TargetArgs CArgsA[N];
    BSNonReentrantSpinLock SchedProtect;
    uint8_t unk2404[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unk2484;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x1401d8b50
template <>
BSResource::Streamer<BSResource::TargetHandle, 64>::Streamer()
    : IDGen(0)
    , pRoot(0)
    , pLowest(0)
    , pTombstone(reinterpret_cast<ReqT*>(DAT_1436da154))
    , TableActive(0)
{
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}   // namespace f4m_1401d8b50

// @f4 0x1401d8c50
namespace f4m_1401d8c50 {
void FUN_141b41d70(void*);

void* FUN_1401d8c50(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141b41d70(ptr);
    return apArg1;
}
}   // namespace f4m_1401d8c50

// @f4 0x1401d8c70
namespace f4m_1401d8c70 {
void FUN_141b41d70(void*, void*);

void* FUN_1401d8c70(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    FUN_141b41d70(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1401d8c70

// @f4 0x1401d8c90
namespace f4m_1401d8c90 {
void FUN_141b41ca0(void*);

void* FUN_1401d8c90(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141b41ca0(ptr);
    return apArg1;
}
}   // namespace f4m_1401d8c90

// @f4 0x1401d8d40
namespace f4m_1401d8d40 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_1401d8d40(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "sound\\");
	return apThis;
}
}   // namespace f4m_1401d8d40

// @f4 0x1401d8db0
namespace f4m_1401d8db0 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void FUN_1401d8db0(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        FUN_141b138c0(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_1401d8db0

// @f4 0x1401d8f10
namespace f4m_1401d8f10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x2600];
    unsigned char m2600;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 DAT_1458d0790;
extern unsigned char DAT_142c5f940[];
void FUN_1401d7eb0(void*, void*);
void FUN_1401d9bb0(void*);
void FUN_1401da1e0(void*);
void FUN_141b41e60(void*);
void FUN_141b6d1a0(Object*);
void FUN_141b7dbe0(void*);

void FUN_1401d8f10(Object* apArg1)
{
    apArg1->m0 = DAT_142c5f940;
    FUN_1401da1e0(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 2;
        do
        {
            Object2* sub = (Object2*)sub2;
            FUN_1401d7eb0(&sub->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_1458d0790 = cur;
    int cur3 = (int)cur + 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        FUN_141b41e60(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    FUN_1401d9bb0(&sub2->m80);
    FUN_141b7dbe0(sub2->m88);
    FUN_141b6d1a0(apArg1);
}
}   // namespace f4m_1401d8f10

// @f4 0x1401d8fd0
namespace f4m_1401d8fd0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Entry_1401d8fd0
{
    BSFixedString_FUN_141b41e60 name;
    void* value;
};

class Member_FUN_1401d9bb0
{
public:
    ~Member_FUN_1401d9bb0() throw();
    char data[8];
};

void FUN_141b7dbe0(void* memory) throw();

class Owner_1401d8fd0
{
public:
    void FUN_1401d8fd0();

    char pad00[0x80];
    Member_FUN_1401d9bb0 member;        // 0x80
    void* buffer;                       // 0x88
    char pad90[0x2108 - 0x90];
    Entry_1401d8fd0 entries[64];        // 0x2108
};

void Owner_1401d8fd0::FUN_1401d8fd0()
{
    int i = 63;
    Entry_1401d8fd0* p = entries + 64;
    for (; i >= 0; --i)
    {
        --p;
        p->name.~BSFixedString_FUN_141b41e60();
    }
    member.~Member_FUN_1401d9bb0();
    FUN_141b7dbe0(buffer);
}
}   // namespace f4m_1401d8fd0
