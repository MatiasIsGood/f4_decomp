// src/f4staging/f4blk_141160000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <float.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141163040
namespace f4m_141163040 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCastImmediateSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>* object, unsigned int flags)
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
}   // namespace f4m_141163040

// @f4 0x1411630a0
namespace f4m_1411630a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPrepareDualCast@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>* object, unsigned int flags)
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
}   // namespace f4m_1411630a0

// @f4 0x141163100
namespace f4m_141163100 {
struct BehaviorObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1410cb940(BehaviorObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BehaviorObject* FUN_141163100(BehaviorObject* object, uint32_t flags)
{
    FUN_1410cb940(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141163100

// @f4 0x141163160
namespace f4m_141163160 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorCastImmediateSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* object, unsigned int flags)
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
}   // namespace f4m_141163160

// @f4 0x1411631c0
namespace f4m_1411631c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPrepareDualCast@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* object, unsigned int flags)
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
}   // namespace f4m_1411631c0

// @f4 0x141163220
namespace f4m_141163220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141163220(void* apArg1, int apArg2)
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
}   // namespace f4m_141163220

// @f4 0x141163280
namespace f4m_141163280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141163280(void* apArg1, int apArg2)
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
}   // namespace f4m_141163280

// @f4 0x1411632e0
namespace f4m_1411632e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14115ebd0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411632e0(void* apArg1, int apArg2)
{
    FUN_14115ebd0(apArg1, apArg2);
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
}   // namespace f4m_1411632e0

// @f4 0x141163340
namespace f4m_141163340 {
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

    void FUN_141163340();
    void FUN_141163a60();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::FUN_141163340()
{
    ThreadState* state = DAT_146a8c8f0;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    FUN_141163a60();
}
}   // namespace f4m_141163340

// @f4 0x1411633b0
namespace f4m_1411633b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411633b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141163340(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411633b0 {
    void FUN_1411633b0(BehaviorThread1411633b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411633b0::FUN_1411633b0(BehaviorThread1411633b0* thread)
{
    FUN_141163340(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411633b0

// @f4 0x1411633c0
namespace f4m_1411633c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411633c0

// @f4 0x1411633f0
namespace f4m_1411633f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411633f0

// @f4 0x141163420
namespace f4m_141163420 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141163420

// @f4 0x141163450
namespace f4m_141163450 {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* FUN_141163450(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace f4m_141163450

// @f4 0x141163460
namespace f4m_141163460 {
struct Obj {
    char m_pad_0[0x20];
    char m_arr[1];
};

extern "C" void FUN_142936d38(void*, int, int);
void FUN_141163460(Obj* self, int a) { FUN_142936d38(self->m_arr, 0, a); }
}   // namespace f4m_141163460

// @f4 0x141163470
namespace f4m_141163470 {
// Does nothing (an empty override or callback).
void FUN_141163470()
{
}
}   // namespace f4m_141163470

// @f4 0x141163480
namespace f4m_141163480 {
// Does nothing (an empty override or callback).
void FUN_141163480()
{
}
}   // namespace f4m_141163480

// @f4 0x141163490
namespace f4m_141163490 {
struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    RecordEntry* Entries()
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint32_t index;
};

extern __declspec(thread) RecordCursor* DAT_146a8c8f0;

struct TraversalState
{
    uint8_t traversalData[0x148];
    uint32_t skipChildren;
};

void FUN_1410c7be0(TraversalState* traversal);
void FUN_1410c7c40(TraversalState* traversal, uint32_t childIndex);

struct TraversalVisitor
{
    uint8_t visitorData[0x28];
    bool (*ShouldVisitChild)();
    void (*VisitRecord)(void* record);
    bool skipChildren;

    void FUN_141163490(TraversalState* traversal);
};

void TraversalVisitor::FUN_141163490(TraversalState* traversal)
{
    RecordCursor* cursor = DAT_146a8c8f0;
    RecordStorage* storage = cursor->storage;
    VisitRecord(storage->data + storage->Entries()[cursor->index].offset);
    if (ShouldVisitChild())
        return FUN_1410c7c40(traversal, 0);

    if (skipChildren)
        traversal->skipChildren = 1;
    return FUN_1410c7be0(traversal);
}
}   // namespace f4m_141163490

// @f4 0x141163530
namespace f4m_141163530 {
// src: PC_PDB_2019 0x141163530

class CombatBehaviorThread;
class CombatInventoryItem;
class CombatBehaviorContextMagic;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class CombatBehaviorEquipContext;

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    Func pFunc;
};

template <class Func>
class CombatBehaviorExpression
{
public:
    Func Function;
};

// The byte stack the contexts of a behaviour thread live on.
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class Context, class Arg>
    ObjectPtr Allocate(const Arg& arArg);

    template <class T>
    void Push(const T& arValue)
    {
        unsigned int uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* pValue = (T*)(pBuffer + uiSize);
        uiSize = uiNewSize;
        *pValue = arValue;
    }

    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiPosition) : pThread(apThread), uiPosition(auiPosition) {}

        CombatBehaviorThread* pThread;
        unsigned int uiPosition;
    };

    void Descend(unsigned int auiFlags);

    CombatBehaviorStack Stack;
    char StackFrameArray[0x108];
    unsigned int uiStackFrameCount;
    unsigned int unk11c;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const void* pCurrentNode;
    const void* pPreviousNode;
    int eStatus;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Unk1() const;
    virtual void Enter(CombatBehaviorThread* apThread) const;

    char unk08[0x20];
};

template <class Context, class Arg>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    Arg Argument;
};

template <class Context, class Arg>
void CombatBehaviorTreeCreateContextNode1<Context, Arg>::Enter(CombatBehaviorThread* apThread) const
{
    {
        CombatBehaviorStack::ObjectPtr pcontextPtr = apThread->Stack.Allocate<Context>(Argument);
    }
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
    if (apThread->eStatus != 1)
        apThread->Descend(0);
}

typedef const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*EquipItemFunc)() const;

template class CombatBehaviorTreeCreateContextNode1<
    CombatBehaviorContextMagic,
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, EquipItemFunc> > >;
}   // namespace f4m_141163530

// @f4 0x141163680
namespace f4m_141163680 {
// The behavior stack the node appends its state to.  src: reasoned name
struct BehaviorStack
{
    uint8_t* m_pData;        // 0x00
    uint32_t m_uiCapacity;   // 0x08
    uint32_t m_uiSize;       // 0x0c
    uint8_t m_auGap10[0x110];
    uint32_t m_uiOffset120;  // 0x120
};

// One appended stack element: two coordinates and the node type.
// src: reasoned name
struct StackEntry
{
    float m_fA;        // 0x00
    float m_fB;        // 0x04
    uint8_t m_ucType;  // 0x08
    uint8_t m_auGap09[3];
};

// The behavior node whose type is pushed.  src: reasoned name
struct BehaviorNode
{
    uint8_t m_auGap00[0x28];
    uint8_t m_ucType;  // 0x28
};

// Grows the stack's data buffer to at least the requested size.  src: reasoned name
extern "C" void FUN_14086c050(BehaviorStack* stack, uint32_t size);

// Processes the stack's active element.  src: reasoned name
extern "C" void FUN_14115fdf0(uint8_t* element);

// src: reasoned name — pushes the node's state onto the behavior stack.
void FUN_141163680(BehaviorNode* self, BehaviorStack* stack)
{
    uint32_t newSize = stack->m_uiSize + 12;
    FUN_14086c050(stack, newSize);

    StackEntry* entry = (StackEntry*)(stack->m_pData + stack->m_uiSize);
    stack->m_uiSize = newSize;

    if (entry != NULL)
    {
        entry->m_ucType = self->m_ucType;
        entry->m_fA = -FLT_MAX;
        entry->m_fB = -FLT_MAX;
    }

    FUN_14115fdf0(stack->m_pData + stack->m_uiOffset120);
}
}   // namespace f4m_141163680

// @f4 0x1411636f0
namespace f4m_1411636f0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14115fac0(void* self);

struct Cls_1411636f0 {
    uint8_t unk00[0x28];
    uint8_t unk28;
};

struct Cls_1411636f0_b {
    void* unk00;
    uint8_t unk08[0x4];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_1411636f0(Cls_1411636f0* self, Cls_1411636f0_b* other)
{
    uint32_t ebx = other->unk0c + 0xc;
    FUN_14086c050(other, ebx);
    uint32_t edx = other->unk0c;
    other->unk0c = ebx;
    uint8_t* rdx = static_cast<uint8_t*>(other->unk00) + edx;
    if (rdx != nullptr) {
        uint8_t al = self->unk28;
        *reinterpret_cast<uint32_t*>(rdx) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(rdx + 4) = 0xff7fffff;
        rdx[8] = al;
    }
    uint32_t ecx = other->unk120;
    void* rcx = static_cast<uint8_t*>(other->unk00) + ecx;
    FUN_14115fac0(rcx);
}
}   // namespace f4m_1411636f0

// @f4 0x141163760
namespace f4m_141163760 {
struct ConcentrationSpellFrame {
    float startTime;
    float updateTime;
    bool started;

    ConcentrationSpellFrame() : startTime(-FLT_MAX), updateTime(-FLT_MAX), started(false)
    {}
};

struct BehaviorStack {
    unsigned char* storage;
    uint32_t unknown08;
    uint32_t usedBytes;
};

class CombatBehaviorCastConcentrationSpell;

template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(BehaviorStack& stack);
};

void FUN_14086c050(BehaviorStack* stack, uint32_t bytes);
void FUN_14115fdf0(void* behaviorData);

// src: RTTI (owning behavior type) and the creation of its active frame.
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Enter(BehaviorStack& stack)
{
    const uint32_t end = stack.usedBytes + sizeof(ConcentrationSpellFrame);
    FUN_14086c050(&stack, end);

    const uint32_t frameOffset = stack.usedBytes;
    stack.usedBytes = end;
    ::new (stack.storage + frameOffset) ConcentrationSpellFrame();

    const uint32_t behaviorDataOffset = *reinterpret_cast<const uint32_t*>(
        reinterpret_cast<unsigned char*>(&stack) + 0x120);
    FUN_14115fdf0(stack.storage + behaviorDataOffset);
}
}   // namespace f4m_141163760

// @f4 0x1411637c0
namespace f4m_1411637c0 {
void FUN_14086c050(void* object, int value);
void FUN_14115fac0(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1411637c0(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0xc;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0;
    }
    FUN_14115fac0(object->base + object->unknown120);
}
}   // namespace f4m_1411637c0

// @f4 0x141163820
namespace f4m_141163820 {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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
class CombatBehaviorPrepareDualCast {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorPrepareDualCast::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_1411600f0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorPrepareDualCast::Context>();
    thread->GetObject<CombatBehaviorPrepareDualCast>()->FUN_1411600f0();
}
}   // namespace f4m_141163820

// @f4 0x141163860
namespace f4m_141163860 {
class CombatBehaviorThread;

class CombatBehaviorStack
{
public:
    // A position inside a behavior stack.
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        const CombatBehaviorStack* pStack;  // 00
        unsigned int uiPosition;            // 08
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T>
    void Push(const T& arValue)
    {
        unsigned int uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* pValue = reinterpret_cast<T*>(pBuffer + uiSize);
        uiSize = uiNewSize;
        *pValue = arValue;
    }

    char* pBuffer;          // 00
    unsigned int uiCapacity; // 08
    unsigned int uiSize;    // 0C
};

class CombatBehaviorThread
{
public:
    // A position inside the thread's stack frames.
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiFrame) : pThread(apThread), uiFrame(auiFrame) {}

        CombatBehaviorThread* pThread;  // 00
        unsigned int uiFrame;           // 08
    };

    enum STATUS { STATUS_ZERO = 0, STATUS_ONE = 1 };

    void Descend(unsigned int auiChild);

    CombatBehaviorStack Stack;                  // 000
    char StackFrameArrayHead[0x118 - 0x10];     // 010 BSTSmallArray<...,16> (capacity + inline frames)
    unsigned int uiFrameCount;                  // 118 StackFrameArray size
    unsigned int pad11c;
    unsigned int uiStackPosition;               // 120
    unsigned int pad124;
    ObjectPtr ContextPtr;                       // 128
    const void* pCurrentNode;                   // 138
    const void* pPreviousNode;                  // 140
    STATUS eStatus;                             // 148
};

class CombatBehaviorContextMagic;

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    char pad00[0x28];
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
protected:
    void EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr) const;
};

// src: PC_PDB_2019 0x141163860
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::EnterContext(CombatBehaviorThread* apThread,
                                                                                  CombatBehaviorStack::ObjectPtr apContextPtr) const
{
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiFrameCount - 1);
    if (apThread->eStatus != CombatBehaviorThread::STATUS_ONE)
        apThread->Descend(0);
}
}   // namespace f4m_141163860

// @f4 0x1411638f0
namespace f4m_1411638f0 {
class CombatBehaviorContextBase;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorContextMagic
{
public:
    ~CombatBehaviorContextMagic();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x20;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1411638f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextMagic>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_1411638f0

// @f4 0x141163970
namespace f4m_141163970 {
struct SpellCastState {
    unsigned char castingData[0x30];
    unsigned active;
};
struct SpellContext {
    SpellCastState* cast;
};
extern void FUN_14115f150(SpellContext*);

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
    CombatBehaviorStack stack;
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

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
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

class CombatBehaviorCastConcentrationSpell {
    unsigned char state[12];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x141163970
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = DAT_146a8c8f0->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    SpellContext* context = reinterpret_cast<SpellContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->cast->active)
        FUN_14115f150(context);
    apThread->stack.uiSize -= sizeof(CombatBehaviorCastConcentrationSpell);
}
}   // namespace f4m_141163970

// @f4 0x1411639e0
namespace f4m_1411639e0 {
struct CombatAction
{
    uint64_t actionData[6];
    uint32_t activeCount;
};

struct CombatSpellRecord
{
    CombatAction* action;
};

struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    const RecordEntry* Entries() const
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint64_t index;
};

extern __declspec(thread) RecordCursor* DAT_146a8c8f0;
void FUN_14115f150(CombatSpellRecord* spell);

struct TraversalState
{
    void* data;
    uint32_t depth;
    uint32_t byteOffset;
};

struct ImmediateSpellBehavior
{
    void FUN_1411639e0(TraversalState& traversal);
};

void ImmediateSpellBehavior::FUN_1411639e0(TraversalState& traversal)
{
    RecordCursor* cursor = DAT_146a8c8f0;
    RecordStorage* storage = cursor->storage;
    const uint64_t index = cursor->index;
    CombatSpellRecord* spell = reinterpret_cast<CombatSpellRecord*>(
        storage->data + storage->Entries()[static_cast<uint32_t>(index)].offset);
    if (spell->action->activeCount != 0)
        FUN_14115f150(spell);

    traversal.byteOffset -= 12;
}
}   // namespace f4m_1411639e0

// @f4 0x141163a50
namespace f4m_141163a50 {
// Virtual function slot 3 of the combat behavior tree node object base used
// with CombatBehaviorPrepareDualCast (RTTI): lowers the signed child counter
// at +0x0C of the node it is given by four.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void FUN_141163a50(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_141163a50(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_141163a50

// @f4 0x141163a60
namespace f4m_141163a60 {
struct ScrapStackEntry_141163a60
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_141163a60
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_141163a60* heap;
        ScrapStackEntry_141163a60 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_141163a60* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_141163a60& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_141163a60
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_141163a60 entries; // 010
};

__declspec(thread) extern ScrapStack_141163a60* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_141163a60* stack, bool flag);
void FUN_1410c7be0(ScrapStack_141163a60* stack);
void FUN_1410c7e40(ScrapStack_141163a60* stack);

void FUN_141163a60(void* address)
{
    ScrapStack_141163a60* stack = DAT_146a8c8f0;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        FUN_1410c7fd0(stack, true);
        FUN_1410c7be0(stack);
    }
    else
    {
        FUN_1410c7e40(stack);
    }
}
}   // namespace f4m_141163a60

// @f4 0x141163ad0
namespace f4m_141163ad0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_141163ad0(EntryArray* array, void* key)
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
}   // namespace f4m_141163ad0

// @f4 0x141163b90
namespace f4m_141163b90 {
extern int DAT_145ad99c8;
extern unsigned char DAT_145ad99c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beca20();

void* FUN_141163b90()
{
    if ((DAT_145ad99c8 & 1) == 0)
    {
        DAT_145ad99c8 = DAT_145ad99c8 | 1;
        FUN_141b41d40(DAT_145ad99c0, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beca20);
    }
    return DAT_145ad99c0;
}
}   // namespace f4m_141163b90

// @f4 0x141163bf0
namespace f4m_141163bf0 {
extern int DAT_145ad99b8;
extern unsigned char DAT_145ad99b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beca30();

void* FUN_141163bf0()
{
    if ((DAT_145ad99b8 & 1) == 0)
    {
        DAT_145ad99b8 = DAT_145ad99b8 | 1;
        FUN_141b41d40(DAT_145ad99b0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beca30);
    }
    return DAT_145ad99b0;
}
}   // namespace f4m_141163bf0

// @f4 0x141163c50
namespace f4m_141163c50 {
extern int DAT_145ad99a8;
extern unsigned char DAT_145ad99a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beca40();

void* FUN_141163c50()
{
    if ((DAT_145ad99a8 & 1) == 0)
    {
        DAT_145ad99a8 = DAT_145ad99a8 | 1;
        FUN_141b41d40(DAT_145ad99a0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beca40);
    }
    return DAT_145ad99a0;
}
}   // namespace f4m_141163c50

// @f4 0x141163cb0
namespace f4m_141163cb0 {
extern int DAT_145ad9998;
extern unsigned char DAT_145ad9990[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beca50();

void* FUN_141163cb0()
{
    if ((DAT_145ad9998 & 1) == 0)
    {
        DAT_145ad9998 = DAT_145ad9998 | 1;
        FUN_141b41d40(DAT_145ad9990, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beca50);
    }
    return DAT_145ad9990;
}
}   // namespace f4m_141163cb0

// @f4 0x141163e00
namespace f4m_141163e00 {
struct Data141163e00 {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data141163e00* FUN_141164350(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t FUN_141163e00(void* object)
{
    return FUN_141164350(object)->value;
}
}   // namespace f4m_141163e00

// @f4 0x141163e20
namespace f4m_141163e20 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_141164350();

extern "C" uint32_t FUN_141163e20()
{
    UnkStruct_1410d8d10* ptr = FUN_141164350();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_141163e20

// @f4 0x141163e40
namespace f4m_141163e40 {
extern int DAT_145ad99c8;
extern unsigned char DAT_145ad99c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beca20();

void* FUN_141163e40()
{
    if ((DAT_145ad99c8 & 1) == 0)
    {
        DAT_145ad99c8 = DAT_145ad99c8 | 1;
        FUN_141b41d40(DAT_145ad99c0, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beca20);
    }
    return DAT_145ad99c0;
}
}   // namespace f4m_141163e40

// @f4 0x141163ea0
namespace f4m_141163ea0 {
extern int DAT_145ad99b8;
extern unsigned char DAT_145ad99b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beca30();

void* FUN_141163ea0()
{
    if ((DAT_145ad99b8 & 1) == 0)
    {
        DAT_145ad99b8 = DAT_145ad99b8 | 1;
        FUN_141b41d40(DAT_145ad99b0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beca30);
    }
    return DAT_145ad99b0;
}
}   // namespace f4m_141163ea0

// @f4 0x141163f00
namespace f4m_141163f00 {
extern int DAT_145ad99a8;
extern unsigned char DAT_145ad99a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beca40();

void* FUN_141163f00()
{
    if ((DAT_145ad99a8 & 1) == 0)
    {
        DAT_145ad99a8 = DAT_145ad99a8 | 1;
        FUN_141b41d40(DAT_145ad99a0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beca40);
    }
    return DAT_145ad99a0;
}
}   // namespace f4m_141163f00

// @f4 0x141163f60
namespace f4m_141163f60 {
extern int DAT_145ad9998;
extern unsigned char DAT_145ad9990[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beca50();

void* FUN_141163f60()
{
    if ((DAT_145ad9998 & 1) == 0)
    {
        DAT_145ad9998 = DAT_145ad9998 | 1;
        FUN_141b41d40(DAT_145ad9990, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beca50);
    }
    return DAT_145ad9990;
}
}   // namespace f4m_141163f60

// @f4 0x141163fc0
namespace f4m_141163fc0 {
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
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
struct MagicSystem { public: enum CastingType { kCastingType }; };
class CombatBehaviorContextMagic {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x141163fc0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextMagic>()->*Value.Expression.Function)();
}
}   // namespace f4m_141163fc0
