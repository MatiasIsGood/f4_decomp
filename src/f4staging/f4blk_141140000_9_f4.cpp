// src/f4staging/f4blk_141140000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141149140
namespace f4m_141149140 {
struct TESObjectREFR;

struct Stack_141149140
{
    char* data;             // 0x00
    uint32_t pad08;
    uint32_t top;           // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t frame;         // 0x120
};

void FUN_14086c050(Stack_141149140* stack, uint32_t size) throw();
void FUN_14116e700(void* child) throw();

class MoveToReference_FUN_14116e970
{
public:
    MoveToReference_FUN_14116e970(TESObjectREFR* target, float range) throw();   // FUN_14116e970

    void* storage;
};

struct Node_141149140
{
    void* vtable;                       // 0x00
    char pad08[0x28 - 0x8];
    TESObjectREFR* (*getTarget)();      // 0x28
    float range;                        // 0x30
};

void FUN_141149140(Node_141149140* node, Stack_141149140* stack)
{
    uint32_t end = stack->top + sizeof(MoveToReference_FUN_14116e970);
    FUN_14086c050(stack, end);
    uint32_t offset = stack->top;
    stack->top = end;
    new (stack->data + offset) MoveToReference_FUN_14116e970(node->getTarget(), node->range);
    FUN_14116e700(stack->data + stack->frame);
}
}   // namespace f4m_141149140

// @f4 0x1411497e0
namespace f4m_1411497e0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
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
class CombatBehaviorFlee {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        NiPointer<NiRefObject> object08;
        uint8_t pad10[0x8];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>::Exit(CombatBehaviorThread* thread)
{
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorFlee::Context) + 3) & ~3u;
    CombatBehaviorFlee::Context* context = reinterpret_cast<CombatBehaviorFlee::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_1411497e0
