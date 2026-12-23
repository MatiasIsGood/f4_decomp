// src/f4staging/f4blk_141190000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141194180
namespace f4m_141194180 {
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
class CombatBehaviorContextRangedMovement;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase> ContextBlackboard;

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
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextRangedMovement...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_141195790();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_141195790(); }
};

// The blackboard part of a context.  src: modding community (Buffout 4 PDB)
template <class Blackboard>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard() { FUN_141192a40(); }

    // CombatStaticBlackboard<...RangedMovement...>::CombatStaticBlackboard(void)  // src: modding community (Buffout 4 PDB)
    CombatStaticBlackboard* FUN_141192a40();
};

// The context CombatBehaviorContextRangedMovement behaviors run in.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorContextRangedMovement : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextRangedMovement() : object(0) {}

    // CombatBehaviorContextRangedMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14118b1d0();
    void Enter() { FUN_14118b1d0(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    void* object;  // src: reasoned (cleared by the constructor)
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextRangedMovement) + 3) & ~3u);
    thread->stack.FUN_14086c050(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextRangedMovement();
    EnterContext(thread, object);
}
}   // namespace f4m_141194180
