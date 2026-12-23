// src/f4staging/f4blk_142920000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x142928090
namespace f4m_142928090 {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured>*, BSTEventSink<BSSysMonFrameCaptured>*>: tells whether two items are the same.
struct BSTEventSinkBSSysMonFrameCapturedEqualFunctor {
    bool operator()(const BSTEventSinkBSSysMonFrameCaptured* a, const BSTEventSinkBSSysMonFrameCaptured* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSTEventSinkBSSysMonFrameCapturedPtrArray& array, BSTEventSinkBSSysMonFrameCaptured*& key, uint32_t start, BSTEventSinkBSSysMonFrameCapturedEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSSysMonFrameCaptured**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142928090

// @f4 0x1429280e0
namespace f4m_1429280e0 {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSSysMonFrameCapturedPtrArray& array, BSTEventSinkBSSysMonFrameCaptured*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSSysMonFrameCaptured**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1429280e0

// @f4 0x142928130
namespace f4m_142928130 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

// BSResource::REntryCache<...>::ForEach calls the stateful-object visitor with the cache and the functor.
extern "C" void FUN_1429281e0(void* apCache, const void* apFunctor);

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }
};

class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {};

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class TType, class TCArgs>
class Entry;

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor);
};

typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
    DAP,
    64> NodeCacheTraits;

// The visitor's argument: the functor the caller passed.
struct Functor142928130;

// src: PC_PDB_2019 0x142928130
template <>
template <>
void REntryCache<NodeCacheTraits>::ForEach<Functor142928130>(const Functor142928130& arFunctor)
{
    SpinBackoff spinCount;
    uint32_t expected = Ctrl.Value & 0x7fffffffU;
    uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
    while (prev != expected) {
        if (static_cast<int32_t>(prev) < 0) {
            spinCount.Wait();
            expected = Ctrl.Value;
        } else {
            expected = prev;
        }
        expected &= 0x7fffffffU;
        prev = Ctrl.CompareExchange(expected, expected + 1);
    }
    FUN_1429281e0(this, &arFunctor);
    Ctrl.Decrement();
}

} // namespace BSResource
}   // namespace f4m_142928130

// @f4 0x1429281e0
namespace f4m_1429281e0 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_1429281e0(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_1429281e0(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_1429281e0(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void FUN_140195840(void* extra, StatefulObject* object);
uint32_t FUN_142928f60(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4100;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_1429281e0(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4100 && TryAcquire_1429281e0(object)) {
            StatefulObject* current = objects->data[i];
            FUN_140195840(context->extra, current);
            result = FUN_142928f60(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_1429281e0

// @f4 0x1429282d0
namespace f4m_1429282d0 {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured>*, BSTEventSink<BSSysMonFrameCaptured>*>: tells whether two items are the same.
struct BSTEventSinkBSSysMonFrameCapturedEqualFunctor {
    bool operator()(const BSTEventSinkBSSysMonFrameCaptured* a, const BSTEventSinkBSSysMonFrameCaptured* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSSysMonFrameCapturedPtrArray& array, BSTEventSinkBSSysMonFrameCaptured*& key, BSTEventSinkBSSysMonFrameCapturedEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSSysMonFrameCaptured**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1429282d0

// @f4 0x142928330
namespace f4m_142928330 {
// Array of object pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void** items() { return (void**)data; }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == item)
                index = i;
        }
        return index;
    }

    bool FUN_142928330(void* const& item);
};

// True when the pointer is in the array.
bool PointerArray::FUN_142928330(void* const& item)
{
    return Find(item) != 0xffffffff;
}
}   // namespace f4m_142928330

// @f4 0x142928390
namespace f4m_142928390 {
namespace BSVisit {
    enum BSVisitControl {
        BSVisitControl_Continue = 0,
        BSVisitControl_Stop = 1
    };
}

struct Block64 {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

struct BSSystemMonitor {
    Block64 b00, b40, b80, bc0;
    uint64_t f100, f108;
    uint64_t uiTriangles;
    uint64_t uiVertices;
    uint32_t uiGeometries;
};

struct BSTriShapeData {
    Block64 b00, b40, b80, bc0, b100;
    uint64_t f140, f148, f150, f158;
    uint32_t uiNumVertices;
    uint16_t usNumTriangles;
};

class NiNode;

class BSGeometry {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual BSTriShapeData* IsTriShape();
};

class NiAVObject {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual BSGeometry* IsGeometry();
};

class NiNode : public NiAVObject {
public:
    Block64 b08, b48, b88, bc8;
    uint64_t f108, f110, f118, f120;
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usCount;

    uint16_t GetArrayCount() const { return usCount; }
    NiAVObject* GetAt(uint32_t auiIndex) const { return ppChildren[auiIndex]; }
};

struct GeometryStatsVisitor {
    BSSystemMonitor* pMonitor;

    BSVisit::BSVisitControl operator()(BSGeometry* apGeom) const {
        if (BSTriShapeData* pTri = apGeom->IsTriShape()) {
            pMonitor->uiTriangles += pTri->usNumTriangles;
            pMonitor->uiVertices += pTri->uiNumVertices;
            ++pMonitor->uiGeometries;
        }
        return BSVisit::BSVisitControl_Continue;
    }
};

BSVisit::BSVisitControl FUN_142928390(NiAVObject* apAVObject, const GeometryStatsVisitor& visitor)
{
    BSVisit::BSVisitControl result = BSVisit::BSVisitControl_Continue;
    if (apAVObject) {
        if (BSGeometry* pGeom = apAVObject->IsGeometry()) {
            result = visitor(pGeom);
        } else if (NiNode* pNode = apAVObject->IsNode()) {
            uint32_t uiCount = pNode->GetArrayCount();
            for (uint32_t i = 0; i < uiCount; ++i) {
                if (result == BSVisit::BSVisitControl_Stop) {
                    break;
                }
                result = FUN_142928390(pNode->GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142928390

// @f4 0x142928470
namespace f4m_142928470 {
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

HeapArray* FUN_142928470(HeapArray* array)
{
    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    return array;
}
}   // namespace f4m_142928470

// @f4 0x1429284b0
namespace f4m_1429284b0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1429284B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1429284B0();
};

// Starts unlocked with empty lists.
LockedLists1429284B0::LockedLists1429284B0() : flag(false)
{
}
}   // namespace f4m_1429284b0

// @f4 0x142928550
namespace f4m_142928550 {
void FUN_142928570(void* apThis);

void* FUN_142928550(void* apThis)
{
	FUN_142928570(apThis);
	return apThis;
}
}   // namespace f4m_142928550

// @f4 0x142928570
namespace f4m_142928570 {
namespace BSCoreUtils {
struct StackTrace {
    unsigned count;
    void* frames[64];
    StackTrace() : count(0) {}
};
}
enum MEM_CONTEXT : int;
class BSSystemMonitorMessageMemOps {
public:
    class MemOp {
        enum TYPE : int;
        BSCoreUtils::StackTrace StackTrace;
        unsigned __int64 uiAddress, uiSize;
        TYPE eType;
        MEM_CONTEXT eContext;
    public:
        MemOp() : uiAddress(0), uiSize(0), eType(TYPE(0)), eContext(MEM_CONTEXT(2)) {}
    };
};

extern void FUN_142929220(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    __declspec(align(64)) T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    __declspec(align(128)) Queue Queued;
    Queue Free;
    ObjQueueBase();
};
typedef PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> PointerQueue;

// src: PC_PDB_2019 0x142928570
template <> ObjQueueBase<PointerQueue, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 1024; ++i)
        FUN_142929220(&Free, &ObjectA[i]);
}
}
}   // namespace f4m_142928570

// @f4 0x142928750
namespace f4m_142928750 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* FUN_142928750();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_142928750()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace f4m_142928750

// @f4 0x142928880
namespace f4m_142928880 {
class BSSystemMonitorMessage
{
public:
    BSSystemMonitorMessage(unsigned int auiType, unsigned int auiSize) { Size = auiSize; Type = auiType; Version = 1; }
    unsigned int Version;
    unsigned int Size;
    unsigned int Type;
};

class BSSystemMonitorMessageModelInfoSendPacket : public BSSystemMonitorMessage
{
public:
    struct ModelInfo
    {
        ModelInfo() : uiC(0), uiD(0), uiE(0), uiF(0) { memset(Name, 0, sizeof(Name)); }
        char Name[0x100];
        struct A { A() : a(0) {} unsigned __int64 a; } uiA;
        struct B { B() : b(0) {} unsigned int b; } uiB;
        unsigned __int64 uiC;
        unsigned __int64 uiD;
        unsigned __int64 uiE;
        unsigned int uiF;
    };

    BSSystemMonitorMessageModelInfoSendPacket();

    unsigned int NumInfo;
    ModelInfo InfoA[64];
};

// src: PC_PDB_2019 0x142928880
BSSystemMonitorMessageModelInfoSendPacket::BSSystemMonitorMessageModelInfoSendPacket()
    : BSSystemMonitorMessage(0x27, sizeof(BSSystemMonitorMessageModelInfoSendPacket)), NumInfo(0)
{
}
}   // namespace f4m_142928880

// @f4 0x142928910
namespace f4m_142928910 {
struct Message_142928910 {
    uint32_t kind;     // 00
    uint32_t flags;    // 04
    uint32_t code;     // 08
    char pad0c[4];
    void* sender;      // 10
    size_t size;       // 18
    char data[0x1000]; // 20
};

// Builds a kind-1 message (flags 0x1020, code 0x2a) from the sender and up to 4 KB of data.
Message_142928910* FUN_142928910(Message_142928910* message, void* sender, const void* data, size_t size)
{
    message->sender = sender;
    message->flags = 0x1020;
    message->code = 0x2A;
    message->kind = 1;
    message->size = size;
    memcpy_s(message->data, 0x1000, data, size);
    return message;
}
}   // namespace f4m_142928910

// @f4 0x1429289b0
namespace f4m_1429289b0 {
// src: PC_PDB_2019 0x1429289b0 (declaration types; members are read and written at byte offsets)
// BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket(void) (symbols file)

// BSSystemMonitorMessage: version, packet size and message type.
struct BSSystemMonitorMessage1429289b0
{
    uint32_t version;
    uint32_t size;
    uint32_t type;

    BSSystemMonitorMessage1429289b0(uint32_t a_size, uint32_t a_type) : size(a_size), type(a_type)
    {
        version = 1;
    }
};

template<class T>
struct Zeroed1429289b0
{
    T value;

    Zeroed1429289b0() : value(0) {}
};

// src: RTTI
class BSSystemMonitorMessageTextureInfoSendPacket : public BSSystemMonitorMessage1429289b0
{
public:
    // src: RTTI
    struct TextureInfo
    {
        char name[0x100];           // 0x000
        char format[8];             // 0x100
        uint64_t unk108;            // 0x108
        Zeroed1429289b0<uint32_t> unk110;   // 0x110
        uint64_t unk118;            // 0x118
        uint64_t unk120;            // 0x120
        uint32_t unk128;            // 0x128
        uint32_t unk12C;            // 0x12C
        uint32_t unk130;            // 0x130
        uint32_t unk134;            // 0x134
        uint16_t unk138;            // 0x138
        uint64_t unk140;            // 0x140

        TextureInfo() :
            unk108(0), unk118(0), unk120(0),
            unk128(0), unk12C(0), unk130(0), unk134(0), unk138(0), unk140(0)
        {
            memset(format, 0, sizeof(format));
            memset(name, 0, sizeof(name));
        }
    };

    BSSystemMonitorMessageTextureInfoSendPacket();

    uint32_t count;                 // 0x0C
    TextureInfo textures[64];       // 0x10
};

BSSystemMonitorMessageTextureInfoSendPacket::BSSystemMonitorMessageTextureInfoSendPacket() :
    BSSystemMonitorMessage1429289b0((uint32_t)sizeof(BSSystemMonitorMessageTextureInfoSendPacket), 0x23),
    count(0)
{
}
}   // namespace f4m_1429289b0

// @f4 0x142928a50
namespace f4m_142928a50 {
namespace BSCoreUtils {

// Captured return addresses: the frame count is followed by the frame array.  src: PC_PDB_2019 layout (520 bytes)
struct StackTrace {
    StackTrace() { uiFrameCount = 0; }

    uint32_t uiFrameCount;
    uint32_t uiPadding;
    void* apFrames[64];
};

} // namespace BSCoreUtils

// Execution context recorded with a memory operation.  src: PC_PDB_2019
enum MEM_CONTEXT : int {
    MEM_CONTEXT_None = 0
};

extern "C" {

// Frame count used when capturing a stack trace.  src: data reference in the original
extern uint32_t DAT_143845970;

__declspec(dllimport) unsigned short RtlCaptureStackBackTrace(
    unsigned long FramesToSkip,
    unsigned long FramesToCapture,
    void** BackTrace,
    unsigned long* BackTraceHash);

} // extern "C"

namespace BSSystemMonitorMessageMemOps {

// One recorded memory operation.  src: PC_PDB_2019 layout (544 bytes)
class MemOp {
public:
    enum TYPE : int {
        TYPE_None = 0
    };

    MemOp(TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext);

    BSCoreUtils::StackTrace StackTrace;
    unsigned __int64 uiAddress;
    unsigned __int64 uiSize;
    TYPE eType;
    MEM_CONTEXT eContext;
};

} // namespace BSSystemMonitorMessageMemOps

// src: PC_PDB_2019 0x142928a50
BSSystemMonitorMessageMemOps::MemOp::MemOp(
    TYPE aeType,
    unsigned __int64 auiAddress,
    unsigned __int64 auiSize,
    MEM_CONTEXT aeContext)
{
    uiAddress = auiAddress;
    uiSize = auiSize;
    eType = aeType;
    eContext = aeContext;
    StackTrace.uiFrameCount = RtlCaptureStackBackTrace(4, DAT_143845970, StackTrace.apFrames, 0);
}
}   // namespace f4m_142928a50

// @f4 0x142928ae0
namespace f4m_142928ae0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141b15980(ConstructedObject* object);

extern const char DAT_1430a1c00;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_142928ae0(ConstructedObject* object)
{
    FUN_141b15980(object);
    object->vtable = &DAT_1430a1c00;
    return object;
}
}   // namespace f4m_142928ae0

// @f4 0x142928b10
namespace f4m_142928b10 {
struct Object_142928b10 {
    char data[0x100];  // 000
    void* a;           // 100
    uint32_t b;        // 108
    char pad10c[4];
    void* c;           // 110
    void* d;           // 118
    void* e;           // 120
    uint32_t f;        // 128
};

// Constructs the object: clears the fields after the 256-byte block, then the block.
Object_142928b10* FUN_142928b10(Object_142928b10* object)
{
    object->a = 0;
    object->b = 0;
    object->c = 0;
    object->d = 0;
    object->e = 0;
    object->f = 0;
    memset(object->data, 0, sizeof(object->data));
    return object;
}
}   // namespace f4m_142928b10

// @f4 0x142928b70
namespace f4m_142928b70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_1430a1be8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142928b70();
};
// Base class constructor.
void FUN_141b15980(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142928b70()
{
    FUN_141b15980(this);
    vftable = DAT_1430a1be8;
    return this;
}
}   // namespace f4m_142928b70

// @f4 0x142928bb0
namespace f4m_142928bb0 {
struct ShaderGroup {
    __forceinline ShaderGroup()
        : unk108(0), unk110(0), unk118(0), unk120(0), unk128(0), unk130(0), unk138(0), unk140(0) {}

    uint64_t unk108;
    uint32_t unk110;
    uint32_t pad114;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint16_t unk138;
    uint8_t pad13a[6];
    uint64_t unk140;
};

struct ShaderState {
    __forceinline ShaderState() {
        unk100 = 0;
        memset(buffer, 0, sizeof(buffer));
    }

    ShaderState* FUN_142928bb0();

    uint8_t buffer[0x100];
    uint64_t unk100;
    ShaderGroup group;
};

// Constructs the state in place.
ShaderState* ShaderState::FUN_142928bb0() {
    this->ShaderState::ShaderState();
    return this;
}
}   // namespace f4m_142928bb0

// @f4 0x142928c30
namespace f4m_142928c30 {
struct BSTEventSinkBSSysMonFrameCaptured;  // BSTEventSink<BSSysMonFrameCaptured>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSSysMonFrameCaptured>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSysMonFrameCapturedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142928c30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSSysMonFrameCapturedPtrArray::FUN_142928c30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142928c30

// @f4 0x142928c90
namespace f4m_142928c90 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_142928c90(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_142928c90

// @f4 0x142928d90
namespace f4m_142928d90 {
// FUN_142928d90: copies a fixed-size named record into another instance and returns the destination.
// The 256-byte name buffer is copied with strcpy_s; the remaining scalar fields are copied by value.

struct NamedRecord {
    char name[0x100];
    uint32_t idLow;
    uint32_t idHigh;
    int32_t tag;
    uint64_t a;
    uint64_t b;
    int32_t c;
    int32_t d;
    int32_t e;
};

NamedRecord* FUN_142928d90(NamedRecord* dst, const NamedRecord* src) {
    strcpy_s(dst->name, sizeof(dst->name), src->name);
    dst->tag = src->tag;
    uint64_t id = ((uint64_t)src->idHigh << 32) | src->idLow;
    dst->idLow = (uint32_t)id;
    dst->idHigh = (uint32_t)(id >> 32);
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->e = src->e;
    return dst;
}
}   // namespace f4m_142928d90

// @f4 0x142928e30
namespace f4m_142928e30 {
namespace BSResource
{
    // Hashed file name and extension of a resource path.
    struct FileID
    {
        unsigned int file;
        unsigned int ext;
    };

    // FileID plus the hashed directory. Member names follow the modding community's headers.
    struct ID : FileID
    {
        // The game copies an ID the same way wherever it assigns one: the directory hash first, then file and
        // extension together as one 64-bit value.
        ID& operator=(const ID& aOther)
        {
            dir = aOther.dir;
            // Q14: the 64-bit round trip is written out because the game's code packs and unpacks the two
            // hashes like this; a plain member-wise copy compiles to two 32-bit moves instead.
            unsigned __int64 fileAndExt = (static_cast<unsigned __int64>(aOther.ext) << 32) | aOther.file;
            file = static_cast<unsigned int>(fileAndExt);
            ext = static_cast<unsigned int>(fileAndExt >> 32);
            return *this;
        }

        unsigned int dir;
    };
}

class BSSystemMonitorMessageTextureInfoSendPacket
{
public:
    struct TextureInfo
    {
        const TextureInfo& operator=(const TextureInfo& arOther);

        char Name[256];
        char Format[8];
        BSResource::ID ResourceId;
        __int64 MemorySize;
        __int64 TotalSize;
        unsigned int Height;
        unsigned int Width;
        unsigned int ArrayCount;
        unsigned int MipCount;
        unsigned short MinLOD;
        __int64 RefCount;
    };
};

// src: PC_PDB_2019 0x142928e30
const BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo& BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo::operator=(const TextureInfo& arOther)
{
    strcpy_s(Name, arOther.Name);
    strcpy_s(Format, arOther.Format);
    ResourceId = arOther.ResourceId;
    MemorySize = arOther.MemorySize;
    TotalSize = arOther.TotalSize;
    Height = arOther.Height;
    Width = arOther.Width;
    ArrayCount = arOther.ArrayCount;
    MipCount = arOther.MipCount;
    MinLOD = arOther.MinLOD;
    RefCount = arOther.RefCount;
    return *this;
}
}   // namespace f4m_142928e30

// @f4 0x142928f60
namespace f4m_142928f60 {
// src: PC_PDB_2019 0x142928f60

extern "C" const char* FUN_141b41fe0(const BSFixedString* pName);
extern "C" void FUN_142926b30(void* pMonitor, void* pPacket);
extern "C" void FUN_142928390(void* pNode, void* pFunctor);
extern "C" void FUN_142936d38(void* pDest, int iValue, unsigned int uiSize);

struct BSResourceID
{
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;    // 0x04
    unsigned int uiDir;    // 0x08
};

struct NiTransform
{
    float m_fRotate[9];      // 0x00
    float m_fTranslate[3];   // 0x24
    float m_fScale;          // 0x30
};

class NiNode
{
public:
    virtual void Unk00();       // 0x00
    virtual void DeleteThis();  // 0x08

    long m_uiRefCount;          // 0x08
    char m_pad0C[4];            // 0x0C
    BSFixedString m_kName;      // 0x10
    char m_pad18[0x24];         // 0x18
    NiTransform m_kLocal;       // 0x3C
};

struct BSModelDBEntry
{
    char m_pad00[0x20];         // 0x00
    NiNode* m_pObject;          // 0x20
};

struct BSModelDBHandle
{
    BSModelDBEntry* pEntry;     // 0x00
};

// src: PDB 1.10.155
struct BSSystemMonitorModelInfo
{
    char Name[0x100];                   // 0x000
    BSResourceID ResourceId;            // 0x100
    unsigned __int64 VertexCount;       // 0x110
    unsigned __int64 TriangleCount;     // 0x118
    unsigned int GeometryCount;         // 0x120
    float Scale;                        // 0x124
    unsigned int RefCount;              // 0x128
};

// src: PDB 1.10.155
struct BSSystemMonitorModelInfoSendPacket
{
    void* pUnk00;                               // 0x00
    unsigned int unk08;                         // 0x08
    unsigned int NumInfo;                       // 0x0C
    BSSystemMonitorModelInfo Info[64];          // 0x10
};

struct ModelInfoFunctor
{
    BSSystemMonitorModelInfo* pInfo;    // 0x00
};

struct SendModelInfoFunctor
{
    void* Monitor;                                  // 0x00
    BSSystemMonitorModelInfoSendPacket* PacketMessage;   // 0x08

    int operator()(const BSResourceID& arId, const BSModelDBHandle& aHandle);
};

int SendModelInfoFunctor::operator()(const BSResourceID& arId, const BSModelDBHandle& aHandle)
{
    NiNode* model = aHandle.pEntry->m_pObject;
    if ( model )
        _InterlockedIncrement(&model->m_uiRefCount);

    BSSystemMonitorModelInfo info;
    info.ResourceId.uiFile = 0;
    info.ResourceId.uiExt = 0;
    info.ResourceId.uiDir = 0;
    info.VertexCount = 0;
    info.TriangleCount = 0;
    info.GeometryCount = 0;
    info.Scale = 0.0f;
    info.RefCount = 0;
    FUN_142936d38(info.Name, 0, sizeof(info.Name));

    strcpy_s(info.Name, sizeof(info.Name), FUN_141b41fe0(&model->m_kName));

    // the model resource id travels as one 64-bit file id plus its directory
    info.ResourceId.uiDir = arId.uiDir;
    unsigned __int64 fileId = (static_cast<unsigned __int64>(arId.uiExt) << 32) | arId.uiFile;
    info.ResourceId.uiFile = static_cast<unsigned int>(fileId);
    info.ResourceId.uiExt = static_cast<unsigned int>(fileId >> 32);
    info.Scale = model->m_kLocal.m_fScale;
    info.RefCount = model->m_uiRefCount;

    ModelInfoFunctor acc;
    acc.pInfo = &info;
    FUN_142928390(model, &acc);

    BSSystemMonitorModelInfoSendPacket* packet = this->PacketMessage;
    BSSystemMonitorModelInfo* pInfo = &packet->Info[packet->NumInfo];
    strcpy_s(pInfo->Name, sizeof(pInfo->Name), info.Name);
    pInfo->ResourceId.uiDir = info.ResourceId.uiDir;
    unsigned __int64 recordId = (static_cast<unsigned __int64>(info.ResourceId.uiExt) << 32) | info.ResourceId.uiFile;
    pInfo->ResourceId.uiFile = static_cast<unsigned int>(recordId);
    pInfo->ResourceId.uiExt = static_cast<unsigned int>(recordId >> 32);
    pInfo->VertexCount = info.VertexCount;
    pInfo->TriangleCount = info.TriangleCount;
    pInfo->GeometryCount = info.GeometryCount;
    pInfo->Scale = info.Scale;
    pInfo->RefCount = info.RefCount;
    ++packet->NumInfo;

    if ( this->PacketMessage->NumInfo == 64 )
    {
        FUN_142926b30(this->Monitor, this->PacketMessage);
        this->PacketMessage->NumInfo = 0;
    }

    if ( _InterlockedDecrement(&model->m_uiRefCount) == 0 )
        model->DeleteThis();

    return 1;
}
}   // namespace f4m_142928f60
