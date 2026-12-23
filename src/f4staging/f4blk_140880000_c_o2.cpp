// src/f4staging/f4blk_140880000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>

// @f4 0x14088c000
namespace f4m_14088c000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088c000(void* apArg1, int apArg2)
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
}   // namespace f4m_14088c000

// @f4 0x14088c060
namespace f4m_14088c060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088c060(void* apArg1, int apArg2)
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
}   // namespace f4m_14088c060

// @f4 0x14088c0c0
namespace f4m_14088c0c0 {
struct MemoryManager;
class CombatBlackboardMemberBase;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141001390(CombatBlackboardMemberBase* member);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

CombatBlackboardMemberBase* FUN_14088c0c0(CombatBlackboardMemberBase* member, uint32_t flags)
{
    FUN_141001390(member);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, member, false);
    }
    return member;
}
}   // namespace f4m_14088c0c0

// @f4 0x14088c120
namespace f4m_14088c120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141001390(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088c120(void* apArg1, int apArg2)
{
    FUN_141001390(apArg1, apArg2);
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
}   // namespace f4m_14088c120

// @f4 0x14088c180
namespace f4m_14088c180 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14088b9a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088c180(void* apArg1, int apArg2)
{
    FUN_14088b9a0(apArg1, apArg2);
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
}   // namespace f4m_14088c180

// @f4 0x14088c1e0
namespace f4m_14088c1e0 {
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

    void FUN_14088c1e0();
    void FUN_14088cc80();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::FUN_14088c1e0()
{
    ThreadState* state = DAT_146a8c8f0;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    FUN_14088cc80();
}
}   // namespace f4m_14088c1e0

// @f4 0x14088c250
namespace f4m_14088c250 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_14088c1e0(unsigned __int64, Ptr*);
void FUN_14088c250(int, Ptr* p) { FUN_14088c1e0(p->m_off + p->m_base, p); }
}   // namespace f4m_14088c250

// @f4 0x14088c260
namespace f4m_14088c260 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_14088c260()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14088c260

// @f4 0x14088c290
namespace f4m_14088c290 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_14088c290()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14088c290

// @f4 0x14088c2c0
namespace f4m_14088c2c0 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_14088c2c0()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14088c2c0

// @f4 0x14088c2f0
namespace f4m_14088c2f0 {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* FUN_14088c2f0(void* unused, NiRefObject* object)
{
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    return object;
}
}   // namespace f4m_14088c2f0

// @f4 0x14088c300
namespace f4m_14088c300 {
// Reasoned: updates only for a positive time step.
struct FUN_14088c300_Object
{
    void FUN_1408894f0(float step);
    void FUN_14088c300(float step);
};

void FUN_14088c300_Object::FUN_14088c300(float step)
{
    if (step > 0.0f)
        FUN_1408894f0(step);
}
}   // namespace f4m_14088c300

// @f4 0x14088c310
namespace f4m_14088c310 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_14088c310(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_14088c310

// @f4 0x14088c350
namespace f4m_14088c350 {
// A BSTArray of 0x18-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray18 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_14088c350(ScrapArray18* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x18);
}
}   // namespace f4m_14088c350

// @f4 0x14088c390
namespace f4m_14088c390 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14088c390(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14088c390

// @f4 0x14088c460
namespace f4m_14088c460 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;  // 08
};

class Actor : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    T* pObject;  // 00
};

// A two-member value type, as the array stores it.
// src: RTTI
template <class First, class Second>
struct BSTTuple
{
    First first;    // 00
    Second second;  // sizeof(First)
};

// The scrap heap block a BSTArray's elements come from.  src: RTTI
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;   // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// The engine's dynamic array.  src: RTTI
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// Releases every element; a free request returns the block to the scrap heap.
// src: PC_PDB_2019 0x14088c460 (Game/AI/Combat/CombatBehaviorRangedGrenade.cpp)
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* pItems = static_cast<T*>(Allocator::data);
    if (pItems) {
        const uint32_t uiCount = size;
        for (uint32_t i = 0; i < uiCount; ++i) {
            pItems[i].first.~NiPointer<Actor>();
        }
        if (abFreeMemory) {
            Allocator::Deallocate();
        }
        size = 0;
    }
}

template class BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>;
}   // namespace f4m_14088c460

// @f4 0x14088c510
namespace f4m_14088c510 {
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// 32-bit value into the slot when there is one (placement new).
void FUN_14088c510(void* owner, uint32_t* slot, const uint32_t* value)
{
    new (slot) uint32_t(*value);
}
}   // namespace f4m_14088c510

// @f4 0x14088c520
namespace f4m_14088c520 {
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Puts -FLT_MAX
// in the slot when there is one (placement new).
void FUN_14088c520(void* owner, float* slot)
{
    new (slot) float(-FLT_MAX);
}
}   // namespace f4m_14088c520

// @f4 0x14088c530
namespace f4m_14088c530 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14088c530(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14088c530

// @f4 0x14088c570
namespace f4m_14088c570 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14088c570(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14088c570

// @f4 0x14088c5b0
namespace f4m_14088c5b0 {
struct MemoryManager;
struct EntryAllocator;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

void FUN_14088c5b0(EntryAllocator*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_14088c5b0

// @f4 0x14088c600
namespace f4m_14088c600 {
// Does nothing (an empty override or callback).
void FUN_14088c600()
{
}
}   // namespace f4m_14088c600

// @f4 0x14088c610
namespace f4m_14088c610 {
void FUN_14088c610(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14088c610

// @f4 0x14088c620
namespace f4m_14088c620 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_14088c620();
};

void TESObjectREFR::FUN_14088c620()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_14088c620

// @f4 0x14088c630
namespace f4m_14088c630 {
class HandleReference
{
public:
    virtual ~HandleReference();
    virtual void DeleteThis() throw();

    long references;
};

struct FormHeader
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct WorldReference
{
    FormHeader form;
    HandleReference handle;
};

struct ReferenceEntry
{
    WorldReference* reference;

    ~ReferenceEntry() throw()
    {
        WorldReference* object = reference;
        if (object)
        {
            HandleReference* handle = &object->handle;
            if (!(_InterlockedDecrement(&handle->references) & 0x3ff))
                handle->DeleteThis();
        }
    }

    void* owner;
    uint64_t flags;
};

struct ReferenceArray
{
    void* allocator;
    ReferenceEntry* entries;
};

void FUN_14088c630(ReferenceArray* array, uint32_t first, uint32_t count)
{
    ReferenceEntry* entry = array->entries + first;
    if (count != 0)
    {
        size_t remaining = count;
        do
        {
            entry->~ReferenceEntry();
            ++entry;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_14088c630

// @f4 0x14088c6a0
namespace f4m_14088c6a0 {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry14088c6a0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray14088c6a0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry14088c6a0* heapEntries;
        ValueEntry14088c6a0 localEntries[1];
    };

    ValueEntry14088c6a0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle14088c6a0
{
    ValueArray14088c6a0* values;
    uint32_t index;
};

struct CombatBehaviorThread14088c6a0
{
    char pad000[0x128];
    ValueHandle14088c6a0 handle;
    char pad138[0x148 - 0x138];
    int eState;
};

// CombatBehaviorThread::Ascend
void FUN_1410c7be0(CombatBehaviorThread14088c6a0* apThread);
// CombatBehaviorThread::Descend
void FUN_1410c7c40(CombatBehaviorThread14088c6a0* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread14088c6a0* DAT_146a8c8f0;

inline void* GetValuePointer14088c6a0(ValueArray14088c6a0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA14088c6a0
{
    uint64_t unk00;
};

struct ContextBaseB14088c6a0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA14088c6a0, ContextBaseB14088c6a0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc14088c6a0)() const;

struct Expression14088c6a0
{
    bool (*func)(float);
    MemberFunc14088c6a0 member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread14088c6a0* pThread = DAT_146a8c8f0;
        ValueHandle14088c6a0 handle = pThread->handle;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer14088c6a0(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode14088c6a0
{
    char pad00[0x28];
    Expression14088c6a0 expression;
    bool bFailState;
};

void FUN_14088c6a0(const ConditionalNode14088c6a0* node, CombatBehaviorThread14088c6a0* apThread)
{
    if (node->expression)
    {
        FUN_1410c7c40(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eState = 1;
    FUN_1410c7be0(apThread);
}
}   // namespace f4m_14088c6a0

// @f4 0x14088c740
namespace f4m_14088c740 {
extern "C" void* FUN_1410c97a0(void* self);
extern "C" void FUN_1410c7c40(void* self, int value);
extern "C" void FUN_1410c7be0(void* self);

struct Cls_14088c740 {
    uint8_t unk00[0x28];
    bool (__fastcall* fn28)(void*);
    uint8_t unk30[0x08];
    uint8_t unk38;
};

struct Cls_14088c740_arg {
    uint8_t unk00[0x148];
    uint32_t field148;
};

extern "C" void FUN_14088c740(Cls_14088c740* self, Cls_14088c740_arg* arg)
{
    void* p = FUN_1410c97a0(reinterpret_cast<uint8_t*>(self) + 0x30);
    if (self->fn28(p)) {
        FUN_1410c7c40(arg, 0);
        return;
    }
    if (self->unk38 != 0) {
        arg->field148 = 1;
    }
    FUN_1410c7be0(arg);
}
}   // namespace f4m_14088c740

// @f4 0x14088c7a0
namespace f4m_14088c7a0 {
class CombatBehaviorContextGrenade;
class CombatBehaviorEquipContext;
class CombatInventoryItem;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;

template <class T>
class NiPointer;

template <class T, class Func>
class CombatBehaviorMemberFunc;

template <class Func>
class CombatBehaviorExpression {
public:
    uint64_t func;
};

class CombatBehaviorStack {
public:
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    void FUN_14086c050(uint32_t size);
    ObjectPtr FUN_140889870(const void* expr);

    template <class T>
    void Push(const T& value);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

template <class T>
inline void CombatBehaviorStack::Push(const T& value) {
    uint32_t newSize = size + sizeof(T);
    FUN_14086c050(newSize);
    char* dest = data + size;
    size = newSize;
    *reinterpret_cast<T*>(dest) = value;
}

struct CombatBehaviorNodeFrame {
    CombatBehaviorTreeNode* node;
    uint32_t stackOffset;
};

class CombatBehaviorThread {
public:
    void FUN_1410c7c40(uint32_t childIndex);

    CombatBehaviorStack stack;
    uint32_t frameCapacity;
    uint32_t unk14;
    CombatBehaviorNodeFrame inlineFrames[16];
    BSTArrayBase frameCount;
    uint32_t unk11C;
    uint32_t stackFrameOffset;
    uint32_t unk124;
    CombatBehaviorStack::ObjectPtr currentContext;
    CombatBehaviorTreeNode* currentNode;
    CombatBehaviorTreeNode* previousNode;
    uint32_t mode;
    uint32_t status;
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void* GetName();
    virtual void Enter(CombatBehaviorThread* thread);

    uint64_t name;
    CombatBehaviorTreeNode* parent;
    CombatBehaviorTreeNode** children;
    uint32_t childCount;
    uint32_t unk24;
};

class CombatBehaviorTreeCreateContextNodeBase : public CombatBehaviorTreeNode {
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase {
};

template <class Context, class Expr>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeCreateContextNode<Context> {
public:
    virtual void Enter(CombatBehaviorThread* thread);

    Expr expr;
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<
    CombatBehaviorEquipContext,
    const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> >
    GrenadeItemExpr;

// Allocates the grenade context on the thread's stack, pushes the previous context, and descends into child 0.
// src: RTTI (CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, ...>, vtable slot 2)
template <>
void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGrenade, GrenadeItemExpr>::Enter(
    CombatBehaviorThread* thread) {
    thread->stack.FUN_140889870(&expr);
    thread->stack.Push(thread->currentContext);

    CombatBehaviorStack::ObjectPtr ref;
    ref.stack = &thread->stack;
    ref.offset = thread->frameCount.size - 1;
    thread->currentContext = ref;

    if (thread->mode != 1) {
        thread->FUN_1410c7c40(0);
    }
}
}   // namespace f4m_14088c7a0

// @f4 0x14088c830
namespace f4m_14088c830 {
struct SourceInfo_14088c830
{
    uint8_t unk00[0x18];          
    uint32_t size;                
};

struct Item_14088c830
{
    uint8_t unk00;                
    uint8_t unk01;                
    uint8_t unk02[6];             
    uint64_t unk08;               
    uint8_t unk10;                
    uint8_t unk11[0xf];           
    uint32_t unk20;               
    uint32_t unk24;               
    uint32_t unk28;               
};

struct Pair_14088c830
{
    uint64_t first;               
    uint64_t second;              
};

struct __declspec(align(16)) IndexSlot_14088c830
{
    uint64_t padding;             
    uint64_t value;               
};

struct Context_14088c830
{
    uint8_t* buffer;              
    uint32_t unk08;               
    uint32_t offset;              
    uint8_t unk10[0x108];         
    uint32_t count;               
    uint8_t unk11c[0xc];          
    uint64_t field128;            
    uint64_t field130;            
    uint8_t unk138[0x10];         
    uint32_t field148;            
};

extern "C" {
SourceInfo_14088c830* FUN_14088d920(const void* source);
void FUN_14086c050(Context_14088c830* context, uint32_t size);
void FUN_14088b260(Item_14088c830* item);
void FUN_14088ade0(uint8_t* data);
void FUN_1402f7b50(void* data, int first, int second);
void FUN_1410c7c40(Context_14088c830* context, int mode);
}

void FUN_14088c830(const void* source, Context_14088c830* context)
{
    SourceInfo_14088c830* info = FUN_14088d920(source);
    uint32_t aligned = (info->size + 3) & ~3u;
    uint32_t padded = (aligned + 0x30) & ~3u;
    uint32_t newOffset = padded + context->offset;
    FUN_14086c050(context, newOffset);
    uint32_t oldOffset = context->offset;
    context->offset = newOffset;
    Item_14088c830* item = reinterpret_cast<Item_14088c830*>(context->buffer + oldOffset);
    if (item != 0)
    {
        FUN_14088b260(item);
        FUN_14088ade0(&item->unk01);
        item->unk08 = 0;
        FUN_1402f7b50(&item->unk10, 0, 0);
        item->unk20 = 0xffffffffu;
        item->unk28 = 0xff7fffffu;
    }
    uint32_t newOffset2 = context->offset + 0x10;
    FUN_14086c050(context, newOffset2);
    uint32_t oldOffset2 = (&context->offset)[0];
    context->offset = newOffset2;
    Pair_14088c830* dest = reinterpret_cast<Pair_14088c830*>(context->buffer + oldOffset2);
    dest->first = context->field128;
    dest->second = context->field130;
    IndexSlot_14088c830 slot;
    *reinterpret_cast<uint32_t*>(&slot.value) = context->count - 1;
    (&context->field128)[0] = reinterpret_cast<uint64_t>(context);
    context->field130 = slot.value;
    if (context->field148 != 1)
        FUN_1410c7c40(context, 0);
}
}   // namespace f4m_14088c830

// @f4 0x14088c910
namespace f4m_14088c910 {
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
class CombatBehaviorGrenadeFlushTarget {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorGrenadeFlushTarget::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_140887fb0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorGrenadeFlushTarget::Context>();
    thread->GetObject<CombatBehaviorGrenadeFlushTarget>()->FUN_140887fb0();
}
}   // namespace f4m_14088c910

// @f4 0x14088c950
namespace f4m_14088c950 {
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
class CombatBehaviorGrenadeThrow {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorGrenadeThrow::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_140887ca0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorGrenadeThrow::Context>();
    thread->GetObject<CombatBehaviorGrenadeThrow>()->FUN_140887ca0();
}
}   // namespace f4m_14088c950

// @f4 0x14088c990
namespace f4m_14088c990 {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct GrowStack4 {
    uint8_t* data;        // 00
    uint32_t capacity;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void FUN_14086c050(GrowStack4* stack, uint32_t size);   // makes room for the new size
void FUN_1408881d0(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs FUN_1408881d0 on the current
// frame.
void FUN_14088c990(void* owner, GrowStack4* stack)
{
    uint32_t size = stack->size + 4;
    FUN_14086c050(stack, size);
    stack->size = size;
    FUN_1408881d0(stack->data + stack->frame);
}
}   // namespace f4m_14088c990

// @f4 0x14088c9d0
namespace f4m_14088c9d0 {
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

// The context CombatBehaviorContextGrenade behaviors run in.  src: RTTI
class CombatBehaviorContextGrenade {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextGrenade* context = object.Get<CombatBehaviorContextGrenade>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_14088c9d0

// @f4 0x14088ca50
namespace f4m_14088ca50 {
struct SerializedBuffer;
struct ObjectData;
struct LoadParameters;

struct DataReference
{
    SerializedBuffer* buffer;
    uint32_t offset;

    void FUN_14088ca50(LoadParameters* parameters);
};

struct ScopedBufferContext
{
    SerializedBuffer* previous;
};

void FUN_1409b3c40(ScopedBufferContext* context, SerializedBuffer* buffer);
void FUN_1409b3c70(ScopedBufferContext* context);
ObjectData* FUN_1409b3c20(DataReference* reference);
void FUN_140887850(ObjectData* object, LoadParameters* parameters);

void DataReference::FUN_14088ca50(LoadParameters* parameters)
{
    ScopedBufferContext context;
    FUN_1409b3c40(&context, buffer);
    FUN_140887850(FUN_1409b3c20(this), parameters);
    FUN_1409b3c70(&context);
}
}   // namespace f4m_14088ca50

// @f4 0x14088cab0
namespace f4m_14088cab0 {
class CombatBehaviorContextBase;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorContextGrenade
{
public:
    ~CombatBehaviorContextGrenade();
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
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x30;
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

// src: PC_PDB_2019 0x14088cab0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGrenade>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextGrenade>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace f4m_14088cab0

// @f4 0x14088cb30
namespace f4m_14088cb30 {
class CombatBehaviorGrenadeFlushTarget;
class CombatInventoryItem;
extern void FUN_140ff2e70(CombatInventoryItem*);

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

class CombatBehaviorGrenadeFlushTarget {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cb30
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeFlushTarget>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = DAT_146a8c8f0->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->item)
        FUN_140ff2e70(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeFlushTarget);
}
}   // namespace f4m_14088cb30

// @f4 0x14088cba0
namespace f4m_14088cba0 {
class CombatBehaviorGrenadeThrow;
class CombatInventoryItem;
extern void FUN_140ff2e70(CombatInventoryItem*);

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

class CombatBehaviorGrenadeThrow {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cba0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrow>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = DAT_146a8c8f0->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->item)
        FUN_140ff2e70(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeThrow);
}
}   // namespace f4m_14088cba0

// @f4 0x14088cc10
namespace f4m_14088cc10 {
class CombatBehaviorGrenadeThrowAtGroup;
class CombatInventoryItem;
extern void FUN_140ff2e70(CombatInventoryItem*);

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

class CombatBehaviorGrenadeThrowAtGroup {
    unsigned state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14088cc10
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = DAT_146a8c8f0->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    struct GrenadeContext {
        void* owner;
        CombatInventoryItem* item;
    };
    GrenadeContext* context = reinterpret_cast<GrenadeContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->item)
        FUN_140ff2e70(context->item);
    apThread->stack.uiSize -= sizeof(CombatBehaviorGrenadeThrowAtGroup);
}
}   // namespace f4m_14088cc10

// @f4 0x14088cc80
namespace f4m_14088cc80 {
struct ScrapStackEntry_14088cc80
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_14088cc80
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_14088cc80* heap;
        ScrapStackEntry_14088cc80 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_14088cc80* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_14088cc80& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_14088cc80
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_14088cc80 entries; // 010
};

__declspec(thread) extern ScrapStack_14088cc80* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_14088cc80* stack, bool flag);
void FUN_1410c7be0(ScrapStack_14088cc80* stack);
void FUN_1410c7e40(ScrapStack_14088cc80* stack);

void FUN_14088cc80(void* address)
{
    ScrapStack_14088cc80* stack = DAT_146a8c8f0;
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
}   // namespace f4m_14088cc80

// @f4 0x14088ccf0
namespace f4m_14088ccf0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_14088ccf0(EntryArray* array, void* key)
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
}   // namespace f4m_14088ccf0

// @f4 0x14088cd80
namespace f4m_14088cd80 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14088cd80(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14088cd80(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14088cd80

// @f4 0x14088cde0
namespace f4m_14088cde0 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the CRC32 of an eight-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU64V32 {
    uint64_t key;            // 00
    uint32_t value;          // 08
    uint32_t pad0C;          // 0C
    ScatterEntryU64V32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with eight-byte keys and four-byte values).
struct ScatterTableU64V32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU64V32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU64V32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool FUN_14088cde0(ScatterTableU64V32* table, const uint64_t* key, uint32_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    ScatterEntryU64V32* found = 0;
    if (table->entries) {
        ScatterEntryU64V32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace f4m_14088cde0

// @f4 0x14088cef0
namespace f4m_14088cef0 {
extern int DAT_145a5ca58;
extern unsigned char DAT_145a5ca50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5370();

void* FUN_14088cef0()
{
    if ((DAT_145a5ca58 & 1) == 0)
    {
        DAT_145a5ca58 = DAT_145a5ca58 | 1;
        FUN_141b41d40(DAT_145a5ca50, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc5370);
    }
    return DAT_145a5ca50;
}
}   // namespace f4m_14088cef0

// @f4 0x14088cf50
namespace f4m_14088cf50 {
extern int DAT_145a5ca68;
extern unsigned char DAT_145a5ca60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5380();

void* FUN_14088cf50()
{
    if ((DAT_145a5ca68 & 1) == 0)
    {
        DAT_145a5ca68 = DAT_145a5ca68 | 1;
        FUN_141b41d40(DAT_145a5ca60, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc5380);
    }
    return DAT_145a5ca60;
}
}   // namespace f4m_14088cf50

// @f4 0x14088cfb0
namespace f4m_14088cfb0 {
extern int DAT_145a5ca38;
extern unsigned char DAT_145a5ca30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5390();

void* FUN_14088cfb0()
{
    if ((DAT_145a5ca38 & 1) == 0)
    {
        DAT_145a5ca38 = DAT_145a5ca38 | 1;
        FUN_141b41d40(DAT_145a5ca30, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5390);
    }
    return DAT_145a5ca30;
}
}   // namespace f4m_14088cfb0
