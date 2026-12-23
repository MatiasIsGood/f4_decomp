// src/f4staging/f4blk_1413b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1413bd9a0
namespace f4m_1413bd9a0 {
namespace BSScript {

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
};
}

class TypeInfo {
public:
    enum RawType { kNone = 0, kBool = 5 };
    TypeInfo(RawType aeType) : uiRaw(0) { eType = aeType; }
    RawType GetRawType() const;
    union {
        uint64_t uiRaw;
        RawType eType;
    };
};

class Variable {
public:
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& arOther) {
        uint64_t uiNewValue = arOther.uiValue;
        TypeInfo kNewType = arOther.VarType;
        arOther.VarType = VarType;
        VarType = kNewType;
        arOther.uiValue = uiValue;
        uiValue = uiNewValue;
        return *this;
    }
    void SetBool(bool abValue) {
        if (VarType.GetRawType() == TypeInfo::kBool)
            uiValue = abValue != false;
    }
    TypeInfo VarType;    // 00
    uint64_t uiValue;    // 08
private:
    void Cleanup();
};

}

typedef bool (*NativeBoolFunction)(BSScript::IVirtualMachine*, uint32_t, void*, const BSFixedString&);

// Calls a static Papyrus native taking one string and packs its bool result into the return variable.
bool FUN_1413bd9a0(BSScript::Variable&, NativeBoolFunction apFunction, const BSFixedString& p1, BSScript::Internal::VirtualMachine* apVM, uint32_t auiStackID, BSScript::Variable& arRetValue) {
    bool bResult = apFunction(apVM, auiStackID, 0, p1);
    BSScript::Variable kResult((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
    kResult.SetBool(bResult);
    arRetValue = static_cast<BSScript::Variable&&>(kResult);
    return true;
}
}   // namespace f4m_1413bd9a0
