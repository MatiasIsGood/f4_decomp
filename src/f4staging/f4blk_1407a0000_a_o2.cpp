// src/f4staging/f4blk_1407a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1407aa120
namespace f4m_1407aa120 {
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

bool FUN_1407aa120(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_1407aa120

// @f4 0x1407aa270
namespace f4m_1407aa270 {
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

bool FUN_1407aa270(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_1407aa270

// @f4 0x1407aa3c0
namespace f4m_1407aa3c0 {
struct TaggedTreeNode1407aa3c0 {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode1407aa3c0* left;
    TaggedTreeNode1407aa3c0* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft_1407aa3c0(TaggedTreeNode1407aa3c0*& root, TaggedTreeNode1407aa3c0* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode1407aa3c0* pivot = node->right;
    TaggedTreeNode1407aa3c0* parent = reinterpret_cast<TaggedTreeNode1407aa3c0*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode1407aa3c0* middle = pivot->left;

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
}   // namespace f4m_1407aa3c0

// @f4 0x1407aa430
namespace f4m_1407aa430 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_1407aa430(uintptr_t* root, uintptr_t* node) {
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
}   // namespace f4m_1407aa430

// @f4 0x1407aa4a0
namespace f4m_1407aa4a0 {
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

    void* FUN_1407aa4a0();
};

// The part's value, or null when there is no part.
void* Owner::FUN_1407aa4a0()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1407aa4a0

// @f4 0x1407aa4c0
namespace f4m_1407aa4c0 {
// Returns the object it was given.
void* FUN_1407aa4c0(void* self)
{
    return self;
}
}   // namespace f4m_1407aa4c0

// @f4 0x1407aa4d0
namespace f4m_1407aa4d0 {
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

void* FUN_1407aa4d0(void* apArg1)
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
}   // namespace f4m_1407aa4d0

// @f4 0x1407aa580
namespace f4m_1407aa580 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_1407aa580(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_1407aa580

// @f4 0x1407aa5e0
namespace f4m_1407aa5e0 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_1407aa650(void* p);
extern "C" uint8_t DAT_142d01888[];

struct _1407aa5e0_Derived;
extern "C" _1407aa5e0_Derived* DAT_145a077c8;

struct _1407aa5e0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _1407aa5e0_Base0() { FUN_141b6d0f0(this); }
};

struct _1407aa5e0_Base1 {
    uint8_t pad[0x15280];
    _1407aa5e0_Base1() { FUN_1407aa650(this); }
};

struct _1407aa5e0_Base2 {
    uint64_t val;
};

struct _1407aa5e0_Derived : public _1407aa5e0_Base0, public _1407aa5e0_Base1, public _1407aa5e0_Base2 {
    // src: reasoned name
    _1407aa5e0_Derived();
};

_1407aa5e0_Derived::_1407aa5e0_Derived() {
    _1407aa5e0_Base2* b = (_1407aa5e0_Base2*)((char*)this + 0x15380);
    DAT_145a077c8 = b ? (_1407aa5e0_Derived*)((char*)b - 0x15380) : 0;
    vtbl = DAT_142d01888;
}
}   // namespace f4m_1407aa5e0

// @f4 0x1407aa650
namespace f4m_1407aa650 {
// src: PC_PDB_2019 0x1407aa650
// BSResource::EntryDBBase<...BGSBtoDB...>::EntryDBBase(): builds the entry cache, the streamer and the release queue.

class BGSDistantObjectBlock;

// The cache lock: one volatile 4-byte word, zero when free (reasoned name).
class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock(volatile uint32_t init = 0) : lock(init) {}
    volatile uint32_t lock;
};

namespace BGSBtoDB {
struct DBTraits {
};
}

namespace BSResource {

struct DAP {
    static void* Allocate(uint32_t size);
};

struct EntryDBBaseUtil {
    EntryDBBaseUtil() : head(0), maxQueued(8), stopped(false) {}
    void* head;           // +0x00
    uint32_t maxQueued;   // +0x08
    bool stopped;         // +0x0c
};

template <class Traits> class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class T, class CArgs>
class Entry {
};

template <class EntryT, class DB>
class RHandleType {
};

template <class HandleT, uint32_t SIZE>
class Streamer {
public:
    Streamer();
    char storage[0x14500];
};

template <class T, class CArgs, class Allocator, uint32_t SIZE>
struct EntryCacheTraits {
};

template <class Traits>
class REntryCache;

template <class T, class CArgs, class Allocator, uint32_t SIZE>
class REntryCache<EntryCacheTraits<T, CArgs, Allocator, SIZE> > {
public:
    REntryCache() : table(static_cast<void**>(Allocator::Allocate(SIZE * sizeof(void*)))), capacity(SIZE), mask(0), count(0), loadFactor(16), used(0)
    {
        memset(table, 0, SIZE * sizeof(void*));
    }
    BSNonReentrantSpinLock lock;   // +0x00
    void** table;                  // +0x08
    uint32_t capacity;             // +0x10
    uint32_t mask;                 // +0x14
    uint32_t count;                // +0x18
    uint32_t loadFactor;           // +0x1c
    uint32_t used;                 // +0x20
};

template <class EntryT, uint32_t SIZE>
class EntryBucketQueue {
public:
    struct Bucket {
        Bucket() : count(0), head(0), tail(&head) {}
        uint32_t count;
        EntryT* head;
        EntryT** tail;
    };
    EntryBucketQueue() : current(0) {}
    Bucket buckets[SIZE];
    uint32_t current;
};

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil, public BGSBtoDB::DBTraits {
public:
    typedef typename Traits::CArgs CArgs;
    typedef Entry<BGSDistantObjectBlock*, CArgs> EntryType;
protected:
    EntryDBBase();
public:
    __declspec(align(128)) REntryCache<EntryCacheTraits<BGSDistantObjectBlock*, CArgs, DAP, 64> > ECache;
    __declspec(align(128)) Streamer<RHandleType<EntryType, EntryDB<BGSBtoDB::DBTraits> >, 512> EStreamer;
    __declspec(align(128)) EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class Traits>
EntryDBBase<Traits>::EntryDBBase()
{
}

template class EntryDBBase<EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > >;

}
}   // namespace f4m_1407aa650

// @f4 0x1407aa770
namespace f4m_1407aa770 {
void FUN_1407aa790(void* apThis);

void* FUN_1407aa770(void* apThis)
{
	FUN_1407aa790(apThis);
	return apThis;
}
}   // namespace f4m_1407aa770

// @f4 0x1407aa790
namespace f4m_1407aa790 {
struct _1407aa790_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1407aa790_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1407aa790_Ring {
    void* buf[1024];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1407aa790_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void FUN_1407abcd0(_1407aa790_Ring* r, _1407aa790_Entry* e);

struct LockFreeEntryMap_1407aa790 {
    _1407aa790_Entry entries[512];
    _1407aa790_Ring ring1;
    _1407aa790_Ring ring2;

    LockFreeEntryMap_1407aa790();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap_1407aa790::LockFreeEntryMap_1407aa790() {
    for (int i = 0; i < 512; ++i) {
        FUN_1407abcd0(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1407aa790

// @f4 0x1407aa970
namespace f4m_1407aa970 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* FUN_1407aa970();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_1407aa970()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace f4m_1407aa970

// @f4 0x1407aa9b0
namespace f4m_1407aa9b0 {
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
struct SlotTable1407aa9b0 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable1407aa9b0();
};

SlotTable1407aa9b0::SlotTable1407aa9b0()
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
}   // namespace f4m_1407aa9b0

// @f4 0x1407aaa50
namespace f4m_1407aaa50 {
class BGSDistantObjectBlock;class BGSTerrainNode;
template<class T> class NiPointer;
class BSFixedString {public: BSFixedString();const char* data;};
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits,class DB> struct EntryDBTraits {struct CArgs {typename Traits::ArgsType UserArgs;BSFixedString NameText;};};
template<class Data,class Args> class Entry;
template<class EntryType,class DB> class RHandleType {public: RHandleType():pEntry(0){} EntryType* pEntry;};
}
namespace BGSBtoDB {
struct DBTraits {
    struct ArgsType {
        ArgsType():pNode(0),iCellX(0),iCellY(0),pUnk10(0){}
        BGSTerrainNode* pNode;
        int iCellX,iCellY;
        void* pUnk10;
        BSResource::RHandleType<void,void> hUnk18,hUnk20;
    };
};
}
class LockFreeEntryMap_1407aa790 {public: LockFreeEntryMap_1407aa790();unsigned char queueState[0xc400];};
class BSNonReentrantSpinLock {public: BSNonReentrantSpinLock():uiLock(0){} unsigned int uiLock;};
extern unsigned int DAT_143748d94;
namespace BSResource {
template<class Handle,int Capacity> struct StreamerTraits {
    struct __declspec(align(64)) StreamRequest {
        StreamRequest():KeyHigh(~0ULL),KeyLow(~0ULL),pLeft(0),pRight(0),ppRoot(0),ParentAndFlags(0),ppTable(0),pEntry(0){}
        uint64_t KeyHigh,KeyLow;
        StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;
        uint64_t ParentAndFlags;
        StreamRequest** ppTable;
        void* pEntry;
    };
};
template<class T> class BSTAtomicValue {public: BSTAtomicValue(T a_value = 0):value(a_value){} T value;};
template<class Handle,int Capacity> class Streamer {
public:
    typedef typename StreamerTraits<Handle,Capacity>::StreamRequest StreamRequest;
    typedef EntryDBTraits<BGSBtoDB::DBTraits,EntryDB<BGSBtoDB::DBTraits> >::CArgs Args;
    Streamer();
    StreamRequest* pTableA[1024];
    LockFreeEntryMap_1407aa790 Queue;
    Args CArgsA[Capacity];
    BSNonReentrantSpinLock SchedProtect;
    StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    StreamRequest* pRoot;StreamRequest* pLowest;StreamRequest* pTombstone;
    unsigned int TableActive;
};
// src: PC_PDB_2019 0x1407aaa50
template<> Streamer<RHandleType<Entry<BGSDistantObjectBlock*,EntryDBTraits<BGSBtoDB::DBTraits,EntryDB<BGSBtoDB::DBTraits> >::CArgs>,EntryDB<BGSBtoDB::DBTraits> >,512>::Streamer() {
    pRoot=0;
    pTombstone=reinterpret_cast<StreamRequest*>(&DAT_143748d94);
    pLowest=0;
    TableActive=0;
    RescheduleSearchRequest.KeyHigh=0;
    RescheduleSearchRequest.KeyLow=0;
    memset(pTableA,0,sizeof(pTableA));
}
}
}   // namespace f4m_1407aaa50

// @f4 0x1407aab60
namespace f4m_1407aab60 {
extern "C" void FUN_141b41d70(void* self);

struct Cls_1407aab60 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t unk28[0x10];
};

extern "C" Cls_1407aab60* FUN_1407aab60(Cls_1407aab60* self, void* unused, Cls_1407aab60* src)
{
    self->unk00 = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(src) + 0x00);
    self->unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x08);
    self->unk0c = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x0c);
    uint64_t zero = 0;
    void* p10 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(src) + 0x10);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(src) + 0x10) = zero;
    self->unk10 = p10;
    void* p18 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(src) + 0x18);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(src) + 0x18) = zero;
    self->unk18 = p18;
    void* p20 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(src) + 0x20);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(src) + 0x20) = zero;
    self->unk20 = p20;
    FUN_141b41d70(&self->unk28);
    return self;
}
}   // namespace f4m_1407aab60

// @f4 0x1407aabc0
namespace f4m_1407aabc0 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_1407aabc0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>((arg2 + 0x28) - 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>((arg2 + 0x28) - 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>((arg2 + 0x28) - 0x18);
    *reinterpret_cast<uint64_t*>((arg2 + 0x28) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value7;
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>((arg2 + 0x28) - 0x10);
    *reinterpret_cast<uint64_t*>((arg2 + 0x28) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value10;
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>((arg2 + 0x28) - 0x8);
    *reinterpret_cast<uint64_t*>((arg2 + 0x28) - 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value13;
    FUN_141b41d70(arg1 + 0x28, (arg2 + 0x28));
    return arg1;
}
}   // namespace f4m_1407aabc0

// @f4 0x1407aac20
namespace f4m_1407aac20 {
// src: reasoned name - a reference-counted pointer to a process-wide object.
// The callee stores the object (after taking a reference) into the slot it is given.
struct RefCountedPointer;

RefCountedPointer* FUN_141b41ca0(RefCountedPointer** destination);

// src: reasoned name - a record whose first five pointer-sized fields are cleared
// and whose trailing field holds a reference-counted pointer.
struct RefCountedRecord {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    RefCountedPointer* pointer;
};

RefCountedRecord* FUN_1407aac20(RefCountedRecord* self)
{
    self->field_00 = nullptr;
    self->field_08 = nullptr;
    self->field_10 = nullptr;
    self->field_18 = nullptr;
    self->field_20 = nullptr;
    FUN_141b41ca0(&self->pointer);
    return self;
}
}   // namespace f4m_1407aac20

// @f4 0x1407aad40
namespace f4m_1407aad40 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1407aad40(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1407aad40

// @f4 0x1407aaea0
namespace f4m_1407aaea0 {
struct Object;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x14470];
    unsigned char m14500;
    uint8_t pad14501[0xff];
    unsigned char m14600;
};

struct Object4
{
    uint8_t pad0[0x28];
    void* m28;
};

extern __int64 DAT_145a077c8;
extern unsigned char DAT_142d01888[];
void FUN_1407a9d90(void*, void*);
void FUN_1407ab0e0(Object4*);
void FUN_1407ac0c0(void*);
void FUN_1407ac750(void*);
void FUN_141b41e60(void*);
void FUN_141b6d1a0(Object*);
void FUN_141b7dbe0(void*);

void FUN_1407aaea0(Object* apArg1)
{
    apArg1->m0 = DAT_142d01888;
    Object3* sub2 = (Object3*)&apArg1->m100;
    FUN_1407ac750(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            FUN_1407a9d90(&sub2->m14600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_145a077c8 = cur;
    Object4* cur2 = (Object4*)&sub2->m14500;
    int cur3 = 0x1ff;
    do
    {
        cur2--;
        FUN_141b41e60(&cur2->m28);
        FUN_1407ab0e0(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    FUN_1407ac0c0(&sub2->m80);
    FUN_141b7dbe0(sub2->m88);
    FUN_141b6d1a0(apArg1);
}
}   // namespace f4m_1407aaea0

// @f4 0x1407aaf60
namespace f4m_1407aaf60 {
struct NameHolder
{
    void* data;
};

void FUN_141b41e60(NameHolder* name);

struct Slot;
void FUN_1407ab0e0(Slot* slot);

// One 0x30-byte slot of the table: its name at 0x28 is released before the slot itself.
struct Slot
{
    ~Slot()
    {
        FUN_141b41e60(&name);
        FUN_1407ab0e0(this);
    }

    uint8_t data[0x28];
    NameHolder name;  // 0x28
};

// The fixed table of 512 slots.
struct SlotTable
{
    Slot slots[512];
};

struct Lookup
{
    void* data;
};

void FUN_1407ac0c0(Lookup* lookup);
void FUN_141b7dbe0(void* memory);

struct SlotOwner
{
    void FUN_1407aaf60();

    uint8_t unk00[0x80];
    Lookup lookup;      // 0x80
    void* buffer;       // 0x88
    uint8_t unk90[0xe500 - 0x90];
    SlotTable table;    // 0xe500
};

// Tears down the slot table, the lookup, and releases the buffer.
void SlotOwner::FUN_1407aaf60()
{
    Slot* slot = table.slots + 512;
    for (int i = 511; i >= 0; --i)
    {
        --slot;
        slot->~Slot();
    }
    FUN_1407ac0c0(&lookup);
    FUN_141b7dbe0(buffer);
}
}   // namespace f4m_1407aaf60
