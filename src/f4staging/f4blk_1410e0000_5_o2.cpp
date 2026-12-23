// src/f4staging/f4blk_1410e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <float.h>

// @f4 0x1410e5030
namespace f4m_1410e5030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410e5030(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410e5030

// @f4 0x1410e50a0
namespace f4m_1410e50a0 {
struct Object_1410e50a0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410e50a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410e50a0 handleRef;
};

struct PathSource_1410e50a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410e50a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1410e50a0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1410e50a0 {
    Params_1410e50a0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410e50a0 {
    Reference_1410e50a0* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_1410e50a0** reference);
float FUN_1410b6b10(Reference_1410e50a0* reference, const void* points);

static inline const void* PointsOrNull_1410e50a0(const PathSource_1410e50a0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410e50a0(const Filter_1410e50a0* self, Reference_1410e50a0* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_1410e50a0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410e50a0
int FUN_1410e50a0(Filter_1410e50a0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410e50a0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_1410e50a0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410e50a0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410e50a0

// @f4 0x1410e5170
namespace f4m_1410e5170 {
struct Reference_1410e50a0;
struct Reference_140853bf0;

struct Object_1410e5170 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410e5170 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410e5170 handleRef;
};

struct PathSource_1410e5170 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410e5170 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1410e5170* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1410e5170 {
    Params_1410e5170* params;
};

struct __declspec(align(16)) ReferenceHolder_1410e5170 {
    Reference_1410e5170* pointer;
};
void FUN_140023740(const uint32_t*,Reference_1410e50a0**);
float FUN_1410b6b10(Reference_1410e50a0*,const void*);

static inline const void* PointsOrNull_1410e5170(const PathSource_1410e5170* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410e5170(const Filter_1410e5170* self, Reference_1410e5170* reference)
{
    float distance = FUN_1410b6b10((Reference_1410e50a0*)((Reference_140853bf0*)reference), PointsOrNull_1410e5170(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410e5170
int FUN_1410e5170(Filter_1410e5170* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410e5170 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_1410e50a0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1410e5170* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410e5170(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410e5170

// @f4 0x1410e52d0
namespace f4m_1410e52d0 {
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
class CombatBehaviorContextAvoidThreat {};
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
// src: PC_PDB_2019 0x1410e52d0
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Expression.Function)();
}
}   // namespace f4m_1410e52d0

// @f4 0x1410e5330
namespace f4m_1410e5330 {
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
class CombatBehaviorContextAvoidThreat {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410e5330
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Function)();
}
}   // namespace f4m_1410e5330

// @f4 0x1410e53f0
namespace f4m_1410e53f0 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextAvoidThreat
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

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()> AvoidMemberFunc;

// Negates the avoid threat context member function result.
// src: PC_PDB_2019 0x1410e53f0
template <>
template <>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<AvoidMemberFunc, OpNot> >::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextAvoidThreat>()->*kExpression.kExpression.pFunc)();
}
}   // namespace f4m_1410e53f0

// @f4 0x1410e54f0
namespace f4m_1410e54f0 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextAvoidThreat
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

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()> AvoidMemberFunc;

// Negates the search context member function's result.
// src: PC_PDB_2019 0x1410e54f0
template <>
template <>
CombatBehaviorUnaryExpression<AvoidMemberFunc, OpNot>::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextAvoidThreat>()->*kExpression.pFunc)();
}
}   // namespace f4m_1410e54f0

// @f4 0x1410e5600
namespace f4m_1410e5600 {
void FUN_1410e5620(void* apThis);

void* FUN_1410e5600(void* apThis)
{
	FUN_1410e5620(apThis);
	return apThis;
}
}   // namespace f4m_1410e5600

// @f4 0x1410e5620
namespace f4m_1410e5620 {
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
extern char DAT_142d69018;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_1410e5620(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d69018;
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
}   // namespace f4m_1410e5620

// @f4 0x1410e5710
namespace f4m_1410e5710 {
extern float DAT_145ac7a08; // the default weight

// A 0x10-byte record built in the buffer.
struct Record_1410e5710
{
    Record_1410e5710() : target(0xFFFFFFFF), weight(DAT_145ac7a08), unk0C(0) {}

    uint32_t unk00;  // 0x00
    uint32_t target; // 0x04
    float    weight; // 0x08
    uint32_t unk0C;  // 0x0C
};

struct Buffer_1410e5710;

// A reference to a record by its offset in the buffer.
struct RecordRef_1410e5710
{
    Buffer_1410e5710* buffer; // 0x00
    uint32_t          offset; // 0x08
};

// A growable byte buffer of records.
struct Buffer_1410e5710
{
    RecordRef_1410e5710 FUN_1410e5710();
    void                FUN_14086c050(uint32_t size); // makes room for size bytes

    uint8_t* data;  // 0x00
    uint32_t unk08;
    uint32_t used;  // 0x0C
};

// Appends a default record and returns a reference to it.
RecordRef_1410e5710 Buffer_1410e5710::FUN_1410e5710()
{
    uint32_t size = used + sizeof(Record_1410e5710);
    FUN_14086c050(size);
    RecordRef_1410e5710 ref;
    ref.buffer = this;
    ref.offset = used;
    used = size;
    new (data + ref.offset) Record_1410e5710();
    return ref;
}
}   // namespace f4m_1410e5710

// @f4 0x1410e5780
namespace f4m_1410e5780 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1410e7b80(uint64_t);

uint64_t FUN_1410e5780(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 8);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_1410e7b80((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 3;
    return arg2;
}
}   // namespace f4m_1410e5780

// @f4 0x1410e57e0
namespace f4m_1410e57e0 {
struct CombatBehaviorAvoidThreat
{
    uint64_t m_target;
    uint64_t m_threat;
    uint64_t m_behavior;
    uint32_t m_minDistance;
    uint32_t m_maxDistance;
    uint32_t m_minAngle;
    uint32_t m_maxAngle;
    uint32_t m_flags;
};

static inline void initAvoidThreat(CombatBehaviorAvoidThreat* p)
{
    p->m_minDistance = 0xff7fffffU;
    p->m_maxDistance = 0xff7fffffU;
    p->m_target = 0;
    (&p->m_minAngle)[0] = 0xff7fffffU;
    p->m_maxAngle = 0xff7fffffU;
    p->m_threat = 0;
    p->m_flags = 0;
    p->m_behavior = 0;
}

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    struct ObjectPtr
    {
        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    ObjectPtr FUN_1410e57e0();
};

extern "C" void FUN_14086c050(CombatBehaviorStack*, uint32_t);

CombatBehaviorStack::ObjectPtr CombatBehaviorStack::FUN_1410e57e0()
{
    uint32_t newSize = uiSize + 0x30;
    FUN_14086c050(this, newSize);
    uint32_t index = uiSize;
    ObjectPtr result;
    result.pStack = this;
    result.uiIndex = index;
    uiSize = newSize;
    CombatBehaviorAvoidThreat* p = (CombatBehaviorAvoidThreat*)(pBuffer + index);
    if (p)
    {
        initAvoidThreat(p);
    }
    return result;
}
}   // namespace f4m_1410e57e0

// @f4 0x1410e5860
namespace f4m_1410e5860 {
// FUN_1410e5860: appends a new 24-byte record to a byte buffer: makes room for it (FUN_14086c050), builds it in place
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
    RecordHandle FUN_1410e5860();
    void FUN_14086c050(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::FUN_1410e5860()
{
    uint32_t newSize = size + sizeof(Record);
    FUN_14086c050(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1410e5860

// @f4 0x1410e58c0
namespace f4m_1410e58c0 {
uint64_t FUN_1410effb0();
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1410e8750(uint64_t);

uint64_t FUN_1410e58c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1410effb0();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    FUN_1410e8750((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    return arg2;
}
}   // namespace f4m_1410e58c0

// @f4 0x1410e5930
namespace f4m_1410e5930 {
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

// Makes room for a CombatBehaviorDodgeThreat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDodgeThreat>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorDodgeThreat) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorDodgeThreat;
    return object;
}
}   // namespace f4m_1410e5930

// @f4 0x1410e59b0
namespace f4m_1410e59b0 {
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

// Makes room for a CombatBehaviorEvadeThreat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorEvadeThreat>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorEvadeThreat) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorEvadeThreat;
    return object;
}
}   // namespace f4m_1410e59b0

// @f4 0x1410e5a10
namespace f4m_1410e5a10 {
struct BufferRef_140855d30_1410e5a10;

struct Buffer_140855d30_1410e5a10
{
    void FUN_14086c050(uint32_t a_size);
    BufferRef_140855d30_1410e5a10 FUN_1410e5a10();

    char* data;          // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

struct BufferRef_140855d30_1410e5a10
{
    BufferRef_140855d30_1410e5a10(Buffer_140855d30_1410e5a10* a_buffer, uint32_t a_offset) : buffer(a_buffer), offset(a_offset) {}

    Buffer_140855d30_1410e5a10* buffer;  // 00
    uint32_t offset;           // 08
};

BufferRef_140855d30_1410e5a10 Buffer_140855d30_1410e5a10::FUN_1410e5a10()
{
    const uint32_t newSize = size + 8;
    FUN_14086c050(newSize);
    const uint32_t offset = size;
    BufferRef_140855d30_1410e5a10 result(this, offset);
    size = newSize;
    new (data + offset) void*(0);
    return result;
}
}   // namespace f4m_1410e5a10

// @f4 0x1410e5a60
namespace f4m_1410e5a60 {
struct Object;
struct Arg1;
struct Blob2;

struct Arg1;

struct Object
{
	Arg1 FUN_1410e5a60(unsigned __int64 auiArg2);
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

void FUN_14086c050(Object*, unsigned int);
void FUN_1410c6860(Blob2*, unsigned __int64);

Arg1 Object::FUN_1410e5a60(unsigned __int64 auiArg2)
{
	unsigned int v0 = this->uc + 8;
	FUN_14086c050(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob2* v2 = (Blob2*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	FUN_1410c6860(v2, auiArg2);
	}
	return kResult;
}
}   // namespace f4m_1410e5a60

// @f4 0x1410e5ad0
namespace f4m_1410e5ad0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = FUN_1410b6b10(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_1410e5ad0(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1410e5ad0

// @f4 0x1410e5ce0
namespace f4m_1410e5ce0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool FUN_140023740(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float FUN_1410b6b10(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    FUN_140023740(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = FUN_1410b6b10(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void FUN_1410e5ce0(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1410e5ce0
