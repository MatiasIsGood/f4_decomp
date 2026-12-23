// src/f4staging/f4blk_1420e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420ec3c0
#pragma push_macro("SF_INLINE")
namespace f4m_1420ec3c0 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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

        __declspec(noalias) void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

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
        __declspec(noalias) ValueType Pop();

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
                InstanceTraits::Traits& GetITraitsString() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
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

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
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
                enum TraceNullType
                {
                    NullOrNot = 0,
                    NotNull = 2
                };

                Value(InstanceTraits::Traits& tr, TraceNullType isNull) { Bonus = 0; Flags = kInstanceTraits | ((isNull & ~8u) << 5); value.VS.VObj1 = (RefCounted*)&tr; }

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

            // stand-in: only the String class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x210];
                ClassTraits::Traits* TraitsString;
            };

            inline InstanceTraits::Traits& VM::GetITraitsString() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsString->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_pushwith = 0x1c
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
                    void exec_pushwith();

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                };

                // src: PC_PDB_2019 0x1420ec3c0
                void State::exec_pushwith()
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_pushwith);
                    {
                        const Value v = OpStack.Pop();
                        ScopeStack.PushBack(v);
                    }
                    ScopeStack.Back().SetWith();
                }
            }
        }
    }
}
}   // namespace f4m_1420ec3c0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420eca10
namespace f4m_1420eca10 {
// src: PC_PDB_2019 0x1420eca10 (function name, parameter name)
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
            class Value;
            class VSBase;
            class VM;
            class VMAbcFile;
            struct TypeInfo;

            namespace Abc
            {
                struct TraitInfo;
            }

            class GASRefCountBase;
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

                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
                CheckResult SetSlotValue(VM& vm, const Value& v, Object* const obj) const;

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
                struct SlotEntry
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<SlotEntry, 332, ArrayDefaultPolicy> VArray;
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

                CheckResult SetSlotValue(AbsoluteIndex ind, const Value& v, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).SetSlotValue(GetVM(), v, obj);
                }

                VM& GetVM() const { return *pVM; }

                unsigned char unknown060[0x28];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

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

                // the top value of the stack, taken off it
                Value(VSBase& stack);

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


            extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Back)
            class VSBase
            {
                friend class Value;

            public:
                Value& Back() const { return *pCurrent; }
                void Release0() { --pCurrent; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // the top value of the stack moves into the new value, and the stack drops it (the library defines it in its
            // header after the stack class, forced inline)
            __forceinline Value::Value(VSBase& stack)
                : Flags(stack.pCurrent->Flags)
                , Bonus(stack.pCurrent->Bonus)
                , value(stack.pCurrent->value)
            {
                stack.Release0();
            }

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members OpStack, HandleException, the ErrorID enumeration and its enumerators,
            // the nested class Error with ID, Message and its constructor, IsException, ThrowTypeError,
            // ThrowErrorInternal, exec_setabsslot); the members between are gaps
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

                void exec_setabsslot(unsigned __int64 slot_ind);

                unsigned char unknown000[0x28];
                int InInitializer;
                unsigned char unknown02c[0x14];
                ValueStack OpStack;
                unsigned char unknown060[0x48];
                bool HandleException;
                unsigned char unknown0a9[0x227];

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
                        GetVM().ThrowTypeError(VM::Error(
                            v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
                            GetVM()));
                }

            VM& GetVM() const { return VMRef; }
            protected:
                VM& VMRef;
                ValueStack& OpStack;
                Value& Back() const { return OpStack.Back(); }
            };

            // src: PDB 1.10.155 (struct, base, member ArgValue; the value is taken off the stack, not checked)
            struct ReadValue : public StackReader
            {
                ReadValue(VM& vm)
                    : StackReader(vm)
                    , ArgValue(OpStack)
                {
                }

                Value ArgValue;
            };

            // src: PDB 1.10.155 (struct, base, member ArgObject; the object under the value is taken off the stack and
            // checked)
            struct ReadValueObject : public ReadValue
            {
                ReadValueObject(VM& vm)
                    : ReadValue(vm)
                    , ArgObject(OpStack)
                {
                    CheckObject(ArgObject);
                }

                ~ReadValueObject();

                const Value ArgObject;
            };

            // src: PC_PDB_2019 0x1420eca10 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_setabsslot(unsigned __int64 slot_ind)
            {
                ReadValueObject args(*this);

                if (IsException())
                    return;

                Object& holder = *args.ArgObject.GetObject();

                holder.GetTraits().SetSlotValue(AbsoluteIndex(slot_ind - 1), args.ArgValue, &holder).DoNotCheck();
            }
        }
    }
}
}   // namespace f4m_1420eca10
