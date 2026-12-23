// src/f4staging/f4blk_1420e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <string.h>

// @f4 0x1420e50d0
#pragma push_macro("SF_INLINE")
namespace f4m_1420e50d0 {
// Scaleform marks its small header inlines SF_INLINE.
#define SF_INLINE __forceinline

// src: PC_PDB_2019 0x1420e50d0
// Scaleform/GFx/AS3/AS3_VM.cpp

namespace Scaleform {

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();

    const char*   pData;      // 0x00
    void*         pManager;   // 0x08
    ASStringNode* pNextAlloc; // 0x10
    unsigned int  RefCount;   // 0x18

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct TypeInfo;
class VM;

// Garbage-collected ref-counted base: the low bits are the count, the high bits GC state.
class RefCountBaseGC
{
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }

    void*        pVTable;   // 0x00
    void*        pRCC;      // 0x08
    void*        pNext;     // 0x10
    void*        pPrev;     // 0x18
    unsigned int RefCount;  // 0x20
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    enum KindType
    {
        kString   = 10,   // kinds above 9 are ref-counted
        kKindMask = 0x1F
    };
    enum { kWeakRef = 0x200 };

    SF_INLINE Value(const Value& other)
        : Flags(other.Flags), pWeakProxy(other.pWeakProxy)
    {
        VS._1 = other.VS._1;
        VS._2 = other.VS._2;
        if (other.IsRefCounted())
            other.AddRefInternal();
    }

    int  GetKind() const      { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const    { return ((Flags >> 9) & 1) != 0; }

    SF_INLINE void AddRefInternal() const
    {
        if (IsWeakRef())
        {
            ++pWeakProxy->RefCount;
            return;
        }

        switch (GetKind())
        {
        case kString:
            ++VS._1.VStr->RefCount;
            break;
        // Kinds 11-15 keep their object in the first slot, 16-17 in the second.
        case 11: case 12: case 13: case 14: case 15:
            if (VS._1.VObj)
                VS._1.VObj->AddRef();
            break;
        case 16: case 17:
            if (VS._2.VObj)
                VS._2.VObj->AddRef();
            break;
        default:
            break;
        }
    }

    union V1
    {
        ASStringNode*   VStr;
        RefCountBaseGC* VObj;
        void*           pData;
    };
    union V2
    {
        RefCountBaseGC* VObj;
        void*           pData;
    };
    struct VStruct
    {
        V1 _1;
        V2 _2;
    };

    unsigned int Flags;       // 0x00
    WeakProxy*   pWeakProxy;  // 0x08
    VStruct      VS;          // 0x10
};

class ValueArrayDH
{
public:
    unsigned __int64 GetSize() const { return Size; }
    const Value& operator[](unsigned __int64 i) const { return Data[i]; }

    Value*           Data;      // 0x00
    unsigned __int64 Size;      // 0x08
    unsigned __int64 Capacity;  // 0x10
    void*            pHeap;     // 0x18
};

class CallFrame
{
public:
    const ValueArrayDH& GetSavedScope() const { return *pSavedScope; }

    bool                bDiscardResult;   // 0x00
    bool                bACopy;           // 0x01
    unsigned __int64    ScopeStackBaseInd;// 0x08
    const unsigned __int64* CP;           // 0x10
    void*               pRegisterFile;    // 0x18
    void*               pHeap;            // 0x20
    void*               pFile;            // 0x28
    unsigned __int64    MBIIndex;         // 0x30
    const ValueArrayDH* pSavedScope;      // 0x38
};

class ValueStack
{
public:
    SF_INLINE void PushBack(const Value& v)
    {
        ++pCurrent;
        ::new (pCurrent) Value(v);
    }

    Value* pCurrent;  // 0x00
};

// fl::ReferenceError type info (its name string is "ReferenceError").
extern const TypeInfo DAT_142ebdb48;

class VM
{
public:
    enum ErrorID
    {
        eParamRangeError = 2006
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int      ID;       // 0x00
        ASString Message;  // 0x08
    };

    void exec_getouterscope(CallFrame& cf, unsigned long scope_index);

    void ThrowReferenceError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdb48); }

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

public:
    void*       pVTable;             // 0x00
    bool        Initialized;         // 0x08
    bool        InDestructor;        // 0x09
    bool        LoadingAbcFile;      // 0x0A
    void*       pStringManagerRef;   // 0x10
    void*       pGC;                 // 0x18
    void*       pUI;                 // 0x20
    int         InInitializer;       // 0x28
    void*       MHeap;               // 0x30
    void*       pXMLSupport;         // 0x38
    ValueStack  OpStack;             // 0x40
};

void VM::exec_getouterscope(CallFrame& cf, unsigned long scope_index)
{
    const ValueArrayDH& stored_scope = cf.GetSavedScope();

    if (scope_index >= stored_scope.GetSize())
        return ThrowReferenceError(VM::Error(VM::eParamRangeError, *this));

    OpStack.PushBack(stored_scope[scope_index]);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e50d0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e54d0
namespace f4m_1420e54d0 {
// src: PC_PDB_2019 0x1420e54d0 (function name, parameter names, the local args)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, construction and destruction of movable objects)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        static void Construct(void* p) { ::new(p) ElemT; }
        static void Construct(void* p, const ElemT& source) { ::new(p) ElemT(source); }

        static void ConstructArray(void* p, unsigned __int64 count)
        {
            for (unsigned __int64 i = 0; i < count; ++i)
                Construct(static_cast<ElemT*>(p) + i);
        }

        static void DestructArray(ElemT* p, unsigned __int64 count);
    };

    // src: PDB 1.10.155 (struct template, the global-heap allocator)
    template <class ElemT, int Tag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct template, the dynamic-heap allocator of movable objects: Free goes to the global heap)
    template <class ElemT, int Tag>
    struct AllocatorDH : public ConstructorMov<ElemT>
    {
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; ResizeNoConstruct is out of line)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ValueType;

        ArrayDataBase() : Data(0), Size(0), Policy() {}

        ~ArrayDataBase()
        {
            AllocT::DestructArray(Data, Size);
            AllocT::Free(Data);
        }

        void ResizeNoConstruct(const void* heap, unsigned __int64 target);

        ElemT* Data;
        unsigned __int64 Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the array data with a heap pointer: base, member pHeap, PushBack, Resize)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataDH : public ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        ArrayDataDH(const MemoryHeap* heap) : ArrayDataBase<ElemT, AllocT, PolicyT>(), pHeap(heap) {}

        void PushBack(const ElemT& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }

        void Resize(unsigned __int64 newSize)
        {
            unsigned __int64 oldSize = this->Size;

            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data: Pop, PopBack, Resize)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        ArrayBase(const MemoryHeap* heap) : Data(heap) {}

        unsigned __int64 GetSize() const { return Data.Size; }
        ValueType& operator[](unsigned __int64 i) { return Data.Data[i]; }
        const ValueType& operator[](unsigned __int64 i) const { return Data.Data[i]; }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        void PopBack(unsigned __int64 count = 1) { Data.Resize(Data.Size - count); }

        ValueType Pop()
        {
            ValueType t = Back();

            PopBack();
            return t;
        }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, the dynamic-heap array)
    template <class ElemT, int Id, class PolicyT>
    class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Id>, PolicyT> >
    {
    public:
        ArrayDH(const MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Id>, PolicyT> >(heap) {}
    };


    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // One cache line at the address plus the offset, brought into the second-level cache
                static void Prefetch(const void* p, int offset)
                {
                    _mm_prefetch(static_cast<const char*>(p) + offset, _MM_HINT_T1);
                }

                // Every 32-byte line of the object, the last one first (objects up to eight lines)
                template <class T>
                static void PrefetchObj(const T* obj)
                {
                    switch ((sizeof(T) - 1) / 32)
                    {
                    default:
                    case 7:
                        Prefetch(obj, 7 * 32);
                    case 6:
                        Prefetch(obj, 6 * 32);
                    case 5:
                        Prefetch(obj, 5 * 32);
                    case 4:
                        Prefetch(obj, 4 * 32);
                    case 3:
                        Prefetch(obj, 3 * 32);
                    case 2:
                        Prefetch(obj, 2 * 32);
                    case 1:
                        Prefetch(obj, 1 * 32);
                    case 0:
                        Prefetch(obj, 0);
                    }
                }
            };
        }

    }

    // src: PDB 1.10.155 (class template, the picked reference)
    template <class PickedType>
    class Pickable;

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, member pNode, the destructor)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class Object;
            class Traits;
            class SlotInfo;
            class VM;
            class VMAppDomain;
            struct TypeInfo;

            namespace InstanceTraits
            {
                class Traits;
                class Thunk;
                class ThunkFunction;
                class MethodInd;
                class VTableInd;
            }

            namespace ClassTraits
            {
                class Traits;
                class Function;
                class ClassClass;

                namespace fl
                {
                    class Boolean;
                    class Number;
                    class int_;
                    class uint;
                }
            }

            extern const TypeInfo DAT_142ebe2d0;   // the verify error's type info (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name); defined after its class, as the library's header does
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void AddRef() const { ++RefCount; }

                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                mutable T* pObject;
            };

            // src: PDB 1.10.155 (class, base)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const;

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructors, Get, IsValid, the comparison with a count)
            class SlotIndex;

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(SlotIndex ind, const Traits& t);

                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

                // a negative index counts as below any count
                bool operator<(unsigned __int64 other) { return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other; }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor from a number, Get)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}

                unsigned long Get() const { return Index; }

            private:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
            // AddRefInternal, Release, ReleaseInternal)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                enum TraceNullType
                {
                    NotNull = 0,
                    Null = 1,
                    NullOrNot = 2
                };

                Value() : Flags(0), Bonus() {}

                // Q14: forced inline, chosen for the bytes of the carried copies: with a plain inline, the movable
                // construction copy comes out 11 bytes against the game's 115, the operand-stack pop 141 against 237 and
                // the two push-backs 71 against 68; this function itself compiles the same either way.
                __forceinline Value(const Value& other)
                    : Flags(other.Flags)
                    , Bonus(other.Bonus)
                    , value(other.value)
                {
                    other.AddRef();
                }

                Value(InstanceTraits::Traits& tr, TraceNullType isNull)
                    : Flags(kInstanceTraits)
                    , value(tr)
                {
                    SetTraceNullType(isNull);
                    SetWith(false);
                }

                Value(ClassTraits::Traits& tr, TraceNullType isNull)
                    : Flags(kClassTraits)
                    , value(tr)
                {
                    SetTraceNullType(isNull);
                    SetWith(false);
                }

                // a vtable index closure's kind carries the index and the traits it belongs to
                Value(long v, const Traits& tr, KindType k)
                    : Flags(k)
                    , value(v, tr)
                {
                }

                ~Value() { Release(); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                // a copy of another value over this one
                void Assign(const Value& other);

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.VITraits; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.VCTraits; }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    long VInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                    InstanceTraits::Traits* VITraits;
                    ClassTraits::Traits* VCTraits;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(InstanceTraits::Traits& tr) { VS._1.VITraits = &tr; }
                    VU(ClassTraits::Traits& tr) { VS._1.VCTraits = &tr; }
                    VU(long v, const Traits& tr)
                    {
                        VS._1.VInt = v;
                        VS._2.pTraits = &tr;
                    }

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
                // (literals, the PDB lacks the enumerators)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
                                void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
                void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const
                {
                    if (value.VS._1.VObj)
                        value.VS._1.VObj->AddRef();
                }

                void AddRefClosure() const
                {
                    if (value.VS._2.VObj)
                        value.VS._2.VObj->AddRef();
                }

                void AddRefInternal() const
                {
                    switch (GetKind())
                    {
                    case kString:
                        AddRefString();
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        AddRefObject();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        AddRefClosure();
                        break;
                    default:
                        break;
                    }
                }

                void ReleaseInternal();

                void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

                void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            //BEGIN 1420c6890
            // src: PC_PDB_2019 0x1420c6890 (function name)
            // @f4-second-body 0x1420c6890
            // The reference the value holds let go: a string's node, or the object of an object or a closure value (an
            // object pointer with its low bit set holds no reference: only the bit is cleared)
            void Value::ReleaseInternal()
            {
                switch (GetKind())
                {
                case kString:
                    value.VS._1.VStr->Release();
                    break;
                case kNamespace:
                    {
                        Instances::fl::Namespace* held = value.VS._1.VNs;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    {
                        Object* held = value.VS._1.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    {
                        Object* held = value.VS._2.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                default:
                    break;
                }
            }
            //END 1420c6890

            namespace Abc
            {
                // src: PDB 1.10.155 (struct, member kind, GetType, the Type enumerators)
                struct TraitInfo
                {
                    enum Type
                    {
                        tSlot = 0,
                        tMethod = 1,
                        tGetter = 2,
                        tSetter = 3,
                        tClass = 4,
                        tFunction = 5,
                        tConst = 6
                    };

                    Type GetType() const { return static_cast<Type>(kind & 0xf); }

                    unsigned char kind;
                    unsigned char unknown001[0x2f];
                };
            }

            // src: PDB 1.10.155 (class, the bit fields and members, the binding-type enumerators, IsClass, GetDataType)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray = 1
                };

                // classes live in a global object as value arrays, or are declared as class traits
                bool IsClass() const { return BindType == BT_ValueArray || (TI && TI->GetType() == Abc::TraitInfo::tClass); }

                const ClassTraits::Traits* GetDataType(VM& vm) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                unsigned char unknown008[0x18];
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class Ptr
            {
            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (the array of the global heap with a statistics id; operator[], GetSize)
            template <class T, int Id, class Sizing>
            class ArrayLH
            {
            public:
                unsigned __int64 GetSize() const { return Storage.Size; }
                const T& operator[](unsigned __int64 i) const { return Storage.Data[i]; }

                ArrayDataBase<T, AllocatorLH<T, Id>, Sizing> Storage;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent and VArray, the nested Pair with Key, Prev and
            // Value, GetSlotInfoNum, GetSlotInfo)
            class Slots
            {
            public:
                struct Pair
                {
                    Ptr<GFx::ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                //BEGIN 1420ac520
                // src: PC_PDB_2019 0x1420ac520 (function name, parameter name)
                // @f4-second-body 0x1420ac520
                // written after the Scaleform GFx 4.3 source
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }
                //END 1420ac520

            private:
                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                unsigned char unknown028[8];
            };

            // src: PDB 1.10.155 (class, bases, members FirstOwnSlotInd and pVM and pParent, GetFirstOwnSlotIndex, GetVM,
            // GetSlotInfo, GetParent)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }
                VM& GetVM() const { return *pVM; }
                const Traits* GetParent() const { return pParent.GetPtr(); }
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

            private:
                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x20];
                VM* pVM;
                unsigned char unknown088[8];
                SPtr<const Traits> pParent;
                unsigned char unknown098[0x30];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (classes, base)
                class Traits : public AS3::Traits
                {
                };

                class CTraits : public Traits
                {
                };

                class Thunk : public CTraits
                {
                };

                class ThunkFunction : public CTraits
                {
                };

                class MethodInd : public CTraits
                {
                };

                class VTableInd : public CTraits
                {
                };
            }

            // the traits of an object
            inline Traits& Object::GetTraits() const { return *pTraits.GetPtr(); }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                // src: PDB 1.10.155 (class, base, members ThunkTraits, ThunkFunctionTraits, MethodIndTraits and
                // VTableTraits, the accessors)
                class Function : public Traits
                {
                public:
                    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
                    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Thunk> ThunkTraits;
                    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
                    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
                    SPtr<InstanceTraits::VTableInd> VTableTraits;
                };

                // src: PDB 1.10.155 (classes, base)
                class ClassClass : public Traits
                {
                };

                namespace fl
                {
                    class Object : public Traits
                    {
                    };

                    class Namespace : public Traits
                    {
                    };

                    class String : public Traits
                    {
                    };

                    class Boolean : public Object
                    {
                    };

                    class Number : public Object
                    {
                    };

                    class int_ : public Object
                    {
                    };

                    class uint : public Object
                    {
                    };
                }
            }

            namespace Abc
            {
                // src: PDB 1.10.155 (class, the OpCode enumeration and the op_getslot enumerator)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_getslot = 0x6c
                    };
                };
            }

            // src: PDB 1.10.155 (class, members VMRef and AppDomain, GetAppDomain, GetVM)
            class VMFile : public GASRefCountBase
            {
            public:
                VMAppDomain& GetAppDomain() const { return *AppDomain.GetPtr(); }
                VM& GetVM() const { return VMRef; }

            private:
                VM& VMRef;
                SPtr<VMAppDomain> AppDomain;
                unsigned char unknown038[0x60];
            };

            // src: PDB 1.10.155 (class, base)
            class VMAbcFile : public VMFile
            {
            public:
                unsigned char unknown098[0x50];
            };

            // src: PDB 1.10.155 (class, members pFile and OriginationTraits, GetFile, GetOriginationTraits)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }
                const Traits& GetOriginationTraits() const { return *OriginationTraits; }

                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x10];
                const Traits* OriginationTraits;
                unsigned char unknown048[0x40];
            };

            namespace TR
            {
                class State;
                class StackReader;
            }

            // src: PDB 1.10.155 (class, the ErrorID enumerator, the nested class Error with ID, Message and its
            // constructor, ThrowVerifyError, ThrowErrorInternal, GetValueTraits and the traits members); the members
            // between are gaps
            class VM
            {
                friend class TR::State;

            public:
                enum ErrorID
                {
                    eClassNotFoundError = 1014
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                // the verify error record is a global type info
                void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }

                Traits& GetValueTraits(const Value& v) const;

                const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass.GetPtr(); }
                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.GetPtr(); }

                const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean.GetPtr(); }
                const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber.GetPtr(); }
                const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt.GetPtr(); }
                const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint.GetPtr(); }

                InstanceTraits::Traits& GetITraitsObject() const { return GetClassTraitsObject().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsBoolean() const { return GetClassTraitsBoolean().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsNumber() const { return GetClassTraitsNumber().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsSInt() const { return GetClassTraitsSInt().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsUInt() const { return GetClassTraitsUInt().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid.GetPtr(); }

                unsigned char unknown000[0x30];
                MemoryHeap* const MHeap;
                unsigned char unknown038[0x1d0 - 0x38];
                SPtr<ClassTraits::ClassClass> TraitsClassClass;
                SPtr<ClassTraits::fl::Object> TraitsObject;
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
                SPtr<ClassTraits::Function> TraitsFunction;
                SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
                SPtr<ClassTraits::fl::Number> TraitsNumber;
                SPtr<ClassTraits::fl::int_> TraitsInt;
                SPtr<ClassTraits::fl::uint> TraitsUint;
                SPtr<ClassTraits::fl::String> TraitsString;
                unsigned char unknown218[0x58];
                SPtr<InstanceTraits::Traits> TraitsVoid;

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

            // src: PDB 1.10.155 (class, members CF and the getters, CanBeNull, GetValueTraits, GetSlotCTraits,
            // PushNewOpCode)
            class Tracer
            {
                friend class TR::State;

            public:
                VMAbcFile& GetFile() const { return CF.GetFile(); }
                VM& GetVM() const { return GetFile().GetVM(); }

                // null-ability of a traced value of the given type: the numeric and boolean types hold no null
                Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const
                {
                    return IsNotNullableType(&tr) ? Value::NotNull : Value::NullOrNot;
                }

                // The traits a traced value stands for (or its parent's when the super traits are asked for); the class
                // of classes counts as the plain object class
                 const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const
                {
                    const Traits* foundTraits = 0;

                    if (super_tr)
                        foundTraits = &GetOriginationTraits();

                    if (foundTraits == 0)
                    {
                        switch (v.GetKind())
                        {
                        case Value::kUndefined:
                            foundTraits = &GetVoidType();
                            break;
                        case Value::kInstanceTraits:
                            foundTraits = &v.GetInstanceTraits();
                            break;
                        case Value::kClassTraits:
                            foundTraits = &v.GetClassTraits();
                            break;
                        default:
                            foundTraits = &GetVM().GetValueTraits(v);
                        }

                        if (foundTraits && foundTraits == &GetVM().GetClassTraitsClassClass())
                            foundTraits = &GetVM().GetClassTraitsObject();
                    }

                    if (super_tr && foundTraits)
                        foundTraits = foundTraits->GetParent();

                    return foundTraits;
                } 

                // the declared class of the slot at the index
                 static const ClassTraits::Traits* GetSlotCTraits(const Traits& tr, SlotIndex ind)
                {
                    const SlotInfo& declaredSlot = tr.GetSlotInfo(AbsoluteIndex(ind, tr));

                    return declaredSlot.GetDataType(tr.GetVM());
                } 

            private:
                InstanceTraits::Traits& GetObjectType() const { return GetVM().GetITraitsObject(); }
                InstanceTraits::Traits& GetVoidType() const { return GetVM().GetITraitsVoid(); }
                InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
                InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
                InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
                InstanceTraits::Traits& GetBooleanType() const { return GetVM().GetITraitsBoolean(); }

                const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }

                bool IsNumberType(const Traits* tr) const { return tr == &GetNumberType(); }
                bool IsSIntType(const Traits* tr) const { return tr == &GetSIntType(); }
                bool IsUIntType(const Traits* tr) const { return tr == &GetUIntType(); }
                bool IsNumericType(const Traits* tr) const { return IsSIntType(tr) || IsUIntType(tr) || IsNumberType(tr); }
                bool IsNotNullableType(const InstanceTraits::Traits* tr) const { return IsNumericType(tr) || tr == &GetBooleanType(); }

                void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg);

                unsigned char unknown000[0x20];
                const CallFrame& CF;
                unsigned char unknown028[0x110];
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to ScopeStack, GetTracer, GetVM, GetObjectType, CanBeNull, PopOpValue,
                // PushOp, exec_getslot)
                class State
                {
                    friend class StackReader;

                public:
                    void exec_getslot(unsigned long slot_index, bool simulate = false);

                    Value PopOpValue() { return OpStack.Pop(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                private:
                    Tracer& GetTracer() const { return *pTracer; }
                    VM& GetVM() const { return GetTracer().GetVM(); }
                    InstanceTraits::Traits& GetObjectType() const { return GetTracer().GetObjectType(); }

                    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

                    Tracer* pTracer;
                    unsigned __int64 BCP;
                    unsigned __int64 OpcodeCP;
                    unsigned char unknown018[0x20];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    unsigned char unknown058[0x30];
                };

                // src: PDB 1.10.155 (class, members VMRef, StateRef and Num, HaveRead, CheckObject)
                class StackReader
                {
                public:
                    StackReader(VM& vm, State& s) : VMRef(vm), StateRef(s), Num(0) {}

                protected:
                    // the checks of the popped object are switched off in the library
                    void CheckObject(const Value&) const {}
                    void HaveRead(int _n) { Num += _n; }

                private:
                    VM& VMRef;
                    State& StateRef;
                    int Num;
                };

                // src: PDB 1.10.155 (struct, member ArgObject, the constructor)
                struct ReadObject : public StackReader
                {
                    ReadObject(VM& vm, State& s)
                        : StackReader(vm, s)
                        , ArgObject(s.PopOpValue())
                    {
                        HaveRead(1);

                        CheckObject(ArgObject);
                    }

                    const Value ArgObject;
                };
            }

            // The absolute index of a slot number: the numbers begin from one, the table's own slots after the inherited
             AbsoluteIndex::AbsoluteIndex (SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            //BEGIN 142082ac0
            // Whether a traced value of the given type can be null (the tracer decides)
            // src: PC_PDB_2019 0x142082ac0 (function name, parameter name)
            // @f4-second-body 0x142082ac0
            // written after the Scaleform GFx 4.3 source
            Value::TraceNullType TR::State::CanBeNull(const InstanceTraits::Traits& tr) const
            {
                return GetTracer().CanBeNull(tr);
            }
            //END 142082ac0

            //BEGIN 1420ae7f0
            // The traits that describe a value: the instance traits of its primitive class, those of the object class
            // for a null reference, the object's own traits, or the traits a traits value stands for
            // src: PC_PDB_2019 0x1420ae7f0 (function name, parameter name)
            // @f4-second-body 0x1420ae7f0
            // written after the Scaleform GFx 4.3 source
            Traits& VM::GetValueTraits(const Value& v) const
            {
                switch (v.GetKind())
                {
                case Value::kBoolean:
                    return TraitsBoolean->GetInstanceTraits();
                case Value::kInt:
                    return TraitsInt->GetInstanceTraits();
                case Value::kUInt:
                    return TraitsUint->GetInstanceTraits();
                case Value::kNumber:
                    return TraitsNumber->GetInstanceTraits();
                case Value::kString:
                    if (v.GetStringNode())
                        return TraitsString->GetInstanceTraits();

                    return TraitsObject->GetInstanceTraits();
                case Value::kNamespace:
                    return TraitsNamespace->GetInstanceTraits();
                case Value::kObject:
                case Value::kClass:
                case Value::kFunction:
                case Value::kThunkFunction:
                    if (v.IsNull())
                        return TraitsObject->GetInstanceTraits();

                    return v.GetObjectA()->GetTraits();
                case Value::kThunk:
                case Value::kThunkClosure:
                    return TraitsFunction->GetThunkTraits();
                case Value::kVTableInd:
                case Value::kVTableIndClosure:
                    return TraitsFunction->GetVTableTraits();
                case Value::kInstanceTraits:
                    return v.GetInstanceTraits();
                case Value::kClassTraits:
                    return v.GetClassTraits();
                default:
                    break;
                }

                return *TraitsVoid.GetPtr();
            }
            //END 1420ae7f0

            //BEGIN 1420e54d0
            // The getslot opcode: the object under the slot index gives the traits whose numbered slot has the type that
            // is pushed (a class slot pushes its class); a number past the slots is a dynamic property, an object
            // pushed that may be null; an object without traits pushes an undefined value
            // src: PC_PDB_2019 0x1420e54d0 (function name, parameter names, the local args)
            // written after the Scaleform GFx 4.3 source
            void TR::State::exec_getslot(unsigned long slot_index, bool simulate)
            {
                if (!simulate)
                    GetTracer().PushNewOpCode(Abc::Code::op_getslot, slot_index);

                TR::ReadObject args(GetVM(), *this);
                const Traits* valueTraits = GetTracer().GetValueTraits(args.ArgObject);

                if (valueTraits)
                {
                    // slot numbers begin from one
                    if (slot_index <= valueTraits->GetSlotInfoNum())
                    {
                        const AbsoluteIndex absoluteIndex = AbsoluteIndex(SlotIndex(slot_index), *valueTraits);
                        const SlotInfo& slotInfo = valueTraits->GetSlotInfo(absoluteIndex);
                        const ClassTraits::Traits* classTraits = GetTracer().GetSlotCTraits(*valueTraits, SlotIndex(slot_index));

                        if (classTraits == 0)
                        {
                            return GetVM().ThrowVerifyError(VM::Error(VM::eClassNotFoundError, GetVM()));
                        }

                        InstanceTraits::Traits& instanceTraits = classTraits->GetInstanceTraits();

                        if (slotInfo.IsClass())
                            PushOp(Value(const_cast<ClassTraits::Traits&>(*classTraits), CanBeNull(instanceTraits)));
                        else
                            PushOp(Value(instanceTraits, CanBeNull(instanceTraits)));
                    }
                    else
                    {
                        PushOp(Value(GetObjectType(), Value::NullOrNot));
                    }

                    return;
                }

                PushOp(Value());
            }
            //END 1420e54d0
        }
    }

    //BEGIN 1420be580
    // src: PC_PDB_2019 0x1420be580 (function name)
    // @f4-second-body 0x1420be580
    // The array's Pop for the operand stack's values, out of line as the game has it
    template GFx::AS3::Value ArrayBase<ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy> >::Pop();
    //END 1420be580
}
}   // namespace f4m_1420e54d0

// @f4 0x1420e5980
namespace f4m_1420e5980 {
// src: PC_PDB_2019 0x1420e5980 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, member pNode, the constructor from a node and from another string, the destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class GASRefCountBase;
            class Value;
            class VM;
            class VMAbcFile;
            class SlotIndex;
            struct TypeInfo;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(SlotIndex ind, const Traits& t);

                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first virtual slots, Release,
            // ReleaseInternal); the reference count is the low 22 bits (a literal, the PDB lacks the enumerator); the
            // collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, GetSlotInfo, GetSlotValueUnsafe); the rest are gaps
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
                }

                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value)
                {
                    return GetTraits().GetSlotValueUnsafe(value, AbsoluteIndex(ind, GetTraits()), this);
                }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra union, the kind enumerators and helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                enum PickType
                {
                    PickValue
                };

                // the value moves out of the other one, which is left undefined
                __forceinline Value(Value& other, PickType)
                    : Flags(other.Flags)
                    , Bonus(other.Bonus)
                    , value(other.value)
                {
                    other.Flags = 0;
                }

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

                Object* GetObject() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (class, base, members RefCount and pObject): the proxy a weak value holds
                class WeakProxy : public NewOverrideBase<328>
                {
                public:
                    void Release() const
                    {
                        if (--RefCount == 0)
                            delete this;
                    }

                    mutable int RefCount;
                    GASRefCountBase* pObject;
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void ReleaseInternal();

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x1420c6890 (function name)
            // @f4-second-body 0x1420c6890
            // The reference the value holds let go: a string's node, or the object of an object or a closure value (an
            // object pointer with its low bit set holds no reference: only the bit is cleared)
            void Value::ReleaseInternal()
            {
                switch (GetKind())
                {
                case kString:
                    value.VS._1.VStr->Release();
                    break;
                case kNamespace:
                    {
                        Instances::fl::Namespace* held = value.VS._1.VNs;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    {
                        Object* held = value.VS._1.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    {
                        Object* held = value.VS._2.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                default:
                    break;
                }
            }

            extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Back)
            class VSBase
            {
            public:
                Value& Back() const { return *pCurrent; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members OpStack, HandleException, the ErrorID enumeration and its enumerators,
            // the nested class Error with ID, Message and its constructor, IsException, ThrowTypeError,
            // ThrowErrorInternal, exec_getabsslot); the members between are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                bool IsException() const { return HandleException; }

                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

                void exec_getslot(unsigned long slot_index);

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x48];
                bool HandleException;
                unsigned char unknown0a9[0x237];

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

            // src: PDB 1.10.155 (class, members VMRef and OpStack, CheckObject; the stack reader of the opcodes)
            class StackReader
            {
            public:
                StackReader(VM& vm)
                    : VMRef(vm)
                    , OpStack(vm.OpStack)
                {
                }

                // a null or undefined object throws a type error
                void CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                        VMRef.ThrowTypeError(VM::Error(
                            v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
                            VMRef));
                }

            protected:
                VM& VMRef;
                ValueStack& OpStack;
                Value& Back() const { return OpStack.Back(); }
            };

            // src: PDB 1.10.155 (struct, base, member ArgObject; the argument is checked)
            struct ReadObjectRef : public StackReader
            {
                __forceinline ReadObjectRef(VM& vm)
                    : StackReader(vm)
                    , ArgObject(Back())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
            };

            // src: PC_PDB_2019 0x1420e5980 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_getslot(unsigned long slot_index)
            {
                ReadObjectRef args(*this);

                if (IsException())
                    return;

                const Value _this(args.ArgObject, Value::PickValue);

                _this.GetObject()->GetSlotValueUnsafe(SlotIndex(slot_index), args.ArgObject).DoNotCheck();
            }
        }
    }
}
}   // namespace f4m_1420e5980

// @f4 0x1420e5ae0
#pragma push_macro("SF_INLINE")
namespace f4m_1420e5ae0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// AS3 error class TypeInfos the symbol map leaves unnamed (TypeError, ReferenceError)
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdf70;
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdb48;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Value;
            class VMFile;
            class VM;

            namespace Abc
            {
                class Multiname
                {
                public:
                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            class VMFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00[5];
                VM* pVM;
            };

            class Traits
            {
            public:
                bool IsDynamic() const { return (((unsigned __int64)Flags >> 1) & 1) != 0; }
                // Traits flag bit 5 clear (the bit is not otherwise named here)
                bool IsFlag5Clear() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_XMLList = 14 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            class Multiname;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            // stand-in: only the DeleteProperty slot is reached here
            class Object
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual CheckResult DeleteProperty(const Multiname& prop_name);

                Traits& GetTraits() const { return *pTraits; }

                void* unk08[4];
                Traits* pTraits;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class SlotInfo
            {
            public:
                enum ValTarget
                {
                    valGet,
                    valSet,
                    valExecute
                };
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                // object-kind test written as a switch (the XML path compiles it to add eax,-0xc)
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsPrimitive() const { return GetKind() <= kNumber || IsString(); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
                void SetBool(bool v);
                enum PickValueType
                {
                    PickValue
                };
                // takes other over without an AddRef and leaves it undefined
                Value(Value& other, PickValueType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    other.Flags = 0;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = (WeakProxy*)Bonus;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus = 0;
                        value.VU64[0] = 0;
                        value.VU64[1] = 0;
                    }
                    else
                        ReleaseInternal();
                }

            private:
                void ReleaseInternal();

            public:

                unsigned Flags;
                void* Bonus;
                union
                {
                    void* VPtr;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            class Multiname
            {
            public:
                Multiname(VMFile& file, const Abc::Multiname& mn);
                ~Multiname();

                const Value& GetName() const { return Name; }

                int Kind;
                void* Obj;
                Value Name;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eReadSealedError = 1035
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_getsuper(VMFile& file, const Traits& ot, const Abc::Multiname& mn);
                bool IsException() const { return HandleException; }
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }
                void ThrowReferenceError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdb48); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void* unk00[7];
                XMLSupport* XMLSupport_;
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

            protected:
                void Read(Multiname& obj);

            public:
                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadMn : public StackReader
            {
                ReadMn(VMFile& file, const Abc::Multiname& mn) : StackReader(file.GetVM()), ArgMN(file, mn)
                {
                    Read(ArgMN);
                }

                Multiname ArgMN;
            };

            struct ReadMnObject : public ReadMn
            {
                ReadMnObject(VMFile& file, const Abc::Multiname& mn) : ReadMn(file, mn), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
            };

            CheckResult GetSuperProperty(VM& vm, const Traits* ot, Value& result, const Value& _this, const Multiname& mn, SlotInfo::ValTarget vt = SlotInfo::valGet);

            // src: PC_PDB_2019 0x1420e5ae0
            void VM::exec_getsuper(VMFile& file, const Traits& ot, const Abc::Multiname& mn)
            {
                ReadMnObject args(file, mn);
                if (IsException())
                    return;

                Value _this(args.ArgObject, Value::PickValue);
                if (!GetSuperProperty(*this, &ot, args.ArgObject, _this, args.ArgMN))
                    ThrowReferenceError(Error(eReadSealedError, *this));
            }
        }
    }
}
}   // namespace f4m_1420e5ae0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e5cb0
#pragma push_macro("SF_INLINE")
namespace f4m_1420e5cb0 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt FUN_1421b8720() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr FUN_1421b8660() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pReserved;
                Value* pCurrent;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsNumber() const;
                void exec_greaterequals();
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                char unk18[0x20];
                ValueStack OpStack;
            };

            class Object;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                enum PickValueType
                {
                    PickValue
                };

                // takes over other's reference without an AddRef
                Value(Value& other, PickValueType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {}
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                DAT_146577eb0->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                void SetBool(bool v);
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
    
                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

            }

            enum Boolean3
            {
                undefined3,
                true3,
                false3
            };

            __declspec(noalias) CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);
            __declspec(noalias) CheckResult Add(StringManager& sm, Value& result, const Value& l, const Value& r);

            // the two topmost operands: the top one is moved out, the result goes into the one below
            struct ReadValueRef
            {
                ReadValueRef(VM& vm) : ArgValue(vm.OpStack.Top0(), Value::PickValue), ArgRef(*--vm.OpStack.pCurrent) {}

                Value ArgValue;
                Value& ArgRef;
            };

            // src: PC_PDB_2019 0x1420e5cb0
            void VM::exec_greaterequals()
            {
                ReadValueRef args(*this);
                Boolean3 result = undefined3;
                if (AbstractLessThan(result, args.ArgRef, args.ArgValue))
                    args.ArgRef.SetBool(result == false3);
            }
        }
    }
}
}   // namespace f4m_1420e5cb0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e5d60
#pragma push_macro("SF_INLINE")
namespace f4m_1420e5d60 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt FUN_1421b8720() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr FUN_1421b8660() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pReserved;
                Value* pCurrent;
            };

            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsNumber() const;
                void exec_greaterthan();
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                char unk18[0x20];
                ValueStack OpStack;
            };

            class Object;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                enum PickValueType
                {
                    PickValue
                };

                // takes over other's reference without an AddRef
                Value(Value& other, PickValueType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {}
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                DAT_146577eb0->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                void SetBool(bool v);
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
    
                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

            }

            enum Boolean3
            {
                undefined3,
                true3,
                false3
            };

            __declspec(noalias) CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r);
            __declspec(noalias) CheckResult Add(StringManager& sm, Value& result, const Value& l, const Value& r);

            // the two topmost operands: the top one is moved out, the result goes into the one below
            struct ReadValueRef
            {
                ReadValueRef(VM& vm) : ArgValue(vm.OpStack.Top0(), Value::PickValue), ArgRef(*--vm.OpStack.pCurrent) {}

                Value ArgValue;
                Value& ArgRef;
            };

            // src: PC_PDB_2019 0x1420e5d60
            void VM::exec_greaterthan()
            {
                ReadValueRef args(*this);
                Boolean3 result = undefined3;
                if (AbstractLessThan(result, args.ArgValue, args.ArgRef))
                    args.ArgRef.SetBool(result == true3);
            }
        }
    }
}
}   // namespace f4m_1420e5d60
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e5e10
namespace f4m_1420e5e10 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    namespace InstanceTraits {
        class Traits;
    }

    // src: Scaleform SDK (class shape)
    class Value {
    public:
        enum KindType { kUndefined = 0, kInstanceTraits = 8, kThunkClosure = 9 };

        Value() : Flags(kUndefined), Bonus(nullptr) {}
        Value(InstanceTraits::Traits& tr) : Flags(kInstanceTraits), Bonus(nullptr) { value.p0 = &tr; }
        Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
        {
            if ((Flags & 0x1f) > kThunkClosure)
                AddRefInternal();
        }

        void AddRefInternal();

        struct ValueData {
            void* p0;
            void* p1;
        };

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        ValueData value;     // 10
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_hasnext2 = 0x32 };
        }
    }

    namespace TR {
        class State;
    }

    namespace InstanceTraits {
        class Traits;
    }

    // Reasoned layouts: only the members this unit reads.
    namespace ClassTraits {
        class Traits {
        public:
            InstanceTraits::Traits& GetInstanceTraits() const { return *pInstanceTraits; }

            char pad00[0xc8];
            InstanceTraits::Traits* pInstanceTraits;  // C8
        };
    }

    class VM {
    public:
        ClassTraits::Traits& GetClassTraitsBoolean() const { return *pTraitsBoolean; }

        char pad00[0x1f0];
        ClassTraits::Traits* pTraitsBoolean;  // 1F0
    };

    class VMAbcFile {
    public:
        char pad00[0x28];
        VM* pVM;  // 28
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMAbcFile* pFile;  // 28
    };

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg1, UPInt arg2);

        // Reasoned chain: the tracer's call frame -> its file -> the VM.
        VM& GetVM() const { return *pCallFrame->pFile->pVM; }

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_hasnext2(unsigned long object_reg, unsigned long index_reg);

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;  // 38
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420e5e10
void TR::State::exec_hasnext2(unsigned long object_reg, unsigned long index_reg)
{
    pTracer->PushNewOpCode(Abc::Code::op_hasnext2, object_reg, index_reg);
    PushOp(Value(pTracer->GetVM().GetClassTraitsBoolean().GetInstanceTraits()));
}
}   // namespace f4m_1420e5e10

// @f4 0x1420e5ea0
namespace f4m_1420e5ea0 {
namespace Scaleform {
struct MemoryHeap {
  struct Interface {
    void (*heapOperations[12])();
    void (*Free)(MemoryHeap *, void *);
  } *methods;
};
extern MemoryHeap *DAT_146577eb0;
namespace GFx {
struct ASStringNode {
  const char *pData;
  void *pManager;
  ASStringNode *pNext;
  unsigned RefCount;
  void ReleaseNode();
};
class ASString {
  ASStringNode *pNode;

public:
  ~ASString() {
    ASStringNode *node = pNode;
    if (!--node->RefCount)
      node->ReleaseNode();
  }
};
namespace AS3 {
class Traits;
class Class;
class VM;
struct TypeInfo;
extern const TypeInfo DAT_142ebdf70;
class GlobalSlotIndex {
public:
  unsigned long Index;
  GlobalSlotIndex(unsigned long index = 0) : Index(index) {}
};
class CheckResult {
public:
  bool Result;
  CheckResult(bool success) : Result(success) {}
};
class Object {
public:
  virtual ~Object();
  virtual void reserved01();
  virtual void reserved02();
  virtual void reserved03();
  virtual void reserved04();
  virtual void reserved05();
  virtual void reserved06();
  virtual void reserved07();
  virtual void reserved08();
  virtual void reserved09();
  virtual void reserved10();
  virtual void reserved11();
  virtual void reserved12();
  virtual void reserved13();
  virtual void reserved14();
  virtual void reserved15();
  virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex) const;
  void *collectorLinks[3];
  unsigned long RefCount;
  Traits *pTraits;
  void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
};
class Class {
public:
  Object &GetPrototype();
};
class Traits {
public:
  struct Interface {
    void (*traitOperations[10])();
    void (*SetupConstructor)(Traits *);
  } *methods;
  char slotData[0x68];
  size_t Flags;
  unsigned TraitsType;
  VM *pVM;
  Class *pConstructor;
  Traits *pParent;
  __forceinline Class &GetConstructor() {
    if (!pConstructor)
      methods->SetupConstructor(this);
    return *pConstructor;
  }
  bool IsInstanceTraits() const { return !(Flags & 32); }
};
namespace Instances {
namespace fl {
class Namespace {
public:
  GlobalSlotIndex GetNextPropIndex(GlobalSlotIndex) const;
};
} // namespace fl
} // namespace Instances
struct ValueData {
  struct WeakProxy {
    unsigned RefCount;
  };
  unsigned long Flags;
  WeakProxy *Bonus;
  union Payload {
    bool boolean;
    unsigned long uint32;
    Object *object;
    Instances::fl::Namespace *ns;
    void *words[2];
  } value;
  ValueData(const ValueData &v)
      : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {}
  explicit ValueData(bool b) : Flags(1), Bonus(0) { value.boolean = b; }
  ValueData(unsigned long flags) : Flags(flags), Bonus(0) {}
};
class Value : public ValueData {
public:
  enum Kind {
    Undefined,
    Boolean,
    UInt = 3,
    LastPlain = 9,
    String = 10,
    Ns,
    Obj,
    LastObject = 15
  };
  Kind GetKind() const { return Kind(Flags & 31); }
  bool IsObject() const { return GetKind() >= Obj && GetKind() <= LastObject; }
  bool IsNull() const {
    return (IsObject() || GetKind() == String) && !value.object;
  }
  Value(unsigned long index) : ValueData(static_cast<unsigned long>(UInt)) {
    value.uint32 = index;
  }
  Value(bool b) : ValueData(b) {}
  Value(Object *p) : ValueData(static_cast<unsigned long>(Obj)) {
    value.object = p;
    if (p)
      p->AddRef();
  }
  struct Pick {};
  Value(const ValueData &v, Pick) : ValueData(v) {}
  static const Value &GetNull();
  void Assign(const Value &);
  Value &operator=(const Value &other) {
    Assign(other);
    return *this;
  }
  CheckResult Convert2UInt32(unsigned long &) const;
  __forceinline ~Value() {
    if (GetKind() > LastPlain) {
      if (static_cast<unsigned char>(Flags >> 9) & 1) {
        WeakProxy *proxy = Bonus;
        if (!--proxy->RefCount)
          DAT_146577eb0->methods->Free(DAT_146577eb0, proxy);
      } else
        ReleaseInternal();
    }
  }

private:
  void ReleaseInternal();
};
struct ValueStack {
  Value *pCurrent;
  char pageInfo[0x18];
  __forceinline void Push(bool hasNext) {
    ValueData tmp(hasNext);
    ++pCurrent;
    new (pCurrent) Value(tmp, Value::Pick());
  }
};
class RegisterIndex {
  size_t index;

public:
  RegisterIndex(unsigned long reg) : index(reg) {}
  unsigned long Get() const { return static_cast<unsigned long>(index); }
  bool operator==(RegisterIndex rhs) const { return Get() == rhs.Get(); }
};
struct ValueRegisterFile {
  void *pStack;
  Value *pCurrent;
  Value &operator[](RegisterIndex reg) { return pCurrent[reg.Get()]; }
};
class VM {
public:
  char vmHeader[0x40];
  ValueStack OpStack;
  ValueRegisterFile RegisterFile;
  enum ErrorID { SameRegister = 1124 };
  class Error {
    ErrorID ID;
    ASString Message;

  public:
    Error(ErrorID, VM &);
  };

private:
  void ThrowErrorInternal(const Error &, const TypeInfo &);

public:
  Traits &GetValueTraits(const Value &) const;
  void exec_hasnext2(unsigned long object_reg, unsigned long index_reg);
};

// src: PC_PDB_2019 0x1420e5ea0
void VM::exec_hasnext2(unsigned long object_reg, unsigned long index_reg) {
  const RegisterIndex indexSlot = index_reg;
  const RegisterIndex objectSlot = object_reg;
  const Value &v = RegisterFile[objectSlot];
  if (indexSlot == objectSlot) {
    ThrowErrorInternal(Error(SameRegister, *this), DAT_142ebdf70);
    return;
  }
  if (v.GetKind() == Value::Undefined || v.IsNull()) {
    OpStack.Push(false);
    return;
  }
  unsigned long ind = 0;
  if (!RegisterFile[indexSlot].Convert2UInt32(ind).Result)
    return;
  if (v.IsObject()) {
    Object *original = v.value.object;
    GlobalSlotIndex next(original->GetNextDynPropIndex(ind));
    Object *object = original;
    for (Traits *traits = original->pTraits; traits && !(next.Index > 0);
         traits = traits->pParent) {
      object = &traits->GetConstructor().GetPrototype();
      next = object->GetNextDynPropIndex(0);
    }
    if (next.Index > 0) {
      if (object != original)
        RegisterFile[objectSlot] = Value(object);
    } else {
      const Value &nullValue = Value::GetNull();
      RegisterFile[objectSlot] = nullValue;
    }
    RegisterFile[indexSlot] = Value(next.Index);
    OpStack.Push(next.Index > 0);
  } else if (v.GetKind() == Value::Ns) {
    GlobalSlotIndex next(v.value.ns->GetNextPropIndex(ind));
    RegisterFile[indexSlot] = Value(next.Index);
    OpStack.Push(next.Index > 0);
  } else {
    Traits *traits = &GetValueTraits(v);
    if (traits->TraitsType == 6 && traits->IsInstanceTraits() && ind <= 1) {
      RegisterFile[indexSlot] = Value(ind + 1);
      OpStack.Push(true);
    } else {
      Object *object;
      GlobalSlotIndex next;
      do {
        object = &traits->GetConstructor().GetPrototype();
        next = object->GetNextDynPropIndex(0);
        traits = traits->pParent;
      } while (traits && !next.Index);
      if (next.Index)
        RegisterFile[objectSlot] = Value(object);
      else {
        const Value &nullValue = Value::GetNull();
        RegisterFile[objectSlot] = nullValue;
      }
      RegisterFile[indexSlot] = Value(next.Index);
      OpStack.Push(next.Index != 0);
    }
  }
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e5ea0
