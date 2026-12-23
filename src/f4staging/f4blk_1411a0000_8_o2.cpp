// src/f4staging/f4blk_1411a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1411a8040
namespace f4m_1411a8040 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d75d28[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path);
void FUN_1411a51a0(void* request);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* CombatPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d75d28;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411a51a0(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411a8040

// @f4 0x1411a80e0
namespace f4m_1411a80e0 {
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,
// CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'  // src: PDB 1.10.155
// Tears down the combat path object and, when asked to, frees it through the memory manager.

struct CombatPathingRequest
{
    void** __vftable;       // +0x00
    long refCount;          // +0x08 (BSIntrusiveRefCounted)
};

struct CombatPathT
{
    void* __vftable;        // +0x00
    char pad_0x08[0x0C];    // +0x08
    unsigned int eState;    // +0x14
    char pad_0x18[0x28];    // +0x18
    CombatPathingRequest* spRequest; // +0x40
    char GoalData[1];       // +0x48 (CombatPathingGoalPolicySearchWander, size unknown)
};

extern void* DAT_142d761c8;           // vtable
extern unsigned char DAT_1438cc980[]; // memory manager initialization buffer
extern unsigned int DAT_1438cce00;    // memory manager initialization fence

void __fastcall FUN_1411d9840(CombatPathT* self);                          // CombatPath::Fail
void __fastcall FUN_1411a5250(void* goalData);                             // CombatPathingGoalPolicySearchWander::~...
void __fastcall FUN_1411d8ee0(CombatPathT* self);                         // CombatPath::~CombatPath
void __fastcall FUN_141b0f2e0(void* buffer, const void* memory, bool aligned); // MemoryManager::Deallocate
void __fastcall FUN_141b0f450(void* buffer, unsigned int* fence);         // MemoryManager::UpdateInitState

CombatPathT* FUN_1411a80e0(CombatPathT* self, int flags)
{
    self->__vftable = &DAT_142d761c8;

    if ((self->eState - 1) <= 3)
        FUN_1411d9840(self);

    FUN_1411a5250(self->GoalData);

    CombatPathingRequest* pRequest = self->spRequest;
    if (pRequest != nullptr && _InterlockedDecrement(&pRequest->refCount) == 0)
        ((void(__fastcall*)(CombatPathingRequest*, int))pRequest->__vftable[0])(pRequest, 1);

    FUN_1411d8ee0(self);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1411a80e0

// @f4 0x1411a8180
namespace f4m_1411a8180 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int* state);

// A reference-counted engine object.  src: reasoned name
struct Reference
{
    virtual ~Reference();
    virtual void Release();
    long m_lRefCount;   // 0x08
};

// The pathing request object.  src: RTTI
// (?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@)
struct CombatPathingRequestGeneric
{
    uint8_t    m_auGap000[0x170];
    Reference* m_pRef;   // 0x170
};

// Tears down the request's search data.  src: reasoned name
extern "C" void FUN_1411ed740(void* self);

// src: reasoned name — destroys the request and frees it when requested.
void* FUN_1411a8180(CombatPathingRequestGeneric* self, unsigned int flags)
{
    Reference* ref = self->m_pRef;
    if (ref != NULL)
    {
        long count = _InterlockedDecrement(&ref->m_lRefCount);
        if (count == 0)
            ref->Release();
    }

    FUN_1411ed740(self);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_1411a8180

// @f4 0x1411a8200
namespace f4m_1411a8200 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member168
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168 k168;
};
void FUN_1411a51a0(void* apThis);
void FUN_1411ed740(Object* apThis);

Object* FUN_1411a8200(Object* apThis, unsigned int auiFlags)
{
	FUN_1411a51a0(&apThis->k168);
	FUN_1411ed740(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411a8200

// @f4 0x1411a8270
namespace f4m_1411a8270 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member168
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168 k168;
};
void FUN_1411a5250(void* apThis);
void FUN_1411ed740(Object* apThis);

Object* FUN_1411a8270(Object* apThis, unsigned int auiFlags)
{
	FUN_1411a5250(&apThis->k168);
	FUN_1411ed740(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411a8270

// @f4 0x1411a82e0
namespace f4m_1411a82e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411a4f50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a82e0(void* apArg1, int apArg2)
{
    FUN_1411a4f50(apArg1, apArg2);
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
}   // namespace f4m_1411a82e0

// @f4 0x1411a8340
namespace f4m_1411a8340 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1411a8340(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1411a8340

// @f4 0x1411a83b0
namespace f4m_1411a83b0 {
extern int DAT_1438cce00;                 // memory manager initialisation state
extern uint8_t DAT_1438cc980[];           // memory manager
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

struct RefCountedObject1411a83b0 {
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

// A heap block holding one counted reference.
struct ReferenceHolder1411a83b0 {
    RefCountedObject1411a83b0* object;
};

// src: reasoned name (scalar deleting destructor: drops the held reference, then frees the block when asked)
ReferenceHolder1411a83b0* ReferenceHolder1411a83b0_ScalarDeletingDestructor(ReferenceHolder1411a83b0* holder,
                                                                            uint32_t flags)
{
    RefCountedObject1411a83b0* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, holder, 0);
    }
    return holder;
}
}   // namespace f4m_1411a83b0

// @f4 0x1411a8420
namespace f4m_1411a8420 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1411a8420(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1411a8420

// @f4 0x1411a8490
namespace f4m_1411a8490 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x8];
	NiRefObject* p8;
};


Object* FUN_1411a8490(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411a8490

// @f4 0x1411a8500
namespace f4m_1411a8500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411a5040(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a8500(void* apArg1, int apArg2)
{
    FUN_1411a5040(apArg1, apArg2);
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
}   // namespace f4m_1411a8500

// @f4 0x1411a8560
namespace f4m_1411a8560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411a50d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411a8560(void* apArg1, int apArg2)
{
    FUN_1411a50d0(apArg1, apArg2);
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
}   // namespace f4m_1411a8560

// @f4 0x1411a85c0
namespace f4m_1411a85c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1411a85c0(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1411a85c0

// @f4 0x1411a8630
namespace f4m_1411a8630 {
struct CombatSearchLockData;
struct MemoryManager;

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void FUN_140779db0(CombatSearchLockData* object);
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// src: RTTI CombatSearchLockData; reasoned scalar deleting destructor name.
CombatSearchLockData* DeleteCombatSearchLockData(CombatSearchLockData* object,
                                               uint32_t flags) {
    FUN_140779db0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1411a8630

// @f4 0x1411a8690
namespace f4m_1411a8690 {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* DAT_146a8c8f0;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void FUN_1411a8690();
    void FUN_1411ae4c0();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::FUN_1411a8690()
{
    ThreadState* state = DAT_146a8c8f0;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    FUN_1411ae4c0();
}
}   // namespace f4m_1411a8690

// @f4 0x1411a8700
namespace f4m_1411a8700 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_1411a8690(unsigned __int64, Ptr*);
void FUN_1411a8700(int, Ptr* p) { FUN_1411a8690(p->m_off + p->m_base, p); }
}   // namespace f4m_1411a8700

// @f4 0x1411a8710
namespace f4m_1411a8710 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearch;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411a8710

// @f4 0x1411a8740
namespace f4m_1411a8740 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchCenter;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411a8740

// @f4 0x1411a8770
namespace f4m_1411a8770 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411a8770

// @f4 0x1411a87a0
namespace f4m_1411a87a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411a87a0

// @f4 0x1411a87d0
namespace f4m_1411a87d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411a87d0

// @f4 0x1411a8800
namespace f4m_1411a8800 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchTakeCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411a8800

// @f4 0x1411a8830
namespace f4m_1411a8830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSearchWander;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411a8830

// @f4 0x1411a8860
namespace f4m_1411a8860 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_1411a8860(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_1411a8860

// @f4 0x1411a8870
namespace f4m_1411a8870 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_1411a8870(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_1411a8870

// @f4 0x1411a8880
namespace f4m_1411a8880 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_1411a8880(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_1411a8880

// @f4 0x1411a8890
namespace f4m_1411a8890 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_1411a8890(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_1411a8890
