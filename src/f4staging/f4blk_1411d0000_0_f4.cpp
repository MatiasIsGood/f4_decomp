// src/f4staging/f4blk_1411d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>

// @f4 0x1411d0580
namespace f4m_1411d0580 {
// Serialized behavior-tree node stream: grows by the node size, then the new record is built in place.
struct Stream_1411d0580
{
    char* base;                     // 0x00
    uint32_t pad08;
    uint32_t pos;                   // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t resultOffset;          // 0x120

    void FUN_14086c050(uint32_t size) throw();
};

void FUN_1411bc8a0(void* p) throw();

struct Quad_1411d0580
{
    Quad_1411d0580() throw() : a(0), b(0), c(0), d(0) {}
    void* a;                        // 0x00
    void* b;                        // 0x08
    void* c;                        // 0x10
    void* d;                        // 0x18
};

struct Range_1411d0580
{
    Range_1411d0580() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
    float lo;
    float hi;
};

struct State_1411d0580
{
    State_1411d0580() throw() : e(0) {}
    Quad_1411d0580 quad;            // 0x00
    void* e;                        // 0x20
    Range_1411d0580 range;          // 0x28
};

// CombatBehaviorFindCover-style record (0x38 bytes) built from the evaluated expression value.
struct Record_1411d0580
{
    explicit Record_1411d0580(float f) throw() { value = f; }
    State_1411d0580 state;          // 0x00
    float value;                    // 0x30
    char pad34[4];
};

// CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<...>>>
struct Node_1411d0580
{
    char pad00[0x28];
    float (*func)(void*) throw();   // 0x28
    void* obj;                      // 0x30

    void FUN_1411d0580(Stream_1411d0580* s);
};

void Node_1411d0580::FUN_1411d0580(Stream_1411d0580* s)
{
    uint32_t newPos = s->pos + 0x38;
    s->FUN_14086c050(newPos);
    uint32_t old = s->pos;
    s->pos = newPos;
    new (s->base + old) Record_1411d0580(func(obj));
    FUN_1411bc8a0(s->base + s->resultOffset);
}
}   // namespace f4m_1411d0580

// @f4 0x1411d0c10
namespace f4m_1411d0c10 {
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

// src: RTTI (class key)
class CombatSuppressiveFireRequest;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float DAT_145ac7a08;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { FUN_1411c9aa0(); }

    // CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,CombatSuppressiveFireRequest>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* FUN_1411c9aa0();
};

// A behavior that waits behind cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorWaitBehindCover : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest> {
public:
    CombatBehaviorWaitBehindCover() : first(0), second(0), startTime(DAT_145ac7a08), doneTime(-FLT_MAX) {}

    // CombatBehaviorWaitBehindCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411c19a0();
    void Enter() { FUN_1411c19a0(); }

    void* first;
    void* second;
    float startTime;  // src: reasoned (now)
    float doneTime;  // src: reasoned (-FLT_MAX: never)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorWaitBehindCover>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorWaitBehindCover))) CombatBehaviorWaitBehindCover;
    thread->GetObject<CombatBehaviorWaitBehindCover>()->Enter();
}
}   // namespace f4m_1411d0c10
