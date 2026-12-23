// src/f4staging/f4blk_140720000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include <intrin.h>
#include "NiPointer.h"

// @f4 0x14072c530
namespace f4m_14072c530 {
enum ENUM_COMPARISON_CONDITION {};

enum CONDITIONITEMOBJECT
{
    kObject_Target = 1,
    kObject_RunOnRef,
    kObject_CombatTarget,
    kObject_LinkedRef,
    kObject_AliasRef,
    kObject_PackDataRef,
    kObject_EventRef,
    kObject_PlayerRef,
    kObject_CameraRef,
    kObject_KillerRef
};

class TESConditionItem;
class TESObjectREFR;
class Actor;
class TESQuest;
class BGSStoryEvent;
class BGSPackageDataList;
class IPackageData;
class IAITarget;
class BGSKeyword;
class TESGlobal;
class TESForm;
class BGSStoryEventManager;
struct ConditionCheckParams;
struct AITargetContext;
struct FUNCTION_DATA;

namespace BGSMod { namespace Template {
    struct Item;
}}

template<int IndexBitCount, int AgeBitCount> class BSUntypedPointerHandle;

template<> class BSUntypedPointerHandle<21, 5>
{
public:
    unsigned int iBits;
};

template<class ReferencedObject, class HandleType> class BSPointerHandle : public HandleType
{
public:
    BSPointerHandle() {}
    template<class OtherReferencedObject> BSPointerHandle(const BSPointerHandle<OtherReferencedObject, HandleType>& other) : HandleType(other) {}
};

class HandleManager {};

template<class ReferencedObject, class ManagerType> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<ReferencedObject, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<ReferencedObject>& spRef);
    static bool GetSmartPointer(BSPointerHandle<ReferencedObject, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<ReferencedObject>& spRef);
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t unk008;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unk01b;
    unsigned int unk01c;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);
};

class Actor : public TESObjectREFR
{
public:
    uint64_t pad030[106];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMyKiller;
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aliasID) const;
};

class BGSStoryEvent
{
public:
    unsigned int unk000;
    unsigned int uiIndex;
    uint64_t pad008[6];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRef(unsigned int index) const;
};

class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual const BSFixedString& QType() const;
};

class IPackageDataAIWorldLocationHandle
{
public:
    virtual ~IPackageDataAIWorldLocationHandle();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRef(AITargetContext& targContext) const;
};

class IAITarget : public IPackageDataAIWorldLocationHandle, public IPackageData
{
};

class BGSPackageDataInt : public IPackageData
{
public:
    uint64_t unk008;
    int iValue;
};

class BGSPackageDataFloat : public IPackageData
{
public:
    uint64_t unk008;
    float fValue;
};

class BGSPackageDataBool : public IPackageData
{
public:
    unsigned int uiValue;
};

class BGSPackageDataList
{
public:
    IPackageData* GetByUID(unsigned char uid) const;
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    unsigned int GetEventMemberIndex(unsigned int eventID, unsigned int aliasID) const;
};

class TESGlobal
{
public:
    uint64_t pad000[6];
    float fValue;
};

struct AITargetContext
{
    TESObjectREFR* pRef;
    const TESQuest* pScopeQuest;
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : nullptr;
}

struct FUNCTION_DATA
{
    unsigned short iFunction;
    unsigned short unk002;
    unsigned int unk004;
    void* pParam[2];
};

struct CONDITION_ITEM_DATA
{
    union
    {
        TESGlobal* pGlobal;
        float fValue;
    };
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRunOnRef;
    unsigned int uiDataID;
    FUNCTION_DATA FunctionData;
    char iFlags;
    unsigned char eObject;
    unsigned short unk02a;
    unsigned int unk02c;
    BGSKeyword* GetLinkedKeyword() const;
    char QFlags() const { return iFlags; }
    bool QSwap() const { return (iFlags & 0x10) != 0; }
    bool QAliases() const { return (iFlags & 0x02) != 0; }
    bool QPack() const { return (iFlags & 0x08) != 0; }
    bool QGlobal() const { return (iFlags & 0x04) != 0; }
};

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
    ConditionCheckParams(const ConditionCheckParams& other)
        : pActionRef(other.pActionRef), pTargetRef(other.pTargetRef), pScopeQuest(other.pScopeQuest),
          pScopeEvent(other.pScopeEvent), pScopeActor(other.pScopeActor),
          pRunningPackageData(other.pRunningPackageData), pObjectTemplateItem(other.pObjectTemplateItem),
          uiExtraFormCount(other.uiExtraFormCount), bOutDispFailure(other.bOutDispFailure)
    {
        for (int i = 0; i < 5; ++i) pExtraForms[i] = other.pExtraForms[i];
    }
};

class TESConditionItem
{
public:
    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
    bool IsTrue(ConditionCheckParams& aParamData) const;
};

struct CameraObject
{
    virtual ~CameraObject();
    uint64_t unk008;
    unsigned int m_uiRefCount;
    unsigned int unk014;
    uint64_t unk018;
    unsigned int unknown020;
    unsigned int unk024;
    uint64_t pad028[47];
    TESObjectREFR* unknown1a0;
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() { if (_InterlockedDecrement((long*)&m_uiRefCount) == 0) delete this; }
};

struct CameraOwner
{
    uint64_t pad000[5];
    CameraObject* unknown028;
};

struct PlayerOwner
{
    uint64_t pad000[421];
    TESObjectREFR* unknown0d28;
};

typedef bool (*ConditionEvalFunction)(ConditionCheckParams& paramData, void* param0, void* param1, float& fval);

struct SCRIPT_FUNCTION
{
    uint64_t unk000[4];
    unsigned char unknown020;
    unsigned char unk021;
    unsigned short unk022;
    unsigned int unk024;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    ConditionEvalFunction evalFunction;
    uint64_t unk048;
};

class TESParameters
{
public:
    static bool GetParamIsReference(const FUNCTION_DATA& functionData, unsigned int paramIndex);
    static bool GetParamIsTESForm(const FUNCTION_DATA& functionData, unsigned int paramIndex);
};

extern CameraOwner* DAT_1458ceb28;
extern PlayerOwner* DAT_145aa4388;
extern BSFixedString DAT_145a02fc0;
extern BSFixedString DAT_145a02fb0;
extern BSFixedString DAT_145a02fb8;
extern SCRIPT_FUNCTION DAT_1436f6dd0[];

bool FUN_14072b050(ENUM_COMPARISON_CONDITION condition, float fval, float fCompare);


struct BSHandleEntry
{
    unsigned int uiFlags;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};
extern BSHandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
template<>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<TESObjectREFR>& arspRef)
{
    unsigned int uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arspRef = static_cast<TESObjectREFR*>(rEntry.pObject);
        unsigned int uiFlags = rEntry.uiFlags;
        if ((uiFlags & 0x4000000) == 0 || (uiFlags & 0x3e00000) != uiAge || (arspRef->m_uiRefCount >> 11) != uiIndex)
        {
            arHandle.iBits = 0;
            arspRef = nullptr;
        }
    }
    else
    {
        arspRef = nullptr;
    }
    return arspRef != nullptr;
}

// @f4-second-body 0x14000ac90
template<>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<TESObjectREFR>& arspRef)
{
    unsigned int uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arspRef = static_cast<TESObjectREFR*>(rEntry.pObject);
        unsigned int uiFlags = rEntry.uiFlags;
        if ((uiFlags & 0x4000000) == 0 || (uiFlags & 0x3e00000) != uiAge || (arspRef->m_uiRefCount >> 11) != uiIndex)
        {
            arspRef = nullptr;
        }
    }
    else
    {
        arspRef = nullptr;
    }
    return arspRef != nullptr;
}

// src: PC_PDB_2019 0x14072c530
bool TESConditionItem::IsTrue(ConditionCheckParams& aParamData) const
{
    TESObjectREFR* pSubjectRef = aParamData.pActionRef;
    TESObjectREFR* pTargetRef = aParamData.pTargetRef;
    bool bResult = false;
    float fval = 0.0f;
    NiPointer<TESObjectREFR> sptempref;

    switch (Data.eObject)
    {
    case kObject_Target:
        pSubjectRef = pTargetRef;
        pTargetRef = aParamData.pActionRef;
        break;
    case kObject_RunOnRef:
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Data.hRunOnRef, sptempref);
        pSubjectRef = sptempref;
        break;
    case kObject_CameraRef:
    {
        NiPointer<CameraObject> spCamera = DAT_1458ceb28->unknown028;
        pSubjectRef = nullptr;
        if (spCamera && spCamera->unknown020 == 0xc && spCamera->unknown1a0)
            pSubjectRef = spCamera->unknown1a0;
        break;
    }
    case kObject_CombatTarget:
    {
        pTargetRef = pSubjectRef;
        NiPointer<Actor> spActor(pSubjectRef ? AsActor(pSubjectRef) : nullptr);
        pSubjectRef = nullptr;
        if (spActor)
        {
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(spActor->hCurrentCombatTarget, sptempref);
            pSubjectRef = sptempref;
        }
        break;
    }
    case kObject_LinkedRef:
        if (pSubjectRef)
            pSubjectRef = pSubjectRef->GetLinkedRef(Data.GetLinkedKeyword());
        pTargetRef = nullptr;
        break;
    case kObject_AliasRef:
    {
        pSubjectRef = nullptr;
        pTargetRef = nullptr;
        if (aParamData.pScopeQuest)
        {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > haliasref = aParamData.pScopeQuest->GetAliasedRef(Data.uiDataID);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(haliasref, sptempref);
            pSubjectRef = sptempref;
        }
        break;
    }
    case kObject_PackDataRef:
    {
        NiPointer<TESObjectREFR> spref = pSubjectRef;
        pSubjectRef = nullptr;
        pTargetRef = nullptr;
        if (aParamData.pRunningPackageData && spref)
        {
            IPackageData* pPackData = aParamData.pRunningPackageData->GetByUID((unsigned char)Data.uiDataID);
            if (pPackData)
            {
                IAITarget* pTarget = static_cast<IAITarget*>(pPackData);
                if (pTarget)
                {
                    TESObjectREFR* pContextRef = aParamData.pScopeActor ? NiPointer<TESObjectREFR>(aParamData.pScopeActor) : spref;
                    AITargetContext targContext;
                    targContext.pRef = pContextRef;
                    targContext.pScopeQuest = aParamData.pScopeQuest;
                    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hpackDataRef = pTarget->GetRef(targContext);
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hpackDataRef, sptempref);
                    pSubjectRef = sptempref;
                }
            }
        }
        break;
    }
    case kObject_EventRef:
    {
        pSubjectRef = nullptr;
        pTargetRef = nullptr;
        if (aParamData.pScopeEvent)
        {
            unsigned int uiEventID = aParamData.pScopeEvent->uiIndex;
            unsigned int uiEventIndex = BGSStoryEventManager::QInstance().GetEventMemberIndex(uiEventID, Data.uiDataID);
            if (uiEventIndex != -1)
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > heventRef = aParamData.pScopeEvent->QRef(uiEventIndex);
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(heventRef, sptempref);
                pSubjectRef = sptempref;
            }
        }
        break;
    }
    case kObject_PlayerRef:
        pSubjectRef = DAT_145aa4388->unknown0d28;
        break;
    case kObject_KillerRef:
        if (Actor* pActor = AsActor(pSubjectRef))
        {
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pActor->hMyKiller, sptempref);
            pSubjectRef = sptempref;
        }
        break;
    default:
        break;
    }

    if (Data.QSwap())
    {
        if (pSubjectRef && pTargetRef)
        {
            TESObjectREFR* pTempRef = pSubjectRef;
            pSubjectRef = pTargetRef;
            pTargetRef = pTempRef;
        }
    }

    const FUNCTION_DATA& funcData = Data.FunctionData;
    void* pParam0 = funcData.pParam[0];
    void* pParam1 = funcData.pParam[1];

    if (Data.QAliases())
    {
        if (aParamData.pScopeQuest)
        {
            if (TESParameters::GetParamIsReference(funcData, 0))
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > haliasref = aParamData.pScopeQuest->GetAliasedRef((unsigned int)(uintptr_t)pParam0);
                NiPointer<TESObjectREFR> spaliasref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(haliasref, spaliasref);
                pParam0 = spaliasref;
            }
            if (TESParameters::GetParamIsReference(funcData, 1))
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > haliasref = aParamData.pScopeQuest->GetAliasedRef((unsigned int)(uintptr_t)pParam1);
                NiPointer<TESObjectREFR> spaliasref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(haliasref, spaliasref);
                pParam1 = spaliasref;
            }
        }
    }
    else if (Data.QPack())
    {
        unsigned char ucParam0 = (unsigned char)(uintptr_t)pParam0;
        unsigned char ucParam1 = (unsigned char)(uintptr_t)pParam1;
        pParam0 = nullptr;
        pParam1 = nullptr;
        const BGSPackageDataList* pPackageDataList = aParamData.pRunningPackageData;
        if (pPackageDataList)
        {
            if (TESParameters::GetParamIsReference(funcData, 0))
            {
                IPackageData* pPackData = pPackageDataList->GetByUID(ucParam0);
                if (pPackData)
                {
                    IAITarget* pTarget = static_cast<IAITarget*>(pPackData);
                    if (pTarget)
                    {
                        AITargetContext targcontext = { aParamData.pActionRef, aParamData.pScopeQuest };
                        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hpackref = pTarget->GetRef(targcontext);
                        NiPointer<TESObjectREFR> spref;
                        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hpackref, spref);
                        pParam0 = spref;
                    }
                }
            }
            else if (!TESParameters::GetParamIsTESForm(funcData, 0))
            {
                IPackageData* pPackData = pPackageDataList->GetByUID(ucParam0);
                if (pPackData)
                {
                    const BSFixedString& typeName = pPackData->QType();
                    if (typeName.pData == DAT_145a02fc0.pData)
                        pParam0 = (void*)(intptr_t)static_cast<BGSPackageDataInt*>(pPackData)->iValue;
                    else if (typeName.pData == DAT_145a02fb0.pData)
                        pParam0 = (void*)(intptr_t)(int)static_cast<BGSPackageDataFloat*>(pPackData)->fValue;
                    else if (typeName.pData == DAT_145a02fb8.pData)
                        pParam0 = (void*)(uintptr_t)((static_cast<BGSPackageDataBool*>(pPackData)->uiValue >> 1) & 1);
                }
            }
            if (TESParameters::GetParamIsReference(funcData, 1))
            {
                IPackageData* pPackData = pPackageDataList->GetByUID(ucParam1);
                if (pPackData)
                {
                    IAITarget* pTarget = static_cast<IAITarget*>(pPackData);
                    if (pTarget)
                    {
                        AITargetContext targcontext = { aParamData.pActionRef, aParamData.pScopeQuest };
                        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hpackref = pTarget->GetRef(targcontext);
                        NiPointer<TESObjectREFR> spref;
                        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hpackref, spref);
                        pParam1 = spref;
                    }
                }
            }
            else if (!TESParameters::GetParamIsTESForm(funcData, 1))
            {
                IPackageData* pPackData = pPackageDataList->GetByUID(ucParam1);
                if (pPackData)
                {
                    const BSFixedString& typeName = pPackData->QType();
                    if (typeName.pData == DAT_145a02fc0.pData)
                        pParam1 = (void*)(intptr_t)static_cast<BGSPackageDataInt*>(pPackData)->iValue;
                    else if (typeName.pData == DAT_145a02fb0.pData)
                        pParam1 = (void*)(intptr_t)(int)static_cast<BGSPackageDataFloat*>(pPackData)->fValue;
                    else if (typeName.pData == DAT_145a02fb8.pData)
                        pParam1 = (void*)(uintptr_t)((static_cast<BGSPackageDataBool*>(pPackData)->uiValue >> 1) & 1);
                }
            }
        }
    }
    else
    {
        if (pParam0 == nullptr && TESParameters::GetParamIsReference(funcData, 0))
            pParam0 = pTargetRef;
    }

    unsigned short usFunc = funcData.iFunction;
    ConditionEvalFunction pEval = DAT_1436f6dd0[usFunc].evalFunction;
    if (pEval)
    {
        ConditionCheckParams useParams(aParamData);
        useParams.pActionRef = pSubjectRef;
        useParams.pTargetRef = pTargetRef;
        if (!DAT_1436f6dd0[usFunc].unknown020 || pSubjectRef)
        {
            if (pEval(useParams, pParam0, pParam1, fval))
            {
                float fCompare = (Data.pGlobal && Data.QGlobal()) ? Data.pGlobal->fValue : Data.fValue;
                bResult = FUN_14072b050((ENUM_COMPARISON_CONDITION)((unsigned char)Data.iFlags >> 5), fval, fCompare);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14072c530
