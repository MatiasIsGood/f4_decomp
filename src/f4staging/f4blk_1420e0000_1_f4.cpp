// src/f4staging/f4blk_1420e0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <xmmintrin.h>
#include <string.h>

// @f4 0x1420e1110
#pragma push_macro("SF_INLINE")
namespace f4m_1420e1110 {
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
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eCannotCallMethodAsConstructor = 1064,
                    eNotConstructorError = 1115,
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
                void exec_construct(UInt32 arg_count);
                bool IsException() const { return HandleException; }
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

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
                void* unk48[12];
                bool HandleException;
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
                    kNumber = 4,
                    kVTableInd = 7,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15,
                    kVTableIndClosure = 17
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

                static const Value& GetUndefined();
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
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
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

            // stand-in: only the Call slot is reached here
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
                virtual void vf40();
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* argv);
                virtual void vf50();
                virtual void vf58();
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
void __cdecl FUN_142c01110();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&DAT_146577d08) Value();
                    atexit(FUN_142c01110);
                }
                return DAT_146577d08;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
            struct ArrayDH
            {
                T* Data;
                UPInt Size;
                SizePolicy Policy;
                MemoryHeap* pHeap;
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

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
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

            // src: PC_PDB_2019 0x1420e1110
            void VM::exec_construct(UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                Value& _this = args.ArgObject;
                if (_this.IsNullOrUndefined())
                    ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));
                else if (_this.GetKind() == Value::kVTableInd || _this.GetKind() == Value::kVTableIndClosure)
                    ThrowTypeError(VM::Error(VM::eCannotCallMethodAsConstructor, *this));
                else if (!_this.IsObject())
                    ThrowTypeError(VM::Error(VM::eNotConstructorError, *this));
                else
                    _this.GetObject()->Construct(_this, arg_count, args.GetCallArgs(), false);
            }
        }
    }
}
}   // namespace f4m_1420e1110
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e12c0
namespace f4m_1420e12c0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp, VM::exec_constructprop
// src: PC_PDB_2019 0x1420e12c0

namespace Scaleform {

typedef unsigned long UInt32;
typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void* p);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" int atexit(void (*)());

namespace Scaleform { namespace GFx { namespace AS3 { struct TypeInfo; } } }
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdf70;
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdb48;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { RefCount++; }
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
    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMFile;
class VMAppDomain;
class Value;
class Traits;
class Class;
class ThunkInfo;
class VTable;
class SlotInfo;
class PropRef;
class Object;

namespace Abc
{
    class Multiname
    {
        long Ind;
        long NextIndex;
        long NameIndex;
        long Kind;
    };
    enum MultinameKindBits { MN_NS_Qualified = 0, MN_NS_Runtime = 1, MN_NS_Multi = 2, MN_NS_Mask = 3 };
}

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool Result;
};

class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    void AddRef() const
    {
        ++RefCount;
        RefCount = (RefCount & ~(7u << 28)) | 0;
        RefCount &= ~0x400000u;
    }
    void* pRCC;
    void* pPrev;
    void* pNext;
    mutable UInt32 RefCount;
};

class Object : public RefCountBaseGC
{
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
};

class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }
    int RefCount;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0, kBoolean, kInt, kUInt, kNumber,
        kThunk, kMethodInd, kVTableInd,
        kInstanceTraits, kClassTraits,
        kString, kNamespace,
        kObject, kClass, kFunction, kThunkFunction, kThunkClosure, kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    struct V1U
    {
        union
        {
            bool VBool;
            int VInt;
            ASStringNode* VStr;
            Object* VObj;
        };
    };
    struct VS_
    {
        V1U _1;
        Object* _2;
    };
    union VU
    {
        VU() {}
        VU(Object* v) { VS._1.VObj = v; }
        VS_ VS;
    };

    Value() : Flags(kUndefined) {}
    ~Value() { Release(); }

    static const Value& GetUndefined()
    {
        static Value v;
        return v;
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    Object* GetObject() const { return value.VS._1.VObj; }

    void AssignUnsafe(const Value& other);
    void AssignUnsafe(Object* v);

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }
    void AddRefClosure() const
    {
        if (value.VS._2)
            value.VS._2->AddRef();
    }
    void AddRefWeakRef() const { ++Bonus.pWeakProxy->RefCount; }
    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace: case kObject: case kClass: case kFunction: case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure: case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }
    void FUN_1420c6890();
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2 = 0;
        Flags = (Flags & ~kindMask) | kUndefined;
        Flags &= ~weakRefMask;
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
                FUN_1420c6890();
        }
    }

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

inline void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        _mm_prefetch((const char*)&other, _MM_HINT_T1);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

inline void Value::AssignUnsafe(Object* v)
{
    Release();
    Flags = (Flags & ~kindMask) | kObject;
    value = v;
    AddRefObject();
}

class ValueArrayDH
{
public:
    const Value* GetDataPtr() const { return Data; }
    const Value* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ValueStack
{
public:
    Value& Top0() const { return *pCurrent; }
    void Release0() { --pCurrent; }
    Value* pCurrent;
};

class Multiname;

class StackReader
{
public:
    StackReader(VM& vm);
    VM& VMRef;
    ValueStack& OpStack;

    void CheckObject(const Value& v) const;
    VM& GetVM() const { return VMRef; }
    ValueStack& GetOpStack() { return OpStack; }
    Value& Back() { return GetOpStack().Top0(); }
protected:
    void Read(Multiname& obj);
};

class Multiname
{
public:
    Multiname(VMFile& file, const Abc::Multiname& mn);
    ~Multiname();
    bool IsQName() const
    {
        const int bits = Kind & Abc::MN_NS_Mask;
        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }
    int Kind;
    RefCountBaseGC* Obj;
    Value Name;
};

struct ReadArgs : public StackReader
{
    ReadArgs(VM& vm, UInt32 arg_count);
    ~ReadArgs();
    const Value* GetCallArgs() const
    {
        if (ArgNum <= 8)
            return FixedArr;
        else
            return CallArgs.GetDataPtr();
    }
    const unsigned ArgNum;
    Value FixedArr[8];
    ValueArrayDH CallArgs;
};

struct ReadArgsMn : public ReadArgs
{
    inline ReadArgsMn(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn);
    Multiname ArgMN;
};

struct ReadArgsMnObjectRef : public ReadArgsMn
{
    inline ReadArgsMnObjectRef(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn);
    Value& ArgObject;
};

struct TypeInfo;
enum FindPropAttr { FindGet, FindSet, FindCall };
void FindObjProperty(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr = FindGet);

class SlotInfo
{
public:
    enum ValTarget { valGet, valExecute };
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt = 0, ValTarget vtt = valGet) const;
};

class PropRef
{
public:
    PropRef() : pSI(0), SlotIndex(0) {}
    operator bool() const { return IsFound(); }
    bool IsFound() const
    {
        return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
    }
    enum { SlotInfoFlagMask = 0, ValueFlagMask = 1U, ObjectFlagMask = 2U };
    bool IsAsValue() const { return ((UPInt)pValue & ValueFlagMask) != 0; }
    bool IsAsObject() const { return ((UPInt)pValue & ObjectFlagMask) != 0; }
    Value* GetAsValue() const { return reinterpret_cast<Value*>((UPInt)pValue & ~ValueFlagMask); }
    Object* GetAsObject() const { return reinterpret_cast<Object*>((UPInt)pValue & ~ObjectFlagMask); }
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const
    {
        bool result = true;
        switch ((UPInt)pValue & 3U)
        {
        case 0:
            result = pSI->GetSlotValueUnsafe(vm, value, This, 0, vtt);
            break;
        case 1:
            value.AssignUnsafe(*GetAsValue());
            break;
        case 2:
            value.AssignUnsafe(GetAsObject());
            break;
        default:
            break;
        }
        return result;
    }
    union
    {
        const SlotInfo* pSI;
        Value* pValue;
        Object* pObject;
    };
    UPInt SlotIndex;
    Value This;
};

class InstanceTraits_Traits;
class Class
{
public:
    virtual ~Class();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
};

namespace InstanceTraits
{
    class Traits
    {
    public:
        virtual ~Traits();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual void vf4();
        virtual void vf5();
        virtual void vf6();
        virtual void vf7();
        virtual void vf8();
        virtual void vf9();
        virtual void InitOnDemand() const;
        Class& GetClass()
        {
            if (!pConstructor)
                InitOnDemand();
            return *pConstructor;
        }
        unsigned char pad8[0x80];
        Class* pConstructor;
    };
}

namespace ClassTraits
{
    class Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
        unsigned char pad[0xc8];
        InstanceTraits::Traits* ITraits;
    };
}

class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 0x3f1,
        eConvertUndefinedToObjectError = 0x3f2,
        eCannotCallMethodAsConstructor = 0x428,
        eUndefinedVarError = 0x429,
        ePropertyNotFoundError = 0x42d
    };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };

    virtual ~VM();
    bool IsException() const { return HandleException; }
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
    void FUN_1420d8400(const Error& e, const TypeInfo& ti);
    void ThrowTypeError(const Error& e);
    void ThrowReferenceError(const Error& e);
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
    void Execute(const Value& func, const Value& _this, unsigned argc, const Value* argv, bool discard_result = false)
    {
        Value result = Value::GetUndefined();
        ExecuteInternalUnsafe(func, _this, result, argc, argv, !discard_result);
    }
    void exec_constructprop(VMFile& file, const Abc::Multiname& mn, UInt32 arg_count);

    unsigned char pad8[0xa0];
    bool HandleException;
};

class VMAppDomain;

class VMFile
{
public:
    VM& GetVM() const { return VMRef; }
    VMAppDomain& GetAppDomain() const { return *AppDomain; }
    unsigned char pad[0x28];
    VM& VMRef;
    VMAppDomain* AppDomain;
};

inline ReadArgsMn::ReadArgsMn(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn)
    : ReadArgs(file.GetVM(), arg_count)
    , ArgMN(file, mn)
{
    Read(ArgMN);
}

inline ReadArgsMnObjectRef::ReadArgsMnObjectRef(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn)
    : ReadArgsMn(file, arg_count, mn)
    , ArgObject(Back())
{
    CheckObject(ArgObject);
}

inline void StackReader::CheckObject(const Value& v) const
{
    if (v.IsNullOrUndefined())
        GetVM().ThrowTypeError(VM::Error(
            v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
            GetVM()));
}

inline void VM::ThrowTypeError(const Error& e) { FUN_1420d8400(e, DAT_142ebdf70); }
inline void VM::ThrowReferenceError(const Error& e) { FUN_1420d8400(e, DAT_142ebdb48); }

} } }

namespace Scaleform { namespace GFx { namespace AS3 {

void VM::exec_constructprop(VMFile& file, const Abc::Multiname& mn, UInt32 arg_count)
{
    ReadArgsMnObjectRef args(file, arg_count, mn);

    if (IsException())
        return;

    if (args.ArgMN.IsQName())
    {
        const ClassTraits::Traits* ctr = Resolve2ClassTraits(args.ArgMN, file.GetAppDomain());

        if (ctr)
        {
            InstanceTraits::Traits& itr = ctr->GetInstanceTraits();

            itr.GetClass().Construct(args.ArgObject, arg_count, args.GetCallArgs());
            return;
        }
    }

    PropRef prop;

    FindObjProperty(prop, *this, args.ArgObject, args.ArgMN);

    if (prop)
    {
        Value value;

        if (!prop.GetSlotValueUnsafe(*this, value))
            return;

        if (value.IsNullOrUndefined())
            return ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));

        const Value::KindType kind = value.GetKind();
        if (kind == Value::kVTableInd || kind == Value::kVTableIndClosure)
            return ThrowTypeError(VM::Error(VM::eCannotCallMethodAsConstructor, *this));

        if (!Value::IsObject(kind))
            return ThrowReferenceError(VM::Error(VM::eUndefinedVarError, *this));

        value.GetObject()->Construct(args.ArgObject, arg_count, args.GetCallArgs());
    }
    else
    {
        return ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, *this));
    }
}

} } }
}   // namespace f4m_1420e12c0

// @f4 0x1420e1800
namespace f4m_1420e1800 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class name).  Free is vtable slot 12.
class MemoryHeap {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p);  // 60
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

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
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    ValueType Pop();

    ArrayData Data;
};

namespace GFx {
namespace AS3 {

    struct WeakProxy {
        int RefCount;
    };

    class Value {
    public:
        enum KindType { kThunkClosure = 9 };
        enum { kKindMask = 0x1f, kWeakRefBit = 9 };

        __forceinline ~Value() { Release(); }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kThunkClosure; }
        bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

        __forceinline void Release()
        {
            const unsigned int flags = Flags;
            if (IsRefCounted()) {
                if (IsWeakRef()) {
                    WeakProxy* pProxy = Bonus.pWeakProxy;
                    if (--pProxy->RefCount == 0)
                        DAT_146577eb0->Free(pProxy);
                    Flags = flags & ~(kKindMask | (1u << kWeakRefBit));
                    Bonus.pWeakProxy = nullptr;
                    p0 = nullptr;
                    p1 = nullptr;
                } else {
                    FUN_1420c6890();
                }
            }
        }

        void FUN_1420c6890();  // Value::ReleaseInternal

        // src: Scaleform SDK (shape): drop the proxy reference, then the value is undefined.
        void ReleaseWeakRef()
        {
            if (--Bonus.pWeakProxy->RefCount == 0)
                DAT_146577eb0->Free(Bonus.pWeakProxy);
            Flags &= ~(kKindMask | (1u << kWeakRefBit));
            Bonus.pWeakProxy = nullptr;
            p0 = nullptr;
            p1 = nullptr;
        }

        unsigned int Flags;  // 00
        union {
            WeakProxy* pWeakProxy;
        } Bonus;             // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Instances {
        namespace fl {
            class Namespace;
        }
    }


    // src: PC_PDB_2019 (class and member names)
    class VM;

    class VMFile {
    public:
        char pad00[0x28];
        VM* pVM;  // 28
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMFile* pFile;  // 28
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_constructsuper = 0x49 };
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

        VM& GetVM() const { return *pCallFrame->pFile->pVM; }

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_constructsuper(unsigned long arg_count);

            Value PopOpValue() { return reinterpret_cast<ArrayBase<ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> >&>(OpStack).Pop(); }

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

        // src: PC_PDB_2019 (struct names).  The arguments an instruction reads off the stack.
        struct ReadArgs {
            ReadArgs(VM& vm, State& s, unsigned long arg_count);
            ~ReadArgs();

            VM& rVM;          // 00
            State& rState;    // 08
            unsigned ArgNum;  // 10
            char pad14[0x140 - 0x14];
        };

        struct ReadArgsObject : public ReadArgs {
            ReadArgsObject(VM& vm, State& s, unsigned long arg_count) : ReadArgs(vm, s, arg_count), ArgObject(s.PopOpValue()) { ++ArgNum; }

            Value ArgObject;  // 140
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420e1800
void TR::State::exec_constructsuper(unsigned long arg_count)
{
    pTracer->PushNewOpCode(Abc::Code::op_constructsuper, arg_count);
    ReadArgsObject args(pTracer->GetVM(), *this, arg_count);
}
}   // namespace f4m_1420e1800

// @f4 0x1420e1900
#pragma push_macro("SF_INLINE")
namespace f4m_1420e1900 {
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
            class Value;

            // stand-in: only the parent link and the Super slot are reached here
            class Traits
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
                virtual void Super(const Traits& ot, Value& _this, unsigned argc, const Value* argv) const;

                const Traits* GetParent() const { return pParent; }

                char unk08[0x88];
                const Traits* pParent;
            };
            struct TypeInfo;
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PopBack();

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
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
                void exec_constructsuper(const Traits& ot, UInt32 arg_count);
                Traits& GetValueTraits(const Value& v) const;
                bool IsException() const { return HandleException; }
                void ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv);

            private:
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);
                void ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv);

            public:
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e);

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[5];
                ValueStack OpStack;
                void* unk48[8];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                bool HandleException;
            };

            class Object;
            class Value;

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
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                enum PopPickType { PopPick };
                SF_INLINE Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value) { --s.pCurrent; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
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
                        ++(Bonus.pWeakProxy)->RefCount;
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
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.VObj1 == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                void PickUnsafe(Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    other.Flags = 0;
                }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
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
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdf70;
void __cdecl FUN_142c01110();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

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

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            struct ReadArgsObjectValue : public ReadArgsObject
            {
                ReadArgsObjectValue(VM& vm, UInt32 arg_count) : ReadArgsObject(vm, arg_count), ArgValue(OpStack, Value::PopPick) {}

                Value ArgValue;
            };

            SF_INLINE void VM::ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, true);
            }

            // src: PC_PDB_2019 0x1420e1900
            void VM::exec_constructsuper(const Traits& ot, UInt32 arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                const Traits* parent = ot.GetParent();
                if (parent)
                    parent->Super(ot, args.ArgObject, arg_count, args.GetCallArgs());
            }

            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&DAT_146577d08) Value();
                    atexit(FUN_142c01110);
                }
                return DAT_146577d08;
            }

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
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };


            }
        }
    }
}
}   // namespace f4m_1420e1900
#pragma pop_macro("SF_INLINE")
