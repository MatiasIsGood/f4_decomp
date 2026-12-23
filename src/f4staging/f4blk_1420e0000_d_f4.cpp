// src/f4staging/f4blk_1420e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1420ed190
#pragma push_macro("SF_INLINE")
namespace f4m_1420ed190 {
// Scaleform marks its small header inlines SF_INLINE.
#define SF_INLINE __forceinline

// src: PC_PDB_2019 0x1420ed190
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

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

CheckResult SetProperty(VM& vm, const Value& _this, const Multiname& prop_name, const Value& value);

// fl::TypeError type info.
extern const TypeInfo DAT_142ebdf70;

class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError      = 1009,
        eConvertUndefinedToObjectError = 1010
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int      ID;       // 0x00
        ASString Message;  // 0x08
    };

    bool IsException() const { return HandleException; }
    void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

    void exec_setproperty(VMFile& file, const Abc::Multiname& mn);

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
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    bool        HandleException;     // 0xA8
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

struct ReadValueMnObject : public StackReader
{
    SF_INLINE ReadValueMnObject(VMFile& file, const Abc::Multiname& mn)
        : StackReader(file.GetVM())
        , ArgValue(OpStack, Value::PickTag())
        , ArgMN(file, mn)
    {
        Read(ArgMN);
        ArgObject.PickUnsafe(OpStack);
        OpStack.PopBack();
        if (ArgObject.IsNullOrUndefined())
            GetVM().ThrowTypeError(VM::Error(ArgObject.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
    }

    SF_INLINE ~ReadValueMnObject() {}

    Value     ArgValue;   // 0x10
    Multiname ArgMN;      // 0x30
    Value     ArgObject;  // 0x60
};

void VM::exec_setproperty(VMFile& file, const Abc::Multiname& mn)
{
    ReadValueMnObject args(file, mn);

    if (IsException())
        return;

    SetProperty(*this, args.ArgObject, args.ArgMN, args.ArgValue);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ed190
#pragma pop_macro("SF_INLINE")

// @f4 0x1420ed360
#pragma push_macro("SF_INLINE")
namespace f4m_1420ed360 {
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
                void Assign(const Value& other);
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
                void ReleaseInternal();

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
                        op_setslot = 0x6d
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
                    void exec_setslot(unsigned long slot_index, bool simulate);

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

                struct ReadValueObject : public ReadArgs
                {
                    ReadValueObject(VM& _vm, State& _st) : ReadArgs(_vm, _st), ArgValue(PopOpValue(_st)), ArgObject(PopOpValue(_st)) {}
                    __declspec(noalias) ~ReadValueObject();

                    Value ArgValue;
                    Value ArgObject;
                };

                // src: PC_PDB_2019 0x1420ed360
                void State::exec_setslot(unsigned long slot_index, bool simulate)
                {
                    if (!simulate)
                        GetTracer().PushNewOpCode(Abc::Code::op_setslot, slot_index);
                    ReadValueObject args(GetVM(), *this);
                }
            }
        }
    }
}
}   // namespace f4m_1420ed360
#pragma pop_macro("SF_INLINE")

// @f4 0x1420ed3e0
namespace f4m_1420ed3e0 {
// src: PC_PDB_2019 0x1420ed3e0 (function name, parameter and local names)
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

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, Free: the dynamic-heap allocator frees in the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    static void Free(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, the local-heap allocator)
template <int Tag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (class template, Construct, Construct with a source, ConstructArray, DestructArray)
template <class ElemT>
class ConstructorMov
{
public:
    // a default object built in place
    static void Construct(void* where)
    {
        ::new (where) ElemT;
    }

    // a copy of the source built in place
    static void Construct(void* where, const ElemT& from)
    {
        ::new (where) ElemT(from);
    }

    // default objects built one after another
    static void ConstructArray(void* where, size_t total)
    {
        unsigned char* place = static_cast<unsigned char*>(where);
        for (size_t built = 0; built < total; ++built, place += sizeof(ElemT))
            Construct(place);
    }

    // the objects destroyed from the last one back
    static void DestructArray(ElemT* items, size_t total)
    {
        items += total - 1;
        for (size_t done = 0; done < total; ++done, --items)
            items->~ElemT();
    }
};

// src: PDB 1.10.155 (struct template, the allocator over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the local-heap allocator over those bases)
template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy, the destructor, ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;

    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }

    void ResizeNoConstruct(const void*, size_t);

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer, Resize)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    // the size changed in the array's heap, the places added default-built
    void Resize(size_t wanted)
    {
        size_t had = this->Size;
        this->ResizeNoConstruct(pHeap, wanted);
        if (wanted > had)
            AllocT::ConstructArray(this->Data + had, wanted - had);
    }

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the array over its data, IsEmpty, Resize, GetDataPtr, operator[], GetSize)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;

    bool IsEmpty() const { return Data.Size == 0; }
    void Resize(size_t wanted) { Data.Resize(wanted); }

    const ValueType* GetDataPtr() const { return Data.Data; }
    ValueType* GetDataPtr() { return Data.Data; }

    const ValueType& operator[](size_t pos) const { return Data.Data[pos]; }

    size_t GetSize() const { return Data.Size; }

    ArrayDataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (struct template, the general array data)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
};

// src: PDB 1.10.155 (class template, the array in the local heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, member pV, the constructor from a pointer, GetPtr)
template <class Held>
class Pickable
{
public:
    explicit Pickable(Held* ptr) : pV(ptr) {}

    Held* GetPtr() const { return pV; }
    Held* operator->() const { return pV; }

    Held* pV;
};

namespace GFx
{
class ASStringManager;
class ASString;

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

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, the constructor)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (class, CreateConstStringNode, CreateConstString); its members are one gap
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char*, size_t, unsigned long);
    ASString CreateConstString(const char* text) { return ASString(CreateConstStringNode(text, strlen(text), 0)); }

    unsigned char unknown000[0xa0];
};

namespace AS3
{
class Object;
class Traits;
class VM;
class VMAbcFile;
class CheckResult;
class VSBase;
struct TypeInfo;
class ASRefCountCollector;
class STPtr;

template <class Pointee>
class APtr;

namespace Abc
{
    class Multiname;
    class ValueDetail;
}

namespace InstanceTraits
{
    class Traits;

    namespace fl
    {
        class Array;
    }
}

namespace ClassTraits
{
    class Traits;
}

template <int Id>
class RefCountCollector;

namespace Instances
{
    namespace fl
    {
        class Namespace;
        class GlobalObjectScript;
    }
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap; the access and friend lines are the library's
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
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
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
        // src: PDB 1.10.155 (class, base); its members are one gap
        class Namespace : public GASRefCountBase
        {
            unsigned char unknown028[0x40];
        };
    }
}

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, operator=, SetPtr, Set,
// GetPtr, operator*, the conversion, AddRef, Release); a pointer with its low bit set holds no reference
template <class Pointee>
class SPtr
{
public:
    SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
    SPtr(const SPtr& source) : pObject(source.pObject) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr& operator=(const SPtr& from) { return Set(from); }
    SPtr& operator=(Pointee* object) { return SetPtr(object); }

    // the new object taken, with a reference, in place of the held one
    // src: PC_PDB_2019 0x1420d1a30 (parameter name; kept copy)
    SPtr& SetPtr(Pointee* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();

            pObject = p;
        }

        return *this;
    }

    // the other pointer's object taken, with a reference, in place of this one's
    SPtr& Set(const SPtr& from)
    {
        if (&from != this)
        {
            from.AddRef();
            Release();

            pObject = from.pObject;
        }

        return *this;
    }

    Pointee* GetPtr() const { return pObject; }
    Pointee& operator*() const { return *pObject; }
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

    mutable Pointee* pObject;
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

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator!)
class CheckResult
{
public:
    CheckResult(bool passed) : Result(passed) {}
    CheckResult(const CheckResult& source) : Result(source.Result) {}
    ~CheckResult() {}

    bool operator!() const { return !Result; }
    void DoNotCheck() const {}

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, GetKind, IsUndefined, IsString, IsObject, IsNull, IsNullOrUndefined, GetObjectA, GetVTableInd,
// operator=, Assign, IsRefCounted, IsWeakRef, the weak-reference and kind helpers, SetSuperCall, AddRef, AddRefString, AddRefObject,
// AddRefClosure, AddRefInternal, AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef,
// PickUnsafe, GetUndefined)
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

    static const Value& GetUndefined();

    // a copy, with a reference taken on what it holds
    Value(const Value& source)
        : Flags(source.Flags)
        , Bonus(source.Bonus)
        , value(source.value)
    {
        source.AddRef();
    }

    // the top value of the stack, taken off it
    Value(VSBase& stack);

    explicit Value(Object* object);

    // a closure over the object's virtual-table method, with a reference taken on the object
    Value(Object* object, int slot, bool viaSuper)
        : Flags(kVTableIndClosure)
        , value(object, slot)
    {
        AddRefClosure();
        SetSuperCall(viaSuper);
    }

    // the object of a pickable pointer taken over without a new reference
    template <class Owned>
    Value(Pickable<Owned> owned) : Flags(0) { PickUnsafe(owned); }
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    static bool IsString(const KindType kind) { return kind == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    bool IsNull() const
    {
        const KindType kind = GetKind();
        return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
    }

    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

    Object* GetObjectA() const { return value.VS._1.VObj; }
    int GetVTableInd() const { return value; }

    Value& operator=(const Value& source)
    {
        Assign(source);
        return *this;
    }

    void Assign(const Value& other);

    static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    template <class Owned>
    void PickUnsafe(Pickable<Owned> owned) { PickUnsafe(owned.GetPtr()); }
    void PickUnsafe(Object* object);

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors and conversion)
    union V1U
    {
        long VInt;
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
        VU(Object* object) { VS._1.VObj = object; }
        VU(Object* object, int slot)
        {
            VS._2.VObj = object;
            VS._1.VInt = slot;
        }

        operator int() const { return VS._1.VInt; }

        double VNumber;
        VStruct VS;
    };

    void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }
    // the super-call bit is 0x800 (a literal, the PDB lacks the enumerator)
    void SetSuperCall(bool on) { Flags = (Flags & ~0x800) | (-static_cast<long>(on) & 0x800); }
    void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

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

typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;


namespace Abc
{
    struct TraitInfo;
}

// src: PDB 1.10.155 (class, member Index, the constructor, Get)
class SlotIndex
{
public:
    explicit SlotIndex(unsigned long number) : Index(number) {}
    unsigned long Get() const { return Index; }

protected:
    unsigned long Index;
};

// src: PDB 1.10.155 (class, member Index, the constructors, operator<, Get)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(__int64 number) : Index(number) {}
    explicit AbsoluteIndex(SlotIndex number, const Traits& owner);

    bool operator<(unsigned __int64 other)
    {
        return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
    }
    unsigned long Get() const { return static_cast<unsigned long>(Index); }

protected:
    __int64 Index;
};

// src: PDB 1.10.155 (class, the bit fields and members, SetSlotValue)
class SlotInfo
{
public:
    CheckResult SetSlotValue(VM& machine, const Value& item, Object* const target) const;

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

// src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd, MemSize, pVM and InitScope,
// GetFirstOwnSlotIndex, GetVM, GetSlotInfo, SetSlotValue); the members between are gaps
class Traits : public GASRefCountBase, public Slots
{
public:
    AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }
    VM& GetVM() const { return *pVM; }
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

    CheckResult SetSlotValue(AbsoluteIndex at, const Value& item, Object* const target = 0)
    {
        return GetSlotInfo(at).SetSlotValue(GetVM(), item, target);
    }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned char unknown060[0x8];
    unsigned int MemSize;
    unsigned char unknown06c[0x14];
    VM* pVM;
    unsigned char unknown088[0x20];
    ValueArrayDH InitScope;
};

// src: PDB 1.10.155 (class, base, member pTraits, GetTraits, SetSlotValue); the members after pTraits are one gap
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits; }

    CheckResult SetSlotValue(SlotIndex ind, const Value& value);

    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (the constructor from a slot index and traits; the library defines it after the traits class)
inline AbsoluteIndex::AbsoluteIndex(SlotIndex number, const Traits& owner)
    : Index(static_cast<__int64>(number.Get()) - 1 + owner.GetFirstOwnSlotIndex().Get())
{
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

// src: PDB 1.10.155 (class, members pCurrent and pStack, GetCurrent, Release0)
class VSBase
{
    friend class Value;

public:
    Value* GetCurrent() const { return pCurrent; }
    void Release0() { --pCurrent; }

protected:
    Value* pCurrent;
    Value* pStack;
};

// src: PDB 1.10.155 (class, base, Reserve, ReleaseReserved, GetFirst); the members after the base are one gap
class ValueStack : public VSBase
{
public:
    void Reserve(unsigned short);
    void ReleaseReserved(Value*);
    Value* GetFirst() const { return pStack; }

private:
    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (class, members ReservedNum and pRF, operator[])
class VRFBase
{
public:
    const Value& operator[](unsigned __int64 at) const { return pRF[at]; }
    Value& operator[](unsigned __int64 at) { return pRF[at]; }

protected:
    unsigned short ReservedNum;
    Value* pRF;
};

// src: PDB 1.10.155 (class, base, Reserve, ReleaseReserved); the members after the base are one gap
class ValueRegisterFile : public VRFBase
{
public:
    void Reserve(unsigned short);
    void ReleaseReserved(unsigned short);

private:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (the constructor from a value stack)
// the top value of the stack moves into the new value, and the stack drops it (the library defines it in its
// header after the register file class)
inline Value::Value(VSBase& stack)
    : Flags(stack.pCurrent->Flags)
    , Bonus(stack.pCurrent->Bonus)
    , value(stack.pCurrent->value)
{
    stack.Release0();
}

// src: PDB 1.10.155 (enumeration and the enumerator of the built-in string "valueOf")
enum BuiltinType
{
    AS3Builtin_valueOf = 25
};


struct TypeInfo;
extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, the ErrorID enumeration and its enumerators, the nested class Error with ID, Message and
// its constructor, members OpStack and HandleException, IsException, ThrowTypeError, ThrowErrorInternal,
// exec_setslot); the members between are gaps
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
        Error(VM::ErrorID, VM&);

    private:
        VM::ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }

    void ThrowTypeError(const Error& e);

    void exec_setslot(unsigned long slot_index);

    unsigned char unknown000[0x40];
    ValueStack OpStack;
    unsigned char unknown060[0x48];
    bool HandleException;
    unsigned char unknown0a9[0x227];

private:
    void ThrowErrorInternal(const Error&, const TypeInfo&);
};

// src: PDB 1.10.155 (function name, parameter name)
// @f4-second-body 0x1420d8800
// A type error thrown
void VM::ThrowTypeError(const Error& e)
{
    ThrowErrorInternal(e, DAT_142ebdf70);
}

// src: PDB 1.10.155 (function name)
// @f4-second-body 0x1420d2580
// The value stored in the slot of the object's traits that the one-based slot index names
CheckResult Object::SetSlotValue(SlotIndex ind, const Value& value)
{
    return GetTraits().SetSlotValue(AbsoluteIndex(ind, GetTraits()), value, this);
}

// src: PDB 1.10.155 (class, members VMRef and OpStack, the constructor, CheckObject, GetVM, GetOpStack)
class StackReader
{
public:
    StackReader(VM& owner)
        : VMRef(owner)
        , OpStack(owner.OpStack)
    {
    }

    // a null or undefined object throws a type error
    void CheckObject(const Value& subject) const
    {
        if (subject.IsNullOrUndefined())
            GetVM().ThrowTypeError(VM::Error(
                subject.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
                GetVM()));
    }

protected:
    VM& GetVM() const { return VMRef; }
    ValueStack& GetOpStack() { return OpStack; }

private:
    VM& VMRef;
    ValueStack& OpStack;
};

// src: PDB 1.10.155 (struct, base, member ArgValue, the constructor)
struct ReadValue : public StackReader
{
    ReadValue(VM& vm)
        : StackReader(vm)
        , ArgValue(GetOpStack())
    {
    }

    Value ArgValue;
};

// src: PDB 1.10.155 (struct, base, member ArgObject, the constructor)
struct ReadValueObject : public ReadValue
{
    ReadValueObject(VM& vm)
        : ReadValue(vm)
        , ArgObject(GetOpStack())
    {
        CheckObject(ArgObject);
    }

    const Value ArgObject;
};

// src: PC_PDB_2019 0x1420ed3e0 (function name, parameter and local names)
// written after the Scaleform GFx 4.3 source
void VM::exec_setslot(unsigned long slot_index)
{
    ReadValueObject args(*this);

    if (IsException())
        return;

    args.ArgObject.GetObjectA()->SetSlotValue(SlotIndex(slot_index), args.ArgValue).DoNotCheck();
}
}
}
}
}   // namespace f4m_1420ed3e0

// @f4 0x1420ed560
#pragma push_macro("SF_INLINE")
namespace f4m_1420ed560 {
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
            class VTable;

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
                const Traits* GetParent() const { return pParent; }
                VTable& GetVT() const;

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
                char unk7c[0x14];
                Traits* pParent;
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
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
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
                void exec_setsuper(VMFile& file, const Traits& ot, const Abc::Multiname& mn);
                Traits& GetValueTraits(const Value& v) const;
                bool IsException() const { return HandleException; }
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }
                void ThrowReferenceError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdb48); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void* unk00[5];
                // raised while initproperty may write const slots
                int InInitializer;
                void* unk30;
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

            class Object;

            class SlotInfo
            {
            public:
                CheckResult SetSlotValue(VM& vm, const Value& v, const Value& _this, const VTable* vt) const;
            };

            const SlotInfo* FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& index, Object* obj);

            struct ReadValueMn : public StackReader
            {
                ReadValueMn(VMFile& file, const Abc::Multiname& mn)
                    : StackReader(file.GetVM()), ArgValue(OpStack, Value::PopPick), ArgMN(file, mn)
                {
                    Read(ArgMN);
                }

                Value ArgValue;
                Multiname ArgMN;
            };

            struct ReadValueMnObject : public ReadValueMn
            {
                ReadValueMnObject(VMFile& file, const Abc::Multiname& mn)
                    : ReadValueMn(file, mn), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            // src: PC_PDB_2019 0x1420ed560
            void VM::exec_setsuper(VMFile& file, const Traits& ot, const Abc::Multiname& mn)
            {
                ReadValueMnObject args(file, mn);
                if (IsException())
                    return;

                const Traits* tr = &ot;
                if (tr == NULL)
                    tr = &GetValueTraits(args.ArgObject);

                const Traits* parent = tr->GetParent();
                const SlotInfo* si = NULL;
                if (parent)
                {
                    UPInt index = 0;
                    si = FindFixedSlot(*this, *parent, args.ArgMN, index, NULL);
                }
                if (!si || !si->SetSlotValue(*this, args.ArgValue, args.ArgObject, &parent->GetVT()))
                    return ThrowReferenceError(Error(eReadSealedError, *this));
            }
        }
    }
}
}   // namespace f4m_1420ed560
#pragma pop_macro("SF_INLINE")

// @f4 0x1420eda80
namespace f4m_1420eda80 {
// src: PC_PDB_2019 0x1420eda80

namespace Scaleform
{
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
    virtual void Free(void* ptr);
};

class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
};

namespace UTF8Util
{
    __int64 GetByteIndex(__int64 index, const char* putf8str, __int64 length);
}

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        long RefCount;
        char Data[1];

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::pGlobalHeap->Free(this);
        }
    };

    unsigned __int64 HeapTypeBits;

    String(const char* pdata);
    ~String()
    {
        DataDesc* pdata = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
        pdata->Release();
    }
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace ASUtils
{
    unsigned long SkipWhiteSpace(const String& str);
}

namespace NumberUtil
{
    double POSITIVE_INFINITY();
    double POSITIVE_ZERO();
    double StringToDouble(const char* str, unsigned long strLen, unsigned long* offset);
    double StringToInt(const char* str, unsigned long strLen, long radix, unsigned long* offset);
}

namespace AS3
{
class StringManager;
class FlashUI;
class XMLSupport;
class Value;
class Object;
class Namespace;

template <int Stat>
class RefCountBaseGC
{
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int RefCount;

    void AddRef() const
    {
        const_cast<RefCountBaseGC*>(this)->RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }

    void Release() const
    {
        if ((RefCount & 0x3FFFFFu) != 0)
        {
            const_cast<RefCountBaseGC*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Memory::pGlobalHeap->Free(this);
    }

    int RefCount;
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    void Release0();
};

class ValueStack : public VSBase
{
};

class Value
{
public:
    typedef double Number;

    enum Hint
    {
        hintNone = 0,
        hintNumber = 1,
        hintString = 2
    };

    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kThunkFunction = 6,
        kThunkClosure = 7,
        kVTableInd = 8,
        kVTableIndClosure = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction2 = 15,
        kMethodIndClosure = 16,
        kVTableIndClosure2 = 17
    };

    union V1U
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        GFx::ASStringNode* VStr;
        Object* VObj;
        Namespace* VNs;
        RefCountBaseGC<328>* VGC;
        void* VPtr;
    };

    union V2U
    {
        RefCountBaseGC<328>* VGC;
        void* VPtr;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VStruct VS;
        Number VNumber;
    };

    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    unsigned int Flags;
    Extra Bonus;
    VU value;

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    Value(VSBase& s);

    ~Value()
    {
        Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1Fu); }
    bool IsRefCounted() const { return GetKind() > kVTableIndClosure; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
            {
                Bonus.pWeakProxy->Release();
                Flags &= ~0x21Fu;
                Bonus.pWeakProxy = 0;
                value.VS._1.VPtr = 0;
                value.VS._2.VPtr = 0;
            }
            else
            {
                ReleaseInternal();
            }
        }
    }

    void AddRef() const
    {
        const KindType kind = GetKind();
        if (kind > kVTableIndClosure)
        {
            if (IsWeakRef())
            {
                ++Bonus.pWeakProxy->RefCount;
            }
            else if (kind == kString)
            {
                ++value.VS._1.VStr->RefCount;
            }
            else if (kind > kString)
            {
                if (kind <= kThunkFunction2)
                {
                    if (value.VS._1.VGC)
                        value.VS._1.VGC->AddRef();
                }
                else if (kind <= kVTableIndClosure2)
                {
                    if (value.VS._2.VGC)
                        value.VS._2.VGC->AddRef();
                }
            }
        }
    }

    void Assign(const Value& other);
    void Assign(const GFx::ASString& v);

    inline CheckResult Convert2NumberInline(Number& result) const;

    void SetNumber(Number v);

private:
    CheckResult Convert2NumberInternal(Number& result, KindType kind) const;
    void ReleaseInternal();
};

class Object : public RefCountBaseGC<328>
{
public:
    CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);
};

class Namespace : public RefCountBaseGC<328>
{
public:
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    GFx::ASString Uri;
};

inline void VSBase::Release0() { --pCurrent; }

inline Value::Value(VSBase& s)
    : Flags(s.pCurrent->Flags)
    , Bonus(s.pCurrent->Bonus)
    , value(s.pCurrent->value)
{
    s.Release0();
}

// @f4-second-body 0x1420c6890
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        if (--value.VS._1.VStr->RefCount == 0)
            value.VS._1.VStr->ReleaseNode();
        break;
    case kNamespace:
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction2:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VPtr) & 1)
            value.VS._1.VPtr = reinterpret_cast<void*>(reinterpret_cast<unsigned __int64>(value.VS._1.VPtr) - 1);
        else if (value.VS._1.VGC)
            value.VS._1.VGC->Release();
        break;
    case kMethodIndClosure:
    case kVTableIndClosure2:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VPtr) & 1)
            value.VS._2.VPtr = reinterpret_cast<void*>(reinterpret_cast<unsigned __int64>(value.VS._2.VPtr) - 1);
        else if (value.VS._2.VGC)
            value.VS._2.VGC->Release();
        break;
    default:
        break;
    }
}

// @f4-second-body 0x142080fd0
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

// @f4-second-body 0x1420873d0
CheckResult Value::Convert2NumberInternal(Number& result, KindType kind) const
{
    if (kind == kString)
    {
        GFx::ASStringNode* pnode = value.VS._1.VStr;
        if (!pnode || pnode->Size == 0)
        {
            result = NumberUtil::POSITIVE_ZERO();
            return true;
        }

        unsigned long offset = 0;
        const unsigned long len = pnode->Size;
        const char* pstr = pnode->pData;
        double d = NumberUtil::StringToDouble(pstr, len, &offset);

        union { double d; unsigned __int64 u; } bits;
        bits.d = d;
        bool isNaN = ((bits.u & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL) && ((bits.u & 0x000FFFFFFFFFFFFFULL) != 0);

        if (isNaN || d == 0.0)
        {
            if (offset == len)
            {
                result = NumberUtil::POSITIVE_ZERO();
                return true;
            }
            if (d == 0.0)
            {
                String tail(pstr + offset);
                unsigned long ws = ASUtils::SkipWhiteSpace(tail);
                __int64 byteIdx = UTF8Util::GetByteIndex(ws, pstr + offset, len - offset);
                if (static_cast<unsigned long>(offset + byteIdx) >= len)
                {
                    result = d;
                    return true;
                }
            }
            d = NumberUtil::StringToInt(pstr, len, 0, &offset);
        }

        String tail(pstr + offset);
        unsigned long ws = ASUtils::SkipWhiteSpace(tail);
        __int64 byteIdx = UTF8Util::GetByteIndex(ws, pstr + offset, len - offset);
        if (static_cast<unsigned long>(offset + byteIdx) < len)
            result = NumberUtil::POSITIVE_INFINITY();
        else
            result = d;
        return true;
    }

    const KindType k = GetKind();
    if (((k >= kObject && k <= kThunkFunction2) || k == kString) && value.VS._1.VPtr == 0)
    {
        result = NumberUtil::POSITIVE_ZERO();
        return true;
    }

    Value v;
    if (k <= kNumber || k == kString)
    {
        v.Assign(*this);
    }
    else if (k == kNamespace)
    {
        v.Assign(value.VS._1.VNs->Uri);
    }
    else if (k == kThunk || k == kThunkClosure || k == kMethodIndClosure || k == kVTableIndClosure2 || value.VS._1.VObj == 0)
    {
        v.Flags = kNumber;
        v.value.VNumber = 0.0;
    }
    else
    {
        if (!value.VS._1.VObj->GetDefaultValueUnsafe(v, Value::hintNumber))
            return false;
    }

    if (!v.Convert2NumberInline(result))
        return false;

    return true;
}

inline CheckResult Value::Convert2NumberInline(Number& result) const
{
    const KindType kind = GetKind();

    switch (kind)
    {
    case kUndefined:
        result = NumberUtil::POSITIVE_INFINITY();
        break;
    case kBoolean:
        result = value.VS._1.VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
        break;
    case kInt:
        result = static_cast<Number>(value.VS._1.VInt);
        break;
    case kUInt:
        result = static_cast<Number>(value.VS._1.VUInt);
        break;
    case kNumber:
        result = value.VNumber;
        break;
    default:
        return Convert2NumberInternal(result, kind);
    }

    return true;
}

template <int N, typename T1, typename T2>
struct SH2;

template <>
struct SH2<1, Value, Value>
{
    SH2(VSBase& s)
        : _2(s)
        , _1(s.pCurrent)
    {
    }

    Value _2;
    Value* _1;
};

class VM
{
public:
    virtual ~VM();

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;

    void exec_subtract();
};

void VM::exec_subtract()
{
    Value::Number right = 0.0;
    Value::Number left;
    SH2<1, Value, Value> stack(OpStack);

    if (stack._1->Convert2NumberInline(left) && stack._2.Convert2NumberInline(right))
        stack._1->SetNumber(left - right);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420eda80
