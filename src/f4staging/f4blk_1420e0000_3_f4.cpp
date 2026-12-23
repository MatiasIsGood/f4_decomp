// src/f4staging/f4blk_1420e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420e3240
#pragma push_macro("SF_INLINE")
namespace f4m_1420e3240 {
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
                    void exec_esc_xattr();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420e3240
                void State::exec_esc_xattr()
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_esc_xattr);
                    OpStack.Back().Assign(Value(GetVM().GetITraitsString()));
                }
            }
        }
    }
}
}   // namespace f4m_1420e3240
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e3400
#pragma push_macro("SF_INLINE")
namespace f4m_1420e3400 {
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
                        op_esc_xelem = 0x71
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
                    void exec_esc_xelem();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420e3400
                void State::exec_esc_xelem()
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_esc_xelem);
                    OpStack.Back().Assign(Value(GetVM().GetITraitsString()));
                }
            }
        }
    }
}
}   // namespace f4m_1420e3400
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e3520
#pragma push_macro("SF_INLINE")
namespace f4m_1420e3520 {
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

    template <class T>
    struct ConstructorMov
    {
        __declspec(noalias) static void Construct(void* p, const T& source);
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        // copies val first: it may live in this array
        void PushBackMov(const ValueType& val)
        {
            Data.ResizeNoConstruct(Data.pHeap, Data.Size + 1);
            ConstructorMov<ValueType>::Construct(Data.Data + Data.Size - 1, val);
        }
        SF_INLINE void PushBackSafe(const ValueType& val)
        {
            const ValueType tmp(val);
            Data.ResizeNoConstruct(Data.pHeap, Data.Size + 1);
            ConstructorMov<ValueType>::Construct(Data.Data + Data.Size - 1, tmp);
        }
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
                InstanceTraits::Traits& GetITraitsObject() const;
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
                        Release();
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                enum TraceNullType
                {
                    NotNull = 0,
                    Null = 1,
                    NullOrNot = 2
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
                // drops the reference and leaves the value undefined
                SF_INLINE void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = (WeakProxy*)Bonus;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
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
                char unk00[0x1d8];
                ClassTraits::Traits* TraitsObject;
            };

            inline InstanceTraits::Traits& VM::GetITraitsObject() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsObject->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_findproperty = 0x5e
                    };
                }
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int Kind;
                    int NameIndex;
                    int NamespaceIndex;
                    int NamespaceSetIndex;
                };

                class ConstPool
                {
                public:
                    const Multiname& GetMultiname(UPInt index) const { return Multinames[index]; }

                    char unk00[0xb0];
                    Multiname* Multinames;
                };
            }

            class VMFile
            {
            public:
                char unk00[0x28];
                VM* pVM;
            };

            class VMAbcFile : public VMFile
            {
            public:
                VM& GetVM() const { return *pVM; }
                const Abc::ConstPool& GetConstPool() const { return *pConstPool; }

                char unk30[0x68];
                Abc::ConstPool* pConstPool;
            };

            // stand-in: the size is what the frame needs; the members stay opaque
            class Multiname
            {
            public:
                Multiname(VMFile& file, const Abc::Multiname& mn);
                ~Multiname();

                char unk00[0x30];
            };

            // a property lookup result: a tagged slot pointer, its index and the object it was found on
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                bool IsDynamicValue() const { return (pSI & 1) != 0; }
                bool IsAsValue() const { return ((pSI >> 1) & 1) != 0; }
                const void* GetDynamicValue() const { return (const void*)(pSI & ~(UPInt)1); }
                const void* GetAsValue() const { return (const void*)(pSI & ~(UPInt)2); }
                bool IsFound() const
                {
                    if (This.IsUndefined())
                        return false;
                    if (IsDynamicValue() && GetDynamicValue() == 0)
                        return false;
                    if (IsAsValue() && GetAsValue() == 0)
                        return false;
                    return true;
                }

                UPInt pSI;
                UPInt SlotIndex;
                Value This;
            };

            namespace TR
            {
                class State;

                struct ScopeStackType
                {
                    UPInt GetSize() const { return Size; }
                    const Value& operator[](UPInt i) const { return Data[i]; }

                    Value* Data;
                    UPInt Size;
                };

                struct MethodContext
                {
                    const ScopeStackType& GetSavedScope() const { return *pSavedScope; }

                    char unk00[0x28];
                    VMAbcFile* pFile;
                    long MBIIndex;
                    const ScopeStackType* pSavedScope;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg);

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
                    void exec_findproperty(unsigned long mn_index);

                    enum ScopeType
                    {
                        stGlobal,
                        stScope,
                        stStored
                    };
                private:
                    void FindProp(PropRef& result, const Multiname& mn, ScopeType& stype, UPInt& scope_index);

                public:

                    Tracer* pTracer;
                    UPInt BCP;
                    UPInt OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                class StackReader
                {
                public:
                    StackReader(VM& vm, State& st) : VMRef(vm), StateRef(st) {}

                protected:
                    int Read(Multiname& obj) const;

                    VM& VMRef;
                    State& StateRef;
                };

                struct ReadArgs : public StackReader
                {
                    ReadArgs(VM& vm, State& st) : StackReader(vm, st), ArgNum(0) {}

                    int ArgNum;
                };

                struct ReadMn : public ReadArgs
                {
                    ReadMn(VMAbcFile& file, State& st, unsigned long mn_index) : ReadArgs(file.GetVM(), st), File(file), ArgMN(file, file.GetConstPool().GetMultiname(mn_index))
                    {
                        ArgNum += Read(ArgMN);
                    }

                    VMFile& File;
                    Multiname ArgMN;
                };

                // src: PC_PDB_2019 0x1420e3520
                void State::exec_findproperty(unsigned long mn_index)
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_findproperty, mn_index);
                    ReadMn args(GetFile(), *this, mn_index);
                    PropRef prop;
                    ScopeType stype;
                    UPInt scope_index;
                    FindProp(prop, args.ArgMN, stype, scope_index);
                    if (prop.IsFound())
                        OpStack.PushBackMov(prop.This);
                    else
                        OpStack.PushBack(Value(GetVM().GetITraitsObject(), Value::NullOrNot));
                }
            }
        }
    }
}
}   // namespace f4m_1420e3520
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e3700
#pragma push_macro("SF_INLINE")
namespace f4m_1420e3700 {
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

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        T* Data;
        UPInt Size;
        SizePolicy Policy;
        MemoryHeap* pHeap;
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
            class VMAppDomain;
            class RefCounted;

            namespace Instances
            {
                namespace fl
                {
                    class GlobalObject;
                }
            }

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
                void PushBack(const Value& v);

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
                VMAppDomain& GetAppDomain() const { return *AppDomain; }

                void* unk00[5];
                VM* pVM;
                VMAppDomain* AppDomain;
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
            class PropRef;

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

            // GC ref-counted base: the count shares its word with GC state bits
            class RefCounted
            {
            public:
                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~0x70400000u;
                }
                void AddRef2() { RefCount = (RefCount + 1) & ~0x70400000u; }

                void* unk00[4];
                unsigned RefCount;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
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
                Value() : Flags(kUndefined), Bonus(0) {}
                Value(RefCounted* v) : Flags(kObject), Bonus(0)
                {
                    value.VS.VObj1 = v;
                    if (v)
                        v->AddRef();
                }
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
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
                        ++value.VStr->RefCount;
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
                __declspec(noalias) void ReleaseInternal();

            public:

                unsigned Flags;
                void* Bonus;
                union
                {
                    void* VPtr;
                    ASStringNode* VStr;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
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
                    ePropertyNotFoundError = 1065
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackType;
                void exec_findproperty(VMFile& file, const Abc::Multiname& mn, const ScopeStackType& ss, Instances::fl::GlobalObject& go);

            private:
                void FindProperty(PropRef& result, const Multiname& mn, const ScopeStackType& scope_stack, VMAppDomain& appDomain);

            public:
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

            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                bool IsDynamicValue() const { return (pSI & 1) != 0; }
                bool IsAsValue() const { return ((pSI >> 1) & 1) != 0; }
                const void* GetDynamicValue() const { return (const void*)(pSI & ~(UPInt)1); }
                const void* GetAsValue() const { return (const void*)(pSI & ~(UPInt)2); }
                bool IsFound() const
                {
                    if (This.IsUndefined())
                        return false;
                    if (IsDynamicValue() && GetDynamicValue() == 0)
                        return false;
                    if (IsAsValue() && GetAsValue() == 0)
                        return false;
                    return true;
                }
                operator bool() const { return IsFound(); }

                UPInt pSI;
                UPInt SlotIndex;
                Value This;
            };

            inline void ValueStack::PushBack(const Value& v)
            {
                ++pCurrent;
                ::new (pCurrent) Value(v);
            }

            namespace Instances
            {
                namespace fl
                {
                    class GlobalObject : public RefCounted
                    {
                    };
                }
            }

            // src: PC_PDB_2019 0x1420e3700
            void VM::exec_findproperty(VMFile& file, const Abc::Multiname& mn, const ScopeStackType& ss, Instances::fl::GlobalObject& go)
            {
                ReadMn args(file, mn);
                if (IsException())
                    return;

                PropRef prop;
                FindProperty(prop, args.ArgMN, ss, file.GetAppDomain());
                if (prop.IsFound())
                    OpStack.PushBack(prop.This);
                else
                    OpStack.PushBack(Value(&go));
            }
        }
    }
}
}   // namespace f4m_1420e3700
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e3930
#pragma push_macro("SF_INLINE")
namespace f4m_1420e3930 {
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

    template <class T>
    struct ConstructorMov
    {
        __declspec(noalias) static void Construct(void* p, const T& source);
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        // copies val first: it may live in this array
        void PushBackMov(const ValueType& val)
        {
            Data.ResizeNoConstruct(Data.pHeap, Data.Size + 1);
            ConstructorMov<ValueType>::Construct(Data.Data + Data.Size - 1, val);
        }
        SF_INLINE void PushBackSafe(const ValueType& val)
        {
            const ValueType tmp(val);
            Data.ResizeNoConstruct(Data.pHeap, Data.Size + 1);
            ConstructorMov<ValueType>::Construct(Data.Data + Data.Size - 1, tmp);
        }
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
                InstanceTraits::Traits& GetITraitsObject() const;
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
                        Release();
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                enum TraceNullType
                {
                    NotNull = 0,
                    Null = 1,
                    NullOrNot = 2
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
                // drops the reference and leaves the value undefined
                SF_INLINE void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = (WeakProxy*)Bonus;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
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
                char unk00[0x1d8];
                ClassTraits::Traits* TraitsObject;
            };

            inline InstanceTraits::Traits& VM::GetITraitsObject() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsObject->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_findpropstrict = 0x5d
                    };
                }
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int Kind;
                    int NameIndex;
                    int NamespaceIndex;
                    int NamespaceSetIndex;
                };

                class ConstPool
                {
                public:
                    const Multiname& GetMultiname(UPInt index) const { return Multinames[index]; }

                    char unk00[0xb0];
                    Multiname* Multinames;
                };
            }

            class VMFile
            {
            public:
                char unk00[0x28];
                VM* pVM;
            };

            class VMAbcFile : public VMFile
            {
            public:
                VM& GetVM() const { return *pVM; }
                const Abc::ConstPool& GetConstPool() const { return *pConstPool; }

                char unk30[0x68];
                Abc::ConstPool* pConstPool;
            };

            // stand-in: the size is what the frame needs; the members stay opaque
            class Multiname
            {
            public:
                Multiname(VMFile& file, const Abc::Multiname& mn);
                ~Multiname();

                char unk00[0x30];
            };

            // a property lookup result: a tagged slot pointer, its index and the object it was found on
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                bool IsDynamicValue() const { return (pSI & 1) != 0; }
                bool IsAsValue() const { return ((pSI >> 1) & 1) != 0; }
                const void* GetDynamicValue() const { return (const void*)(pSI & ~(UPInt)1); }
                const void* GetAsValue() const { return (const void*)(pSI & ~(UPInt)2); }
                bool IsFound() const
                {
                    if (This.IsUndefined())
                        return false;
                    if (IsDynamicValue() && GetDynamicValue() == 0)
                        return false;
                    if (IsAsValue() && GetAsValue() == 0)
                        return false;
                    return true;
                }

                UPInt pSI;
                UPInt SlotIndex;
                Value This;
            };

            namespace TR
            {
                class State;

                struct ScopeStackType
                {
                    UPInt GetSize() const { return Size; }
                    const Value& operator[](UPInt i) const { return Data[i]; }

                    Value* Data;
                    UPInt Size;
                };

                struct MethodContext
                {
                    const ScopeStackType& GetSavedScope() const { return *pSavedScope; }

                    char unk00[0x28];
                    VMAbcFile* pFile;
                    long MBIIndex;
                    const ScopeStackType* pSavedScope;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg);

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
                    void exec_findpropstrict(unsigned long mn_index);

                    enum ScopeType
                    {
                        stGlobal,
                        stScope,
                        stStored
                    };
                private:
                    void FindProp(PropRef& result, const Multiname& mn, ScopeType& stype, UPInt& scope_index);

                public:

                    Tracer* pTracer;
                    UPInt BCP;
                    UPInt OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                class StackReader
                {
                public:
                    StackReader(VM& vm, State& st) : VMRef(vm), StateRef(st) {}

                protected:
                    int Read(Multiname& obj) const;

                    VM& VMRef;
                    State& StateRef;
                };

                struct ReadArgs : public StackReader
                {
                    ReadArgs(VM& vm, State& st) : StackReader(vm, st), ArgNum(0) {}

                    int ArgNum;
                };

                struct ReadMn : public ReadArgs
                {
                    ReadMn(VMAbcFile& file, State& st, unsigned long mn_index) : ReadArgs(file.GetVM(), st), File(file), ArgMN(file, file.GetConstPool().GetMultiname(mn_index))
                    {
                        ArgNum += Read(ArgMN);
                    }

                    VMFile& File;
                    Multiname ArgMN;
                };

                // src: PC_PDB_2019 0x1420e3930
                void State::exec_findpropstrict(unsigned long mn_index)
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_findpropstrict, mn_index);
                    ReadMn args(GetFile(), *this, mn_index);
                    PropRef prop;
                    ScopeType stype;
                    UPInt scope_index;
                    FindProp(prop, args.ArgMN, stype, scope_index);
                    if (prop.IsFound())
                        OpStack.PushBackMov(prop.This);
                    else
                        OpStack.PushBack(Value(GetVM().GetITraitsObject(), Value::NotNull));
                }
            }
        }
    }
}
}   // namespace f4m_1420e3930
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e3b10
namespace f4m_1420e3b10 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:3436 (VM::exec_findpropstrict, built in AS3_All.cpp),
//      with the declarations it needs from Kernel/SF_Types.h, Kernel/SF_Memory.h, Kernel/SF_MemoryHeap.h,
//      Kernel/SF_Allocator.h, Kernel/SF_Array.h, GFx/GFx_ASString.h, GFx/AS3/AS3_Value.h, GFx/AS3/AS3_GC.h,
//      GFx/AS3/AS3_Object.h, GFx/AS3/AS3_ValueStack.h, GFx/AS3/AS3_VM.h,
//      GFx/AS3/AS3_VMRead.h
// src: PC_PDB_2019 0x1420e3b10
namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef double              Double;
}

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (placement new)
inline void* operator new(Scaleform::UPInt, void *ptr)
{
    return ptr;
}
inline void operator delete(void *, void *)
{
}

namespace Scaleform {

// src: Scaleform GFx 4.3.28 Kernel/SF_MemoryHeap.h (MemoryHeap virtual table, slot 0x60 Free)
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void    SetLimitHandler(void* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const void* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const void* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (Memory; pGlobalHeap is DAT_146577eb0)
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void Free(void *p)
    {
        DAT_146577eb0->Free(p);
    }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (NewOverrideBase)
template<int Stat>
class NewOverrideBase
{
public:
    void operator delete(void *p)
    {
        Memory::Free(p);
    }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Allocator.h:68 (SF_INLINE is __forceinline, Kernel/SF_Types.h:388)
template <class T>
__forceinline T* Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}

// src: Scaleform GFx 4.3.28 Kernel/SF_Array.h (ArrayDH data layout)
struct ArrayDefaultPolicy
{
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH
{
    T*                  Data;
    UPInt               Size;
    SizePolicy          Policy;
    const MemoryHeap*   pHeap;
};

namespace GFx {

// src: Scaleform GFx 4.3.28 GFx/GFx_ASString.h (ASStringNode, ASString)
struct ASStringNode
{
    const char*     pData;
    void*           pManager;
    ASStringNode*   pLower;
    UInt32          RefCount;

    void AddRef()
    {
        RefCount++;
    }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
private:
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class Class;
class VMAppDomain;
class WeakProxy;
struct ThunkInfo;
class Traits;
namespace Instances { class Function; class ThunkFunction; namespace fl { class Namespace; } }
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }
namespace Abc { class Multiname; }

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_GC.h (RefCountBaseGC; the AddRef the value inlines)
class RefCountBaseGC
{
    friend class Value;

    enum
    {
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_ToBeFinalized  = 0x0400000
    };
    enum States
    {
        State_InUse = 0
    };

public:
    virtual ~RefCountBaseGC();

private:
    UPInt                   pRCCRaw;
    const RefCountBaseGC*   pNext;
    const RefCountBaseGC*   pPrev;
    mutable UInt32          RefCount;

    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
};

class Object : public RefCountBaseGC
{
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_GC.h (WeakProxy)
// Q14: the memory stat id (Mem_Stat) is given as 0; it does not change the code.
class WeakProxy : public NewOverrideBase<0>
{
public:
    void AddRef() const
    {
        ++RefCount;
    }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
private:
    mutable int RefCount;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Value.h (Value)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    // src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Value.h:298 (SF_INLINE)
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }
    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }

    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void AddRefString() const
    {
        value.VS._1.VStr->AddRef();
    }
    // src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Object.h:981, :988 (Value::AddRefObject, Value::AddRefClosure)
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
    // Q14: the library defines AddRefInternal, AddRefWeakRef and ReleaseWeakRef in AS3_Value.cpp; the game
    //      inlines all three here (the build is AS3_All.cpp), so their bodies are written in the class.
    void AddRefInternal() const
    {
        KindType k = GetKind();
        switch(k)
        {
        case kString:
            AddRefString();
            break;
        case kClass:
        case kFunction:
        case kThunkFunction:
        case kObject:
        case kNamespace:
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
    void AddRefWeakRef() const
    {
        Bonus.pWeakProxy->AddRef();
    }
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
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool                        VBool;
        SInt32                      VInt;
        UInt32                      VUInt;
        ASStringNode*               VStr;
        Object*                     VObj;
        Class*                      VClass;
        Instances::Function*        VFunct;
        const ThunkInfo*            VThunk;
        Instances::ThunkFunction*   VThunkFunct;
        Instances::fl::Namespace*   VNs;
        InstanceTraits::Traits*     ITr;
        ClassTraits::Traits*        CTr;
    };
    union V2U
    {
        Object*         VObj;
        const Traits*   pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
        VU() {}
        Double  VNumber;
        VStruct VS;
    };

    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};

typedef ArrayDH<Value> ScopeStackType;

class SlotInfo;

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Object.h:97 (Multiname; Kind, Obj, Name)
class VMFile;
class Multiname
{
public:
    Multiname(VMFile& file, const Abc::Multiname& mn);
    ~Multiname();
private:
    UInt32  Kind;
    void*   Obj;
    Value   Name;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Object.h:269 (PropRef)
class PropRef
{
public:
    PropRef()
        : pSI(0)
        , SlotIndex(0)
    {
    }

    operator bool() const
    {
        return IsFound();
    }
    bool IsFound() const
    {
        return !(
            This.IsUndefined() ||
            (IsAsValue() && GetAsValue() == 0) ||
            (IsAsObject() && GetAsObject() == 0)
            );
    }
    bool IsAsValue() const
    {
        return ((UPInt)pValue & ValueFlagMask) != 0;
    }
    bool IsAsObject() const
    {
        return ((UPInt)pValue & ObjectFlagMask) != 0;
    }
    const Value& GetThis() const
    {
        return This;
    }
    Value* GetAsValue() const
    {
        return reinterpret_cast<Value*>((UPInt)pValue & ~ValueFlagMask);
    }
    Object* GetAsObject() const
    {
        return reinterpret_cast<Object*>((UPInt)pValue & ~ObjectFlagMask);
    }

private:
    enum { ValueFlagMask = 1U, ObjectFlagMask = 2U };

    union {
        const SlotInfo* pSI;
        Value*          pValue;
        Object*         pObject;
    };
    UPInt   SlotIndex;
    Value   This;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_ValueStack.h:27, :95 (VSBase::PushBack, SF_INLINE)
class VSBase
{
public:
    __forceinline void PushBack(const Value& val)
    {
        ++pCurrent;
        Construct(pCurrent, val);
    }
protected:
    Value*  pCurrent;
    Value*  pStack;
};

class ValueStack : public VSBase
{
    void*   pCurrentPage;
    void*   pReserved;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_ValueStack.h:265, :324 (VRFBase, ValueRegisterFile; layout only)
class ValueRegisterFile
{
    UInt16  ReservedNum;
    Value*  pRF;
    UInt16  MaxReservedPageSize;
    void*   pCurrentPage;
    void*   pReserved;
};

class VM;

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_VM.h:367 (VMFile)
class VMFile : public Object
{
public:
    VMAppDomain& GetAppDomain() const
    {
        return *AppDomain;
    }
    VM& GetVM() const
    {
        return VMRef;
    }
private:
    VM&             VMRef;
    // Q14: SPtr<VMAppDomain> in the library (AS3_VM.h:439); a plain pointer of the same layout here.
    VMAppDomain*    AppDomain;
};

struct TypeInfo;

namespace fl
{
    // ReferenceErrorTI
    extern const TypeInfo DAT_142ebdb48;
}

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_VM.h (VM, layout to HandleException at 0xa8)
class VM
{
    friend class StackReader;
public:
    virtual ~VM();

    enum ErrorID
    {
        eUndefinedVarError = 1065
    };

    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString    Message;
    };

    void exec_findpropstrict(VMFile& file, const Abc::Multiname& mn, const ScopeStackType& ss);

    // Q14: the library defines ThrowReferenceError in AS3_VM.cpp; the game inlines it here, so its body is
    //      written in the class.
    void ThrowReferenceError(const Error& e)
    {
        ThrowErrorInternal(e, fl::DAT_142ebdb48);
    }
    bool IsException() const
    {
        return HandleException;
    }

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
    void FindProperty(PropRef& result, const Multiname& mn, const ScopeStackType& ss, VMAppDomain& appDomain);

    class GCGuard
    {
    };

    // Q14: members this function does not use are given layout-equal types (StringManager&, FlashUI&,
    //      MemoryHeap* const and SPtr<XMLSupport> in AS3_VM.h:2713-2721).
    bool                LoadingAbcFile;
    void*               StringManagerRef;
    GCGuard             GC;
    void*               UI;
    int                 InInitializer;
    MemoryHeap*         MHeap;
    void*               XMLSupport_;
    ValueStack          OpStack;
    ValueRegisterFile   RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_VMRead.h:26, :275 (StackReader, ReadMn)
class StackReader
{
public:
    StackReader(VM& vm)
        : VMRef(vm)
        , OpStack(vm.OpStack)
    {
    }
protected:
    void Read(Multiname& obj);
private:
    VM&         VMRef;
    ValueStack& OpStack;
};

class MnReader
{
};

struct ReadMn : public StackReader, public MnReader
{
    ReadMn(VMFile& file, const Abc::Multiname& mn)
        : StackReader(file.GetVM())
        , ArgMN(file, mn)
    {
        Read(ArgMN);
    }
    Multiname ArgMN;
};

void VM::exec_findpropstrict(VMFile& file, const Abc::Multiname& mn, const ScopeStackType& ss)
{
    ReadMn args(file, mn);

    if (IsException())
        return;

    PropRef prop;
    FindProperty(prop, args.ArgMN, ss, file.GetAppDomain());

    if (prop)
    {
        OpStack.PushBack(prop.GetThis());
    }
    else
    {
        return ThrowReferenceError(VM::Error(VM::eUndefinedVarError, *this));
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420e3b10

// @f4 0x1420e3d00
namespace f4m_1420e3d00 {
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
            enum OpCode { op_getglobalslot = 0x6e };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_getabsobject(Abc::Code::OpCode opcode, InstanceTraits::Traits& tr);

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

// src: PC_PDB_2019 0x1420e3d00
void TR::State::exec_getabsobject(Abc::Code::OpCode opcode, InstanceTraits::Traits& tr)
{
    pTracer->PushNewOpCode(opcode);
    PushOp(Value(tr));
}
}   // namespace f4m_1420e3d00

// @f4 0x1420e3d70
#pragma push_macro("SF_INLINE")
namespace f4m_1420e3d70 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        namespace AS3
        {
            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            // GC ref-counted base (RefCountBaseGC): the count shares its dword with GC flag bits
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

            class Object : public RefCounted
            {
            };

            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCounted
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17,
                    kKindMask = 0x1F
                };

                Value() : Flags(kUndefined), Bonus(0) {}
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

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void AssignUnsafe(Object* v)
                {
                    SetKind(kObject);
                    value = VU(v);
                    if (v)
                        v->AddRef();
                }
                void AssignUnsafe(Class* v)
                {
                    SetKind(kClass);
                    value = VU(v);
                    if (v)
                        v->AddRef();
                }
                void AssignUnsafe(Instances::fl::Namespace* v);
                // the symbol map has no decorated name for this overload
                void FUN_142180fd0(InstanceTraits::Traits* v);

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
                void ReleaseInternal();

            public:
                unsigned Flags;
                void* Bonus;
                union VU
                {
                    VU() {}
                    VU(RefCounted* o) { VS.VObj1 = o; }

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

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                SF_INLINE void PushBack(const Value& v) { ++pCurrent; ::new (pCurrent) Value(v); }

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                void exec_getabsobject(UPInt addr);

                void* unk00[8];
                ValueStack OpStack;
            };

            // src: PC_PDB_2019 0x1420e3d70
            void VM::exec_getabsobject(UPInt addr)
            {
                Value v;
                const int kind = static_cast<int>(addr & 6);
                addr -= kind;
                switch (kind)
                {
                case 0:
                    v.AssignUnsafe(reinterpret_cast<Object*>(addr));
                    break;
                case 2:
                    v.AssignUnsafe(reinterpret_cast<Class*>(addr));
                    break;
                case 4:
                    v.AssignUnsafe(reinterpret_cast<Instances::fl::Namespace*>(addr));
                    break;
                case 6:
                    v.FUN_142180fd0(reinterpret_cast<InstanceTraits::Traits*>(addr));
                    break;
                }
                OpStack.PushBack(v);
            }
        }
    }
}
}   // namespace f4m_1420e3d70
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e3ec0
namespace f4m_1420e3ec0 {
// src: PC_PDB_2019 0x1420e3ec0 (function name, parameter name)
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

                unsigned char unknown060[0x70];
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

                void exec_getabsslot(unsigned __int64 slot_ind);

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

            // src: PC_PDB_2019 0x1420e3ec0 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_getabsslot(unsigned __int64 slot_ind)
            {
                ReadObjectRef args(*this);

                if (IsException())
                    return;

                const Value _this(args.ArgObject, Value::PickValue);

                Object& obj = *_this.GetObject();
                const Traits& tr = obj.GetTraits();

                tr.GetSlotValueUnsafe(args.ArgObject, AbsoluteIndex(slot_ind - 1), &obj).DoNotCheck();
            }
        }
    }
}
}   // namespace f4m_1420e3ec0
