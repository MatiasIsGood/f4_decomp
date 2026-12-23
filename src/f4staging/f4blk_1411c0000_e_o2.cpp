// src/f4staging/f4blk_1411c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1411ce000
namespace f4m_1411ce000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411cbda0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411ce000(void* apArg1, int apArg2)
{
    FUN_1411cbda0(apArg1, apArg2);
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
}   // namespace f4m_1411ce000

// @f4 0x1411ce060
namespace f4m_1411ce060 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class CombatChangePositionPathControllerMemberRef {
public:
    virtual ~CombatChangePositionPathControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatChangePositionPathController@@); the reference it holds at +0x10
struct CombatChangePositionPathControllerDtorView {
    void* vtable;
    void* unk08;
    CombatChangePositionPathControllerMemberRef* member;  // 10
};

// src: RTTI (slot 0 of CombatChangePositionPathController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x10 (an NiPointer), runs CombatFormObject's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatChangePositionPathControllerDtorView* object, unsigned int flags)
{
    CombatChangePositionPathControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_14108a530(reinterpret_cast<CombatFormObject*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411ce060

// @f4 0x1411ce0d0
namespace f4m_1411ce0d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void FUN_14108a530(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class CombatFindCoverPathSpeedControllerMemberRef {
public:
    virtual ~CombatFindCoverPathSpeedControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatFindCoverPathSpeedController@@); the reference it holds at +0x10
struct CombatFindCoverPathSpeedControllerDtorView {
    void* vtable;
    void* unk08;
    CombatFindCoverPathSpeedControllerMemberRef* member;  // 10
};

// src: RTTI (slot 0 of CombatFindCoverPathSpeedController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x10 (an NiPointer), runs CombatFormObject's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFindCoverPathSpeedControllerDtorView* object, unsigned int flags)
{
    CombatFindCoverPathSpeedControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_14108a530(reinterpret_cast<CombatFormObject*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411ce0d0

// @f4 0x1411ce140
namespace f4m_1411ce140 {
extern "C" void FUN_1411d1270(void* self);

// The per-thread manager slot at .tls offset 0x8f0.
// src: reasoned name
extern "C" __declspec(thread) void* DAT_146a8c8f0;

// The thread's state object.
// src: reasoned name
struct ThreadState {
    char pad0[0x148];
    uint32_t mode;    // +0x148
    char pad14c[4];
    uint32_t flags;   // +0x150
    char pad154[0xc];
    ThreadState* sub;  // +0x160
};

// Clears the pending mode when the state allows it.
// src: reasoned name
void ClearPendingMode(void* self)
{
    ThreadState* state = static_cast<ThreadState*>(DAT_146a8c8f0);
    if (state->mode == 2) {
        uint32_t flags = state->flags;
        bool pending = ((flags >> 3) & 1) != 0;
        if (pending && (state->sub == NULL || state->sub->mode != 2)) {
            uint32_t cleared = flags & ~8u;
            state->mode = 0;
            state->flags = cleared;
        }
    }
    FUN_1411d1270(self);
}
}   // namespace f4m_1411ce140

// @f4 0x1411ce1b0
namespace f4m_1411ce1b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411ce1b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411ce140(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411ce1b0 {
    void FUN_1411ce1b0(BehaviorThread1411ce1b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411ce1b0::FUN_1411ce1b0(BehaviorThread1411ce1b0* thread)
{
    FUN_1411ce140(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411ce1b0

// @f4 0x1411ce1c0
namespace f4m_1411ce1c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class RandomChoiceChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce1c0

// @f4 0x1411ce1f0
namespace f4m_1411ce1f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class RandomChanceChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce1f0

// @f4 0x1411ce220
namespace f4m_1411ce220 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttackFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce220

// @f4 0x1411ce250
namespace f4m_1411ce250 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlindFireFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce250

// @f4 0x1411ce280
namespace f4m_1411ce280 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverDirection;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce280

// @f4 0x1411ce2b0
namespace f4m_1411ce2b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverPosition;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce2b0

// @f4 0x1411ce2e0
namespace f4m_1411ce2e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverStance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce2e0

// @f4 0x1411ce310
namespace f4m_1411ce310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCoverAdvance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce310

// @f4 0x1411ce340
namespace f4m_1411ce340 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCoverFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce340

// @f4 0x1411ce370
namespace f4m_1411ce370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCoverPairedRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce370

// @f4 0x1411ce3a0
namespace f4m_1411ce3a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCoverRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce3a0

// @f4 0x1411ce3d0
namespace f4m_1411ce3d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce3d0

// @f4 0x1411ce400
namespace f4m_1411ce400 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorIgnoreFailure;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce400

// @f4 0x1411ce430
namespace f4m_1411ce430 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorLoop;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce430

// @f4 0x1411ce460
namespace f4m_1411ce460 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorWaitBehindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411ce460

// @f4 0x1411ce490
namespace f4m_1411ce490 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_1411ce490(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_1411ce490

// @f4 0x1411cec30
namespace f4m_1411cec30 {
// src: PC_PDB_2019 0x1411cec30 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (members)
template <class T>
class CombatPathingSearchPolicyTunnel : public T
{
public:
    float fTunnelCost;  // 18
    bool bTunneled;     // 1C
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1411cec30
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1411cec30

// @f4 0x1411ced30
namespace f4m_1411ced30 {
// src: PC_PDB_2019 0x1411ced30 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};

struct BSFastNavmeshEdgeHandle;

// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (member)
class BSPathingActorAttributes
{
public:
    float fRadius;
    uint8_t unknown004[0x1C];
};

// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};

template <class NodeT, class EdgeT>
class AStarNode;

template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1411ced30
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1411ced30

// @f4 0x1411cee30
namespace f4m_1411cee30 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_1411cee30(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1411cee30

// @f4 0x1411cee90
namespace f4m_1411cee90 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_1411cee90(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1411cee90
