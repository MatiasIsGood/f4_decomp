// src/f4staging/f4blk_141150000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14115e000
namespace f4m_14115e000 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatState;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_14115e000

// @f4 0x14115e060
namespace f4m_14115e060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14115e060(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14115e060

// @f4 0x14115e0c0
namespace f4m_14115e0c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatState;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>* object, unsigned int flags)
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
}   // namespace f4m_14115e0c0

// @f4 0x14115e120
namespace f4m_14115e120 {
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

void* FUN_14115e120(void** self, uint32_t flags) {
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
}   // namespace f4m_14115e120

// @f4 0x14115e190
namespace f4m_14115e190 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14115e190

// @f4 0x14115e1c0
namespace f4m_14115e1c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14115e1c0

// @f4 0x14115e1f0
namespace f4m_14115e1f0 {
void FUN_14086c050(void*, int);

void FUN_14115e1f0(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14115e1f0

// @f4 0x14115e220
namespace f4m_14115e220 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14115beb0(void* self);

struct Target_140885b10 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_14115e220(void* unused_rcx, Target_140885b10* self)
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
    FUN_14115beb0(tail);
}
}   // namespace f4m_14115e220

// @f4 0x14115e270
namespace f4m_14115e270 {
// Virtual function slot 3 of ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttackLow
// (RTTI): lowers the signed counter at +0x0C of the node it is given by four.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void FUN_14115e270(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_14115e270(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_14115e270

// @f4 0x14115e280
namespace f4m_14115e280 {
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
void FUN_14115e280(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_14115e280

// @f4 0x14115e2c0
namespace f4m_14115e2c0 {
extern int DAT_145ad98e8;
extern unsigned char DAT_145ad98e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec8e0();

void* FUN_14115e2c0()
{
    if ((DAT_145ad98e8 & 1) == 0)
    {
        DAT_145ad98e8 = DAT_145ad98e8 | 1;
        FUN_141b41d40(DAT_145ad98e0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec8e0);
    }
    return DAT_145ad98e0;
}
}   // namespace f4m_14115e2c0

// @f4 0x14115e320
namespace f4m_14115e320 {
extern int DAT_145ad98f8;
extern unsigned char DAT_145ad98f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec8f0();

void* FUN_14115e320()
{
    if ((DAT_145ad98f8 & 1) == 0)
    {
        DAT_145ad98f8 = DAT_145ad98f8 | 1;
        FUN_141b41d40(DAT_145ad98f0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec8f0);
    }
    return DAT_145ad98f0;
}
}   // namespace f4m_14115e320

// @f4 0x14115e380
namespace f4m_14115e380 {
extern int DAT_145ad98e8;
extern unsigned char DAT_145ad98e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec8e0();

void* FUN_14115e380()
{
    if ((DAT_145ad98e8 & 1) == 0)
    {
        DAT_145ad98e8 = DAT_145ad98e8 | 1;
        FUN_141b41d40(DAT_145ad98e0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec8e0);
    }
    return DAT_145ad98e0;
}
}   // namespace f4m_14115e380

// @f4 0x14115e3e0
namespace f4m_14115e3e0 {
extern int DAT_145ad98f8;
extern unsigned char DAT_145ad98f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec8f0();

void* FUN_14115e3e0()
{
    if ((DAT_145ad98f8 & 1) == 0)
    {
        DAT_145ad98f8 = DAT_145ad98f8 | 1;
        FUN_141b41d40(DAT_145ad98f0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec8f0);
    }
    return DAT_145ad98f0;
}
}   // namespace f4m_14115e3e0

// @f4 0x14115e440
namespace f4m_14115e440 {
// src: RTTI
class Actor;

namespace CombatBehaviorTree
{
	// src: PC_PDB_2019 0x1410c97a0
	class CombatBehaviorAttacker
	{
	public:
		operator Actor*() const;  // src: PC_PDB_2019 0x1410c97a0
	};

	// src: PC_PDB_2019 0x1410c9860
	class CombatBehaviorTarget
	{
	public:
		operator Actor*() const;  // src: PC_PDB_2019 0x1410c9860
	};
}

// src: PC_PDB_2019 0x14115e440
class CombatState
{
public:
	bool IsFlagSet() const;
};

CombatState* FUN_1410c0b30();

struct Func2_14115e440
{
	float (*m_func)(const Actor*, const Actor*);
	CombatBehaviorTree::CombatBehaviorAttacker m_attacker;
	CombatBehaviorTree::CombatBehaviorTarget m_target;
};

struct Node_14115e440
{
	void* m_vtable;
	unsigned char m_base[0x28];
	bool (CombatState::*m_stateFunc)() const;
	Func2_14115e440 m_measure;
	float m_value;
};

// Behaviour node value: true when the combat state check fails and the
// attacker-to-target measure is below the node's threshold.
static bool Evaluate_14115e440(const Node_14115e440* node)
{
	return !(FUN_1410c0b30()->*node->m_stateFunc)() && !(node->m_measure.m_func(node->m_measure.m_attacker, node->m_measure.m_target) >= node->m_value);
}

unsigned int FUN_14115e440(const Node_14115e440* node)
{
	return Evaluate_14115e440(node);
}
}   // namespace f4m_14115e440

// @f4 0x14115e4a0
namespace f4m_14115e4a0 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback at +0x30
struct CallbackOwner {
    uint8_t unk00[0x30];
    bool (*test)(CallbackInput* input);   // 30
};

CallbackInput* FUN_1410c0bb0(CallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's +0x30 callback applied to FUN_1410c0bb0(owner).
uint32_t FUN_14115e4a0(CallbackOwner* owner)
{
    return owner->test(FUN_1410c0bb0(owner));
}
}   // namespace f4m_14115e4a0

// @f4 0x14115e4c0
namespace f4m_14115e4c0 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback at +0x30
struct CallbackOwner {
    uint8_t unk00[0x30];
    bool (*test)(CallbackInput* input);   // 30
};

CallbackInput* FUN_1410c0b30(CallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's +0x30 callback applied to FUN_1410c0b30(owner).
uint32_t FUN_14115e4c0(CallbackOwner* owner)
{
    return owner->test(FUN_1410c0b30(owner));
}
}   // namespace f4m_14115e4c0

// @f4 0x14115e4e0
namespace f4m_14115e4e0 {
uint64_t FUN_1410c0c30();
uint64_t FUN_1410c97a0(uint64_t);
typedef uint64_t (*MemberCallback14115e4e0_24)(uint64_t, uint64_t);

uint32_t FUN_14115e4e0(uint64_t arg1)
{
    const uint64_t callResult131 = FUN_1410c0c30();
    const uint64_t callResult251 = FUN_1410c97a0(arg1 + 0x38);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback14115e4e0_24*>(arg1 + 0x30))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace f4m_14115e4e0

// @f4 0x14115e520
namespace f4m_14115e520 {
class __single_inheritance FUN_14115e520_Target;
typedef bool (FUN_14115e520_Target::*FUN_14115e520_Method)();

struct FUN_14115e520_Call;
FUN_14115e520_Target* FUN_1410c0b30(FUN_14115e520_Call* call);

// Reasoned: a negated bound member call (method at 0x30).
struct FUN_14115e520_Call
{
    uint32_t FUN_14115e520();

    uint8_t              unk00[0x30];
    FUN_14115e520_Method method; // 0x30
};

uint32_t FUN_14115e520_Call::FUN_14115e520()
{
    return !(FUN_1410c0b30(this)->*method)();
}
}   // namespace f4m_14115e520

// @f4 0x14115e550
namespace f4m_14115e550 {
void FUN_14086c050(void*, int);

void FUN_14115e550(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14115e550

// @f4 0x14115e580
namespace f4m_14115e580 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void* FUN_14108b190(void* self);

struct Cls_14115e580 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115e580 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14115e580(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    FUN_14086c050(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = FUN_14108b190(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115e580*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115e580*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace f4m_14115e580

// @f4 0x14115e600
namespace f4m_14115e600 {
// Does nothing (an empty override or callback).
void FUN_14115e600()
{
}
}   // namespace f4m_14115e600

// @f4 0x14115e610
namespace f4m_14115e610 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_14115e610(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_14115e610

// @f4 0x14115e630
namespace f4m_14115e630 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14115e630 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14115bcc0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14115e630 {
    void FUN_14115e630(BehaviorThread14115e630* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14115e630::FUN_14115e630(BehaviorThread14115e630* thread)
{
    FUN_14115bcc0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14115e630

// @f4 0x14115e640
namespace f4m_14115e640 {
class CombatBehaviorPursueTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Update();

    uint8_t unknown08[0xc];
    uint32_t state;
};

// The behavior thread's node-object storage: each running node's object lives at an offset from the base.
struct CombatBehaviorThread {
    char* objectBase;
    uint8_t unknown008[0x118];
    uint32_t objectOffset;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0; // current combat behavior thread

void FUN_1410c7be0(CombatBehaviorThread* thread);

class CombatBehaviorPursueTargetNode {
public:
    void UpdateObject(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget> vtable slot 4); reasoned name
void CombatBehaviorPursueTargetNode::UpdateObject(CombatBehaviorThread* thread)
{
    CombatBehaviorPursueTarget** slot =
        reinterpret_cast<CombatBehaviorPursueTarget**>(thread->objectBase + thread->objectOffset);
    (*slot)->Update();
    if ((*slot)->state - 1 > 3)
        FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14115e640

// @f4 0x14115e6a0
namespace f4m_14115e6a0 {
class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115e6a0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115e6a0

// @f4 0x14115e6b0
namespace f4m_14115e6b0 {
class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14115e6b0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14115e6b0

// @f4 0x14115e6c0
namespace f4m_14115e6c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14115e6c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14115e6c0

// @f4 0x14115e6e0
namespace f4m_14115e6e0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14115e6e0(void **item);
};

bool HolderStub::FUN_14115e6e0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14115e6e0

// @f4 0x14115e720
namespace f4m_14115e720 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14115e720(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14115e720

// @f4 0x14115e730
namespace f4m_14115e730 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14115e730(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14115e730

// @f4 0x14115e780
namespace f4m_14115e780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14115e780(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14115e780

// @f4 0x14115e7d0
namespace f4m_14115e7d0 {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};
void FUN_141162a10(Object* apThis);

Object* FUN_14115e7d0(Object* apThis)
{
	FUN_141162a10(apThis);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_14115e7d0

// @f4 0x14115ebd0
namespace f4m_14115ebd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10;
    Object2* m18;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
    uint8_t pad8[0x8];
    unsigned int m10;
};

Object4* FUN_141164350();

void FUN_14115ebd0(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf1();
        }
    }
    Object4* result3 = FUN_141164350();
    if (result3->m10 != 0)
    {
        for (unsigned int cur = 0; cur < result3->m10; cur = cur + 1)
        {
            Object5* sub = ((Object5**)result3->m0)[cur];
            sub->vf4((uint8_t*)apArg1 + sub->m10);
        }
    }
}
}   // namespace f4m_14115ebd0
