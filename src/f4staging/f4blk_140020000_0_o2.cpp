// src/f4staging/f4blk_140020000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1400200d0
namespace f4m_1400200d0 {
class Setting;
struct SettingCollectionVTable;
struct MemoryManager;

struct SettingListNode
{
    Setting* setting;
    SettingListNode* next;
};

struct SettingCollectionList
{
    const SettingCollectionVTable* vtable;
    char fileName[260];
    void* file;
    SettingListNode head;

    void FUN_1400200d0();
};

extern const SettingCollectionVTable DAT_142c4a708;
extern const SettingCollectionVTable DAT_142c4a6a8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14001fbd0(SettingListNode* node);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void DeleteNode(SettingListNode* node)
{
    if (node)
    {
        FUN_14001fbd0(node);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}

__forceinline void ClearList(SettingListNode& head)
{
    while (head.next)
    {
        SettingListNode* next = head.next->next;
        head.next->next = nullptr;
        DeleteNode(head.next);
        head.next = next;
    }
    head.setting = nullptr;
}

void SettingCollectionList::FUN_1400200d0()
{
    vtable = &DAT_142c4a708;
    ClearList(head);
    FUN_14001fbd0(&head);
    vtable = &DAT_142c4a6a8;
}
}   // namespace f4m_1400200d0

// @f4 0x1400201a0
namespace f4m_1400201a0 {
// src: RTTI ??_7?$SettingCollectionMap@VSetting@@@@6B@
extern char DAT_142c4a858[];
// src: RTTI ??_7?$SettingCollection@VSetting@@@@6B@
extern char DAT_142c4a6a8[];
extern "C" void FUN_14001fd70(void*);
struct S { char pad[0x120]; };
void* FUN_1400201a0(S* self)
{
    *(void**)self = DAT_142c4a858;
    FUN_14001fd70((char*)self + 0x120);
    void* r = DAT_142c4a6a8;
    *(void**)self = r;
    return r;
}
}   // namespace f4m_1400201a0

// @f4 0x1400201e0
namespace f4m_1400201e0 {
class GameSettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); };
struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* DAT_1458e1030;
extern "C" void FUN_1400240b0(void*);
extern "C" void* FUN_141c91ef0(void*);

void* FUN_1400201e0(void* self)
{
    ((SettingT<GameSettingCollection>*)self)->SettingT::SettingT();
    FUN_1400240b0(self);
    Global* g = DAT_1458e1030;
    g->vtable->fn(g, self);
    return FUN_141c91ef0(self);
}
}   // namespace f4m_1400201e0

// @f4 0x140020220
namespace f4m_140020220 {
class INISettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); };
struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* DAT_145edb528;
extern "C" void FUN_140024120(void*);
extern "C" void* FUN_141c91ef0(void*);

void* FUN_140020220(void* self)
{
    ((SettingT<INISettingCollection>*)self)->SettingT::SettingT();
    FUN_140024120(self);
    Global* g = DAT_145edb528;
    g->vtable->fn(g, self);
    return FUN_141c91ef0(self);
}
}   // namespace f4m_140020220

// @f4 0x140020260
namespace f4m_140020260 {
class hkClass;

class hkReferencedObject140020260 {
public:
    virtual ~hkReferencedObject140020260();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140020260 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140020260 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140020260(hkReferencedObject140020260*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140020260* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140020260

// @f4 0x1400202d0
namespace f4m_1400202d0 {
extern void FUN_141b13890();

void FUN_1400202d0()
{
    FUN_141b13890();
}
}   // namespace f4m_1400202d0

// @f4 0x1400202e0
namespace f4m_1400202e0 {
// Does nothing (an empty override or callback).
void FUN_1400202e0()
{
}
}   // namespace f4m_1400202e0

// @f4 0x1400202f0
namespace f4m_1400202f0 {
// Does nothing (an empty override or callback).
void FUN_1400202f0()
{
}
}   // namespace f4m_1400202f0

// @f4 0x140020300
namespace f4m_140020300 {
extern "C" void FUN_141b41e60(void* self);
// src: PC_PDB_2019 0x140020300
void FUN_140020300(void* self) { FUN_141b41e60(self); }
}   // namespace f4m_140020300

// @f4 0x140020310
namespace f4m_140020310 {
extern "C" void FUN_141b41e60(void* self);
// src: PC_PDB_2019 0x140020310
void FUN_140020310(void* self) { FUN_141b41e60(self); }
}   // namespace f4m_140020310

// @f4 0x140020320
namespace f4m_140020320 {
// Object whose vtable is installed here (src: RTTI FindTriangleForLocationFilter).
struct FindTriangleForLocationFilter {
    const void* const* vtable;
};

// vtable of FindTriangleForLocationFilter (src: RTTI .?AUFindTriangleForLocationFilter@@)
extern const void* const DAT_142c49158[];

// src: RTTI (constructor of FindTriangleForLocationFilter with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructFindTriangleForLocationFilter_140020320(FindTriangleForLocationFilter* object)
{
    object->vtable = DAT_142c49158;
}
}   // namespace f4m_140020320

// @f4 0x140020330
namespace f4m_140020330 {
// src: RTTI vtables ??_7?$SettingCollectionMap@VSetting@@@@6B@ and ??_7?$SettingCollection@VSetting@@@@6B@
class Setting {};
template<class T> class SettingCollectionMap { char pad[0x118]; public: virtual void f() {} };
template<class T> class SettingCollection { char pad[0x118]; public: virtual void f() {} };

extern "C" void FUN_14001fd70(void*);

void FUN_140020330(SettingCollection<Setting>* self)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    FUN_14001fd70((char*)self + 0x120);
    self->SettingCollection<Setting>::SettingCollection();
}
}   // namespace f4m_140020330

// @f4 0x1400203b0
namespace f4m_1400203b0 {
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b11250(void*);

struct Inner {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
struct Outer {
    void* pad0;
    Inner inner;
};

void FUN_1400203b0(Outer* self)
{
    Inner* a = &self->inner;
    if (a->alloc.data) {
        a->alloc.Deallocate();
        a->base.size = 0;
    }
    FUN_141b10fc0(&a->base.size);
    FUN_141b11250(&a->alloc);
}
}   // namespace f4m_1400203b0

// @f4 0x1400203f0
namespace f4m_1400203f0 {
struct RefObj {
    void** vtbl;
    uint32_t ref;
};
struct Self {
    char pad[0xc0];
    RefObj* ptr;
};

void FUN_1400203f0(Self* self)
{
    RefObj* p = self->ptr;
    if (!p || !*(uint16_t*)((char*)p + 0xa)) {
        self->ptr = nullptr;
        return;
    }
    uint32_t oldv;
    uint32_t desired;
    do {
        oldv = p->ref;
        desired = oldv ^ (((oldv - 1) ^ oldv) & 0xffff);
    } while (_InterlockedCompareExchange((long*)&p->ref, desired, oldv) != oldv);
    if ((uint16_t)desired != 0) {
        self->ptr = nullptr;
        return;
    }
    void** vt = p->vtbl;
    ((void (*)(RefObj*))vt[3])(p);
    self->ptr = nullptr;
}
}   // namespace f4m_1400203f0

// @f4 0x1400204a0
namespace f4m_1400204a0 {
extern "C" {
    extern uint32_t DAT_145b02960;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void FUN_1400204a0(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(DAT_145b02960);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x90);
}
}   // namespace f4m_1400204a0

// @f4 0x1400204e0
namespace f4m_1400204e0 {
extern "C" {
    extern uint32_t DAT_145b02960;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void FUN_1400204e0(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(DAT_145b02960);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x20);
}
}   // namespace f4m_1400204e0

// @f4 0x140020560
namespace f4m_140020560 {
extern "C" void FUN_14249c4f0(void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);

struct Ref { long refs; };
struct Holder { Ref* ptr; };

Holder* FUN_140020560(Holder* self, Ref* p)
{
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (!old) return self;
    if (_InterlockedDecrement(&old->refs) != 0) return self;
    FUN_14249c4f0(old);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, old, 0);
    return self;
}
}   // namespace f4m_140020560

// @f4 0x1400205d0
namespace f4m_1400205d0 {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };
struct Src { Ref* p; };

Holder* FUN_1400205d0(Holder* self, Src* src)
{
    Ref* p = src->p;
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            void** vt = old->vtbl;
            ((void (*)(Ref*, int))vt[0])(old, 1);
        }
    }
    return self;
}
}   // namespace f4m_1400205d0

// @f4 0x140020610
namespace f4m_140020610 {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };

Holder* FUN_140020610(Holder* self, Ref* p)
{
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            void** vt = old->vtbl;
            ((void (*)(Ref*, int))vt[0])(old, 1);
        }
    }
    return self;
}
}   // namespace f4m_140020610

// @f4 0x140020650
namespace f4m_140020650 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* FUN_140020650(RefObject* rhs);
};

PtrHolder* PtrHolder::FUN_140020650(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140020650

// @f4 0x1400206a0
namespace f4m_1400206a0 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& FUN_1400206a0(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_1400206a0

// @f4 0x1400207e0
namespace f4m_1400207e0 {
void FUN_141b41ed0(void*, void*);

struct Obj { char pad[8]; void* field8; };

Obj* FUN_1400207e0(Obj* self, Obj* src)
{
    FUN_141b41ed0(self, src);
    self->field8 = src->field8;
    return self;
}
}   // namespace f4m_1400207e0

// @f4 0x140020810
namespace f4m_140020810 {
void FUN_141b41ed0(void*, void*);

struct Obj { char pad[8]; void* field8; void* field10; };

Obj* FUN_140020810(Obj* self, Obj* src)
{
    FUN_141b41ed0(self, src);
    self->field8 = src->field8;
    self->field10 = src->field10;
    return self;
}
}   // namespace f4m_140020810

// @f4 0x140020ef0
namespace f4m_140020ef0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: deallocation of the third argument followed by a constant integer result.
int ReleaseHeapEntry(void*, void*, void* entry)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entry, false);
    return 1;
}
}   // namespace f4m_140020ef0

// @f4 0x140020f40
namespace f4m_140020f40 {
// The deleter a hash map of actor handles to range-leader records is visited with: each record is destroyed (its
// follower array gives its block back) and its memory returned to the main heap; the visit goes on.
// Names from the PDB (src: PDB 1.10.155): BSContainer::HashMapDeleter, ForEachResult and its values, RangeLeaderInfo
// with FollowersA, the pointer handle types with iBits, MemoryManager::UpdateInitState (in a comment).
// BSTArrayHeapAllocator::Deallocate and MemoryManager::Deallocate are bound by name; the array's base destructors are
// called by placeholder as include/ BSTArray.h says. The other types are private stand-ins until include/ has them.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void FUN_141b0f450(MemoryManager* manager, int32_t* state);   // MemoryManager::UpdateInitState (src: PDB 1.10.155)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

// A BSTArray over the heap allocator; only its teardown is modelled.
template <class T>
struct BSTArray
{
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

class Actor;   // src: RTTI

// src: PDB 1.10.155 (member)
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle {};   // src: PDB 1.10.155

// src: PDB 1.10.155 (type and member names)
class RangeLeaderInfo
{
public:
    uint8_t                            unknown000[0x8];
    BSTArray<BSPointerHandle<Actor> >  FollowersA;   // 08
};

namespace BSContainer {

// src: PDB 1.10.155
enum ForEachResult
{
    Stop,
    Continue,
    SkipChildren
};

// src: PDB 1.10.155
template <class Key, class Value>
class HashMapDeleter
{
public:
    ForEachResult operator()(const Key& key, Value item);
};

}

template <>
BSContainer::ForEachResult BSContainer::HashMapDeleter<BSPointerHandle<Actor>, RangeLeaderInfo*>::operator()(
    const BSPointerHandle<Actor>&, RangeLeaderInfo* item)
{
    if (item)
    {
        item->~RangeLeaderInfo();
        GetMemoryManager().Deallocate(item, false);
    }
    return Continue;
}
}   // namespace f4m_140020f40
