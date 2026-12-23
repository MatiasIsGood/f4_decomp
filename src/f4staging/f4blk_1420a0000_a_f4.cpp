// src/f4staging/f4blk_1420a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420aa6c0
namespace f4m_1420aa6c0 {
// src: PC_PDB_2019 0x1420aa6c0 (function name, parameter names)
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

    // src: PDB 1.10.155 (members)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (the array of the global heap with a statistics id; operator[])
    template <class T, int Id, class Sizing>
    class ArrayLH
    {
    public:
        const T& operator[](unsigned __int64 i) const { return Storage.Data[i]; }

        ArrayDataBase<T, AllocatorLH<T, Id>, Sizing> Storage;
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

        // src: PDB 1.10.155 (the default instruction set)
        typedef SSE::InstructionSet IS;
    }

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
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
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

            // src: PDB 1.10.155 (class, base)
            class Object : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x20];
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor from a number, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 v) : Index(v) {}

                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
            // AddRefInternal, Release, ReleaseInternal, Assign)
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

                // the library declares the copy constructor, the tracer constructors, AddRef and Release
                // force-inlined (SF_INLINE)
                __forceinline Value(const Value& other)
                    : Flags(other.Flags)
                    , Bonus(other.Bonus)
                    , value(other.value)
                {
                    other.AddRef();
                }

                __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
                    : Flags(kInstanceTraits)
                    , value(tr)
                {
                    SetTraceNullType(isNull);
                    SetWith(false);
                }

                __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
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

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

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

                __forceinline void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

                __forceinline void Release()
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

            // src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
            // @f4-second-body 0x142080fd0
            // A copy of another value over this one: what it held is let go, the copy's reference is taken
            void Value::Assign(const Value& other)
            {
                if (&other != this)
                {
                    Release();
                    SIMD::IS::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }

            // src: PDB 1.10.155 (class, members VTMethods and its element array, GetRaw, GetValue)
            class VTable
            {
            public:
                const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
                Value GetValue(AbsoluteIndex ind) const;

            private:
                Traits* pTraits;
                ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
            };

            // src: PDB 1.10.155 (class, base, GetVT)
            class Traits : public GASRefCountBase
            {
            public:
                VTable& GetVT() const;

                unsigned char unknown028[0xa0];
            };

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
            }

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                };

                // src: PDB 1.10.155 (classes, base)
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

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base, members ThunkTraits, ThunkFunctionTraits and VTableTraits, the getters)
                class Function : public Traits
                {
                public:
                    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
                    InstanceTraits::ThunkFunction& GetThunkFunctionTraits() const { return *ThunkFunctionTraits.GetPtr(); }
                    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Thunk> ThunkTraits;
                    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
                    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
                    SPtr<InstanceTraits::VTableInd> VTableTraits;
                };
            }

            namespace ClassTraits
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (classes, base)
                    class Object : public Traits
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

            // src: PDB 1.10.155 (class, the bit fields and members, the binding-type enumerators, IsCode, IsClass,
            // IsClassType, GetBindingType, GetAValueInd, GetDataType)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray = 1,
                    BT_Value = 2,
                    BT_ObjectAS = 3,
                    BT_ObjectCpp = 4,
                    BT_Boolean = 5,
                    BT_Int = 6,
                    BT_UInt = 7,
                    BT_Number = 8,
                    BT_String = 9,
                    BT_ConstChar = 10,
                    BT_Code = 11,
                    BT_Get = 12,
                    BT_Set = 13,
                    BT_GetSet = 14
                };

                bool IsCode() const { return GetBindingType() > BT_ConstChar; }

                // classes live in a global object as value arrays, or are declared as class traits
                bool IsClass() const { return BindType == BT_ValueArray || (TI && TI->GetType() == Abc::TraitInfo::tClass); }

                bool IsClassType() const;
                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
                AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }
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

            // src: PDB 1.10.155 (class, member pFile, GetFile)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x58];
            };

            namespace TR
            {
                class State;
            }

            // src: PDB 1.10.155 (class, the ErrorID enumerator, the nested class Error with ID, Message and its
            // constructor, ThrowVerifyError, ThrowErrorInternal, GetFunctReturnType); the members between are gaps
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

                const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction.GetPtr(); }

                const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean.GetPtr(); }
                const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber.GetPtr(); }
                const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt.GetPtr(); }
                const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint.GetPtr(); }

                InstanceTraits::Traits& GetITraitsBoolean() const { return GetClassTraitsBoolean().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsNumber() const { return GetClassTraitsNumber().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsSInt() const { return GetClassTraitsSInt().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsUInt() const { return GetClassTraitsUInt().GetInstanceTraits(); }

                unsigned char unknown000[0x1e8];
                SPtr<ClassTraits::Function> TraitsFunction;
                SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
                SPtr<ClassTraits::fl::Number> TraitsNumber;
                SPtr<ClassTraits::fl::int_> TraitsInt;
                SPtr<ClassTraits::fl::uint> TraitsUint;

            private:
                InstanceTraits::Traits& GetFunctReturnType(const Value& value, VMAppDomain& appDomain);
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

            namespace TR
            {
                class State;
            }

            // src: PDB 1.10.155 (class, member CF, GetFile, GetVM)
            class Tracer
            {
            public:
                VMAbcFile& GetFile() const { return CF.GetFile(); }
                VM& GetVM() const { return GetFile().GetVM(); }

                // null-ability of a traced value of the given type: the numeric and boolean types hold no null
                Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const
                {
                    return IsNotNullableType(&tr) ? Value::NotNull : Value::NullOrNot;
                }

            private:
                InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
                InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
                InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
                InstanceTraits::Traits& GetBooleanType() const { return GetVM().GetITraitsBoolean(); }

                bool IsNumberType(const Traits* tr) const { return tr == &GetNumberType(); }
                bool IsSIntType(const Traits* tr) const { return tr == &GetSIntType(); }
                bool IsUIntType(const Traits* tr) const { return tr == &GetUIntType(); }
                bool IsNumericType(const Traits* tr) const { return IsSIntType(tr) || IsUIntType(tr) || IsNumberType(tr); }
                bool IsNotNullableType(const InstanceTraits::Traits* tr) const { return IsNumericType(tr) || tr == &GetBooleanType(); }

                unsigned char unknown000[0x20];
                const CallFrame& CF;
                unsigned char unknown028[0x110];
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to pTracer, GetTracer, GetFile, GetVM, GetFunctType, CanBeNull,
                // GetPropertyType)
                class State
                {
                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return GetTracer().GetFile(); }
                    VM& GetVM() const { return GetTracer().GetVM(); }

                    InstanceTraits::Traits& GetFunctType(const Value& value) const;
                    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

                    CheckResult GetPropertyType(const Traits& obj_traits, const SlotInfo& si, Value& type) const;

                    Tracer* pTracer;
                    unsigned char unknown008[0x80];
                };
            }

            // The value a vtable slot gives out: a method index becomes a vtable-index value of the table's traits,
            // anything else is copied
            // src: PC_PDB_2019 0x1420ae590 (function name, parameter name)
            // @f4-second-body 0x1420ae590
            // written after the Scaleform GFx 4.3 source
            Value VTable::GetValue(AbsoluteIndex ind) const
            {
                const Value& m = VTMethods[ind.Get()];

                if (m.GetKind() == Value::kMethodInd)
                    return Value(static_cast<long>(ind.Get()), *pTraits, Value::kVTableInd);

                return m;
            }

            // Whether a traced value of the given type can be null (the tracer decides)
            // src: PC_PDB_2019 0x142082ac0 (function name, parameter name)
            // @f4-second-body 0x142082ac0
            // written after the Scaleform GFx 4.3 source
            Value::TraceNullType TR::State::CanBeNull(const InstanceTraits::Traits& tr) const
            {
                return GetTracer().CanBeNull(tr);
            }

            // The traits of a function value: its own kind of function traits, else the plain function's
            // src: PC_PDB_2019 0x1420a6850 (function name, parameter name)
            // @f4-second-body 0x1420a6850
            // written after the Scaleform GFx 4.3 source
            InstanceTraits::Traits& TR::State::GetFunctType(const Value& value) const
            {
                switch (value.GetKind())
                {
                case Value::kThunk:
                    return GetVM().GetClassTraitsFunction().GetThunkTraits();
                case Value::kThunkClosure:
                    return GetVM().GetClassTraitsFunction().GetThunkFunctionTraits();
                case Value::kVTableInd:
                case Value::kVTableIndClosure:
                    return GetVM().GetClassTraitsFunction().GetVTableTraits();
                default:
                    break;
                }

                return GetVM().GetClassTraitsFunction().GetInstanceTraits();
            }

            // The type a property of an object gives: a function's type, a function return type, a class, or the
            // slot's declared type (a missing class is a verify error)
            // src: PC_PDB_2019 0x1420aa6c0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            CheckResult TR::State::GetPropertyType(const Traits& obj_traits, const SlotInfo& si, Value& type) const
            {
                if (si.IsCode() && si.GetAValueInd().IsValid())
                {
                    if (si.GetBindingType() == SlotInfo::BT_Code)
                    {
                        InstanceTraits::Traits& tr = GetFunctType(obj_traits.GetVT().GetValue(si.GetAValueInd()));
                        type = Value(tr, CanBeNull(tr));
                    }
                    else
                    {
                        InstanceTraits::Traits& tr = GetVM().GetFunctReturnType(obj_traits.GetVT().GetRaw(si.GetAValueInd()), GetFile().GetAppDomain());
                        type = Value(tr, CanBeNull(tr));
                    }

                    return true;
                }

                VM& vm = GetVM();
                const ClassTraits::Traits* ctr = si.GetDataType(vm);

                if (ctr == 0)
                {
                    vm.ThrowVerifyError(VM::Error(VM::eClassNotFoundError, vm));
                    return false;
                }

                if (si.IsClass() || si.IsClassType())
                    type = Value(const_cast<ClassTraits::Traits&>(*ctr), Value::NotNull);
                else
                {
                    InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
                    type = Value(itr, CanBeNull(itr));
                }

                return true;
            }
        }
    }
}
}   // namespace f4m_1420aa6c0

// @f4 0x1420aa950
namespace f4m_1420aa950 {
// src: PC_PDB_2019 0x1420aa950
// Scaleform::GFx::AS3::GetPropertyUnsafe(VM&, const Value& _this, const Multiname& prop_name, Value& value)

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr); // +0x60
};

namespace GFx
{
namespace AS3
{
class VM;
class Multiname;
class VTable;
class Value;

struct CheckResult
{
    bool Result;

    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

struct WeakProxy
{
    int32_t RefCount;
};

class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value); // +0x18
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);       // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

    void* pRCCollector;
    void* pPrev;
    void* pNext;
    uint32_t RefCount; // +0x20
};
}
}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
void FUN_1420c6890(Scaleform::GFx::AS3::Value* value); // Value::ReleaseInternal

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
// The 16-byte payload of a Value.
struct ValueUnion
{
    Object* VObj;
    void* V2;

    ValueUnion() {}
    ValueUnion(Object* object) : VObj(object) {}
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunkFunction = 9,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kNamespace = 15
    };

    uint32_t Flags;
    WeakProxy* pWeakProxy; // Bonus
    ValueUnion value;

    Value() : Flags(0), pWeakProxy(0) {}
    ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    void SetKind(KindType kind) { Flags = (Flags & ~0x1fu) | kind; }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsObjectKind() const
    {
        switch (GetKind())
        {
        case kObject:
        case kClass:
        case kFunction:
        case kNamespace:
            return true;
        default:
            return false;
        }
    }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return value.VObj; }

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
            }
            else
                FUN_1420c6890(this);
        }
    }

    void PickUnsafe(Object* object)
    {
        SetKind(kObject);
        value = ValueUnion(object);
        if (object)
            object->AddRef();
    }

    void FUN_142081400(const Value& other); // Value::AssignUnsafe
};

class SlotInfo
{
public:
    enum ValTarget
    {
        valGet = 0
    };

    CheckResult FUN_1420ac900(VM& vm, Value& value, const Value& _this, const VTable* vt, ValTarget vtt) const; // GetSlotValueUnsafe
};

class PropRef
{
public:
    enum
    {
        kSlotInfo = 0,
        kAsValue = 1,
        kAsObject = 2
    };

    uintptr_t pSI;    // SlotInfo*, Value* or Object*, kind in the low two bits
    uint64_t SlotIndex;
    Value This;

    PropRef() : pSI(0), SlotIndex(0) {}

    bool IsAsValue() const { return (pSI & 1) != 0; }
    bool IsAsObject() const { return (pSI & 2) != 0; }

    bool IsFound() const
    {
        if (This.IsUndefined())
            return false;
        if (IsAsValue() && (pSI & ~uintptr_t(1)) == 0)
            return false;
        if (IsAsObject() && (pSI & ~uintptr_t(2)) == 0)
            return false;
        return true;
    }
};

void FUN_14209b410(PropRef& result, VM& vm, const Value& _this, const Multiname& mn, int attr); // FindObjProperty
}
}
}

using namespace Scaleform::GFx::AS3;

CheckResult FUN_1420aa950(VM& vm, const Value& _this, const Multiname& prop_name, Value& value)
{
    if (_this.IsObjectKind() && _this.GetObject())
        return _this.GetObject()->GetProperty(prop_name, value);

    PropRef prop;
    FUN_14209b410(prop, vm, _this, prop_name, 0);
    if (!prop.IsFound())
        return false;

    bool result = true;
    switch (prop.pSI & 3)
    {
    case PropRef::kSlotInfo:
        result = reinterpret_cast<const SlotInfo*>(prop.pSI)->FUN_1420ac900(vm, value, prop.This, 0, SlotInfo::valGet);
        break;
    case PropRef::kAsValue:
        value.FUN_142081400(*reinterpret_cast<Value*>(prop.pSI & ~uintptr_t(1)));
        break;
    case PropRef::kAsObject:
        value.PickUnsafe(reinterpret_cast<Object*>(prop.pSI & ~uintptr_t(2)));
        break;
    }
    return result;
}
}   // namespace f4m_1420aa950
