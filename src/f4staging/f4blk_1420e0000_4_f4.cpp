// src/f4staging/f4blk_1420e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1420e4020
#pragma push_macro("SF_INLINE")
namespace f4m_1420e4020 {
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
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// Scaleform::GFx::AS3::fl::VerifyErrorTI
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebe2d0;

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

            // stand-in: only the slot and flag reached here
            class XMLSupport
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
                virtual void vf60();
                virtual InstanceTraits::Traits& GetITraitsXMLList() const;

                bool IsEnabled() const { return Enabled; }

                char unk08[0x20];
                bool Enabled;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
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
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }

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
                        op_getdescendants = 0x59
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
                    void exec_getdescendants(unsigned long mn_index);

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

                    Value PopOpValue(State& st)
                    {
                        Value v = st.OpStack.Pop();
                        ++ArgNum;
                        return v;
                    }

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

                struct ReadMnObject : public ReadMn
                {
                    ReadMnObject(VMAbcFile& file, State& st, unsigned long mn_index) : ReadMn(file, st, mn_index), ArgObject(PopOpValue(st)) {}

                    Value ArgObject;
                };

                // src: PC_PDB_2019 0x1420e4020
                void State::exec_getdescendants(unsigned long mn_index)
                {
                    if (!GetVM().GetXMLSupport().IsEnabled())
                    {
                        VM& vm = GetVM();
                        vm.ThrowVerifyError(VM::Error(VM::eNotImplementedError, vm));
                        return;
                    }
                    GetTracer().PushNewOpCode(Abc::Code::op_getdescendants, mn_index);
                    ReadMnObject args(GetFile(), *this, mn_index);
                    OpStack.PushBack(Value(GetVM().GetXMLSupport().GetITraitsXMLList(), Value::NotNull));
                }
            }
        }
    }
}
}   // namespace f4m_1420e4020
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e41d0
#pragma push_macro("SF_INLINE")
namespace f4m_1420e41d0 {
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
// the error class TypeInfo used for eNotImplementedError (unnamed in the symbol map)
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebe2d0;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    struct AllocInfo
    {
        AllocInfo(unsigned statId = 0) : StatId(statId) {}

        unsigned StatId;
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
        virtual void* Alloc(UPInt size, const AllocInfo* info);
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

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            namespace InstanceTraits
            {
                // stand-in: the allocation fields only
                class Traits
                {
                public:
                    void* Alloc() const;

                    char unk00[0x68];
                    unsigned MemSize;
                    char unk6c[0x14];
                    VM* pVM;
                };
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
                void PopBack();

                Value* pCurrent;
            };

            class XMLSupport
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
                virtual void vf60();
                virtual InstanceTraits::Traits& GetITraitsXMLList() const;

                bool IsEnabled() const { return Enabled; }

                char unk08[0x20];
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
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);

                Traits& GetTraits() const { return *pTraits; }

                void* unk08[4];
                Traits* pTraits;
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
                void Pick(Object* v);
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
                    eNotImplementedError = 1001,
                    eDescendentsError = 1016
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_getdescendants(VMFile& file, const Abc::Multiname& mn);
                bool IsException() const { return HandleException; }
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }
                void ThrowReferenceError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdb48); }
                void ThrowErrorNI(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void* unk00[6];
                MemoryHeap* pHeap;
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

            namespace Instances
            {
                namespace fl
                {
                    class XMLList : public Object
                    {
                        friend class AS3::VM;

                    protected:
                        XMLList(InstanceTraits::Traits& t);
                    };
                }
            }

            inline void* InstanceTraits::Traits::Alloc() const
            {
                const AllocInfo info(337);
                return pVM->pHeap->Alloc(MemSize, &info);
            }

            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            // src: PC_PDB_2019 0x1420e41d0
            void VM::exec_getdescendants(VMFile& file, const Abc::Multiname& mn)
            {
                ReadMnObject args(file, mn);
                if (IsException())
                    return;

                if (!GetXMLSupport().IsEnabled())
                    return ThrowErrorNI(Error(eNotImplementedError, *this));

                Object* obj = 0;
                if (args.ArgObject.IsObjectKind())
                    obj = args.ArgObject.GetObject();
                if (obj)
                {
                    InstanceTraits::Traits& itr = GetXMLSupport().GetITraitsXMLList();
                    Instances::fl::XMLList* list = new (itr.Alloc()) Instances::fl::XMLList(itr);
                    args.ArgObject.Pick(list);
                    obj->GetDescendants(*list, args.ArgMN);
                }
                else
                {
                    OpStack.PopBack();
                    ThrowTypeError(Error(eDescendentsError, *this));
                }
            }
        }
    }
}
}   // namespace f4m_1420e41d0
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e43f0
namespace f4m_1420e43f0 {
// src: PC_PDB_2019 0x1420e43f0 (function name, class names)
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

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heap, unsigned __int64 target);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (class template, the move constructor helper and its Construct)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* p, const T& source) { ::new(p) T(source); }
    };

    // src: PDB 1.10.155 (base, member pHeap)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member Data, PushBack, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        // one more slot at the end, then the value built in it
        void PushBack(const T& val)
        {
            Data.ResizeNoConstruct(Data.pHeap, Data.Size + 1);
            ConstructorMov<T>::Construct(Data.Data + Data.Size - 1, val);
        }

        T& operator[](unsigned __int64 i) { return Data.Data[i]; }
        const T& operator[](unsigned __int64 i) const { return Data.Data[i]; }
        bool IsEmpty() const { return Data.Size == 0; }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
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
            void* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class Object;
            class Traits;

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

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the copy constructor, the destructor, the kind
            // enumerators, GetKind, the reference helpers, AddRef, AddRefInternal, Release, ReleaseInternal)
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

                Value() : Flags(0), Bonus() {}

                // the library declares the copy constructor, AddRef and Release force-inlined (SF_INLINE)
                __forceinline Value(const Value& other)
                    : Flags(other.Flags)
                    , Bonus(other.Bonus)
                    , value(other.value)
                {
                    other.AddRef();
                }

                ~Value() { Release(); }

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

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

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

            // src: PDB 1.10.155 (class, member Index, the constructor from a number, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(unsigned __int64 v) : Index(v) {}

                unsigned __int64 Get() const { return Index; }

            private:
                unsigned __int64 Index;
            };

            // src: PDB 1.10.155 (class, members up to pSavedScope, GetSavedScope)
            class CallFrame
            {
            public:
                const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetSavedScope() const { return *pSavedScope; }

                unsigned char unknown000[0x38];
                const ArrayDH<Value, 2, ArrayDefaultPolicy>* pSavedScope;
                unsigned char unknown040[0x48];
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

            namespace Abc
            {
                // src: PDB 1.10.155 (enum type, enumerator)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_getglobalscope = 0x64
                    };
                };
            }

            namespace TR
            {
                class State;
            }

            // src: PDB 1.10.155 (class, members CF, GetSavedScope, GetGlobalObject, PushNewOpCode)
            class Tracer
            {
            public:
                const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetSavedScope() const { return CF.GetSavedScope(); }

            private:
                friend class TR::State;

                // the global object of the traced frame: the first saved scope, else the first register
                Value GetGlobalObject(const TR::State& st) const;

                void PushNewOpCode(Abc::Code::OpCode code);

                unsigned char unknown000[0x20];
                const CallFrame& CF;
                unsigned char unknown028[0x110];
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to OpStack, GetTracer, GetRegister, PushOp, exec_getglobalscope)
                class State
                {
                public:
                    void exec_getglobalscope(bool simulate);

                    Tracer& GetTracer() const { return *pTracer; }
                    const Value& GetRegister(AbsoluteIndex index) const { return Registers[index.Get()]; }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    unsigned __int64 BCP;
                    unsigned __int64 OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    unsigned char unknown058[0x30];
                };
            }

            // The global object of the traced frame: the first saved scope, else the first register
            // src: PC_PDB_2019 0x1420a6af0 (function name)
            // written after the Scaleform GFx 4.3 source
            inline Value Tracer::GetGlobalObject(const TR::State& st) const
            {
                const ArrayDH<Value, 2, ArrayDefaultPolicy>& sss = GetSavedScope();

                if (!sss.IsEmpty())
                    return sss[0];

                return st.GetRegister(AbsoluteIndex(0));
            }

            // src: PC_PDB_2019 0x1420e43f0 (function name)
            // written after the Scaleform GFx 4.3 source
            void TR::State::exec_getglobalscope(bool simulate)
            {
                if (!simulate)
                    GetTracer().PushNewOpCode(Abc::Code::op_getglobalscope);

                PushOp(GetTracer().GetGlobalObject(*this));
            }
        }
    }
}
}   // namespace f4m_1420e43f0

// @f4 0x1420e4530
namespace f4m_1420e4530 {
// src: PC_PDB_2019 0x1420e4530 (function name)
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

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            char operator[](unsigned int index) const { return pNode->pData[index]; }

            ASStringNode* SubstringNode(int start, int end) const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class StringManager;
            class Multiname;
            class AbsoluteIndex;

            template <int Id>
            class RefCountCollector;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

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

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
            // with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object);

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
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

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, IsString, IsObject, GetObjectA, AsString, operator=, Assign, AssignUnsafe, the
            // weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
            // AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef)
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

                Value() : Flags(0), Bonus() {}
                Value(const ASString& v);
                Value(const Value& other);
                explicit Value(Object* v);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASString AsString() const { return ASString(value); }

                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                void Assign(const ASString& v);
                void AssignUnsafe(const Value& other);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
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
                    VU(ASStringNode* v) { VS._1.VStr = v; }
                    VU(Object* v) { VS._1.VObj = v; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const;
                void AddRefClosure() const;
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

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

            // src: PDB 1.10.155 (enumeration and the enumerator of the qualified-name type)
            enum BuiltinTraitsType
            {
                Traits_QName = 12
            };

            // src: PDB 1.10.155 (class, base, members Flags, TraitsType and pVM, GetTraitsType, IsInstanceTraits, GetVM);
            // the members between are gaps; the class-traits flag is bit 5 (a literal, the PDB lacks the enumerator)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x48];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 10, GetTraits, GetVM,
            // GetStringManager, ValueOfUnsafe); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const;

                void ValueOfUnsafe(Value& result);

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members LocalName and Ns, GetLocalName)
                    class QName : public Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }

                        ASString LocalName;
                        SPtr<Namespace> Ns;
                    };
                }
            }

            // The object a value holds, with a reference taken
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // The object of a closure value, with a reference taken
            inline void Value::AddRefClosure() const
            {
                if (value.VS._2.VObj)
                    value.VS._2.VObj->AddRef();
            }

            bool IsQNameObject(const Value& v);

            namespace Abc
            {
                // src: PDB 1.10.155 (enumerations and enumerators)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1,
                    MN_NS_Multi = 2,
                    MN_NameLate = 4,
                    MN_Attr = 8
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_QNameA = 8,
                    MN_RTQName = 1,
                    MN_RTQNameA = 9,
                    MN_RTQNameL = 5,
                    MN_RTQNameLA = 13,
                    MN_Multiname = 2,
                    MN_MultinameA = 10,
                    MN_MultinameL = 6,
                    MN_MultinameLA = 14,
                    MN_Typename = 0x10,
                    MN_Invalid = 0x20
                };
            }

            // src: PDB 1.10.155 (enumeration and the enumerator of the built-in string "valueOf")
            enum BuiltinType
            {
                AS3Builtin_valueOf = 25
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };


            // src: PC_PDB_2019 0x14207dae0 (function name)
            // @f4-second-body 0x14207dae0
            // A reference taken on whatever the value's kind holds
            void Value::AddRefInternal() const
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

            // src: PC_PDB_2019 0x14207db50 (function name)
            // @f4-second-body 0x14207db50
            // One more reference on the weak proxy
            void Value::AddRefWeakRef() const
            {
                Bonus.pWeakProxy->AddRef();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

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

            // src: PDB 1.10.155 (class, members pCurrent and pStack, PushBack)
            class VSBase
            {
            public:
                void PushBack(const Value& val)
                {
                    ++pCurrent;
                    new(pCurrent) Value(val);
                }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class template, members Data and Size, IsEmpty, operator[])
            template <class Elem>
            class ArrayDH
            {
            public:
                bool IsEmpty() const { return Size == 0; }
                Elem& operator[](unsigned __int64 i) const { return Data[i]; }

                Elem* Data;
                unsigned __int64 Size;
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members ReservedNum and pRF, operator[]; the register file derived from it)
            class ValueRegisterFile
            {
            public:
                Value& operator[](unsigned __int64 ind) const { return pRF[ind]; }

                unsigned short ReservedNum;
                Value* pRF;
                unsigned char unknown010[0x18];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class GlobalObjectScript : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, members pRegisterFile and pSavedScope, GetSavedScope, GetRegister,
            // GetGlobalObject); the members between are gaps
            class CallFrame
            {
            public:
                Instances::fl::GlobalObjectScript* GetGlobalObject() const;

                const ArrayDH<Value>& GetSavedScope() const { return *pSavedScope; }
                Value& GetRegister(unsigned __int64 ind) const { return (*pRegisterFile)[ind]; }

                unsigned char unknown000[0x18];
                ValueRegisterFile* pRegisterFile;
                unsigned char unknown020[0x18];
                const ArrayDH<Value>* pSavedScope;
                unsigned char unknown040[0x48];
            };

            // src: PDB 1.10.155 (class template, members Size and Pages, GetSize, Back, operator[]); the pages hold
            // sixty-four frames each
            template <class Elem, int PageBits>
            class ArrayPagedCC
            {
            public:
                unsigned __int64 GetSize() const { return Size; }
                Elem& operator[](unsigned __int64 i) const { return Pages[i >> PageBits][i & ((1u << PageBits) - 1)]; }
                Elem& Back() const { return (*this)[Size - 1]; }

                unsigned char unknown000[8];
                unsigned __int64 Size;
                unsigned __int64 NumPages;
                unsigned __int64 MaxPages;
                Elem** Pages;
            };

            // src: PDB 1.10.155 (class, members OpStack and CallStack, GetCallStack, GetCurrCallFrame, GetGlobalObject,
            // exec_getglobalscope); the members between are gaps
            class VM
            {
            public:
                const ArrayPagedCC<CallFrame, 6>& GetCallStack() const { return CallStack; }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }
                Instances::fl::GlobalObjectScript* GetGlobalObject() const;

                void exec_getglobalscope();

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x88];
                ArrayPagedCC<CallFrame, 6> CallStack;
                unsigned char unknown110[0x1c0];
            };

            // src: PDB 1.10.155 (the copy constructor)
            // @f4-second-body 0x142065a90
            Value::Value(const Value& other)
                : Flags(other.Flags)
                , Bonus(other.Bonus)
                , value(other.value)
            {
                other.AddRef();
            }

            // src: PDB 1.10.155 (the constructor from an object pointer)
            // @f4-second-body 0x142065d50
            Value::Value(Object* v)
                : Flags(kObject)
                , value(v)
            {
                if (v)
                    v->AddRef();
            }

            // The global object of a call frame: the first saved scope's object, else the object in register zero
            // src: PC_PDB_2019 0x1420a6ac0 (function name)
            // written after the Scaleform GFx 4.3 source
            // @f4-second-body 0x1420a6ac0
            Instances::fl::GlobalObjectScript* CallFrame::GetGlobalObject() const
            {
                const ArrayDH<Value>& sss = GetSavedScope();

                if (!sss.IsEmpty())
                    return static_cast<Instances::fl::GlobalObjectScript*>(sss[0].GetObjectA());

                const Value& reg0 = GetRegister(0);
                if (reg0.IsObject())
                    return static_cast<Instances::fl::GlobalObjectScript*>(reg0.GetObjectA());

                return 0;
            }

            // The global object of the running frame (none without a frame)
            // src: PC_PDB_2019 0x1420a6ba0 (function name)
            // written after the Scaleform GFx 4.3 source
            // @f4-second-body 0x1420a6ba0
            Instances::fl::GlobalObjectScript* VM::GetGlobalObject() const
            {
                if (GetCallStack().GetSize() != 0)
                    return GetCurrCallFrame().GetGlobalObject();

                return 0;
            }

            // src: PC_PDB_2019 0x1420e4530 (function name)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_getglobalscope()
            {
                OpStack.PushBack(Value(GetGlobalObject()));
            }
        }
    }
}
}   // namespace f4m_1420e4530

// @f4 0x1420e4610
namespace f4m_1420e4610 {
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

    // src: Scaleform SDK (class shape)
    class Value {
    public:
        enum KindType { kUndefined = 0, kThunkClosure = 9 };

        Value() : Flags(kUndefined), Bonus(nullptr) {}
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
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_getglobalslot(unsigned long slot_index);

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

// src: PC_PDB_2019 0x1420e4610
void TR::State::exec_getglobalslot(unsigned long slot_index)
{
    pTracer->PushNewOpCode(Abc::Code::op_getglobalslot, slot_index);
    PushOp(Value());
}
}   // namespace f4m_1420e4610

// @f4 0x1420e48c0
namespace f4m_1420e48c0 {
// src: PC_PDB_2019 0x1420e48c0 (function name, parameter names, the locals prop and value)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int stat, const char*, unsigned int) : StatId(stat) {}

        unsigned int StatId;
    };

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
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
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

    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // One cache line at the address plus the offset, brought into the second-level cache
                static void Prefetch(const void* where, int lineOffset)
                {
                    _mm_prefetch(static_cast<const char*>(where) + lineOffset, _MM_HINT_T1);
                }

                // Every 32-byte line of the object, the last one first (objects up to eight lines)
                template <class Item>
                static void PrefetchObj(const Item* object)
                {
                    switch ((sizeof(Item) - 1) / 32)
                    {
                    default:
                    case 7:
                        Prefetch(object, 7 * 32);
                    case 6:
                        Prefetch(object, 6 * 32);
                    case 5:
                        Prefetch(object, 5 * 32);
                    case 4:
                        Prefetch(object, 4 * 32);
                    case 3:
                        Prefetch(object, 3 * 32);
                    case 2:
                        Prefetch(object, 2 * 32);
                    case 1:
                        Prefetch(object, 1 * 32);
                    case 0:
                        Prefetch(object, 0);
                    }
                }
            };
        }

        // src: PDB 1.10.155 (the default instruction set)
        typedef SSE::InstructionSet IS;
    }

    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class Elem, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        Elem& operator[](unsigned __int64 at) { return Data[at]; }
        const Elem& operator[](unsigned __int64 at) const { return Data[at]; }

        Elem* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    template <class Elem, int Tag, class PolicyType>
    class ArrayDH;

    // src: PDB 1.10.155 (enumeration and its enumerator)
    enum PickType
    {
        PickValue
    };

    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty,
        // GetHashFlags, GetHash); the hash is the low 24 bits of the node's flags (a literal, the PDB lacks the enumerator)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
            unsigned int GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            unsigned GetHashFlags() const { return pNode->HashFlags; }
            unsigned GetHash() const { return GetHashFlags() & 0xffffff; }

        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor,
        // operator=, operator==, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& from) : ASConstString(from.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& from) { AssignNode(from.pNode); }
            bool operator==(const ASString& with) const { return pNode == with.pNode; }

            // the library forces this member inline
            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class Multiname;
            class AbsoluteIndex;
            class VMAbcFile;
            class VMFile;
            class VMAppDomain;
            class VTable;
            struct TypeInfo;

            namespace Abc
            {
                struct TraitInfo;

                // src: PDB 1.10.155 (enumerations and enumerators)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1,
                    MN_NS_Multi = 2,
                    MN_NameLate = 4,
                    MN_Attr = 8
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_QNameA = 8,
                    MN_RTQName = 1,
                    MN_RTQNameA = 9,
                    MN_RTQNameL = 5,
                    MN_RTQNameLA = 13,
                    MN_Multiname = 2,
                    MN_MultinameA = 10,
                    MN_MultinameL = 6,
                    MN_MultinameLA = 14,
                    MN_Typename = 0x10,
                    MN_Invalid = 0x20
                };

                // src: PDB 1.10.155 (class, members Ind, NextIndex, NameIndex and Kind, GetKind, getNamespaceBits,
                // IsNameLate, IsRunTime, IsCompileTime)
                class Multiname
                {
                public:
                    MultinameKind GetKind() const { return Kind; }
                    MultinameKindBits getNamespaceBits() const { return static_cast<MultinameKindBits>(Kind & MN_NS_Mask); }
                    bool IsNameLate() const { return (GetKind() & MN_NameLate) != 0; }
                    bool IsRunTime() const { return getNamespaceBits() == MN_NS_Runtime; }
                    // known when the code was compiled: not a run-time namespace, or a name that comes late
                    bool IsCompileTime() const { return !IsRunTime() || IsNameLate(); }

                    long Ind;
                    long NextIndex;
                    long NameIndex;
                    MultinameKind Kind;
                };
            }

            class Class;
            class VSBase;
            namespace ClassTraits
            {
                class Traits;
            }
            namespace InstanceTraits
            {
                class Traits;
            }

            template <int Id>
            class RefCountCollector;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class Value;
                template <typename Pointee> friend class SPtr;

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

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines it after the class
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

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
            // with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(Pointee* object);

                SPtr& operator=(Pointee* object) { return SetPtr(object); }

                Pointee* GetPtr() const { return pObject; }
                Pointee& operator*() const { return *pObject; }
                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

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

            public:
                Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool,
            // operator!)
            class CheckResult
            {
            public:
                CheckResult(bool succeeded) : Result(succeeded) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, IsUndefined, IsRefCounted, IsWeakRef, AssignUnsafe, SetFlags, SetKind, SetWeakRef,
            // AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal, AddRefWeakRef, Release, ReleaseInternal,
            // ReleaseWeakRef)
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

                __forceinline Value() : Flags(0), Bonus() {}

                __forceinline Value(const Value& source)
                    : Flags(source.Flags)
                    , Bonus(source.Bonus)
                    , value(source.value)
                {
                    source.AddRef();
                }
                // the other value moved in: its flags cleared, so it holds nothing to let go
                __forceinline Value(Value& moved, PickType)
                    : Flags(moved.Flags)
                    , Bonus(moved.Bonus)
                    , value(moved.value)
                {
                    moved.SetFlags(0);
                }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void AssignUnsafe(const Value& other);
                void AssignUnsafe(Object* v);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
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
                    VU(ASStringNode* node) { VS._1.VStr = node; }
                    VU(Object* object) { VS._1.VObj = object; }

                    double VNumber;
                    VStruct VS;
                };

                void SetFlags(unsigned long bits) { Flags = bits; }
                __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }

                __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

                __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const;
                void AddRefClosure() const;
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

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

            // src: PDB 1.10.155 (class, the attribute and value target enumerations, the bit fields and members,
            // GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 0x10
                };

                enum ValTarget
                {
                    valGet = 0,
                    valExecute = 1
                };

                CheckResult GetSlotValueUnsafe(VM&, Value&, const Value&, const VTable* = 0, ValTarget = valGet) const;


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

            // src: PDB 1.10.155 (class, base); the members after it are one gap
            class Object : public GASRefCountBase
            {
                unsigned char unknown028[0x18];
            };

            // The object a value holds, with a reference taken
            // src: PC_PDB_2019 0x14207db20 (function name)
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // The object of a closure value, with a reference taken
            // src: PC_PDB_2019 0x14207dac0 (function name)
            inline void Value::AddRefClosure() const
            {
                if (value.VS._2.VObj)
                    value.VS._2.VObj->AddRef();
            }


            // src: PC_PDB_2019 0x14207dae0 (function name)
            // @f4-second-body 0x14207dae0
            // A reference taken on whatever the value's kind holds
            void Value::AddRefInternal() const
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

            // src: PC_PDB_2019 0x14207db50 (function name)
            // @f4-second-body 0x14207db50
            // One more reference on the weak proxy
            void Value::AddRefWeakRef() const
            {
                Bonus.pWeakProxy->AddRef();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go and the value cleared to undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a file's multiname)
            class Multiname
            {
            public:
                Multiname(VMFile&, const Abc::Multiname&);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (class, base, members VMRef and AppDomain, GetAppDomain); the members after them are one
            // gap
            class VMFile : public GASRefCountBase
            {
            public:
                VMAppDomain& GetAppDomain() const { return *AppDomain; }

            private:
                VM& VMRef;
                SPtr<VMAppDomain> AppDomain;
                unsigned char unknown038[0x60];
            };

            // src: PDB 1.10.155 (class, members pSI / pValue / pObject, SlotIndex and This, the default constructor,
            // operator bool, IsFound, IsAsValue, IsAsObject, GetAsValue, GetAsObject, GetSlotValueUnsafe); a pointer with the
            // low bit set is a value, with the next bit set an object
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                operator bool() const { return IsFound(); }

                bool IsFound() const
                {
                    return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
                }

                bool IsAsValue() const { return (reinterpret_cast<UPInt>(pValue) & ValueFlagMask) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<UPInt>(pValue) & ObjectFlagMask) != 0; }

                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<UPInt>(pValue) & ~ValueFlagMask); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<UPInt>(pValue) & ~ObjectFlagMask); }

                CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const;

            private:
                enum
                {
                    SlotInfoFlagMask = 0,
                    ValueFlagMask = 1U,
                    ObjectFlagMask = 2U
                };

                union
                {
                    const SlotInfo* pSI;
                    Value* pValue;
                    Object* pObject;
                };

                UPInt SlotIndex;
                Value This;
            };

            // src: PDB 1.10.155 (class, members pCurrent and pStack, PickPushBack)
            class VSBase
            {
            public:
                __forceinline void PickPushBack(Value& item)
                {
                    ++pCurrent;
                    new(pCurrent) Value(item, PickValue);
                }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            extern const TypeInfo DAT_142ebdb48;   // fl::ReferenceErrorTI (src: PDB 1.10.155)
            extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, member OpStack, the ErrorID enumeration and its enumerators, the nested class Error
            // with ID, Message and its constructor, ThrowReferenceError, ThrowTypeError, exec_getlex, ThrowErrorInternal,
            // FindProperty); the members around it are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    ePropertyNotFoundError = 1069,
                    eIllegalOpMultinameError = 1078
                };

                class Error
                {
                public:
                    Error(VM::ErrorID, VM&);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                void ThrowReferenceError(const Error& e);
                void ThrowTypeError(const Error& error);

                void exec_getlex(VMFile& file, const Abc::Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss);

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x270];

            private:
                void ThrowErrorInternal(const Error&, const TypeInfo&);
                void FindProperty(PropRef&, const Multiname&, const ArrayDH<Value, 2, ArrayDefaultPolicy>&, VMAppDomain&);
            };

            // src: PC_PDB_2019 0x142081400 (function name, parameter name)
            // @f4-second-body 0x142081400
            // written after the Scaleform GFx 4.3 source
            // The other value copied into this one, which holds nothing yet, with a reference taken
            void Value::AssignUnsafe(const Value& other)
            {
                if (&other != this)
                {
                    SIMD::IS::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }

            // src: PC_PDB_2019 0x142081560 (function name, parameter name)
            // @f4-second-body 0x142081560
            // written after the Scaleform GFx 4.3 source
            // The object taken as this value's object, with a reference taken (the value holds nothing yet)
            void Value::AssignUnsafe(Object* v)
            {
                SetKind(kObject);
                value = v;
                if (v)
                    v->AddRef();
            }

            // src: PC_PDB_2019 0x1420ac830 (function name, parameter names)
            // @f4-second-body 0x1420ac830
            // written after the Scaleform GFx 4.3 source
            // The value of the property found: the slot asked, or the value or the object the reference holds copied
            CheckResult PropRef::GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt) const
            {
                bool succeeded = true;

                switch (reinterpret_cast<UPInt>(pValue) & 3U)
                {
                case SlotInfoFlagMask:
                    succeeded = pSI->GetSlotValueUnsafe(vm, value, This, 0, vtt);
                    break;
                case ValueFlagMask:
                    value.AssignUnsafe(*GetAsValue());
                    break;
                case ObjectFlagMask:
                    value.AssignUnsafe(GetAsObject());
                    break;
                default:
                    break;
                }

                return succeeded;
            }

            // src: PC_PDB_2019 0x1420d87d0 (function name, parameter name)
            // @f4-second-body 0x1420d87d0
            // A reference error thrown
            void VM::ThrowReferenceError(const Error& e)
            {
                ThrowErrorInternal(e, DAT_142ebdb48);
            }

            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420d8800
            // A type error thrown
            void VM::ThrowTypeError(const Error& error)
            {
                ThrowErrorInternal(error, DAT_142ebdf70);
            }

            // src: PC_PDB_2019 0x1420e48c0 (function name, parameter names, the locals prop and value)
            // written after the Scaleform GFx 4.3 source
            // getlex: the property found on the scope stack and its value pushed (a find and a get in one)
            void VM::exec_getlex(VMFile& file, const Abc::Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss)
            {
                // a multiname that is only known at run time is an illegal operand here
                if (!mn.IsCompileTime())
                    return ThrowTypeError(Error(eIllegalOpMultinameError, *this));

                PropRef prop;
                FindProperty(prop, Multiname(file, mn), ss, file.GetAppDomain());

                if (prop)
                {
                    Value value;

                    if (!prop.GetSlotValueUnsafe(*this, value))
                        return;

                    OpStack.PickPushBack(value);
                }
                else
                {
                    // no object on the scope stack has the property
                    return ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, *this));
                }
            }
        }
    }
}
}   // namespace f4m_1420e48c0
