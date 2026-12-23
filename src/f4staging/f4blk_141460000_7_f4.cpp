// src/f4staging/f4blk_141460000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141467c50
namespace f4m_141467c50 {
// src: PDB 1.10.155
extern unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;

extern unsigned int FUN_1404de1a0(const void* typeInfo);
extern void FUN_140551440(void* array, unsigned int newSize);
extern void FUN_1426f0960(void* variable);

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
    ~AllocationTagScope() throw() { DAT_146a8c9c0 = saved; }
};

struct BSScript_TypeInfo {
    union {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    } uData;

    BSScript_TypeInfo(uint32_t rawType = 0) {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = rawType;
    }

    uint32_t GetRawType() const {
        return FUN_1404de1a0(this);
    }
};

struct BSScript_Variable {
    BSScript_TypeInfo VarType;
    uint64_t uiValue;

    void Swap(BSScript_Variable& other) {
        BSScript_TypeInfo tempType = VarType;
        VarType = other.VarType;
        other.VarType = tempType;

        uint64_t tempVal = uiValue;
        uiValue = other.uiValue;
        other.uiValue = tempVal;
    }
};

template <typename T>
struct TypeTraits;

template <>
struct TypeTraits<bool> {
    static BSScript_Variable* CreateVarFromValue(BSScript_Variable* result, bool value) {
        result->VarType = BSScript_TypeInfo(5);
        result->uiValue = 0;
        if (result->VarType.GetRawType() == 5) {
            result->uiValue = value ? 1 : 0;
        }
        return result;
    }
};

struct BSScrapArray_Variable {
    void* pScrapHeap;
    BSScript_Variable* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad14;
    uint32_t size;
};

namespace GameScript {
    template <typename T>
    struct SingleSimpleArgument {
        const T TheValue;
        void* rVM;

        bool operator()(BSScrapArray_Variable& arArgs);
    };
}

// GameScript::SingleSimpleArgument<bool>::operator()  // src: PDB 1.10.155
bool GameScript::SingleSimpleArgument<bool>::operator()(BSScrapArray_Variable& arArgs)
{
    AllocationTagScope scope(18);

    FUN_140551440(&arArgs, 1);

    BSScript_Variable var;
    TypeTraits<bool>::CreateVarFromValue(&var, TheValue);

    var.Swap(arArgs.pBuffer[0]);

    FUN_1426f0960(&var);

    return true;
}
}   // namespace f4m_141467c50
