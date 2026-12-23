#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"
#include "ScriptLocals.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

class Script;

// Script::FindVariable, ScriptLocals::IsReferenceVariable, ScriptLocals::GetVariable
char FUN_1404e3000(const Script* apScript, const char* apName, unsigned int* apuiIndex);
bool FUN_1404e10a0(const ScriptLocals* apLocals, unsigned int auiIndex);
float FUN_1404e0fd0(const ScriptLocals* apLocals, unsigned int auiIndex, const Script* apScript);

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            p->DeleteThis(1);
    }

    T* pPtr;
};

namespace BSScript
{
    class IVirtualMachine;

    class ObjectTypeInfo
    {
    public:
        virtual void DeleteThis(unsigned int auiFlags);

        unsigned int uiRefCount;
    };

    class Variable
    {
    public:
        Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
        ~Variable() { FUN_1426f0960(this); }

        static void FUN_1426f0960(Variable* apVar);

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
}

// TypeInfo::GetRawType, TypeInfo::GetObjectTypeInfo, Variable::FromString
int FUN_1404de1a0(const BSScript::TypeInfo* apType);
BSScript::ObjectTypeInfo* FUN_1426fcc40(const BSScript::TypeInfo* apType);
void FUN_1426ef070(BSScript::Variable* apVar, const BSFixedString& arString);

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;

class IFunctionStub
{
public:
    virtual ~IFunctionStub();
    virtual const BSFixedString& GetName() const;
};

struct ErrorLambda
{
    IFunctionStub* const* ppFunction;
    const unsigned int* puiParam;

    void operator()(const char* apReason) const
    {
        const char* pName = (*ppFunction)->GetName().QString();
        DAT_1458e0ae0->PrintLine("Function %s parameter %u failed conversion - %s", pName, *puiParam + 1, apReason);
    }
};

bool FUN_1405416b0(const BSFixedString& aString, const Script* const apScript, const ScriptLocals* const apScriptLocals,
                   const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspObjType,
                   BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar, const ErrorLambda& aErrorFunctor);

struct TypeInfoTmp : public BSScript::TypeInfo
{
    __forceinline TypeInfoTmp(int aiRaw)
    {
        BSScript::TypeInfo* ap[1] = { this };
        ap[0]->uData = 0;
        *reinterpret_cast<int*>(&ap[0]->uData) = aiRaw;
    }
    ~TypeInfoTmp() {}
};
#define MakeType TypeInfoTmp

static __forceinline void SwapInto(BSScript::Variable& arVar, BSScript::Variable& arTmp)
{
    BSScript::TypeInfo t = arTmp.VarType;
    arTmp.VarType = arVar.VarType;
    arVar.VarType = t;
    unsigned __int64 v = arTmp.uiValue;
    arTmp.uiValue = arVar.uiValue;
    arVar.uiValue = v;
}

static __forceinline void SetBool(BSScript::Variable& arVar, bool abValue)
{
    BSScript::Variable var(MakeType(5));
    if (FUN_1404de1a0(&var.VarType) == 5)
        var.uiValue = abValue ? 1 : 0;
    SwapInto(arVar, var);
}

static __forceinline void SetFloat(BSScript::Variable& arVar, float afValue)
{
    BSScript::Variable var(MakeType(4));
    if (FUN_1404de1a0(&var.VarType) == 4)
        var.uiValue = *reinterpret_cast<unsigned int*>(&afValue);
    SwapInto(arVar, var);
}

static __forceinline void SetInt(BSScript::Variable& arVar, int aiValue)
{
    BSScript::Variable var(MakeType(3));
    if (FUN_1404de1a0(&var.VarType) == 3)
        var.uiValue = static_cast<unsigned int>(aiValue);
    SwapInto(arVar, var);
}

static __forceinline void SetString(BSScript::Variable& arVar, const BSFixedString& arValue)
{
    BSScript::Variable var(MakeType(2));
    FUN_1426ef070(&var, arValue);
    SwapInto(arVar, var);
}

// src: PC_PDB_2019 0x1405419a0
bool FUN_1405419a0(const BSFixedString& aString, const Script* const apScript, const ScriptLocals* const apScriptLocals,
                   const BSScript::TypeInfo& aTargetType, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar,
                   const ErrorLambda& aErrorFunctor)
{
    bool bResult = true;
    switch (FUN_1404de1a0(&aTargetType))
    {
    case 1:
        {
            BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spobjType(((reinterpret_cast<unsigned __int64>(apScriptLocals) & 1) && (reinterpret_cast<unsigned __int64>(apScript) & 1)) ? FUN_1426fcc40(&aTargetType) : FUN_1426fcc40(&aTargetType));
            bResult = FUN_1405416b0(aString, apScript, apScriptLocals, spobjType, arVM, arVar, aErrorFunctor);
        }
        break;
    case 2:
        SetString(arVar, aString);
        break;
    case 3:
        {
            const char* pName = aString.QString();
            unsigned int uiIndex;
            if (apScript && apScriptLocals && (uiIndex = 0, FUN_1404e3000(apScript, pName, &uiIndex)) &&
                !FUN_1404e10a0(apScriptLocals, uiIndex))
            {
                float fValue = FUN_1404e0fd0(apScriptLocals, uiIndex, apScript);
                SetInt(arVar, static_cast<int>(fValue));
            }
            else
            {
                SetInt(arVar, atoi(aString.QString()));
            }
        }
        break;
    case 4:
        {
            const char* pName = aString.QString();
            unsigned int uiIndex;
            if (apScript && apScriptLocals && (uiIndex = 0, FUN_1404e3000(apScript, pName, &uiIndex)) &&
                !FUN_1404e10a0(apScriptLocals, uiIndex))
            {
                SetFloat(arVar, FUN_1404e0fd0(apScriptLocals, uiIndex, apScript));
            }
            else
            {
                SetFloat(arVar, static_cast<float>(atof(aString.QString())));
            }
        }
        break;
    case 5:
        {
            const char* pName = aString.QString();
            unsigned int uiIndex;
            if (apScript && apScriptLocals && (uiIndex = 0, FUN_1404e3000(apScript, pName, &uiIndex)) &&
                !FUN_1404e10a0(apScriptLocals, uiIndex))
            {
                SetBool(arVar, FUN_1404e0fd0(apScriptLocals, uiIndex, apScript) != 0.0f);
            }
            else
            {
                bool bValue = true;
                if (!_stricmp(aString.QString(), "false") || !strcmp(aString.QString(), "0") || !aString.QLength())
                    bValue = false;
                SetBool(arVar, bValue);
            }
        }
        break;
    default:
        bResult = false;
        aErrorFunctor("unknown or unsupported type");
        break;
    }
    return bResult;
}
