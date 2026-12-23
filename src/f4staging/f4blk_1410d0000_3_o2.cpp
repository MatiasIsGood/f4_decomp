// src/f4staging/f4blk_1410d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x1410d3050
namespace f4m_1410d3050 {
// src: PC_PDB_2019 0x1410d3050

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x1410d3050
template <>
template <>
unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSScrapArrayAllocator>::Add<BSPointerHandle<TESObjectREFR>, float>(BSPointerHandle<TESObjectREFR> aP0, float aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<BSPointerHandle<TESObjectREFR>, float>));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR>, float>(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_1410d3050

// @f4 0x1410d30d0
namespace f4m_1410d30d0 {
struct RefCounted_1410d30d0 {
    virtual void unk00(uint32_t flags) = 0;
    uint32_t refCount;                    
};

struct CopyPart_1410d30d0 {
    uint64_t unk00;                       
    RefCounted_1410d30d0* owner;          
};

struct Element_1410d30d0 {
    uint32_t unk00;                       
    CopyPart_1410d30d0 part;              
    float unk18;                          
    float unk1c;                          
    float unk20;                          
    float unk24;                          
    float unk28;                          
};

struct Owner_1410d30d0 {
    BSTArrayHeapAllocator allocator;      
    BSTArrayBase base;                    
};

void FUN_1402f7bf0(CopyPart_1410d30d0* destination, const CopyPart_1410d30d0* source);

void FUN_1410d3e90(Owner_1410d30d0* owner, uint32_t index, uint32_t flag,
                   const Element_1410d30d0& first, const Element_1410d30d0& second,
                   float factor);

static inline void ReleaseOwner_1410d30d0(RefCounted_1410d30d0* owner)
{
    if (owner && _InterlockedDecrement(reinterpret_cast<long*>(&owner->refCount)) == 0)
        owner->unk00(1);
}

uint32_t FUN_1410d30d0(Owner_1410d30d0* array, Element_1410d30d0* firstElement,
                       Element_1410d30d0* secondElement, float factor)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 0x68);

    if (index != -1)
    {
        Element_1410d30d0 secondCopy;
        secondCopy.unk00 = secondElement->unk00;
        FUN_1402f7bf0(&secondCopy.part, &secondElement->part);
        secondCopy.unk18 = secondElement->unk18;
        secondCopy.unk1c = secondElement->unk1c;
        secondCopy.unk20 = secondElement->unk20;
        secondCopy.unk24 = secondElement->unk24;
        secondCopy.unk28 = secondElement->unk28;

        Element_1410d30d0 firstCopy;
        firstCopy.unk00 = firstElement->unk00;
        FUN_1402f7bf0(&firstCopy.part, &firstElement->part);
        firstCopy.unk18 = firstElement->unk18;
        firstCopy.unk1c = firstElement->unk1c;
        firstCopy.unk20 = firstElement->unk20;
        firstCopy.unk24 = firstElement->unk24;
        firstCopy.unk28 = firstElement->unk28;

        FUN_1410d3e90(array, index, 1, firstCopy, secondCopy, factor);
    }

    ReleaseOwner_1410d30d0(firstElement->part.owner);
    ReleaseOwner_1410d30d0(secondElement->part.owner);
    return index;
}
}   // namespace f4m_1410d30d0

// @f4 0x1410d3300
namespace f4m_1410d3300 {
// Fixed-size interned string used by the engine.  src: RTTI (??0BSFixedString@@QEAA@PEBD@Z)
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
};

// Conditional node produced by FUN_1410d3fe0; the debug name is stored at offset 8.
// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode...)
struct CombatBehaviorTreeConditionalNode {
    void* vtable;
    BSFixedString name;
};

// Engine helper that formats a buffer with a printf-style format string.  src: symbol ?FormatTextBuffer@@YAHPEAD_KPEBDZZ
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

void* FUN_1410d3fe0(void* object, bool flag);
void FUN_141b41fc0(BSFixedString* destination, const BSFixedString& source);
void FUN_141b41e60(BSFixedString* str);
void FUN_1410cb9e0(void* node, void* argument);
void FUN_1410c95a0(void* owner, const char* text, void* argument);

// CombatBehaviorTreeConditionalNode::Describe - builds the debug label for a conditional
// node and stores it on the node.  src: conditional-node RTTI and the "ConditionalNode - %s"
// string literal in the executable.
void* CombatBehaviorTreeConditionalNode__Describe(void* owner, const char* text, void* conditional, void* argument)
{
    void* node = FUN_1410d3fe0(conditional, false);

    char label[260];
    FormatTextBuffer(label, sizeof(label), "ConditionalNode - %s", text);

    auto* typedNode = reinterpret_cast<CombatBehaviorTreeConditionalNode*>(node);
    FUN_141b41fc0(&typedNode->name, BSFixedString(label));

    // The temporary string built above is released; it occupies the slot just past the label.
    FUN_141b41e60(reinterpret_cast<BSFixedString*>(label + 0x120));

    FUN_1410cb9e0(node, argument);
    FUN_1410c95a0(owner, text, argument);
    return owner;
}
}   // namespace f4m_1410d3300

// @f4 0x1410d33b0
namespace f4m_1410d33b0 {
void FUN_1410d33d0(void* apThis);

void* FUN_1410d33b0(void* apThis)
{
	FUN_1410d33d0(apThis);
	return apThis;
}
}   // namespace f4m_1410d33b0

// @f4 0x1410d34d0
namespace f4m_1410d34d0 {
// class key unknown (no RTTI)
class CombatBehaviorAcquireFurniture {
public:
    // CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireFurniture* FUN_1410d58b0();

    uint8_t data[0x40];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireFurniture>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireFurniture) + 3) & ~3u);
    FUN_14086c050(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireFurniture* object = reinterpret_cast<CombatBehaviorAcquireFurniture*>(buffer + handle.offset);
    if (object) {
        object->FUN_1410d58b0();
    }
    return handle;
}
}   // namespace f4m_1410d34d0

// @f4 0x1410d3610
namespace f4m_1410d3610 {
// class key unknown (no RTTI)
class CombatBehaviorAcquireItem {
public:
    // CombatBehaviorAcquireItem::CombatBehaviorAcquireItem  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireItem* FUN_1410d59a0();

    uint8_t data[0x48];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireItem) + 3) & ~3u);
    FUN_14086c050(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireItem* object = reinterpret_cast<CombatBehaviorAcquireItem*>(buffer + handle.offset);
    if (object) {
        object->FUN_1410d59a0();
    }
    return handle;
}
}   // namespace f4m_1410d3610

// @f4 0x1410d3760
namespace f4m_1410d3760 {
struct Object;
struct Arg1;
struct Arg3;
struct Blob3;
struct Arg4;

struct Arg1;

struct Object
{
	Arg1 FUN_1410d3760(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4);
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

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};

void FUN_14086c050(Object*, unsigned int);
void FUN_1410c6310(Blob3*, unsigned __int64, unsigned int, unsigned int);

Arg1 Object::FUN_1410d3760(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4)
{
	unsigned int v0 = this->uc + 0x18;
	FUN_14086c050(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob3* v2 = (Blob3*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	FUN_1410c6310(v2, auiArg2, apArg3->u0, apArg4->u0);
	}
	return kResult;
}
}   // namespace f4m_1410d3760

// @f4 0x1410d3850
namespace f4m_1410d3850 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_141b10fd0(uint64_t);
uint64_t FUN_141b10d00(uint64_t);

uint64_t FUN_1410d3850(uint64_t arg1, uint64_t arg2)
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
    FUN_141b10fd0((static_cast<uint64_t>(value3) + value7));
    FUN_141b10d00((static_cast<uint64_t>(value3) + value7) + 0x10);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace f4m_1410d3850

// @f4 0x1410d38c0
namespace f4m_1410d38c0 {
// class key unknown (no RTTI)
class CombatBehaviorFollowPath {
public:
    // CombatBehaviorFollowPath::CombatBehaviorFollowPath  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFollowPath* FUN_14116e6a0();

    uint8_t data[0x8];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorFollowPath>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFollowPath) + 3) & ~3u);
    FUN_14086c050(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorFollowPath* object = reinterpret_cast<CombatBehaviorFollowPath*>(buffer + handle.offset);
    if (object) {
        object->FUN_14116e6a0();
    }
    return handle;
}
}   // namespace f4m_1410d38c0

// @f4 0x1410d39b0
namespace f4m_1410d39b0 {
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

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    CombatBehaviorRepeat(float delay) : flags(3), delay(delay) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t flags;
    float delay;
    CombatTime startTime;
    CombatTime endTime;
};

// Makes room for a CombatBehaviorRepeat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorRepeat) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorRepeat(a1);
    return object;
}
}   // namespace f4m_1410d39b0

// @f4 0x1410d3a30
namespace f4m_1410d3a30 {
struct ByteBuffer;
struct FloatPairHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    char* bytes;
    uint32_t capacity;
    uint32_t size;

    FloatPairHandle FUN_1410d3a30();
};

struct FloatPair
{
    float first;
    float second;

    FloatPair(float firstValue, float secondValue)
        : first(firstValue), second(secondValue) {}
};

void FUN_14086c050(ByteBuffer* buffer, uint32_t requiredCapacity);

FloatPairHandle ByteBuffer::FUN_1410d3a30()
{
    const uint32_t newSize = size + sizeof(FloatPair);
    FUN_14086c050(this, newSize);
    const uint32_t offset = size;
    FloatPairHandle handle = { this, offset };
    size = newSize;
    new (bytes + offset) FloatPair(-FLT_MAX, -FLT_MAX);
    return handle;
}
}   // namespace f4m_1410d3a30

// @f4 0x1410d3a90
namespace f4m_1410d3a90 {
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
class CombatBehaviorContextAcquireObject {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct OpEquals {
    template<class T, class E, class V> static bool Apply(const E& arValue1, const V& arValue2);
};
// src: PC_PDB_2019 0x1410d3a90
template<>
bool OpEquals::Apply<unsigned int, CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool >(const CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>& arValue1, const bool& arValue2) {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*arValue1.Function)() == arValue2;
}
}   // namespace f4m_1410d3a90

// @f4 0x1410d3af0
namespace f4m_1410d3af0 {
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        bool operator<(const ObjectData& other) const { return fScore < other.fScore; }
    };
};

template<class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& value, const T& pivot) const { return value < pivot; }
};
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef CombatBehaviorFindObject::ObjectData ObjectData;
typedef ArrayQuickSortFunctor<ObjectData> ObjectOrder;

template <>
// src: PC_PDB_2019 0x1410d3af0
unsigned ArrayPartitionRecursive(BSTArray<ObjectData, BSTArrayHeapAllocator>& arArray,
                                 const ObjectOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ObjectData& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ObjectData)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1410d3af0

// @f4 0x1410d3c50
namespace f4m_1410d3c50 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1410d3af0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1410d3c50(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1410d3af0(range, items, low, high);
        if (split != 0) {
            FUN_1410d3c50(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1410d3c50

// @f4 0x1410d3d70
namespace f4m_1410d3d70 {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float FUN_1410b6a90(void* object, void* key);   // the value

// src: the function's name is not known. Returns FUN_1410b6a90(the subject's +8 object, *key) with a cleared second dword.
FloatResult FUN_1410d3d70(FloatResultSubject* subject, void* const* key)
{
    return FloatResult(FUN_1410b6a90(subject->object, *key));
}
}   // namespace f4m_1410d3d70

// @f4 0x1410d3da0
namespace f4m_1410d3da0 {
extern "C" {
    float FUN_1410b6b00(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* FUN_1410d3da0(TargetObject* self, void* param_rdx, void* param_r8) {
    float result_xmm0 = FUN_1410b6b00(param_rdx, param_r8);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_1410d3da0

// @f4 0x1410d3dd0
namespace f4m_1410d3dd0 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const T& a, const U& b) : first(a), second(b) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTTuple<RefHandle, float> Entry;

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410d3dd0
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<RefHandle, float>(
    unsigned aiStartIndex, unsigned aiCount, RefHandle aP0, float aP1)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0, aP1);
}
}   // namespace f4m_1410d3dd0

// @f4 0x1410d3f50
namespace f4m_1410d3f50 {
class AIProcess {};
struct MemoryManager;
struct StringEntry;
struct BehaviorNode;

typedef bool (AIProcess::*ProcessPredicate)() const;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d67128[];
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ConditionalNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    ProcessPredicate predicate;
    bool invert;
};

void FUN_1410cb900(ConditionalNode* node);

ConditionalNode* FUN_1410d3f50(const ProcessPredicate& predicate, bool invert)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ConditionalNode* node = static_cast<ConditionalNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ConditionalNode), 0, false));
    if (node)
    {
        FUN_1410cb900(node);
        node->dispatch = DAT_142d67128;
        const ProcessPredicate test = predicate;
        node->invert = invert;
        node->predicate = test;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d3f50

// @f4 0x1410d3fe0
namespace f4m_1410d3fe0 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d670c8;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool clear);
void FUN_1410cb900(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* FUN_1410d3fe0(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d670c8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d3fe0
