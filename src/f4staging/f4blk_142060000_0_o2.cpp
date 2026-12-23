// src/f4staging/f4blk_142060000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142060270
namespace f4m_142060270 {
// src: PC_PDB_2019 0x142060270
extern uint8_t DAT_142eaf400[];
extern uint8_t DAT_142eaf930[];
void FUN_142086d60(void* traits, void* obj);

struct NsObj
{
    uint8_t pad[0x18];
    volatile uint64_t field18;
};

struct Traits
{
    uint8_t pad[0x20];
    volatile uint32_t refCount;   // 0x20
    uint8_t pad24[0x5c];          // to 0x80
    NsObj* Ns;                    // 0x80
};

struct Instance
{
    volatile uint64_t vptr;        // 0
    volatile uint64_t field8;      // 8
    uint8_t pad10[0x10];           // 0x10..0x1f
    volatile uint32_t field20;     // 0x20
    uint8_t pad24[4];
    volatile uint64_t pTraits;     // 0x28
    volatile uint64_t field30;     // 0x30
    volatile uint64_t field38;     // 0x38
    Instance(Traits& t);
};

Instance::Instance(Traits& t)
{
    NsObj* ns = t.Ns;
    uint64_t v8 = ns->field18;
    this->field20 = 1;
    this->vptr = (uint64_t)DAT_142eaf400;
    this->field8 = v8;
    this->pTraits = (uint64_t)&t;
    uint32_t r = t.refCount;
    ++r;
    r &= 0x8fbfffff;
    t.refCount = r;
    this->field30 = 0;
    this->field38 = 0;
    this->vptr = (uint64_t)DAT_142eaf930;
    FUN_142086d60(&t, this);
}
}   // namespace f4m_142060270

// @f4 0x1420602e0
namespace f4m_1420602e0 {
// src: PC_PDB_2019 0x1420602e0 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::AS3::IntervalTimer::IntervalTimer(const Value& function, unsigned delay, bool timeout) (symbols file)

extern uint8_t DAT_142d274a0[];     // Scaleform::RefCountImplCore::`vftable'
extern uint8_t DAT_142eb39a0[];     // Scaleform::GFx::AS3::IntervalTimer::`vftable'

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Scaleform::RefCountImplCore: the reference count starts at 1.
struct RefCountImplCore1420602e0
{
    const void* vt;
    volatile int RefCount;

    RefCountImplCore1420602e0() : vt(DAT_142d274a0), RefCount(1) {}
    ~RefCountImplCore1420602e0();
};

// Scaleform::GFx::ASIntervalTimerIntf (RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem>)
struct ASIntervalTimerIntf1420602e0 : RefCountImplCore1420602e0
{
    ASIntervalTimerIntf1420602e0() { vt = DAT_142eb39a0; }
};

struct WeakProxy1420602e0
{
    int RefCount;
    void AddRef() { ++RefCount; }
};

struct ASStringNode1420602e0
{
    uint8_t pad00[0x18];
    uint32_t RefCount;
    void AddRef() { ++RefCount; }
};

struct GASRefCountBase1420602e0
{
    uint8_t pad00[0x20];
    uint32_t RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; }
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kMethodInd = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    struct VStr
    {
        void* _1;
        void* _2;
    };

    uint32_t Flags;
    WeakProxy1420602e0* pWeakProxy;
    VStr VS;

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kMethodInd; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            pWeakProxy->AddRef();
        else
            AddRefInternal();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            ((ASStringNode1420602e0*)VS._1)->AddRef();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            if (VS._1)
                ((GASRefCountBase1420602e0*)VS._1)->AddRef();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            if (VS._2)
                ((GASRefCountBase1420602e0*)VS._2)->AddRef();
            break;
        default:
            break;
        }
    }
};

// SPtr<Instances::fl_utils::Timer>; Init() sets it to null.
struct SPtr1420602e0
{
    void* pObject;
    void Init() { pObject = 0; }
};

// ArrayLH<T>; Init() leaves it empty with no storage.
template<class T>
struct ArrayLH1420602e0
{
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    void Init() { Data = 0; Size = 0; Capacity = 0; }
};

class IntervalTimer : public ASIntervalTimerIntf1420602e0
{
public:
    IntervalTimer(const Value& function, unsigned delay, bool timeout);

    Value Function;                     // 0x10
    SPtr1420602e0 TimerObj;             // 0x30
    ArrayLH1420602e0<Value> Params;     // 0x38
    unsigned CurrentCount;              // 0x50
    unsigned RepeatCount;               // 0x54
    unsigned Interval;                  // 0x58 (microseconds)
    uint64_t InvokeTime;                // 0x60
    int Id;                             // 0x68
    bool Active;                        // 0x6c
    bool Timeout;                       // 0x6d
};

// Copies the callback (taking a reference on it), clears the timer object and the
// argument list, and stores the delay in microseconds.
IntervalTimer::IntervalTimer(const Value& function, unsigned delay, bool timeout)
{
    Function.Flags = function.Flags;
    Function.pWeakProxy = function.pWeakProxy;
    Function.VS = function.VS;
    if (function.IsRefCounted())
        function.AddRef();
    TimerObj.Init();
    Params.Init();
    CurrentCount = 0;
    RepeatCount = 0;
    Interval = delay * 1000;
    InvokeTime = 0;
    Id = 0;
    Active = true;
    Timeout = timeout;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420602e0

// @f4 0x1420603c0
namespace f4m_1420603c0 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    volatile int m10; // +0x10
    uint8_t pad14[0x4];
    void* volatile m18; // +0x18
    uint8_t pad20[0x10];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
    int m68; // +0x68
    uint8_t m6c;
    uint8_t m6c_hi; // +0x6c
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eb39a0[];

Object* FUN_1420603c0(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, int apArg5)
{
    apArg1->m0 = DAT_142d274a0;
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142eb39a0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m30)[0] = apArg2;
    if (apArg2 != 0)
    {
        apArg2->m20 = (apArg2->m20 + 1) & 0x8fbfffff;
    }
    apArg1->m38 = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m48)[0] = 0;
    apArg1->m54 = apArg5;
    apArg1->m50 = apArg4;
    apArg1->m58 = apArg3 * 0x3e8;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m6c = 0x1; apArg1->m6c_hi = 0x0;
    return apArg1;
}
}   // namespace f4m_1420603c0

// @f4 0x142060430
namespace f4m_142060430 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_142060430(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_142060430

// @f4 0x142060440
namespace f4m_142060440 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_142060440(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_142060440

// @f4 0x142060450
namespace f4m_142060450 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_142060450(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_142060450

// @f4 0x142060460
namespace f4m_142060460 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_142060460(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_142060460

// @f4 0x142060470
namespace f4m_142060470 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_142060470(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_142060470

// @f4 0x142060480
namespace f4m_142060480 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_142060480(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_142060480

// @f4 0x142060490
namespace f4m_142060490 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_142060490(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_142060490

// @f4 0x1420604a0
namespace f4m_1420604a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1420604a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1420604a0

// @f4 0x1420604b0
namespace f4m_1420604b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1420604b0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1420604b0

// @f4 0x1420604c0
namespace f4m_1420604c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1420604c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1420604c0

// @f4 0x1420604d0
namespace f4m_1420604d0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_1420604d0(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_1420604d0

// @f4 0x1420604f0
namespace f4m_1420604f0 {
// One stored pair: a pointer and a signed value.  src: reasoned name
struct ValuePair {
    void* m_ptr;      // +0x00
    int64_t m_value;  // +0x08
};

// Stores the pair and returns the object.  src: reasoned name
ValuePair* MakeValuePair(ValuePair* self, void* ptr, int32_t value)
{
    self->m_ptr = ptr;
    self->m_value = value;
    return self;
}
}   // namespace f4m_1420604f0

// @f4 0x142060500
namespace f4m_142060500 {
struct RefCounted_142060500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;   
};

struct FlaggedObject_142060500 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;    
};

struct Pair_142060500 {
    RefCounted_142060500* first;  
    FlaggedObject_142060500* second; 
};

Pair_142060500* FUN_142060500(Pair_142060500* dest, const Pair_142060500* src)
{
    RefCounted_142060500* first = src->first;
    dest->first = first;
    ++first->refCount;

    FlaggedObject_142060500* second = src->second;
    dest->second = second;
    if (second != 0) {
        uint32_t flags = second->flags + 1;
        second->flags = flags & 0x8fbfffff;
    }

    return dest;
}
}   // namespace f4m_142060500

// @f4 0x142060530
namespace f4m_142060530 {
struct RefCountedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;   
};

struct FlaggedObject_142060530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int flags;       
};

struct Pair_142060530
{
    RefCountedObject* first;
    FlaggedObject_142060530* second;
};

Pair_142060530* FUN_142060530(Pair_142060530* result, RefCountedObject** source, FlaggedObject_142060530* flagSource)
{
    RefCountedObject* first = *source;
    result->first = first;
    ++first->refCount;

    result->second = flagSource;
    if (flagSource != 0) {
        int flags = flagSource->flags + 1;
        flagSource->flags = flags & 0x8fbfffff;
    }

    return result;
}
}   // namespace f4m_142060530

// @f4 0x142060560
namespace f4m_142060560 {
struct RefCounted_142060560 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;   
};

struct FlaggedObject_142060560 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;    
};

struct Pair_142060560 {
    RefCounted_142060560* first;  
    FlaggedObject_142060560* second; 
};

Pair_142060560* FUN_142060560(Pair_142060560* dest, const Pair_142060560* src)
{
    RefCounted_142060560* first = src->first;
    dest->first = first;
    ++first->refCount;

    FlaggedObject_142060560* second = src->second;
    dest->second = second;
    if (second != 0) {
        uint32_t flags = second->flags + 1;
        second->flags = flags & 0x8fbfffff;
    }

    return dest;
}
}   // namespace f4m_142060560

// @f4 0x142060590
namespace f4m_142060590 {
struct RefCountedObject_142060590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;   
};

struct FlaggedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int flags;       
};

struct Pair_142060590
{
    RefCountedObject_142060590* first;
    FlaggedObject* second;
};

Pair_142060590* FUN_142060590(Pair_142060590* result, RefCountedObject_142060590** source, FlaggedObject* flagSource)
{
    RefCountedObject_142060590* first = *source;
    result->first = first;
    ++first->refCount;

    result->second = flagSource;
    if (flagSource != 0) {
        int flags = flagSource->flags + 1;
        flagSource->flags = flags & 0x8fbfffff;
    }

    return result;
}
}   // namespace f4m_142060590

// @f4 0x1420605c0
namespace f4m_1420605c0 {
// src: reasoned - stores a byte with its high bit set and returns its address.
unsigned char* StoreByteWithHighBit(unsigned char* output, unsigned char value)
{
    *output = value | 0x80;
    return output;
}
}   // namespace f4m_1420605c0

// @f4 0x1420605d0
namespace f4m_1420605d0 {
struct FUN_1420605d0_Src {
    uint32_t unk00;
    void* unk08;
};

struct FUN_1420605d0_Ref {
    uint8_t unk00[0x8];
    uint32_t unk08;
};

extern "C" FUN_1420605d0_Src* FUN_1420605d0(FUN_1420605d0_Src* self, FUN_1420605d0_Src* src)
{
    self->unk00 = src->unk00;
    void* ptr = src->unk08;
    if (ptr != nullptr)
    {
        FUN_1420605d0_Ref* ref = reinterpret_cast<FUN_1420605d0_Ref*>(ptr);
        ++ref->unk08;
    }
    ptr = src->unk08;
    self->unk08 = ptr;
    return self;
}
}   // namespace f4m_1420605d0

// @f4 0x1420605f0
namespace f4m_1420605f0 {
struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};


Object* FUN_1420605f0(Object* apThis)
{
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1420605f0

// @f4 0x142060600
namespace f4m_142060600 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	char pad10[0x10];
	unsigned int u20;
};
extern void* DAT_142eaf3a0[];

Object* FUN_142060600(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u8 = 0;
	apThis->pVtable = DAT_142eaf3a0;
	return apThis;
}
}   // namespace f4m_142060600

// @f4 0x142060620
namespace f4m_142060620 {
extern const char DAT_142c4bb83[];
extern char DAT_142eb0d88[];
extern char DAT_142eb1fd0[];
extern void* DAT_146577eb0;

extern "C" void FUN_142122cc0(void*, const char*);
void FUN_142122ec0(void*);
extern "C" void FUN_142123730(void*, const void*);
extern "C" void FUN_1420d19b0(void*, void*);
extern "C" void FUN_14210ec90(void*);
extern "C" void FUN_14206fae0(void*, void*);
extern "C" void FUN_1420c9f50(void*, uint64_t);

typedef void (*FreeFunc)(void*, void*);
typedef void* (*AllocFunc)(void*, void*, int64_t, void*);

struct HeapVtable
{
    void* operations[12];
    FreeFunc freeFunc;
    void* allocAligned;
    AllocFunc allocFunc;
    __forceinline HeapVtable(const HeapVtable& rhs_) : freeFunc(rhs_.freeFunc), allocAligned(rhs_.allocAligned), allocFunc((&rhs_.allocFunc)[0]) { memcpy(operations, rhs_.operations, sizeof(operations)); }
    HeapVtable() {}
};

struct LocalString
{
    uintptr_t data;

    __forceinline explicit LocalString(const char* text)
    {
        FUN_142122cc0(this, text);
    }
};

struct StringRefData
{
    uint64_t length;
    volatile long refCount;
    ~StringRefData() throw() {}
};

struct ByteArray
{
    uint8_t pad0[0x48];
    unsigned int size;
    uint8_t pad4c[0x4];
    void* data;
};

struct ArrayData
{
    void* data;
    uint64_t size;
};

struct ArrayPOD
{
    uint64_t data;
    int64_t size;
    uint64_t capacity;
};

struct LoadQueueEntry
{
    void* vtable;
    uint64_t field8;
    uint32_t field10;
    int method;
    uintptr_t string18;
    uint32_t field20;
    uint16_t field24;
    uint64_t mLoader;
    uint64_t mURLLoader;
    uint64_t mURLRequest;
    uint64_t mBytes;
    uint8_t loadingBytes;
    void* volatile NotifyLoadInitCInterface;
    volatile bool FirstExec;

    LoadQueueEntry* FUN_142060620(ByteArray* bytes, void* loader, int method);
};

LoadQueueEntry* LoadQueueEntry::FUN_142060620(ByteArray* bytes, void* loader, int method)
{
    LoadQueueEntry* entry = this;
    {
        const LocalString& name = LocalString(DAT_142c4bb83);

        ((void**)entry)[0] = (void*)&DAT_142eb0d88;
        FUN_142122ec0(&entry->string18);

        
        {
          uint32_t flag;
          uintptr_t flagExpr = (name.data & ~(uintptr_t)3) + 0xc;
          if (flagExpr == 0)
              flag = 1u;
          else
              flag = 0u;
          entry->method = method;
          entry->field8 = 0;
          entry->field10 = flag;
        }
        auto* fieldPtr1 = &entry->string18;
        FUN_142123730(fieldPtr1, &name);

        __declspec(align(16)) StringRefData* refData = reinterpret_cast<StringRefData*>(name.data & ~(uintptr_t)3);
        (&entry->field20)[0] = 0xffffffffu;
        (&entry->field24)[0] = 0;
        if ((_InterlockedDecrement(&refData->refCount)) == 0)
        {
            HeapVtable* heapVtable = *(HeapVtable**)DAT_146577eb0;
            heapVtable->freeFunc(DAT_146577eb0, refData);
        }
    }

    ((void**)entry)[0] = (void*)&DAT_142eb1fd0;
    uint64_t* loaderSlot = &entry->mLoader;
    loaderSlot[0] = 0;
    (&entry->mURLLoader)[0] = 0;
    (&entry->mURLRequest)[0] = 0;
    (&entry->mBytes)[0] = 0;
    (&entry->loadingBytes)[0] = 1;
    entry->NotifyLoadInitCInterface = 0;
    FUN_1420d19b0(loaderSlot, loader);

    entry->FirstExec = true;
    void* notify = entry->NotifyLoadInitCInterface;
    if (notify)
        FUN_14210ec90(notify);
    entry->NotifyLoadInitCInterface = 0;

    int allocType = 2;
    HeapVtable* heapVtable = *(HeapVtable**)DAT_146577eb0;
    void* allocated;
    allocated = heapVtable->allocFunc(DAT_146577eb0, entry, 0x18, &allocType);
    if (allocated)
    {
        ArrayPOD* pod = (ArrayPOD*)allocated;
        pod->data = 0;
        pod->size = 0;
        pod->capacity = 0;
    }
    else
    {
        allocated = 0;
    }
    auto* fieldPtr2 = &entry->mBytes;
    FUN_14206fae0(fieldPtr2, allocated);

    FUN_1420c9f50((void*)entry->mBytes, bytes->size);
    ArrayData* array = (ArrayData*)entry->mBytes;
    memcpy(array->data, bytes->data, array->size);
    return entry;
}
}   // namespace f4m_142060620

// @f4 0x142060780
namespace f4m_142060780 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
    void* m8;
    int m10;
    int m14;
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned int m20;
    unsigned char m24;
    unsigned char m25;
    uint8_t pad26[0x2];
    unsigned char m28;
    uint8_t pad29[0x7];
    void* m30;
    void* m38;
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    unsigned char m58;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(Object4*);
};

struct Object6
{
    void* m0;
};

struct StackObj40
{
    void* m0;
};

extern Object5* DAT_146577eb0;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142eb0d88[];
extern unsigned char DAT_142eb1fd0[];
void* FUN_1420d19b0(Object6*, void*);
void* FUN_1420d1cb0(void*, void*);
void* FUN_14210ec90(void*);
void* FUN_142122cc0(void*, void*);
void* FUN_142122ec0(void*);
void* FUN_142123730(void*, void*);
Object* FUN_1421c7600(void*, void*, void*, int);

void* FUN_142060780(Object3* apArg1, void* apArg2, void* apArg3, int apArg4, unsigned char apArg5)
{
    StackObj40 tmp;
    void* value2;
    if (apArg2 != 0)
    {
        Object* result = (Object*)(FUN_1421c7600(apArg2, apArg2, apArg3, apArg4));
        value2 = result->m0->m0;
    }
    else
    {
        value2 = DAT_142c4bb83;
    }
    FUN_142122cc0(&tmp, value2);
    apArg1->m0 = DAT_142eb0d88;
    FUN_142122ec0(&apArg1->m18);
    int zero = 0;
    unsigned __int64 val = ((unsigned __int64)tmp.m0 & 0xfffffffffffffffcULL) + 0xc;
    apArg1->m10 = (val == 0) ? 1 : zero;
    apArg1->m14 = apArg4;
    apArg1->m8 = (void *)(zero);
    FUN_142123730(&apArg1->m18, &tmp);
    apArg1->m20 = 0xffffffff;
    apArg1->m24 = apArg5;
    apArg1->m25 = 0;
    Object4* sub = (Object4*)(((unsigned __int64)tmp.m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    apArg1->m0 = DAT_142eb1fd0;
    Object6* sub2 = (Object6*)&apArg1->m28;
    sub2->m0 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 1;
    apArg1->m50 = 0;
    FUN_1420d19b0(sub2, apArg3);
    FUN_1420d1cb0(&apArg1->m38, apArg2);
    (&apArg1->m58)[0] = 1;
    void* rcx = apArg1->m50;
    if (rcx != 0)
    {
        FUN_14210ec90(rcx);
    }
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_142060780

// @f4 0x1420608b0
namespace f4m_1420608b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    uint8_t pad26[0x2];
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(Object4*);
};

struct Object6
{
    void* m0; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
};


extern Object5* DAT_146577eb0;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142eb0d88[];
extern unsigned char DAT_142eb1fd0[];
void* FUN_1420d1c30(Object6*, void*);
void* FUN_1420d1cb0(void*, void*);
void* FUN_14210ec90(void*);
void* FUN_142122cc0(void*, void*);
void* FUN_142122ec0(void*);
void* FUN_142123730(void*, void*);
Object* FUN_1421c7600(void*, void*, void*, int);

void* FUN_1420608b0(Object3* apArg1, void* apArg2, void* apArg3, int apArg4, unsigned char apArg5)
{
    StackObj40 tmp;
    void* value2;
    if (apArg2 != 0)
    {
        Object* result = (Object*)(FUN_1421c7600(apArg2, apArg2, apArg3, apArg4));
        value2 = result->m0->m0;
    }
    else
    {
        value2 = DAT_142c4bb83;
    }
    FUN_142122cc0(&tmp, value2);
    apArg1->m0 = DAT_142eb0d88;
    FUN_142122ec0(&apArg1->m18);
    apArg1->m14 = apArg4;
    apArg1->m8 = 0;
    apArg1->m10 = 4;
    FUN_142123730(&apArg1->m18, &tmp);
    apArg1->m20 = 0xffffffff;
    apArg1->m24 = apArg5;
    apArg1->m25 = 0;
    Object4* sub = (Object4*)(((unsigned __int64)tmp.m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    (&apArg1->m0)[0] = DAT_142eb1fd0;
    apArg1->m28 = 0;
    Object6* sub2 = (Object6*)&apArg1->m30;
    sub2->m0 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 1;
    apArg1->m50 = 0;
    FUN_1420d1c30(sub2, apArg3);
    FUN_1420d1cb0(&apArg1->m38, apArg2);
    (&apArg1->m58)[0] = 1;
    if (apArg1->m50 != 0)
    {
        FUN_14210ec90(apArg1->m50);
    }
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_1420608b0

// @f4 0x1420609c0
namespace f4m_1420609c0 {
struct TaggedTarget {
    uint8_t unk00[0xc];
    uint32_t value;
};

struct TaggedKey {
    uintptr_t bits;

    TaggedTarget* Target() const { return reinterpret_cast<TaggedTarget*>(bits & ~static_cast<uintptr_t>(3)); }
};

struct KeyHolder {
    uint64_t unk00;
};

void FUN_142122ec0(KeyHolder* holder);
void FUN_142123730(KeyHolder* holder, const TaggedKey* key);

extern const void* const DAT_142eb0d88[];

// A keyed slot: remembers the key, a mode (4 when forced, otherwise whether the key has no target) and an index.
struct KeyedSlot {
    const void* const* vtable;
    uint64_t unk08;
    uint32_t mode;
    uint32_t index;
    KeyHolder key;
    int32_t position;
    bool enabled;
    bool active;
};

KeyedSlot* FUN_1420609c0(KeyedSlot* slot, const TaggedKey* key, uint32_t index, bool forced, bool enabled) {
    slot->vtable = DAT_142eb0d88;
    FUN_142122ec0(&slot->key);
    slot->mode = forced ? 4 : (&key->Target()->value == 0);
    slot->index = index;
    slot->unk08 = 0;
    FUN_142123730(&slot->key, key);
    slot->enabled = enabled;
    slot->position = -1;
    slot->active = false;
    return slot;
}
}   // namespace f4m_1420609c0

// @f4 0x142060b70
namespace f4m_142060b70 {
extern "C" void FUN_1421281b0(void* self);

struct Src_142060b70 {
    void* ptr;
    uint32_t unk08;
    uint32_t pad0c;
};

extern "C" Src_142060b70* FUN_142060b70(Src_142060b70* self, Src_142060b70* src)
{
    void* p = src->ptr;
    if (p != nullptr) {
        FUN_1421281b0(p);
    }
    self->ptr = src->ptr;
    self->unk08 = src->unk08;
    return self;
}
}   // namespace f4m_142060b70

// @f4 0x142060bb0
namespace f4m_142060bb0 {
struct Self
{
    void*    m_pField0;
    uint32_t m_uField8;
};

extern "C" void FUN_1421281b0(void* p);

Self* FUN_142060bb0(Self* self, void* a2)
{
    if (a2)
        FUN_1421281b0(a2);
    self->m_pField0 = a2;
    uint32_t* p = &self->m_uField8;
    *p = 1;
    return self;
}
}   // namespace f4m_142060bb0

// @f4 0x142060bf0
namespace f4m_142060bf0 {
struct ScaleformString
{
    uintptr_t taggedData;
};

void FUN_142122aa0(ScaleformString* destination, const ScaleformString* source);

struct TextBinding
{
    uint32_t id;
    ScaleformString name;
    ScaleformString value;

    TextBinding* FUN_142060bf0(uint32_t bindingId, const ScaleformString& bindingName,
                              const ScaleformString& bindingValue);
};

TextBinding* TextBinding::FUN_142060bf0(uint32_t bindingId, const ScaleformString& bindingName,
                                      const ScaleformString& bindingValue)
{
    id = bindingId;
    FUN_142122aa0(&name, &bindingName);
    FUN_142122aa0(&value, &bindingValue);
    return this;
}
}   // namespace f4m_142060bf0

// @f4 0x142060c50
namespace f4m_142060c50 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142060c50(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_142060c50(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_142060c50

// @f4 0x142060cd0
namespace f4m_142060cd0 {
// src: PC_PDB_2019 0x142060cd0
void FUN_142080360(void* a, void* b, void* c);
void FUN_142080460(void* a, void* b, void* c);

struct ArrayPOD
{
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
};

struct MethodInfo
{
    uint64_t MaxOpStackSize;
    ArrayPOD OpCode;
    ArrayPOD Except;
    MethodInfo(const MethodInfo& that);
};

MethodInfo::MethodInfo(const MethodInfo& that)
{
    this->MaxOpStackSize = that.MaxOpStackSize;
    ArrayPOD* dst = &this->OpCode;
    dst->f0 = 0;
    dst->f8 = 0;
    dst->f10 = 0;
    FUN_142080460(dst, (void*)that.OpCode.f0, (void*)that.OpCode.f8);
    dst = &this->Except;
    dst->f0 = 0;
    dst->f8 = 0;
    dst->f10 = 0;
    FUN_142080360(dst, (void*)that.Except.f0, (void*)that.Except.f8);
}
}   // namespace f4m_142060cd0

// @f4 0x142060e60
namespace f4m_142060e60 {
struct MovieRoot;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned char vf6();
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object5
{
    uint8_t pad0[0x40];
    Object6* m40;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object7* vf10(int, int);
};

struct Object7
{
    void* m0;
    void* m8;
};

struct Object8
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x2f40];
    int m2f80;
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eaff70[];
extern unsigned char DAT_142eaff90[];
extern unsigned char DAT_142eb2020[];
extern unsigned char DAT_142eb2218[];
extern unsigned char DAT_142eb2230[];
extern "C" void* DAT_14205fa60(void*);
void* FUN_14000a800(void*, uint64_t, int, void* (*)(void*));
void* FUN_142063980(void*, void*);
void* FUN_142108f30(void*, MovieRoot*);
void* FUN_142109790(void*, void*);
void* FUN_14210ebf0(void*);

struct MovieRoot
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    Object5* m10;
    void* m18;
    volatile unsigned char m20;
    uint8_t pad21[0x7];
    void* m28;
    int m30;
    unsigned char m34;
    uint8_t pad35[0x3];
    void* m38;
    Object4* m40;
    void* m48;
    unsigned char m50;
    uint8_t pad51[0x7];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    uint8_t pad68[0x10];
    void* m78;
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    void* me8;
    void* mf0;
    void* mf8;
    void* m100;
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    void* m128;
    int m130;
    uint8_t pad134[0x4];
    void* m138;
    int m140;
    uint8_t pad144[0x4];
    void* m148;
    void* m150;
    void* m158;
    unsigned char m160;
    uint8_t pad161[0x217];
    int m378;
    uint8_t pad37c[0x4];
    void* m380;
    void* m388;
    void* m390;
    void* m398;
    unsigned char m3a0;
    uint8_t pad3a1[0xbf];
    unsigned char m460;
    unsigned char m461;
    uint8_t pad462[0x6];
    void* m468;
    unsigned char m470;
    uint8_t pad471[0x7];
    void* m478;
    unsigned char m480;
    uint8_t pad481[0x7];
    void* m488;
    unsigned char m490;
    uint8_t pad491[0x7];
    void* m498;
    unsigned char m4a0;

    MovieRoot* FUN_142060e60(Object3* memContext, Object8* pmovie, Object2* pas);
};

MovieRoot* MovieRoot::FUN_142060e60(Object3* memContext, Object8* pmovie, Object2* pas)
{
    MovieRoot& self = *this;
    self.m0 = DAT_142d274a0;
    self.m0 = DAT_142eaff90;
    self.m8 = 1;
    self.m10 = 0;
    if (pas)
    {
        FUN_14210ebf0(pas);
    }
    self.m18 = pas;
    self.m20 = pas->vf6();
    (&self.m30)[0] = 0;
    (&self.m34)[0] = 0;
    (&self.m0)[0] = DAT_142eb2020;
    self.m28 = DAT_142eb2218;
    self.m38 = DAT_142eb2230;
    if (memContext != 0)
    {
        FUN_14210ebf0(memContext);
    }
    (&self.m40)[0] = (Object4*)memContext;
    self.m48 = 0;
    self.m50 = 1;
    self.m58 = 0;
    self.m60 = 0;
    self.m78 = 0;
    void* value4 = memContext->m10;
    self.m90 = 0;
    self.m98 = 0;
    self.m88 = 0;
    self.ma8 = 0;
    self.mb0 = 0;
    self.ma0 = 0;
    self.mc0 = 0;
    self.mc8 = 0;
    self.mb8 = 0;
    self.md8 = 0;
    self.me0 = 0;
    self.md0 = 0;
    self.mf0 = 0;
    self.mf8 = 0;
    self.me8 = 0;
    self.m108 = 0;
    self.m110 = 0;
    self.m100 = 0;
    self.m120 = 0;
    self.m128 = 0;
    self.m118 = 0;
    (&self.m148)[0] = value4;
    self.m130 = 1;
    self.m138 = 0;
    self.m140 = 0;
    self.m150 = 0;
    (&self.m158)[0] = 0;
    FUN_142063980(&self.m160, self.m40->m18);
    self.m380 = 0;
    (&self.m388)[0] = 0;
    auto* fieldPtr1 = &self.m390;
    (fieldPtr1)[0] = 0;
    self.m398 = 0;
    FUN_14000a800(&self.m3a0, 0xc, 0x10, DAT_14205fa60);
    self.m460 = 0;
    self.m468 = 0;
    self.m470 = 0;
    self.m478 = 0;
    self.m480 = 1;
    self.m488 = 0;
    self.m490 = 1;
    self.m498 = 0;
    (&self.m4a0)[0] = 1;
    self.m378 = 0;
    self.m10 = (Object5*)pmovie;
    FUN_142108f30(pmovie, this);
    Object7* result7 = (Object7*)(self.m10->m40->vf10(0x10, 0));
    Object7* value9;
    if (result7 != 0)
    {
        result7->m8 = pmovie;
        (&result7->m0)[0] = DAT_142eaff70;
        value9 = result7;
    }
    else
    {
        value9 = 0;
    }
    pmovie->m38 = value9;
    FUN_142109790(pmovie, &self.m38);
    self.m80 = 0;
    pmovie->m2f80 &= -0x20800001;
    (*(decltype(pmovie->m2f80)*)((char*)pmovie + 0x2f80)) |= 0x10400000;
    self.m461 = 0;
    return this;
}
}   // namespace f4m_142060e60
