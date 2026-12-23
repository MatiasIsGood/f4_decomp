// src/f4staging/f4blk_141190000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x141194000
namespace f4m_141194000 {
// Does nothing (an empty override or callback).
void FUN_141194000()
{
}
}   // namespace f4m_141194000

// @f4 0x141194010
namespace f4m_141194010 {
// Does nothing (an empty override or callback).
void FUN_141194010()
{
}
}   // namespace f4m_141194010

// @f4 0x141194020
namespace f4m_141194020 {
extern "C" __declspec(thread) void* DAT_146a8c8f0;

extern float DAT_14371eef0;
extern float DAT_145ac7a08;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Tgt141194020 {
    char pad[0x14c];        // Q4 debt
    int f14c;               // +0x14c
};

class Cls141194020 {
public:
    void* u00;              // +0x00
    float f08;              // +0x08
    float f0c;              // +0x0c

    void FUN_141194020();
};

extern void FUN_14118c030(Cls141194020*);

void Cls141194020::FUN_141194020()
{
    FUN_14118c030(this);
    Tgt141194020* v = (Tgt141194020*)DAT_146a8c8f0;
    if (v->f14c == 1) {
        float b = DAT_14371eef0;
        float a = DAT_145ac7a08;
        f08 = a;
        f0c = b;
    }
}
}   // namespace f4m_141194020

// @f4 0x141194080
namespace f4m_141194080 {
extern "C" __declspec(thread) void* DAT_146a8c8f0;

extern float DAT_14371eef0;
extern float DAT_145ac7a08;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Tgt141194080 {
    char pad[0x14c];        // Q4 debt
    int f14c;               // +0x14c
};

class Cls141194080 {
public:
    void* u00;              // +0x00
    float f08;              // +0x08
    float f0c;              // +0x0c

    void FUN_141194080();
};

extern void FUN_14116cd80(Cls141194080*);

void Cls141194080::FUN_141194080()
{
    FUN_14116cd80(this);
    Tgt141194080* v = (Tgt141194080*)DAT_146a8c8f0;
    if (v->f14c == 1) {
        float b = DAT_14371eef0;
        float a = DAT_145ac7a08;
        f08 = a;
        f0c = b;
    }
}
}   // namespace f4m_141194080

// @f4 0x1411940e0
namespace f4m_1411940e0 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_1411940e0(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&DAT_146a8c8f0);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    FUN_1410c7c40(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  FUN_1410c7be0(a2);
  return;
}
}   // namespace f4m_1411940e0

// @f4 0x141194260
namespace f4m_141194260 {
typedef float (*Callback)(__int64);
extern float DAT_14371eef0;
extern float DAT_145ac7a08;
extern __declspec(thread) __int64 DAT_146a8c8f0;
void FUN_14086c050(__int64, int);
void FUN_1410c5060(__int64, float);
__int64 FUN_1410c97a0(__int64);
void FUN_14116cd80(__int64);

void FUN_141194260(__int64 obj, __int64 obj2)
{
    float f;
    unsigned int value = (unsigned int)*(int*)((char*)obj2 + 0xc) + 16;
    FUN_14086c050(obj2, value);
    unsigned int value2 = *(int*)((char*)obj2 + 0xc);
    *(int*)((char*)obj2 + 0xc) = value;
    __int64 ptr = value2 + *(__int64*)obj2;
    if (ptr != 0) {
        FUN_1410c5060(ptr, ((Callback)*(__int64*)((char*)obj + 0x28))(FUN_1410c97a0(obj + 48)));
        *(int*)((char*)ptr + 8) = -8388609;
        *(int*)((char*)ptr + 0xc) = -8388609;
    }
    __int64 ptr2 = (unsigned int)*(int*)((char*)obj2 + 0x120) + *(__int64*)obj2;
    FUN_14116cd80(ptr2);
    if (*(int*)((char*)DAT_146a8c8f0 + 0x14c) == 1) {
        f = DAT_14371eef0;
        *(float*)((char*)ptr2 + 8) = DAT_145ac7a08;
        *(float*)((char*)ptr2 + 0xc) = f;
    }
}
}   // namespace f4m_141194260

// @f4 0x141194320
namespace f4m_141194320 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned int u30;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_1410c6a10(unsigned __int64, void*, unsigned int);
void FUN_1410c6a60(unsigned __int64);

void FUN_141194320(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x10;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	FUN_1410c6a10(v2, &apThis->k28, apThis->u30);
	}
	FUN_1410c6a60((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_141194320

// @f4 0x141194380
namespace f4m_141194380 {
// Pushes a fresh limits record (all four values at the lowest float) on the buffer, prepares the buffer's current
// frame (+0x120 offset; FUN_14118c030) and, when the thread's context (thread-local at +0x8f0) is in mode 1 (+0x14c),
// gives the frame the default values DAT_145ac7a08 and DAT_14371eef0. The owning object (`this`) isn't used. Real
// names unknown.

extern const float DAT_145ac7a08;
extern const float DAT_14371eef0;

struct Context141194380
{
    char unk000[0x14c];
    uint32_t mode;   // 14c
};

extern __declspec(thread) Context141194380* DAT_146a8c8f0;   // the thread's current context

struct Limits141194380
{
    Limits141194380()
    {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
    }

    float values[4];
};

struct Frame141194380
{
    void FUN_14118c030();

    char unk00[0x08];
    float first;    // 08
    float second;   // 0c
};

struct ByteBuffer141194380
{
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    template <class T>
    void PushNew()
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        new (data + offset) T();
    }

    Frame141194380* GetFrame() { return (Frame141194380*)(data + frameOffset); }

    char* data;             // 000
    uint32_t unk08;         // 008
    uint32_t size;          // 00c
    char unk010[0x120 - 0x10];
    uint32_t frameOffset;   // 120
};

struct Node141194380
{
    void Enter(ByteBuffer141194380* buffer);
};

void Node141194380::Enter(ByteBuffer141194380* buffer)
{
    buffer->PushNew<Limits141194380>();
    Frame141194380* frame = buffer->GetFrame();
    frame->FUN_14118c030();
    if (DAT_146a8c8f0->mode == 1) {
        float second = DAT_14371eef0;
        frame->first = DAT_145ac7a08;
        frame->second = second;
    }
}
}   // namespace f4m_141194380

// @f4 0x141194420
namespace f4m_141194420 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14118db80(void* ptr);

struct Cls_141194420 {
    void* unk00;
    uint8_t unk08[0x4];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_141194420(Cls_141194420* self, Cls_141194420* other)
{
    uint32_t ebx = other->unk0c + 0x10;
    FUN_14086c050(other, ebx);
    uint32_t ecx = other->unk0c;
    other->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(other->unk00) + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(rcx) = 0;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffff;
    }
    uint32_t ecx2 = other->unk120;
    void* ptr = static_cast<uint8_t*>(other->unk00) + ecx2;
    FUN_14118db80(ptr);
}
}   // namespace f4m_141194420

// @f4 0x141194480
namespace f4m_141194480 {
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
class CombatBehaviorAdjustRange {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorAdjustRange::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_14118e490();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorAdjustRange::Context>();
    thread->GetObject<CombatBehaviorAdjustRange>()->FUN_14118e490();
}
}   // namespace f4m_141194480

// @f4 0x1411944d0
namespace f4m_1411944d0 {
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
class CombatBehaviorMaintainOptimalRange {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
        }

        uint64_t value00;
        float value08;
        float value0C;
        uint8_t pad10[0x10];
    };

    // CombatBehaviorMaintainOptimalRange::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_14118c6a0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorMaintainOptimalRange::Context>();
    thread->GetObject<CombatBehaviorMaintainOptimalRange>()->FUN_14118c6a0();
}
}   // namespace f4m_1411944d0

// @f4 0x141194530
namespace f4m_141194530 {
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
class CombatBehaviorStrafe {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorStrafe::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_14118b5a0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorStrafe::Context>();
    thread->GetObject<CombatBehaviorStrafe>()->FUN_14118b5a0();
}
}   // namespace f4m_141194530

// @f4 0x141194580
namespace f4m_141194580 {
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

// The context CombatBehaviorContextRangedMovement behaviors run in.  src: RTTI
class CombatBehaviorContextRangedMovement {
public:
    // CombatBehaviorContextRangedMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14118b1d0();
    void Enter() { FUN_14118b1d0(); }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextRangedMovement* context = object.Get<CombatBehaviorContextRangedMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_141194580

// @f4 0x141194650
namespace f4m_141194650 {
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

struct SingletonArray_141195790
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_141195790* GetSingletonArray_141195790();

class CombatBehaviorContextRangedMovement
{
public:
    ~CombatBehaviorContextRangedMovement();

    static uint32_t GetStackSize() { return ((GetSingletonArray_141195790()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorContextRangedMovement); }

    void Exit()
    {
        DAT_146a8c8f0->pController->pCombatController->FUN_14089ed60();
    }

    uint8_t pad00[0x8];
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

// src: PC_PDB_2019 0x141194650
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>;
}   // namespace f4m_141194650

// @f4 0x141194700
namespace f4m_141194700 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_14118c350(uint64_t value);

void FUN_141194700(uint64_t context, Object* object)
{
    FUN_14118c350(object->unknown120 + object->unknown000);
    object->unknown00c -= 0x10;
}
}   // namespace f4m_141194700

// @f4 0x141194730
namespace f4m_141194730 {
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<
// CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>, the composite
// that waits at an idle position and then checks a ranged target. The slot has
// no name in the symbol table, so it keeps its address-based name here.
// src: RTTI
class CombatBehaviorTreeNodeObjectBase_CombatBehaviorComposite_MovementIdle_CheckRangedTarget
{
public:
    // The behavior object this slot decrements: its vtable pointer, a 32-bit
    // word at 0x8 and the 32-bit word at 0xC that this slot reduces.
    struct BehaviorObject
    {
        int field_08;
        int field_0C;
        virtual int virtual_0();
    };

    void FUN_141194730(BehaviorObject *object);
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorComposite_MovementIdle_CheckRangedTarget::FUN_141194730(BehaviorObject *object)
{
    object->field_0C -= 0x10;
}
}   // namespace f4m_141194730

// @f4 0x141194740
namespace f4m_141194740 {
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
void FUN_141194740(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_141194740

// @f4 0x141194780
namespace f4m_141194780 {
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
class CombatBehaviorAdjustRange {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorAdjustRange::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_14118ed30();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorAdjustRange>()->FUN_14118ed30();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorAdjustRange::Context) + 3) & ~3u;
    CombatBehaviorAdjustRange::Context* context = reinterpret_cast<CombatBehaviorAdjustRange::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_141194780

// @f4 0x1411947c0
namespace f4m_1411947c0 {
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
class CombatBehaviorChangeResourcePriority {
public:
    // The data it keeps on the behavior stack (16 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        uint8_t pad08[0x8];
    };

    // CombatBehaviorChangeResourcePriority::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_1410c6ae0();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorChangeResourcePriority>()->FUN_1410c6ae0();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorChangeResourcePriority::Context) + 3) & ~3u;
    CombatBehaviorChangeResourcePriority::Context* context = reinterpret_cast<CombatBehaviorChangeResourcePriority::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_1411947c0

// @f4 0x141194800
namespace f4m_141194800 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x20-byte entry, which releases the object it holds, then pops it.
void FUN_141194800(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x20))->~ObjectStackEntry();
    stack->top -= 0x20;
}
}   // namespace f4m_141194800

// @f4 0x141194840
namespace f4m_141194840 {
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
class CombatBehaviorStrafe {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorStrafe::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_14118be70();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorStrafe>()->FUN_14118be70();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorStrafe::Context) + 3) & ~3u;
    CombatBehaviorStrafe::Context* context = reinterpret_cast<CombatBehaviorStrafe::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_141194840

// @f4 0x141194880
namespace f4m_141194880 {
struct ScrapStackEntry_141194880
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_141194880
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_141194880* heap;
        ScrapStackEntry_141194880 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_141194880* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_141194880& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_141194880
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_141194880 entries; // 010
};

__declspec(thread) extern ScrapStack_141194880* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_141194880* stack, bool flag);
void FUN_1410c7be0(ScrapStack_141194880* stack);
void FUN_1410c7e40(ScrapStack_141194880* stack);

void FUN_141194880(void* address)
{
    ScrapStack_141194880* stack = DAT_146a8c8f0;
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
}   // namespace f4m_141194880

// @f4 0x1411948f0
namespace f4m_1411948f0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_1411948f0(EntryArray* array, void* key)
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
}   // namespace f4m_1411948f0

// @f4 0x1411949b0
namespace f4m_1411949b0 {
extern int DAT_145ad9f38;
extern unsigned char DAT_145ad9f30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0a0();

void* FUN_1411949b0()
{
    if ((DAT_145ad9f38 & 1) == 0)
    {
        DAT_145ad9f38 = DAT_145ad9f38 | 1;
        FUN_141b41d40(DAT_145ad9f30, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed0a0);
    }
    return DAT_145ad9f30;
}
}   // namespace f4m_1411949b0

// @f4 0x141194a10
namespace f4m_141194a10 {
extern int DAT_145ad9f18;
extern unsigned char DAT_145ad9f10[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0b0();

void* FUN_141194a10()
{
    if ((DAT_145ad9f18 & 1) == 0)
    {
        DAT_145ad9f18 = DAT_145ad9f18 | 1;
        FUN_141b41d40(DAT_145ad9f10, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0b0);
    }
    return DAT_145ad9f10;
}
}   // namespace f4m_141194a10

// @f4 0x141194a70
namespace f4m_141194a70 {
extern int DAT_145ad9f28;
extern unsigned char DAT_145ad9f20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0c0();

void* FUN_141194a70()
{
    if ((DAT_145ad9f28 & 1) == 0)
    {
        DAT_145ad9f28 = DAT_145ad9f28 | 1;
        FUN_141b41d40(DAT_145ad9f20, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0c0);
    }
    return DAT_145ad9f20;
}
}   // namespace f4m_141194a70

// @f4 0x141194ad0
namespace f4m_141194ad0 {
extern int DAT_145ad9ed8;
extern unsigned char DAT_145ad9ed0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0d0();

void* FUN_141194ad0()
{
    if ((DAT_145ad9ed8 & 1) == 0)
    {
        DAT_145ad9ed8 = DAT_145ad9ed8 | 1;
        FUN_141b41d40(DAT_145ad9ed0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0d0);
    }
    return DAT_145ad9ed0;
}
}   // namespace f4m_141194ad0

// @f4 0x141194b30
namespace f4m_141194b30 {
extern int DAT_145ad9ef8;
extern unsigned char DAT_145ad9ef0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0e0();

void* FUN_141194b30()
{
    if ((DAT_145ad9ef8 & 1) == 0)
    {
        DAT_145ad9ef8 = DAT_145ad9ef8 | 1;
        FUN_141b41d40(DAT_145ad9ef0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0e0);
    }
    return DAT_145ad9ef0;
}
}   // namespace f4m_141194b30

// @f4 0x141194b90
namespace f4m_141194b90 {
extern int DAT_145ad9f08;
extern unsigned char DAT_145ad9f00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0f0();

void* FUN_141194b90()
{
    if ((DAT_145ad9f08 & 1) == 0)
    {
        DAT_145ad9f08 = DAT_145ad9f08 | 1;
        FUN_141b41d40(DAT_145ad9f00, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0f0);
    }
    return DAT_145ad9f00;
}
}   // namespace f4m_141194b90

// @f4 0x141194bf0
namespace f4m_141194bf0 {
extern int DAT_145ad9ec8;
extern unsigned char DAT_145ad9ec0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed100();

void* FUN_141194bf0()
{
    if ((DAT_145ad9ec8 & 1) == 0)
    {
        DAT_145ad9ec8 = DAT_145ad9ec8 | 1;
        FUN_141b41d40(DAT_145ad9ec0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed100);
    }
    return DAT_145ad9ec0;
}
}   // namespace f4m_141194bf0

// @f4 0x141194c50
namespace f4m_141194c50 {
extern int DAT_145ad9ee8;
extern unsigned char DAT_145ad9ee0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed110();

void* FUN_141194c50()
{
    if ((DAT_145ad9ee8 & 1) == 0)
    {
        DAT_145ad9ee8 = DAT_145ad9ee8 | 1;
        FUN_141b41d40(DAT_145ad9ee0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed110);
    }
    return DAT_145ad9ee0;
}
}   // namespace f4m_141194c50

// @f4 0x141194d00
namespace f4m_141194d00 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* DAT_146a8c8f0;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = DAT_146a8c8f0;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_141194d00

// @f4 0x141194d50
namespace f4m_141194d50 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_141195790();

int FUN_141194d50()
{
    Object* obj = FUN_141195790();
    return obj->field;
}
}   // namespace f4m_141194d50

// @f4 0x141194d70
namespace f4m_141194d70 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_141195790();

extern "C" uint32_t FUN_141194d70()
{
    UnkStruct_1410d8d10* ptr = FUN_141195790();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_141194d70

// @f4 0x141194d90
namespace f4m_141194d90 {
extern int DAT_145ad9f38;
extern unsigned char DAT_145ad9f30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0a0();

void* FUN_141194d90()
{
    if ((DAT_145ad9f38 & 1) == 0)
    {
        DAT_145ad9f38 = DAT_145ad9f38 | 1;
        FUN_141b41d40(DAT_145ad9f30, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bed0a0);
    }
    return DAT_145ad9f30;
}
}   // namespace f4m_141194d90

// @f4 0x141194df0
namespace f4m_141194df0 {
extern int DAT_145ad9f18;
extern unsigned char DAT_145ad9f10[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0b0();

void* FUN_141194df0()
{
    if ((DAT_145ad9f18 & 1) == 0)
    {
        DAT_145ad9f18 = DAT_145ad9f18 | 1;
        FUN_141b41d40(DAT_145ad9f10, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0b0);
    }
    return DAT_145ad9f10;
}
}   // namespace f4m_141194df0

// @f4 0x141194e50
namespace f4m_141194e50 {
extern int DAT_145ad9f28;
extern unsigned char DAT_145ad9f20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0c0();

void* FUN_141194e50()
{
    if ((DAT_145ad9f28 & 1) == 0)
    {
        DAT_145ad9f28 = DAT_145ad9f28 | 1;
        FUN_141b41d40(DAT_145ad9f20, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0c0);
    }
    return DAT_145ad9f20;
}
}   // namespace f4m_141194e50

// @f4 0x141194eb0
namespace f4m_141194eb0 {
extern int DAT_145ad9ed8;
extern unsigned char DAT_145ad9ed0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0d0();

void* FUN_141194eb0()
{
    if ((DAT_145ad9ed8 & 1) == 0)
    {
        DAT_145ad9ed8 = DAT_145ad9ed8 | 1;
        FUN_141b41d40(DAT_145ad9ed0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0d0);
    }
    return DAT_145ad9ed0;
}
}   // namespace f4m_141194eb0

// @f4 0x141194f10
namespace f4m_141194f10 {
extern int DAT_145ad9ef8;
extern unsigned char DAT_145ad9ef0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0e0();

void* FUN_141194f10()
{
    if ((DAT_145ad9ef8 & 1) == 0)
    {
        DAT_145ad9ef8 = DAT_145ad9ef8 | 1;
        FUN_141b41d40(DAT_145ad9ef0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0e0);
    }
    return DAT_145ad9ef0;
}
}   // namespace f4m_141194f10

// @f4 0x141194f70
namespace f4m_141194f70 {
extern int DAT_145ad9f08;
extern unsigned char DAT_145ad9f00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed0f0();

void* FUN_141194f70()
{
    if ((DAT_145ad9f08 & 1) == 0)
    {
        DAT_145ad9f08 = DAT_145ad9f08 | 1;
        FUN_141b41d40(DAT_145ad9f00, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed0f0);
    }
    return DAT_145ad9f00;
}
}   // namespace f4m_141194f70

// @f4 0x141194fd0
namespace f4m_141194fd0 {
extern int DAT_145ad9ec8;
extern unsigned char DAT_145ad9ec0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed100();

void* FUN_141194fd0()
{
    if ((DAT_145ad9ec8 & 1) == 0)
    {
        DAT_145ad9ec8 = DAT_145ad9ec8 | 1;
        FUN_141b41d40(DAT_145ad9ec0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed100);
    }
    return DAT_145ad9ec0;
}
}   // namespace f4m_141194fd0
