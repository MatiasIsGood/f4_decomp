// src/f4staging/f4blk_141160000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14116b030
namespace f4m_14116b030 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextMelee;

template <class T> class CombatBehaviorTreeCreateContextNode;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextMelee@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b030

// @f4 0x14116b090
namespace f4m_14116b090 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAttack>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b090

// @f4 0x14116b0f0
namespace f4m_14116b0f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorRetargetAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorRetargetAttack>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b0f0

// @f4 0x14116b150
namespace f4m_14116b150 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorSpecialAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b150

// @f4 0x14116b1b0
namespace f4m_14116b1b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b1b0

// @f4 0x14116b210
namespace f4m_14116b210 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorRetargetAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b210

// @f4 0x14116b270
namespace f4m_14116b270 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSpecialAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b270

// @f4 0x14116b2d0
namespace f4m_14116b2d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AITimer;

class CombatStaticBlackboardMemberBase;

template <class T0, class T1> class CombatBlackboardMember;

void FUN_141001390(CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>* object);  // CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>'s vtable, .?AV?$CombatBlackboardMember@VCombatStaticBlackboardMemberBase@@VAITimer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatStaticBlackboardMemberBase, AITimer>* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b2d0

// @f4 0x14116b330
namespace f4m_14116b330 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AITimer;

class CombatBehaviorContextBase;

class CombatBehaviorContextMelee;

template <class T0, class T1> class CombatBehaviorStaticBlackboardBase;

template <class T0, class T1> class CombatStaticBlackboardMember;

void FUN_141001390(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>* object);  // CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>'s destructor

// src: RTTI (slot 0 of CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>'s vtable, .?AV?$CombatStaticBlackboardMember@V?$CombatBehaviorStaticBlackboardBase@VCombatBehaviorContextMelee@@VCombatBehaviorContextBase@@@@VAITimer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMelee, CombatBehaviorContextBase>, AITimer>* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b330

// @f4 0x14116b390
namespace f4m_14116b390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14116b390(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14116b390

// @f4 0x14116b3f0
namespace f4m_14116b3f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14116b3f0(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_14116b3f0

// @f4 0x14116b440
namespace f4m_14116b440 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int DAT_145ad6270;

class MemoryManager
{
public:
    friend class CombatBehaviorAttack;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct AttackListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct AttackListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct AttackContext {};
struct AttackListener
{
    ~AttackListener();
};

class CombatBehaviorAttack : public AttackContext, public AttackListener
{
public:
    void* FUN_14116b440(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
const CombatPtr& FUN_1409b3c00(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorAttack* behavior);

inline AttackListener::~AttackListener()
{
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    CombatBehaviorAttack* behavior = static_cast<CombatBehaviorAttack*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = FUN_1409b3c00(&listener, thread, behavior);
    source->Unregister(DAT_145ad6270, listenerPtr);
}

// src: PC_PDB_2019 0x14116b440 (scalar deleting destructor)
void* CombatBehaviorAttack::FUN_14116b440(unsigned int flags)
{
    this->~CombatBehaviorAttack();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14116b440

// @f4 0x14116b4f0
namespace f4m_14116b4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141164d70(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14116b4f0(void* apArg1, int apArg2)
{
    FUN_141164d70(apArg1, apArg2);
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
}   // namespace f4m_14116b4f0

// @f4 0x14116b550
namespace f4m_14116b550 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned int DAT_145ad6270;

class MemoryManager
{
public:
    friend class CombatBehaviorRetargetAttack;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct RetargetAttackListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct RetargetAttackListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct RetargetAttackContext {};
struct RetargetAttackListener
{
    ~RetargetAttackListener();
};

class CombatBehaviorRetargetAttack : public RetargetAttackContext, public RetargetAttackListener
{
public:
    void* FUN_14116b550(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
const CombatPtr& FUN_1409b3c00(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorRetargetAttack* behavior);

inline RetargetAttackListener::~RetargetAttackListener()
{
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    CombatBehaviorRetargetAttack* behavior = static_cast<CombatBehaviorRetargetAttack*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = FUN_1409b3c00(&listener, thread, behavior);
    source->Unregister(DAT_145ad6270, listenerPtr);
}

// src: PC_PDB_2019 0x14116b550 (scalar deleting destructor)
void* CombatBehaviorRetargetAttack::FUN_14116b550(unsigned int flags)
{
    this->~CombatBehaviorRetargetAttack();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14116b550

// @f4 0x14116b600
namespace f4m_14116b600 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

void FUN_14116acc0(CombatMeleeDebugData* object);  // CombatMeleeDebugData's destructor

// src: RTTI (slot 0 of CombatMeleeDebugData's vtable, .?AVCombatMeleeDebugData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMeleeDebugData* object, unsigned int flags)
{
    FUN_14116acc0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b600

// @f4 0x14116b660
namespace f4m_14116b660 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatStaticBlackboardMemberBase;

void FUN_141001390(CombatStaticBlackboardMemberBase* object);  // CombatStaticBlackboardMemberBase's destructor

// src: RTTI (slot 0 of CombatStaticBlackboardMemberBase's vtable, .?AVCombatStaticBlackboardMemberBase@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatStaticBlackboardMemberBase* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116b660

// @f4 0x14116b6c0
namespace f4m_14116b6c0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14116b6c0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f5dc0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14116b6c0 {
    void FUN_14116b6c0(BehaviorThread14116b6c0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14116b6c0::FUN_14116b6c0(BehaviorThread14116b6c0* thread)
{
    FUN_1410f5dc0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14116b6c0

// @f4 0x14116b6d0
namespace f4m_14116b6d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14116b6d0

// @f4 0x14116b700
namespace f4m_14116b700 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14116b700

// @f4 0x14116b730
namespace f4m_14116b730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14116b730

// @f4 0x14116b760
namespace f4m_14116b760 {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* FUN_14116b760(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace f4m_14116b760

// @f4 0x14116b770
namespace f4m_14116b770 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_14116b770(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_14116b770

// @f4 0x14116b7b0
namespace f4m_14116b7b0 {
struct BSTTupleCombatAttackDataFloat;  // BSTTuple<CombatAttackData*,float>
class ScrapHeap;

// BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>
struct BSTTupleCombatAttackDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCombatAttackDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
}
}   // namespace f4m_14116b7b0

// @f4 0x14116b7f0
namespace f4m_14116b7f0 {
struct CombatAttackData;  // CombatAttackData

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatAttackDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CombatAttackData) */);
}
}   // namespace f4m_14116b7f0

// @f4 0x14116b880
namespace f4m_14116b880 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14116b880(bool enable);
};

void NiCamera::FUN_14116b880(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14116b880

// @f4 0x14116b8b0
namespace f4m_14116b8b0 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_14116b8b0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b41e60(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_14116b8b0

// @f4 0x14116b920
namespace f4m_14116b920 {
struct CombatAttackData;  // CombatAttackData

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatAttackDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14116b920

// @f4 0x14116b960
namespace f4m_14116b960 {
// CombatMeleeDebugData::AttackData (56 bytes)
struct CombatMeleeDebugData_AttackData {
    // CombatMeleeDebugData::AttackData::AttackData  // src: modding community (Buffout 4 PDB)
    void FUN_141b41ca0();

    uint8_t bytes[56];
};

// BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>
struct CombatMeleeDebugData_AttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void CombatMeleeDebugData_AttackDataArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    CombatMeleeDebugData_AttackData* item = &static_cast<CombatMeleeDebugData_AttackData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_141b41ca0();
        }
        ++item;
    }
}
}   // namespace f4m_14116b960

// @f4 0x14116ba50
namespace f4m_14116ba50 {
// Reasoned: an allocator's construct for pointers (the storage may be NULL).
struct FUN_14116ba50_Allocator
{
    void FUN_14116ba50(void** storage, void* const* value);
};

void FUN_14116ba50_Allocator::FUN_14116ba50(void** storage, void* const* value)
{
    if (storage)
        *storage = *value;
}
}   // namespace f4m_14116ba50

// @f4 0x14116ba60
namespace f4m_14116ba60 {
struct FloatPair
{
    float unknown000;
    float unknown004;
};

void FUN_14116ba60(void* object, FloatPair* result)
{
    if (result != nullptr)
    {
        result->unknown000 = -3.402823466e+38f;
        result->unknown004 = -3.402823466e+38f;
    }
}
}   // namespace f4m_14116ba60

// @f4 0x14116ba80
namespace f4m_14116ba80 {
// Does nothing (an empty override or callback).
void FUN_14116ba80()
{
}
}   // namespace f4m_14116ba80

// @f4 0x14116ba90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14116ba90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14116ba90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14116ba90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14116bab0
namespace f4m_14116bab0 {
// Does nothing (an empty override or callback).
void FUN_14116bab0()
{
}
}   // namespace f4m_14116bab0

// @f4 0x14116bac0
namespace f4m_14116bac0 {
// Does nothing (an empty override or callback).
void FUN_14116bac0()
{
}
}   // namespace f4m_14116bac0

// @f4 0x14116bad0
namespace f4m_14116bad0 {
// CombatMeleeDebugData::AttackData (56 bytes)
struct CombatMeleeDebugData_AttackData {
    // CombatMeleeDebugData::AttackData::~AttackData  // src: modding community (Buffout 4 PDB)
    void FUN_141b41e60();

    uint8_t bytes[56];
};

// BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>
struct CombatMeleeDebugData_AttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void CombatMeleeDebugData_AttackDataArray::DestructItems(uint32_t start, uint32_t count)
{
    CombatMeleeDebugData_AttackData* item = &static_cast<CombatMeleeDebugData_AttackData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_141b41e60();
        ++item;
    }
}
}   // namespace f4m_14116bad0

// @f4 0x14116bb20
namespace f4m_14116bb20 {
// Context block built on the context's stack buffer.  src: RTTI (CombatBehaviorContextBlock)
struct ContextBlock {
    void FUN_141166410();
};

struct StackRef;

// Growable byte stack holding context blocks.
struct StackBuffer {
    uint8_t* data;       // 0x00
    uint32_t capacity;   // 0x08
    uint32_t size;       // 0x0C

    void FUN_14086c050(uint32_t required);   // Reserve
    inline StackRef Allocate(uint32_t bytes);
};

// Reference into a stack buffer by offset.
struct StackRef {
    StackBuffer* buffer;   // 0x00
    uint32_t offset;       // 0x08

    StackRef() {}
    StackRef(StackBuffer* b, uint32_t o) : buffer(b), offset(o) {}
    void* Get() const { return buffer ? buffer->data + offset : 0; }
};

inline StackRef StackBuffer::Allocate(uint32_t bytes)
{
    uint32_t required = size + bytes;
    FUN_14086c050(required);
    uint32_t start = size;
    size = required;
    return StackRef(this, start);
}

struct CombatBehaviorExpression {
    void* function;   // 0x00
};

struct BehaviorTreeNode;

// Behavior tree execution context.
struct BehaviorTreeContext {
    StackBuffer stack;            // 0x000
    void* unk010;         // 0x010
    void* unk018;         // 0x018
    void* unk020;         // 0x020
    void* unk028;         // 0x028
    void* unk030;         // 0x030
    void* unk038;         // 0x038
    void* unk040;         // 0x040
    void* unk048;         // 0x048
    void* unk050;         // 0x050
    void* unk058;         // 0x058
    void* unk060;         // 0x060
    void* unk068;         // 0x068
    void* unk070;         // 0x070
    void* unk078;         // 0x078
    void* unk080;         // 0x080
    void* unk088;         // 0x088
    void* unk090;         // 0x090
    void* unk098;         // 0x098
    void* unk0A0;         // 0x0A0
    void* unk0A8;         // 0x0A8
    void* unk0B0;         // 0x0B0
    void* unk0B8;         // 0x0B8
    void* unk0C0;         // 0x0C0
    void* unk0C8;         // 0x0C8
    void* unk0D0;         // 0x0D0
    void* unk0D8;         // 0x0D8
    void* unk0E0;         // 0x0E0
    void* unk0E8;         // 0x0E8
    void* unk0F0;         // 0x0F0
    void* unk0F8;         // 0x0F8
    void* unk100;         // 0x100
    void* unk108;         // 0x108
    void* unk110;         // 0x110
    uint32_t frameCount;          // 0x118
    uint32_t unk11C;              // 0x11C
    void* unk120;                 // 0x120
    StackRef frame;               // 0x128
    BehaviorTreeNode* node;       // 0x138
    BehaviorTreeNode* unk140;     // 0x140
    uint32_t state;               // 0x148
    uint32_t unk14C;              // 0x14C

    StackRef FUN_141169370(const CombatBehaviorExpression& expression, const int32_t& value);
    void FUN_1410c7c40(uint32_t child);
};

// Behavior tree node creating a context block from an expression and a value.
struct CreateContextNode {
    const void* const* vtable;              // 0x00
    void* unk08;                            // 0x08
    void* unk10;                            // 0x10
    void* unk18;                            // 0x18
    void* unk20;                            // 0x20
    CombatBehaviorExpression expression;    // 0x28
    int32_t attackType;                     // 0x30

    void FUN_14116bb20(BehaviorTreeContext& context);
};

// Creates the node's context block, saves the current frame on the context stack and enters the block.
void CreateContextNode::FUN_14116bb20(BehaviorTreeContext& context)
{
    StackRef block = context.FUN_141169370(expression, attackType);
    StackRef slot = context.stack.Allocate(sizeof(StackRef));
    StackRef* saved = static_cast<StackRef*>(slot.Get());
    *saved = context.frame;
    BehaviorTreeNode* current = context.node;
    context.frame = StackRef(&context.stack, context.frameCount - 1);
    static_cast<ContextBlock*>(block.Get())->FUN_141166410();
    if (current == context.node && context.state != 1)
        context.FUN_1410c7c40(0);
}
}   // namespace f4m_14116bb20

// @f4 0x14116bcc0
namespace f4m_14116bcc0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116a3c0(void* self);
extern "C" void FUN_141166da0(void* self);

struct Cls_14116bcc0 {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t field120;
};

extern "C" void FUN_14116bcc0(Cls_14116bcc0* self, Cls_14116bcc0* other)
{
    uint32_t newCount = other->count + 0x18;
    FUN_14086c050(other, newCount);
    uint32_t oldCount = other->count;
    other->count = newCount;
    uint8_t* p = other->data + oldCount;
    if (p != nullptr) {
        FUN_14116a3c0(p + 1);
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xFF7FFFFF;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xFF7FFFFF;
    }
    FUN_141166da0(other->data + other->field120);
}
}   // namespace f4m_14116bcc0

// @f4 0x14116bd30
namespace f4m_14116bd30 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116a3c0(void* self);
extern "C" void FUN_141167b10(void* self);

struct Cls_14116bcc0 {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t field120;
};

extern "C" void FUN_14116bd30(Cls_14116bcc0* self, Cls_14116bcc0* other)
{
    uint32_t newCount = other->count + 0x18;
    FUN_14086c050(other, newCount);
    uint32_t oldCount = other->count;
    other->count = newCount;
    uint8_t* p = other->data + oldCount;
    if (p != nullptr) {
        FUN_14116a3c0(p + 1);
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xFF7FFFFF;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xFF7FFFFF;
    }
    FUN_141167b10(other->data + other->field120);
}
}   // namespace f4m_14116bd30

// @f4 0x14116bda0
namespace f4m_14116bda0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void FUN_14086c050(GrowStack4* stack, uint32_t size);   // makes room for the new size
void FUN_141167760(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs FUN_141167760 on the current
// frame.
void FUN_14116bda0(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    FUN_14086c050(stack, size);
    stack->size = size;
    FUN_141167760(stack->data + stack->frame);
}
}   // namespace f4m_14116bda0

// @f4 0x14116bde0
namespace f4m_14116bde0 {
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
};

// The context CombatBehaviorContextMelee behaviors run in.  src: RTTI
class CombatBehaviorContextMelee {
public:
    // CombatBehaviorContextMelee::GatherAttackData(void)  // src: modding community (Buffout 4 PDB)
    void FUN_141166410();
    void Enter() { FUN_141166410(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextMelee* context = object.Get<CombatBehaviorContextMelee>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_14116bde0

// @f4 0x14116be90
namespace f4m_14116be90 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_1411674e0(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_14116be90(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_1411674e0(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_14116be90

// @f4 0x14116bee0
namespace f4m_14116bee0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* FUN_1410f6ed0();
extern "C" void FUN_141164d70(void* apObject);

struct ObjectPtr {
    void* p0;
    void* p1;
};

struct CombatBehaviorStackLayout {
    char*    pBase;     // +0
    char     gap08[4];  // +8
    uint32_t uiPos;     // +0xC
};

struct CombatBehaviorThreadLayout {
    CombatBehaviorStackLayout Stack;   // +0  (16 bytes)
    char  gap10[0x128 - 0x10];
    ObjectPtr ContextPtr;              // +0x128
};

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Exit in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMelee>::Exit)
void FUN_14116bee0(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = FUN_1410f6ed0();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    FUN_141164d70(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace f4m_14116bee0

// @f4 0x14116bf60
namespace f4m_14116bf60 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack24 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void FUN_1411673d0(void* frame);                  // handles the current frame
void FUN_14116b440(void* element, uint32_t flags);   // destroys a 24-byte element

// src: the function's name is not known. Runs FUN_1411673d0 on the current frame, then pops the stack's last 24-byte
// element.
void FUN_14116bf60(void* owner, FramePopStack24* stack)
{
    FUN_1411673d0(stack->data + stack->frame);
    FUN_14116b440(stack->data + static_cast<uint32_t>(stack->size - 0x18), 0);
    stack->size -= 0x18;
}
}   // namespace f4m_14116bf60

// @f4 0x14116bfa0
namespace f4m_14116bfa0 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct FramePopStack24 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    uint32_t size;        // 0C
    uint8_t unk10[0x110];
    uint32_t frame;       // 120
};

void FUN_1411673d0(void* frame);                  // handles the current frame
void FUN_14116b550(void* element, uint32_t flags);   // destroys a 24-byte element

// src: the function's name is not known. Runs FUN_1411673d0 on the current frame, then pops the stack's last 24-byte
// element.
void FUN_14116bfa0(void* owner, FramePopStack24* stack)
{
    FUN_1411673d0(stack->data + stack->frame);
    FUN_14116b550(stack->data + static_cast<uint32_t>(stack->size - 0x18), 0);
    stack->size -= 0x18;
}
}   // namespace f4m_14116bfa0

// @f4 0x14116bfe0
namespace f4m_14116bfe0 {
// src: RTTI - virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>.
// The class is not in include/ yet, so this unit declares only what this slot needs.

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();

    // Shrinks the node's 32-bit child counter (offset +0x0C) by four.
    virtual void FUN_14116bfe0(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_14116bfe0(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_14116bfe0

// @f4 0x14116bff0
namespace f4m_14116bff0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_14116bff0(EntryArray* array, void* key)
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
}   // namespace f4m_14116bff0
