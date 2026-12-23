// src/f4staging/f4blk_141140000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141149030
namespace f4m_141149030 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116d600(void* ptr, void* arg);
extern "C" void FUN_14116d610(void* ptr);

struct Cls_141149030 {
    void* data;
    uint8_t unk08[0x04];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_141149030(void* self, Cls_141149030* obj)
{
    uint32_t newOffset = obj->offset0c + 8;
    FUN_14086c050(obj, newOffset);
    uint32_t oldOffset = obj->offset0c;
    obj->offset0c = newOffset;
    uint8_t* p = reinterpret_cast<uint8_t*>(obj->data) + oldOffset;
    if (p != nullptr) {
        FUN_14116d600(p, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28));
    }
    FUN_14116d610(reinterpret_cast<uint8_t*>(obj->data) + obj->offset120);
}
}   // namespace f4m_141149030

// @f4 0x141149090
namespace f4m_141149090 {
struct Arg1;
struct Object;
struct Blob2;
struct Blob3;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Object
{
	char pad00[0x28];
	unsigned int u28;
};

struct Blob2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

void FUN_14086c050(Arg1*, unsigned int);
void FUN_14113c060(Blob3*, Blob2*);

void FUN_141149090(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 0x18;
	FUN_14086c050(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob2* v2 = (Blob2*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 0;
	v2->u8 = 0;
	v2->u10 = apThis->u28;
	}
	FUN_14113c060((Blob3*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), v2);
}
}   // namespace f4m_141149090

// @f4 0x1411490f0
namespace f4m_1411490f0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116d0c0(void* ptr, float value, uint8_t flag);

struct Cls_1411490f0 {
    uint8_t unk00[0x28];
    float f28;
    uint8_t unk2c;
};

struct Buf_1411490f0 {
    void* data;
    uint32_t unk08;
    uint32_t size;
};

extern "C" void FUN_1411490f0(Cls_1411490f0* self, Buf_1411490f0* buf)
{
    uint32_t newSize = buf->size + 0x10;
    FUN_14086c050(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* ptr = static_cast<uint8_t*>(buf->data) + oldSize;
    if (ptr != nullptr) {
        FUN_14116d0c0(ptr, self->f28, self->unk2c);
    }
}
}   // namespace f4m_1411490f0

// @f4 0x1411491b0
namespace f4m_1411491b0 {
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
class CombatBehaviorFlee {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value10 = 3.402823466e+38f;
            value00 = 0;
            value08 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        float value10;
        uint8_t pad14[0x4];
    };

    // CombatBehaviorFlee::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_14113c060();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFlee>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorFlee::Context>();
    thread->GetObject<CombatBehaviorFlee>()->FUN_14113c060();
}
}   // namespace f4m_1411491b0

// @f4 0x141149200
namespace f4m_141149200 {
void FUN_14086c050(void* object, int value);
void FUN_14113b090(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_141149200(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    FUN_14113b090(object->base + object->unknown120);
}
}   // namespace f4m_141149200

// @f4 0x141149250
namespace f4m_141149250 {
// FUN_141149250: CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>, virtual function slot 2.
// Pushes a zeroed 16-byte node object onto the behaviour stack, then starts the node with the
// current frame's data.

struct NodeObjectStorage
{
    NodeObjectStorage() : first(0), second(0) {}

    void* first;
    void* second;
};

struct BehaviorStack
{
    void FUN_14086c050(uint32_t a_size);

    char* data;
    uint32_t capacity;
    uint32_t size;
    unsigned char pad10[0x110];
    uint32_t frameOffset;
};

void FUN_14113ac90(char* a_frame);

class CombatBehaviorFleeToAllyNode
{
public:
    virtual void Unk_00();

    void FUN_141149250(BehaviorStack* a_stack);
};

void CombatBehaviorFleeToAllyNode::FUN_141149250(BehaviorStack* a_stack)
{
    uint32_t newSize = a_stack->size + sizeof(NodeObjectStorage);
    a_stack->FUN_14086c050(newSize);
    uint32_t offset = a_stack->size;
    a_stack->size = newSize;
    new (a_stack->data + offset) NodeObjectStorage;
    FUN_14113ac90(a_stack->data + a_stack->frameOffset);
}
}   // namespace f4m_141149250

// @f4 0x1411492a0
namespace f4m_1411492a0 {
// src: RTTI ?$CombatBehaviorTreeNodeObject@VCombatBehaviorFleeToCover, virtual slot 2
struct CombatFleeToCoverNode {
    char*   entries;   // +0x00
    uint32_t unk08;    // +0x08
    uint32_t count;    // +0x0c
};

void FUN_14086c050(void* self, uint32_t newCount);
void FUN_14113b830(void* p);

void FUN_1411492a0(void* unused, CombatFleeToCoverNode* self) {
    uint32_t newCount = self->count + 0x28;
    FUN_14086c050(self, newCount);
    uint32_t oldCount = self->count;
    self->count = newCount;
    uint64_t* entry = (uint64_t*)(self->entries + oldCount);
    if (entry != 0) {
        entry[0] = 0;
        entry[1] = 0;
        entry[2] = 0;
        entry[3] = 0;
        entry[4] = 0;
    }
    char* p = self->entries + *(uint32_t*)((char*)self + 0x120);
    FUN_14113b830(p);
}
}   // namespace f4m_1411492a0

// @f4 0x141149300
namespace f4m_141149300 {
struct Arg1;

struct Arg1
{
	char pad00[0xc];
	unsigned int uc;
};

extern __declspec(thread) unsigned __int64 DAT_146a8c8f0;
void FUN_14086c050(Arg1*, unsigned int);
void FUN_1410c7fd0(unsigned __int64, unsigned int);
void FUN_1410c7be0(unsigned __int64);

void FUN_141149300(void*, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 4;
	FUN_14086c050(apArg1, v0);
	apArg1->uc = v0;
	unsigned __int64 v1 = DAT_146a8c8f0;
	FUN_1410c7fd0(v1, 0);
	FUN_1410c7be0(v1);
}
}   // namespace f4m_141149300

// @f4 0x141149360
namespace f4m_141149360 {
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

// A timer in the combat code: when it started and how long it runs.  src: reasoned
struct CombatTimer {
    CombatTimer() : startTime(-FLT_MAX), duration(-FLT_MAX) {}

    // Starts the timer now.  src: reasoned
    void Start(float length)
    {
        startTime = DAT_145ac7a08;
        duration = length;
    }

    float startTime;
    float duration;
};

// A behavior that hides.  src: RTTI (name); layout src: reasoned (two timers)
class CombatBehaviorHide {
public:
    CombatBehaviorHide()
    {
        hideTimer.Start(10000.0f);
        checkTimer.Start(1.0f);
    }

    // CombatBehaviorHide::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14113c670();
    void Enter() { FUN_14113c670(); }

    CombatTimer hideTimer;
    CombatTimer checkTimer;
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
void CombatBehaviorTreeNodeObject<CombatBehaviorHide>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorHide))) CombatBehaviorHide;
    thread->GetObject<CombatBehaviorHide>()->Enter();
}
}   // namespace f4m_141149360

// @f4 0x1411493f0
namespace f4m_1411493f0 {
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
class CombatBehaviorPanic {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorPanic::Enter  // src: modding community (Buffout 4 PDB)
    void FUN_14113c4a0();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorPanic>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorPanic::Context>();
    thread->GetObject<CombatBehaviorPanic>()->FUN_14113c4a0();
}
}   // namespace f4m_1411493f0

// @f4 0x141149430
namespace f4m_141149430 {
struct BehaviorArena;
struct BehaviorState;

void FUN_14086c050(BehaviorArena* arena, uint32_t requiredSize);

struct BehaviorArena
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t usedSize;

    void* Reserve(uint32_t size)
    {
        const uint32_t newSize = usedSize + size;
        FUN_14086c050(this, newSize);
        const uint32_t offset = usedSize;
        usedSize = newSize;
        return data + offset;
    }
};

struct BehaviorStateSlot
{
    BehaviorState* state;

    BehaviorStateSlot(float limit, bool enabled) throw();
};

void FUN_14116cdc0(BehaviorStateSlot* slot, float limit, bool enabled) throw();

inline BehaviorStateSlot::BehaviorStateSlot(float limit, bool enabled) throw()
{
    FUN_14116cdc0(this, limit, enabled);
}

struct BehaviorNode
{
    void FUN_141149430(BehaviorArena* arena);
};

void BehaviorNode::FUN_141149430(BehaviorArena* arena)
{
    new (arena->Reserve(sizeof(BehaviorStateSlot))) BehaviorStateSlot(FLT_MAX, true);
}
}   // namespace f4m_141149430

// @f4 0x141149480
namespace f4m_141149480 {
uint64_t FUN_1410c7fd0(uint64_t, uint32_t);
uint64_t FUN_1410c7be0(uint64_t);

extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint64_t FUN_141149480()
{
    const uint64_t value321 = DAT_146a8c8f0;
    FUN_1410c7fd0(value321, 0);
    return FUN_1410c7be0(value321);
}
}   // namespace f4m_141149480

// @f4 0x1411494c0
namespace f4m_1411494c0 {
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

// The context CombatBehaviorContextFlee behaviors run in.  src: RTTI
class CombatBehaviorContextFlee {
public:
    // The combat controller of the running behavior thread.  src: reasoned
    static CombatController* GetCombatController() { return DAT_146a8c8f0->owner->controller; }

    // Marks the actor as fleeing and makes the controller look at its area and equipment again.  src: reasoned
    void Enter()
    {
        CombatController* controller = GetCombatController();
        controller->state->fleeing = true;
        controller->FUN_1408a0b90();
        controller->inventory->FUN_14103f8d0();
    }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextFlee* context = object.Get<CombatBehaviorContextFlee>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1411494c0

// @f4 0x1411495a0
namespace f4m_1411495a0 {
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

// The context CombatBehaviorContextHide behaviors run in.  src: RTTI
class CombatBehaviorContextHide {
public:
    // The combat controller of the running behavior thread.  src: reasoned
    static CombatController* GetCombatController() { return DAT_146a8c8f0->owner->controller; }

    // Keeps how far away an unreachable target is.  src: reasoned
    void Enter()
    {
        CombatState* state = GetCombatController()->state;
        unreachableDistance = state->FUN_14108e920(0);
    }

    // CombatBehaviorContextHide::Update(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14113cc60();
    void Update() { FUN_14113cc60(); }

    uint8_t pad000[0x18];
    float unreachableDistance;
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextHide* context = object.Get<CombatBehaviorContextHide>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_1411495a0

// @f4 0x141149690
namespace f4m_141149690 {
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

    template <class T> void Deallocate();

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

class CombatBehaviorContextFlee
{
public:
    void Exit()
    {
        DAT_146a8c8f0->pController->pCombatController->pState->bFleeing = false;
        DAT_146a8c8f0->pController->pCombatController->FUN_14089ed60();
    }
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

// src: PC_PDB_2019 0x141149690
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>;
}   // namespace f4m_141149690

// @f4 0x141149730
namespace f4m_141149730 {
struct CombatBehaviorStack {
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    uint8_t pad_10[0x118];
    uint64_t savedFirst;
    uint64_t savedSecond;
};

extern void FUN_141141690(CombatBehaviorStack* stack);

void FUN_141149730(uint64_t self, CombatBehaviorThread* thread)
{
    uint64_t* entry = reinterpret_cast<uint64_t*>(thread->stack.buffer + (thread->stack.size - 0x10));
    uint64_t first = entry[0];
    uint64_t second = entry[1];
    thread->stack.size -= 0x10;
    FUN_141141690(&thread->stack);
    thread->savedFirst = first;
    thread->savedSecond = second;
}
}   // namespace f4m_141149730

// @f4 0x141149780
namespace f4m_141149780 {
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
class CombatBehaviorEnableBlackboardFlag {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        uint8_t pad00[0x8];
    };

    // CombatBehaviorEnableBlackboardFlag::Exit  // src: modding community (Buffout 4 PDB)
    void FUN_14116d660();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorEnableBlackboardFlag>()->FUN_14116d660();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorEnableBlackboardFlag::Context) + 3) & ~3u;
    CombatBehaviorEnableBlackboardFlag::Context* context = reinterpret_cast<CombatBehaviorEnableBlackboardFlag::Context*>(stack.buffer + (stack.size - popped));
    (void)context;
    stack.size -= popped;
}
}   // namespace f4m_141149780

// @f4 0x1411497b0
namespace f4m_1411497b0 {
struct Stack_1411497b0
{
    char* base;             // 0x00
    char pad08[4];
    uint32_t used;          // 0x0c
};

void FUN_14116d260(void* item);

void FUN_1411497b0(void* self, Stack_1411497b0* stack)
{
    FUN_14116d260(stack->base + (stack->used - 0x10));
    stack->used -= 0x10;
}
}   // namespace f4m_1411497b0

// @f4 0x141149840
namespace f4m_141149840 {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* data;      // +0x0
    uint32_t capacity;  // +0x8
    uint32_t byteSize;  // +0xc
};

void FUN_141149840(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->data + (list->byteSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->byteSize -= 16;
}
}   // namespace f4m_141149840

// @f4 0x1411498a0
namespace f4m_1411498a0 {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* data;      // +0x0
    uint32_t capacity;  // +0x8
    uint32_t byteSize;  // +0xc
};

void FUN_1411498a0(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->data + (list->byteSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->byteSize -= 16;
}
}   // namespace f4m_1411498a0

// @f4 0x141149900
namespace f4m_141149900 {
struct CombatBehaviorThread {
    unsigned char* stack;
    unsigned capacity;
    unsigned size;
    unsigned char stackState[0x110];
    unsigned frameOffset;
    unsigned char executionState[0x24];
    unsigned exitReason;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatCoverLocation;
class CombatBehaviorFleeToCover;
extern void FUN_1411d9840(CombatCoverLocation*);
extern void FUN_141145270(CombatBehaviorFleeToCover*);

class CombatBehaviorTreeNode {
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;

public:
    virtual void Exit(CombatBehaviorThread* apThread) const = 0;
};

class CombatBehaviorFleeToCover {
public:
    CombatCoverLocation* cover;
    unsigned char fleeState[32];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x141149900
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    CombatBehaviorFleeToCover* current = reinterpret_cast<CombatBehaviorFleeToCover*>(
        apThread->stack + apThread->frameOffset);
    if (current->cover && DAT_146a8c8f0->exitReason == 1)
        FUN_1411d9840(current->cover);
    CombatBehaviorFleeToCover* frame = reinterpret_cast<CombatBehaviorFleeToCover*>(
        apThread->stack + (apThread->size - static_cast<unsigned int>(sizeof(CombatBehaviorFleeToCover))));
    FUN_141145270(frame);
    apThread->size -= sizeof(CombatBehaviorFleeToCover);
}
}   // namespace f4m_141149900

// @f4 0x141149960
namespace f4m_141149960 {
// Argument block whose counter field sits at offset 0x0C.
struct CombatBehaviorNodeArg {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};

// Stand-in for the behavior tree node object base (RTTI: CombatBehaviorTreeNodeObjectBase).
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void FUN_141149960(CombatBehaviorNodeArg* a_arg);
};

// Virtual slot 3: lower the argument's counter by four.
void CombatBehaviorTreeNodeObjectBase::FUN_141149960(CombatBehaviorNodeArg* a_arg) {
    a_arg->unk0c -= 4;
}
}   // namespace f4m_141149960

// @f4 0x141149970
namespace f4m_141149970 {
// A scheduled entry whose remaining time is decremented here.  src: reasoned name
struct ScheduleEntry {
    uint8_t pad000[0xc];
    int32_t m_iRemaining;       // 0x0c
};

// The per-thread holder (TLS offset 0x8f0).  src: reasoned name
struct TlsHolder;

struct TlsOwner {
    uint8_t pad000[0x158];
    void* m_pField158;          // 0x158
};

struct TlsHolder {
    uint8_t pad000[0x68];
    void* m_pField68;           // 0x68
};

// The per-thread holder pointer.  src: reasoned name
extern "C" __declspec(thread) TlsHolder* DAT_146a8c8f0;

extern "C" void FUN_14089ed60(void* target);

// Retires the entry: clears the thread state and shortens the schedule.
// src: reasoned name
void FUN_141149970(void* unused, ScheduleEntry* entry)
{
    TlsHolder* holder = DAT_146a8c8f0;
    FUN_14089ed60(*(void**)((char*)((TlsOwner*)holder)->m_pField158 + 0x68));
    entry->m_iRemaining -= 0x10;
}
}   // namespace f4m_141149970

// @f4 0x1411499b0
namespace f4m_1411499b0 {
extern "C" {
    void FUN_14116e6e0(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

void FUN_1411499b0(TargetObject* self, TargetObject* unk_arg1) {
    uint32_t size = unk_arg1->unk_field_2;
    void* base = unk_arg1->unk_field_0;
    
    size -= 8;
    void* target_ptr = (uint8_t*)base + size;
    
    FUN_14116e6e0(target_ptr);
    
    unk_arg1->unk_field_2 -= 8;
}
}   // namespace f4m_1411499b0

// @f4 0x1411499e0
namespace f4m_1411499e0 {
class CombatBehaviorPanic;

// Behavior-tree node wrapper named by the game's RTTI as
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>; only the virtual
// slots up to the one defined here are declared.
template <class T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void FUN_1411499e0(void* node);
};

// Virtual function slot 3 (RTTI): subtracts 4 from the signed value at
// +0x0C of the node it is given.
// src: RTTI
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>::FUN_1411499e0(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1411499e0

// @f4 0x1411499f0
namespace f4m_1411499f0 {
extern "C" {
    void FUN_14116cea0(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

void FUN_1411499f0(TargetObject* self, TargetObject* unk_arg1) {
    uint32_t size = unk_arg1->unk_field_2;
    void* base = unk_arg1->unk_field_0;
    
    size -= 8;
    void* target_ptr = (uint8_t*)base + size;
    
    FUN_14116cea0(target_ptr);
    
    unk_arg1->unk_field_2 -= 8;
}
}   // namespace f4m_1411499f0

// @f4 0x141149a30
namespace f4m_141149a30 {
struct ScrapStackEntry_141149a30
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_141149a30
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_141149a30* heap;
        ScrapStackEntry_141149a30 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_141149a30* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_141149a30& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_141149a30
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_141149a30 entries; // 010
};

__declspec(thread) extern ScrapStack_141149a30* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_141149a30* stack, bool flag);
void FUN_1410c7be0(ScrapStack_141149a30* stack);
void FUN_1410c7e40(ScrapStack_141149a30* stack);

void FUN_141149a30(void* address)
{
    ScrapStack_141149a30* stack = DAT_146a8c8f0;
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
}   // namespace f4m_141149a30

// @f4 0x141149aa0
namespace f4m_141149aa0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_141149aa0(EntryArray* array, void* key)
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
}   // namespace f4m_141149aa0

// @f4 0x141149b20
namespace f4m_141149b20 {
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

void FUN_141149b20(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_141149b20

// @f4 0x141149b50
namespace f4m_141149b50 {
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

void FUN_141149b50(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_141149b50

// @f4 0x141149b80
namespace f4m_141149b80 {
void FUN_1411edae0();

void FUN_141149b80(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_141149b80

// @f4 0x141149b90
namespace f4m_141149b90 {
void* FUN_141149b90(void* value)
{
    return value;
}
}   // namespace f4m_141149b90

// @f4 0x141149ba0
namespace f4m_141149ba0 {
void FUN_141142000();

void FUN_141149ba0(void)
{
    FUN_141142000();
    return;
}
}   // namespace f4m_141149ba0

// @f4 0x141149bb0
namespace f4m_141149bb0 {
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
uint8_t* FUN_141149bb0(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_141149bb0

// @f4 0x141149be0
namespace f4m_141149be0 {
extern int DAT_145ad96e0;
extern unsigned char DAT_145ad96d8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec550();

void* FUN_141149be0()
{
    if ((DAT_145ad96e0 & 1) == 0)
    {
        DAT_145ad96e0 = DAT_145ad96e0 | 1;
        FUN_141b41d40(DAT_145ad96d8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec550);
    }
    return DAT_145ad96d8;
}
}   // namespace f4m_141149be0

// @f4 0x141149c40
namespace f4m_141149c40 {
extern int DAT_145ad9700;
extern unsigned char DAT_145ad96f8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec560();

void* FUN_141149c40()
{
    if ((DAT_145ad9700 & 1) == 0)
    {
        DAT_145ad9700 = DAT_145ad9700 | 1;
        FUN_141b41d40(DAT_145ad96f8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec560);
    }
    return DAT_145ad96f8;
}
}   // namespace f4m_141149c40

// @f4 0x141149ca0
namespace f4m_141149ca0 {
extern int DAT_145ad96f0;
extern unsigned char DAT_145ad96e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec570();

void* FUN_141149ca0()
{
    if ((DAT_145ad96f0 & 1) == 0)
    {
        DAT_145ad96f0 = DAT_145ad96f0 | 1;
        FUN_141b41d40(DAT_145ad96e8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec570);
    }
    return DAT_145ad96e8;
}
}   // namespace f4m_141149ca0

// @f4 0x141149d00
namespace f4m_141149d00 {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

int FUN_142936bcc(void (*handler)()) throw();
void FUN_142bec580();

extern BSFixedString DAT_145ad9608;
extern uint32_t DAT_145ad9610;

// Returns the shared "CombatBehaviorTreeNodeEvaluateFunction" fixed string, creating it and registering its exit-time destructor on first use.
BSFixedString* FUN_141149d00()
{
    if (!(DAT_145ad9610 & 1)) {
        DAT_145ad9610 |= 1;
        new (&DAT_145ad9608) BSFixedString("CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bec580);
    }
    return &DAT_145ad9608;
}
}   // namespace f4m_141149d00

// @f4 0x141149d60
namespace f4m_141149d60 {
extern int DAT_145ad96a0;
extern unsigned char DAT_145ad9698[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec590();

void* FUN_141149d60()
{
    if ((DAT_145ad96a0 & 1) == 0)
    {
        DAT_145ad96a0 = DAT_145ad96a0 | 1;
        FUN_141b41d40(DAT_145ad9698, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bec590);
    }
    return DAT_145ad9698;
}
}   // namespace f4m_141149d60

// @f4 0x141149dc0
namespace f4m_141149dc0 {
extern int DAT_145ad9660;
extern unsigned char DAT_145ad9658[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5a0();

void* FUN_141149dc0()
{
    if ((DAT_145ad9660 & 1) == 0)
    {
        DAT_145ad9660 = DAT_145ad9660 | 1;
        FUN_141b41d40(DAT_145ad9658, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bec5a0);
    }
    return DAT_145ad9658;
}
}   // namespace f4m_141149dc0

// @f4 0x141149e20
namespace f4m_141149e20 {
extern int DAT_145ad96b0;
extern unsigned char DAT_145ad96a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5b0();

void* FUN_141149e20()
{
    if ((DAT_145ad96b0 & 1) == 0)
    {
        DAT_145ad96b0 = DAT_145ad96b0 | 1;
        FUN_141b41d40(DAT_145ad96a8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec5b0);
    }
    return DAT_145ad96a8;
}
}   // namespace f4m_141149e20

// @f4 0x141149e80
namespace f4m_141149e80 {
extern int DAT_145ad9680;
extern unsigned char DAT_145ad9678[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5c0();

void* FUN_141149e80()
{
    if ((DAT_145ad9680 & 1) == 0)
    {
        DAT_145ad9680 = DAT_145ad9680 | 1;
        FUN_141b41d40(DAT_145ad9678, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec5c0);
    }
    return DAT_145ad9678;
}
}   // namespace f4m_141149e80

// @f4 0x141149ee0
namespace f4m_141149ee0 {
extern int DAT_145ad9650;
extern unsigned char DAT_145ad9648[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5d0();

void* FUN_141149ee0()
{
    if ((DAT_145ad9650 & 1) == 0)
    {
        DAT_145ad9650 = DAT_145ad9650 | 1;
        FUN_141b41d40(DAT_145ad9648, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec5d0);
    }
    return DAT_145ad9648;
}
}   // namespace f4m_141149ee0

// @f4 0x141149f40
namespace f4m_141149f40 {
extern int DAT_145ad9630;
extern unsigned char DAT_145ad9628[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5e0();

void* FUN_141149f40()
{
    if ((DAT_145ad9630 & 1) == 0)
    {
        DAT_145ad9630 = DAT_145ad9630 | 1;
        FUN_141b41d40(DAT_145ad9628, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec5e0);
    }
    return DAT_145ad9628;
}
}   // namespace f4m_141149f40

// @f4 0x141149fa0
namespace f4m_141149fa0 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145ad9618;
extern uint32_t DAT_145ad9620; // initialisation flags of the function-local name object

void FUN_141b41d40(NodeName* name, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bec5f0();

NodeName* FUN_141149fa0()
{
    if (!(DAT_145ad9620 & 1))
    {
        DAT_145ad9620 |= 1;
        FUN_141b41d40(&DAT_145ad9618, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bec5f0);
    }
    return &DAT_145ad9618;
}
}   // namespace f4m_141149fa0
