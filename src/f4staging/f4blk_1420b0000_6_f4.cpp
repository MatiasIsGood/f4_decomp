// src/f4staging/f4blk_1420b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420b6030
#pragma push_macro("SF_INLINE")
namespace f4m_1420b6030 {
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

            namespace ClassTraits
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
                InstanceTraits::Traits& GetITraitsBoolean() const;
                InstanceTraits::Traits& GetITraitsNumber() const;
                InstanceTraits::Traits& GetITraitsSInt() const;
                InstanceTraits::Traits& GetITraitsUInt() const;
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
                typedef double Number;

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

                enum TraceNullType
                {
                    NotNull = 0,
                    Null = 1,
                    NullOrNot = 2
                };

                Value(InstanceTraits::Traits& tr, TraceNullType isNull) { Bonus = 0; Flags = kInstanceTraits | ((isNull & ~8u) << 5); value.VS.VObj1 = (RefCounted*)&tr; }
                Value(ClassTraits::Traits& tr, TraceNullType isNull) { Bonus = 0; Flags = kClassTraits | ((isNull & ~8u) << 5); value.VS.VObj1 = (RefCounted*)&tr; }
                TraceNullType GetTraceNullType() const { return static_cast<TraceNullType>((Flags >> 5) & 3); }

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

            // stand-in: the class traits of the primitive types
            struct VMTraitsTable
            {
                char unk00[0x1f0];
                ClassTraits::Traits* TraitsBoolean;
                ClassTraits::Traits* TraitsNumber;
                ClassTraits::Traits* TraitsSInt;
                ClassTraits::Traits* TraitsUInt;
            };

            inline InstanceTraits::Traits& VM::GetITraitsBoolean() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsBoolean->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsSInt() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsSInt->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsUInt() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsUInt->GetInstanceTraits(); }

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
                VM& GetVM() const { return pContext->pFile->GetVM(); }
                bool IsNotNullableType(const InstanceTraits::Traits& tr) const
                {
                    const VM& vm = GetVM();
                    return &tr == &vm.GetITraitsSInt() || &tr == &vm.GetITraitsUInt() || &tr == &vm.GetITraitsNumber() || &tr == &vm.GetITraitsBoolean();
                }
                void JoinSNodesUpdateType(Value& to, const Value& from, ClassTraits::Traits& tr) const;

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

            // src: PC_PDB_2019 0x1420b6030
            void Tracer::JoinSNodesUpdateType(Value& to, const Value& from, ClassTraits::Traits& tr) const
            {
                Value::TraceNullType isNull = IsNotNullableType(tr.GetInstanceTraits()) ? Value::NotNull : Value::NullOrNot;
                if (isNull != Value::NotNull)
                    isNull = to.GetTraceNullType() == from.GetTraceNullType() ? to.GetTraceNullType() : Value::NullOrNot;
                to.Assign(Value(tr, isNull));
            }
        }
    }
}
}   // namespace f4m_1420b6030
#pragma pop_macro("SF_INLINE")

// @f4 0x1420b6140
#pragma push_macro("SF_INLINE")
namespace f4m_1420b6140 {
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
                InstanceTraits::Traits& GetITraitsBoolean() const;
                InstanceTraits::Traits& GetITraitsNumber() const;
                InstanceTraits::Traits& GetITraitsSInt() const;
                InstanceTraits::Traits& GetITraitsUInt() const;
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

                enum TraceNullType
                {
                    NotNull = 0,
                    Null = 1,
                    NullOrNot = 2
                };

                Value(InstanceTraits::Traits& tr, TraceNullType isNull) { Bonus = 0; Flags = kInstanceTraits | ((isNull & ~8u) << 5); value.VS.VObj1 = (RefCounted*)&tr; }
                TraceNullType GetTraceNullType() const { return static_cast<TraceNullType>((Flags >> 5) & 3); }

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

            // stand-in: the class traits of the primitive types
            struct VMTraitsTable
            {
                char unk00[0x1f0];
                ClassTraits::Traits* TraitsBoolean;
                ClassTraits::Traits* TraitsNumber;
                ClassTraits::Traits* TraitsSInt;
                ClassTraits::Traits* TraitsUInt;
            };

            inline InstanceTraits::Traits& VM::GetITraitsBoolean() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsBoolean->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsSInt() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsSInt->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsUInt() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsUInt->GetInstanceTraits(); }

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
                VM& GetVM() const { return pContext->pFile->GetVM(); }
                bool IsNotNullableType(const InstanceTraits::Traits& tr) const
                {
                    const VM& vm = GetVM();
                    return &tr == &vm.GetITraitsSInt() || &tr == &vm.GetITraitsUInt() || &tr == &vm.GetITraitsNumber() || &tr == &vm.GetITraitsBoolean();
                }
                void JoinSNodesUpdateType(Value& to, const Value& from, InstanceTraits::Traits& tr) const;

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

            // src: PC_PDB_2019 0x1420b6140
            void Tracer::JoinSNodesUpdateType(Value& to, const Value& from, InstanceTraits::Traits& tr) const
            {
                Value::TraceNullType isNull = IsNotNullableType(tr) ? Value::NotNull : Value::NullOrNot;
                if (isNull != Value::NotNull)
                    isNull = to.GetTraceNullType() == from.GetTraceNullType() ? to.GetTraceNullType() : Value::NullOrNot;
                to.Assign(Value(tr, isNull));
            }
        }
    }
}
}   // namespace f4m_1420b6140
#pragma pop_macro("SF_INLINE")

// @f4 0x1420b6580
namespace f4m_1420b6580 {
// src: PC_PDB_2019 0x1420b6580 (function name, the locals ccinfo, appDomain and rh)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
class AmpStats;

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignment from a new object, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem& operator*() const { return *pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
template <class Owned>
class AutoPtr
{
public:
    Owned* GetPtr() const { return pObject; }

private:
    Owned* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void Release() const;
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, the atomic value)
template <class Num>
class AtomicValueBase
{
public:
    volatile Num Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Num>
class AtomicInt : public AtomicValueBase<Num>
{
};

class MemoryHeap;

namespace GFx
{
// src: PDB 1.10.155 (struct, the member pData)
struct ASStringNode
{
    const char* pData;
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, ToCStr)
class ASConstString : protected ASStringNodeHolder
{
public:
    const char* ToCStr() const { return pNode->pData; }
};

// src: PDB 1.10.155 (class, base)
class ASString : public ASConstString
{
};

class MovieImpl;
class MovieDefImpl;
class LogState;
class DisplayObjContainer;
class InteractiveObject;
class DisplayObjectBase;
class AvmInteractiveObjBase;
class AvmDisplayObjContainerBase;

// src: PDB 1.10.155 (class template, the virtual destructor, the verbose switch and the warning log)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    void LogScriptWarning(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the first five virtual slots, GetLogState)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    Ptr<LogState> GetLogState() const;
};

// src: PDB 1.10.155 (class, base, the member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None = 0
    };
    StateType SType;
};

// src: PDB 1.10.155 (class, bases)
class LogState : public State, public LogBase<LogState>
{
};

// src: PDB 1.10.155 (class, base)
class Task : public RefCountBase<Task, 2>
{
};

// src: PDB 1.10.155 (class, base, the two members the loader calls)
class MoviePreloadTask : public Task
{
public:
    MovieDefImpl* GetMoiveDefImpl();
    bool IsDone() const;
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask = 0xffff,
        IdType_Bit_TypeMask = 0xfff0000,
        IdType_Bit_SWF = 0,
        IdType_Bit_Static = 0x10000,
        IdType_Bit_Export = 0x20000,
        IdType_Bit_GenMask = 0x30000,
        IdType_Bit_TypeShift = 0x12,
        InvalidId = 0x40000
    };
    explicit ResourceId() : Id(InvalidId) {}
    explicit ResourceId(unsigned long value) : Id(value) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned long Id;
};

class ResourceLibBase;

// src: PDB 1.10.155 (class, base, members RefCount and pLib, its first virtual slots, Release, the type of a resource)
class Resource : public NewOverrideBase<2>
{
public:
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x80,
        RT_None = 0,
        RT_Image = 1,
        RT_Font = 2,
        RT_MovieDef = 3,
        RT_SoundSample = 4,
        RT_MovieDataDef = 0x80,
        RT_ButtonDef = 0x81,
        RT_TextDef = 0x82,
        RT_EditTextDef = 0x83,
        RT_SpriteDef = 0x84,
        RT_ShapeDef = 0x85,
        RT_VideoDef = 0x86,
        RT_TypeCode_Mask = 0xff00,
        RT_TypeCode_Shift = 8
    };
    virtual ~Resource();
    virtual void unknown008();
    virtual unsigned int GetResourceTypeCode() const;
    virtual void unknown018();
    void Release();
    ResourceType GetResourceType() const { return static_cast<ResourceType>((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift); }
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base)
class ImageResource : public Resource
{
};

class ResourceBinding;

// src: PDB 1.10.155 (class, the handle of a resource, its constructor and destructor, GetResource)
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer = 0,
        RH_Index = 1
    };
    ResourceHandle() : HType(RH_Pointer), pResource(0) {}
    ~ResourceHandle()
    {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
    Resource* GetResource(const ResourceBinding*) const;
    HandleType HType;
    union
    {
        unsigned int BindIndex;
        Resource* pResource;
    };
};

class CharacterDef;

// src: PDB 1.10.155 (struct, members, the constructor)
struct CharacterCreateInfo
{
    CharacterCreateInfo(CharacterDef* def, MovieDefImpl* bindDef) : pCharDef(def), pBindDefImpl(bindDef), pResource(0) {}
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

// src: PDB 1.10.155 (class, base, the identifier)
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown = 0,
        Shape = 1,
        MovieData = 2,
        Sprite = 3,
        TextField = 4,
        StaticText = 5,
        Button = 6,
        Video = 7,
        Bitmap = 8,
        EmptySprite = 9
    };
    enum
    {
        CharId_ImageMovieDef_ImageResource = 0
    };
    ResourceId Id;
};

// src: PDB 1.10.155 (class, base)
class TimelineDef : public CharacterDef
{
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (struct, members FileLength and the rest as one gap)
struct MovieHeaderData
{
    unsigned long FileLength;
    unsigned char unknown004[0x7c];
};

// src: PDB 1.10.155 (class, bases, the constants of the file attributes, the virtual slots up to GetVersion)
class MovieDef : public Resource, public StateBag
{
public:
    enum FileAttrFlags
    {
        FileAttr_UseNetwork = 1,
        FileAttr_UseActionScript3 = 8,
        FileAttr_HasMetadata = 0x10
    };
    virtual unsigned int GetVersion() const = 0;
};

// src: PDB 1.10.155 (class, bases, members MovieType and pData; its nested load data)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MT_Empty = 0,
        MT_Flash = 1,
        MT_Image = 2
    };
    // src: PDB 1.10.155 (class, base, the members the loader reads)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    public:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, the members the loader reads)
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        bool GetResourceHandle(ResourceHandle*, ResourceId) const;
        unsigned char unknown038[0x18];
        MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char unknown0d4[0x13c];
    };
    unsigned int GetFileBytes() const { return pData->Header.FileLength; }
    int GetASVersion() const { return (pData->FileAttributes & MovieDef::FileAttr_UseActionScript3) ? 3 : 2; }
    bool GetResourceHandle(ResourceHandle* handle, ResourceId id) const { return pData->GetResourceHandle(handle, id); }
    unsigned char unknown028[0x10];
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, the resources of a movie definition, as one gap)
class ResourceBinding
{
public:
    MemoryHeap* pHeap;
    unsigned char unknown008[0x48];
};

// src: PDB 1.10.155 (class, base, the bind states, the members after the resource binding)
class MovieDefImpl : public MovieDef
{
public:
    enum BindStateType
    {
        BS_NotStarted = 0,
        BS_InProgress = 1,
        BS_Finished = 2,
        BS_Canceled = 3,
        BS_Error = 4,
        BS_StateMask = 0xf,
        BSF_Frame1Loaded = 0x100,
        BSF_LastFrameLoaded = 0x200
    };
    // src: PDB 1.10.155 (class, base, members pDataDef, LoadFlags, ResourceBinding, BindState and BytesLoaded, the accessors of the bind state)
    class BindTaskData : public RefCountBase<BindTaskData, 2>
    {
    public:
        MovieDataDef* GetDataDef() const { return pDataDef; }
        BindStateType GetBindStateType() const { return (BindStateType)(BindState & BS_StateMask); }
        unsigned int GetBindStateFlags() const { return BindState & ~BS_StateMask; }
        unsigned long GetBytesLoaded() const { return BytesLoaded; }
        MemoryHeap* pHeap;
        Ptr<MovieDataDef> pDataDef;
        MovieDefImpl* pDefImpl_Unsafe;
        unsigned int LoadFlags;
        GFx::ResourceBinding ResourceBinding;
        unsigned char unknown080[0x60];
        volatile unsigned int BindState;
        unsigned char unknown0e4[0x10];
        volatile unsigned long BytesLoaded;
        unsigned char unknown0f8[8];
    };
    MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }
    unsigned int GetFileBytes() const { return GetDataDef()->GetFileBytes(); }
    unsigned long GetBytesLoaded() const { return pBindData->GetBytesLoaded(); }
    GFx::ResourceBinding& GetResourceBinding() { return pBindData->ResourceBinding; }
    unsigned char unknown020[0x18];
    Ptr<BindTaskData> pBindData;
};

// src: PDB 1.10.155 (class, base, the members QuietOpen and Canceled; the others as gaps)
class LoadQueueEntry : public NewOverrideBase<327>
{
public:
    virtual ~LoadQueueEntry();
    LoadQueueEntry* pNext;
    unsigned char unknown010[0x10];
    unsigned long EntryTime;
    bool QuietOpen;
    bool Canceled;
};

// src: PDB 1.10.155 (class, base, members, the virtual slots)
class LoadQueueEntryMT : public NewOverrideBase<327>
{
protected:
    LoadQueueEntryMT* pNext;
    LoadQueueEntryMT* pPrev;
    MovieImpl* pMovieImpl;
    LoadQueueEntry* pQueueEntry;

public:
    virtual ~LoadQueueEntryMT();
    virtual bool LoadFinished() = 0;
    virtual bool IsPreloadingFinished();
};

// src: PDB 1.10.155 (class, base, the log and message functions)
// the base of the interface to the script machine
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
};

// src: PDB 1.10.155 (class, base)
class AvmSpriteBase : public AvmDisplayObjContainerBase
{
};

// src: PDB 1.10.155 (class, bases, members and the slots up to SetFOV and OnEventLoad)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknownVirtual020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void SetFOV(double);
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void OnEventLoad();
    AvmDisplayObjBase* GetAvmObjImpl();
    unsigned char unknown020[0x4a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// src: PDB 1.10.155 (function name)
// written after the Scaleform GFx 4.3 source: the library defines this accessor outside the class, forced inline
__forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

// src: PDB 1.10.155 (class, base, the flags and the timeline object flag)
class DisplayObject : public DisplayObjectBase
{
public:
    enum FlagMasks
    {
        Mask_TimelineObject = 1,
        Mask_InstanceBasedName = 2,
        Mask_UsedAsMask = 4,
        Mask_AcceptAnimMoves = 8,
        Mask_ContinueAnimation = 0x10,
        Mask_ExecutionAborted = 0x20
    };
    void SetTimelineObjectFlag(bool on) { (on) ? Flags |= Mask_TimelineObject : Flags &= (~Mask_TimelineObject); }
    unsigned char unknown070[0x18];
    unsigned short Flags;
    unsigned char unknown08a[6];
};

// src: PDB 1.10.155 (class, base, the members and the play list)
class InteractiveObject : public DisplayObject
{
public:
    template <class Kind>
    void ModifyOptimizedPlayListLocal();
    unsigned char unknown090[0x48];
};

// the play list's insertion is out of line and has no name in the shared map
// src: PC_PDB_2019 FUN_1422040a0 (no map name; PDB 1.10.155: InteractiveObject::AddToPlayList())
void FUN_1422040a0(InteractiveObject* self);

// src: PDB 1.10.155 (class, base, the members of the display list)
class DisplayObjContainer : public InteractiveObject
{
public:
    unsigned char unknown0d8[0x38];
};

// src: PDB 1.10.155 (class, base, the loaded-separately flag)
class Sprite : public DisplayObjContainer
{
public:
    void SetLoadedSeparately(bool = true);
};

class ASMovieRootBase;

// src: PDB 1.10.155 (class, bases, the member pASMovieRoot)
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};

// src: PDB 1.10.155 (class, base, the members up to AdvanceStats)
class MovieImpl : public Movie
{
public:
    unsigned char unknown020[0x10];
    Ptr<AmpStats> AdvanceStats;
};

class ASSupport;

// src: PDB 1.10.155 (class, base, the members pMovieImpl, pASSupport and AVMVersion, the slots up to ResolveStickyVariables)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void DoActions() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void ResolveStickyVariables(InteractiveObject*) = 0;
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    __forceinline ASSupport* GetASSupport() const { return pASSupport; }
    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};

// src: PDB 1.10.155 (class, base, the creation of a character instance)
class ASSupport : public State
{
public:
    virtual ~ASSupport();
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*, ResourceId, CharacterDef::CharacterDefType) = 0;
};

class EventId;

// src: PDB 1.10.155 (class, base, the listener interface and its slots)
class KeyboardState : public RefCountBase<KeyboardState, 2>
{
public:
    class IListener
    {
    public:
        virtual ~IListener();
        virtual void OnKeyDown(InteractiveObject*, const EventId&, int) = 0;
        virtual void OnKeyUp(InteractiveObject*, const EventId&, int) = 0;
        virtual void Update(const EventId&) = 0;
    };
};

namespace AS3
{
class ASRefCountCollector;

template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, Release, ReleaseInternal); the reference
// count is the low 22 bits (a literal: the PDB has no enumeration with that mask among the class's nested types); the
// collector links before it are one gap; the access and friend lines are the library's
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
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class template, the collector base, as declared)
template <int Id>
class RefCountCollector : public RefCountBase<RefCountCollector<Id>, Id>
{
    unsigned char unknown010[0x98];
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the conversion to a pointer, operator*, operator->, GetPtr,
// the destructor); a pointer with its low bit set holds no reference
template <class Pointee>
class SPtr
{
public:
    ~SPtr() { Release(); }

    Pointee& operator*() const { return *pObject; }
    Pointee* operator->() const { return pObject; }
    operator Pointee*() const { return pObject; }
    Pointee* GetPtr() const { return pObject; }

private:
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class, base, the members up to the user data holder)
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, base, the forced collection)
class ASRefCountCollector : public RefCountCollector<328>
{
public:
    void ForceCollect(AmpStats*, unsigned = 0);
};

// src: PDB 1.10.155 (class, base, the members up to the garbage collector's guard)
class VM : public NewOverrideBase<329>
{
public:
    // src: PDB 1.10.155 (class, member GC)
    class GCGuard
    {
    public:
        ASRefCountCollector& GC;
        ASRefCountCollector& GetGC() const { return GC; }
    };
    virtual ~VM();
    ASRefCountCollector& GetGC() const { return GC.GetGC(); }
    unsigned char unknown008[0x10];
    GCGuard GC;
};

// src: PDB 1.10.155 (class, base)
class ASVM : public VM
{
};

// src: PDB 1.10.155 (class, base, the enable switch of the application domains)
class VMAppDomain : public GASRefCountBase
{
public:
    static bool IsEnabled() { return DAT_143866608; }
    static bool DAT_143866608;   // VMAppDomain::Enabled (src: PDB 1.10.155; no map name)
};

// src: PDB 1.10.155 (class, base, the callbacks of a loading object)
class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, 2>
{
public:
    virtual void OpenEventCallback() = 0;
    virtual void InitEventCallback() = 0;
    virtual void ErrorEventCallback() = 0;
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, the members as one gap)
class EventDispatcher : public fl::Object
{
public:
    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
class LoaderInfo;
class Loader;

// src: PDB 1.10.155 (class, base, the members pLoaderInfo, pDispObj and pReleaseProxy, SetLoaderInfo)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    void SetLoaderInfo(const Loader&);
    unsigned char unknown058[8];
    Ptr<GFx::DisplayObject> pDispObj;
    unsigned char unknown068[8];
};

// src: PDB 1.10.155 (class, base, one member)
class InteractiveObject : public DisplayObject
{
public:
    unsigned char unknown070[8];
};

// src: PDB 1.10.155 (class, base, the accessor of the container behind the object)
class DisplayObjectContainer : public InteractiveObject
{
public:
    GFx::DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<GFx::DisplayObjContainer*>(pDispObj.GetPtr()); }
};

// src: PDB 1.10.155 (class, base, the member pContentLoaderInfo and the events of the loader)
class Loader : public DisplayObjectContainer
{
public:
    LoaderInfo* GetContentLoaderInfo() const;
    void ExecuteOpenEvent();
    void ExecuteErrorEvent(const char*);
    void ExecuteProgressEvent(unsigned __int64, unsigned __int64);
    void QueueInitEvent(GFx::DisplayObject*, Ptr<NotifyLoadInitC>);
    void QueueCompleteEvent();
    unsigned char unknown078[8];
};
}

namespace fl_system
{
// src: PDB 1.10.155 (class, base, the member VMDomain and its accessor)
class ApplicationDomain : public fl::Object
{
public:
    VMAppDomain& GetAppDomain() const { return *VMDomain; }
    SPtr<VMAppDomain> VMDomain;
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, the accessor of the application domain)
class LoaderInfo : public fl_events::EventDispatcher
{
public:
    SPtr<fl_system::ApplicationDomain> applicationDomainGet();
};
}

namespace fl_net
{
class URLLoader;

// src: PDB 1.10.155 (class, base, the accessor of the address)
class URLRequest : public fl::Object
{
public:
    const ASString& GetUrl() const;
};
}
}

// src: PDB 1.10.155 (class, base, the members mLoader, mURLRequest, NotifyLoadInitCInterface and FirstExec; mURLLoader and mBytes as gaps)
class LoadQueueEntry : public GFx::LoadQueueEntry
{
public:
    SPtr<Instances::fl_display::Loader> mLoader;
    unsigned char unknown030[8];
    SPtr<Instances::fl_net::URLRequest> mURLRequest;
    unsigned char unknown040[0x10];
    Ptr<NotifyLoadInitC> NotifyLoadInitCInterface;
    bool FirstExec;
};

// src: PDB 1.10.155 (class, bases, the members of the script interface of a display object)
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    bool CreateASInstanceNoCtor();
    unsigned int CallCtor(bool);
    void SetAppDomain(VMAppDomain&);
    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }
    Instances::fl_display::DisplayObject* GetAS3Obj() const;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// src: PDB 1.10.155 (function name)
// written after the Scaleform GFx 4.3 source: the library defines this accessor outside the class, forced inline
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}

// src: PDB 1.10.155 (class, bases, the members of the interactive script interface)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases, the adding of a child and the slots up to ExecuteInitActionFrameTags)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    virtual void unknown0d0();
    virtual void ExecuteInitActionFrameTags(unsigned int);
    void AddChild(DisplayObjectBase*);
};

// src: PDB 1.10.155 (class, bases)
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
};

// src: PDB 1.10.155 (class, bases, SetImage)
class AvmBitmap : public GFx::DisplayObject, public AvmDisplayObj
{
public:
    void SetImage(ImageResource*);
};

// the library's conversions from a display object to its script interface (null stays null); the library declares them forced inline, written as the plain keyword
// src: PC_PDB_2019 0x1420d89e0 (function name; kept copy)
__forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl());
}

// src: PDB 1.10.155 (function name)
__forceinline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(obj->GetAvmObjImpl()->ToAvmDispContainerBase());
}

// src: PC_PDB_2019 0x1420d8b60 (function name; kept copy)
__forceinline AvmSprite* ToAvmSprite(InteractiveObject* obj)
{
    return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl()));
}

// src: PDB 1.10.155 (class, the slots of the user interface hooks, the state members)
class FlashUI
{
public:
    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };
    virtual ~FlashUI();
    virtual void unknown008() = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;
    StateType State;
    bool NeedToCheck;
};

// src: PDB 1.10.155 (class, bases, the member pAVM and the accessors the loader uses, AddLoadedMovieDef)
class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener
{
public:
    virtual ~MovieRoot();
    void AddLoadedMovieDef(MovieDefImpl* pdef);
    __forceinline LogState* GetLogState() const { return pMovieImpl->GetLogState(); }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }
    unsigned char unknown040[8];
    AutoPtr<ASVM> pAVM;
};

// the library's conversion from a movie to its script root; the library declares it forced inline, written as the plain keyword
// src: PC_PDB_2019 0x1420d8840 (function name; kept copy)
__forceinline MovieRoot* ToAS3Root(GFx::MovieImpl* movie)
{
    return static_cast<MovieRoot*>(movie->pASMovieRoot.GetPtr());
}

// src: PDB 1.10.155 (class, base, members, the loading test)
class LoadQueueEntryMT_LoadMovie : public GFx::LoadQueueEntryMT
{
    Ptr<MoviePreloadTask> pPreloadTask;
    bool CharSwitched;
    unsigned int BytesLoaded;
    bool FirstFrameLoaded;

public:
    virtual ~LoadQueueEntryMT_LoadMovie();
    virtual bool LoadFinished();
    virtual bool IsPreloadingFinished();
};

// @f4-second-body 0x1420ce570
// src: PC_PDB_2019 0x1420ce570 (function name, parameter name)
// written after the Scaleform GFx 4.3 source (the library defines it in the display object's source file)
void AvmDisplayObj::SetAppDomain(VMAppDomain& appDomain)
{
    if (VMAppDomain::IsEnabled())
        AppDomain = &appDomain;
}

// src: PC_PDB_2019 0x1420b6580 (function name, the locals ccinfo, appDomain and rh)
// written after the Scaleform GFx 4.3 source; the bitmap block's order after the 4.2 source
bool LoadQueueEntryMT_LoadMovie::LoadFinished()
{
    bool preloadDone = pPreloadTask->IsDone();
    // a canceled entry waits until its task is done
    if (pQueueEntry->Canceled && preloadDone)
    {
        return true;
    }

    LoadQueueEntry* loadEntry = static_cast<LoadQueueEntry*>(pQueueEntry);
    MovieRoot* movieRoot = ToAS3Root(pMovieImpl);
    if (preloadDone)
    {
        MovieDefImpl* loadedDef = pPreloadTask->GetMoiveDefImpl();
        if (!loadedDef)
        {
            // no movie definition was made: the file could not be loaded
            loadEntry->mLoader->ExecuteErrorEvent(loadEntry->mURLRequest->GetUrl().ToCStr());
            if (loadEntry->NotifyLoadInitCInterface)
                loadEntry->NotifyLoadInitCInterface->ErrorEventCallback();

            loadEntry->FirstExec = false;
            goto finished;
        }
        else
        {
            if (loadEntry->FirstExec)
            {
                if (loadedDef->GetVersion() != ~0u && (loadedDef->GetVersion() < 9 || loadedDef->GetDataDef()->GetASVersion() < 3))
                {
                    pQueueEntry->Canceled = true;
                    if (movieRoot->GetLogState() && !loadEntry->QuietOpen)
                    {
                        movieRoot->GetLogState()->LogScriptWarning("Failed loading SWF \"%s\": ActionScript version mismatch",
                            loadEntry->mURLRequest->GetUrl().ToCStr());
                    }
                    loadEntry->mLoader->ExecuteErrorEvent(loadEntry->mURLRequest->GetUrl().ToCStr());
                    if (loadEntry->NotifyLoadInitCInterface)
                        loadEntry->NotifyLoadInitCInterface->ErrorEventCallback();
                    goto finished;
                }
                loadEntry->mLoader->ExecuteOpenEvent();
                if (loadEntry->NotifyLoadInitCInterface)
                    loadEntry->NotifyLoadInitCInterface->OpenEventCallback();

                loadEntry->FirstExec = false;

                movieRoot->AddLoadedMovieDef(loadedDef);
            }
            // the definition is there: the character is switched once per load
            if (!CharSwitched)
            {
                CharSwitched = true;
            }

            // more bytes arrived since the last pass: a progress event
            if (BytesLoaded != loadedDef->GetBytesLoaded())
            {
                BytesLoaded = loadedDef->GetBytesLoaded();
                loadEntry->mLoader->ExecuteProgressEvent(BytesLoaded, loadedDef->GetFileBytes());
            }

            // the first frame is in: its actions run
            if (!FirstFrameLoaded &&
                (loadedDef->pBindData->GetBindStateFlags() & MovieDefImpl::BSF_Frame1Loaded) != 0)
            {
                if (loadedDef->GetDataDef()->MovieType == MovieDataDef::MT_Flash)
                {
                    DisplayObjContainer* container = loadEntry->mLoader->GetDisplayObjContainer();
                    ResourceId createId = ResourceId(0);
                    Ptr<Sprite> spriteChar;
                    if (loadedDef)
                    {
                        // everything left over is collected before the new objects are created
                        if (movieRoot->GetAVM())
                            movieRoot->GetAVM()->GetGC().ForceCollect(pMovieImpl->AdvanceStats);

                        CharacterCreateInfo ccinfo(loadedDef->GetDataDef(), loadedDef);
                        spriteChar = *static_cast<Sprite*>(movieRoot->GetASSupport()->CreateCharacterInstance(
                            pMovieImpl, ccinfo,
                            NULL, createId, CharacterDef::Sprite));
                        spriteChar->SetLoadedSeparately();
                        spriteChar->SetTimelineObjectFlag(true);
                        spriteChar->OnEventLoad();

                        FUN_1422040a0(spriteChar);

                        AvmSprite* spriteAvm = ToAvmSprite(spriteChar);
                        Instances::fl_display::LoaderInfo* contentInfo = loadEntry->mLoader->GetContentLoaderInfo();
                        if (contentInfo != NULL)
                        {
                            SPtr<Instances::fl_system::ApplicationDomain> appDomain = contentInfo->applicationDomainGet();
                            if (appDomain)
                            {
                                spriteAvm->SetAppDomain(appDomain->GetAppDomain());
                            }
                        }
                        spriteAvm->ExecuteInitActionFrameTags(0);

                        // the default field of view
                        spriteChar->SetFOV(55.0f);

                        if (!spriteAvm->HasAS3Obj())
                        {
                            if (spriteAvm->CreateASInstanceNoCtor())
                            {
                                spriteAvm->GetAS3Obj()->SetLoaderInfo(*loadEntry->mLoader);
                                spriteAvm->CallCtor(true);
                            }
                        }

                        ToAvmDisplayObjContainer(container)->AddChild(spriteChar);
                        movieRoot->ResolveStickyVariables(spriteChar);

                        spriteChar->ModifyOptimizedPlayListLocal<Sprite>();
                        movieRoot->DoActions();
                    }

                    // the init event
                    loadEntry->mLoader->QueueInitEvent(spriteChar, loadEntry->NotifyLoadInitCInterface);
                }
                FirstFrameLoaded = true;
            }

            switch (loadedDef->pBindData->GetBindStateType())
            {
            case MovieDefImpl::BS_NotStarted:
            case MovieDefImpl::BS_InProgress:
                // not loaded yet: the next pass tries again
                return false;
            case MovieDefImpl::BS_Finished:
                if (loadedDef->GetDataDef()->MovieType == MovieDataDef::MT_Image)
                {
                    // a bitmap
                    DisplayObjContainer* container = loadEntry->mLoader->GetDisplayObjContainer();
                    ResourceId createId = ResourceId();
                    CharacterCreateInfo ccinfo(loadedDef->GetDataDef(), loadedDef);
                    Ptr<AS3::AvmBitmap> bitmapChar = *static_cast<AS3::AvmBitmap*>(movieRoot->GetASSupport()->CreateCharacterInstance(
                        movieRoot->GetMovieImpl(), ccinfo,
                        NULL, createId, CharacterDef::Bitmap));

                    ResourceHandle rh;
                    if (loadedDef->GetDataDef()->GetResourceHandle(&rh, ResourceId(CharacterDef::CharId_ImageMovieDef_ImageResource)))
                    {
                        Resource* foundRes = rh.GetResource(&loadedDef->GetResourceBinding());
                        if (foundRes)
                        {
                            if (foundRes->GetResourceType() == Resource::RT_Image)
                            {
                                bitmapChar->SetImage(static_cast<ImageResource*>(foundRes));
                            }
                        }
                    }

                    ToAvmDisplayObjContainer(container)->AddChild(bitmapChar);
                    AvmDisplayObj* bitmapAvm = ToAvmDisplayObj(bitmapChar);
                    if (!bitmapAvm->HasAS3Obj())
                    {
                        if (bitmapAvm->CreateASInstanceNoCtor())
                        {
                            bitmapAvm->GetAS3Obj()->SetLoaderInfo(*loadEntry->mLoader);
                            bitmapAvm->CallCtor(true);
                        }
                    }

                    // the init event
                    loadEntry->mLoader->QueueInitEvent(bitmapChar, loadEntry->NotifyLoadInitCInterface);
                }

                // the complete event
                loadEntry->mLoader->QueueCompleteEvent();
                break;
            case MovieDefImpl::BS_Canceled:
            case MovieDefImpl::BS_Error:
                // the load failed
                loadEntry->mLoader->ExecuteErrorEvent(loadEntry->mURLRequest->GetUrl().ToCStr());
                loadEntry->FirstExec = false;
                break;
            default:
                break;
            }
        }
finished:
        // the load is over: the entry leaves the queue
        return true;
    }
    else
    {
        if (loadEntry->FirstExec)
        {
            loadEntry->mLoader->ExecuteOpenEvent();
            loadEntry->FirstExec = false;
        }
    }
    return false;
}
}
}
}
}   // namespace f4m_1420b6580

// @f4 0x1420b6fb0
namespace f4m_1420b6fb0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    // Slots preceding the allocation overload used by Traits.
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
template <int SID>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    __declspec(nothrow) void ReleaseInternal() const;

    char ReferenceState[0x20];
    mutable unsigned int RefCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject && !(reinterpret_cast<uintptr_t>(pObject) & 1))
            pObject->Release();
    }

    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

class VM
{
public:
    char VMState[0x30];
    MemoryHeap* pHeap;
};

class VMAbcFile;

namespace Abc
{
class MethodBodyInfo
{
public:
    class ExceptionInfo;
};
}

namespace InstanceTraits
{
class Traits : public RefCountBaseGC<328>
{
public:
    void* Alloc() const
    {
        const AllocInfo info = { 337 };
        return pVM->pHeap->Alloc(MemSize, &info);
    }

private:
    char TraitsState[0x44];
    unsigned int MemSize;
    char InstanceState[0x14];
    VM* pVM;
};

namespace fl
{
class Catch : public Traits {};
}
}

namespace Classes
{
namespace fl
{
class Catch;
}
}

namespace Instances
{
namespace fl
{
class Catch
{
    friend class Classes::fl::Catch;

protected:
    __declspec(nothrow) explicit Catch(InstanceTraits::Traits& traits);
};
}
}

namespace Classes
{
namespace fl
{
class Catch
{
public:
    Pickable<Instances::fl::Catch> MakeInstance(VMAbcFile& file, const Abc::MethodBodyInfo::ExceptionInfo& e);
    __declspec(nothrow) SPtr<InstanceTraits::fl::Catch> MakeInstanceTraits(
        VMAbcFile& file, const Abc::MethodBodyInfo::ExceptionInfo& e);
};

// src: PC_PDB_2019 0x1420b6fb0
Pickable<Instances::fl::Catch> Catch::MakeInstance(VMAbcFile& file, const Abc::MethodBodyInfo::ExceptionInfo& e)
{
    SPtr<InstanceTraits::fl::Catch> tr = MakeInstanceTraits(file, e);
    InstanceTraits::fl::Catch& traits = *tr;
    void* storage = traits.Alloc();
    return Pickable<Instances::fl::Catch>(storage ? new (storage) Instances::fl::Catch(traits) : 0);
}
}
}
}
}
}
}   // namespace f4m_1420b6fb0
