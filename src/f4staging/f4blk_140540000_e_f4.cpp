// src/f4staging/f4blk_140540000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14054e5b0
namespace f4m_14054e5b0 {
namespace BSScript {

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

// The type of a script value.  src: PC_PDB_2019
class TypeInfo {
public:
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    TypeInfo(RawType aType) : data(0) { rawType = aType; }
    TypeInfo(const TypeInfo& arType) : data(arType.data) {}

    RawType GetRawType() const;

    union {
        RawType rawType;
        uint64_t data;
    };
};

// A value held by a script.  src: PC_PDB_2019
class Variable {
public:
    Variable(const TypeInfo& aType) : VarType(aType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetInt(int aiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = (unsigned int)aiValue;
    }

private:
    void Cleanup();

public:
    TypeInfo VarType;
    uint64_t uiValue;
};

template <class T>
struct TypeTraits {
    static Variable CreateVarFromValue(T akValue, IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x14054e5b0
template <>
Variable TypeTraits<int>::CreateVarFromValue(int akValue, IVirtualMachine& arVM)
{
    Variable kVar = Variable(TypeInfo(TypeInfo::kInt));
    kVar.SetInt(akValue);
    return kVar;
}

}  // namespace BSScript
}   // namespace f4m_14054e5b0
