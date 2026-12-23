// src/f4staging/f4blk_141180000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <atomic>
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x14118a030
namespace f4m_14118a030 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14118ad70(void* object);

void FUN_14118a030(void* object) {
    PointerArray* children = FUN_14118ad70(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14118a030

// @f4 0x14118a0d0
namespace f4m_14118a0d0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14118ad70(void* object);

void FUN_14118a0d0(void* object) {
    PointerArray* children = FUN_14118ad70(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14118a0d0

// @f4 0x14118a130
namespace f4m_14118a130 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14118a130();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_14118a130()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14118a130

// @f4 0x14118a1f0
namespace f4m_14118a1f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBow;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextBow@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_14118a1f0

// @f4 0x14118a250
namespace f4m_14118a250 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBow;

template <class T> class CombatBehaviorTreeCreateContextNode;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextBow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>* object, unsigned int flags)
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
}   // namespace f4m_14118a250

// @f4 0x14118a2b0
namespace f4m_14118a2b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBowAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>* object, unsigned int flags)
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
}   // namespace f4m_14118a2b0

// @f4 0x14118a310
namespace f4m_14118a310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBowAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* object, unsigned int flags)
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
}   // namespace f4m_14118a310

// @f4 0x14118a370
namespace f4m_14118a370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14118a170(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14118a370(void* apArg1, int apArg2)
{
    FUN_14118a170(apArg1, apArg2);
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
}   // namespace f4m_14118a370

// @f4 0x14118a3d0
namespace f4m_14118a3d0 {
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

    void FUN_14118a3d0();
    void FUN_14118a7d0();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::FUN_14118a3d0()
{
    ThreadState* state = DAT_146a8c8f0;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    FUN_14118a7d0();
}
}   // namespace f4m_14118a3d0

// @f4 0x14118a440
namespace f4m_14118a440 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14118a440 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14118a3d0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14118a440 {
    void FUN_14118a440(BehaviorThread14118a440* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14118a440::FUN_14118a440(BehaviorThread14118a440* thread)
{
    FUN_14118a3d0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14118a440

// @f4 0x14118a450
namespace f4m_14118a450 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14118a450

// @f4 0x14118a480
namespace f4m_14118a480 {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void FUN_142936d38(void*, int, int);
void FUN_14118a480(Obj* self, int a) { FUN_142936d38(self->m_arr, 0, a); }
}   // namespace f4m_14118a480

// @f4 0x14118a490
namespace f4m_14118a490 {
// Does nothing (an empty override or callback).
void FUN_14118a490()
{
}
}   // namespace f4m_14118a490

// @f4 0x14118a4a0
namespace f4m_14118a4a0 {
// Does nothing (an empty override or callback).
void FUN_14118a4a0()
{
}
}   // namespace f4m_14118a4a0

// @f4 0x14118a4b0
namespace f4m_14118a4b0 {
struct Source_14118a4b0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
};

struct IndexPair_14118a4b0
{
    uint32_t first;                      
    uint32_t second;                     
};

struct Context_14118a4b0;

struct Object_14118a4b0
{
    Context_14118a4b0* owner;            
    IndexPair_14118a4b0 index;           
};

struct Local_14118a4b0
{
    uint64_t unk00;                      
    IndexPair_14118a4b0 pair;            
};

struct Context_14118a4b0
{
    uint8_t* buffer;                     
    uint32_t unk08;                      
    uint32_t offset;                     
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint64_t unk50;                      
    uint64_t unk58;                      
    uint64_t unk60;                      
    uint64_t unk68;                      
    uint64_t unk70;                      
    uint64_t unk78;                      
    uint64_t unk80;                      
    uint64_t unk88;                      
    uint64_t unk90;                      
    uint64_t unk98;                      
    uint64_t unka0;                      
    uint64_t unka8;                      
    uint64_t unkb0;                      
    uint64_t unkb8;                      
    uint64_t unkc0;                      
    uint64_t unkc8;                      
    uint64_t unkd0;                      
    uint64_t unkd8;                      
    uint64_t unke0;                      
    uint64_t unke8;                      
    uint64_t unkf0;                      
    uint64_t unkf8;                      
    uint64_t unk100;                     
    uint64_t unk108;                     
    uint64_t unk110;                     
    uint32_t count;                      
    uint32_t unk11c;                     
    uint64_t unk120;                     
    Context_14118a4b0* self;             
    IndexPair_14118a4b0 index;           
    uint64_t unk138;                     
    uint64_t unk140;                     
    uint32_t flag;                       
};

void FUN_141189ae0(Context_14118a4b0* context, void* out, uint64_t* source);
void FUN_14086c050(void*,uint32_t);
void FUN_1410c7c40(Context_14118a4b0* context, int unused);

void FUN_14118a4b0(Source_14118a4b0* source, Context_14118a4b0* context)
{
    Local_14118a4b0 local;
    FUN_141189ae0(context, &local, &source->unk28);

    uint32_t newOffset = context->offset + 0x10;
    FUN_14086c050((void*)context, newOffset);
    uint32_t oldOffset = (&context->offset)[0];
    context->offset = newOffset;

    Object_14118a4b0* pair = (Object_14118a4b0*)((&context->buffer)[0] + oldOffset);
    pair->owner = context->self;
    pair->index = context->index;

    uint32_t count = context->count;
    context->self = context;
    local.pair.first = count - 1;
    context->index = local.pair;

    if (context->flag != 1)
        FUN_1410c7c40(context, 0);
}
}   // namespace f4m_14118a4b0

// @f4 0x14118a660
namespace f4m_14118a660 {
// src: PDB 1.10.155 - CombatBehaviorThread and its nested stack/context types
struct CombatBehaviorThread;

struct ObjectPtr
{
    CombatBehaviorThread* pThread; // 0x0
    uint32_t uiStackIndex;         // 0x8
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;      // 0x0
    uint32_t uiBufferSize; // 0x8
    uint32_t uiSize;       // 0xc
};

struct CombatBehaviorThread
{
    CombatBehaviorStack stack;    // 0x000
    char stackFrameArray[0x108];  // 0x010
    uint32_t frameCount;          // 0x118
    uint32_t uiStackPosition;     // 0x11c
    char pad120[8];               // 0x120
    ObjectPtr contextPtr;         // 0x128
    char pad138[0x10];            // 0x138
    uint32_t eStatus;             // 0x148
};

extern "C" void FUN_14086c050(CombatBehaviorStack* stack, uint32_t size);     // CheckBuffer
extern "C" void FUN_1410c7c40(CombatBehaviorThread* thread, int childIndex);  // Descend

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::EnterContext  // src: PDB 1.10.155
extern "C" void FUN_14118a660(void* /*this*/, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->stack.uiSize + 16;
    FUN_14086c050(&apThread->stack, newSize);

    uint32_t oldSize = apThread->stack.uiSize;
    apThread->stack.uiSize = newSize;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    ObjectPtr* dest = reinterpret_cast<ObjectPtr*>(reinterpret_cast<char*>(apThread->stack.pBuffer) + oldSize);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    dest->pThread = apThread->contextPtr.pThread;
    *reinterpret_cast<uint64_t*>(&dest->uiStackIndex) = *reinterpret_cast<uint64_t*>(&apThread->contextPtr.uiStackIndex);

    uint32_t frameIndex = apThread->frameCount - 1;
    ObjectPtr newContext;
    newContext.pThread = apThread;
    newContext.uiStackIndex = frameIndex;
    apThread->contextPtr = newContext;

    if (apThread->eStatus != 1)
        FUN_1410c7c40(apThread, 0);
}
}   // namespace f4m_14118a660

// @f4 0x14118a6f0
namespace f4m_14118a6f0 {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextBow
{
public:
    ~CombatBehaviorContextBow();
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
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 16;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_14118a6f0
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
    StackFrameArray_14118a6f0 StackFrameArray;  // 0x010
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

// src: PC_PDB_2019 0x14118a6f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextBow>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_14118a6f0

// @f4 0x14118a770
namespace f4m_14118a770 {
class CombatBehaviorBowAttack;
extern void FUN_141188ab0(CombatBehaviorBowAttack*);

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

class CombatBehaviorBowAttack {
    unsigned char state[12];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14118a770
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = DAT_146a8c8f0->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    FUN_141188ab0(reinterpret_cast<CombatBehaviorBowAttack*>(frames->stack.pBuffer + entries[current.index].stackOffset));
    apThread->stack.uiSize -= sizeof(CombatBehaviorBowAttack);
}
}   // namespace f4m_14118a770

// @f4 0x14118a7d0
namespace f4m_14118a7d0 {
struct ScrapStackEntry_14118a7d0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_14118a7d0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_14118a7d0* heap;
        ScrapStackEntry_14118a7d0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_14118a7d0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_14118a7d0& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_14118a7d0
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_14118a7d0 entries; // 010
};

__declspec(thread) extern ScrapStack_14118a7d0* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_14118a7d0* stack, bool flag);
void FUN_1410c7be0(ScrapStack_14118a7d0* stack);
void FUN_1410c7e40(ScrapStack_14118a7d0* stack);

void FUN_14118a7d0(void* address)
{
    ScrapStack_14118a7d0* stack = DAT_146a8c8f0;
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
}   // namespace f4m_14118a7d0

// @f4 0x14118a840
namespace f4m_14118a840 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_14118a840(EntryArray* array, void* key)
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
}   // namespace f4m_14118a840

// @f4 0x14118a900
namespace f4m_14118a900 {
extern int DAT_145ad9dd8;
extern unsigned char DAT_145ad9dd0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becf60();

void* FUN_14118a900()
{
    if ((DAT_145ad9dd8 & 1) == 0)
    {
        DAT_145ad9dd8 = DAT_145ad9dd8 | 1;
        FUN_141b41d40(DAT_145ad9dd0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becf60);
    }
    return DAT_145ad9dd0;
}
}   // namespace f4m_14118a900

// @f4 0x14118aa00
namespace f4m_14118aa00 {
struct Data14118aa00 {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data14118aa00* FUN_14118ad70(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t FUN_14118aa00(void* object)
{
    return FUN_14118ad70(object)->value;
}
}   // namespace f4m_14118aa00

// @f4 0x14118aa20
namespace f4m_14118aa20 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_14118ad70();

unsigned int FUN_14118aa20()
{
	Result0* r0 = FUN_14118ad70();
	return (r0->u18 + 3) & 0xfffffffc;
}
}   // namespace f4m_14118aa20

// @f4 0x14118aa40
namespace f4m_14118aa40 {
extern int DAT_145ad9dd8;
extern unsigned char DAT_145ad9dd0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becf60();

void* FUN_14118aa40()
{
    if ((DAT_145ad9dd8 & 1) == 0)
    {
        DAT_145ad9dd8 = DAT_145ad9dd8 | 1;
        FUN_141b41d40(DAT_145ad9dd0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becf60);
    }
    return DAT_145ad9dd0;
}
}   // namespace f4m_14118aa40

// @f4 0x14118abc0
namespace f4m_14118abc0 {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Member8_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x8];
	Member8_Blob2 k8;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_140e8f110(Blob2*, unsigned __int64);
void FUN_140e8f200(void*, unsigned __int64);

void FUN_14118abc0(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0xc;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 0xff7fffff;
	v2->u4 = 0xff7fffff;
	v2->u8 = 0xff7fffff;
	}
	Blob2* v3 = (Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120);
	FUN_140e8f110(v3, auiArg2);
	FUN_140e8f200(&v3->k8, auiArg2);
}
}   // namespace f4m_14118abc0

// @f4 0x14118ac40
namespace f4m_14118ac40 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_14118ad70(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_14118ac40(void* arg2);
};

void Context140886780::FUN_14118ac40(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_14118ad70(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_14118ac40

// @f4 0x14118ad70
namespace f4m_14118ad70 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142becf00();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_14118ad70 {
    SingletonArray_14118ad70() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad9da0;
extern uint32_t DAT_145ad9dc8;
extern SingletonArray_14118ad70 DAT_145ad9da8;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_14118ad70* GetSingletonArray_14118ad70()
{
    long state = DAT_145ad9da0;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad9da0, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad9da0;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad9dc8 & 1)) {
        DAT_145ad9dc8 |= 1;
        DAT_145ad9da8.SingletonArray_14118ad70::SingletonArray_14118ad70();
        FUN_142936bcc(FUN_142becf00);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad9da0 = 2;
    }
    return &DAT_145ad9da8;
}
}   // namespace f4m_14118ad70

// @f4 0x14118ae60
namespace f4m_14118ae60 {
uint64_t FUN_14118aef0(uint64_t, uint64_t);
uint64_t FUN_1402abb20(uint64_t, uint64_t);
uint64_t FUN_14108bbf0(uint64_t, uint64_t);

uint64_t FUN_14118ae60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_14118aef0((static_cast<uint64_t>(value1) + value2), arg3);
    FUN_1402abb20((static_cast<uint64_t>(value1) + value2) + 0x8, arg3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    return FUN_14108bbf0(arg3, value5);
}
}   // namespace f4m_14118ae60

// @f4 0x14118aeb0
namespace f4m_14118aeb0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimeStamp {
public:
    // AITimeStamp::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_140e8f180(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_140e8f060(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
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
class CombatBehaviorBowAttack {
public:
    AITimer aiTimer00;
    AITimeStamp aiTimeStamp08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorBowAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorBowAttack* object = thread->GetObject<CombatBehaviorBowAttack>();
    object->aiTimer00.FUN_140e8f060(buffer);
    object->aiTimeStamp08.FUN_140e8f180(buffer);
}
}   // namespace f4m_14118aeb0

// @f4 0x14118aef0
namespace f4m_14118aef0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_14118ad70(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_14118aef0(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_14118ad70(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_14118aef0

// @f4 0x14118afc0
namespace f4m_14118afc0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14118afc0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141188e60(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14118afc0 {
    void FUN_14118afc0(BehaviorThread14118afc0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14118afc0::FUN_14118afc0(BehaviorThread14118afc0* thread)
{
    FUN_141188e60(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14118afc0

// @f4 0x14118afd0
namespace f4m_14118afd0 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_Bow_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_14118afd0
