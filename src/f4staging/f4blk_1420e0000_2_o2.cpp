// src/f4staging/f4blk_1420e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>
#include <stdlib.h>

// @f4 0x1420e2210
namespace f4m_1420e2210 {
struct Self
{
    uint8_t m_auGap00[0x40];
    void*   m_pField40;
};

extern "C" bool* FUN_142088350(void* ctx, bool* ok, uint32_t* value);
extern "C" void  FUN_1420d3a80(void* ctx, uint32_t value);

void FUN_1420e2210(Self* self)
{
    void* p = self->m_pField40;
    bool ok;
    uint32_t value;
    if (*FUN_142088350(p, &ok, &value))
        FUN_1420d3a80(p, value);
}
}   // namespace f4m_1420e2210

// @f4 0x1420e2330
namespace f4m_1420e2330 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double __cdecl POSITIVE_ZERO();
    double __cdecl POSITIVE_INFINITY();
}

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4
    };

    unsigned int Flags; // +0x00
    unsigned int pad04;
    void* pWeak;        // +0x08
    union {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        double VNumber;
    };                  // +0x10
    void* V2;           // +0x18

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    void SetNumber(double v);

    CheckResult Convert2Number(double& result) const {
        KindType k = GetKind();
        switch (k) {
        case kUndefined:
            result = NumberUtil::POSITIVE_INFINITY();
            break;
        case kBoolean:
            result = VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
            break;
        case kInt:
            result = static_cast<double>(VInt);
            break;
        case kUInt:
            result = static_cast<double>(VUInt);
            break;
        case kNumber:
            result = VNumber;
            break;
        default:
            return Convert2NumberInternal(result, k);
        }
        return true;
    }

private:
    CheckResult Convert2NumberInternal(double& result, KindType kind) const;
};

struct VM_1420e2330 {
    char pad00[0x68];
    Value* Registers; // +0x68

    void exec_declocal_1420e2330(unsigned int reg);
};

void VM_1420e2330::exec_declocal_1420e2330(unsigned int reg) {
    Value& v = Registers[reg];
    double num;
    if (v.Convert2Number(num)) {
        v.SetNumber(num - 1.0);
    }
}

}
}
}
}   // namespace f4m_1420e2330

// @f4 0x1420e23e0
namespace f4m_1420e23e0 {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void FUN_1420c4800(Object*, unsigned int, unsigned __int64, unsigned int, unsigned int);

void FUN_1420e23e0(Object* apThis, unsigned int auiArg1)
{
	Type3_28* v0 = apThis->p0->p20->p28;
	FUN_1420c4800(apThis, 0xc3, apThis->p0->p20->p28->p28->p200->uc8, 0xb, (unsigned int)auiArg1);
}
}   // namespace f4m_1420e23e0

// @f4 0x1420e2420
namespace f4m_1420e2420 {
struct FindResult {
    bool found;
};

struct Bucket {
    FindResult FUN_142087060(uint32_t* index);
    void FUN_1420d21f0(uint32_t index);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint64_t unk18;
};

struct BucketTable {
    void FUN_1420e2420(uint32_t bucket);

    uint8_t unk00[0x68];
    Bucket* buckets;
};

// Removes the bucket's current entry.
void BucketTable::FUN_1420e2420(uint32_t bucket) {
    Bucket* entry = &buckets[bucket];
    uint32_t index;
    if (entry->FUN_142087060(&index).found) {
        entry->FUN_1420d21f0(index);
        --entry->count;
    }
}
}   // namespace f4m_1420e2420

// @f4 0x1420e24a0
namespace f4m_1420e24a0 {
// Scaleform::GFx::AS3::Value structure (offsets from disassembly) // src: reasoned
struct Value {
    char        pad[0x10];
    double      VNumber;
};

// Scaleform::GFx::AS3::CheckResult // src: reasoned
struct CheckResult {
    uint8_t success;
};

// Scaleform::GFx::AS3::VM::OpStack // src: reasoned
struct OpStack {
    Value* pCurrent;
};

// Scaleform::GFx::AS3::VM (offset 0x40 = OpStack) // src: reasoned
struct VM {
    char    pad[0x40];
    OpStack OpStack;
};

// Callees
void __fastcall FUN_142087300(Value* pValue, CheckResult* pResult, double* outNumber); // Convert2NumberInline // src: PDB 1.10.155
void __fastcall FUN_1420d0e90(Value* pValue, double number); // SetNumber // src: PDB 1.10.155

// Globals
extern const double DAT_142c5ac18;

// Scaleform::GFx::AS3::VM::exec_decrement // src: PDB 1.10.155
void __fastcall FUN_1420e24a0(VM* pVM) {
    Value* pCurrent = pVM->OpStack.pCurrent;
    CheckResult checkResult;
    double result;

    FUN_142087300(pCurrent, &checkResult, &result);
    if (checkResult.success) {
        FUN_1420d0e90(pCurrent, result);
        pCurrent->VNumber = pCurrent->VNumber - DAT_142c5ac18;
    }
}
}   // namespace f4m_1420e24a0

// @f4 0x1420e24f0
namespace f4m_1420e24f0 {
struct RuntimeType;

struct PrimitiveTypes {
    unsigned char otherTypes[0xc8];
    RuntimeType* expectedType;
};

struct TypeDomain {
    unsigned char domainState[0x200];
    PrimitiveTypes* primitives;
};

struct ExecutionEnvironment {
    unsigned char environmentState[0x28];
    TypeDomain* domain;
};

struct RuntimeContext {
    unsigned char contextState[0x28];
    ExecutionEnvironment* environment;
};

struct InterpreterState {
    unsigned char interpreterState[0x20];
    RuntimeContext* context;
};

struct Interpreter {
    InterpreterState* state;
};

extern "C" void FUN_1420c48f0(Interpreter*, uint32_t, RuntimeType*, uint32_t);

void FUN_1420e24f0(Interpreter* interpreter)
{
    RuntimeType* type = interpreter->state->context->environment->domain->primitives->expectedType;
    FUN_1420c48f0(interpreter, 0xc1, type, 0x99);
}
}   // namespace f4m_1420e24f0

// @f4 0x1420e2520
namespace f4m_1420e2520 {
// Fills the two out-parameters and returns a status flag.  src: traced callee
extern "C" void* FUN_142087060(void* pObject, void* pValue, void* pFlags);

// Releases the object's held resource.  src: traced callee
extern "C" void FUN_1420d21f0(void* pObject, uint32_t uFlags);

// The held object.  src: reasoned name
struct HeldObject {
    uint8_t m_pad00[0x10];
    uint32_t m_uField10;   // +0x10
};

// The owner.  src: reasoned name
struct Owner {
    uint8_t m_pad00[0x40];
    HeldObject* m_pField40;   // +0x40
};

// Releases the held resource when the status flag is set.  src: reasoned name
void FUN_1420e2520(Owner* self)
{
    HeldObject* pObject = self->m_pField40;

    uint32_t uValue;
    uint64_t uFlags;

    bool* pStatus = (bool*)FUN_142087060(pObject, &uValue, &uFlags);

    if (*pStatus) {
        FUN_1420d21f0(pObject, (uint32_t)uFlags);
        --pObject->m_uField10;
    }
}
}   // namespace f4m_1420e2520

// @f4 0x1420e28b0
namespace f4m_1420e28b0 {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_1f8;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x1f8];
	Type5_1f8* p1f8;
};

struct Type5_1f8
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void FUN_1420c49d0(Object*, unsigned int, unsigned __int64, unsigned int);

void FUN_1420e28b0(Object* apThis)
{
	FUN_1420c49d0(apThis, 0xa3, apThis->p0->p20->p28->p28->p1f8->uc8, 0x7f);
}
}   // namespace f4m_1420e28b0

// @f4 0x1420e28e0
namespace f4m_1420e28e0 {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" double DAT_146577cd0;

namespace Scaleform {

struct MemoryHeap
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    DAT_146577eb0->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.References.First = 0;
                value.References.Second = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2NumberInline(double& result) const;
    __declspec(noalias) void SetNumber(double number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        double VNumber;
        struct { void* First; void* Second; } References;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_divide();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

class NumberConversion
{
public:
    NumberConversion(const Value& value, double& number)
        : Result(value.Convert2NumberInline(number))
    {
    }

    bool Succeeded() const { return Result; }

private:
    CheckResult Result;
};

inline ConversionStatus ConvertOperand(Value& operand, ConversionStatus passed)
{
    double converted;
    if (IsConversionSuccessful(passed) && NumberConversion(operand, converted).Succeeded())
    {
        operand.SetNumber(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

struct OperandView
{
    double& Reference;
    const bool Passed;
    OperandView(double& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    double& Get() const { return Reference; }
};

inline OperandView SelectOperand(double& normal, double& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420e28e0
void VM::exec_divide()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertOperand(right, ConversionSucceeded);
    const double divisor =
        SelectOperand(right.value.VNumber, DAT_146577cd0, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertOperand(left, passed);
    double* operand = &DAT_146577cd0;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VNumber;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand /= divisor;
}

} } }
}   // namespace f4m_1420e28e0

// @f4 0x1420e2a30
#pragma push_macro("SF_INLINE")
namespace f4m_1420e2a30 {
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

            class Traits
            {
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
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
                InstanceTraits::Traits& GetITraitsNull() const;
                InstanceTraits::Traits& GetITraitsVoid() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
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

            // stand-in: the traits of the primitive types
            struct VMTraitsTable
            {
                char unk00[0x1f0];
                ClassTraits::Traits* TraitsBoolean;
                ClassTraits::Traits* TraitsNumber;
                ClassTraits::Traits* TraitsSInt;
                ClassTraits::Traits* TraitsUInt;
                char unk210[0x58];
                InstanceTraits::Traits* TraitsNull;
                InstanceTraits::Traits* TraitsVoid;
            };

            inline InstanceTraits::Traits& VM::GetITraitsBoolean() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsBoolean->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsSInt() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsSInt->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsUInt() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsUInt->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsNull() const { return *reinterpret_cast<const VMTraitsTable*>(this)->TraitsNull; }
            inline InstanceTraits::Traits& VM::GetITraitsVoid() const { return *reinterpret_cast<const VMTraitsTable*>(this)->TraitsVoid; }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_dup = 0x2a,
                        op_dup_nrc = 0x69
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
                bool IsNotRefCountedType(const Traits* tr) const
                {
                    const VM& vm = GetVM();
                    return tr == &vm.GetITraitsBoolean() || tr == &vm.GetITraitsVoid() || tr == &vm.GetITraitsNull() || tr == &vm.GetITraitsSInt() || tr == &vm.GetITraitsUInt() || tr == &vm.GetITraitsNumber();
                }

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
                    void exec_dup();

                private:
                    const Traits* GetValueTraits(const Value& v) const;

                public:

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420e2a30
                void State::exec_dup()
                {
                    Tracer& tr = GetTracer();
                    if (tr.IsNotRefCountedType(GetValueTraits(OpStack.Back())))
                        tr.PushNewOpCode(Abc::Code::op_dup_nrc);
                    else
                        tr.PushNewOpCode(Abc::Code::op_dup);
                    PushOp(Value::GetUndefined());
                    OpStack.Back().AssignUnsafe(OpStack[OpStack.GetSize() - 2]);
                }
            }
        }
    }
}
}   // namespace f4m_1420e2a30
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e2d60
namespace f4m_1420e2d60 {
struct Obj_1420e2d60
{
    char pad00[0x20];
    uint32_t refs;              // 0x20
};

void FUN_1420c6790(Obj_1420e2d60* object) throw();

struct SmartPtr_1420e2d60
{
    uintptr_t value;

    explicit SmartPtr_1420e2d60(Obj_1420e2d60* object) throw() : value((uintptr_t)object)
    {
        AddRef();
    }
    ~SmartPtr_1420e2d60() throw() { Release(); }

    void AddRef() throw()
    {
        Obj_1420e2d60* object = (Obj_1420e2d60*)value;
        if (object)
        {
            object->refs++;
            object->refs &= 0x8fbfffff;
        }
    }
    void Release() throw()
    {
        if (value)
        {
            if (value & 1)
            {
                value = value - 1;
            }
            else
            {
                Obj_1420e2d60* object = (Obj_1420e2d60*)value;
                uint32_t bits = object->refs;
                if (bits & 0x3fffff)
                {
                    object->refs = bits - 1;
                    FUN_1420c6790(object);
                }
            }
        }
    }
    SmartPtr_1420e2d60& operator=(const SmartPtr_1420e2d60& other) throw()
    {
        if (&other != this)
        {
            if (other.value)
                ((Obj_1420e2d60*)other.value)->refs = (((Obj_1420e2d60*)other.value)->refs + 1) & 0x8fbfffff;
            Release();
            value = other.value;
        }
        return *this;
    }
};

struct Source_1420e2d60
{
    char pad00[0x28];
    void* table;                // 0x28
};

struct Owner_1420e2d60
{
    char pad00[0x280];
    SmartPtr_1420e2d60 current; // 0x280
};

Obj_1420e2d60* FUN_1420a78f0(void* table, uint32_t index) throw();

void FUN_1420e2d60(Owner_1420e2d60* owner, Source_1420e2d60* source, uint32_t index)
{
    SmartPtr_1420e2d60 object(FUN_1420a78f0(source->table, index));
    owner->current = object;
}
}   // namespace f4m_1420e2d60
