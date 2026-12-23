// src/f4staging/f4blk_1420b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b8bb0
namespace f4m_1420b8bb0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp, Tracer::MergeValues (line 5769)
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h (Value), Src/Kernel/SF_BitSet.h (FixedBitSetBase)
// src: PC_PDB_2019 0x1420b8bb0

namespace Scaleform { namespace GFx { namespace AS3 { struct TypeInfo; } } }
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebe2d0;

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UByte;
typedef unsigned long UInt32;
class MemoryHeap;

template <class Allocator>
class FixedBitSetBase
{
public:
    void Set(unsigned bitIndex)
    {
        UByte& b = pData[bitIndex >> 3]; b |= (1 << (bitIndex & 7));
    }

    void Set(unsigned bitIndex, bool s)
    {
        (s) ? Set(bitIndex) : Clear(bitIndex);
    }

    void Clear(unsigned bitIndex)
    {
        UByte& b = pData[bitIndex >> 3]; b &= ~(1 << (bitIndex & 7));
    }

    bool IsSet(unsigned bitIndex) const
    {
        return (pData[bitIndex >> 3] & (1 << (bitIndex & 7))) != 0;
    }
    bool operator[](unsigned bitIndex) const { return IsSet(bitIndex); }

protected:
    UByte*      pData;
    unsigned    BitsCount;
};

template<class T, int SID>
struct AllocatorDH {};

template<int SID>
class FixedBitSetDH : public FixedBitSetBase<AllocatorDH<UByte, SID> >
{
};

template<class T>
class ArrayDH
{
public:
    T*          Data;
    UPInt       Size;
    UPInt       Capacity;
    MemoryHeap* pHeap;

    UPInt GetSize() const { return Size; }
    T& operator [] (UPInt index) { return Data[index]; }
    const T& operator [] (UPInt index) const { return Data[index]; }
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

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
class Class;
class ThunkInfo;
class WeakProxy;
class CallFrame;
class VMAbcFile;
struct TypeInfo;
namespace Instances { class Function; class ThunkFunction; namespace fl { class Namespace; } }
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }
typedef int SInt32;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool Result;
};

class Traits
{
public:
    virtual ~Traits();
    const Traits* GetParent() const { return pParent; }
    bool IsClassTraits() const { return (Flags & IsClassMask) != 0; }
    bool IsTmpBit() const { return (Flags & TmpBitMask) != 0; }
    void SetTmpBit(bool flag = true) const
    {
        // Conditionally set or clear bits without branching.
        Flags = (Flags & ~TmpBitMask) | (-static_cast<SPInt>(flag) & TmpBitMask);
    }

private:
    enum {
        IsClassOffset = 5,
        TmpBitOffset = 7,
    };
    enum {
        IsClassMask = 1 << IsClassOffset,
        TmpBitMask = 1 << TmpBitOffset,
    };

    unsigned char pad8[0x68];
    mutable SPInt Flags;
    unsigned char pad78[0x18];
    const Traits* pParent;
};

namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}

namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
    private:
        unsigned char padc8[0x30];
        InstanceTraits::Traits* ITraits;
    };
}

class Object
{
public:
    virtual ~Object();
    Traits& GetTraits() const { return *pTraits; }
    void* pRCC;
    void* pPrev;
    void* pNext;
    unsigned RefCount;
    Traits* pTraits;
};

namespace InstanceTraits { class Thunk; class ThunkFunction; class MethodInd; class VTableInd; }

namespace ClassTraits
{
    class Function : public ClassTraits::Traits
    {
    public:
        InstanceTraits::Traits& GetThunkTraits() const
        {
            return *ThunkTraits;
        }
        InstanceTraits::Traits& GetVTableTraits() const
        {
            return *VTableTraits;
        }
        InstanceTraits::Traits* ThunkTraits;
        InstanceTraits::Traits* ThunkFunctionTraits;
        InstanceTraits::Traits* MethodIndTraits;
        InstanceTraits::Traits* VTableTraits;
    };
}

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

    Value() : Flags(kUndefined) {}

    void Assign(const Value& other);
    Value& operator =(const Value& other) { Assign(other); return *this; }

    enum { kindMask = 0x1F, withMask = 0x100, weakRefMask = 0x200 };

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool GetWith() const { return (Flags & withMask) != 0; }

    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }

    ASStringNode* GetStringNode() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}

        WeakProxy* pWeakProxy;
    };

    // Size: one word.
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };

    // Size: one word.
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    // Size: two words.
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    // Size: two words.
    union VU
    {
    public:
        VU() {}

    public:
        double  VNumber;
        VStruct VS;
    };

    unsigned int Flags;
    Extra   Bonus;
    VU      value;
};

typedef ArrayDH<Value> ValueArrayDH;

namespace TR
{
    enum MergeSet { msOpStack, msScopeStack, msRegisterFile };

    class State
    {
    public:
        ValueArrayDH& GetValueArray(MergeSet ms);
        const ValueArrayDH& GetValueArray(MergeSet ms) const;

        void* pTracer;
        UPInt BCP;
        UPInt OpcodeCP;
        ValueArrayDH Registers;
        ValueArrayDH OpStack;
        ValueArrayDH ScopeStack;
        FixedBitSetDH<341> RegistersAlive;
    };

    inline ValueArrayDH& State::GetValueArray(MergeSet ms)
    {
        ValueArrayDH* result = 0;;

        switch (ms)
        {
        case msOpStack:
            result = &OpStack;
            break;
        case msScopeStack:
            result = &ScopeStack;
            break;
        case msRegisterFile:
            result = &Registers;
            break;
        }

        return *result;
    }

    inline const ValueArrayDH& State::GetValueArray(MergeSet ms) const
    {
        const ValueArrayDH* result = 0;;

        switch (ms)
        {
        case msOpStack:
            result = &OpStack;
            break;
        case msScopeStack:
            result = &ScopeStack;
            break;
        case msRegisterFile:
            result = &Registers;
            break;
        }

        return *result;
    }
}

class VM
{
public:
    enum ErrorID
    {
        eCannotMergeTypesError = 0x42c
    };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };

    virtual ~VM();
    Traits& GetValueTraits(const Value& v) const
    {
        switch (v.GetKind())
        {
        case Value::kUndefined:
            break;
        case Value::kBoolean:
            return GetClassTraitsBoolean().GetInstanceTraits();
        case Value::kInt:
            return GetClassTraitsSInt().GetInstanceTraits();
        case Value::kUInt:
            return GetClassTraitsUInt().GetInstanceTraits();
        case Value::kNumber:
            return GetClassTraitsNumber().GetInstanceTraits();
        case Value::kString:
            if (v.GetStringNode())
                return GetClassTraitsString().GetInstanceTraits();
            else
                return GetClassTraitsObject().GetInstanceTraits();
        case Value::kNamespace:
            return GetClassTraitsNamespace().GetInstanceTraits();
        case Value::kFunction:
        case Value::kObject:
        case Value::kClass:
        // ThunkFunction is a real Object. It just wraps a Thunk.
        case Value::kThunkFunction:
            if (v.IsNull())
                return GetClassTraitsObject().GetInstanceTraits();
            else
                return v.GetObject()->GetTraits();
        case Value::kThunk:
        case Value::kThunkClosure:
            return GetClassTraitsFunction().GetThunkTraits();
        case Value::kVTableInd:
        case Value::kVTableIndClosure:
            return GetClassTraitsFunction().GetVTableTraits();
        case Value::kInstanceTraits:
            return v.GetInstanceTraits();
        case Value::kClassTraits:
            return v.GetClassTraits();
        case Value::kMethodInd:
            break;
        }

        return GetITraitsVoid();
    }
    void FUN_1420d8400(const Error& e, const TypeInfo& ti);
    void ThrowVerifyError(const Error& e);

    ClassTraits::Traits& GetClassTraitsClassClass() const { return *TraitsClassClass; }
    ClassTraits::Traits& GetClassTraitsObject() const { return *TraitsObject; }
    const ClassTraits::Traits& GetClassTraitsNumber() const { return *TraitsNumber; }
    InstanceTraits::Traits& GetITraitsNumber() const { return GetClassTraitsNumber().GetInstanceTraits(); }
    const ClassTraits::Traits& GetClassTraitsString() const { return *TraitsString; }
    const ClassTraits::Traits& GetClassTraitsBoolean() const { return *TraitsBoolean; }
    const ClassTraits::Traits& GetClassTraitsNamespace() const { return *TraitsNamespace; }
    const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction; }
    const ClassTraits::Traits& GetClassTraitsSInt() const { return *TraitsInt; }
    InstanceTraits::Traits& GetITraitsSInt() const { return GetClassTraitsSInt().GetInstanceTraits(); }
    const ClassTraits::Traits& GetClassTraitsUInt() const { return *TraitsUint; }
    InstanceTraits::Traits& GetITraitsUInt() const { return GetClassTraitsUInt().GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsString() const { return GetClassTraitsString().GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNull() const { return *TraitsNull; }
    InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid; }

    unsigned char pad8[0x1c8];
    ClassTraits::Traits* TraitsClassClass;
    ClassTraits::Traits* TraitsObject;
    ClassTraits::Traits* TraitsNamespace;
    ClassTraits::Function* TraitsFunction;
    ClassTraits::Traits* TraitsBoolean;
    ClassTraits::Traits* TraitsNumber;
    ClassTraits::Traits* TraitsInt;
    ClassTraits::Traits* TraitsUint;
    ClassTraits::Traits* TraitsString;
    ClassTraits::Traits* TraitsArray;
    ClassTraits::Traits* TraitsQName;
    ClassTraits::Traits* TraitsCatch;
    ClassTraits::Traits* TraitsVector;
    ClassTraits::Traits* TraitsVector_int;
    ClassTraits::Traits* TraitsVector_uint;
    ClassTraits::Traits* TraitsVector_Number;
    ClassTraits::Traits* TraitsVector_String;
    ClassTraits::Traits* TraitsApplicationDomain;
    ClassTraits::Traits* TraitsDomain;
    InstanceTraits::Traits* TraitsNull;
    InstanceTraits::Traits* TraitsVoid;
};

inline void VM::ThrowVerifyError(const Error& e) { FUN_1420d8400(e, DAT_142ebe2d0); }

class VMFile
{
public:
    VM& GetVM() const { return *VMRef; }
    unsigned char pad[0x28];
    VM* VMRef;
};

class CallFrame
{
public:
    VMFile& GetFile() const { return *pFile; }
    unsigned char pad[0x28];
    VMFile* pFile;
};

class FlashUI
{
public:
    virtual ~FlashUI();
    unsigned char pad8[8];
};

class Tracer : public FlashUI
{
public:
    VMFile& GetFile() const
    {
        return CF.GetFile();
    }

    VM& GetVM() const
    {
        return GetFile().GetVM();
    }

    const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

    InstanceTraits::Traits& GetObjectType() const
    {
        return GetVM().GetClassTraitsObject().GetInstanceTraits();
    }
    InstanceTraits::Traits& GetClassType() const
    {
        return GetVM().GetClassTraitsClassClass().GetInstanceTraits();
    }
    InstanceTraits::Traits& GetNumberType() const
    {
        return GetVM().GetITraitsNumber();
    }
    InstanceTraits::Traits& GetStringType() const
    {
        return GetVM().GetITraitsString();
    }
    InstanceTraits::Traits& GetNullType() const
    {
        return GetVM().GetITraitsNull();
    }
    InstanceTraits::Traits& GetVoidType() const
    {
        return GetVM().GetITraitsVoid();
    }

    bool IsAnyType(const Traits* tr) const
    {
        return  tr == &GetObjectType() || tr == &GetClassType();
    }
    InstanceTraits::Traits& GetSIntType() const
    {
        return GetVM().GetITraitsSInt();
    }
    InstanceTraits::Traits& GetUIntType() const
    {
        return GetVM().GetITraitsUInt();
    }
    bool IsNumericType(const Traits* tr) const
    {
        return  tr == &GetSIntType() ||
                tr == &GetUIntType() ||
                tr == &GetNumberType();
    }

    bool IsStringType(const Traits* tr) const
    {
        return tr == &GetStringType();
    }
    bool IsNullType(const Traits* tr) const
    {
        return tr == &GetNullType();
    }

    bool Done;
    void* Heap;
    const CallFrame& CF;

private:
    CheckResult MergeValues(UPInt ind, TR::State& to, const TR::State& from, TR::MergeSet ms);
    void ThrowMergeTypeError(const Traits& to_tr, const Traits& from_tr) const;

    void JoinSNodesNoAssignment(UPInt rnum, Value& to, const Value& from, TR::MergeSet ms);
    void JoinSNodesAssign(Value& to, const Value& from) const;
    void JoinSNodesUpdateType(Value& to, const Value& from, InstanceTraits::Traits& result_type) const;
    void JoinSNodesUpdateType(Value& to, const Value& from, ClassTraits::Traits& result_type) const;
};

inline const Traits* Tracer::GetValueTraits(const Value& v, const bool super_tr) const
{
    const Traits* result = 0;

    if (super_tr)
        result = 0;

    if (result == 0)
    {
        switch (v.GetKind())
        {
        case Value::kUndefined:
            result = &GetVoidType();
            break;
        case Value::kInstanceTraits:
            result = &v.GetInstanceTraits();
            break;
        case Value::kClassTraits:
            result = &v.GetClassTraits();
            break;
        default:
            result = &GetVM().GetValueTraits(v);
        }

        // A hack.
        if (result && result == &GetVM().GetClassTraitsClassClass())
            result = &GetVM().GetClassTraitsObject();
    }

    if (super_tr && result)
        result = result->GetParent();

    return result;
}

inline void Tracer::ThrowMergeTypeError(const Traits& to_tr, const Traits& from_tr) const
{
    VM& vm = GetVM();
    vm.ThrowVerifyError(VM::Error(VM::eCannotMergeTypesError, vm));
}

inline void Tracer::JoinSNodesAssign(Value& to, const Value& from) const
{
    to = from;
}

inline void Tracer::JoinSNodesNoAssignment(UPInt rnum, Value& to, const Value& from, TR::MergeSet ms)
{
}

CheckResult Tracer::MergeValues(UPInt ind, TR::State& to, const TR::State& from, TR::MergeSet ms)
{
    ValueArrayDH& to_va = to.GetValueArray(ms);
    const ValueArrayDH& from_va = from.GetValueArray(ms);

    Value& to_v = to_va[ind];
    const Value& from_v = from_va[ind];

    const Traits* to_tr = GetValueTraits(to_v);
    const Traits* from_tr = GetValueTraits(from_v);

    bool result = false;

    if (ms == TR::msScopeStack)
    {
        if (to_v.GetWith() != from_v.GetWith())
            goto error;
    }

    if (ms == TR::msRegisterFile)
    {
        const unsigned i = static_cast<unsigned>(ind);
        if (!from.RegistersAlive.IsSet(i))
            // "from" register is not set.
            // It doesn't contain any meaningful value.
            goto success;

        if (!to.RegistersAlive.IsSet(i))
        {
            // We do not need to merge types if "to" is not alive.
            to_v = from_v;
            goto success;
        }
    }

    // Same types.
    if (to_tr == from_tr)
    {
        JoinSNodesNoAssignment(ind, to_v, from_v, ms);
        goto success;
    }

    // Undefined.
    if (to_v.IsUndefined())
    {
        to_v = from_v;
        goto success;
    }

    // Any type
    if (IsAnyType(to_tr))
    {
        JoinSNodesNoAssignment(ind, to_v, from_v, ms);
        goto success;
    }

    if (IsAnyType(from_tr))
    {
        // Make "to" of "any" type.
        JoinSNodesUpdateType(to_v, from_v, GetObjectType());
        goto success;
    }

    // Numeric types.
    if (IsNumericType(to_tr) && IsNumericType(from_tr))
    {
        // Promote type to Number because types are not equal and SInt is
        // not the same as UInt.
        JoinSNodesUpdateType(to_v, from_v, GetNumberType());
        goto success;
    }

    // Null.
    if (to_v.IsNull() || IsNullType(to_tr))
    {
        if (from_v.IsNull() || IsNullType(from_tr))
        {
            JoinSNodesNoAssignment(ind, to_v, from_v, ms);
            goto success;
        }
        else if (IsStringType(from_tr) || !IsNumericType(from_tr))
        {
            // We can store Null in Strings and non-numeric types.
            JoinSNodesAssign(to_v, from_v);
            goto success;
        }
        else
            goto error;
    }

    if (from_v.IsNull() || IsNullType(from_tr))
    {
        if (IsStringType(to_tr) || !IsNumericType(to_tr))
        {
            // We can store Null in Strings and non-numeric types.
            // "to" already has a right type.
            JoinSNodesNoAssignment(ind, to_v, from_v, ms);
            goto success;
        }
        else
            goto error;
    }

    // Try to find a common base.
    {
        // Set tmp bit.
        const Traits* tr = to_tr;
        while (tr)
        {
            tr->SetTmpBit();
            tr = tr->GetParent();
        }

        // Check tmp bit.
        tr = from_tr;
        while (tr)
        {
            if (tr->IsTmpBit())
            {
                // We found a common base.
                break;
            }

            tr = tr->GetParent();
        }

        if (tr)
        {
            result = true;

            // "tr" can be either ClassTraits or InstanceTraits.
            Traits* tr1 = const_cast<Traits*>(tr);
            if (tr->IsClassTraits())
                JoinSNodesUpdateType(to_v, from_v, *static_cast<ClassTraits::Traits*>(tr1));
            else
                JoinSNodesUpdateType(to_v, from_v, *static_cast<InstanceTraits::Traits*>(tr1));
        }

        // Clear tmp bit. It should always be false.
        {
            tr = to_tr;
            while (tr)
            {
                tr->SetTmpBit(false);
                tr = tr->GetParent();
            }
        }
    }

    // For debugging.
    if (result)
        goto success;
    else
        goto error;

    success:
        if (ms == TR::msRegisterFile)
        {
            // Mark register as alive if at least one of them is alive.
            const unsigned i = static_cast<unsigned>(ind);
            const bool isAlive = from.RegistersAlive.IsSet(i) || to.RegistersAlive.IsSet(i);
            to.RegistersAlive.Set(i, isAlive);
        }
        return true;

    error:
        ThrowMergeTypeError(*to_tr, *from_tr);
        return false;
}

} } }
}   // namespace f4m_1420b8bb0
