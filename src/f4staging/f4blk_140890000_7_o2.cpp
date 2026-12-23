// src/f4staging/f4blk_140890000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <float.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140897030
namespace f4m_140897030 {
struct CombatBehaviorThread;

struct CombatBehaviorStack                     // src: PDB 1.10.155
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    struct ObjectPtr                            // src: PDB 1.10.155
    {
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };
};

struct CombatBehaviorObjectPtr                 // src: PDB 1.10.155
{
    CombatBehaviorThread* pThread;
    uint32_t uiStackIndex;
};

struct CombatBehaviorStackFrameArray            // src: PDB 1.10.155
{
    uint8_t data[0x108];
    uint32_t uiSize;
    uint32_t pad;
};

struct CombatBehaviorThread                    // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    uint32_t uiStackPosition;                      // 0x120
    uint32_t uiReserved;                           // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
    uint8_t pad138[0x10];                          // 0x138
    uint32_t eStatus;                              // 0x148
};

struct ContextNode {
    uint8_t pad00[0x28];
    uint8_t Data1;
};

extern "C" void FUN_140894210(CombatBehaviorStack* stack, CombatBehaviorStack::ObjectPtr* out, const void* expr);
extern "C" void FUN_14086c050(CombatBehaviorStack* stack, uint32_t size);
extern "C" void FUN_14088e990(uint64_t value);
extern "C" void FUN_1410c7c40(CombatBehaviorThread* thread, int childIndex);

void FUN_140897030(ContextNode* node, CombatBehaviorThread* apThread)
{
    CombatBehaviorStack::ObjectPtr pcontextPtr;
    FUN_140894210(&apThread->Stack, &pcontextPtr, &node->Data1);

    uint32_t newSize = apThread->Stack.uiSize + 16;
    FUN_14086c050(&apThread->Stack, newSize);

    uint32_t oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    CombatBehaviorObjectPtr* dest = reinterpret_cast<CombatBehaviorObjectPtr*>(apThread->Stack.pBuffer + oldSize);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    dest->pThread = apThread->ContextPtr.pThread;
    *reinterpret_cast<uint64_t*>(&dest->uiStackIndex) = *reinterpret_cast<const uint64_t*>(&apThread->ContextPtr.uiStackIndex);

    uint32_t frameIndex = apThread->StackFrameArray.uiSize - 1;
    CombatBehaviorObjectPtr newContext;
    newContext.pThread = apThread;
    newContext.uiStackIndex = frameIndex;
    apThread->ContextPtr = newContext;

    FUN_14088e990(pcontextPtr.pStack
        ? static_cast<uint64_t>(pcontextPtr.uiPosition) + *reinterpret_cast<const uint64_t*>(pcontextPtr.pStack)
        : 0);

    if (apThread->eStatus != 1)
        FUN_1410c7c40(apThread, 0);
}
}   // namespace f4m_140897030

// @f4 0x1408971f0
namespace f4m_1408971f0 {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    void* pCurrentNode;                 // 0x138
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) struct CombatBehaviorThread* DAT_146a8c8f0;

// CheckBuffer (src: PDB 1.10.155)
extern "C" void __fastcall FUN_14086c050(CombatBehaviorStack* stack, unsigned int newSize);

// IndexChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall FUN_1410c3fe0(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7fd0(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7be0(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall FUN_1410c7c40(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Enter
// src: PDB 1.10.155 - RTTI virtual slot 2
void __fastcall FUN_1408971f0(void* /*this*/, CombatBehaviorThread* apThread)
{
    unsigned int newSize = apThread->Stack.uiSize + 4;
    FUN_14086c050(&apThread->Stack, newSize);
    apThread->Stack.uiSize = newSize;

    const unsigned int& stackPosition = apThread->uiStackPosition;
    unsigned __int64 stackAddress = (unsigned __int64)apThread->Stack.pBuffer + stackPosition;
    CombatBehaviorThread* nodeThread = DAT_146a8c8f0;
    void* currentNode = nodeThread->pCurrentNode;
    unsigned int childIndex = FUN_1410c3fe0((void*)(stackAddress + 1), currentNode, 0xFFFFFFFFu);

    if (childIndex != -1)
    {
        FUN_1410c7c40(DAT_146a8c8f0, childIndex);
    }
    else
    {
        FUN_1410c7fd0(DAT_146a8c8f0, true);
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_1408971f0

// @f4 0x140897280
namespace f4m_140897280 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14086ed10(void* self);

struct BSSimpleList_140897280 {
    void* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_140897280(void* self, BSSimpleList_140897280* list)
{
    uint32_t newSize = list->size + 8;
    FUN_14086c050(list, newSize);
    uint32_t oldSize = list->size;
    list->size = newSize;
    uint8_t* p = static_cast<uint8_t*>(list->data) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 4) = 0xFFFFFFFF;
    }
    uint8_t* q = static_cast<uint8_t*>(list->data) + list->unk120;
    FUN_14086ed10(q);
}
}   // namespace f4m_140897280

// @f4 0x1408972d0
namespace f4m_1408972d0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1408905c0(void* self);

struct FUN_1408972d0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void FUN_1408972d0(FUN_1408972d0_Struct* self, FUN_1408972d0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    FUN_14086c050(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    FUN_1408905c0(target);
}
}   // namespace f4m_1408972d0

// @f4 0x140897340
namespace f4m_140897340 {
// Byte stack that combat behavior nodes keep their state on.
struct BehaviorStack
{
    char* data;
    uint32_t capacity;       // 0x08
    uint32_t size;           // 0x0c
    uint8_t pad10[0x110];
    uint32_t contextOffset;  // 0x120
};

void FUN_14086c050(BehaviorStack* stack, uint32_t size);

void FUN_140890c40(char* context);

// Per-node state of the gun-fire behavior: two timestamps, unset by default.
struct GunFireState
{
    float lastFireTime;
    float nextFireTime;

    GunFireState() : lastFireTime(-FLT_MAX), nextFireTime(-FLT_MAX) {}
};

// Behavior tree node for gun fire.
struct GunFireNode
{
    void FUN_140897340(BehaviorStack* stack);
};

// Enter: pushes a fresh gun-fire state onto the stack, then starts the behavior on the current context.
void GunFireNode::FUN_140897340(BehaviorStack* stack)
{
    uint32_t newSize = stack->size + sizeof(GunFireState);
    FUN_14086c050(stack, newSize);
    uint32_t offset = stack->size;
    stack->size = newSize;
    new (stack->data + offset) GunFireState;
    FUN_140890c40(stack->data + stack->contextOffset);
}
}   // namespace f4m_140897340

// @f4 0x140897390
namespace f4m_140897390 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1408911b0(void* self);

struct Container_140897390 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_140897390(void* unused_rcx, Container_140897390* self)
{
    uint32_t newSize = self->size + 0x10;
    FUN_14086c050(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    FUN_1408911b0(self->data + off);
}
}   // namespace f4m_140897390

// @f4 0x1408973f0
namespace f4m_1408973f0 {
typedef struct CombatBehaviorGunReload CombatBehaviorGunReload;

struct CombatBehaviorThread
{
    void *pBuffer;
    char pad_c[0x04];
    unsigned int uiSize;
    char pad_10[0x120 - 0x10];
    unsigned int uiStackPosition;
};

void FUN_14086c050(CombatBehaviorThread *apThread, unsigned int a2);
void FUN_140895100(void *thisptr);
void FUN_140891690(CombatBehaviorGunReload *thisptr);

void CombatBehaviorTreeNodeObject_CombatBehaviorGunReload__Enter(
    void *pThis, CombatBehaviorThread *apThread)  // src: PDB 1.10.155
{
    unsigned int v3 = apThread->uiSize + 4;
    FUN_14086c050(apThread, v3);
    unsigned int oldSize = apThread->uiSize;
    apThread->uiSize = v3;
    uint8_t *p = (uint8_t *)apThread->pBuffer + oldSize;
    if (p != nullptr)
        FUN_140895100((void *)(p + 1));
    CombatBehaviorGunReload *pReload = (CombatBehaviorGunReload *)((uint8_t *)apThread->pBuffer + apThread->uiStackPosition);
    FUN_140891690(pReload);
}
}   // namespace f4m_1408973f0

// @f4 0x140897440
namespace f4m_140897440 {
struct ReloadNode;
struct ReloadState;

struct ReloadFlags
{
    uint8_t animationState[7];
};

struct ReloadParameters
{
    uint8_t status;
    ReloadFlags flags;
    void* cover;
    float coverX;
    float coverY;
    float coverZ;
};

struct BehaviorBuffer
{
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t used;
    uint8_t behaviorState[0x110];
    uint32_t reloadStateOffset;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_14086c050(BehaviorBuffer* buffer, uint32_t capacity);
void FUN_140895100(ReloadFlags* flags);
void FUN_140891990(ReloadState* state);

void FUN_140897440(ReloadNode*, BehaviorBuffer* context)
{
    const uint32_t required = context->used + sizeof(ReloadParameters);
    FUN_14086c050(context, required);
    const uint32_t offset = context->used;
    context->used = required;

    ReloadParameters* parameters = reinterpret_cast<ReloadParameters*>(context->buffer + offset);
    if (parameters)
    {
        FUN_140895100(&parameters->flags);
        parameters->cover = 0;
        parameters->coverX = DAT_145c08da0;
        parameters->coverY = DAT_145c08da4;
        parameters->coverZ = DAT_145c08da8;
    }
    return FUN_140891990(reinterpret_cast<ReloadState*>(context->buffer + context->reloadStateOffset));
}
}   // namespace f4m_140897440

// @f4 0x1408974c0
namespace f4m_1408974c0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_140890aa0(void* self);

struct FUN_1408972d0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void FUN_1408974c0(FUN_1408972d0_Struct* self, FUN_1408972d0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    FUN_14086c050(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    FUN_140890aa0(target);
}
}   // namespace f4m_1408974c0

// @f4 0x140897530
namespace f4m_140897530 {
void FUN_14086c050(void* object, int value);
void FUN_140891030(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_140897530(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 8;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
    }
    FUN_140891030(object->base + object->unknown120);
}
}   // namespace f4m_140897530

// @f4 0x140897580
namespace f4m_140897580 {
struct Vec4Min_140897580
{
    Vec4Min_140897580() throw() : x(-3.402823466e+38f), y(-3.402823466e+38f), z(-3.402823466e+38f), w(-3.402823466e+38f) {}
    float x, y, z, w;
};

struct BehaviorStack_140897580
{
    char* data;                     // 0x000
    uint32_t pad08;
    uint32_t top;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                 // 0x120
};

void FUN_14086c050(BehaviorStack_140897580* stack, uint32_t size);
void FUN_140891510(void* frame);

void FUN_140897580(void* node, BehaviorStack_140897580* stack)
{
    uint32_t top = stack->top + sizeof(Vec4Min_140897580);
    FUN_14086c050(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) Vec4Min_140897580;
    FUN_140891510(stack->data + stack->frame);
}
}   // namespace f4m_140897580

// @f4 0x1408975e0
namespace f4m_1408975e0 {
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

// The context CombatBehaviorContextGun behaviors run in.  src: RTTI
class CombatBehaviorContextGun {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // CombatBehaviorContextGun::Update(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14088e990();
    void Update() { FUN_14088e990(); }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextGun* context = object.Get<CombatBehaviorContextGun>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1408975e0

// @f4 0x140897680
namespace f4m_140897680 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void FUN_1409b3c40(ObjectCallGuard* guard, void* target);  // takes the guard
void FUN_1409b3c70(ObjectCallGuard* guard);                // releases the guard
void* FUN_1409b3c20(void* owner);                          // the object to call
void FUN_140891880(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void FUN_140897680(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    FUN_1409b3c40(&guard, owner->target);
    FUN_140891880(FUN_1409b3c20(owner), argument);
    FUN_1409b3c70(&guard);
}
}   // namespace f4m_140897680

// @f4 0x1408976d0
namespace f4m_1408976d0 {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextGun
{
public:
    void Exit();
    ~CombatBehaviorContextGun();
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

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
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
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x40;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_1408976d0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_1408976d0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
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

// src: PC_PDB_2019 0x1408976d0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->ContextPtr.Get<CombatBehaviorContextGun>()->Exit();
    apThread->Stack.Deallocate<CombatBehaviorContextGun>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_1408976d0

// @f4 0x140897780
namespace f4m_140897780 {
// Virtual function slot 3 of a CombatBehavior child selector (RTTI): it shrinks the
// signed child counter at +0x0C of the node it is given by a fixed amount.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

void CombatBehaviorTreeNodeObjectBase::AdjustChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_140897780

// @f4 0x140897790
namespace f4m_140897790 {
// The combat behavior tree's execution stack: node records are pushed as raw bytes.
struct CombatBehaviorTreeStack {
    void* records;         // base of the record buffer
    uint32_t unk08;
    uint32_t recordBytes;  // total bytes of pushed records
};

static_assert(offsetof(CombatBehaviorTreeStack, recordBytes) == 0x0C, "recordBytes sits at 0x0C");

// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorLoopFallbackSelector@VNextChildSelector@@@@
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void FUN_140897790(CombatBehaviorTreeStack* stack);
};

// Pops the 8-byte record this node pushed on the execution stack.
void CombatBehaviorTreeNodeObjectBase::FUN_140897790(CombatBehaviorTreeStack* stack) {
    stack->recordBytes -= 8;
}
}   // namespace f4m_140897790

// @f4 0x140897830
namespace f4m_140897830 {
class CombatBehaviorGunFire;
extern void FUN_14088f500(CombatBehaviorGunFire*);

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

class CombatBehaviorGunFire {
    void* state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x140897830
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = DAT_146a8c8f0->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    FUN_14088f500(reinterpret_cast<CombatBehaviorGunFire*>(frames->stack.pBuffer + entries[current.index].stackOffset));
    apThread->stack.uiSize -= sizeof(CombatBehaviorGunFire);
}
}   // namespace f4m_140897830

// @f4 0x140897890
namespace f4m_140897890 {
// Behavior-tree node instance; its body is handled by FUN_14088f500.
struct CombatBehaviorNodeInstance;

void FUN_14088f500(CombatBehaviorNodeInstance* instance);

// One entry of a tree's node table: the instance lives at base + offset.
struct CombatBehaviorNodeEntry
{
    void* node;
    uint32_t offset;
};

// Node table of the running behavior tree. Bit 31 of flags means the entries are stored inline.
struct CombatBehaviorTreeData
{
    char* base;
    uint64_t unk08;
    uint32_t flags;
    union
    {
        CombatBehaviorNodeEntry* entries;
        CombatBehaviorNodeEntry inlineEntries[1];
    };

    CombatBehaviorNodeEntry* GetEntries() { return (flags & 0x80000000) ? inlineEntries : entries; }
};

// Reference to one node of a tree: the tree's node table and the node's index in it.
struct CombatBehaviorNodeRef
{
    CombatBehaviorTreeData* tree;
    uint32_t index;
};

// Per-thread behavior-tree execution context.
struct CombatBehaviorThreadContext
{
    char unk000[0x128];
    CombatBehaviorNodeRef current;
};

extern __declspec(thread) CombatBehaviorThreadContext* DAT_146a8c8f0;

// Stack of the running tree; each frame is 16 bytes.
struct CombatBehaviorStack
{
    uint64_t unk00;
    uint32_t unk08;
    int32_t top;
};

// Stands in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge> (src: RTTI); this is its slot 3.
struct CombatBehaviorGunFireChargeNode
{
    virtual ~CombatBehaviorGunFireChargeNode();
    void FUN_140897890(CombatBehaviorStack* stack);
};

// Runs the current node's instance, then pops its frame.
void CombatBehaviorGunFireChargeNode::FUN_140897890(CombatBehaviorStack* stack)
{
    CombatBehaviorThreadContext* context = DAT_146a8c8f0;
    CombatBehaviorNodeRef current = context->current;
    CombatBehaviorNodeEntry* entries = current.tree->GetEntries();
    FUN_14088f500(reinterpret_cast<CombatBehaviorNodeInstance*>(current.tree->base + entries[current.index].offset));
    stack->top -= 16;
}
}   // namespace f4m_140897890

// @f4 0x1408978f0
namespace f4m_1408978f0 {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void FUN_140896b00(void* entry, uint32_t unk);  // destroys one 0x4-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top 0x4-byte entry and pops it.
void FUN_1408978f0(void* owner, EntryByteStackTop* stack)
{
    FUN_140896b00(stack->data + (stack->top - 0x4), 0);
    stack->top -= 0x4;
}
}   // namespace f4m_1408978f0

// @f4 0x140897920
namespace f4m_140897920 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_140892630(void* entry);  // called on the marked entry
void FUN_140895f80(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void FUN_140897920(void* owner, EntryByteStack* stack)
{
    FUN_140892630(stack->data + stack->markOffset);
    FUN_140895f80(stack->data + (stack->top - 0x20));
    stack->top -= 0x20;
}
}   // namespace f4m_140897920

// @f4 0x140897950
namespace f4m_140897950 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_140890b60(void* entry);  // called on the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands the marked entry
// to 0x140890b60, then pops the top 0x18 bytes.
void FUN_140897950(void* owner, EntryByteStack* stack)
{
    FUN_140890b60(stack->data + stack->markOffset);
    stack->top -= 0x18;
}
}   // namespace f4m_140897950

// @f4 0x140897980
namespace f4m_140897980 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_1408910f0(void* entry);  // called on the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands the marked entry
// to 0x1408910f0, then pops the top 0x8 bytes.
void FUN_140897980(void* owner, EntryByteStack* stack)
{
    FUN_1408910f0(stack->data + stack->markOffset);
    stack->top -= 0x8;
}
}   // namespace f4m_140897980

// @f4 0x1408979b0
namespace f4m_1408979b0 {
// Virtual slot 3 of the suppressive-fire-charge behavior node: destroys the node's object in the context's object
// stack and pops its 16-byte slot.

struct NodeObject
{
	void FUN_1408915d0();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct BehaviorContext
{
	char* objectStack;     // 000
	uint32_t unk008;       // 008
	uint32_t stackSize;    // 00C
	uint64_t unk010;       // 010
	uint64_t unk018;       // 018
	uint64_t unk020;       // 020
	uint64_t unk028;       // 028
	uint64_t unk030;       // 030
	uint64_t unk038;       // 038
	uint64_t unk040;       // 040
	uint64_t unk048;       // 048
	uint64_t unk050;       // 050
	uint64_t unk058;       // 058
	uint64_t unk060;       // 060
	uint64_t unk068;       // 068
	uint64_t unk070;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint64_t unk088;       // 088
	uint64_t unk090;       // 090
	uint64_t unk098;       // 098
	uint64_t unk0A0;       // 0A0
	uint64_t unk0A8;       // 0A8
	uint64_t unk0B0;       // 0B0
	uint64_t unk0B8;       // 0B8
	uint64_t unk0C0;       // 0C0
	uint64_t unk0C8;       // 0C8
	uint64_t unk0D0;       // 0D0
	uint64_t unk0D8;       // 0D8
	uint64_t unk0E0;       // 0E0
	uint64_t unk0E8;       // 0E8
	uint64_t unk0F0;       // 0F0
	uint64_t unk0F8;       // 0F8
	uint64_t unk100;       // 100
	uint64_t unk108;       // 108
	uint64_t unk110;       // 110
	uint64_t unk118;       // 118
	uint32_t objectOffset; // 120
};

struct SuppressiveFireChargeNode
{
	void FUN_1408979b0(BehaviorContext* a_context);
};

void SuppressiveFireChargeNode::FUN_1408979b0(BehaviorContext* a_context)
{
	NodeObject* object = (NodeObject*)(a_context->objectStack + a_context->objectOffset);
	object->FUN_1408915d0();
	a_context->stackSize -= sizeof(NodeObject);
}
}   // namespace f4m_1408979b0

// @f4 0x140897a00
namespace f4m_140897a00 {
struct ScrapStackEntry_140897a00
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_140897a00
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_140897a00* heap;
        ScrapStackEntry_140897a00 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_140897a00* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_140897a00& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_140897a00
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_140897a00 entries; // 010
};

__declspec(thread) extern ScrapStack_140897a00* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_140897a00* stack, bool flag);
void FUN_1410c7be0(ScrapStack_140897a00* stack);
void FUN_1410c7e40(ScrapStack_140897a00* stack);

void FUN_140897a00(void* address)
{
    ScrapStack_140897a00* stack = DAT_146a8c8f0;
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
}   // namespace f4m_140897a00

// @f4 0x140897a70
namespace f4m_140897a70 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_140897a70(EntryArray* array, void* key)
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
}   // namespace f4m_140897a70

// @f4 0x140897b60
namespace f4m_140897b60 {
extern int DAT_145a5cbb0;
extern unsigned char DAT_145a5cba8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc54c0();

void* FUN_140897b60()
{
    if ((DAT_145a5cbb0 & 1) == 0)
    {
        DAT_145a5cbb0 = DAT_145a5cbb0 | 1;
        FUN_141b41d40(DAT_145a5cba8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc54c0);
    }
    return DAT_145a5cba8;
}
}   // namespace f4m_140897b60

// @f4 0x140897bc0
namespace f4m_140897bc0 {
extern int DAT_145a5cbc0;
extern unsigned char DAT_145a5cbb8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc54d0();

void* FUN_140897bc0()
{
    if ((DAT_145a5cbc0 & 1) == 0)
    {
        DAT_145a5cbc0 = DAT_145a5cbc0 | 1;
        FUN_141b41d40(DAT_145a5cbb8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc54d0);
    }
    return DAT_145a5cbb8;
}
}   // namespace f4m_140897bc0

// @f4 0x140897c20
namespace f4m_140897c20 {
extern int DAT_145a5cb10;
extern unsigned char DAT_145a5cb08[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc54e0();

void* FUN_140897c20()
{
    if ((DAT_145a5cb10 & 1) == 0)
    {
        DAT_145a5cb10 = DAT_145a5cb10 | 1;
        FUN_141b41d40(DAT_145a5cb08, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc54e0);
    }
    return DAT_145a5cb08;
}
}   // namespace f4m_140897c20

// @f4 0x140897c80
namespace f4m_140897c80 {
extern int DAT_145a5cb20;
extern unsigned char DAT_145a5cb18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc54f0();

void* FUN_140897c80()
{
    if ((DAT_145a5cb20 & 1) == 0)
    {
        DAT_145a5cb20 = DAT_145a5cb20 | 1;
        FUN_141b41d40(DAT_145a5cb18, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc54f0);
    }
    return DAT_145a5cb18;
}
}   // namespace f4m_140897c80

// @f4 0x140897ce0
namespace f4m_140897ce0 {
extern int DAT_145a5cb50;
extern unsigned char DAT_145a5cb48[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5500();

void* FUN_140897ce0()
{
    if ((DAT_145a5cb50 & 1) == 0)
    {
        DAT_145a5cb50 = DAT_145a5cb50 | 1;
        FUN_141b41d40(DAT_145a5cb48, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5500);
    }
    return DAT_145a5cb48;
}
}   // namespace f4m_140897ce0

// @f4 0x140897d40
namespace f4m_140897d40 {
extern int DAT_145a5cb30;
extern unsigned char DAT_145a5cb28[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5510();

void* FUN_140897d40()
{
    if ((DAT_145a5cb30 & 1) == 0)
    {
        DAT_145a5cb30 = DAT_145a5cb30 | 1;
        FUN_141b41d40(DAT_145a5cb28, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5510);
    }
    return DAT_145a5cb28;
}
}   // namespace f4m_140897d40

// @f4 0x140897da0
namespace f4m_140897da0 {
extern int DAT_145a5cb70;
extern unsigned char DAT_145a5cb68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5520();

void* FUN_140897da0()
{
    if ((DAT_145a5cb70 & 1) == 0)
    {
        DAT_145a5cb70 = DAT_145a5cb70 | 1;
        FUN_141b41d40(DAT_145a5cb68, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5520);
    }
    return DAT_145a5cb68;
}
}   // namespace f4m_140897da0

// @f4 0x140897e00
namespace f4m_140897e00 {
void FUN_141b41d40(void** text, const char* value);
int FUN_142936bcc(void (*func)());
void FUN_142bc5530();

extern uint32_t DAT_145a5cba0;
extern void* DAT_145a5cb98;

// Returns the cached "CombatBehaviorTreeNodeObject" string, creating it on first use.
void** FUN_140897e00()
{
    if (!(DAT_145a5cba0 & 1)) {
        DAT_145a5cba0 |= 1;
        FUN_141b41d40(&DAT_145a5cb98, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5530);
    }
    return &DAT_145a5cb98;
}
}   // namespace f4m_140897e00

// @f4 0x140897e60
namespace f4m_140897e60 {
extern int DAT_145a5cb90;
extern unsigned char DAT_145a5cb88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5540();

void* FUN_140897e60()
{
    if ((DAT_145a5cb90 & 1) == 0)
    {
        DAT_145a5cb90 = DAT_145a5cb90 | 1;
        FUN_141b41d40(DAT_145a5cb88, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5540);
    }
    return DAT_145a5cb88;
}
}   // namespace f4m_140897e60

// @f4 0x140897ec0
namespace f4m_140897ec0 {
extern int DAT_145a5cb60;
extern unsigned char DAT_145a5cb58[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5550();

void* FUN_140897ec0()
{
    if ((DAT_145a5cb60 & 1) == 0)
    {
        DAT_145a5cb60 = DAT_145a5cb60 | 1;
        FUN_141b41d40(DAT_145a5cb58, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5550);
    }
    return DAT_145a5cb58;
}
}   // namespace f4m_140897ec0

// @f4 0x140897f20
namespace f4m_140897f20 {
extern int DAT_145a5cb40;
extern unsigned char DAT_145a5cb38[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5560();

void* FUN_140897f20()
{
    if ((DAT_145a5cb40 & 1) == 0)
    {
        DAT_145a5cb40 = DAT_145a5cb40 | 1;
        FUN_141b41d40(DAT_145a5cb38, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5560);
    }
    return DAT_145a5cb38;
}
}   // namespace f4m_140897f20

// @f4 0x140897f80
namespace f4m_140897f80 {
extern int DAT_145a5cb80;
extern unsigned char DAT_145a5cb78[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5570();

void* FUN_140897f80()
{
    if ((DAT_145a5cb80 & 1) == 0)
    {
        DAT_145a5cb80 = DAT_145a5cb80 | 1;
        FUN_141b41d40(DAT_145a5cb78, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5570);
    }
    return DAT_145a5cb78;
}
}   // namespace f4m_140897f80

// @f4 0x140897fe0
namespace f4m_140897fe0 {
extern uint32_t DAT_145a5cad4;
extern const char DAT_142d0d468[];
extern uint32_t DAT_145a5cad0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140897fe0()
{
    if ((DAT_145a5cad4 & 1) == 0) {
        DAT_145a5cad4 |= 1;
        DAT_145a5cad0 = FUN_14108a550(DAT_142d0d468);
    }
    return DAT_145a5cad0;
}
}   // namespace f4m_140897fe0
