// src/f4staging/f4blk_1411a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411ae010
namespace f4m_1411ae010 {
void FUN_14086c050(void* object, uint32_t value);
void FUN_1411a3ac0(void* element, uint32_t value);
void FUN_141196db0(void* pointer);

struct Context
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1411ae010(Context* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 8;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    uint8_t* element = object->base + currentOffset;
    if (element != nullptr)
    {
        FUN_1411a3ac0(element, context->unknown028);
    }
    FUN_141196db0(object->base + object->unknown120);
}
}   // namespace f4m_1411ae010

// @f4 0x1411ae070
namespace f4m_1411ae070 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that searches by a door.  src: RTTI (name); layout src: reasoned
class CombatBehaviorSearchInvestigateDoor {
public:
    CombatBehaviorSearchInvestigateDoor() : door(0), state(0) {}

    // The behavior's Enter (the PDB has no name at this address).  src: reasoned
    void FUN_141198970();
    void Enter() { FUN_141198970(); }

    void* door;
    uint32_t state;
    CombatTime startTime;
    CombatTime doneTime;
    uint8_t pad14[4];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorSearchInvestigateDoor))) CombatBehaviorSearchInvestigateDoor;
    thread->GetObject<CombatBehaviorSearchInvestigateDoor>()->Enter();
}
}   // namespace f4m_1411ae070

// @f4 0x1411ae0d0
namespace f4m_1411ae0d0 {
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
class CombatBehaviorSearchTakeCover {
public:
    // The data it keeps on the behavior stack (48 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value28 = -3.402823466e+38f;
            value2C = -3.402823466e+38f;
            value00 = 0;
            value08 = 0;
            value10 = 0;
            value18 = 0;
            value20 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        uint64_t value10;
        uint64_t value18;
        uint64_t value20;
        float value28;
        float value2C;
    };

    // CombatBehaviorSearchTakeCover::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_1411994d0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorSearchTakeCover::Context>();
    thread->GetObject<CombatBehaviorSearchTakeCover>()->FUN_1411994d0();
}
}   // namespace f4m_1411ae0d0

// @f4 0x1411ae140
namespace f4m_1411ae140 {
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

// src: RTTI (class key)
class Actor;

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float FUN_14108e920(Actor* target);

    uint8_t pad000[0x6D];
    bool fleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14103f8d0();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1408a0b90();

    uint8_t pad000[0x48];
    CombatState* state;
    CombatInventory* inventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorOwner {
    uint8_t pad000[0x68];
    CombatController* controller;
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
    uint8_t pad14c[0xC];
    CombatBehaviorOwner* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The game time.  src: reasoned (a .data float read as "now" by several contexts)
extern float DAT_145ac7a08;
// The value of a game setting (1.5).  src: reasoned (.data, a setting's value at +8)
extern float DAT_143723b28;

// The context CombatBehaviorContextSearch behaviors run in.  src: RTTI
class CombatBehaviorContextSearch {
public:
    // Starts the search now, for the set time.  src: reasoned
    // Starts the timer now, for length seconds.  src: reasoned
    void StartTimer(float length)
    {
        startTime = DAT_145ac7a08;
        duration = length;
    }

    void Enter() { StartTimer(DAT_143723b28); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t pad000[0x20];
    float startTime;
    float duration;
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextSearch* context = object.Get<CombatBehaviorContextSearch>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1411ae140

// @f4 0x1411ae210
namespace f4m_1411ae210 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

    template <class T> T Pop()
    {
        uint32_t uiNewSize = uiSize - sizeof(T);
        T* pTop = (T*)(pDataBuffer + uiNewSize);
        T kResult = *pTop;
        uiSize -= sizeof(T);
        return kResult;
    }

    template <class T> void Deallocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        T* pObject = (T*)(pDataBuffer + (uiSize - uiObjectSize));
        pObject->~T();
        uiSize -= (uiObjectSize + 3) & ~3u;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint32_t uiFrameCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };
};

class CombatState
{
public:
    uint8_t pad00[0x6d];
    bool bFleeing;
};

class CombatController
{
public:
    void FUN_14089ed60(); // CombatController::ClearStance (pack callee_names)

    uint8_t pad00[0x48];
    CombatState* pState;
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    uint8_t pad28[0x100];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    uint8_t pad138[0x20];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct SingletonArray_1411b5f90
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_1411b5f90* GetSingletonArray_1411b5f90();

class CombatBehaviorContextSearch
{
public:
    ~CombatBehaviorContextSearch();

    static uint32_t GetStackSize() { return ((GetSingletonArray_1411b5f90()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorContextSearch); }

    void Exit()
    {
        DAT_146a8c8f0->pController->pCombatController->FUN_14089ed60();
    }

    uint8_t pad00[0x30];
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorStack::ObjectPtr kPrevious = apThread->Stack.Pop<CombatBehaviorStack::ObjectPtr>();
    apThread->GetCurrentObject().Get<T>()->Exit();
    apThread->Stack.Deallocate<T>();
    apThread->ContextPtr = kPrevious;
}

// src: PC_PDB_2019 0x1411ae210
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>;
}   // namespace f4m_1411ae210

// @f4 0x1411ae2c0
namespace f4m_1411ae2c0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void FUN_1411ae2c0(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_1411ae2c0

// @f4 0x1411ae300
namespace f4m_1411ae300 {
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
void FUN_1411ae300(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_1411ae300

// @f4 0x1411ae340
namespace f4m_1411ae340 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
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
class CombatBehaviorSearchInvestigateDoor {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        uint8_t pad08[0x10];
    };

    // CombatBehaviorSearchInvestigateDoor::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_141198f90();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorSearchInvestigateDoor>()->FUN_141198f90();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorSearchInvestigateDoor::Context) + 3) & ~3u;
    CombatBehaviorSearchInvestigateDoor::Context* context = reinterpret_cast<CombatBehaviorSearchInvestigateDoor::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_1411ae340

// @f4 0x1411ae380
namespace f4m_1411ae380 {
class CombatController;
struct CombatBehaviorContext {
    unsigned char behaviorData[0x68];
    CombatController* controller;
};

struct CombatBehaviorThread {
    unsigned char* stack;
    unsigned int capacity;
    unsigned int size;
    unsigned char executionState[0x148];
    CombatBehaviorContext* context;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern void FUN_14089ed60(CombatController*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

class CombatBehaviorTreeNode {
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;

public:
    virtual void Exit(CombatBehaviorThread* apThread) const = 0;
};

struct CombatBehaviorSearchInvestigateFromCover {
    CombatBehaviorTreeNode* node;
    NiRefObject* object;
    ~CombatBehaviorSearchInvestigateFromCover() {
        if (object)
            object->DecRefCount();
    }
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411ae380
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    FUN_14089ed60(DAT_146a8c8f0->context->controller);
    CombatBehaviorSearchInvestigateFromCover* frame = reinterpret_cast<CombatBehaviorSearchInvestigateFromCover*>(
        apThread->stack + (apThread->size - static_cast<unsigned int>(sizeof(CombatBehaviorSearchInvestigateFromCover))));
    frame->~CombatBehaviorSearchInvestigateFromCover();
    apThread->size -= sizeof(CombatBehaviorSearchInvestigateFromCover);
}
}   // namespace f4m_1411ae380

// @f4 0x1411ae3e0
namespace f4m_1411ae3e0 {
struct Elem90 { char data[0x90]; };
void FUN_1411a5040(Elem90* e);

struct ElemStack
{
    char* data;
    uint32_t pad;
    uint32_t size;
};

class NodeBase_1411ae3e0
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    void FUN_1411ae3e0(ElemStack* s);
};

void NodeBase_1411ae3e0::FUN_1411ae3e0(ElemStack* s)
{
    FUN_1411a5040((Elem90*)(s->data + (s->size - 0x90)));
    s->size -= 0x90;
}
}   // namespace f4m_1411ae3e0

// @f4 0x1411ae410
namespace f4m_1411ae410 {
class CombatController;
struct CombatBehaviorContext {
    unsigned char behaviorData[0x68];
    CombatController* controller;
};

struct CombatBehaviorThread {
    unsigned char* stack;
    unsigned int capacity;
    unsigned int size;
    unsigned char executionState[0x110];
    unsigned int currentFrame;
    unsigned char frameState[0x34];
    CombatBehaviorContext* context;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern void FUN_14089ed60(CombatController*);

class CombatBehaviorTreeNode {
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;

public:
    virtual void Exit(CombatBehaviorThread* apThread) const = 0;
};

class CombatCoverLocation;
struct CombatBehaviorSearchTakeCover {
    CombatCoverLocation* cover;
    unsigned char state[0x28];
};
extern void FUN_1411d9840(CombatCoverLocation*);
extern void FUN_1411a50d0(CombatBehaviorSearchTakeCover*);

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411ae410
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    CombatBehaviorSearchTakeCover* current = reinterpret_cast<CombatBehaviorSearchTakeCover*>(apThread->stack + apThread->currentFrame);
    if (current->cover)
        FUN_1411d9840(current->cover);
    FUN_14089ed60(DAT_146a8c8f0->context->controller);
    CombatBehaviorSearchTakeCover* frame = reinterpret_cast<CombatBehaviorSearchTakeCover*>(
        apThread->stack + (apThread->size - static_cast<unsigned int>(sizeof(CombatBehaviorSearchTakeCover))));
    FUN_1411a50d0(frame);
    apThread->size -= sizeof(CombatBehaviorSearchTakeCover);
}
}   // namespace f4m_1411ae410

// @f4 0x1411ae480
namespace f4m_1411ae480 {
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
void FUN_1411ae480(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_1411ae480

// @f4 0x1411ae4c0
namespace f4m_1411ae4c0 {
struct ScrapStackEntry_1411ae4c0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1411ae4c0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1411ae4c0* heap;
        ScrapStackEntry_1411ae4c0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1411ae4c0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1411ae4c0& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1411ae4c0
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1411ae4c0 entries; // 010
};

__declspec(thread) extern ScrapStack_1411ae4c0* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_1411ae4c0* stack, bool flag);
void FUN_1410c7be0(ScrapStack_1411ae4c0* stack);
void FUN_1410c7e40(ScrapStack_1411ae4c0* stack);

void FUN_1411ae4c0(void* address)
{
    ScrapStack_1411ae4c0* stack = DAT_146a8c8f0;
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
}   // namespace f4m_1411ae4c0

// @f4 0x1411ae530
namespace f4m_1411ae530 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_1411ae530(EntryArray* array, void* key)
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
}   // namespace f4m_1411ae530

// @f4 0x1411ae5b0
namespace f4m_1411ae5b0 {
struct Handler_1411ae5b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411ae5b0 {
    char unk00[0x170];
    Handler_1411ae5b0* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void FUN_14100add0(void* result);

void FUN_1411ae5b0(ComponentState_1411ae5b0* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    FUN_14100add0(state->result);
}
}   // namespace f4m_1411ae5b0

// @f4 0x1411ae5f0
namespace f4m_1411ae5f0 {
struct Handler_1411ae5f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411ae5f0 {
    char unk00[0x170];
    Handler_1411ae5f0* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void FUN_14100add0(void* result);

void FUN_1411ae5f0(ComponentState_1411ae5f0* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    FUN_14100add0(state->result);
}
}   // namespace f4m_1411ae5f0

// @f4 0x1411ae630
namespace f4m_1411ae630 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_1411ae630(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_1411ae630

// @f4 0x1411ae660
namespace f4m_1411ae660 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_1411ae660(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_1411ae660

// @f4 0x1411ae690
namespace f4m_1411ae690 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_1411ae690(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_1411ae690

// @f4 0x1411ae6c0
namespace f4m_1411ae6c0 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void FUN_1411ae6c0(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_1411ae6c0

// @f4 0x1411ae6f0
namespace f4m_1411ae6f0 {
struct Object;

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
};

void FUN_1411edae0();
void FUN_14100ade0(unsigned __int64);

void FUN_1411ae6f0(Object* apThis)
{
	FUN_1411edae0();
	FUN_14100ade0(apThis->u170);
}
}   // namespace f4m_1411ae6f0

// @f4 0x1411ae710
namespace f4m_1411ae710 {
void FUN_1411edae0();

void FUN_1411ae710(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_1411ae710

// @f4 0x1411ae720
namespace f4m_1411ae720 {
void FUN_1411edae0();

void FUN_1411ae720(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_1411ae720

// @f4 0x1411ae730
namespace f4m_1411ae730 {
void* FUN_1411ae730(void* value)
{
    return value;
}
}   // namespace f4m_1411ae730

// @f4 0x1411ae740
namespace f4m_1411ae740 {
void FUN_14119f270();

void FUN_1411ae740(void)
{
    FUN_14119f270();
    return;
}
}   // namespace f4m_1411ae740

// @f4 0x1411ae750
namespace f4m_1411ae750 {
void FUN_14119f320();

void FUN_1411ae750(void)
{
    FUN_14119f320();
    return;
}
}   // namespace f4m_1411ae750

// @f4 0x1411ae760
namespace f4m_1411ae760 {
void FUN_14119f3d0();

void FUN_1411ae760(void)
{
    FUN_14119f3d0();
    return;
}
}   // namespace f4m_1411ae760

// @f4 0x1411ae770
namespace f4m_1411ae770 {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* FUN_1411ae770(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_1411ae770

// @f4 0x1411ae7a0
namespace f4m_1411ae7a0 {
extern int DAT_145ada1e0;
extern unsigned char DAT_145ada1d8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed320();

void* FUN_1411ae7a0()
{
    if ((DAT_145ada1e0 & 1) == 0)
    {
        DAT_145ada1e0 = DAT_145ada1e0 | 1;
        FUN_141b41d40(DAT_145ada1d8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed320);
    }
    return DAT_145ada1d8;
}
}   // namespace f4m_1411ae7a0

// @f4 0x1411ae800
namespace f4m_1411ae800 {
extern int DAT_145ada1d0;
extern unsigned char DAT_145ada1c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed330();

void* FUN_1411ae800()
{
    if ((DAT_145ada1d0 & 1) == 0)
    {
        DAT_145ada1d0 = DAT_145ada1d0 | 1;
        FUN_141b41d40(DAT_145ada1c8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed330);
    }
    return DAT_145ada1c8;
}
}   // namespace f4m_1411ae800

// @f4 0x1411ae860
namespace f4m_1411ae860 {
extern int DAT_145ada1c0;
extern unsigned char DAT_145ada1b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed340();

void* FUN_1411ae860()
{
    if ((DAT_145ada1c0 & 1) == 0)
    {
        DAT_145ada1c0 = DAT_145ada1c0 | 1;
        FUN_141b41d40(DAT_145ada1b8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed340);
    }
    return DAT_145ada1b8;
}
}   // namespace f4m_1411ae860

// @f4 0x1411ae8c0
namespace f4m_1411ae8c0 {
extern int DAT_145ada1a0;
extern unsigned char DAT_145ada198[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed350();

void* FUN_1411ae8c0()
{
    if ((DAT_145ada1a0 & 1) == 0)
    {
        DAT_145ada1a0 = DAT_145ada1a0 | 1;
        FUN_141b41d40(DAT_145ada198, "CombatBehaviorTreeNodeExecuteFunction");
        FUN_142936bcc(FUN_142bed350);
    }
    return DAT_145ada198;
}
}   // namespace f4m_1411ae8c0

// @f4 0x1411ae920
namespace f4m_1411ae920 {
extern int DAT_145ada150;
extern unsigned char DAT_145ada148[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed360();

void* FUN_1411ae920()
{
    if ((DAT_145ada150 & 1) == 0)
    {
        DAT_145ada150 = DAT_145ada150 | 1;
        FUN_141b41d40(DAT_145ada148, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed360);
    }
    return DAT_145ada148;
}
}   // namespace f4m_1411ae920

// @f4 0x1411ae980
namespace f4m_1411ae980 {
extern int DAT_145ada170;
extern unsigned char DAT_145ada168[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed370();

void* FUN_1411ae980()
{
    if ((DAT_145ada170 & 1) == 0)
    {
        DAT_145ada170 = DAT_145ada170 | 1;
        FUN_141b41d40(DAT_145ada168, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed370);
    }
    return DAT_145ada168;
}
}   // namespace f4m_1411ae980

// @f4 0x1411ae9e0
namespace f4m_1411ae9e0 {
extern int DAT_145ada190;
extern unsigned char DAT_145ada188[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed380();

void* FUN_1411ae9e0()
{
    if ((DAT_145ada190 & 1) == 0)
    {
        DAT_145ada190 = DAT_145ada190 | 1;
        FUN_141b41d40(DAT_145ada188, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed380);
    }
    return DAT_145ada188;
}
}   // namespace f4m_1411ae9e0

// @f4 0x1411aea40
namespace f4m_1411aea40 {
extern int DAT_145ada180;
extern unsigned char DAT_145ada178[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed390();

void* FUN_1411aea40()
{
    if ((DAT_145ada180 & 1) == 0)
    {
        DAT_145ada180 = DAT_145ada180 | 1;
        FUN_141b41d40(DAT_145ada178, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed390);
    }
    return DAT_145ada178;
}
}   // namespace f4m_1411aea40

// @f4 0x1411aeaa0
namespace f4m_1411aeaa0 {
extern int DAT_145ada140;
extern unsigned char DAT_145ada138[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed3a0();

void* FUN_1411aeaa0()
{
    if ((DAT_145ada140 & 1) == 0)
    {
        DAT_145ada140 = DAT_145ada140 | 1;
        FUN_141b41d40(DAT_145ada138, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed3a0);
    }
    return DAT_145ada138;
}
}   // namespace f4m_1411aeaa0

// @f4 0x1411aeb00
namespace f4m_1411aeb00 {
extern int DAT_145ada130;
extern unsigned char DAT_145ada128[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed3b0();

void* FUN_1411aeb00()
{
    if ((DAT_145ada130 & 1) == 0)
    {
        DAT_145ada130 = DAT_145ada130 | 1;
        FUN_141b41d40(DAT_145ada128, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed3b0);
    }
    return DAT_145ada128;
}
}   // namespace f4m_1411aeb00

// @f4 0x1411aeb60
namespace f4m_1411aeb60 {
extern int DAT_145ada160;
extern unsigned char DAT_145ada158[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed3c0();

void* FUN_1411aeb60()
{
    if ((DAT_145ada160 & 1) == 0)
    {
        DAT_145ada160 = DAT_145ada160 | 1;
        FUN_141b41d40(DAT_145ada158, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed3c0);
    }
    return DAT_145ada158;
}
}   // namespace f4m_1411aeb60

// @f4 0x1411aebc0
namespace f4m_1411aebc0 {
extern int DAT_145ada1b0;
extern unsigned char DAT_145ada1a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed3d0();

void* FUN_1411aebc0()
{
    if ((DAT_145ada1b0 & 1) == 0)
    {
        DAT_145ada1b0 = DAT_145ada1b0 | 1;
        FUN_141b41d40(DAT_145ada1a8, "CombatBehaviorTreeNodeUpdateFunction");
        FUN_142936bcc(FUN_142bed3d0);
    }
    return DAT_145ada1a8;
}
}   // namespace f4m_1411aebc0

// @f4 0x1411aec20
namespace f4m_1411aec20 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ada084;
extern uint32_t DAT_145ada080;
extern uint32_t DAT_145ada064;
extern uint32_t DAT_145ada060;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_1411aec20()
{
    if (!(DAT_145ada084 & 1)) {
        DAT_145ada084 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ada064 & 1)) {
            DAT_145ada064 |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyInvestigateLocation", 0, 0);
            DAT_145ada060 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ada060;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ada080 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ada080;
}
}   // namespace f4m_1411aec20

// @f4 0x1411aed00
namespace f4m_1411aed00 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ada094;
extern uint32_t DAT_145ada090;
extern uint32_t DAT_145ada04c;
extern uint32_t DAT_145ada048;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_1411aed00()
{
    if (!(DAT_145ada094 & 1)) {
        DAT_145ada094 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ada04c & 1)) {
            DAT_145ada04c |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicySearch", 0, 0);
            DAT_145ada048 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ada048;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ada090 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ada090;
}
}   // namespace f4m_1411aed00

// @f4 0x1411aede0
namespace f4m_1411aede0 {
// src: PDB 1.10.155
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;

extern unsigned DAT_145a5ce58;  // CombatPathingSearchPolicyStandard class type
extern unsigned DAT_145a5ce5c;  // CombatPathingSearchPolicyStandard static guard
extern unsigned DAT_145ada058;  // CombatPathingGoalPolicySearchWander class type
extern unsigned DAT_145ada05c;  // CombatPathingGoalPolicySearchWander static guard
extern unsigned DAT_145ada0b8;  // path request class type
extern unsigned DAT_145ada0bc;  // path request static guard
extern const char DAT_142d0ab18[];  // "CombatPathRequestGeneric"
extern const char DAT_142d0ebb0[];  // "CombatPathingSearchPolicyStandard"
extern const char DAT_142d75480[];  // "CombatPathingGoalPolicySearchWander"

// src: PDB 1.10.155
void FUN_141b10470(unsigned int* result, const char* text, int caseMode, int flags);  // BSCRC32::GenerateCRC
unsigned int FUN_14108a550(const char* name);  // CombatObjectBase::GenerateClassType

// Path request whose class type is the CRC of its goal policy and search policy
// names combined with the request family name.
// src: PDB 1.10.155
template <typename TGoalPolicy, typename TSearchPolicy>
class CombatPathRequestGeneric
{
public:
    static unsigned int GetClassType();
};

unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,
                                      CombatPathingSearchPolicyStandard>::GetClassType()
{
    unsigned int goalCrc;
    unsigned int searchCrc;

    if ((DAT_145ada0bc & 1) == 0)
    {
        DAT_145ada0bc |= 1;

        unsigned int goalPolicyType;
        if ((DAT_145ada05c & 1) == 0)
        {
            goalCrc = 0;
            DAT_145ada05c |= 1;
            FUN_141b10470(&goalCrc, DAT_142d75480, 0, 0);
            goalPolicyType = goalCrc;
            DAT_145ada058 = goalCrc;
        }
        else
        {
            goalPolicyType = DAT_145ada058;
        }

        unsigned int searchPolicyType;
        if ((DAT_145a5ce5c & 1) == 0)
        {
            searchCrc = 0;
            DAT_145a5ce5c |= 1;
            FUN_141b10470(&searchCrc, DAT_142d0ebb0, 0, 0);
            searchPolicyType = searchCrc;
            DAT_145a5ce58 = searchCrc;
        }
        else
        {
            searchPolicyType = DAT_145a5ce58;
        }

        unsigned int classType = goalPolicyType ^ searchPolicyType ^ FUN_14108a550(DAT_142d0ab18);
        DAT_145ada0b8 = classType;
        return classType;
    }

    return DAT_145ada0b8;
}
}   // namespace f4m_1411aede0

// @f4 0x1411aeec0
namespace f4m_1411aeec0 {
extern uint32_t DAT_145ada0f4;
extern uint32_t DAT_145ada0f0;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1411aec20();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411aeec0()
{
    if ((DAT_145ada0f4 & 1) == 0) {
        DAT_145ada0f4 |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_1411aec20() ^ FUN_140872020() ^ base;
        DAT_145ada0f0 = id;
        return id;
    }
    return DAT_145ada0f0;
}
}   // namespace f4m_1411aeec0

// @f4 0x1411aef50
namespace f4m_1411aef50 {
extern uint32_t DAT_145ada0ac;
extern uint32_t DAT_145ada0a8;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1411aed00();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411aef50()
{
    if ((DAT_145ada0ac & 1) == 0) {
        DAT_145ada0ac |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_1411aed00() ^ FUN_140872020() ^ base;
        DAT_145ada0a8 = id;
        return id;
    }
    return DAT_145ada0a8;
}
}   // namespace f4m_1411aef50

// @f4 0x1411aefe0
namespace f4m_1411aefe0 {
extern uint32_t DAT_145ada0d4;
extern uint32_t DAT_145ada0d0;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1411aede0();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411aefe0()
{
    if ((DAT_145ada0d4 & 1) == 0) {
        DAT_145ada0d4 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_1411aede0() ^ FUN_140872020() ^ base;
        DAT_145ada0d0 = id;
        return id;
    }
    return DAT_145ada0d0;
}
}   // namespace f4m_1411aefe0
