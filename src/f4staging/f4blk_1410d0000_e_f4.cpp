// src/f4staging/f4blk_1410d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1410de930
namespace f4m_1410de930 {
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiIndex) : pStack(apStack), uiIndex(auiIndex) {}

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T> void* Allocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        uiObjectSize = (uiObjectSize + 3) & ~3u;
        uint32_t uiNewSize = uiSize + uiObjectSize;
        CheckBuffer(uiNewSize);
        uint32_t uiOld = uiSize;
        uiSize = uiNewSize;
        return pDataBuffer + uiOld;
    }

    template <class T> void Push(const T& aValue)
    {
        uint32_t uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* p = (T*)(pDataBuffer + uiSize);
        uiSize = uiNewSize;
        *p = aValue;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    uint8_t pad00[0x108];
    uint32_t uiSize;
    uint32_t pad10c;
};

class CombatBehaviorThread
{
public:
    void Descend(uint32_t auiChild);

    CombatBehaviorStack Stack;
    CombatBehaviorStackFrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint32_t pad124;
    CombatBehaviorStack::ObjectPtr ContextPtr; // +0x128
    const void* pCurrentNode;
    const void* pPreviousNode;
    uint32_t eStatus; // +0x148
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct SingletonArray_1410dfad0
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_1410dfad0* GetSingletonArray_1410dfad0();

class CombatBehaviorEquipContext
{
public:
    CombatBehaviorEquipContext(uint32_t auiArg);

    static uint32_t GetStackSize() { return ((GetSingletonArray_1410dfad0()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorEquipContext); }

    uint8_t pad00[0x18];
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0; return (pThread->*pFunc)();
    }

    F pFunc;
};

template <class F>
class CombatBehaviorExpression
{
public:
    template <class R> operator R() const { return kFunc; }

    F kFunc;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Enter(CombatBehaviorThread* apThread) const;

    uint8_t pad08[0x20];
};

template <class T, class A>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    A kArg;
};

template <class T, class A>
void CombatBehaviorTreeCreateContextNode1<T, A>::Enter(CombatBehaviorThread* apThread) const
{
    new (apThread->Stack.Allocate<T>()) T((uint32_t)kArg);
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorStack::ObjectPtr(&apThread->Stack, apThread->StackFrameArray.uiSize - 1);
    if (apThread->eStatus != 1)
        apThread->Descend(0);
}

// src: PC_PDB_2019 0x1410de930
template class CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, uint32_t (CombatBehaviorThread::*)() const> > >;
}   // namespace f4m_1410de930

// @f4 0x1410dea10
namespace f4m_1410dea10 {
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

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
// src: RTTI (class key)
class CombatBehaviorEquipContext;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorEquipContext...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_1410dfad0();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_1410dfad0(); }
};

// The blackboard part of a context.  src: modding community (Buffout 4 PDB)
template <class Blackboard>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard() { FUN_1410dd7c0(); }

    // CombatStaticBlackboard<...EquipContext...>::CombatStaticBlackboard(void)  // src: modding community (Buffout 4 PDB)
    CombatStaticBlackboard* FUN_1410dd7c0();
};

// The context CombatBehaviorEquipContext behaviors run in.  src: RTTI (name); layout src: reasoned (24 bytes)
class CombatBehaviorEquipContext : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorEquipContext() : item(0) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint64_t unset;  // src: reasoned (not set by the constructor)
    void* item;  // src: reasoned (cleared by the constructor)
    uint64_t unset10;  // src: reasoned
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->FUN_1410c7c40(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorEquipContext) + 3) & ~3u);
    thread->stack.FUN_14086c050(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorEquipContext();
    EnterContext(thread, object);
}
}   // namespace f4m_1410dea10
