// src/f4staging/f4blk_141190000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <float.h>

// @f4 0x14119c030
namespace f4m_14119c030 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14119c030(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14119c030

// @f4 0x14119c0b0
namespace f4m_14119c0b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14119c0b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14119c0b0

// @f4 0x14119c140
namespace f4m_14119c140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14119c140(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14119c140

// @f4 0x14119c160
namespace f4m_14119c160 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14119c160(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14119c160

// @f4 0x14119c1b0
namespace f4m_14119c1b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14119c1b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14119c1b0

// @f4 0x14119c200
namespace f4m_14119c200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14119c200(ManagedObject* const& object)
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
}   // namespace f4m_14119c200

// @f4 0x14119c290
namespace f4m_14119c290 {
struct Reference_140853bf0;

struct Object_14119c290 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14119c290 handleRef;
};

struct PathSource_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14119c290* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14119c290 {
    Params_14119c290* params;
};

struct __declspec(align(16)) ReferenceHolder_14119c290 {
    Reference_14119c290* pointer;
};
void FUN_140023740(const uint32_t*,Reference_140853bf0**);
float FUN_1410b6b10(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_14119c290(const PathSource_14119c290* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14119c290(const Filter_14119c290* self, Reference_14119c290* reference)
{
    float distance = FUN_1410b6b10((Reference_140853bf0*)reference, PointsOrNull_14119c290(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14119c290
int FUN_14119c290(Filter_14119c290* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14119c290 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_14119c290* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14119c290(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14119c290

// @f4 0x14119c360
namespace f4m_14119c360 {
struct Reference_140853bf0;

struct Object_14119c360 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14119c360 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14119c360 handleRef;
};

struct PathSource_14119c360 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14119c360 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_14119c360* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_14119c360 {
    Params_14119c360* params;
};

struct __declspec(align(16)) ReferenceHolder_14119c360 {
    Reference_14119c360* pointer;
};
void FUN_140023740(const uint32_t*,Reference_140853bf0**);
float FUN_1410b6b10(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_14119c360(const PathSource_14119c360* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14119c360(const Filter_14119c360* self, Reference_14119c360* reference)
{
    float distance = FUN_1410b6b10((Reference_140853bf0*)reference, PointsOrNull_14119c360(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14119c360
int FUN_14119c360(Filter_14119c360* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14119c360 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_14119c360* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14119c360(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14119c360

// @f4 0x14119c640
namespace f4m_14119c640 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
class CombatBehaviorContextSearch {
public:
    unsigned int GetValue() const;
};

struct OpGreaterThan {};

template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class M, class V, class Op>
class CombatBehaviorBinaryExpression {
public:
    operator bool() const;

    M kFunction;
    V uiValue;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const> SearchFunc;

// src: PC_PDB_2019 0x14119c640
template <>
CombatBehaviorBinaryExpression<SearchFunc, unsigned int, OpGreaterThan>::operator bool() const {
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorContextSearch* pContext = kObject.GetObject<CombatBehaviorContextSearch>();
    unsigned int uiResult = (pContext->*kFunction.pFunction)();
    return uiResult > uiValue;
}
}   // namespace f4m_14119c640

// @f4 0x14119c6a0
namespace f4m_14119c6a0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextSearch {
public:
    unsigned int GetValue() const;
};

typedef unsigned int (CombatBehaviorContextSearch::*SearchFunc)() const;

template <class T, class F>
class CombatBehaviorBinaryExpression {
public:
    F pFunction;
    unsigned int uiValue;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        unsigned int uiResult = (pContext->*kFunction.pFunction)();
        return uiResult > kFunction.uiValue;
    }

    CombatBehaviorBinaryExpression<T, F> kFunction;
};

typedef CombatBehaviorBinaryExpression<CombatBehaviorContextSearch, SearchFunc> SearchExpr;

// src: PC_PDB_2019 0x14119c6a0
template <>
template <>
CombatBehaviorExpression<SearchExpr>::operator bool() const {
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorContextSearch* pContext = kObject.GetObject<CombatBehaviorContextSearch>();
    unsigned int uiResult = (pContext->*kFunction.pFunction)();
    return uiResult > kFunction.uiValue;
}
}   // namespace f4m_14119c6a0

// @f4 0x14119c700
namespace f4m_14119c700 {
struct Dispatcher
{
    uint8_t unknown000[0x128];
    uint8_t unknown128;
};

Dispatcher* FUN_1410c0ca0();

struct Object
{
    void (*callback)(void* argument);
};

void FUN_14119c700(Object* object)
{
    Dispatcher* dispatcher = FUN_1410c0ca0();
    if (dispatcher != NULL)
        object->callback(&dispatcher->unknown128);
    else
        object->callback(NULL);
}
}   // namespace f4m_14119c700

// @f4 0x14119c740
namespace f4m_14119c740 {
class CallbackInput;
class CallbackOther;

// src: reasoned layout from this function: a two-argument test callback first, a part at +8
struct PairCallbackOwner {
    bool (*test)(CallbackInput* input, CallbackOther* other);   // 00
    uint8_t part[8];                                             // 08
};

CallbackInput* FUN_1410c0bb0(PairCallbackOwner* owner);   // the first input
CallbackOther* FUN_1410c9860(void* part);                 // the second input

// src: the function's name is not known. Says whether the owner's callback fails for FUN_1410c0bb0(owner) and
// FUN_1410c9860(owner + 8).
bool FUN_14119c740(PairCallbackOwner* owner)
{
    CallbackInput* input = FUN_1410c0bb0(owner);
    CallbackOther* other = FUN_1410c9860(owner->part);
    return !owner->test(input, other);
}
}   // namespace f4m_14119c740

// @f4 0x14119c780
namespace f4m_14119c780 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextSearch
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

typedef CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()> SearchMemberFunc;

// Negates the search context member function result.
// src: PC_PDB_2019 0x14119c780
template <>
template <>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<SearchMemberFunc, OpNot> >::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextSearch>()->*kExpression.kExpression.pFunc)();
}
}   // namespace f4m_14119c780

// @f4 0x14119c7e0
namespace f4m_14119c7e0 {
uint64_t FUN_1410c0bb0();
uint64_t FUN_1410c9860(uint64_t);
typedef uint64_t (*HelperCallback14119c7e0_31)(uint64_t, uint64_t);

void FUN_14119c7e0(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_1410c0bb0();
    const uint64_t callResult2 = FUN_1410c9860(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<HelperCallback14119c7e0_31>(value3)(callResult1, callResult2);
    return;
}
}   // namespace f4m_14119c7e0

// @f4 0x14119c820
namespace f4m_14119c820 {
struct Dispatcher
{
    uint8_t unknown000[0x128];
    uint8_t unknown128;
};

Dispatcher* FUN_1410c0ca0();

struct Object
{
    void (*callback)(void* argument);
};

void FUN_14119c820(Object* object)
{
    Dispatcher* dispatcher = FUN_1410c0ca0();
    if (dispatcher != NULL)
        object->callback(&dispatcher->unknown128);
    else
        object->callback(NULL);
}
}   // namespace f4m_14119c820

// @f4 0x14119c8b0
namespace f4m_14119c8b0 {
class CallbackInput;
class CallbackOther;

// src: reasoned layout from this function: a two-argument test callback first, a part at +8
struct PairCallbackOwner {
    bool (*test)(CallbackInput* input, CallbackOther* other);   // 00
    uint8_t part[8];                                             // 08
};

CallbackInput* FUN_1410c0bb0(PairCallbackOwner* owner);   // the first input
CallbackOther* FUN_1410c9860(void* part);                 // the second input

// src: the function's name is not known. Says whether the owner's callback fails for FUN_1410c0bb0(owner) and
// FUN_1410c9860(owner + 8).
bool FUN_14119c8b0(PairCallbackOwner* owner)
{
    CallbackInput* input = FUN_1410c0bb0(owner);
    CallbackOther* other = FUN_1410c9860(owner->part);
    return !owner->test(input, other);
}
}   // namespace f4m_14119c8b0

// @f4 0x14119c8f0
namespace f4m_14119c8f0 {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextSearch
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

typedef CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()> SearchMemberFunc;

// Negates the search context member function's result.
// src: PC_PDB_2019 0x14119c8f0
template <>
template <>
CombatBehaviorUnaryExpression<SearchMemberFunc, OpNot>::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextSearch>()->*kExpression.pFunc)();
}
}   // namespace f4m_14119c8f0

// @f4 0x14119c950
namespace f4m_14119c950 {
class CombatBehaviorContextSearch {};
struct OpGreaterThan;

template <class Object, class Member>
class CombatBehaviorMemberFunc {
    Member function;
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const Left& left, const Right& right) : left(left), right(right) {}

private:
    Left left;
    Right right;
};

template <class Value>
class CombatBehaviorExpression {
public:
    explicit CombatBehaviorExpression(const Value& value) : value(value) {}

    template <class Right>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<Value, Right, OpGreaterThan> >
    operator>(const Right& arValue1);

private:
    Value value;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextSearch,
                                 unsigned (CombatBehaviorContextSearch::*)() const> SearchMember;
typedef CombatBehaviorBinaryExpression<SearchMember, unsigned, OpGreaterThan> SearchComparison;

// src: PC_PDB_2019 0x14119c950
template <>
template <>
CombatBehaviorExpression<SearchComparison>
CombatBehaviorExpression<SearchMember>::operator><unsigned>(const unsigned& arValue1)
{
    return CombatBehaviorExpression<SearchComparison>(SearchComparison(value, arValue1));
}
}   // namespace f4m_14119c950

// @f4 0x14119cc90
namespace f4m_14119cc90 {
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
    RangeStreamRef AppendEntry_14119cc90();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry_14119cc90()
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
}   // namespace f4m_14119cc90

// @f4 0x14119cd50
namespace f4m_14119cd50 {
struct Elem8_14119cd50 { uint64_t unk00_64; };

struct Iter_14119cd50 {
    void* arr;
    uint32_t off;
    Iter_14119cd50(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_14119cd50 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_14119cd50 FUN_14119cd50();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_14119cd50 Arr_14119cd50::FUN_14119cd50() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_14119cd50 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_14119cd50* p = reinterpret_cast<Elem8_14119cd50*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_14119cd50

// @f4 0x14119cda0
namespace f4m_14119cda0 {
struct BlockBuffer;

struct BlockRef {
    BlockBuffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(BlockBuffer* buffer, uint32_t size);
void FUN_1411a3870(void* slot, uint32_t value);

struct BlockBuffer {
    BlockRef FUN_14119cda0(const uint32_t* value);

    char* data;
    uint32_t capacity;
    uint32_t used;
};

// Appends an 8-byte entry built from value and returns a reference to it.
BlockRef BlockBuffer::FUN_14119cda0(const uint32_t* value) {
    uint32_t newUsed = used + 8;
    FUN_14086c050(this, newUsed);
    BlockRef ref;
    ref.buffer = this;
    ref.offset = used;
    used = newUsed;
    void* slot = data + ref.offset;
    if (slot) {
        FUN_1411a3870(slot, *value);
    }
    return ref;
}
}   // namespace f4m_14119cda0

// @f4 0x14119ce00
namespace f4m_14119ce00 {
struct Object;
struct Arg1;
struct Blob2;

struct Arg1;

struct Object
{
	Arg1 FUN_14119ce00();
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

inline void* operator new(unsigned __int64, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct Inner_Blob2
{
	Inner_Blob2() { u0 = 0; }
	unsigned __int64 u0;
};

struct Blob2
{
	Blob2() { u8 = 0; uc = 0xff7fffff; u10 = 0xff7fffff; }
	Inner_Blob2 kInner;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1 Object::FUN_14119ce00()
{
	unsigned int v0 = this->uc + 0x18;
	FUN_14086c050(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob2* v2 = (Blob2*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
		new (v2) Blob2;
	return kResult;
}
}   // namespace f4m_14119ce00

// @f4 0x14119ce60
namespace f4m_14119ce60 {
// src: reasoned name (appends a value to the value array and returns a cursor).

extern "C" void FUN_14086c050(void* array, uint32_t capacity);
extern "C" void FUN_1410c5060(void* value, float range);
extern "C" float DAT_142c5fdb0;

struct ValueRef
{
    void* m_pArray;  // 0x00
    int32_t m_index; // 0x08
    int32_t m_pad0c;
};

struct ValueArray
{
    uint8_t* m_pData;   // 0x00
    uint32_t m_capacity; // 0x08
    uint32_t m_count;    // 0x0c
};

struct Value
{
    float m_min;   // 0x00
    float m_max;   // 0x04
    void* m_pNext; // 0x08
};

ValueRef* FUN_14119ce60(ValueArray* self, ValueRef* result)
{
    uint32_t capacity = self->m_count + 0x10;
    FUN_14086c050(self, capacity);
    uint32_t index = self->m_count;
    self->m_count = capacity;
    result->m_pArray = self;
    result->m_index = index;

    Value* value = (Value*)(self->m_pData + index);
    if (value)
    {
        FUN_1410c5060(value, DAT_142c5fdb0);
        value->m_pNext = 0;
    }
    return result;
}
}   // namespace f4m_14119ce60

// @f4 0x14119cec0
namespace f4m_14119cec0 {
struct Pool_14119cec0
{
    uint8_t* data;      
    uint32_t unk08;
    uint32_t used;      
};

struct Result_14119cec0
{
    Pool_14119cec0* pool;   
    uint32_t offset;        
};

struct Allocator_14119cec0
{
    void* unk00;
    void* context;      
};

void FUN_14086c050(Pool_14119cec0* pool, uint32_t newUsed);
void FUN_1410c5060(void* entry, float value);

Result_14119cec0* FUN_14119cec0(Pool_14119cec0* pool, Result_14119cec0* result, Allocator_14119cec0* allocator)
{
    uint32_t oldUsed = pool->used;
    uint32_t newUsed = oldUsed + 0x10;

    FUN_14086c050(pool, newUsed);

    uint32_t offset = pool->used;
    pool->used = newUsed;

    result->pool = pool;
    result->offset = offset;

    uint8_t* entry = pool->data + offset;
    if (entry != 0)
    {
        float value = ((float (*)(void*))allocator->unk00)(allocator->context);
        FUN_1410c5060(entry, value);
        *(uint64_t*)(entry + 8) = 0;
    }

    return result;
}
}   // namespace f4m_14119cec0

// @f4 0x14119cf30
namespace f4m_14119cf30 {
// Appends a 0x90-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset)
// to the new record and default-constructs it in place (FUN_1411a3a10, skipped for a null address like a placement
// new). Real names unknown.

struct Record14119cf30
{
    void FUN_1411a3a10();   // constructor

    char data[0x90];
};

struct ByteBuffer14119cf30;

struct RecordRef14119cf30
{
    ByteBuffer14119cf30* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer14119cf30
{
    RecordRef14119cf30 Append();
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef14119cf30 ByteBuffer14119cf30::Append()
{
    uint32_t newSize = size + sizeof(Record14119cf30);
    FUN_14086c050(newSize);
    RecordRef14119cf30 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record14119cf30* record = (Record14119cf30*)(data + ref.offset);
    if (record)
        record->FUN_1411a3a10();
    return ref;
}
}   // namespace f4m_14119cf30

// @f4 0x14119cf80
namespace f4m_14119cf80 {
// Appends a 0x90-byte record to the byte buffer: makes room (FUN_14086c050), returns a reference (buffer, offset)
// to the new record and constructs it in place from `value` (FUN_1411a3930, skipped for a null address like a
// placement new). Real names unknown.

struct Record14119cf80
{
    void FUN_1411a3930(uint32_t value);   // constructor

    char data[0x90];
};

struct ByteBuffer14119cf80;

struct RecordRef14119cf80
{
    ByteBuffer14119cf80* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer14119cf80
{
    RecordRef14119cf80 Append(const uint32_t& value);
    void FUN_14086c050(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef14119cf80 ByteBuffer14119cf80::Append(const uint32_t& value)
{
    uint32_t newSize = size + sizeof(Record14119cf80);
    FUN_14086c050(newSize);
    RecordRef14119cf80 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record14119cf80* record = (Record14119cf80*)(data + ref.offset);
    if (record)
        record->FUN_1411a3930(value);
    return ref;
}
}   // namespace f4m_14119cf80

// @f4 0x14119cff0
namespace f4m_14119cff0 {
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

// A behavior that takes cover while searching.  src: RTTI (name); layout src: reasoned
class CombatBehaviorSearchTakeCover {
public:
    CombatBehaviorSearchTakeCover() : first(0), second(0), third(0), fourth(0), fifth(0), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    void* first;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    float startTime;
    float endTime;
};

// Makes room for a CombatBehaviorSearchTakeCover on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSearchTakeCover>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSearchTakeCover) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSearchTakeCover;
    return object;
}
}   // namespace f4m_14119cff0
