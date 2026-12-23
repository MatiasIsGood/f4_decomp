// src/f4staging/f4blk_1411a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1411add80
namespace f4m_1411add80 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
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
class CombatBehaviorContextSearch;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Search...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_1411b5f90();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_1411b5f90(); }
};

// The context search behaviors run in.  src: RTTI (name); layout src: reasoned (0x30 bytes)
class CombatBehaviorContextSearch {
public:
    CombatBehaviorContextSearch() { FUN_1411a36f0(); }

    // CombatBehaviorContextSearch::CombatBehaviorContextSearch(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextSearch* FUN_1411a36f0();

    uint8_t data[0x30];
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // CombatBehaviorTreeCreateContextNode<C>::EnterContext(CombatBehaviorThread*,CombatBehaviorStack::ObjectPtr)
    // src: modding community (Buffout 4 PDB)
    void FUN_1411ae140(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextSearch) + 3) & ~3u);
    thread->stack.FUN_14086c050(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextSearch();
    FUN_1411ae140(thread, object);
}
}   // namespace f4m_1411add80
