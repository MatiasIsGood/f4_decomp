// src/f4staging/f4blk_1410d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include <float.h>

// @f4 0x1410d7030
namespace f4m_1410d7030 {
class CombatBehaviorContextAcquireObject;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 0x1410d7030
template <> void CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Abort() {
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace f4m_1410d7030

// @f4 0x1410d70a0
namespace f4m_1410d70a0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d70a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410d7030(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d70a0 {
    void FUN_1410d70a0(BehaviorThread1410d70a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d70a0::FUN_1410d70a0(BehaviorThread1410d70a0* thread)
{
    FUN_1410d7030(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d70a0

// @f4 0x1410d70b0
namespace f4m_1410d70b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410d70b0

// @f4 0x1410d70e0
namespace f4m_1410d70e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410d70e0

// @f4 0x1410d7110
namespace f4m_1410d7110 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410d7110

// @f4 0x1410d7140
namespace f4m_1410d7140 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410d7140

// @f4 0x1410d7170
namespace f4m_1410d7170 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410d7170

// @f4 0x1410d71a0
namespace f4m_1410d71a0 {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_1410d71a0(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::FUN_1410d71a0(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_1410d71a0

// @f4 0x1410d7200
namespace f4m_1410d7200 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>
class ScrapHeap;

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
}
}   // namespace f4m_1410d7200

// @f4 0x1410d7240
namespace f4m_1410d7240 {
struct CombatBehaviorFindObject_ObjectData;  // CombatBehaviorFindObject::ObjectData

// BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>
struct CombatBehaviorFindObject_ObjectDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorFindObject_ObjectDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CombatBehaviorFindObject::ObjectData) */);
}
}   // namespace f4m_1410d7240

// @f4 0x1410d7290
namespace f4m_1410d7290 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1410d7290(bool enable);
};

void NiCamera::FUN_1410d7290(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1410d7290

// @f4 0x1410d72c0
namespace f4m_1410d72c0 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* first;
    uint8_t body[0x28];
    RefCounted* second;
    uint8_t tail[0x30];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

static inline void Release(RefCounted* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFn)(RefCounted*, int);
            ((DtorFn)obj->vtable[0])(obj, 1);
        }
    }
}

void FUN_1410d72c0(EntryArray* arr, uint8_t flag)
{
    if (arr->data) {
        if (arr->size) {
            Entry* e = (Entry*)((uint8_t*)arr->data + 0x10);
            uint64_t count = arr->size;
            do {
                Release(e->second);
                Release(e->first);
                e = (Entry*)((uint8_t*)e + 0x68);
                --count;
            } while (count != 0);
        }
        if (flag) {
            arr->Deallocate();
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1410d72c0

// @f4 0x1410d7360
namespace f4m_1410d7360 {
inline long AtomicDecrement(volatile long* v) { return _InterlockedDecrement(v); }

class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t flags);
    volatile long m_uiRefCount;
};

namespace CombatBehaviorFindObject
{
    struct ObjectData
    {
        char pad00[0x10];
        NiRefObject* first;       // 0x10
        char pad18[0x28];
        NiRefObject* second;      // 0x40
        char pad48[0x20];
    };
}

template <class T, class A> class BSTArray;

template <>
class BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1410d7360
void BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    CombatBehaviorFindObject::ObjectData* items = (CombatBehaviorFindObject::ObjectData*)data;
    if (items)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t remaining = n;
            CombatBehaviorFindObject::ObjectData* it = items;
            do
            {
                NiRefObject* b = it->second;
                if (b && AtomicDecrement(&b->m_uiRefCount) == 0)
                    b->DeleteThis(1);
                NiRefObject* a = it->first;
                if (a && AtomicDecrement(&a->m_uiRefCount) == 0)
                    a->DeleteThis(1);
                ++it;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1410d7360

// @f4 0x1410d7400
namespace f4m_1410d7400 {
// src: PC_PDB_2019 0x1410d7400 (declaration types; members are read and written at byte offsets)

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t DAT_1438cce04;
uint8_t* FUN_1402f7c20(uint8_t*, uint8_t*);
void FUN_1402f7b50(uint8_t*, uint8_t*, uint8_t*);

void FUN_1410d7400(uint8_t* self)
{
    uint64_t l18[2];
    uint64_t t0;
    int32_t r1;
    *(uint32_t*)(self) = DAT_1438cce04;
    FUN_1402f7b50(((uint8_t*)l18), 0, 0);
    FUN_1402f7c20((self + 0x8), ((uint8_t*)l18));
    t0 = *(uint64_t*)((uint8_t*)l18 + 0x8);
    if ((t0 != (uint64_t)0)) {
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0)))(t0, 1);
        }
    }
    *(uint32_t*)(self + 0x18) = 0xbf800000u;
    *(float*)(self + 0x1c) = DAT_145c08da0;
    *(float*)(self + 0x20) = DAT_145c08da4;
    *(float*)(self + 0x24) = DAT_145c08da8;
    ((uint32_t*)(self + 0x28))[0] = 0xff7fffffu;
}
}   // namespace f4m_1410d7400

// @f4 0x1410d77a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410d77a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410d77a0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410d77a0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410d77c0
namespace f4m_1410d77c0 {
// Does nothing (an empty override or callback).
void FUN_1410d77c0()
{
}
}   // namespace f4m_1410d77c0

// @f4 0x1410d77d0
namespace f4m_1410d77d0 {
class Object_1410d77d0
{
public:
    virtual void* Delete(uint32_t flags);
    long refCount;      // 0x08
};

struct Ref_1410d77d0
{
    Object_1410d77d0* p;
    ~Ref_1410d77d0() throw()
    {
        Object_1410d77d0* o = p;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Delete(1);
    }
};

struct Elem_1410d77d0
{
    char pad0[0x10];
    Ref_1410d77d0 a;        // 0x10
    char pad18[0x28];
    Ref_1410d77d0 b;        // 0x40
    char pad48[0x20];
};

struct Array_1410d77d0
{
    Elem_1410d77d0* data;

    void FUN_1410d77d0(uint32_t first, uint32_t count);
};

void Array_1410d77d0::FUN_1410d77d0(uint32_t first, uint32_t count)
{
    Elem_1410d77d0* e = data + first;
    for (uint32_t i = 0; i < count; ++i)
        e[i].~Elem_1410d77d0();
}
}   // namespace f4m_1410d77d0

// @f4 0x1410d7840
namespace f4m_1410d7840 {
struct RefObject_1410d7840
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ptr_1410d7840
{
    RefObject_1410d7840* object;
    ~Ptr_1410d7840() throw()
    {
        RefObject_1410d7840* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct Element_1410d7840
{
    char pad00[0x10];
    Ptr_1410d7840 first;        // 0x10
    char pad18[0x40 - 0x18];
    Ptr_1410d7840 second;       // 0x40
    char pad48[0x68 - 0x48];
};

struct Array_1410d7840
{
    Element_1410d7840* data;    // 0x00
};

void FUN_1410d7840(Array_1410d7840* array, uint32_t first, uint32_t count)
{
    Element_1410d7840* element = &array->data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element_1410d7840();
}
}   // namespace f4m_1410d7840

// @f4 0x1410d78b0
namespace f4m_1410d78b0 {
extern "C" void* FUN_1410c0d60(void* self);
extern "C" void FUN_1410c7c40(void* self, int value);
extern "C" void FUN_1410c7be0(void* self);

struct Cls_1410d78b0 {
    uint8_t unk00[0x28];
    bool (__fastcall* fn28)(void*);
    uint8_t unk30;
};

extern "C" void FUN_1410d78b0(Cls_1410d78b0* self, void* arg)
{
    void* r = FUN_1410c0d60(self);
    if (self->fn28(r)) {
        FUN_1410c7c40(arg, 0);
        return;
    }
    if (self->unk30 != 0) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x148) = 1;
    }
    FUN_1410c7be0(arg);
}
}   // namespace f4m_1410d78b0

// @f4 0x1410d7910
namespace f4m_1410d7910 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_1410d7910(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&DAT_146a8c8f0);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    FUN_1410c7c40(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  FUN_1410c7be0(a2);
  return;
}
}   // namespace f4m_1410d7910

// @f4 0x1410d7a30
namespace f4m_1410d7a30 {
// src: reasoned layout from this function: the behavior stack (byte data first; the frame offset at +0x120)
struct ScratchFrameStack {
    uint8_t* data;        // 00
    uint8_t unk08[0x118];
    uint32_t frame;       // 120
};

// src: reasoned layout from this function: the owner (the part read at +0x28)
struct ScratchFrameOwner {
    uint8_t unk00[0x28];
    uint8_t part[8];   // 28
};

// src: reasoned layout from this function: the 16-byte scratch value FUN_1410d3520 fills
struct ScratchValue16 {
    uint64_t first;    // 00
    uint64_t second;   // 08
};

void FUN_1410d3520(ScratchFrameStack* stack, ScratchValue16* scratch, void* part);   // reads the part into the scratch value
void FUN_1410cfdf0(void* frame);                                                     // works on the current frame

// src: the function's name is not known. Reads the owner's +0x28 part through the stack into a scratch value, then runs
// FUN_1410cfdf0 on the current frame.
void FUN_1410d7a30(ScratchFrameOwner* owner, ScratchFrameStack* stack)
{
    {
        ScratchValue16 scratch;
        FUN_1410d3520(stack, &scratch, owner->part);
    }
    FUN_1410cfdf0(stack->data + stack->frame);
}
}   // namespace f4m_1410d7a30

// @f4 0x1410d7a60
namespace f4m_1410d7a60 {
// src: reasoned layout from this function: the behavior stack (byte data first; the frame offset at +0x120)
struct ScratchFrameStack {
    uint8_t* data;        // 00
    uint8_t unk08[0x118];
    uint32_t frame;       // 120
};

// src: reasoned layout from this function: the owner (the part read at +0x28)
struct ScratchFrameOwner {
    uint8_t unk00[0x28];
    uint8_t part[8];   // 28
};

// src: reasoned layout from this function: the 16-byte scratch value FUN_1410d3660 fills
struct ScratchValue16 {
    uint64_t first;    // 00
    uint64_t second;   // 08
};

void FUN_1410d3660(ScratchFrameStack* stack, ScratchValue16* scratch, void* part);   // reads the part into the scratch value
void FUN_1410cf710(void* frame);                                                     // works on the current frame

// src: the function's name is not known. Reads the owner's +0x28 part through the stack into a scratch value, then runs
// FUN_1410cf710 on the current frame.
void FUN_1410d7a60(ScratchFrameOwner* owner, ScratchFrameStack* stack)
{
    {
        ScratchValue16 scratch;
        FUN_1410d3660(stack, &scratch, owner->part);
    }
    FUN_1410cf710(stack->data + stack->frame);
}
}   // namespace f4m_1410d7a60

// @f4 0x1410d7b20
namespace f4m_1410d7b20 {
struct Range_1410d7b20
{
    Range_1410d7b20() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
    float lo, hi;
};

struct CombatBehaviorRepeat
{
    CombatBehaviorRepeat(float limit) throw() : state(3), limit(limit) {}
    uint32_t state; float limit; Range_1410d7b20 range;
};

struct BehaviorStack_1410d7b20
{
    char* data;                 // 0x000
    uint32_t pad08;
    uint32_t top;               // 0x00C
};

struct RepeatNode_1410d7b20
{
    void* vtable;               // 0x00
    char pad08[0x28 - 0x8];
    float limit;                // 0x28
};

struct CombatThreadData_1410d7b20
{
    char pad000[0x8f0];
    void* current;              // 0x8f0
};

extern __declspec(thread) void* DAT_146a8c8f0;

void FUN_14086c050(BehaviorStack_1410d7b20* stack, uint32_t size);
void FUN_1410c7c40(void* context, void* arg);

void FUN_1410d7b20(RepeatNode_1410d7b20* node, BehaviorStack_1410d7b20* stack)
{
    uint32_t top = stack->top + sizeof(CombatBehaviorRepeat);
    FUN_14086c050(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) CombatBehaviorRepeat(node->limit);
    FUN_1410c7c40(DAT_146a8c8f0, 0);
}
}   // namespace f4m_1410d7b20

// @f4 0x1410d7bb0
namespace f4m_1410d7bb0 {
struct FixedString
{
    const void* entry;
};

struct ResourceAcquisition
{
    void* resource;
    uint32_t priority;
    uint32_t flags;
    void* reservation;
};

struct BehaviorBuffer;
void FUN_14086c050(BehaviorBuffer* buffer, uint32_t requiredSize);
ResourceAcquisition* FUN_1410c6310(ResourceAcquisition* record, const FixedString& resourceName,
                                   uint32_t priority, uint32_t flags);
void FUN_1410c63f0(ResourceAcquisition* record);

struct BehaviorBuffer
{
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
    std::aligned_storage<0x108, 8>::type writerState;
    uint32_t recordCount;
    uint32_t recordOffset;
    uint32_t activeResourceOffset;

    ResourceAcquisition* AppendResource()
    {
        const uint32_t newSize = size + sizeof(ResourceAcquisition);
        FUN_14086c050(this, newSize);
        const uint32_t offset = size;
        size = newSize;
        return reinterpret_cast<ResourceAcquisition*>(data + offset);
    }
};

struct AcquireResourceNode
{
    std::aligned_storage<0x28, 8>::type nodeState;
    FixedString resourceName;
    uint32_t priority;
    uint32_t flags;
};

void FUN_1410d7bb0(const AcquireResourceNode* node, BehaviorBuffer* buffer)
{
    ResourceAcquisition* record = buffer->AppendResource();
    if (record)
        FUN_1410c6310(record, node->resourceName, node->priority, node->flags);

    FUN_1410c63f0(reinterpret_cast<ResourceAcquisition*>(buffer->data + buffer->activeResourceOffset));
}
}   // namespace f4m_1410d7bb0

// @f4 0x1410d7c10
namespace f4m_1410d7c10 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_1410cd210(void* self);

struct Cls_1410d7c10 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_1410d7c10(void* self, Cls_1410d7c10* obj)
{
    uint32_t old = obj->offset0c;
    uint32_t newOffset = old + 0x20;
    FUN_14086c050(obj, newOffset);
    uint32_t prev = obj->offset0c;
    obj->offset0c = newOffset;
    uint8_t* p = obj->data + prev;
    if (p != nullptr) {
        FUN_141b10fd0(p);
        FUN_141b10d00(p + 0x10);
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    void* target = obj->data + obj->offset120;
    FUN_1410cd210(target);
}
}   // namespace f4m_1410d7c10

// @f4 0x1410d7c70
namespace f4m_1410d7c70 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float DAT_145ac7a08;
// The value of a game setting.  src: reasoned (.data, a setting's value at +8)
extern float DAT_143724c68;

// A timer in the combat code: when it started and how long it runs.  src: reasoned
struct CombatTimer {
    CombatTimer() : startTime(-FLT_MAX), duration(-FLT_MAX) {}

    // Starts the timer now.  src: reasoned
    void Start(float length)
    {
        startTime = DAT_145ac7a08;
        duration = length;
    }

    float startTime;
    float duration;
};

// A behavior that uses a turret.  src: RTTI (name); layout src: reasoned (one timer)
class CombatBehaviorUseTurret {
public:
    // Starts the turret timer.  src: reasoned
    void Enter() { timer.Start(DAT_143724c68); }

    CombatTimer timer;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorUseTurret))) CombatBehaviorUseTurret;
    thread->GetObject<CombatBehaviorUseTurret>()->Enter();
}
}   // namespace f4m_1410d7c70

// @f4 0x1410d7ce0
namespace f4m_1410d7ce0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class Actor;

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float FUN_14108e920(Actor* target);

    uint8_t pad000[0x6D];
    bool fleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14103f8d0();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1408a0b90();

    uint8_t pad000[0x48];
    CombatState* state;
    CombatInventory* inventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorOwner {
    uint8_t pad000[0x68];
    CombatController* controller;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorOwner* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// An object a combat actor tries to pick up.  src: RTTI (name); layout src: reasoned (0x30 bytes)
struct CombatAcquireObject {
    uint8_t pad000[0x30];
};

// The context CombatBehaviorContextAcquireObject behaviors run in.  src: RTTI
class CombatBehaviorContextAcquireObject {
public:
    // CombatBehaviorContextAcquireObject::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410cc7f0();
    void Enter() { FUN_1410cc7f0(); }

    // CombatBehaviorContextAcquireObject::CheckObject(CombatAcquireObject&)  // src: modding community (Buffout 4 PDB)
    bool FUN_1410cd0b0(CombatAcquireObject& object);
    // CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Fail(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410d7f70();

    // Fails when either object can no longer be acquired.  src: reasoned
    void Update()
    {
        if (!FUN_1410cd0b0(first) || !FUN_1410cd0b0(second)) {
            FUN_1410d7f70();
        }
    }

    CombatAcquireObject first;
    CombatAcquireObject second;
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextAcquireObject* context = object.Get<CombatBehaviorContextAcquireObject>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1410d7ce0

// @f4 0x1410d7dc0
namespace f4m_1410d7dc0 {
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Exit
// Pops the caller's saved thread context off the behaviour thread's stack, exits the
// acquire context and releases the context frame it occupied.  // src: PDB 1.10.155

struct CombatBehaviorThread;

struct CombatBehaviorStack                     // src: PDB 1.10.155
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

struct CombatBehaviorObjectPtr                 // src: PDB 1.10.155
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        uint32_t uiStackIndex;           // 0x08
        uint64_t uiStackIndexAndPad;     // 0x08: popped and restored with its padding as one value
    };
};

struct BSTSmallArrayHeapAllocatorCore          // src: PDB 1.10.155
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

struct CombatBehaviorStackFrame                // BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  src: PDB 1.10.155
{
    const void* pNode;
    uint32_t uiOffset;
    uint32_t uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                  // 0x000
    uint8_t InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    uint32_t uiSize;                                           // 0x108
};

struct CombatBehaviorThread                    // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    uint32_t uiStackPosition;                      // 0x120
    uint32_t uiReserved;                           // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
};

// CombatStaticBlackboardMemberArray<...>  src: PDB 1.10.155
struct CombatStaticBlackboardMemberArray
{
    BSTArrayHeapAllocator MemberArray;   // 0x00
    BSTArrayBase MemberArrayBase;        // 0x10
    uint32_t uiPad;                      // 0x14
    uint32_t uiMemberSize;               // 0x18
};

void FUN_1410ccb20(void* pContext);                  // CombatBehaviorContextAcquireObject::Exit
void FUN_1410d6290(void* pContext);                  // CombatBehaviorContextAcquireObject::~CombatBehaviorContextAcquireObject
CombatStaticBlackboardMemberArray* FUN_1410d8d10();  // CombatStaticBlackboardMemberArray<...>::QInstance

void FUN_1410d7dc0(void* pNode, CombatBehaviorThread* apThread)
{
    uint8_t* pFrame = apThread->Stack.pBuffer + (apThread->Stack.uiSize - 16);
    CombatBehaviorThread* pSavedThread = *reinterpret_cast<CombatBehaviorThread**>(pFrame);
    uint64_t uiSavedStackIndex = *reinterpret_cast<uint64_t*>(pFrame + 8);
    apThread->Stack.uiSize -= 16;

    CombatBehaviorThread* pContextThread = apThread->ContextPtr.pThread;
    CombatBehaviorStackFrame* pFrames =
        pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
            ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
            : reinterpret_cast<CombatBehaviorStackFrame*>(
                pContextThread->StackFrameArray.Allocator.Buffer.pExternal);

    FUN_1410ccb20(pContextThread->Stack.pBuffer + pFrames[apThread->ContextPtr.uiStackIndex].uiOffset);

    uint32_t uiMemberSize = (FUN_1410d8d10()->uiMemberSize + 3) & 0xFFFFFFFC;
    uint32_t uiFrameSize = uiMemberSize + 104;

    FUN_1410d6290(apThread->Stack.pBuffer + (apThread->Stack.uiSize - uiFrameSize));

    uint32_t uiPaddedFrameSize = (uiFrameSize + 3) & 0xFFFFFFFC;
    uint32_t* pStackSize = &apThread->Stack.uiSize;

    *pStackSize -= uiPaddedFrameSize;
    apThread->ContextPtr.pThread = pSavedThread;
    apThread->ContextPtr.uiStackIndexAndPad = uiSavedStackIndex;
}
}   // namespace f4m_1410d7dc0

// @f4 0x1410d7e70
namespace f4m_1410d7e70 {
extern void FUN_1410d44b0(void* value);

void FUN_1410d7e70(void*, void* value)
{
    FUN_1410d44b0(value);
}
}   // namespace f4m_1410d7e70

// @f4 0x1410d7e80
namespace f4m_1410d7e80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    uint8_t pad8[0x10];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void FUN_1410d7e80(void* apArg1, Object* apArg2)
{
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)(apArg2->mc - 0x48)));
    if (sub->m18 != 0)
    {
        Object3* value2 = sub->m18;
        long count0 = _InterlockedDecrement((long*)&sub->m18->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg2->mc += -0x48;
}
}   // namespace f4m_1410d7e80

// @f4 0x1410d7ee0
namespace f4m_1410d7ee0 {
extern "C" void FUN_1410d5ea0(void* self);

struct Cls_1410d7ee0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

struct RefObj_1410d7ee0 {
    void** vtable;
    volatile long refCount;
};

struct Buf_1410d7ee0 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset;
};

extern "C" void FUN_1410d7ee0(void* self, Buf_1410d7ee0* buf)
{
    Cls_1410d7ee0* obj = reinterpret_cast<Cls_1410d7ee0*>(buf->data + (buf->offset - 0x20));
    RefObj_1410d7ee0* p = static_cast<RefObj_1410d7ee0*>(obj->ptr18);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(*)(void*)>(p->vtable[1])(p);
        }
    }
    FUN_1410d5ea0(obj);
    buf->offset -= 0x20;
}
}   // namespace f4m_1410d7ee0

// @f4 0x1410d7f30
namespace f4m_1410d7f30 {
extern "C" {
    void FUN_14116e6e0(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

void FUN_1410d7f30(TargetObject* self, TargetObject* unk_arg1) {
    uint32_t size = unk_arg1->unk_field_2;
    void* base = unk_arg1->unk_field_0;
    
    size -= 8;
    void* target_ptr = (uint8_t*)base + size;
    
    FUN_14116e6e0(target_ptr);
    
    unk_arg1->unk_field_2 -= 8;
}
}   // namespace f4m_1410d7f30

// @f4 0x1410d7f60
namespace f4m_1410d7f60 {
// src: RTTI
class CombatBehaviorUseTurret;

template<typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ShrinkChildCount(void* node);
};

// Virtual slot 3: decrements the signed child counter at +0x0C of the given
// node by 8. Named after the identical twin bound at 0x14086fe70.
// src: reasoned name
template<typename T>
void CombatBehaviorTreeNodeObjectBase<T>::ShrinkChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -8;
}

template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::ShrinkChildCount(void* node);
}   // namespace f4m_1410d7f60

// @f4 0x1410d7f70
namespace f4m_1410d7f70 {
struct ScrapStackEntry_1410d7f70
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410d7f70
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410d7f70* heap;
        ScrapStackEntry_1410d7f70 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410d7f70* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410d7f70& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410d7f70
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410d7f70 entries; // 010
};

__declspec(thread) extern ScrapStack_1410d7f70* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_1410d7f70* stack, bool flag);
void FUN_1410c7be0(ScrapStack_1410d7f70* stack);
void FUN_1410c7e40(ScrapStack_1410d7f70* stack);

void FUN_1410d7f70(void* address)
{
    ScrapStack_1410d7f70* stack = DAT_146a8c8f0;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        FUN_1410c7fd0(stack, true);
        FUN_1410c7be0(stack);
    }
    else
    {
        FUN_1410c7e40(stack);
    }
}
}   // namespace f4m_1410d7f70

// @f4 0x1410d7fe0
namespace f4m_1410d7fe0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_1410d7fe0(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FUN_140885ea0(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_1410d7fe0
