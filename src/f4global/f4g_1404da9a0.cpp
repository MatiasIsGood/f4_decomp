// src: PC_PDB_2019 0x1404da9a0
#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_IVirtualMachine.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>

class TESObjectREFR;
class TESQuest;

namespace BSScript { class ObjectTypeInfo; }
inline bool RelDec(BSScript::ObjectTypeInfo* p);
inline bool RelDec(BSScript::IVirtualMachine* p);
template<class T> struct BSTSmartPointerIntrusiveRefCount
{
};

template<class T, template<class> class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(0) { if (apPtr) { pPtr = apPtr; _InterlockedIncrement((long*)&pPtr->uiRefCount); } }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && RelDec(p)) delete p; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = arOther.pPtr;
            if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount);
            if (pOld && RelDec(pOld)) delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int, unsigned __int64) const = 0;
        virtual bool GetHandleIsValid(unsigned __int64) const = 0;
        virtual unsigned __int64 GetHandle(unsigned int, unsigned int) const = 0;
        virtual unsigned __int64 GetInvalidHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int, const void*) const = 0;   // unused here
        virtual bool HasParent(unsigned __int64) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned int, const void*) = 0;   // +0x38
    };

    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        unsigned int uiRefCount;   // 0x8
        BSFixedString sName;   // 0x10
        BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> spParentTypeInfo;   // 0x18
    };

    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();
        static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }
    };
}

inline bool RelDec(BSScript::ObjectTypeInfo* p) { return _InterlockedDecrement((long*)&p->uiRefCount) == 0; }
inline bool RelDec(BSScript::IVirtualMachine* p) { return _InterlockedDecrement((long*)&p->uiRefCount) == 0; }

template<>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { BSScript::Object* p = pPtr; if (p && p->DecRef() == 0) delete p; }
    operator bool() const { return pPtr != 0; }

    BSScript::Object* pPtr;
};

typedef BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ObjectTypeInfoPtr;
typedef BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> VMPtr;

class GameVM
{
public:
    VMPtr& GetVM() { return spVM; }

    unsigned char unk00[0xb0];
    VMPtr spVM;   // 0xb0
};
extern GameVM* DAT_1458d3308;

extern BSFixedString DAT_1459d9db0;   // "ObjectReference"
extern BSFixedString DAT_1459d9dc0;   // "ReferenceAlias"
extern unsigned int DAT_1459d9db8;
extern void* DAT_142c93850;   // FindAliasWithScript vtable
void FUN_142b6c310();
void FUN_142b6c320();

class IAliasFunctor;

bool FUN_1404da810(unsigned __int64 aHandle, const ObjectTypeInfoPtr& aspType, const BSFixedString& asVarName,
                   BSScript::IVirtualMachine& arVM, float& arfValue);
void FUN_1403f7960(TESObjectREFR* apRef, IAliasFunctor* apFunctor);

struct FindAliasWithScript
{
    FindAliasWithScript(const TESQuest* apQuest, const ObjectTypeInfoPtr& aspType, const BSFixedString& asVarName,
                        BSScript::IVirtualMachine& arVM)
        : pVtable(&DAT_142c93850), pQuest(apQuest), spType(aspType), sVarName(asVarName), spVM(&arVM), fValue(0.0f), bFound(false)
    {
    }

    void* pVtable;   // 0x0
    const TESQuest* pQuest;   // 0x8
    ObjectTypeInfoPtr spType;   // 0x10
    BSFixedString sVarName;   // 0x18
    VMPtr spVM;   // 0x20
    float fValue;   // 0x28
    bool bFound;   // 0x2c
};

static __forceinline bool IsA(const ObjectTypeInfoPtr& aspType, const BSFixedString& asName)
{
    bool bResult = false;
    ObjectTypeInfoPtr spWalk(aspType);
    do
    {
        if (!spWalk)
            break;
        bResult = spWalk->sName.pData == asName.pData;
        spWalk = spWalk->spParentTypeInfo;
    } while (!bResult);
    return bResult;
}

bool FUN_1404da9a0(TESObjectREFR* apRef, const TESQuest* apScopeQuest, const BSFixedString& asScriptName,
                   const BSFixedString& asVarName, float& arfFoundValue)
{
    VMPtr spVM(DAT_1458d3308->GetVM().pPtr);
    ObjectTypeInfoPtr pobjType;
    bool bResult = false;
    arfFoundValue = 0.0f;
    if (spVM->GetScriptObjectType(asScriptName, pobjType) && pobjType)
    {
        if (!(DAT_1459d9db8 & 1))
        {
            DAT_1459d9db8 |= 1;
            new (&DAT_1459d9db0) BSFixedString("ObjectReference");
            atexit(FUN_142b6c310);
        }
        if (!(DAT_1459d9db8 & 2))
        {
            DAT_1459d9db8 |= 2;
            new (&DAT_1459d9dc0) BSFixedString("ReferenceAlias");
            atexit(FUN_142b6c320);
        }
        if (IsA(pobjType, DAT_1459d9db0))
        {
            unsigned __int64 uiHandle = spVM->GetObjectHandlePolicy().GetParentHandle(0x40, apRef);
            if (asVarName.QLength())
            {
                bResult = FUN_1404da810(uiHandle, pobjType, asVarName, *spVM, arfFoundValue);
            }
            else
            {
                BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pobj;
                const char* pName = asScriptName.QString();
                bResult = spVM->FindBoundObject(uiHandle, pName, true, pobj, false) && pobj;
            }
        }
        else if (IsA(pobjType, DAT_1459d9dc0) && apScopeQuest)
        {
            FindAliasWithScript kfunctor(apScopeQuest, pobjType, asVarName, *spVM);
            FUN_1403f7960(apRef, (IAliasFunctor*)&kfunctor);
            arfFoundValue = kfunctor.fValue;
            bResult = kfunctor.bFound;
        }
    }
    return bResult;
}
