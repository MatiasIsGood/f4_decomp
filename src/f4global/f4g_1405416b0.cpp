#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "ScriptLocals.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>

class LogError;

template <class T, template<class> class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
    ~BSTSmartPointer() { Release(pPtr); }
    operator bool() const { return pPtr != 0; }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* pObject = other.pPtr;
        if (pObject != pPtr) {
            T* pOld = pPtr;
            pPtr = pObject;
            if (pPtr)
                pPtr->IncRefCount();
            Release(pOld);
        }
        return *this;
    }
private:
    static void Release(T* pObject) {
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
};

typedef BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> TypeInfoPtr;

namespace BSScript {
    class ObjectTypeInfo : public BSIntrusiveRefCounted {
    public:
        virtual ~ObjectTypeInfo();
        BSFixedString sName;
        TypeInfoPtr pParentTypeInfo;

        void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    };

    class Variable {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
        ~Variable() { Cleanup(); }
    private:
        void Cleanup();
    };
}

using BSScript::IVirtualMachine;
using BSScript::Variable;
using BSScript::TypeInfo;

// The three converters and the logger take the same closure by const reference.
extern bool FUN_1405411a0(const char*, const Script*, const ScriptLocals*, const TypeInfoPtr&, IVirtualMachine&, Variable&, const LogError&);
extern bool FUN_140541520(const char*, const Script*, const ScriptLocals*, const TypeInfoPtr&, IVirtualMachine&, Variable&, const LogError&);
extern bool FUN_140541330(const char*, const Script*, const ScriptLocals*, const TypeInfoPtr&, IVirtualMachine&, Variable&, const LogError&);
// The log call receives the closure address followed by the message.
extern void FUN_140534180(const LogError&, const char*);
// The constructor returns the address of the type it initializes.
extern TypeInfo* FUN_1426fcb40(TypeInfo* apOut, const TypeInfoPtr& aspTargetType, bool abFlag);   // BSScript::TypeInfo::TypeInfo
extern BSFixedString DAT_1459da188;
// The function-local static BSFixedString "none", its guard and its atexit stub, written out by address.
extern unsigned int DAT_1459da270;
extern BSFixedString DAT_1459da268;
extern void FUN_142b6cb20();

// The last parameter is the same error callback passed to all three converters.
// src: PC_PDB_2019 0x1405416b0
bool PapyrusObjectStringToVar(const BSFixedString& aString, const Script* const apScript,
                              const ScriptLocals* const apScriptLocals, const TypeInfoPtr& aspTargetType,
                              IVirtualMachine& arVM, Variable& arVar, const LogError& aErrorFunctor)
{
    if (!(DAT_1459da270 & 1)) {
        DAT_1459da270 |= 1;
        new (&DAT_1459da268) BSFixedString("none");
        atexit(FUN_142b6cb20);
    }

    bool converted = true;
    if (aString.QLength() && aString.pData != DAT_1459da268.pData) {
        int kind = aspTargetType.pPtr->sName.pData == DAT_1459da188.pData;
        if (!kind) {
            TypeInfoPtr spaliasType;
            arVM.GetScriptObjectType(0xa0, spaliasType);
            TypeInfoPtr spformType;
            arVM.GetScriptObjectType(0, spformType);
            TypeInfoPtr pCur(aspTargetType);
            while (!kind && pCur) {
                if (pCur.pPtr == spaliasType.pPtr) {
                    kind = 3;
                } else if (pCur.pPtr == spformType.pPtr) {
                    kind = 2;
                } else {
                    pCur = pCur.pPtr->pParentTypeInfo;
                }
            }
        }
        switch (kind) {
        case 1: {
            const char* name = aString.QString();
            converted = FUN_140541330(name, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        }
        case 2: {
            const char* name = aString.QString();
            converted = FUN_140541520(name, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        }
        case 3: {
            const char* name = aString.QString();
            converted = FUN_1405411a0(name, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        }
        default:
            FUN_140534180(aErrorFunctor, "unsupported object type");
            converted = false;
            break;
        }
    } else {
        TypeInfo tmp;
        TypeInfo* pNew = FUN_1426fcb40(&tmp, aspTargetType, false);
        Variable old;
        unsigned __int64 oldType = arVar.VarType.uData;
        unsigned __int64 newType = pNew->uData;
        unsigned __int64 oldValue = arVar.uiValue;
        arVar.VarType.uData = newType;
        old.VarType.uData = oldType;
        old.uiValue = oldValue;
        arVar.uiValue = 0;
    }
    return converted;
}
