// src/f4staging/f4blk_142080000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420872e0
namespace f4m_1420872e0 {
void FUN_142087300(void*, void*);

void* FUN_1420872e0(void* apArg1, void* apArg2)
{
    FUN_142087300(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1420872e0

// @f4 0x142087300
namespace f4m_142087300 {
namespace Scaleform { namespace GFx {
namespace NumberUtil {
double POSITIVE_INFINITY();
double POSITIVE_ZERO();
}

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2NumberInline(double& result) const;

private:
    // Enumerator names are inferred from the conversions.
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber };
    CheckResult Convert2NumberInternal(double& result, KindType kind) const;
    unsigned long Flags;
    union Extra {
        void* uiUnknown08; // meaning unknown
    } Bonus;
    union VU {
        // Member names are inferred from the stored types.
        bool VBool;
        int VInt;
        unsigned int VUInt;
        double VNumber;
    } value;
};

// src: PC_PDB_2019 0x142087300
CheckResult Value::Convert2NumberInline(double& result) const
{
    KindType kind = static_cast<KindType>(Flags & 0x1f);
    switch (kind) {
    case kUndefined:
        result = NumberUtil::POSITIVE_INFINITY();
        break;
    case kBoolean:
        result = value.VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
        break;
    case kInt:
        result = value.VInt;
        break;
    case kUInt:
        result = value.VUInt;
        break;
    case kNumber:
        result = value.VNumber;
        break;
    default:
        return Convert2NumberInternal(result, kind);
    }
    return true;
}

} } }
}   // namespace f4m_142087300

// @f4 0x1420876e0
namespace f4m_1420876e0 {
namespace Scaleform
{
namespace GFx
{

struct ASStringNode;

class ASString
{
public:
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long hash);
};

namespace AS3
{

class CheckResult
{
public:
    CheckResult(bool v) : Result(v) {}
    operator bool() const { return Result; }

    bool Result;
};

namespace Instances
{
namespace fl
{
class Namespace
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ASString Uri;
};
}
}

class Object;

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

    enum Hint
    {
        hintNone = 0,
        hintNumber = 1,
        hintString = 2
    };

    struct VU
    {
        VU() {}
        explicit VU(double v) : VNumber(v) {}

        union
        {
            double VNumber;
            Object* VObj;
            Instances::fl::Namespace* VNs;
        };
        double VPad;
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1fu); }
    void SetKind(KindType k) { Flags = (Flags & ~0x1fu) | static_cast<uint32_t>(k); }

    void Assign(const Value& other);
    void Assign(const ASString& s);
    void AssignUnsafe(ASStringNode* n);
    void SetNumber(double v);

    CheckResult Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const;

    uint32_t Flags;
    uint32_t unk04;
    uint64_t unk08;
    VU value;
};

class Object
{
public:
    CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);
};

}
}
}

// src: PC_PDB_2019 0x1420876e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Value::Convert2PrimitiveValueUnsafe(
    ASStringManager& sm, Value& result, Hint hint) const
{
    KindType k = GetKind();
    if (k <= kNumber || k == kString) {
        result.Assign(*this);
        return true;
    }

    switch (k) {
    case kThunk:
    case kVTableInd:
    case kThunkClosure:
    case kVTableIndClosure:
        result.SetNumber(0.0);
        break;
    case kNamespace:
        result.Assign(value.VNs->Uri);
        break;
    default:
        if (value.VObj) {
            if (!value.VObj->GetDefaultValueUnsafe(result, hint))
                return false;
        } else {
            switch (hint) {
            case hintNone:
            case hintNumber:
                result.SetKind(kNumber);
                result.value = VU(0.0);
                break;
            case hintString:
                result.AssignUnsafe(sm.CreateConstStringNode("null", 4, 0));
                break;
            }
        }
        break;
    }

    return true;
}
}   // namespace f4m_1420876e0

// @f4 0x142087840
namespace f4m_142087840 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class Value;

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    bool IsOK() const { return Result; }
};

class Object;

struct ValueUnion {
    union {
        double NValue;
        Object* pObject;
        ASString* pString;
    };
    double extra;
    ValueUnion() {}
    ValueUnion(double n) { NValue = n; }
};

class Value {
public:
    enum Hint { hintNone, hintNumber, hintString };
    uint32_t Flags;
    uint64_t Bonus;
    ValueUnion value;

    void Assign(const Value& other);
    void Assign(const ASString& other);
    void SetNumber(double v);
    CheckResult Convert2PrimitiveValueUnsafeHintNumber(Value& result) const;
};

class Object {
public:
    CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);
};

// src: PC_PDB_2019 0x142087840
CheckResult Value::Convert2PrimitiveValueUnsafeHintNumber(Value& result) const
{
    int kind = Flags & 0x1f;
    if (kind <= 4 || kind == 10) {
        result.Assign(*this);
        return true;
    }
    if (kind == 5 || kind == 7 || (kind != 11 && (unsigned)(kind - 16) <= 1)) {
        result.SetNumber(0.0);
        return true;
    }
    if (kind == 11) {
        result.Assign(*reinterpret_cast<const ASString*>(reinterpret_cast<const char*>(value.pObject) + 0x38));
        return true;
    }
    if (value.pObject) {
        if (!value.pObject->GetDefaultValueUnsafe(result, hintNumber).IsOK())
            return false;
    } else {
        result.Flags = (result.Flags & ~0x1bu) | 4;
        result.value = ValueUnion(0.0);
    }
    return true;
}

}}}
}   // namespace f4m_142087840
