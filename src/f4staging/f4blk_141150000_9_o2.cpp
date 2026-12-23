// src/f4staging/f4blk_141150000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <new>
#include <atomic>
#include <float.h>

// @f4 0x141159070
namespace f4m_141159070 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int DAT_145ad9788;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141159070(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    --DAT_145ad9788;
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
}   // namespace f4m_141159070

// @f4 0x141159100
namespace f4m_141159100 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int DAT_145ad9788;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141159100(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    --DAT_145ad9788;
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
}   // namespace f4m_141159100

// @f4 0x141159190
namespace f4m_141159190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141159190(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141159190

// @f4 0x141159200
namespace f4m_141159200 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141159200(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141159200

// @f4 0x141159270
namespace f4m_141159270 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141159270(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_141159270

// @f4 0x141159300
namespace f4m_141159300 {
// A reference-counted engine object: virtual table at +0x00, count at +0x08.
// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;  // +0x08
};

// A pointer that holds one reference to its object.  src: RTTI (NiPointer)
struct NiPointer {
    NiRefObject* object;  // +0x00
};

// The combat path controller this destructor belongs to.  src: RTTI (DiveBombPathController)
struct DiveBombPathController : NiRefObject {
    NiPointer member;  // +0x10
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* heap, int32_t* state);
extern "C" void FUN_141b0f2e0(void* heap, void* block, int32_t mode);
extern "C" void FUN_14108a530(NiRefObject* object);

// Releases the controller's member, runs the base destructor and, when asked,
// returns the block to the engine heap.  src: RTTI (DiveBombPathController vtable)
void* ScalarDeletingDestructor(DiveBombPathController* self, unsigned int flags)
{
    NiRefObject* object = self->member.object;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    FUN_14108a530(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141159300

// @f4 0x141159370
namespace f4m_141159370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class WeightedRandomChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141159370

// @f4 0x1411593a0
namespace f4m_1411593a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411593a0

// @f4 0x1411593d0
namespace f4m_1411593d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFlyingAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411593d0

// @f4 0x141159400
namespace f4m_141159400 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141159400

// @f4 0x141159430
namespace f4m_141159430 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141159430

// @f4 0x141159460
namespace f4m_141159460 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141159460

// @f4 0x141159490
namespace f4m_141159490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLandNearby;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141159490

// @f4 0x1411594c0
namespace f4m_1411594c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411594c0

// @f4 0x1411594f0
namespace f4m_1411594f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411594f0

// @f4 0x141159520
namespace f4m_141159520 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141159520

// @f4 0x141159550
namespace f4m_141159550 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141159550

// @f4 0x141159580
namespace f4m_141159580 {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* FUN_141159580(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace f4m_141159580

// @f4 0x141159660
namespace f4m_141159660 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
public:
    uint32_t FUN_141159660();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141159660()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_141159660

// @f4 0x1411596a0
namespace f4m_1411596a0 {
struct BSPathingGoal;  // BSPathingGoal
class ScrapHeap;

// BSTArray<BSPathingGoal, BSScrapArrayAllocator>
struct BSPathingGoalArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingGoalArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(BSPathingGoal) */);
}
}   // namespace f4m_1411596a0

// @f4 0x1411596e0
namespace f4m_1411596e0 {
extern "C" void FUN_141b11be0(void* self);

struct FUN_140516970_Struct {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x3F8];
    uint32_t unk408;
};

extern "C" void FUN_1411596e0(FUN_140516970_Struct* self, uint8_t flag)
{
    void* ptr;
    if ((self->flags & 0x80000000U) != 0) {
        ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        if (flag != 0) {
            FUN_141b11be0(self);
        }
        self->unk408 = 0;
    }
}
}   // namespace f4m_1411596e0

// @f4 0x141159720
namespace f4m_141159720 {
void FUN_1424891c0(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_141159720(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_1424891c0((uint64_t)(value1));
        value1 = value1 + 0x50;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_141159720

// @f4 0x141159790
namespace f4m_141159790 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() {}
    virtual ~CombatPathController();

    NiPointer<void> path;
};

// Steers a flying actor into a dive.  src: RTTI (vtable name); layout src: reasoned
class DiveBombPathController : public CombatPathController {
public:
    DiveBombPathController()
    {
    }
    ~DiveBombPathController();

    Counter state;
};

// Allocates and constructs a new DiveBombPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x20, 0, false);  // sizeof(DiveBombPathController)
    return memory ? new (memory) DiveBombPathController : 0;
}
}   // namespace f4m_141159790

// @f4 0x141159800
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141159800 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141159800(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141159800
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141159820
namespace f4m_141159820 {
// Does nothing (an empty override or callback).
void FUN_141159820()
{
}
}   // namespace f4m_141159820

// @f4 0x141159830
namespace f4m_141159830 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

struct PathLocation;
extern void FUN_1424891c0(PathLocation* location);

struct PathLocation {
    float position[3];
    unsigned char locationData[36];
    ~PathLocation() { FUN_1424891c0(this); }
};

class BSPathingGoal {
    unsigned char goalData[16];
    PathLocation location;
    unsigned char remainingData[16];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x141159830
void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSPathingGoal* first = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSPathingGoal();
}
}   // namespace f4m_141159830

// @f4 0x141159880
namespace f4m_141159880 {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    void* pCurrentNode;                 // 0x138
};

// src: PDB 1.10.155
struct WeightedRandomChildSelector
{
    char pad0[4];
};

// src: PDB 1.10.155
struct CombatBehaviorFallbackSelector
{
    char pad0[4];                          // 0x00
    WeightedRandomChildSelector selector;  // 0x04
    unsigned int uiCurrentChild;           // 0x08
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// WeightedRandomChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall FUN_1410c3b90(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7fd0(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7be0(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7c40(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Enter  // src: PDB 1.10.155
void __fastcall FUN_141159880(CombatBehaviorFallbackSelector* thisptr)
{
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    void* currentNode = thread->pCurrentNode;
    unsigned int child = FUN_1410c3b90(&thisptr->selector, currentNode, thisptr->uiCurrentChild);
    thisptr->uiCurrentChild = child;

    if (child != -1)
    {
        FUN_1410c7c40(DAT_146a8c8f0, child);
    }
    else
    {
        FUN_1410c7fd0(DAT_146a8c8f0, true);
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_141159880

// @f4 0x141159900
namespace f4m_141159900 {
extern "C" void* FUN_1410c0ca0(void* self);
extern "C" void FUN_1410c7c40(void* self, int flag);
extern "C" void FUN_1410c7be0(void* self);

struct Cls_141159900 {
    uint8_t unk00[0x28];
    int (__fastcall* unk28)(void*);
    uint8_t unk30[8];
    uint8_t unk38;
};

struct Cls_141159900_arg {
    uint8_t unk00[0x148];
    int unk148;
};

extern "C" void FUN_141159900(Cls_141159900* self, Cls_141159900_arg* arg)
{
    void* rax = FUN_1410c0ca0(self);
    void* rcx;
    if (rax != nullptr) {
        rcx = reinterpret_cast<uint8_t*>(rax) + 0x128;
    } else {
        rcx = nullptr;
    }
    int result = self->unk28(rcx);
    if (result == *reinterpret_cast<int*>(self->unk30)) {
        FUN_1410c7c40(arg, 0);
        return;
    }
    if (self->unk38 != 0) {
        arg->unk148 = 1;
    }
    FUN_1410c7be0(arg);
}
}   // namespace f4m_141159900

// @f4 0x141159970
namespace f4m_141159970 {
extern "C" void* FUN_1410c9860(void* self);
extern "C" void* FUN_1410c97a0(void* self);
extern "C" void FUN_1410c7c40(void* self, int flag);
extern "C" void FUN_1410c7be0(void* self);

struct Cls_141159970 {
    uint8_t unk00[0x28];
    bool (*unk28)(void*, void*);
    uint8_t unk30[8];
    uint8_t unk38;
};

extern "C" void FUN_141159970(Cls_141159970* self, void* arg)
{
    void* rbx = FUN_1410c9860(&self->unk30[1]);
    void* rax = FUN_1410c97a0(&self->unk30[0]);
    if (!self->unk28(rax, rbx)) {
        FUN_1410c7c40(arg, 0);
        return;
    }
    if (self->unk38 != 0) {
        *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(arg) + 0x148) = 1;
    }
    FUN_1410c7be0(arg);
}
}   // namespace f4m_141159970

// @f4 0x1411599f0
namespace f4m_1411599f0 {
struct CombatTarget {
    void FUN_1410c7be0();

    uint8_t unk00[0x148];
    uint32_t dirty;
};

struct CombatGroup {
    uint8_t unk00[0x128];
    uint8_t members[8];
};

struct CombatWatcher {
    CombatGroup* FUN_1410c0ca0();
    void FUN_1411599f0(CombatTarget* target);

    uint8_t unk00[0x28];
    int32_t (*getState)(void* members);
    int32_t lastState;
};

// Marks the target dirty when the group state changed, then updates it.
void CombatWatcher::FUN_1411599f0(CombatTarget* target) {
    CombatGroup* group = FUN_1410c0ca0();
    if (getState(group ? group->members : 0) != lastState) {
        target->dirty = 1;
    }
    target->FUN_1410c7be0();
}
}   // namespace f4m_1411599f0

// @f4 0x141159a40
namespace f4m_141159a40 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141150d00(void* self);
extern "C" uint32_t DAT_145ad9788;

struct BSSimpleList_141159a40 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct Target_141159a40 {
    uint8_t unk00[0x28];
    float unk28;
};

struct Entry_141159a40 {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
};

extern "C" void FUN_141159a40(Target_141159a40* self, BSSimpleList_141159a40* list)
{
    uint32_t newOffset = list->unk0c + 0x18;
    FUN_14086c050(list, newOffset);
    uint32_t oldOffset = list->unk0c;
    list->unk0c = newOffset;
    Entry_141159a40* entry = (Entry_141159a40*)((uint8_t*)list->unk00 + oldOffset);
    if (entry != nullptr) {
        float value = self->unk28;
        ++DAT_145ad9788;
        entry->unk00 = 0;
        entry->unk08 = 0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        entry->unk10 = value;
    }
    void* tail = (uint8_t*)list->unk00 + list->unk120;
    FUN_141150d00(tail);
}
}   // namespace f4m_141159a40

// @f4 0x141159ab0
namespace f4m_141159ab0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141151370(void* self);
extern "C" uint32_t DAT_145ad9788;

struct BSSimpleList_141159a40 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct Target_141159a40 {
    uint8_t unk00[0x28];
    float unk28;
};

struct Entry_141159a40 {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
};

extern "C" void FUN_141159ab0(Target_141159a40* self, BSSimpleList_141159a40* list)
{
    uint32_t newOffset = list->unk0c + 0x18;
    FUN_14086c050(list, newOffset);
    uint32_t oldOffset = list->unk0c;
    list->unk0c = newOffset;
    Entry_141159a40* entry = (Entry_141159a40*)((uint8_t*)list->unk00 + oldOffset);
    if (entry != nullptr) {
        float value = self->unk28;
        ++DAT_145ad9788;
        entry->unk00 = 0;
        entry->unk08 = 0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        entry->unk10 = value;
    }
    void* tail = (uint8_t*)list->unk00 + list->unk120;
    FUN_141151370(tail);
}
}   // namespace f4m_141159ab0

// @f4 0x141159b20
namespace f4m_141159b20 {
extern __declspec(thread) uint32_t DAT_146a8c8f0;
extern void FUN_14086c050(uint64_t, uint32_t);
extern void FUN_1410c7c40(uint64_t, uint64_t);

void FUN_141159b20(int64_t argument1,int64_t *argument2)
{
  uint32_t value1;
  uint32_t *value2;
  int value3;

  value3 = *(int *)((int64_t)argument2 + 0xc) + 0x10;
  FUN_14086c050((uint64_t)(argument2), (uint32_t)(value3));
  value1 = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(int *)((int64_t)argument2 + 0xc) = value3;
  value2 = (uint32_t *)((uint64_t)value1 + *argument2);
  if (value2 != (uint32_t *)0x0) {
    *value2 = *(uint32_t *)(argument1 + 0x28);
    value2[1] = 0x3a83126f;
    value2[2] = 0xff7fffff;
    value2[3] = 0xff7fffff;
  }
  FUN_1410c7c40((uint64_t)(*(uint64_t *)
                 &DAT_146a8c8f0), (uint64_t)(0));
  return;
}
}   // namespace f4m_141159b20

// @f4 0x141159ba0
namespace f4m_141159ba0 {
extern "C" {
void FUN_14086c050(void* buffer, uint32_t byteCount);
void FUN_141159880(void* record);
}

// A growable work buffer with a write cursor and a cached secondary index.
struct WorkBuffer {
    void* data;        // 0x000
    uint32_t reserved; // 0x008
    uint32_t count;    // 0x00c
    uint64_t unk010;  // 0x010
    uint64_t unk018;  // 0x018
    uint64_t unk020;  // 0x020
    uint64_t unk028;  // 0x028
    uint64_t unk030;  // 0x030
    uint64_t unk038;  // 0x038
    uint64_t unk040;  // 0x040
    uint64_t unk048;  // 0x048
    uint64_t unk050;  // 0x050
    uint64_t unk058;  // 0x058
    uint64_t unk060;  // 0x060
    uint64_t unk068;  // 0x068
    uint64_t unk070;  // 0x070
    uint64_t unk078;  // 0x078
    uint64_t unk080;  // 0x080
    uint64_t unk088;  // 0x088
    uint64_t unk090;  // 0x090
    uint64_t unk098;  // 0x098
    uint64_t unk0A0;  // 0x0a0
    uint64_t unk0A8;  // 0x0a8
    uint64_t unk0B0;  // 0x0b0
    uint64_t unk0B8;  // 0x0b8
    uint64_t unk0C0;  // 0x0c0
    uint64_t unk0C8;  // 0x0c8
    uint64_t unk0D0;  // 0x0d0
    uint64_t unk0D8;  // 0x0d8
    uint64_t unk0E0;  // 0x0e0
    uint64_t unk0E8;  // 0x0e8
    uint64_t unk0F0;  // 0x0f0
    uint64_t unk0F8;  // 0x0f8
    uint64_t unk100;  // 0x100
    uint64_t unk108;  // 0x108
    uint64_t unk110;  // 0x110
    uint64_t unk118;  // 0x118
    uint32_t tailIndex; // 0x120
};

// Reserves a 12-byte record, initializes it, then hands the secondary record to the next stage.
void FUN_141159ba0(void* self, WorkBuffer* buffer)
{
    const uint32_t newCount = buffer->count + 0xC;
    FUN_14086c050(buffer, newCount);

    const uint32_t oldCount = buffer->count;
    buffer->count = newCount;

    void* record = reinterpret_cast<char*>(buffer->data) + oldCount;
    if (record) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(record) + 4) = 0;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(record) + 8) = 0xFFFFFFFFu;
    }

    void* tail = reinterpret_cast<char*>(buffer->data) + buffer->tailIndex;
    FUN_141159880(tail);
}
}   // namespace f4m_141159ba0

// @f4 0x141159bf0
namespace f4m_141159bf0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14114ebf0(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_141159bf0(void* unused_rcx, Target_140885b10* self)
{
    uint32_t newSize = self->size + 8;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    FUN_14114ebf0(tail);
}
}   // namespace f4m_141159bf0

// @f4 0x141159c40
namespace f4m_141159c40 {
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

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A point in 3D space.  src: modding community (Buffout 4 PDB)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The zero point.  src: reasoned (.data, copied into new behaviors)
extern NiPoint3 DAT_145c08da0;

// A behavior that attacks while flying.  src: RTTI (name); layout src: reasoned (0x30 bytes)
class CombatBehaviorFlyingAttack {
public:
    CombatBehaviorFlyingAttack() : first(0), second(0), third(0), targetPoint(DAT_145c08da0), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // The behavior's Enter (the PDB has no name at this address).  src: reasoned
    void FUN_141152000();
    void Enter() { FUN_141152000(); }

    void* first;  // src: reasoned (three pointers, cleared)
    void* second;
    void* third;
    NiPoint3 targetPoint;  // src: reasoned (starts at the zero point)
    float startTime;  // src: reasoned (-FLT_MAX: never)
    float endTime;
    uint32_t unset2c;  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFlyingAttack))) CombatBehaviorFlyingAttack;
    thread->GetObject<CombatBehaviorFlyingAttack>()->Enter();
}
}   // namespace f4m_141159c40

// @f4 0x141159cd0
namespace f4m_141159cd0 {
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

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// How many ground attack behaviors exist.  src: reasoned (counted up by the constructor)
extern uint32_t DAT_145ad9784;

// A behavior that attacks from the ground.  src: RTTI (name); layout src: reasoned
// Counts the objects of a behavior type.  src: reasoned (the count goes up before the fields are set)
struct CombatBehaviorGroundAttackCounter {
    CombatBehaviorGroundAttackCounter() { ++DAT_145ad9784; }
};

class CombatBehaviorGroundAttack : public CombatBehaviorGroundAttackCounter {
public:
    CombatBehaviorGroundAttack() : time1(-FLT_MAX), time2(-FLT_MAX) {}

    // CombatBehaviorGroundAttack::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411503c0();
    void Enter() { FUN_1411503c0(); }

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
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
void CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorGroundAttack))) CombatBehaviorGroundAttack;
    thread->GetObject<CombatBehaviorGroundAttack>()->Enter();
}
}   // namespace f4m_141159cd0

// @f4 0x141159d30
namespace f4m_141159d30 {
extern int DAT_145ad9780;           // CombatBehaviorHover instance counter

struct CombatBehaviorStack {
    void CheckBuffer(unsigned int uiSize) throw();

    char* pData;                // 0x00
    uint32_t pad08;
    uint32_t uiTop;             // 0x0c
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;  // 0x00
    char pad10[0x120 - 0x10];
    uint32_t uiStackPosition;   // 0x120
};

struct CombatBehaviorCounted {
    CombatBehaviorCounted() throw() { ++DAT_145ad9780; }
};

struct AITimer
{
    AITimer() throw() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fStartTime;
    float fTargetTime;
};

struct ZeroPtr_141159d30 { ZeroPtr_141159d30() throw() : p(0) {} void* p; };

class CombatBehaviorHover : public CombatBehaviorCounted {
public:
    void Enter() throw();

    ZeroPtr_141159d30 pA;
    ZeroPtr_141159d30 pB;
    AITimer TimerA;
    AITimer TimerB;
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Slot1();
};

template <class Node>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode {
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x141159d30
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorHover>::Enter(CombatBehaviorThread* apThread) const
{
    uint32_t top = apThread->Stack.uiTop + sizeof(CombatBehaviorHover);
    apThread->Stack.CheckBuffer(top);
    uint32_t offset = apThread->Stack.uiTop;
    apThread->Stack.uiTop = top;
    new (apThread->Stack.pData + offset) CombatBehaviorHover();
    ((CombatBehaviorHover*)(apThread->Stack.pData + apThread->uiStackPosition))->Enter();
}

template class CombatBehaviorTreeNodeObject<CombatBehaviorHover>;
}   // namespace f4m_141159d30

// @f4 0x141159da0
namespace f4m_141159da0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141150d00(void* self);
extern "C" int DAT_145ad9788;

struct Cls_141159da0 {
    void* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t f120;
};

extern "C" void FUN_141159da0(Cls_141159da0* self, Cls_141159da0* other)
{
    uint32_t ebx = other->count + 0x18;
    FUN_14086c050(other, ebx);
    uint32_t ecx = other->count;
    other->count = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(other->data) + ecx;
    if (rcx != nullptr) {
        ++DAT_145ad9788;
        *reinterpret_cast<uint32_t*>(rcx + 0x10) = 0x7f7fffff;
        *reinterpret_cast<uint64_t*>(rcx) = 0;
        *reinterpret_cast<uint64_t*>(rcx + 8) = 0;
    }
    uint32_t ecx2 = other->f120;
    uint8_t* rcx2 = static_cast<uint8_t*>(other->data) + ecx2;
    FUN_141150d00(rcx2);
}
}   // namespace f4m_141159da0

// @f4 0x141159e00
namespace f4m_141159e00 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141150030(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void FUN_141159e00(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    FUN_14086c050(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    FUN_141150030(target);
}
}   // namespace f4m_141159e00

// @f4 0x141159e60
namespace f4m_141159e60 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1411526f0(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_141159e60(void* unused_rcx, Target_140885b10* self)
{
    uint32_t newSize = self->size + 8;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    FUN_1411526f0(tail);
}
}   // namespace f4m_141159e60

// @f4 0x141159eb0
namespace f4m_141159eb0 {
// Grows the buffer to the requested size.  src: traced callee
extern "C" void FUN_14086c050(void* buffer, uint32_t size);

// Initialises the sub-object at the end of the data.  src: traced callee
extern "C" void FUN_141151750(void* subObject);

// The 0x20-byte element appended to the buffer.  src: reasoned name
struct FloatQuad {
    uint64_t word0;  // 0x00
    uint64_t word8;  // 0x08
    float min10;     // 0x10
    float min14;     // 0x14
    float min18;     // 0x18
    float min1c;     // 0x1c
};

// The growable buffer: the data block at 0 and the size at 0x0c, with a
// sub-object offset at 0x120.  src: reasoned name
struct FloatBuffer {
    void* data;             // 0x000
    uint8_t pad08[0x04];    // 0x008
    uint32_t size;          // 0x00c
    uint8_t pad10[0x110];   // 0x010
    uint32_t subOffset;     // 0x120
};

// Appends a default element and returns the sub-object behind the data.
// src: reasoned name
void FloatBuffer_Append(void* unused, FloatBuffer* buffer)
{
    uint32_t newSize = buffer->size;
    newSize += 0x20;
    FUN_14086c050(buffer, newSize);

    uint32_t offset = buffer->size;
    buffer->size = newSize;

    FloatQuad* element = (FloatQuad*)((char*)buffer->data + offset);
    if (element != NULL) {
        element->min10 = -3.402823466e38f;
        element->min14 = -3.402823466e38f;
        uint64_t& word0 = element->word0;
        word0 = 0;
        element->min18 = -3.402823466e38f;
        element->min1c = -3.402823466e38f;
        element->word8 = 0;
    }

    FUN_141151750((char*)buffer->data + buffer->subOffset);
}
}   // namespace f4m_141159eb0

// @f4 0x141159f20
namespace f4m_141159f20 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorTakeoff {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorTakeoff::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_14114ea40();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorTakeoff::Context>();
    thread->GetObject<CombatBehaviorTakeoff>()->FUN_14114ea40();
}
}   // namespace f4m_141159f20

// @f4 0x141159f60
namespace f4m_141159f60 {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>,
// virtual slot 3 (RTTI). Subtracts 0xC from the int at offset 0xC of its argument.
struct BehaviorNodeState
{
	int unk00;
	int unk04;
	int unk08;
	int unk0C;
};

class CombatBehaviorTreeNodeObjectBase
{
public:
	void FUN_141159f60(BehaviorNodeState* state);
};

void CombatBehaviorTreeNodeObjectBase::FUN_141159f60(BehaviorNodeState* state)
{
	state->unk0C += -12;
}
}   // namespace f4m_141159f60

// @f4 0x141159f70
namespace f4m_141159f70 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void FUN_141159f70(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141159f70

// @f4 0x141159fb0
namespace f4m_141159fb0 {
extern void FUN_141156460(void* value);

void FUN_141159fb0(void*, void* value)
{
    FUN_141156460(value);
}
}   // namespace f4m_141159fb0

// @f4 0x141159fc0
namespace f4m_141159fc0 {
extern int32_t DAT_145ad9784;

struct RefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;

    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    RefObject* first;
    RefObject* second;
    uint64_t extra;
};

struct BehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t offset;
};

void FUN_141159fc0(void* self, BehaviorStack* stack) {
    uint32_t newOffset = stack->offset - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(stack->data + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --DAT_145ad9784;
    stack->offset -= sizeof(StackEntry);
}
}   // namespace f4m_141159fc0
