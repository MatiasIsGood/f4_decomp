// src/f4staging/f4blk_1411c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include <float.h>
#include <atomic>

// @f4 0x1411c5190
namespace f4m_1411c5190 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1411c5190
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Expression.Function)();
}
}   // namespace f4m_1411c5190

// @f4 0x1411c51f0
namespace f4m_1411c51f0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1411c51f0
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Function)();
}
}   // namespace f4m_1411c51f0

// @f4 0x1411c5470
namespace f4m_1411c5470 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextCover
{
public:
    void* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;        // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;         // 0x0C
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = DAT_146a8c8f0;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    Expr kExpression;   // 0x00
};

template <class E>
class CombatBehaviorExpression;

template <class Expr, class Op>
class CombatBehaviorExpression<CombatBehaviorUnaryExpression<Expr, Op> >
{
public:
    template <class T>
    operator T() const;

    CombatBehaviorUnaryExpression<Expr, Op> kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> CoverMemberFunc;

// Negates the cover context member function result.
// src: PC_PDB_2019 0x1411c5470
template <>
template <>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<CoverMemberFunc, OpNot> >::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextCover>()->*kExpression.kExpression.pFunc)();
}
}   // namespace f4m_1411c5470

// @f4 0x1411c5570
namespace f4m_1411c5570 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextCover
{
public:
    void* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;        // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;         // 0x0C
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = DAT_146a8c8f0;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    template <class T>
    operator T() const;

    Expr kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> CoverMemberFunc;

// Negates the search context member function's result.
// src: PC_PDB_2019 0x1411c5570
template <>
template <>
CombatBehaviorUnaryExpression<CoverMemberFunc, OpNot>::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextCover>()->*kExpression.pFunc)();
}
}   // namespace f4m_1411c5570

// @f4 0x1411c55d0
namespace f4m_1411c55d0 {
struct ValueField
{
    float value;
    uint8_t unknown004[4];
};

struct Value
{
    uint64_t unknown000;
    ValueField value008;
};

Value* FUN_1411c55d0(Value* object, Value* output, const float* source)
{
    Value result;
    result.unknown000 = object->unknown000;
    result.value008.value = *source;
    output->unknown000 = result.unknown000;
    output->value008 = result.value008;
    return output;
}
}   // namespace f4m_1411c55d0

// @f4 0x1411c5600
namespace f4m_1411c5600 {
BSFixedString* FUN_141b41d40(BSFixedString* str, const char* text);              // BSFixedString(const char*)
BSFixedString* FUN_141b41fc0(BSFixedString* str, const BSFixedString* other);    // BSFixedString::operator=
void FUN_141b41e60(BSFixedString* str);                                           // ~BSFixedString
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);            // sprintf_s

struct CombatBehaviorConditionalNode1411c5600 {
    void* vtable;        // 00
    BSFixedString name;  // 08
};

CombatBehaviorConditionalNode1411c5600* FUN_1411c6bb0(void* parent, bool attach);
void FUN_1410cb9e0(CombatBehaviorConditionalNode1411c5600* node, void* condition);

class CombatBehaviorTreeBuilder1411c5600 {
public:
    CombatBehaviorTreeBuilder1411c5600* AddConditionalNode(const char* name, void* parent, void* condition);
};

void FUN_1410c95a0(CombatBehaviorTreeBuilder1411c5600* builder, const char* name, void* condition);

// src: STRING "ConditionalNode - %s" (creates a named conditional node and registers it with the builder)
CombatBehaviorTreeBuilder1411c5600* CombatBehaviorTreeBuilder1411c5600::AddConditionalNode(const char* name, void* parent,
                                                                                         void* condition)
{
    CombatBehaviorConditionalNode1411c5600* node = FUN_1411c6bb0(parent, true);
    char buffer[260];
    FUN_1400431d0(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    BSFixedString nodeName;
    FUN_141b41fc0(&node->name, FUN_141b41d40(&nodeName, buffer));
    FUN_141b41e60(&nodeName);
    FUN_1410cb9e0(node, condition);
    FUN_1410c95a0(this, name, condition);
    return this;
}
}   // namespace f4m_1411c5600

// @f4 0x1411c58c0
namespace f4m_1411c58c0 {
void FUN_1411c5900(void* apThis);

void* FUN_1411c58c0(void* apThis)
{
	FUN_1411c5900(apThis);
	return apThis;
}
}   // namespace f4m_1411c58c0

// @f4 0x1411c58e0
namespace f4m_1411c58e0 {
void FUN_1411c59f0(void* apThis);

void* FUN_1411c58e0(void* apThis)
{
	FUN_1411c59f0(apThis);
	return apThis;
}
}   // namespace f4m_1411c58e0

// @f4 0x1411c5900
namespace f4m_1411c5900 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d793d8;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_1411c5900(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d793d8;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_1411c5900

// @f4 0x1411c59f0
namespace f4m_1411c59f0 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d79318;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_1411c59f0(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d79318;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_1411c59f0

// @f4 0x1411c5ae0
namespace f4m_1411c5ae0 {
void FUN_14086c050(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* FUN_1411c5ae0(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    FUN_14086c050(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace f4m_1411c5ae0

// @f4 0x1411c5b30
namespace f4m_1411c5b30 {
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

// A selector that falls back to another child when one fails.  src: RTTI (name); layout src: reasoned
// Picks which child of a node runs next.  src: modding community (Buffout 4 PDB)
class RandomChanceChildSelector {
};

template <class Selector>
class CombatBehaviorFallbackSelector : public Selector {
public:
    CombatBehaviorFallbackSelector() : count(0), child(0xFFFFFFFF) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint8_t unset[4];  // src: reasoned (not set by the constructor)
    uint32_t count;
    uint32_t child;
};

// Makes room for a CombatBehaviorFallbackSelector<RandomChanceChildSelector> on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFallbackSelector<RandomChanceChildSelector>) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorFallbackSelector<RandomChanceChildSelector>;
    return object;
}
}   // namespace f4m_1411c5b30

// @f4 0x1411c5b90
namespace f4m_1411c5b90 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1411c9a20(uint64_t);
uint64_t FUN_1411c99a0(uint64_t);

uint64_t FUN_1411c5b90(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_1411c9a20((static_cast<uint64_t>(value3) + value7) + 0x1);
    FUN_1411c99a0((static_cast<uint64_t>(value3) + value7) + 0x2);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace f4m_1411c5b90

// @f4 0x1411c5c10
namespace f4m_1411c5c10 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1411c9a20(uint64_t);
uint64_t FUN_1411c99a0(uint64_t);

uint64_t FUN_1411c5c10(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_1411c9a20((static_cast<uint64_t>(value3) + value7) + 0x1);
    FUN_1411c99a0((static_cast<uint64_t>(value3) + value7) + 0x2);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace f4m_1411c5c10

// @f4 0x1411c5c90
namespace f4m_1411c5c90 {
// FUN_1411c5c90: appends a new 8-byte record to a byte buffer: makes room for it (FUN_14086c050), builds it in place
// (two floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX) {}

    float unknown00;
    float unknown04;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle FUN_1411c5c90();
    void FUN_14086c050(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::FUN_1411c5c90()
{
    uint32_t newSize = size + sizeof(Record);
    FUN_14086c050(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1411c5c90

// @f4 0x1411c5cf0
namespace f4m_1411c5cf0 {
// src: reasoned (a 32-byte record placed in the buffer)
struct Record_1411c5cf0
{
    Record_1411c5cf0() : unk00(NULL), unk08(NULL), minA(-FLT_MAX), minB(-FLT_MAX) {}

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    uint32_t unk10;
    float    minA;  // 0x14
    float    minB;  // 0x18
    uint32_t unk1C;
};

struct Buffer_1411c5cf0;

// src: reasoned (a buffer and an offset into it)
struct BufferHandle_1411c5cf0
{
    BufferHandle_1411c5cf0(Buffer_1411c5cf0* b, uint32_t o) : buffer(b), offset(o) {}

    Buffer_1411c5cf0* buffer; // 0x00
    uint32_t          offset; // 0x08
};

// src: reasoned (a growable byte buffer)
struct Buffer_1411c5cf0
{
    BufferHandle_1411c5cf0 FUN_1411c5cf0();
    void                   FUN_14086c050(uint32_t size); // grows the buffer

    uint8_t* data;     // 0x00
    uint32_t capacity; // 0x08
    uint32_t size;     // 0x0C
};

// Appends a new record to the buffer and returns its handle.
BufferHandle_1411c5cf0 Buffer_1411c5cf0::FUN_1411c5cf0()
{
    uint32_t newSize = size + 0x20;
    FUN_14086c050(newSize);
    uint32_t offset = size;
    BufferHandle_1411c5cf0 handle(this, offset);
    size = newSize;
    new (data + offset) Record_1411c5cf0();
    return handle;
}
}   // namespace f4m_1411c5cf0

// @f4 0x1411c5d50
namespace f4m_1411c5d50 {
void FUN_14086c050(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* FUN_1411c5d50(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    FUN_14086c050(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace f4m_1411c5d50

// @f4 0x1411c5da0
namespace f4m_1411c5da0 {
extern "C" void* FUN_1411d50b0();
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1411cabd0(void* self);

struct Cls_1411c5da0 {
    void* data;
    uint8_t unk08[4];
    uint32_t offset;
};

struct Node_1411c5da0 {
    void* unk00;
    void* unk08;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    uint16_t unk20;
    uint8_t unk22;
};

extern "C" void* FUN_1411c5da0(Cls_1411c5da0* self, void* out)
{
    void* arr = FUN_1411d50b0();
    uint32_t size = (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arr) + 0x18) + 3) & 0xfffffffc;
    size = (size + 0x28) & 0xfffffffc;
    size += self->offset;
    FUN_14086c050(self, size);
    uint32_t old = self->offset;
    self->offset = size;
    *reinterpret_cast<Cls_1411c5da0**>(out) = self;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 8) = old;
    Node_1411c5da0* node = reinterpret_cast<Node_1411c5da0*>(
        reinterpret_cast<uint8_t*>(self->data) + old);
    if (node != nullptr) {
        FUN_1411cabd0(node);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        node->unk10 = -3.402823466e38f;
        node->unk14 = -3.402823466e38f;
        node->unk00 = nullptr;
        node->unk18 = -3.402823466e38f;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        node->unk08 = nullptr;
        node->unk1c = -3.402823466e38f;
        node->unk20 = 0;
        node->unk22 = 0;
    }
    return out;
}
}   // namespace f4m_1411c5da0

// @f4 0x1411c5e30
namespace f4m_1411c5e30 {
// A 0x38-byte record kept inside a growable byte buffer.
struct Record
{
    Record()
        : unk00(0), unk08(0), unk10(0), unk18(0), unk28(-3.402823466e+38f), unk2C(-3.402823466e+38f), unk30(-1.0f)
    {
        void** slot = &unk20;
        *slot = 0;
    }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float unk28;
    float unk2C;
    float unk30;
};

struct ByteBuffer;

// A record's position: the buffer and the byte offset into it.
struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;

    void FUN_14086c050(uint32_t size);
    RecordHandle FUN_1411c5e30();
};

// Appends a default-constructed record and returns where it lives.
RecordHandle ByteBuffer::FUN_1411c5e30()
{
    uint32_t newSize = used + sizeof(Record);
    FUN_14086c050(newSize);
    RecordHandle handle;
    handle.buffer = this;
    handle.offset = used;
    used = newSize;
    new (data + handle.offset) Record();
    return handle;
}
}   // namespace f4m_1411c5e30

// @f4 0x1411c5eb0
namespace f4m_1411c5eb0 {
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

// A behavior that flanks from cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverFlank {
public:
    CombatBehaviorCoverFlank() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverFlank::Enter(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1411be240();
    void Enter() { FUN_1411be240(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
};

// Makes room for a CombatBehaviorCoverFlank on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCoverFlank>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCoverFlank) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCoverFlank;
    return object;
}
}   // namespace f4m_1411c5eb0

// @f4 0x1411c5f30
namespace f4m_1411c5f30 {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void FUN_14086c050(uint32_t newSize);
    RangeStreamRef AppendEntry_1411c5f30();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry_1411c5f30()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    FUN_14086c050(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace f4m_1411c5f30

// @f4 0x1411c5f90
namespace f4m_1411c5f90 {
// FUN_1411c5f90: appends a new 24-byte record to a byte buffer: makes room for it (FUN_14086c050), builds it in place
// (two null pointers and two floats at the lowest finite value) and returns a handle of the buffer and the record's
// offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(0), unknown08(0), unknown10(-FLT_MAX), unknown14(-FLT_MAX) {}

    void* unknown00;
    void* unknown08;
    float unknown10;
    float unknown14;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle FUN_1411c5f90();
    void FUN_14086c050(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::FUN_1411c5f90()
{
    uint32_t newSize = size + sizeof(Record);
    FUN_14086c050(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1411c5f90

// @f4 0x1411c5ff0
namespace f4m_1411c5ff0 {
// The 0x38-byte record appended to the stack's data block: five pointer slots,
// two running minima and a weight.
struct Data {
    void* p[5];
    float minA;
    float minB;
    float weight;
    char pad[4];
    Data() throw()
    {
        minA = -3.402823466e+38f;
        minB = -3.402823466e+38f;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        weight = -1.0f;
        p[4] = 0;
    }
};

struct Stack;
struct Ref { Stack* stack; unsigned int offset; };

struct Stack {
    char* data;
    char pad[4];
    unsigned int size;
    void FUN_14086c050(unsigned int newSize);
    Ref FUN_1411c5ff0();
};

Ref Stack::FUN_1411c5ff0()
{
    unsigned int newSize = size + sizeof(Data);
    FUN_14086c050(newSize);
    Ref r;
    unsigned int off = size;
    r.stack = this;
    r.offset = off;
    size = newSize;
    new (data + off) Data;
    return r;
}
}   // namespace f4m_1411c5ff0
