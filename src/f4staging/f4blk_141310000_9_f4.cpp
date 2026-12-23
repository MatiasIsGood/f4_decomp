// src/f4staging/f4blk_141310000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141319d70
namespace f4m_141319d70 {
template <class T> inline void Swap_(T& a, T& b) { T t = a; a = b; b = t; }

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        enum RawType { kNone = 0, kVar = 6 };
        TypeInfo() { qwValue = 0; eRawType = kNone; }
        TypeInfo(RawType t) { qwValue = 0; eRawType = t; }
        RawType GetRawType() const;
        union {
            RawType eRawType;
            unsigned __int64 qwValue;
        };
    };

    class Variable
    {
    public:
        Variable() : VarType(), uiValue(0) {}
        Variable(const TypeInfo& t) : VarType(t), uiValue(0) {}
        Variable(Variable&& r) : VarType(), uiValue(0) { Swap_(r.VarType, VarType); Swap_(r.uiValue, uiValue); }
        ~Variable() { Cleanup(); }
        void FromVar(const Variable& r);
        const TypeInfo& GetType() const { return VarType; }
    private:
        void Cleanup();
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    template <class T> struct TypeTraits
    {
        static Variable CreateVarFromValue(Variable aValue, IVirtualMachine& arVM);
    };
}


// src: PC_PDB_2019 0x141319d70
BSScript::Variable BSScript::TypeTraits<BSScript::Variable>::CreateVarFromValue(BSScript::Variable aValue, BSScript::IVirtualMachine& arVM)
{
    if (aValue.GetType().GetRawType() == TypeInfo::kVar)
        return static_cast<Variable&&>(aValue);
    Variable kretVal((TypeInfo(TypeInfo::kVar)));
    kretVal.FromVar(aValue);
    return kretVal;
}
}   // namespace f4m_141319d70
