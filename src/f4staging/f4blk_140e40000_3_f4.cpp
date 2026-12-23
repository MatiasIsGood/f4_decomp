// src/f4staging/f4blk_140e40000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e43b10
namespace f4m_140e43b10 {
class TESObjectREFR;
class Actor;
class TESTopic;
class TESIdleForm;
class BGSDialogueBranch;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019
__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    FUN_14000ac90(ahHandle, spResult);
    return spResult;
}

class TESForm
{
public:
    virtual ~TESForm();
    virtual void TESForm_v001();
    virtual void TESForm_v002();
    virtual void TESForm_v003();
    virtual void TESForm_v004();
    virtual void TESForm_v005();
    virtual void TESForm_v006();
    virtual void TESForm_v007();
    virtual void TESForm_v008();
    virtual void TESForm_v009();
    virtual void TESForm_v00a();
    virtual void TESForm_v00b();
    virtual void TESForm_v00c();
    virtual void TESForm_v00d();
    virtual void TESForm_v00e();
    virtual void TESForm_v00f();
    virtual void TESForm_v010();
    virtual void TESForm_v011();
    virtual void TESForm_v012();
    virtual void TESForm_v013();
    virtual void TESForm_v014();
    virtual void TESForm_v015();
    virtual void TESForm_v016();
    virtual void TESForm_v017();
    virtual void TESForm_v018();
    virtual void TESForm_v019();
    virtual void TESForm_v01a();
    virtual void TESForm_v01b();
    virtual void TESForm_v01c();
    virtual void TESForm_v01d();
    virtual void TESForm_v01e();
    virtual void TESForm_v01f();
    virtual void TESForm_v020();
    virtual void TESForm_v021();
    virtual void TESForm_v022();
    virtual void TESForm_v023();
    virtual void TESForm_v024();
    virtual void TESForm_v025();
    virtual void TESForm_v026();
    virtual void TESForm_v027();
    virtual void TESForm_v028();
    virtual void TESForm_v029();
    virtual void TESForm_v02a();
    virtual void TESForm_v02b();
    virtual void TESForm_v02c();
    virtual void TESForm_v02d();
    virtual void TESForm_v02e();
    virtual void TESForm_v02f();
    virtual void TESForm_v030();
    virtual void TESForm_v031();
    virtual void TESForm_v032();
    virtual void TESForm_v033();
    virtual void TESForm_v034();
    virtual void TESForm_v035();
    virtual void TESForm_v036();
    virtual void TESForm_v037();
    virtual void TESForm_v038();
    virtual void TESForm_v039();
    virtual void TESForm_v03a();
    virtual void TESForm_v03b();
    virtual void TESForm_v03c();
    virtual void TESForm_v03d();
    virtual void TESForm_v03e();
    virtual void TESForm_v03f();
    virtual void TESForm_v040();
    virtual void TESForm_v041();
    virtual void TESForm_v042();
    virtual void TESForm_v043();
    virtual void TESForm_v044();
    virtual void TESForm_v045();
    virtual void TESForm_v046();
    virtual void TESForm_v047();
    virtual void TESForm_v048();
    virtual void TESForm_v049();
    virtual void TESForm_v04a();
    virtual void TESForm_v04b();
    virtual void TESForm_v04c();
    virtual void TESForm_v04d();
    virtual void TESForm_v04e();
    virtual void TESForm_v04f();
    virtual void TESForm_v050();
    virtual void TESForm_v051();
    virtual void TESForm_v052();
    virtual void TESForm_v053();
    virtual void TESForm_v054();
    virtual void TESForm_v055();
    virtual void TESForm_v056();
    virtual void TESForm_v057();
    virtual void TESForm_v058();
    virtual void TESForm_v059();
    virtual void TESForm_v05a();
    virtual void TESForm_v05b();
    virtual void TESForm_v05c();
    virtual void TESForm_v05d();
    virtual void TESForm_v05e();
    virtual void TESForm_v05f();
    virtual void TESForm_v060();
    virtual void SetCommandMode(bool abCommanded);   // 308

    char pad008[0xc];
    uint32_t formID;   // 14
    char pad018[8];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abIgnoreDisabled) const;
};

class Actor : public TESObjectREFR
{
public:
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    void DoCommand(TESObjectREFR* apTarget);
    void ClearPath();
    bool FUN_140daf860() const;
    bool DidPathingFail() const { return FUN_140daf860(); }
};

class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;
};

class TESTopicInfo
{
public:
    char pad000[0x20];
    TESTopic* pParentTopic;   // 20
};

class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void TESPackage_v001();
    virtual void TESPackage_v002();
    virtual void TESPackage_v003();
    virtual void TESPackage_v004();
    virtual void TESPackage_v005();
    virtual void TESPackage_v006();
    virtual void TESPackage_v007();
    virtual void TESPackage_v008();
    virtual void TESPackage_v009();
    virtual void TESPackage_v00a();
    virtual void TESPackage_v00b();
    virtual void TESPackage_v00c();
    virtual void TESPackage_v00d();
    virtual void TESPackage_v00e();
    virtual void TESPackage_v00f();
    virtual void TESPackage_v010();
    virtual void TESPackage_v011();
    virtual void TESPackage_v012();
    virtual void TESPackage_v013();
    virtual void TESPackage_v014();
    virtual void TESPackage_v015();
    virtual void TESPackage_v016();
    virtual void TESPackage_v017();
    virtual void TESPackage_v018();
    virtual void TESPackage_v019();
    virtual void TESPackage_v01a();
    virtual void TESPackage_v01b();
    virtual void TESPackage_v01c();
    virtual void TESPackage_v01d();
    virtual void TESPackage_v01e();
    virtual void TESPackage_v01f();
    virtual void TESPackage_v020();
    virtual void TESPackage_v021();
    virtual void TESPackage_v022();
    virtual void TESPackage_v023();
    virtual void TESPackage_v024();
    virtual void TESPackage_v025();
    virtual void TESPackage_v026();
    virtual void TESPackage_v027();
    virtual void TESPackage_v028();
    virtual void TESPackage_v029();
    virtual void TESPackage_v02a();
    virtual void TESPackage_v02b();
    virtual void TESPackage_v02c();
    virtual void TESPackage_v02d();
    virtual void TESPackage_v02e();
    virtual void TESPackage_v02f();
    virtual void TESPackage_v030();
    virtual void TESPackage_v031();
    virtual void TESPackage_v032();
    virtual void TESPackage_v033();
    virtual void TESPackage_v034();
    virtual void TESPackage_v035();
    virtual void TESPackage_v036();
    virtual void TESPackage_v037();
    virtual void TESPackage_v038();
    virtual void TESPackage_v039();
    virtual void TESPackage_v03a();
    virtual void TESPackage_v03b();
    virtual void TESPackage_v03c();
    virtual void TESPackage_v03d();
    virtual void TESPackage_v03e();
    virtual void TESPackage_v03f();
    virtual void TESPackage_v040();
    virtual void TESPackage_v041();
    virtual void TESPackage_v042();
    virtual void TESPackage_v043();
    virtual void TESPackage_v044();
    virtual void TESPackage_v045();
    virtual void TESPackage_v046();
    virtual void TESPackage_v047();
    virtual void TESPackage_v048();
    virtual void TESPackage_v049();
    virtual bool IsActorAtLocation(Actor* apActor, bool abIgnoreDistance, float afDistance, bool abFlag);   // 250

    TESTopicInfo* FUN_140718f50(Actor* apActor);
    TESTopicInfo* GetOnChangeTopicInfo(Actor* apActor) { return FUN_140718f50(apActor); }
    bool GetFlag2() const { return (iPackFlags >> 2) & 1; }

    char pad008[0xc];
    uint32_t formID;   // 14
    char pad018[8];
    uint32_t iPackFlags;   // 20
    char pad024[0x38 - 0x24];
    PackageLocation* pPackLoc;   // 38
    char pad040[0x90 - 0x40];
    TESIdleForm* pOnEndIdle;   // 90
};

namespace TESPackageEvent
{
    enum PackageEventType
    {
        PACKAGE_START = 0,
        PACKAGE_END = 1,
    };
}

namespace TESObjectREFR_Events
{
    void SendPackage(uint32_t auiPackageID, const NiPointer<TESObjectREFR>& aspRef, TESPackageEvent::PackageEventType aeType);
    void SendCommandModeCompleteCommand(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTarget, int aiCommandType);
}

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_35 = 0x35,
};

enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_4 = 4,
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_18 = 0x18,
};

class HighProcessData
{
public:
    char pad000[0x430];
    TESPackage* pCommandPackage;   // 430
    char pad438[0x55c - 0x438];
    int iCommandType;   // 55c
    char pad560[0x576 - 0x560];
    bool bCommandComplete;   // 576
    char pad577[0x595 - 0x577];
    bool bDoingFavor;   // 595
};

class MiddleLowProcessData;
class MiddleHighProcessData;

extern TESObjectREFR* DAT_145aa4388;

class AIProcess
{
public:
    void PackageDone(Actor* apActor, TESPackage* apPack);

    bool SetupSpecialIdle(Actor& arActor, DEFAULT_OBJECT aeDefault, TESIdleForm* apIdle, bool abFlag, TESObjectREFR* apTarget);
    void FUN_140e77f60(bool abPlayed);
    bool ProcessGreet(Actor* apActor, TESTopic* apTopic, TESTopicInfo* apInfo, bool abA, bool abB, bool abC, bool abD);
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abA, bool abB, bool abC, bool abD);
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const;

    TESPackage* GetCommandPackage() const { return pHigh ? pHigh->pCommandPackage : 0; }
    void SetDoingFavor(bool abFavor) { if (pHigh) pHigh->bDoingFavor = abFavor; }
    void SetCommandPackage(TESPackage* apPack)
    {
        if (pHigh)
        {
            pHigh->pCommandPackage = apPack;
            SetDoingFavor(false);
        }
    }
    int GetCommandType() const { return pHigh ? pHigh->iCommandType : 0; }
    void SetCommandType(int aiType) { if (pHigh) pHigh->iCommandType = aiType; }
    bool GetCommandComplete() const { return pHigh ? pHigh->bCommandComplete : false; }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019
void AIProcess::PackageDone(Actor* apActor, TESPackage* apPack)
{
    if (!apPack)
        return;

    {
        NiPointer<TESObjectREFR> spthis = GetRefSmartPointer(apActor->GetHandle());
        TESObjectREFR_Events::SendPackage(apPack->formID, spthis, TESPackageEvent::PACKAGE_END);
    }

    bool bhigh = false;
    if (pHigh)
    {
        bhigh = true;
        if (apPack->pOnEndIdle)
        {
            SetupSpecialIdle(*apActor, DEFAULT_OBJECT_35, apPack->pOnEndIdle, bhigh, 0);
            if (apPack->GetFlag2() && bhigh)
                FUN_140e77f60(bhigh);
        }
    }


    TESTopicInfo* pinfo = apPack->GetOnChangeTopicInfo(apActor);
    if (pinfo)
        ProcessGreet(apActor, pinfo->pParentTopic, pinfo, false, true, bhigh, false);

    if (pHigh && apPack == GetCommandPackage())
    {
        NiPointer<TESObjectREFR> spref = GetRefSmartPointer(FUN_140e2a230());
        if ((apPack->pPackLoc && apPack->pPackLoc->GetLocReference() && apPack->IsActorAtLocation(apActor, false, -1.0f, false))
            || (spref && !(spref->GetDistanceFromReference(apActor, false, false) > 400.0f)))
        {
            if (GetCommandComplete())
            {
                pHigh->iCommandType = 0;
                SetCommandPackage(0);
                apActor->EvaluatePackage(false, false);
            }
            else
            {
                int icommandType = GetCommandType();
                NiPointer<TESObjectREFR> spref2 = GetRefSmartPointer(FUN_140e2a230());
                apActor->DoCommand(spref2);
                if (!GetCommandPackage())
                {
                    NiPointer<TESObjectREFR> spthis = GetRefSmartPointer(apActor->GetHandle());
                    TESObjectREFR_Events::SendCommandModeCompleteCommand(spthis, spref2, icommandType);
                }
            }
        }
        else
        {
            apActor->SetCommandMode(false);
            if (apActor->DidPathingFail())
                ProcessGreet(apActor, DIALOGUE_TYPE_4, DIALOGUE_SUBTYPE_18, DAT_145aa4388, 0, false, false, true, false);
            SetCommandPackage(0);
            SetCommandType(0);
            apActor->ClearPath();
        }
    }
}
}   // namespace f4m_140e43b10
