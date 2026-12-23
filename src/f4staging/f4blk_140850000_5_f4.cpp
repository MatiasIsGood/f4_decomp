// src/f4staging/f4blk_140850000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>

// @f4 0x1408556c0
namespace f4m_1408556c0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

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

// Makes room for a CombatBehaviorChargePast on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChargePast>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorChargePast) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorChargePast;
    return object;
}
}   // namespace f4m_1408556c0

// @f4 0x140855810
namespace f4m_140855810 {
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

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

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

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
// src: RTTI (class key)
class CombatBehaviorContextCloseMovement;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextCloseMovement...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* FUN_140879730();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return FUN_140879730(); }
};

// The context CombatBehaviorContextChargingMovement behaviors run in.  src: RTTI (name); layout src: reasoned (112 bytes)
class CombatBehaviorContextChargingMovement {
public:
    CombatBehaviorContextChargingMovement() { FUN_140846430(); }

    // CombatBehaviorContextChargingMovement::CombatBehaviorContextChargingMovement(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextChargingMovement* FUN_140846430();

    // CombatBehaviorContextChargingMovement::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void FUN_140848570(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { FUN_140848570(buffer); }

    uint8_t data[112];
};

// Makes room for a CombatBehaviorContextChargingMovement and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextChargingMovement>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextChargingMovement) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextChargingMovement();
    return object;
}
}   // namespace f4m_140855810

// @f4 0x1408558f0
namespace f4m_1408558f0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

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

// Makes room for a CombatBehaviorFlipDynamicObject on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFlipDynamicObject>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFlipDynamicObject) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorFlipDynamicObject;
    return object;
}
}   // namespace f4m_1408558f0

// @f4 0x1408559c0
namespace f4m_1408559c0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that waits.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorIdle {
public:
    CombatBehaviorIdle(float duration = 0.25f) { FUN_1410c5060(duration); }

    // CombatBehaviorIdle::CombatBehaviorIdle(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorIdle* FUN_1410c5060(float duration);

    uint8_t data[8];
};

// Makes room for a CombatBehaviorIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorIdle) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorIdle();
    return object;
}
}   // namespace f4m_1408559c0

// @f4 0x140855a20
namespace f4m_140855a20 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that waits.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorIdle {
public:
    CombatBehaviorIdle(float duration = 0.25f) { FUN_1410c5060(duration); }

    // CombatBehaviorIdle::CombatBehaviorIdle(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorIdle* FUN_1410c5060(float duration);

    uint8_t data[8];
};

// Makes room for a CombatBehaviorIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorIdle) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorIdle(a1);
    return object;
}
}   // namespace f4m_140855a20

// @f4 0x140855bf0
namespace f4m_140855bf0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T, class A1, class A2>
    ObjectPtr Allocate(A1& a1, A2& a2);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: modding community (Buffout 4 PDB)
class CombatBlackboardFlag;

// A behavior that sets a blackboard flag.  src: RTTI (name); layout src: reasoned (4 bytes)
class CombatBehaviorSetBlackboardFlag {
public:
    CombatBehaviorSetBlackboardFlag(CombatBlackboardFlag* flag, bool value) { FUN_14116d750(flag, value); }

    // CombatBehaviorSetBlackboardFlag::CombatBehaviorSetBlackboardFlag(CombatBlackboardFlag*,bool)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorSetBlackboardFlag* FUN_14116d750(CombatBlackboardFlag* flag, bool value);

    uint8_t data[4];
};

// Makes room for a CombatBehaviorSetBlackboardFlag on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSetBlackboardFlag, CombatBlackboardFlag*, bool>(CombatBlackboardFlag*& a1, bool& a2)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSetBlackboardFlag) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSetBlackboardFlag(a1, a2);
    return object;
}
}   // namespace f4m_140855bf0
