// src/f4staging/f4blk_140000000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x14000d0c0
namespace f4m_14000d0c0 {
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

bool FUN_14000d0c0(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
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
}   // namespace f4m_14000d0c0

// @f4 0x14000d210
namespace f4m_14000d210 {
struct NodeD {
    void* pad0;
    void* pad8;
    NodeD* p10;
    NodeD* p18;
    void* pad20;
    size_t link;
};

void FUN_14000d210(NodeD** out, NodeD* node)
{
    NodeD* a = node->p18;
    size_t link = node->link;
    NodeD* parent = a->p10;

    a->p10 = node;
    node->link = (node->link & 1) | (size_t)a;
    link &= ~(size_t)1;
    node->p18 = parent;

    if (parent)
        parent->link = (parent->link & 1) | (size_t)node;

    if (!link)
        *out = a;
    else if (((NodeD*)link)->p10 == node)
        ((NodeD*)link)->p10 = a;
    else
        ((NodeD*)link)->p18 = a;

    a->link = (a->link & 1) | link;
}
}   // namespace f4m_14000d210

// @f4 0x14000d280
namespace f4m_14000d280 {
struct TreeNode
{
    uintptr_t key;
    uintptr_t value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t subtreeData;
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

void FUN_14000d280(Tree* tree, TreeNode* pivot)
{
    TreeNode* replacement = pivot->left;
    TreeNode* parent = pivot->Parent();
    TreeNode* transferred = replacement->right;

    replacement->right = pivot;
    pivot->SetParent(replacement);
    pivot->left = transferred;
    if (transferred)
        transferred->SetParent(pivot);

    if (!parent)
        tree->root = replacement;
    else if (parent->right == pivot)
        parent->right = replacement;
    else
        parent->left = replacement;

    replacement->SetParent(parent);
}
}   // namespace f4m_14000d280

// @f4 0x14000d2f0
namespace f4m_14000d2f0 {
void* FUN_14000d2f0(void* value)
{
    return value;
}
}   // namespace f4m_14000d2f0

// @f4 0x14000d300
namespace f4m_14000d300 {
extern "C" void FUN_141b10d00(void*);

struct S {
    uint32_t f0;
    char pad[0x1c];
    uintptr_t arr; // 0x20
};

S* FUN_14000d300(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00(&self->arr);
    return self;
}
}   // namespace f4m_14000d300

// @f4 0x14000d330
namespace f4m_14000d330 {
extern "C" void FUN_141b10d00(void*);

struct S {
    uint32_t f0;
    char pad[0x1c];
    uintptr_t arr; // 0x20
};

S* FUN_14000d330(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00(&self->arr);
    return self;
}
}   // namespace f4m_14000d330

// @f4 0x14000d3a0
namespace f4m_14000d3a0 {
// addr: 0x14000d3a0
// src: reasoned name

union U14000d3a0
{
    struct { volatile int32_t c; volatile int32_t d; } pair;
    volatile uint64_t q;
};

struct S14000d3a0
{
    volatile int32_t a;                // +0x00
    char pad0[4];
    int32_t b;                 // +0x08
    char pad1[0x1c];
    char sub[8];               // +0x28
    U14000d3a0 u;              // +0x30
};

extern "C" void FUN_141b10d00(void*);

S14000d3a0* FUN_14000d3a0(S14000d3a0* self)
{
    self->a = 0;
    self->b = 0x80000000;
    FUN_141b10d00(&self->sub);
    self->u.pair.c = 0;
    self->u.pair.d = 0;
    self->u.q;
    return self;
}
}   // namespace f4m_14000d3a0

// @f4 0x14000d400
namespace f4m_14000d400 {
extern "C" void FUN_141b41ca0(void*);

struct S {
    uint64_t f0;
    uint8_t flag8;
    char pad9[7];
    uintptr_t obj10;
};

S* FUN_14000d400(S* self)
{
    memset(self, 0, 8);
    uint32_t f = *(uint32_t*)((char*)self + 8);
    self->flag8 = (uint8_t)((f & 0xed) | 0x2d);
    FUN_141b41ca0(&self->obj10);
    return self;
}
}   // namespace f4m_14000d400

// @f4 0x14000d480
namespace f4m_14000d480 {
struct ArrayStorage {
    uint32_t capacityAndFlags;
    union {
        void* heapData;
        uint8_t inlineData[24];
    };
    BSTArrayBase base;
};

extern "C" {
void FUN_14000df10(ArrayStorage* self, uint32_t first, uint32_t count);
void FUN_141b11be0(ArrayStorage* self);
void FUN_141b10fc0(BSTArrayBase* base);
}

void FUN_14000df10_cleanup(ArrayStorage* self);

void FUN_14000df10_cleanup(ArrayStorage* self)
{
    if ((self->capacityAndFlags & 0x80000000u)
            ? static_cast<void*>(self->inlineData)
            : self->heapData) {
        FUN_14000df10(self, 0, self->base.size);
        FUN_141b11be0(self);
        self->base.size = 0;
    }

    FUN_141b10fc0(&self->base);
}
}   // namespace f4m_14000d480

// @f4 0x14000d4d0
namespace f4m_14000d4d0 {
extern "C" void FUN_14000df10(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct Cls_14000d4d0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x10];
    uint32_t unk20;
};

extern "C" void FUN_14000d4d0(Cls_14000d4d0* self)
{
    void* rax;
    if (self->flags & 0x80000000U) {
        rax = &self->data;
    } else {
        rax = self->data;
    }
    if (rax != nullptr) {
        FUN_14000df10(self, 0, self->unk20);
        FUN_141b11be0(self);
        self->unk20 = 0;
    }
    FUN_141b10fc0(&self->unk20);
}
}   // namespace f4m_14000d4d0

// @f4 0x14000d540
namespace f4m_14000d540 {
extern int DAT_1438cce00;
extern void* DAT_1438cc980;
void FUN_14249c4f0(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

struct S { long* ptr; };

void FUN_14000d540(S* self)
{
    long* rc = self->ptr;
    if (!rc) return;
    if (_InterlockedDecrement(rc) == 0) {
        FUN_14249c4f0(rc);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, rc, 0);
    }
}
}   // namespace f4m_14000d540

// @f4 0x14000d5a0
namespace f4m_14000d5a0 {
class NiNode;
template <class T> class NiPointer { public: T* m_pObject; };
namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> NodeEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<NodeEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

// src: PC_PDB_2019 0x14000d5a0
template <>
BSResource::RHandleType<NodeEntry, BSResource::EntryDB<BSModelDB::DBTraits> >::~RHandleType() {
    NodeEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}
}   // namespace f4m_14000d5a0

// @f4 0x14000d610
namespace f4m_14000d610 {
extern "C" long _InterlockedDecrement(volatile long* value);

void FUN_14249c4f0(void* object);
void FUN_141b0f450(void* manager, BSSpinLock* lock);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

struct CountedAtZero {
    volatile long refCount;
};

struct CountedVtable {
    void (*destructor)(void* object, int mode);
};

struct CountedAtEight {
    CountedVtable* vtable;
    volatile long refCount;
};

struct Holder {
    void* field0;
    CountedAtEight* object;
    CountedAtZero* counted;
};

void FUN_14000d610(Holder* holder)
{
    CountedAtZero* counted = holder->counted;
    if (counted && !_InterlockedDecrement(&counted->refCount)) {
        FUN_14249c4f0(counted);
        if (DAT_1438cce00.owningThread != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, counted, false);
    }

    CountedAtEight* object = holder->object;
    if (object && !_InterlockedDecrement(&object->refCount))
        object->vtable->destructor(object, 1);
}
}   // namespace f4m_14000d610

// @f4 0x14000d690
namespace f4m_14000d690 {
struct SmallArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        uint64_t inlineData[3];
    };
    BSTArrayBase count;
};

struct SmallArrayOwner
{
    uint64_t header;
    SmallArrayStorage storage;
};

extern "C" {
void FUN_14000df10(SmallArrayStorage* storage, uint32_t first, uint32_t count);
void FUN_141b11be0(SmallArrayStorage* storage);
void FUN_141b10fc0(BSTArrayBase* count);
}

// src: Fallout 4 1.10.163 small-array cleanup routine.
void DestroySmallArrayStorage(SmallArrayOwner* self)
{
    SmallArrayStorage* storage = &self->storage;
    void* data = (storage->capacityAndFlags & 0x80000000u)
        ? storage->inlineData
        : storage->heapData;

    if (data)
    {
        FUN_14000df10(storage, 0, storage->count.size);
        FUN_141b11be0(storage);
        storage->count.size = 0;
    }

    FUN_141b10fc0(&storage->count);
}
}   // namespace f4m_14000d690

// @f4 0x14000d6e0
namespace f4m_14000d6e0 {
// Does nothing (an empty override or callback).
void FUN_14000d6e0()
{
}
}   // namespace f4m_14000d6e0

// @f4 0x14000d700
namespace f4m_14000d700 {
// Does nothing (an empty override or callback).
void FUN_14000d700()
{
}
}   // namespace f4m_14000d700

// @f4 0x14000d710
namespace f4m_14000d710 {
void FUN_14000da30(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* FUN_14000d710(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                FUN_14000da30(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_14000d710

// @f4 0x14000d750
namespace f4m_14000d750 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* FUN_14000d750(RefPointerSlot* target, RefPointerSlot* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return target;
}
}   // namespace f4m_14000d750

// @f4 0x14000d790
namespace f4m_14000d790 {
struct RefCounted
{
    virtual void unknown000(int mode) = 0;
    long refCount;
};

struct PointerHolder
{
    RefCounted* value;
};

PointerHolder* FUN_14000d790(PointerHolder* holder, RefCounted* newValue)
{
    RefCounted* oldValue = holder->value;
    if (newValue != oldValue)
    {
        if (newValue != NULL)
            _InterlockedIncrement(&newValue->refCount);
        holder->value = newValue;
        if (oldValue != NULL && _InterlockedDecrement(&oldValue->refCount) == 0)
            oldValue->unknown000(1);
    }
    return holder;
}
}   // namespace f4m_14000d790

// @f4 0x14000d7d0
namespace f4m_14000d7d0 {
extern int DAT_1438cce00;
extern void* DAT_1438cc980;
void FUN_14249c4f0(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

struct Ref { long count; };
struct S { Ref* ptr; };

S* FUN_14000d7d0(S* self, Ref** src)
{
    Ref* nu = *src;
    Ref* old = self->ptr;
    if (nu != old) {
        if (nu) _InterlockedIncrement(&nu->count);
        self->ptr = nu;
        if (old) {
            if (_InterlockedDecrement(&old->count) == 0) {
                FUN_14249c4f0(old);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, old, 0);
            }
        }
    }
    return self;
}
}   // namespace f4m_14000d7d0

// @f4 0x14000d8c0
namespace f4m_14000d8c0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void FUN_141b41ed0(void*, void*);

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        uint32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;

        ArgsType(const ArgsType& other)
            : eLODFadeMult(other.eLODFadeMult)
            , uiLoadLevel(other.uiLoadLevel)
            , bPrepareAfterLoad(other.bPrepareAfterLoad)
            , bFaceGenModel(other.bFaceGenModel)
            , bUseErrorMarker(other.bUseErrorMarker)
            , bPerformProcess(other.bPerformProcess)
            , bCreateFadeNode(other.bCreateFadeNode)
            , bLoadTextures(other.bLoadTextures)
        {
        }
    };
};
}

namespace BSResource
{
template <class T>
class EntryDB
{
};

template <class TDBTraits, class TEntryDB>
class EntryDBTraits
{
public:
    struct CArgs_14000d8c0
    {
        CArgs_14000d8c0(const CArgs_14000d8c0& arRhs);

        BSModelDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
}

// src: PC_PDB_2019 0x14000d8c0
BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs_14000d8c0::CArgs_14000d8c0(const CArgs_14000d8c0& arRhs)
    : UserArgs(arRhs.UserArgs)
{
    FUN_141b41ed0(&NameText, (void*)&arRhs.NameText);
}
}   // namespace f4m_14000d8c0

// @f4 0x14000d9d0
namespace f4m_14000d9d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14000d610(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14000d9d0(void* object, uint32_t flags)
{
    FUN_14000d610(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000d9d0

// @f4 0x14000da30
namespace f4m_14000da30 {
// src: PC_PDB_2019 0x14000da30
// Shared/AI/BGSDeferredPathHelper.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void FUN_141b10fc0(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? static_cast<void*>(acLocal) : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

private:
    void DestructItems(uint32_t uiStart, uint32_t uiCount);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

class NiRefObject;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

// Only the layout is needed here (the destructor is called out of line).
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// Reasoned from its constructor, destructor and operator= (0x1424a4430, 0x14000d610, 0x1424a44d0); member names are not known.
class BSActorPathingMessage
{
public:
    ~BSActorPathingMessage();

    unsigned int uiType;                                                         // 0xFFFFFFFF when constructed
    NiPointer<NiRefObject> spObject;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPathingSolution;
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    BSTSmallArray<BSActorPathingMessage, 1> MessagesA;
    BSSpinLock MessagesALock;
};

// BSActorPathingMessageQueue::`scalar deleting destructor'
void* FUN_14000da30(BSActorPathingMessageQueue* p, unsigned int uiFlags)
{
    p->BSActorPathingMessageQueue::~BSActorPathingMessageQueue();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_14000da30

// @f4 0x14000dad0
namespace f4m_14000dad0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14249c4f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14000dad0(void* object, uint32_t flags)
{
    FUN_14249c4f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000dad0

// @f4 0x14000db30
namespace f4m_14000db30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_14000db30(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14000db30

// @f4 0x14000dbd0
namespace f4m_14000dbd0 {
extern "C" void FUN_14000d8c0(void* context, void* entry);

void* FUN_14000d8c0_owner(void* base, void* slot, void* context); // src: slot release

void* FUN_14000d8c0_owner(void* base, void* slot, void* context)
{
    void*& value = *reinterpret_cast<void**>(static_cast<char*>(slot) + 0x38);
    void* result = value;
    const uint32_t index = static_cast<uint32_t>(
        (static_cast<char*>(slot) - static_cast<char*>(base) - 0x10000) >> 6);
    FUN_14000d8c0(context, static_cast<char*>(base) +
        (static_cast<size_t>(index) * 3 + 0xe080) * 8);
    value = 0;
    return result;
}
}   // namespace f4m_14000dbd0

// @f4 0x14000dc20
namespace f4m_14000dc20 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {
struct StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    StreamRequest** ppRoot;
    uint64_t ParentAndBlack;
    StreamRequest** ppTableSlot;
    void* pEntry;
};
}

namespace BSTLocklessQueue {
template <class T, unsigned long N, unsigned long M>
class PtrMultiProdCons {
public:
    T* QueueA[8192];
    char pad10000[0x80];
    volatile long uiQueueStart;
    char pad10084[0x7c];
    volatile long uiQueueFetched;
    char pad10104[0x7c];
    volatile long uiQueueEnd;
    char pad10184[0x7c];
    volatile long uiQueueAlloced;

    void Add(T* apElement);
};
}

// src: PC_PDB_2019 0x14000dc20
void BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamRequest, 8192, 0>::Add(BSResource::StreamRequest* apElement)
{
    long allocated = uiQueueEnd;
    for (;;) {
        if (((uiQueueStart ^ (allocated + 1)) & 0x1fff) == 0) {
            Sleep(0);
            allocated = uiQueueEnd;
            continue;
        }
        if (_InterlockedCompareExchange(&uiQueueEnd, allocated + 1, allocated) == allocated) {
            break;
        }
        allocated = uiQueueEnd;
    }
    QueueA[allocated & 0x1fff] = apElement;
    long fetched = uiQueueFetched;
    while (QueueA[fetched & 0x1fff]) {
        if (uiQueueFetched == uiQueueEnd) {
            break;
        }
        if (_InterlockedCompareExchange(&uiQueueFetched, fetched + 1, fetched) != fetched) {
            break;
        }
        fetched = uiQueueFetched;
    }
}
}   // namespace f4m_14000dc20

// @f4 0x14000dcf0
namespace f4m_14000dcf0 {
// addr: 0x14000dcf0
// src: reasoned name

extern "C" void FUN_141c8d700(void*, void*, void*, void*, void*);

void FUN_14000dcf0(void* a, void* b, void* c, void* d, char* e)
{
    FUN_141c8d700(b, c, d, e + 0x20, e + 0x28);
    goto done;
done:;
}
}   // namespace f4m_14000dcf0

// @f4 0x14000dd30
namespace f4m_14000dd30 {
extern void FUN_14000df10(void*, int, uint32_t);
extern void FUN_141b11be0(void*);
void FUN_14000dd30(uint32_t* self, uint8_t flag)
{
    void* p = (*self & 0x80000000u) ? (void*)(self + 2) : *(void**)(self + 2);
    if (!p) return;
    FUN_14000df10(self, 0, *(uint32_t*)((char*)self + 0x20));
    if (flag) FUN_141b11be0(self);
    *(uint32_t*)((char*)self + 0x20) = 0;
}
}   // namespace f4m_14000dd30

// @f4 0x14000dfe0
namespace f4m_14000dfe0 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord_14000dfe0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void FUN_14000e040(void* arena, HandleStateWord_14000dfe0* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t FUN_14000dfe0(uint8_t* arena, HandleStateWord_14000dfe0** slot)
{
    HandleStateWord_14000dfe0* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_14000dfe0
