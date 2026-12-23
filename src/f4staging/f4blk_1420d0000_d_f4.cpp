// src/f4staging/f4blk_1420d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420dd160
#pragma push_macro("SF_INLINE")
namespace f4m_1420dd160 {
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
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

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

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_astype = 0x86
                    };
                }
            }

            namespace Abc
            {
                struct Multiname
                {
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

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }
                const Abc::ConstPool& GetConstPool() const { return *pConstPool; }

                char unk00[0x28];
                VM* pVM;
                char unk30[0x68];
                Abc::ConstPool* pConstPool;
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
                    void exec_astype(unsigned long mn_index);

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                struct ReadArgs
                {
                    ReadArgs(VM& _vm, State& _st) : vm(_vm), st(_st), ArgNum(0) {}

                    Value PopOpValue(State& s)
                    {
                        Value v = s.OpStack.Pop();
                        ++ArgNum;
                        return v;
                    }

                    VM& vm;
                    State& st;
                    int ArgNum;
                };

                struct ReadMn : public ReadArgs
                {
                    ReadMn(VMAbcFile& file, State& _st, unsigned long mn_index) : ReadArgs(file.GetVM(), _st), File(file), ArgMN(file.GetConstPool().GetMultiname(mn_index)) {}

                    VMAbcFile& File;
                    const Abc::Multiname& ArgMN;
                };

                struct ReadMnObject : public ReadMn
                {
                    ReadMnObject(VMAbcFile& file, State& _st, unsigned long mn_index) : ReadMn(file, _st, mn_index), ArgObject(PopOpValue(_st)) {}

                    Value ArgObject;
                };

                // src: PC_PDB_2019 0x1420dd160
                void State::exec_astype(unsigned long mn_index)
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_astype, mn_index);
                    ReadMnObject args(GetFile(), *this, mn_index);
                }
            }
        }
    }
}
}   // namespace f4m_1420dd160
#pragma pop_macro("SF_INLINE")

// @f4 0x1420dd220
#pragma push_macro("SF_INLINE")
namespace f4m_1420dd220 {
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

// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdf70;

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

    class MemoryHeap;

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

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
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

            struct ThunkInfo;
            struct TypeInfo;
            class Value;
            class VMFile;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsLate() const { return ((Kind >> 2) & 1) != 0; }
                    bool IsRunTime() const { return (Kind & 3) == 1 && !IsLate(); }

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

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
                    eClassNotFoundError = 1014,
                    eIllegalOpMultinameError = 1078,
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
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_astype(VMFile& file, const Abc::Multiname& mn);
                const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
                const ClassTraits::Traits& GetClassTraits(const Value& v) const;
                void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* XMLSupport_;
                ValueStack OpStack;
            };

            class Object;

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
                    kNumber = 4
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                void Assign(const ASString& v);
                void Assign(const Value& other);
                void SetNull();
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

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

            // src: PC_PDB_2019 0x1420dd220
            void VM::exec_astype(VMFile& file, const Abc::Multiname& mn)
            {
                if (mn.IsRunTime())
                {
                    ThrowVerifyError(VM::Error(VM::eIllegalOpMultinameError, *this));
                    return;
                }
                Value& _1 = OpStack.Top0();
                const ClassTraits::Traits* ctr = Resolve2ClassTraits(file, mn);
                if (ctr && ctr != &GetClassTraits(_1))
                {
                    _1.SetNull();
                    return;
                }
                ThrowVerifyError(VM::Error(VM::eClassNotFoundError, *this));
            }
        }
    }
}
}   // namespace f4m_1420dd220
#pragma pop_macro("SF_INLINE")

// @f4 0x1420dd310
#pragma push_macro("SF_INLINE")
namespace f4m_1420dd310 {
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

// AS3 error class TypeInfo the symbol map leaves unnamed (TypeError)
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdf70;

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
        class ASStringManager;

        struct ASStringNode
        {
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

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

            namespace ClassTraits
            {
                class Traits;
            }

            // stand-in: only the class traits pointer is reached here
            class Class
            {
            public:
                ClassTraits::Traits& GetClassTraits() const { return *pTraits; }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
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
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsClass() const { return GetKind() == kClass; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Class& AsClass() const { return *(Class*)value.VPtr; }
                void SetNull();

                enum PopPickType
                {
                    PopPick
                };
                // takes the stack top over without an AddRef and pops it
                Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value)
                {
                    --s.pCurrent;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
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

            private:
                __declspec(noalias) void ReleaseInternal();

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

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eIsTypeMustBeClassError = 1041
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                void exec_astypelate();
                bool CheckObject(const Value& v)
                {
                    if (v.IsNullOrUndefined())
                    {
                        ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                        return false;
                    }
                    return true;
                }
                bool IsOfType(const Value& v, const ClassTraits::Traits& ctr) const;
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void* unk00[8];
                ValueStack OpStack;
            };

            // src: PC_PDB_2019 0x1420dd310
            void VM::exec_astypelate()
            {
                Value class_value(OpStack, Value::PopPick);
                Value& value = OpStack.Top0();

                if (!class_value.IsClass())
                {
                    if (class_value.IsNullOrUndefined())
                        return ThrowTypeError(Error(class_value.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return ThrowTypeError(Error(eIsTypeMustBeClassError, *this));
                }
                if (!IsOfType(value, class_value.AsClass().GetClassTraits()))
                        value.SetNull();
            }
        }
    }
}
}   // namespace f4m_1420dd310
#pragma pop_macro("SF_INLINE")

// @f4 0x1420dd470
namespace f4m_1420dd470 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;
extern "C" long DAT_146577cc8;

namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
    void SetSInt32(long value);

    CheckResult ToInt32Value(long& r)
    {
        bool rc = true;
        if (Convert2Int32(r))
            SetSInt32(r);
        else
            rc = false;
        return rc;
    }

    long& AsInt()
    {
        return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + 0x10);
    }

    enum { kLastPrimitive = 9 };

    char pad[0x20];

    __forceinline void Release()
    {
        const unsigned long flags = *reinterpret_cast<const unsigned long*>(this);
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = *reinterpret_cast<unsigned long**>(reinterpret_cast<char*>(this) + 8);
            if (--*counter == 0)
                DAT_146577eb0->Free(counter);
            *reinterpret_cast<unsigned long*>(this) &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            FUN_1420c6890(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

template <typename T>
T& ToType(Value& v, bool& success, long& r);

template <>
__forceinline long& ToType<long>(Value& v, bool& success, long& r)
{
    success = success && v.ToInt32Value(r);
    return success ? v.AsInt() : DAT_146577cc8;
}

template <int N, typename T1 = Value, typename T2 = Value>
struct SH2;

template <typename T1, typename T2>
struct SH2<1, T1, T2>
{
    __forceinline SH2(VSBase& stack, long& r)
        : Success(true)
        , _2(ToType<T2>(stack.Top0(), Success, r))
        , _1(ToType<T1>(stack.Top1(), Success, r))
    {
        stack.PopBack();
    }

    bool Success;
    T2 _2;
    T1& _1;

    bool IsOK() const { return Success; }
};

class VM
{
public:
    void exec_bitand();
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420dd470
void VM::exec_bitand()
{
    long r;
    SH2<1, long, long> stack(OpStack, r);
    if (stack.IsOK())
        stack._1 &= stack._2;
}
}
}
}
}   // namespace f4m_1420dd470

// @f4 0x1420dd5c0
namespace f4m_1420dd5c0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;
extern "C" long DAT_146577cc8;

namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
    void SetSInt32(long value);

    CheckResult ToInt32Value(long& r)
    {
        bool rc = true;
        if (Convert2Int32(r))
            SetSInt32(r);
        else
            rc = false;
        return rc;
    }

    long& AsInt()
    {
        return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + 0x10);
    }

    enum { kLastPrimitive = 9 };

    char pad[0x20];

    __forceinline void Release()
    {
        const unsigned long flags = *reinterpret_cast<const unsigned long*>(this);
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = *reinterpret_cast<unsigned long**>(reinterpret_cast<char*>(this) + 8);
            if (--*counter == 0)
                DAT_146577eb0->Free(counter);
            *reinterpret_cast<unsigned long*>(this) &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            FUN_1420c6890(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

template <typename T>
T& ToType(Value& v, bool& success, long& r);

template <>
__forceinline long& ToType<long>(Value& v, bool& success, long& r)
{
    success = success && v.ToInt32Value(r);
    return success ? v.AsInt() : DAT_146577cc8;
}

template <int N, typename T1 = Value, typename T2 = Value>
struct SH2;

template <typename T1, typename T2>
struct SH2<1, T1, T2>
{
    __forceinline SH2(VSBase& stack, long& r)
        : Success(true)
        , _2(ToType<T2>(stack.Top0(), Success, r))
        , _1(ToType<T1>(stack.Top1(), Success, r))
    {
        stack.PopBack();
    }

    bool Success;
    T2 _2;
    T1& _1;

    bool IsOK() const { return Success; }
};

class VM
{
public:
    void exec_bitor();
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420dd5c0
void VM::exec_bitor()
{
    long r;
    SH2<1, long, long> stack(OpStack, r);
    if (stack.IsOK())
        stack._1 |= stack._2;
}
}
}
}
}   // namespace f4m_1420dd5c0

// @f4 0x1420dd6d0
namespace f4m_1420dd6d0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;
extern "C" long DAT_146577cc8;

namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
    void SetSInt32(long value);

    CheckResult ToInt32Value(long& r)
    {
        bool rc = true;
        if (Convert2Int32(r))
            SetSInt32(r);
        else
            rc = false;
        return rc;
    }

    long& AsInt()
    {
        return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + 0x10);
    }

    enum { kLastPrimitive = 9 };

    char pad[0x20];

    __forceinline void Release()
    {
        const unsigned long flags = *reinterpret_cast<const unsigned long*>(this);
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = *reinterpret_cast<unsigned long**>(reinterpret_cast<char*>(this) + 8);
            if (--*counter == 0)
                DAT_146577eb0->Free(counter);
            *reinterpret_cast<unsigned long*>(this) &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            FUN_1420c6890(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

template <typename T>
T& ToType(Value& v, bool& success, long& r);

template <>
__forceinline long& ToType<long>(Value& v, bool& success, long& r)
{
    success = success && v.ToInt32Value(r);
    return success ? v.AsInt() : DAT_146577cc8;
}

template <int N, typename T1 = Value, typename T2 = Value>
struct SH2;

template <typename T1, typename T2>
struct SH2<1, T1, T2>
{
    __forceinline SH2(VSBase& stack, long& r)
        : Success(true)
        , _2(ToType<T2>(stack.Top0(), Success, r))
        , _1(ToType<T1>(stack.Top1(), Success, r))
    {
        stack.PopBack();
    }

    bool Success;
    T2 _2;
    T1& _1;

    bool IsOK() const { return Success; }
};

class VM
{
public:
    void exec_bitxor();
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420dd6d0
void VM::exec_bitxor()
{
    long r;
    SH2<1, long, long> stack(OpStack, r);
    if (stack.IsOK())
        stack._1 ^= stack._2;
}
}
}
}
}   // namespace f4m_1420dd6d0
