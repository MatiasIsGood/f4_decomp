// src/f4staging/f4blk_1410e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1410ec550
namespace f4m_1410ec550 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned (a reference-counted job object, deleting destructor in slot 0)
struct Job_1410ec550
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

Job_1410ec550* FUN_1410e8690(void* memory, void* settings, void* target); // constructs the job in place

// src: reasoned
struct Owner_1410ec550
{
    Job_1410ec550* FUN_1410ec550();

    Job_1410ec550* job;          // 0x00
    uint8_t        settings[0x10]; // 0x08
    uint8_t        target[0x10];   // 0x18
};

// Creates a new job from the owner's settings, makes it the current job and returns it.
Job_1410ec550* Owner_1410ec550::FUN_1410ec550()
{
    void* memory = FUN_141b0efd0(&MemoryManager::GetSingleton(), 0x190, 0, false);
    Job_1410ec550* created = memory ? FUN_1410e8690(memory, settings, target) : NULL;
    Job_1410ec550* old = job;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        job = created;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    return job;
}
}   // namespace f4m_1410ec550

// @f4 0x1410ec5e0
namespace f4m_1410ec5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1410ec550(void*);

void FUN_1410ec5e0(Object* apArg1)
{
    FUN_1410ec550(&apArg1->md0);
}
}   // namespace f4m_1410ec5e0

// @f4 0x1410ec5f0
namespace f4m_1410ec5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1410ec550(void*);

void FUN_1410ec5f0(Object* apArg1)
{
    FUN_1410ec550(&apArg1->m98);
}
}   // namespace f4m_1410ec5f0

// @f4 0x1410ec600
namespace f4m_1410ec600 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1410ec550(void*);

void FUN_1410ec600(Object* apArg1)
{
    FUN_1410ec550(&apArg1->m78);
}
}   // namespace f4m_1410ec600

// @f4 0x1410ec610
namespace f4m_1410ec610 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1410ec550(void*);

void FUN_1410ec610(Object* apArg1)
{
    FUN_1410ec550(&apArg1->m40);
}
}   // namespace f4m_1410ec610

// @f4 0x1410ec620
namespace f4m_1410ec620 {
// Does nothing (an empty override or callback).
void FUN_1410ec620()
{
}
}   // namespace f4m_1410ec620

// @f4 0x1410ec630
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ec630 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410ec630(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ec630
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec650
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ec650 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410ec650(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ec650
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec670
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ec670 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410ec670(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ec670
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec690
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410ec690 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1410ec690(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410ec690
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ec6b0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1410ec6b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1410ec6b0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1410ec6b0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1410ec6d0
namespace f4m_1410ec6d0 {
// Does nothing (an empty override or callback).
void FUN_1410ec6d0()
{
}
}   // namespace f4m_1410ec6d0

// @f4 0x1410ec6e0
namespace f4m_1410ec6e0 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_1410ec6e0(int64_t a1,int64_t a2)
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
}   // namespace f4m_1410ec6e0

// @f4 0x1410ec840
namespace f4m_1410ec840 {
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
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_1410c6860(unsigned __int64, void*);
void FUN_1410c68b0(unsigned __int64);

void FUN_1410ec840(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 8;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	FUN_1410c6860(v2, &apThis->k28);
	}
	FUN_1410c68b0((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace f4m_1410ec840

// @f4 0x1410ec8a0
namespace f4m_1410ec8a0 {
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

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float DAT_145ac7a08;

// Picks the next child.  src: modding community (Buffout 4 PDB)
class NextChildSelector {
};

// A selector that falls back to the next child at once.  src: RTTI (name); layout src: reasoned (0x10 bytes)
template <class Selector>
class CombatBehaviorImmediateFallbackSelector {
public:
    CombatBehaviorImmediateFallbackSelector() : child(-1), startTime(DAT_145ac7a08), count(0) {}

    // CombatBehaviorFallbackSelector<NextChildSelector>::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14086ed10();
    void Enter() { FUN_14086ed10(); }

    uint32_t unset;  // src: reasoned (not set by the constructor)
    uint32_t child;  // src: reasoned (-1: none)
    float startTime;  // src: reasoned (now)
    uint32_t count;  // src: reasoned (0)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorImmediateFallbackSelector<NextChildSelector>))) CombatBehaviorImmediateFallbackSelector<NextChildSelector>;
    thread->GetObject<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>()->Enter();
}
}   // namespace f4m_1410ec8a0

// @f4 0x1410ec900
namespace f4m_1410ec900 {
// Stand-in for the event waiter's sink member; its constructor is FUN_1410e7b80.
class EventSink_FUN_1410e7b80
{
public:
    EventSink_FUN_1410e7b80() throw();
};

// src: RTTI (CombatBehaviorTreeNodeObject<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>, virtual slot 2)
struct WaitForEvent_1410ec900
{
    WaitForEvent_1410ec900() throw() : state(3) {}

    char tag;                         // 0x00
    EventSink_FUN_1410e7b80 sink;     // 0x01
    uint32_t state;                   // 0x04
};

struct BehaviorStack_1410ec900
{
    char* data;                       // 0x000
    uint32_t pad08;
    uint32_t top;                     // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                   // 0x120
};

struct CombatContext_1410ec900
{
    char pad000[0x150];
    uint32_t flags;                   // 0x150
};

extern __declspec(thread) CombatContext_1410ec900* DAT_146a8c8f0;

void FUN_14086c050(BehaviorStack_1410ec900* stack, uint32_t size);

// Pushes a new wait-for-new-threat behavior, flags the current frame (4) and the thread's combat context (1).
void FUN_1410ec900(void* node, BehaviorStack_1410ec900* stack)
{
    uint32_t top = stack->top + sizeof(WaitForEvent_1410ec900);
    FUN_14086c050(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) WaitForEvent_1410ec900;
    *(uint32_t*)(stack->data + stack->frame + 4) |= 4;
    DAT_146a8c8f0->flags |= 1;
}
}   // namespace f4m_1410ec900

// @f4 0x1410ec980
namespace f4m_1410ec980 {
extern "C" void FUN_14086c050(uint64_t, uint32_t);
extern "C" void FUN_1410e2900(uint64_t);

struct Words_1410ec980
{
    uint32_t unk18;                   
    uint32_t unk1c;                   
    uint32_t unk20;                   
    uint32_t unk24;                   
    uint32_t unk28;                   
};

struct Quads_1410ec980
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
};

void FUN_1410ec980(uint64_t arg1, int64_t* arg2)
{
    uint32_t value1;
    int value3;

    value3 = *(int*)((int64_t)arg2 + 0xc) + 0x30;
    FUN_14086c050((uint64_t)(arg2), (uint32_t)(value3));
    value1 = *(uint32_t*)((int64_t)arg2 + 0xc);
    *(int*)((int64_t)arg2 + 0xc) = value3;
    uint64_t base = (uint64_t)value1 + *arg2;
    if (base != 0) {
        Quads_1410ec980* quads = (Quads_1410ec980*)base;
        Words_1410ec980* words = (Words_1410ec980*)(base + 0x18);
        words->unk18 = 0xff7fffff;
        words->unk1c = 0xff7fffff;
        quads->unk00 = 0;
        words->unk20 = 0xff7fffff;
        words->unk24 = 0xff7fffff;
        quads->unk08 = 0;
        words->unk28 = 0;
        quads->unk10 = 0;
    }
    FUN_1410e2900((uint64_t)((uint64_t)*(uint32_t *)(arg2 + 0x24) + *arg2));
    return;
}
}   // namespace f4m_1410ec980

// @f4 0x1410ec9f0
namespace f4m_1410ec9f0 {
void FUN_14086c050(void* object, int value);
void FUN_1410e3900(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_1410ec9f0(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0x18;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown010 = 0xff7fffff;
        element->unknown014 = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    FUN_1410e3900(object->base + object->unknown120);
}
}   // namespace f4m_1410ec9f0

// @f4 0x1410eca50
namespace f4m_1410eca50 {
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

// A behavior that dodges a threat.  src: RTTI (name); layout src: reasoned
class CombatBehaviorDodgeThreat {
public:
    CombatBehaviorDodgeThreat() : time1(-FLT_MAX), time2(-FLT_MAX), time3(-FLT_MAX), time4(-FLT_MAX) {}

    // CombatBehaviorDodgeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410e1810();
    void Enter() { FUN_1410e1810(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    float time1;
    float time2;
    float time3;
    float time4;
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
void CombatBehaviorTreeNodeObject<CombatBehaviorDodgeThreat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorDodgeThreat))) CombatBehaviorDodgeThreat;
    thread->GetObject<CombatBehaviorDodgeThreat>()->Enter();
}
}   // namespace f4m_1410eca50

// @f4 0x1410ecac0
namespace f4m_1410ecac0 {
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

// A behavior that evades a threat.  src: RTTI (name); layout src: reasoned (0x18 bytes, cleared)
class CombatBehaviorEvadeThreat {
public:
    CombatBehaviorEvadeThreat() : first(0), second(0), third(0) {}

    // CombatBehaviorEvadeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410e0b20();
    void Enter() { FUN_1410e0b20(); }

    void* first;  // src: reasoned (three values, cleared)
    void* second;
    void* third;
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
void CombatBehaviorTreeNodeObject<CombatBehaviorEvadeThreat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorEvadeThreat))) CombatBehaviorEvadeThreat;
    thread->GetObject<CombatBehaviorEvadeThreat>()->Enter();
}
}   // namespace f4m_1410ecac0

// @f4 0x1410ecb40
namespace f4m_1410ecb40 {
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

// The context CombatBehaviorContextAvoidThreat behaviors run in.  src: RTTI
class CombatBehaviorContextAvoidThreat {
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAvoidThreat>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextAvoidThreat* context = object.Get<CombatBehaviorContextAvoidThreat>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1410ecb40

// @f4 0x1410ecbc0
namespace f4m_1410ecbc0 {
struct BehaviorContext;

// Saves the thread's current behavior context and installs another one.
struct ContextScope
{
    BehaviorContext* saved;
};

ContextScope* FUN_1409b3c40(ContextScope* scope, BehaviorContext* context);
void FUN_1409b3c70(ContextScope* scope);
void FUN_1410c7de0(BehaviorContext* context);

extern __declspec(thread) BehaviorContext* DAT_146a8c8f0;

struct NodeState
{
    uint32_t unk00;
    uint32_t flags;

    bool IsPending() const { return (flags >> 2) & 1; }
};

struct NodeInstance
{
    BehaviorContext* context;   // 00
    int32_t offset;             // 08

    NodeState* FUN_1409b3c20();
    void FUN_1410ecbc0();
};

void NodeInstance::FUN_1410ecbc0()
{
    ContextScope scope;
    FUN_1409b3c40(&scope, context);
    NodeState* state = FUN_1409b3c20();
    if (state->IsPending())
    {
        state->flags &= ~4u;
        FUN_1410c7de0(DAT_146a8c8f0);
    }
    FUN_1409b3c70(&scope);
}
}   // namespace f4m_1410ecbc0

// @f4 0x1410ecc40
namespace f4m_1410ecc40 {
struct CombatBehaviorThread_1410ecc40
{
    char* pStack;
    uint32_t unk08;
    uint32_t uiStackSize;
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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t first128;
    uint64_t second130;
};

struct StackEntry_1410ecc40
{
    uint64_t first;
    uint64_t second;
};

struct SingletonArray_1410effb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned int uiCount;
};

extern "C" SingletonArray_1410effb0* FUN_1410effb0() throw();
extern "C" void FUN_1410e91a0(void*) throw();

// src: PC_PDB_2019 0x1410ecc40
void FUN_1410ecc40(void* apThis, CombatBehaviorThread_1410ecc40* apThread)
{
    uint32_t old = apThread->uiStackSize;
    const StackEntry_1410ecc40* pOld = (const StackEntry_1410ecc40*)(apThread->pStack + (old - 16));
    uint64_t first = pOld->first;
    uint64_t second = pOld->second;
    apThread->uiStackSize = old - 16;

    SingletonArray_1410effb0* pSingleton = FUN_1410effb0();
    uint32_t size = 8 + ((pSingleton->uiCount + 3) & 0xfffffffcu);
    FUN_1410e91a0(apThread->pStack + (apThread->uiStackSize - size));
    apThread->uiStackSize -= (size + 3) & 0xfffffffcu;
    uint64_t& rFirst = apThread->first128;
    uint64_t& rSecond = apThread->second130;
    rFirst = first;
    rSecond = second;
}
}   // namespace f4m_1410ecc40

// @f4 0x1410eccc0
namespace f4m_1410eccc0 {
// Evaluation stack of the combat behavior tree interpreter: a base pointer and a
// byte offset marking the current top of the stack.
struct CombatBehaviorTreeStack {
    void* base;        // 0x00
    unsigned int unk08; // 0x08
    int top;           // 0x0C
};

// Stand-in for the node object base of the immediate-fallback selector tree.
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void FUN_1410eccc0(CombatBehaviorTreeStack* stack);
};

// src: reasoned name - drops the top 16-byte frame from the evaluation stack.
void CombatBehaviorTreeNodeObjectBase::FUN_1410eccc0(CombatBehaviorTreeStack* stack)
{
    stack->top -= 16;
}
}   // namespace f4m_1410eccc0

// @f4 0x1410eccd0
namespace f4m_1410eccd0 {
// A list of 8-byte items: a pointer to the item storage, an unused word, and the byte count.
struct WaitForEventItemList {
    uint8_t* items;
    uint32_t field_8;
    uint32_t byteCount;
};

void* FUN_1410ea1c0(void* item, uint32_t flags);

// Removes the last 8-byte item from the list, passes it to FUN_1410ea1c0, and returns that call's result.
void* FUN_1410eccd0(void*, WaitForEventItemList* list) {
    uint32_t lastOffset = list->byteCount - 8;
    void* result = FUN_1410ea1c0(list->items + lastOffset, 0);
    list->byteCount -= 8;
    return result;
}
}   // namespace f4m_1410eccd0

// @f4 0x1410ecd00
namespace f4m_1410ecd00 {
// A node carrying a block-relative pointer: the base at +0, the byte offset at +0x120.  src: reasoned name
struct RelativePointerNode {
    char* base;             // 0x00
    uint8_t pad008[0x118];  // 0x08
    uint32_t offset;        // 0x120
};

extern "C" void FUN_1410e0900(void* data);
extern "C" void FUN_1410e68c0(void* node);

// Resolves the node's relative pointer, hands the result to the reader and then
// re-evaluates the node itself.  src: reasoned name
void FUN_1410ecd00(void* self, RelativePointerNode* node)
{
    FUN_1410e0900(node->base + node->offset);
    FUN_1410e68c0(node);
}
}   // namespace f4m_1410ecd00

// @f4 0x1410ecd30
namespace f4m_1410ecd30 {
class CombatBehaviorThread {
public:
    unsigned char* stack;
    unsigned capacity, size;
    unsigned char executionState[0x110];
    unsigned currentFrame;
};

class CombatBehaviorTreeNode {
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
public:
    virtual void Exit(CombatBehaviorThread* apThread) const = 0;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;
    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (!remaining)
            DeleteThis();
        return remaining;
    }
};

class CombatCoverReference {
public:
    virtual ~CombatCoverReference();
    long refCount;

};

template <class T>
class IntrusivePointer {
    T* ptr;
public:
    ~IntrusivePointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

template <>
IntrusivePointer<CombatCoverReference>::~IntrusivePointer() throw()
{
    CombatCoverReference* reference = ptr;
    if (reference && !_InterlockedDecrement(&reference->refCount))
        delete reference;
}

class CombatBehaviorAvoidThreatCover {
public:
    IntrusivePointer<NiRefObject> object;
    IntrusivePointer<CombatCoverReference> cover;
    unsigned __int64 state;
};

extern void FUN_1410e0900(CombatBehaviorAvoidThreatCover*);

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1410ecd30
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>::Exit(CombatBehaviorThread* apThread) const
{
    FUN_1410e0900(reinterpret_cast<CombatBehaviorAvoidThreatCover*>(apThread->stack + apThread->currentFrame));
    const unsigned frameSize = sizeof(CombatBehaviorAvoidThreatCover);
    CombatBehaviorAvoidThreatCover* frame = reinterpret_cast<CombatBehaviorAvoidThreatCover*>(
        apThread->stack + (apThread->size - frameSize));
    frame->~CombatBehaviorAvoidThreatCover();
    apThread->size -= frameSize;
}
}   // namespace f4m_1410ecd30

// @f4 0x1410ecda0
namespace f4m_1410ecda0 {
uint64_t FUN_1410e0900(uint64_t);
uint64_t FUN_1410e69e0(uint64_t);

uint64_t FUN_1410ecda0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_1410e0900((static_cast<uint64_t>(value1) + value2));
    return FUN_1410e69e0(arg2);
}
}   // namespace f4m_1410ecda0

// @f4 0x1410ecdd0
namespace f4m_1410ecdd0 {
// Points the buffer at the requested offset.  src: reasoned name
extern "C" void FUN_1410e0900(void* address);

// Finishes the operation on the buffer.  src: reasoned name
extern "C" void FUN_1410e6a60(void* buffer);

// The buffer: the block base at 0 and the current offset at 0x120.
// src: reasoned name
struct Buffer {
    uint8_t* base;      // 0x000
    uint8_t pad008[0x118];
    uint32_t offset;    // 0x120
};

// Moves the buffer to its stored offset and finishes it.
// src: reasoned name
void Buffer_Seek(void* unused, Buffer* buffer)
{
    FUN_1410e0900(buffer->base + buffer->offset);
    FUN_1410e6a60(buffer);
}
}   // namespace f4m_1410ecdd0

// @f4 0x1410ece00
namespace f4m_1410ece00 {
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
class CombatBehaviorResetResource {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorResetResource::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_1410c6930();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorResetResource>()->FUN_1410c6930();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorResetResource::Context) + 3) & ~3u;
    CombatBehaviorResetResource::Context* context = reinterpret_cast<CombatBehaviorResetResource::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_1410ece00

// @f4 0x1410ece40
namespace f4m_1410ece40 {
struct ScrapStackEntry_1410ece40
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410ece40
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410ece40* heap;
        ScrapStackEntry_1410ece40 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410ece40* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410ece40& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410ece40
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410ece40 entries; // 010
};

__declspec(thread) extern ScrapStack_1410ece40* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_1410ece40* stack, bool flag);
void FUN_1410c7be0(ScrapStack_1410ece40* stack);
void FUN_1410c7e40(ScrapStack_1410ece40* stack);

void FUN_1410ece40(void* address)
{
    ScrapStack_1410ece40* stack = DAT_146a8c8f0;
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
}   // namespace f4m_1410ece40

// @f4 0x1410eceb0
namespace f4m_1410eceb0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_1410eceb0(EntryArray* array, void* key)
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
}   // namespace f4m_1410eceb0

// @f4 0x1410ecf30
namespace f4m_1410ecf30 {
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

void FUN_1410ecf30(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_1410ecf30

// @f4 0x1410ecf60
namespace f4m_1410ecf60 {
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

void FUN_1410ecf60(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_1410ecf60

// @f4 0x1410ecf90
namespace f4m_1410ecf90 {
void FUN_1411edae0();

void FUN_1410ecf90(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_1410ecf90

// @f4 0x1410ecfa0
namespace f4m_1410ecfa0 {
struct ThreadState1410ecfa0 {
    char pad000[0x148];
    int32_t mode;  // 148
};

// The current thread's state object (thread-local).
extern __declspec(thread) ThreadState1410ecfa0* DAT_146a8c8f0;

// Whether the current thread's state is in mode 2.
bool FUN_1410ecfa0()
{
    return DAT_146a8c8f0->mode == 2;
}
}   // namespace f4m_1410ecfa0

// @f4 0x1410ecfd0
namespace f4m_1410ecfd0 {
extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint64_t FUN_1410ecfd0(uint64_t arg1)
{
    const uint64_t value251 = DAT_146a8c8f0;
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(value251 + 0x158);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value291 + 0x68);
    const uint32_t value401 = *reinterpret_cast<const uint32_t*>(value361 + 0x68);
    *reinterpret_cast<uint32_t*>(arg1) = value401;
    return arg1;
}
}   // namespace f4m_1410ecfd0
