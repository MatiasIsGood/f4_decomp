// src/f4staging/f4blk_1411d0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1411d02f0
namespace f4m_1411d02f0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const void* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextCover {};
struct OpLessThan {};
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x20];
};
template<class E> class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    E Condition;
    bool bFailOnFalse;
    virtual void Enter(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1411d02f0
template<>
void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan > > >::Enter(CombatBehaviorThread* apThread) const {
    if ((CurrentBehaviorContext<CombatBehaviorContextCover>()->*Condition.Expression.Operand1.Function)() < Condition.Expression.Operand2) {
        apThread->Descend(0);
    } else {
        if (bFailOnFalse)
            apThread->eStatus = 1;
        apThread->Ascend();
    }
}
}   // namespace f4m_1411d02f0

// @f4 0x1411d0f40
namespace f4m_1411d0f40 {
extern "C" unsigned DAT_1467347b4;
extern "C" const float DAT_142c4b1f4;

// src: PDB 1.10.155 (ThreadCombatState, combat blackboard timer table)
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union CombatTimerStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

struct CombatTimerArray
{
    unsigned char* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    CombatTimerStorage storage;
};

struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    __int64 timerIndex;
};

// src: PDB 1.10.155 (CombatBehaviorThread stack)
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    char pad4[4];
    unsigned uiSize;
};

struct CombatBehaviorThread
{
    CombatBehaviorStack stack;
    char pad10[0x110];
    unsigned uiStackPosition;
};

extern "C" __declspec(thread) ThreadCombatState* DAT_146a8c8f0;

extern "C" void FUN_1411bbe90(__int64 context, char result);     // CombatBehaviorContextCover::SetAttackFromCoverResult
extern "C" void FUN_1411cbab0(void* object);                     // CombatBehaviorAttackFromCover::~CombatBehaviorAttackFromCover

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::Exit  // src: PDB 1.10.155
void __fastcall FUN_1411d0f40(void* self, CombatBehaviorThread* apThread)
{
    unsigned char* argument = apThread->stack.pBuffer + apThread->uiStackPosition;
    ThreadCombatState* state = DAT_146a8c8f0;

    CombatTimerArray* timers = state->timerArray;
    __int64 timerIndex = state->timerIndex;

    CombatTimerEntry* entries;
    if (timers->flags & 0x80000000u)
        entries = timers->storage.inlineEntries;
    else
        entries = timers->storage.external;

    unsigned index = (unsigned)timerIndex;
    FUN_1411bbe90((__int64)(timers->base + entries[index].offset),
                  ((float*)argument)[4] > DAT_142c4b1f4);

    FUN_1411cbab0(apThread->stack.pBuffer + (apThread->stack.uiSize - 32));
    apThread->stack.uiSize -= 32;
}
}   // namespace f4m_1411d0f40

// @f4 0x1411d0fd0
namespace f4m_1411d0fd0 {
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack Stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
    unsigned char executionState[0x110];
    unsigned uiStackPosition;
    BehaviorCursor ContextPtr;
    BehaviorCursor GetCurrent() const { return ContextPtr; }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorContextCover;
class CombatBehaviorAttackFromCover;
extern void FUN_1411bbe90(CombatBehaviorContextCover*, bool);
extern void FUN_1411cbab0(CombatBehaviorAttackFromCover*);
struct AITimer { float fStartTime, fTargetTime; };
class CombatBehaviorAttackFromCover {
public:
    unsigned eventSinks;
    AITimer WaitTimer;
    AITimer AttackTimer;
    void* spPath;
    ~CombatBehaviorAttackFromCover() { FUN_1411cbab0(this); }
};
class CombatBehaviorBlindFireFromCover : public CombatBehaviorAttackFromCover {};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

extern const float DAT_142c4b1f4;

template <>
// src: PC_PDB_2019 0x1411d0fd0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::Exit(CombatBehaviorThread* apThread) const {
    CombatBehaviorBlindFireFromCover* behavior = reinterpret_cast<CombatBehaviorBlindFireFromCover*>(
        apThread->Stack.pBuffer + apThread->uiStackPosition);
    BehaviorCursor current = DAT_146a8c8f0->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    FUN_1411bbe90(reinterpret_cast<CombatBehaviorContextCover*>(frames->Stack.pBuffer + entries[current.index].stackOffset),
                  behavior->AttackTimer.fTargetTime > DAT_142c4b1f4);
    CombatBehaviorBlindFireFromCover* last = reinterpret_cast<CombatBehaviorBlindFireFromCover*>(
        apThread->Stack.pBuffer + (apThread->Stack.uiSize - static_cast<unsigned>(sizeof(*behavior))));
    last->~CombatBehaviorBlindFireFromCover();
    apThread->Stack.uiSize -= sizeof(*behavior);
}
}   // namespace f4m_1411d0fd0
