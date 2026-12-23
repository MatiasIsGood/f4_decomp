// src/f4staging/f4blk_1420d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <math.h>

// @f4 0x1420dc020
namespace f4m_1420dc020 {
extern "C" void FUN_1420dc170(void* self, uint64_t index);

struct FUN_1420dc020_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* FUN_1420dc020(FUN_1420dc020_Struct* self)
{
    uint64_t index = self->unk08 >> 6;
    if (index >= self->unk10) {
        FUN_1420dc170(self, index);
    }
    uint64_t offset = (self->unk08 & 0x3F) * 0x88;
    return reinterpret_cast<uint8_t*>(self->unk20[index]) + offset;
}
}   // namespace f4m_1420dc020

// @f4 0x1420dc070
namespace f4m_1420dc070 {
// src: PC_PDB_2019 0x1420dc070 (declaration types; members are read and written at byte offsets)

struct Page1420dc070
{
    uint8_t* pStart;
    uint8_t* pEnd;
    uint8_t* pFree;
};

struct LinearHeap1420dc070
{
    uint8_t pad0[0x18];
    Page1420dc070* pLastPage;
};

void FUN_1420dc0f0(uint8_t*, uint64_t);

uint8_t* FUN_1420dc070(uint8_t* self, uint64_t size)
{
    LinearHeap1420dc070* h = (LinearHeap1420dc070*)self;
    if (h->pLastPage->pEnd - h->pLastPage->pFree >= (int64_t)size) {
        h->pLastPage[0].pFree = h->pLastPage->pFree + size;
        return h->pLastPage->pFree - size;
    }
    if (h->pLastPage->pFree == h->pLastPage->pStart) {
        if (h->pLastPage->pEnd - h->pLastPage->pFree < (int64_t)size) {
            FUN_1420dc0f0(self, size);
        }
        h->pLastPage->pFree += size;
        return h->pLastPage->pStart;
    }
    return 0;
}
}   // namespace f4m_1420dc070

// @f4 0x1420dc0f0
namespace f4m_1420dc0f0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual uint64_t unknown050(uint64_t size, uint64_t alignment);
    virtual void unknown058();
    virtual void unknown060(uint64_t oldPointer);
};

struct BufferRange
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct BufferOwner
{
    VirtualObject* unknown000;
    uint64_t unknown008;
    uint8_t unknown010[8];
    BufferRange* unknown018;
};

void FUN_1420dc0f0(BufferOwner* object, uint64_t size)
{
    uint64_t oldPointer = object->unknown018->unknown000;
    if (oldPointer != 0)
        object->unknown000->unknown060(oldPointer);

    uint64_t granularity = object->unknown008;
    uint64_t aligned = ((size + granularity - 1) / granularity) * granularity;
    uint64_t result = object->unknown000->unknown050(aligned, 0);

    object->unknown018->unknown010 = result;
    object->unknown018->unknown000 = result;
    object->unknown018->unknown008 = object->unknown018->unknown000 + aligned;
}
}   // namespace f4m_1420dc0f0

// @f4 0x1420dc170
namespace f4m_1420dc170 {
// The allocator interface.
// src: reasoned name
struct AllocatorVtable
{
    char pad0[0x58];
    void* (*m_pReallocate)(void* aSelf, void* aBlock, unsigned long long aSize);  // +0x58
    char pad60[0x10];
    void* (*m_pAllocate)(void* aSelf, void* aOwner, unsigned long long aSize,
                         int* aType);  // +0x70
};

// The allocator object.  src: reasoned name
struct Allocator
{
    AllocatorVtable* m_pVtable;  // +0x00
};

// The global allocator.  src: reasoned name
extern "C" Allocator* DAT_146577eb0;

// A growable array of pointers.
// src: reasoned name
struct PtrArray
{
    char pad0[0x10];
    unsigned long long m_uiCount;      // +0x10
    unsigned long long m_uiCapacity;   // +0x18
    void** m_pData;                    // +0x20
};

// Allocates a block of the given size for the owner.  src: reasoned name
static __forceinline void* AllocateBlock(void* aOwner, unsigned long long aSize)
{
    int type = 0x149;
    return DAT_146577eb0->m_pVtable->m_pAllocate(DAT_146577eb0, aOwner, aSize, &type);
}

// Returns the element at the index, allocating it and growing the array first.
// src: reasoned name
void* FUN_1420dc170(PtrArray* self, unsigned long long aIndex)
{
    if (aIndex >= self->m_uiCapacity)
    {
        if (self->m_pData)
            self->m_pData = (void**)DAT_146577eb0->m_pVtable->m_pReallocate(
                DAT_146577eb0, self->m_pData, self->m_uiCapacity * 8 + 0x200);
        else
            self->m_pData = (void**)AllocateBlock(self, 0x200);
        self->m_uiCapacity += 0x40;
    }

    void* element = AllocateBlock(self, 0x2200);
    self->m_pData[aIndex] = element;
    ++self->m_uiCount;
    return element;
}
}   // namespace f4m_1420dc170

// @f4 0x1420dc210
namespace f4m_1420dc210 {
namespace Scaleform {

class MemoryHeap;
struct ArrayDefaultPolicy;

template <class T, int Stat>
struct AllocatorDH;

template <class T>
struct ConstructorMov
{
    static void Construct(void* address, const T& source);
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    size_t Capacity;

    void ResizeNoConstruct(const void* heap, size_t newSize);
};

template <class T, int Stat, class Policy>
class ArrayDH
{
public:
    void PushBack(const T& value)
    {
        Data.ResizeNoConstruct(pHeap, Data.Size + 1);
        ConstructorMov<T>::Construct(Data.Data + Data.Size - 1, value);
    }

private:
    ArrayDataBase<T, AllocatorDH<T, Stat>, Policy> Data;
    MemoryHeap* pHeap;
};

template <class T, int PageShift, int PageCount, int Stat>
class ArrayPagedCC
{
public:
    size_t GetSize() const { return Size; }

    const T& Back() const
    {
        const size_t index = Size - 1;
        return Pages[index >> PageShift][index & ((1 << PageShift) - 1)];
    }

private:
    MemoryHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t PageCapacity;
    T** Pages;
};

namespace GFx { namespace AS3 {

class Class;
class VM;

class Value
{
public:
    void Assign(Class* cl);

private:
    uint64_t Storage[4];
};

typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackType;

class Traits
{
    friend class VM;

    void StoreScopeStack(size_t base, const ScopeStackType& scopeStack);

    char TraitState[0xA8];
    ScopeStackType SavedScope;
    Traits* pInstanceTraits;
};

class Class
{
public:
    Traits& GetTraits() const { return *pTraits; }

private:
    char ObjectState[0x28];
    Traits* pTraits;
};

class CallFrame
{
public:
    size_t GetScopeBase() const { return ScopeBase; }

private:
    char FrameFlags[8];
    size_t ScopeBase;
    char FrameState[0x78];
};

class ValueStack
{
public:
    Value& Top() { return *pCurrent; }

private:
    Value* pCurrent;
    char StackState[0x18];
};

class VM
{
public:
    void aot_newclass(Class& cl);

private:
    size_t GetScopeBase() const
    {
        return CallStack.GetSize() == 0 ? 0 : CallStack.Back().GetScopeBase();
    }

    char VMState[0x40];
    ValueStack OpStack;
    char RegisterFile[0x28];
    ScopeStackType ScopeStack;
    char ExceptionAndGlobalState[0x40];
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
};

// src: PC_PDB_2019 0x1420dc210
void VM::aot_newclass(Class& cl)
{
    Traits& traits = cl.GetTraits();
    Traits& instanceTraits = *traits.pInstanceTraits;
    traits.StoreScopeStack(GetScopeBase(), ScopeStack);
    instanceTraits.StoreScopeStack(GetScopeBase(), ScopeStack);

    Value& result = OpStack.Top();
    result.Assign(&cl);
    instanceTraits.SavedScope.PushBack(result);
}

} } }
}   // namespace f4m_1420dc210

// @f4 0x1420dc340
namespace f4m_1420dc340 {
namespace Scaleform
{
// src: reasoned from the heap allocation interface and virtual Free call
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, size_t alignment, const struct AllocInfo* info);
    virtual void* Alloc(size_t size, const struct AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment,
                                const struct AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const struct AllocInfo* info);
    virtual void* Realloc(void* address, size_t size);
    virtual void* AllocSysDirect(size_t size);
    virtual void Free(void* address);
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VMAppDomain;
class StringManager;
class FlashUI;
class XMLSupport;

// src: PC_PDB_2019 0x1420c6790
template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if (RefCount & RefCountMask) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    // src: reasoned from the collector's linked objects and packed reference count
    enum { RefCountMask = 0x3fffff };
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    class RefCountCollectorBase* pCollector;
    mutable unsigned int RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

// src: PC_PDB_2019 0x1420d1ab0
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    void Reset()
    {
        if (pObject) {
            const uintptr_t taggedAddress = reinterpret_cast<uintptr_t>(pObject);
            if (taggedAddress & 1)
                pObject = reinterpret_cast<T*>(taggedAddress - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }

    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

// src: reasoned from the weak reference release
class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }

private:
    int RefCount;
};

// src: PC_PDB_2019 0x1420dc340
class Value
{
public:
    Value() : Flags(0) { Bonus.pWeakProxy = 0; }

    void Release()
    {
        if (static_cast<long>(GetKind()) > ReferenceKindThreshold) {
            if (static_cast<unsigned char>(Flags >> WeakRefShift) & 1)
                Bonus.pWeakProxy->Release();
            else
                ReleaseInternal();
        }
    }

    bool IsUndefined() const { return GetKind() == Undefined; }

    bool IsNull() const
    {
        const unsigned long kind = GetKind();
        return (kind - FirstObjectKind <= LastObjectKind - FirstObjectKind ||
                kind == NamespaceKind) &&
               value.pObject == 0;
    }

    Object* GetObject() const { return value.pObject; }

private:
    // src: reasoned from the value-kind and ownership tests
    enum
    {
        Undefined = 0,
        KindMask = 0x1f,
        ReferenceKindThreshold = 9,
        NamespaceKind = 10,
        FirstObjectKind = 12,
        LastObjectKind = 15,
        WeakRefShift = 9
    };

    unsigned long GetKind() const { return Flags & KindMask; }
    void ReleaseInternal();

    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    union VU
    {
        Object* pObject;
        double Number;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t ValueAux;
};

// src: PC_PDB_2019 0x1420dc340
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

private:
    bool Result;
};

// src: PC_PDB_2019 0x1420dc340
class VM
{
public:
    virtual ~VM();

private:
    bool Construct(const char* name, VMAppDomain& domain, Value& result, unsigned int argc,
                   const Value* argv, bool external);
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc,
                                       const Value* argv);

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<XMLSupport> XMLSupport_;
    std::aligned_storage<32, 8>::type OpStack;
    std::aligned_storage<40, 8>::type RegisterFile;
    std::aligned_storage<32, 8>::type ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    std::aligned_storage<24, 8>::type GlobalObjects;
    std::aligned_storage<176, 8>::type CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
};

// src: PC_PDB_2019 0x1420dc340
CheckResult VM::constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc,
                                       const Value* argv)
{
    bool result = false;
    Value v;
    Construct(gname, *CurrentDomain.GetPtr(), v, argc, argv, true);

    if (!HandleException && !v.IsUndefined() && !v.IsNull()) {
        pobj.SetPtr(v.GetObject());
        result = true;
    } else {
        pobj.Reset();
        if (HandleException)
            HandleException = false;
    }
    CheckResult checkedResult(result);
    v.Release();
    return checkedResult;
}
}
}
}
}   // namespace f4m_1420dc340

// @f4 0x1420dc480
namespace f4m_1420dc480 {
extern "C" void FUN_142081240(void* self, void* ptr);

struct Obj_1420dc480 {
    uint8_t unk00[0x28];
    void* field28;
};

struct Sub_1420dc480 {
    void* vtable;
    uint8_t unk08[0x80];
    void* field88;
};

extern "C" void FUN_1420dc480(Obj_1420dc480* self, void* arg)
{
    Sub_1420dc480* obj = static_cast<Sub_1420dc480*>(self->field28);
    if (obj->field88 == nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*);
        Fn fn = reinterpret_cast<Fn>(vt[0x50 / 8]);
        fn(obj);
    }
    FUN_142081240(arg, obj->field88);
}
}   // namespace f4m_1420dc480

// @f4 0x1420dc4c0
namespace f4m_1420dc4c0 {
struct FUN_1420dc4c0_Shared
{
    uint8_t  unk00[0x18];
    uint32_t refCount; // 0x18
};

// A counted pointer (copying adds a reference).
struct FUN_1420dc4c0_Ptr
{
    FUN_1420dc4c0_Ptr(FUN_1420dc4c0_Shared* p) : object(p) { ++p->refCount; }
    FUN_1420dc4c0_Shared* object;
};

// Reasoned: a new counted pointer to the object the link at 0x10 points to.
struct FUN_1420dc4c0_Owner
{
    FUN_1420dc4c0_Ptr FUN_1420dc4c0() const;

    uint8_t                 unk00[0x10];
    FUN_1420dc4c0_Shared**  link; // 0x10
};

FUN_1420dc4c0_Ptr FUN_1420dc4c0_Owner::FUN_1420dc4c0() const
{
    return FUN_1420dc4c0_Ptr(*link);
}
}   // namespace f4m_1420dc4c0

// @f4 0x1420dcb10
namespace f4m_1420dcb10 {
void FUN_1420c49d0(void *object, int adjusted, void *data, int tag);

void FUN_1420dcb10(void *object) {
  char *first = *reinterpret_cast<char **>(object);
  char *second = *reinterpret_cast<char **>(first + 0x20);
  char *third = *reinterpret_cast<char **>(second + 0x28);
  char *fourth = *reinterpret_cast<char **>(third + 0x28);
  char *fifth = *reinterpret_cast<char **>(fourth + 0x1f8);
  uint32_t tag = 0x7c;
  char *data = *reinterpret_cast<char **>(fifth + 0xc8);
  FUN_1420c49d0(object, tag + 0x1f, data, tag);
}
}   // namespace f4m_1420dcb10

// @f4 0x1420dcb40
namespace f4m_1420dcb40 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" double DAT_146577cd0;

namespace Scaleform {

struct MemoryHeap
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.References.First = 0;
                value.References.Second = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2NumberInline(double& result) const;
    __declspec(noalias) void SetNumber(double number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        double VNumber;
        struct { void* First; void* Second; } References;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_add_d();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

class NumberConversion
{
public:
    NumberConversion(const Value& value, double& number)
        : Result(value.Convert2NumberInline(number))
    {
    }

    bool Succeeded() const { return Result; }

private:
    CheckResult Result;
};

inline ConversionStatus ConvertOperand(Value& operand, ConversionStatus passed)
{
    double converted;
    if (IsConversionSuccessful(passed) && NumberConversion(operand, converted).Succeeded())
    {
        operand.SetNumber(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

struct OperandView
{
    double& Reference;
    const bool Passed;
    OperandView(double& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    double& Get() const { return Reference; }
};

inline OperandView SelectOperand(double& normal, double& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420dcb40
void VM::exec_add_d()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertOperand(right, ConversionSucceeded);
    const double addend =
        SelectOperand(right.value.VNumber, DAT_146577cd0, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertOperand(left, passed);
    double* operand = &DAT_146577cd0;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VNumber;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand += addend;
}

} } }
}   // namespace f4m_1420dcb40

// @f4 0x1420dcc70
namespace f4m_1420dcc70 {
// Issues the update with the given selector and value.  src: reasoned name
void FUN_1420c49d0(void* self, uint32_t selector, void* table, uint32_t value);

// Root object reached here.  src: reasoned name
struct UpdateRoot {
    void* level1;       // +0
};

// Walks the object chain and issues the update.  src: reasoned name
void FUN_1420dcc70(UpdateRoot* self)
{
    const uint32_t value = 0x79;
    void* a = *(void**)((char*)self->level1 + 0x20);
    void* b = *(void**)((char*)a + 0x28);
    void* c = *(void**)((char*)b + 0x28);
    void* d = *(void**)((char*)c + 0x200);
    void* table = *(void**)((char*)d + 0xc8);
    FUN_1420c49d0(self, value + 0x4c, table, value);
}
}   // namespace f4m_1420dcc70

// @f4 0x1420dcca0
namespace f4m_1420dcca0 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" long DAT_146577cc8;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2Int32(long& result) const;
    __declspec(noalias) void SetSInt32(long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_add_i();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertRightOperand(Value& right)
{
    long converted;
    if (right.Convert2Int32(converted))
    {
        right.SetSInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    if (!IsConversionSuccessful(passed) || !left.Convert2Int32(converted))
        return ConversionFailed;
    left.SetSInt32(converted);
    return ConversionSucceeded;
}

struct OperandView
{
    long& Reference;
    const bool Passed;
    OperandView(long& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    long& Get() const { return Reference; }
};

inline OperandView SelectOperand(long& normal, long& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420dcca0
void VM::exec_add_i()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertRightOperand(right);
    const long addend =
        SelectOperand(right.value.VInt, DAT_146577cc8, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long* operand = &DAT_146577cc8;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VInt;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand += addend;
}

} } }
}   // namespace f4m_1420dcca0
