// src/f4staging/f4blk_142060000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <string.h>

// @f4 0x142062330
namespace f4m_142062330 {
// src: PC_PDB_2019 0x142062330 (function name)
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

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                // a copy of another value over this one
                void Assign(const Value& other);

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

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


            // src: PDB 1.10.155 (class, base)
            class Traits : public GASRefCountBase
            {
            public:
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

                // src: PDB 1.10.155 (classes, base)
                class Function : public Traits
                {
                };

                namespace fl
                {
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

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                };
            }

            namespace Abc
            {
                // src: PDB 1.10.155 (class, the OpCode enumeration and the op_call enumerator)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_call = 0x41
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
                class StackReader;
                struct ReadArgs;
            }

            // src: PDB 1.10.155 (class, the traits members, the getters, GetFunctReturnType); the members between are gaps
            class VM
            {
                friend class TR::State;

            public:
                const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean.GetPtr(); }
                const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber.GetPtr(); }
                const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt.GetPtr(); }
                const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint.GetPtr(); }

                InstanceTraits::Traits& GetITraitsBoolean() const { return GetClassTraitsBoolean().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsNumber() const { return GetClassTraitsNumber().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsSInt() const { return GetClassTraitsSInt().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsUInt() const { return GetClassTraitsUInt().GetInstanceTraits(); }

                unsigned char unknown000[0x30];
                MemoryHeap* const MHeap;
                unsigned char unknown038[0x1e8 - 0x38];
                SPtr<ClassTraits::Function> TraitsFunction;
                SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
                SPtr<ClassTraits::fl::Number> TraitsNumber;
                SPtr<ClassTraits::fl::int_> TraitsInt;
                SPtr<ClassTraits::fl::uint> TraitsUint;

            private:
                InstanceTraits::Traits& GetFunctReturnType(const Value& value, VMAppDomain& appDomain);
            };

            // src: PDB 1.10.155 (class, member CF, GetFile, GetVM, CanBeNull, PushNewOpCode)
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

                void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg);

                unsigned char unknown000[0x20];
                const CallFrame& CF;
                unsigned char unknown028[0x110];
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to ScopeStack, GetTracer, GetFile, GetVM, CanBeNull, PopOpValue,
                // PushOp, exec_call)
                class State
                {
                    friend class StackReader;

                public:
                    void exec_call(unsigned long arg_count);

                    const Value& GetOpValue(unsigned __int64 ind) const { return OpStack[ind]; }

                    Value PopOpValue() { return OpStack.Pop(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                private:
                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return GetTracer().GetFile(); }
                    VM& GetVM() const { return GetTracer().GetVM(); }

                    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const { return GetTracer().CanBeNull(tr); }

                    Tracer* pTracer;
                    unsigned __int64 BCP;
                    unsigned __int64 OpcodeCP;
                    unsigned char unknown018[0x20];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    unsigned char unknown058[0x30];
                };

                // src: PDB 1.10.155 (class, members VMRef, StateRef and Num, HaveRead)
                class StackReader
                {
                public:
                    StackReader(VM& vm, State& s) : VMRef(vm), StateRef(s), Num(0) {}

                protected:
                    VM& GetVM() const { return VMRef; }
                    State& GetState() const { return StateRef; }
                    ArrayDH<Value, 2, ArrayDefaultPolicy>& GetOpStack() const { return StateRef.OpStack; }
                    void HaveRead(int n) { Num += n; }

                private:
                    VM& VMRef;
                    State& StateRef;
                    int Num;
                };

                // src: PDB 1.10.155 (struct, members ArgNum, CallArgs and FixedArr, the constructor and destructor)
                struct ReadArgs : public StackReader
                {
                    ReadArgs(VM& vm, State& s, unsigned long arg_count);
                    ~ReadArgs();

                private:
                    const unsigned ArgNum;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
                    Value FixedArr[8];
                };

                // src: PDB 1.10.155 (structs, members ArgObject and value, the constructors)
                struct ReadArgsObject : public ReadArgs
                {
                    ReadArgsObject(VM& vm, State& s, unsigned long arg_count)
                        : ReadArgs(vm, s, arg_count)
                        , ArgObject(s.PopOpValue())
                    {
                        HaveRead(1);
                    }

                    Value ArgObject;
                };

                struct ReadArgsObjectValue : public ReadArgsObject
                {
                    ReadArgsObjectValue(VM& vm, State& s, unsigned long arg_count)
                        : ReadArgsObject(vm, s, arg_count)
                        , value(s.PopOpValue())
                    {
                        HaveRead(1);
                    }

                    const Value value;
                };
            }


            // src: PC_PDB_2019 0x142062330 (function name, parameter names)
            // The arguments of a call taken off the operand stack: up to eight go to the fixed slots, more to the array;
            // the stack is then that much shorter and the count read is noted (written after the Scaleform GFx 4.3 source)
            TR::ReadArgs::ReadArgs(VM& vm, State& s, unsigned long arg_count)
                : StackReader(vm, s)
                , ArgNum(arg_count)
                , CallArgs(GetVM().MHeap)
            {
                if (arg_count)
                {
                    const unsigned __int64 size = GetOpStack().GetSize();

                    if (arg_count <= 8)
                    {
                        unsigned j = 0;

                        for (unsigned __int64 i = size - arg_count; i < size; ++i, ++j)
                            FixedArr[j] = GetState().GetOpValue(i);
                    }
                    else
                    {
                        for (unsigned __int64 i = size - arg_count; i < size; ++i)
                            CallArgs.PushBack(GetState().GetOpValue(i));
                    }

                    GetOpStack().Resize(size - arg_count);
                }

                HaveRead(arg_count);
            }


        }
    }

}
}   // namespace f4m_142062330

// @f4 0x142062cb0
#pragma push_macro("SF_INLINE")
namespace f4m_142062cb0 {
// Scaleform marks its small header inlines SF_INLINE.
#define SF_INLINE __forceinline

// Scaleform/GFx/AS3/AS3_All.cpp

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void Free(void* p);   // slot 12
};

// Scaleform::Memory::pGlobalHeap (runtime-initialized).
extern MemoryHeap* DAT_146577eb0;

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
class VMFile;
class Value;
class ValueStack;

namespace Abc { class Multiname; }

struct WeakProxy
{
    int RefCount;
};

// Value::ReleaseInternal (unbound).
void FUN_1420c6890(Value* v);

class Value
{
public:
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    struct PickTag {};
    Value() {}
    SF_INLINE Value(ValueStack& s, PickTag);

    SF_INLINE ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    int  GetKind() const      { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const    { return ((Flags >> 9) & 1) != 0; }
    bool IsUndefined() const  { return GetKind() == 0; }
    bool IsObjectKind() const
    {
        const int k = GetKind();
        return (k >= 12 && k <= 15) || k == 10;
    }
    bool IsNull() const       { return IsObjectKind() && VS._1.pData == nullptr; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    SF_INLINE void ReleaseInternal()
    {
        if (IsWeakRef())
        {
            WeakProxy* pProxy = pWeakProxy;
            if (--pProxy->RefCount == 0)
                DAT_146577eb0->Free(pProxy);
            Flags &= ~(kKindMask | kWeakRef);
            pWeakProxy = nullptr;
            VS._1.pData = nullptr;
            VS._2.pData = nullptr;
        }
        else
            FUN_1420c6890(this);
    }

    SF_INLINE void PickUnsafe(ValueStack& s);

    union V1 { void* pData; };
    union V2 { void* pData; };
    struct VStruct
    {
        V1 _1;
        V2 _2;
    };

    unsigned int Flags;       // 0x00
    WeakProxy*   pWeakProxy;  // 0x08
    VStruct      VS;          // 0x10
};

class ValueStack
{
public:
    Value& Top0() { return *pCurrent; }
    void PopBack() { --pCurrent; }

    Value* pCurrent;  // 0x00
};

SF_INLINE Value::Value(ValueStack& s, PickTag)
{
    PickUnsafe(s);
    s.PopBack();
}

SF_INLINE void Value::PickUnsafe(ValueStack& s)
{
    Flags = s.Top0().Flags;
    pWeakProxy = s.Top0().pWeakProxy;
    VS = s.Top0().VS;
}

class Multiname
{
public:
    Multiname(VMFile& file, const Abc::Multiname& mn);
    ~Multiname();

    void* pUnknown00;  // 0x00
    void* pUnknown08;  // 0x08
    void* pUnknown10;  // 0x10
    void* pUnknown18;  // 0x18
    void* pUnknown20;  // 0x20
    void* pUnknown28;  // 0x28
};

class VM
{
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

class VMFile
{
public:
    VM& GetVM() const { return VMRef; }

    void* pUnknown00;  // 0x00
    void* pUnknown08;  // 0x08
    void* pUnknown10;  // 0x10
    void* pUnknown18;  // 0x18
    void* pUnknown20;  // 0x20
    VM&   VMRef;       // 0x28
};

class StackReader
{
public:
    StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}
    VM& GetVM() const { return VMRef; }

protected:
    void Read(Multiname& obj);

    VM&         VMRef;    // 0x00
    ValueStack& OpStack;  // 0x08
};

class ReadValue : public StackReader
{
public:
    SF_INLINE ReadValue(VMFile& file)
        : StackReader(file.GetVM())
        , ArgValue(OpStack, Value::PickTag())
    {
    }

    Value ArgValue;  // 0x10
};

class MnReader
{
};

class ReadValueMn : public ReadValue, public MnReader
{
public:
    ReadValueMn(VMFile& file, const Abc::Multiname& mn);

    Multiname ArgMN;  // 0x30
};

// src: PC_PDB_2019 0x142062cb0
ReadValueMn::ReadValueMn(VMFile& file, const Abc::Multiname& mn)
    : ReadValue(file)
    , ArgMN(file, mn)
{
    Read(ArgMN);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142062cb0
#pragma pop_macro("SF_INLINE")
