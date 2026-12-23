// src/f4staging/f4blk_140860000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>
#include <intrin.h>

// @f4 0x14086f090
namespace f4m_14086f090 {
struct NodeName {
    __forceinline NodeName() {
        FUN_14085d480();
    }

    void FUN_14085d480();

    uint8_t data[0x1f];
};

struct NodeLinks {
    __forceinline NodeLinks() : first(0), second(0) {}

    void* first;
    void* second;
};

struct CommandNode {
    __forceinline explicit CommandNode(uint8_t flags) : flags(flags), active(true) {}

    uint8_t type;
    NodeName name;
    NodeLinks links;
    uint8_t unk30;
    uint8_t flags;
    bool active;
};

struct CommandBuffer {
    void FUN_14086c050(uint32_t size);

    uint8_t* data;
    uint32_t unk08;
    uint32_t used;
    uint8_t unk10[0x110];
    uint32_t current;
};

void FUN_14084a090(uint8_t* command);

struct CommandWriter {
    void FUN_14086f090(CommandBuffer* buffer);

    uint8_t unk00[0x28];
    uint8_t flags;
};

// Appends a command node and processes the current command.
void CommandWriter::FUN_14086f090(CommandBuffer* buffer) {
    uint32_t newUsed = buffer->used + 0x40;
    buffer->FUN_14086c050(newUsed);
    uint32_t offset = buffer->used;
    buffer->used = newUsed;
    void* memory = buffer->data + offset;
    if (memory) {
        new (memory) CommandNode(flags);
    }
    FUN_14084a090(buffer->data + buffer->current);
}
}   // namespace f4m_14086f090

// @f4 0x14086f2c0
namespace f4m_14086f2c0 {
// src: PC_PDB_2019 0x14086f2c0 (declaration types; members are read and written at byte offsets)

struct Stack14086f2c0
{
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
    void CheckBuffer(uint32_t n);
    void* Allocate(uint32_t n)
    {
        uint32_t newSize = size + n;
        CheckBuffer(newSize);
        uint32_t off = size;
        size = newSize;
        return buffer + off;
    }
};

void FUN_14086c050(Stack14086f2c0*, uint32_t);
inline void Stack14086f2c0::CheckBuffer(uint32_t n) { FUN_14086c050(this, n); }

struct Thread14086f2c0
{
    Stack14086f2c0 stack;
    uint8_t pad10[0x120 - 0x10];
    uint32_t current;
};

struct Withdraw14086f2c0;
void FUN_1408494e0(Withdraw14086f2c0*);
void FUN_14085d780(void*);

struct Sink14086f2c0
{
    Sink14086f2c0() { FUN_14085d780(this); }
};

struct Ptr14086f2c0
{
    void* p;
    Ptr14086f2c0() : p(0) {}
};

struct Base14086f2c0
{
};

struct Withdraw14086f2c0 : Base14086f2c0, Sink14086f2c0
{
    uint32_t speed;
    uint32_t speed2;
    Ptr14086f2c0 p10;
    Ptr14086f2c0 p18;
    Ptr14086f2c0 p20;
    bool flag;
    Withdraw14086f2c0(uint32_t a, uint32_t b, bool c) : speed(a), speed2(b), flag(c) {}
};

struct Node14086f2c0
{
    uint8_t pad0[0x28];
    uint32_t arg1;
    uint32_t arg2;
    bool arg3;
};


void FUN_14086f2c0(Node14086f2c0* self, Thread14086f2c0* thread)
{
    new (thread->stack.Allocate(sizeof(Withdraw14086f2c0))) Withdraw14086f2c0(self->arg1, self->arg2, self->arg3);
    FUN_1408494e0((Withdraw14086f2c0*)(thread->stack.buffer + thread->current));
}
}   // namespace f4m_14086f2c0

// @f4 0x14086f560
namespace f4m_14086f560 {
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

// src: RTTI (class key)
class CombatNonSupportContactEvent;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { FUN_14085d480(); }

    // CombatBehaviorEventSink<CombatBehaviorChargePast,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* FUN_14085d480();
};

// A behavior that charges past a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorChargePast : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorChargePast, CombatNonSupportContactEvent> {
public:
    CombatBehaviorChargePast() : passed(false), charging(true) {}

    // CombatBehaviorChargePast::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14084a090();
    void Enter() { FUN_14084a090(); }

    uint8_t unset02[30];  // src: reasoned (not set by the constructor)
    CombatPointer first;
    CombatPointer second;
    uint8_t unset30[1];  // src: reasoned (not set by the constructor)
    bool passed;
    bool charging;
    uint8_t unset33[0xD];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorChargePast>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChargePast))) CombatBehaviorChargePast;
    thread->GetObject<CombatBehaviorChargePast>()->Enter();
}
}   // namespace f4m_14086f560

// @f4 0x14086f690
namespace f4m_14086f690 {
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

// src: RTTI (class key)
class CombatNonSupportContactEvent;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { FUN_14085d600(); }

    // CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* FUN_14085d600();
};

// A behavior that flips a dynamic object.  src: RTTI (name); layout src: reasoned
class CombatBehaviorFlipDynamicObject : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, CombatNonSupportContactEvent> {
public:
    CombatBehaviorFlipDynamicObject() : count(0) {}

    // CombatBehaviorFlipDynamicObject::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14084c5e0();
    void Enter() { FUN_14084c5e0(); }

    CombatPointer first;
    CombatPointer second;
    CombatTime time1;
    CombatTime time2;
    CombatTime time3;
    uint32_t count;
    uint8_t unset28[24];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorFlipDynamicObject>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFlipDynamicObject))) CombatBehaviorFlipDynamicObject;
    thread->GetObject<CombatBehaviorFlipDynamicObject>()->Enter();
}
}   // namespace f4m_14086f690

// @f4 0x14086f890
namespace f4m_14086f890 {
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
class CombatNonSupportContactEvent;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { FUN_14085d680(); }

    // CombatBehaviorEventSink<CombatBehaviorSideswipe,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* FUN_14085d680();
};

// A behavior that sideswipes a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorSideswipe : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorSideswipe, CombatNonSupportContactEvent> {
public:
    CombatBehaviorSideswipe() : first(0), second(0), third(0), fourth(0), fifth(0), count(0) {}

    // CombatBehaviorSideswipe::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_140848730();
    void Enter() { FUN_140848730(); }

    void* first;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    uint32_t count;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorSideswipe>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorSideswipe))) CombatBehaviorSideswipe;
    thread->GetObject<CombatBehaviorSideswipe>()->Enter();
}
}   // namespace f4m_14086f890

// @f4 0x14086f900
namespace f4m_14086f900 {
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
class CombatNonSupportContactEvent;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { FUN_14085d700(); }

    // CombatBehaviorEventSink<CombatBehaviorSprintAway,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* FUN_14085d700();
};

// A behavior that sprints away.  src: RTTI (name); layout src: reasoned
class CombatBehaviorSprintAway : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorSprintAway, CombatNonSupportContactEvent> {
public:
    CombatBehaviorSprintAway() : first(0), second(0) {}

    // CombatBehaviorSprintAway::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_14084aec0();
    void Enter() { FUN_14084aec0(); }

    void* first;
    void* second;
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
void CombatBehaviorTreeNodeObject<CombatBehaviorSprintAway>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorSprintAway))) CombatBehaviorSprintAway;
    thread->GetObject<CombatBehaviorSprintAway>()->Enter();
}
}   // namespace f4m_14086f900

// @f4 0x14086f9b0
namespace f4m_14086f9b0 {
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

// src: RTTI (class key)
class CombatNonSupportContactEvent;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { FUN_14085d780(); }

    // CombatBehaviorEventSink<CombatBehaviorWithdraw,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* FUN_14085d780();
};

// A behavior that withdraws.  src: RTTI (name); layout src: reasoned
class CombatBehaviorWithdraw : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorWithdraw, CombatNonSupportContactEvent> {
public:
    CombatBehaviorWithdraw() : attempts(5), maxAttempts(5), done(false) {}

    // CombatBehaviorWithdraw::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1408494e0();
    void Enter() { FUN_1408494e0(); }

    uint32_t attempts;
    uint32_t maxAttempts;
    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    bool done;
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
void CombatBehaviorTreeNodeObject<CombatBehaviorWithdraw>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorWithdraw))) CombatBehaviorWithdraw;
    thread->GetObject<CombatBehaviorWithdraw>()->Enter();
}
}   // namespace f4m_14086f9b0

// @f4 0x14086fea0
namespace f4m_14086fea0 {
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
class CombatBehaviorAOEAttack {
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
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAOEAttack>::Exit(CombatBehaviorThread* thread)
{
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorAOEAttack::Context) + 3) & ~3u;
    CombatBehaviorAOEAttack::Context* context = reinterpret_cast<CombatBehaviorAOEAttack::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_14086fea0
