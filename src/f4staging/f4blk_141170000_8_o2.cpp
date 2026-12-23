// src/f4staging/f4blk_141170000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141178030
namespace f4m_141178030 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyReturnToCombatArea;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void FUN_141176060(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>* object);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s vtable, .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyReturnToCombatArea@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>* object, unsigned int flags)
{
    FUN_141176060(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141178030

// @f4 0x141178090
namespace f4m_141178090 {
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

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindValidLocation_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindValidLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d72cf8[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindValidLocation_SearchPolicyStandard_DestinationNone* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindValidLocation_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindValidLocation_SearchPolicyStandard_DestinationNone* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindValidLocation_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFindValidLocation_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d72cf8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141178090

// @f4 0x141178120
namespace f4m_141178120 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyReturnToCombatArea;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void FUN_141176120(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>* object);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s vtable, .?AV?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyReturnToCombatArea@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>* object, unsigned int flags)
{
    FUN_141176120(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141178120

// @f4 0x141178180
namespace f4m_141178180 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Reference-counted object with a virtual deleting destructor.
class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t flags);

    long refCount;  // 0x08
};

// Base path object.
class CombatPath
{
public:
    virtual void Unk00();

    uint8_t unk08[0x0c];
    uint32_t state;  // 0x14
    uint8_t unk18[0x28];
    NiRefObject* request;  // 0x40
};

void FUN_1411d9840(CombatPath* path);
void FUN_1411d8ee0(CombatPath* path);

class CombatPathingGoalPolicyFindValidLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric;

// Path specialised for one request and destination type.
template <class Base, class Request, class Destination>
class CombatPathT : public Base
{
public:
    virtual ~CombatPathT()
    {
        if (this->state - 1 <= 3)
            FUN_1411d9840(this);
        NiRefObject* held = this->request;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->DeleteThis(1);
        FUN_1411d8ee0(this);
    }

    CombatPathT* FUN_141178180(uint32_t flags);
};

typedef CombatPathT<CombatPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone>
    FindValidLocationPath;

// Deleting destructor: tears the path down and frees it when asked to.
template <>
FindValidLocationPath* FindValidLocationPath::FUN_141178180(uint32_t flags)
{
    this->FindValidLocationPath::~CombatPathT();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141178180

// @f4 0x141178210
namespace f4m_141178210 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyReturnToCombatArea;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void FUN_1411761e0(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>* object);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s vtable, .?AV?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyReturnToCombatArea@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>* object, unsigned int flags)
{
    FUN_1411761e0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141178210

// @f4 0x141178270
namespace f4m_141178270 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathingRequestGeneric;

void FUN_1411ed740(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindValidLocation@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    FUN_1411ed740(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141178270

// @f4 0x1411782d0
namespace f4m_1411782d0 {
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
	char pad00[0x190];
	NiRefObject* p190;
};
void FUN_1411ed740(Object* apThis);

Object* FUN_1411782d0(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p190 = apThis->p190)
	{
		if (_InterlockedDecrement(&p190->m_uiRefCount) == 0)
			p190->DeleteThis();
	}
	FUN_1411ed740(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411782d0

// @f4 0x141178350
namespace f4m_141178350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14116d800(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141178350(void* apArg1, int apArg2)
{
    FUN_14116d800(apArg1, apArg2);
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
}   // namespace f4m_141178350

// @f4 0x1411783b0
namespace f4m_1411783b0 {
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
Holder* FUN_1411783b0(Holder* holder, uint32_t flags)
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
}   // namespace f4m_1411783b0

// @f4 0x141178420
namespace f4m_141178420 {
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
Holder* FUN_141178420(Holder* holder, uint32_t flags)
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
}   // namespace f4m_141178420

// @f4 0x141178490
namespace f4m_141178490 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ReferenceCounted
{
    virtual void Destroy(unsigned flags);
    virtual void DeleteThis();
    long references;
};

struct ReferenceHolder
{
    ReferenceCounted* pointer;
    ReferenceHolder* FUN_141178490(unsigned flags);
};

ReferenceHolder* ReferenceHolder::FUN_141178490(unsigned flags)
{
    ReferenceCounted* object = pointer;
    if (object && _InterlockedDecrement(&object->references) == 0)
        object->DeleteThis();

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_141178490

// @f4 0x141178500
namespace f4m_141178500 {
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

void* FUN_141178500(Object* apArg1, int apArg2)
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
}   // namespace f4m_141178500

// @f4 0x141178590
namespace f4m_141178590 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatDisableActionController;

void FUN_14116f9f0(CombatDisableActionController* object);  // CombatDisableActionController's destructor

// src: RTTI (slot 0 of CombatDisableActionController's vtable, .?AVCombatDisableActionController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatDisableActionController* object, unsigned int flags)
{
    FUN_14116f9f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141178590

// @f4 0x1411785f0
namespace f4m_1411785f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatUnreachableTargetAddedEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411785f0

// @f4 0x141178620
namespace f4m_141178620 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCheckUnreachableTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141178620

// @f4 0x141178650
namespace f4m_141178650 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindValidLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141178650

// @f4 0x141178680
namespace f4m_141178680 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindValidLocationLargeActor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141178680

// @f4 0x1411786b0
namespace f4m_1411786b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindValidLocationOnNavmesh;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411786b0

// @f4 0x1411786e0
namespace f4m_1411786e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorReturnToCombatArea;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411786e0

// @f4 0x141178710
namespace f4m_141178710 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_141178710(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_141178710

// @f4 0x141178720
namespace f4m_141178720 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_141178720(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_141178720
