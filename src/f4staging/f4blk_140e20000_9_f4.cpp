// src/f4staging/f4blk_140e20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e29f90
namespace f4m_140e29f90 {
template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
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

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
    static BSPointerHandle<T> GetHandle(T* apObject);
};

enum PTYPE
{
    PTYPE_FOLLOW = 1
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0
};

class PackageLocation
{
public:
    void SetRadius(uint32_t auiRadius);
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(TESObjectREFR* apRef);
    void SetTargValue(int aiValue);
    int GetTargValue() const;
};

class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLocation);
    void SetPackageTarget(PackageTarget* apTarget);
    void CopyAllFlags(TESPackage* apSource);
    int GetEscortFollowDistance();

    uint32_t iPackFlags;
    char pad24[0x38 - 0x24];
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarget;
    char pad48[0xc0 - 0x48];
    int iProcedureType;
};

class ActorPackage
{
public:
    char pad00[8];
    TESPackage* pPackage;
    char pad10[0x30 - 0x10];
};

class Actor;

class AIProcess
{
public:
    void SavePackageToExtraData(Actor* apActor);
    void SetTarget_MiddleHigh(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget);
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget)
    {
        if (pMiddleHigh)
            SetTarget_MiddleHigh(apActor, ahTarget);
        else
            hTarget = ahTarget;
    }
    void CreateFollowforEscort(Actor* apActor, TESPackage* apEscort);

    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    uint32_t iDateLastProcessed;
    char pad54[0xbc - 0x54];
    BSPointerHandle<TESObjectREFR> hTarget;
};

class Actor : public TESObjectREFR
{
public:
    virtual void Actor_v001();
    virtual void Actor_v002();
    virtual void Actor_v003();
    virtual void Actor_v004();
    virtual void Actor_v005();
    virtual void Actor_v006();
    virtual void Actor_v007();
    virtual void Actor_v008();
    virtual void Actor_v009();
    virtual void Actor_v00a();
    virtual void Actor_v00b();
    virtual void Actor_v00c();
    virtual void Actor_v00d();
    virtual void Actor_v00e();
    virtual void Actor_v00f();
    virtual void Actor_v010();
    virtual void Actor_v011();
    virtual void Actor_v012();
    virtual void Actor_v013();
    virtual void Actor_v014();
    virtual void Actor_v015();
    virtual void Actor_v016();
    virtual void Actor_v017();
    virtual void Actor_v018();
    virtual void Actor_v019();
    virtual void Actor_v01a();
    virtual void Actor_v01b();
    virtual void Actor_v01c();
    virtual void Actor_v01d();
    virtual void Actor_v01e();
    virtual void Actor_v01f();
    virtual void Actor_v020();
    virtual void Actor_v021();
    virtual void Actor_v022();
    virtual void Actor_v023();
    virtual void Actor_v024();
    virtual void Actor_v025();
    virtual void Actor_v026();
    virtual void Actor_v027();
    virtual void Actor_v028();
    virtual void Actor_v029();
    virtual void Actor_v02a();
    virtual void Actor_v02b();
    virtual void Actor_v02c();
    virtual void Actor_v02d();
    virtual void Actor_v02e();
    virtual void Actor_v02f();
    virtual void Actor_v030();
    virtual void Actor_v031();
    virtual void Actor_v032();
    virtual void Actor_v033();
    virtual void Actor_v034();
    virtual void Actor_v035();
    virtual void Actor_v036();
    virtual void Actor_v037();
    virtual void Actor_v038();
    virtual void Actor_v039();
    virtual void Actor_v03a();
    virtual void Actor_v03b();
    virtual void Actor_v03c();
    virtual void Actor_v03d();
    virtual void Actor_v03e();
    virtual void Actor_v03f();
    virtual void Actor_v040();
    virtual void Actor_v041();
    virtual void Actor_v042();
    virtual void Actor_v043();
    virtual void Actor_v044();
    virtual void Actor_v045();
    virtual void Actor_v046();
    virtual void Actor_v047();
    virtual void Actor_v048();
    virtual void Actor_v049();
    virtual void Actor_v04a();
    virtual void Actor_v04b();
    virtual void Actor_v04c();
    virtual void Actor_v04d();
    virtual void Actor_v04e();
    virtual void Actor_v04f();
    virtual void Actor_v050();
    virtual void Actor_v051();
    virtual void Actor_v052();
    virtual void Actor_v053();
    virtual void Actor_v054();
    virtual void Actor_v055();
    virtual void Actor_v056();
    virtual void Actor_v057();
    virtual void Actor_v058();
    virtual void Actor_v059();
    virtual void Actor_v05a();
    virtual void Actor_v05b();
    virtual void Actor_v05c();
    virtual void Actor_v05d();
    virtual void Actor_v05e();
    virtual void Actor_v05f();
    virtual void Actor_v060();
    virtual void Actor_v061();
    virtual void Actor_v062();
    virtual void Actor_v063();
    virtual void Actor_v064();
    virtual void Actor_v065();
    virtual void Actor_v066();
    virtual void Actor_v067();
    virtual void Actor_v068();
    virtual void Actor_v069();
    virtual void Actor_v06a();
    virtual void Actor_v06b();
    virtual void Actor_v06c();
    virtual void Actor_v06d();
    virtual void Actor_v06e();
    virtual void Actor_v06f();
    virtual void Actor_v070();
    virtual void Actor_v071();
    virtual void Actor_v072();
    virtual void Actor_v073();
    virtual void Actor_v074();
    virtual void Actor_v075();
    virtual void Actor_v076();
    virtual void Actor_v077();
    virtual void Actor_v078();
    virtual void Actor_v079();
    virtual void Actor_v07a();
    virtual void Actor_v07b();
    virtual void Actor_v07c();
    virtual void Actor_v07d();
    virtual void Actor_v07e();
    virtual void Actor_v07f();
    virtual void Actor_v080();
    virtual void Actor_v081();
    virtual void Actor_v082();
    virtual void Actor_v083();
    virtual void Actor_v084();
    virtual void Actor_v085();
    virtual void Actor_v086();
    virtual void Actor_v087();
    virtual void Actor_v088();
    virtual void Actor_v089();
    virtual void Actor_v08a();
    virtual void Actor_v08b();
    virtual void Actor_v08c();
    virtual void Actor_v08d();
    virtual void Actor_v08e();
    virtual void Actor_v08f();
    virtual void Actor_v090();
    virtual void Actor_v091();
    virtual void Actor_v092();
    virtual void Actor_v093();
    virtual void Actor_v094();
    virtual void Actor_v095();
    virtual void Actor_v096();
    virtual void Actor_v097();
    virtual void Actor_v098();
    virtual void Actor_v099();
    virtual void Actor_v09a();
    virtual void Actor_v09b();
    virtual void Actor_v09c();
    virtual void Actor_v09d();
    virtual void Actor_v09e();
    virtual void Actor_v09f();
    virtual void Actor_v0a0();
    virtual void Actor_v0a1();
    virtual void Actor_v0a2();
    virtual void Actor_v0a3();
    virtual void Actor_v0a4();
    virtual void Actor_v0a5();
    virtual void Actor_v0a6();
    virtual void Actor_v0a7();
    virtual void Actor_v0a8();
    virtual void Actor_v0a9();
    virtual void Actor_v0aa();
    virtual void Actor_v0ab();
    virtual void Actor_v0ac();
    virtual void Actor_v0ad();
    virtual void Actor_v0ae();
    virtual void Actor_v0af();
    virtual void Actor_v0b0();
    virtual void Actor_v0b1();
    virtual void Actor_v0b2();
    virtual void Actor_v0b3();
    virtual void Actor_v0b4();
    virtual void Actor_v0b5();
    virtual void Actor_v0b6();
    virtual void Actor_v0b7();
    virtual void Actor_v0b8();
    virtual void Actor_v0b9();
    virtual void Actor_v0ba();
    virtual void Actor_v0bb();
    virtual void Actor_v0bc();
    virtual void Actor_v0bd();
    virtual void Actor_v0be();
    virtual void Actor_v0bf();
    virtual void Actor_v0c0();
    virtual void Actor_v0c1();
    virtual void Actor_v0c2();
    virtual void Actor_v0c3();
    virtual void Actor_v0c4();
    virtual void Actor_v0c5();
    virtual void Actor_v0c6();
    virtual void Actor_v0c7();
    virtual void Actor_v0c8();
    virtual void Actor_v0c9();
    virtual void Actor_v0ca();
    virtual void Actor_v0cb();
    virtual void Actor_v0cc();
    virtual void Actor_v0cd();
    virtual void Actor_v0ce();
    virtual void Actor_v0cf();
    virtual void Actor_v0d0();
    virtual void Actor_v0d1();
    virtual void Actor_v0d2();
    virtual void Actor_v0d3();
    virtual void Actor_v0d4();
    virtual void Actor_v0d5();
    virtual void Actor_v0d6();
    virtual void Actor_v0d7();
    virtual void Actor_v0d8();
    virtual void Actor_v0d9();
    virtual void Actor_v0da();
    virtual void Actor_v0db();
    virtual void Actor_v0dc();
    virtual void Actor_v0dd();
    virtual void Actor_v0de();
    virtual void Actor_v0df();
    virtual void Actor_v0e0();
    virtual void Actor_v0e1();
    virtual void Actor_v0e2();
    virtual void Actor_v0e3();
    virtual void Actor_v0e4();
    virtual void Actor_v0e5();
    virtual void Actor_v0e6();
    virtual void Actor_v0e7();
    virtual void Actor_v0e8();
    virtual void Actor_v0e9();
    virtual void Actor_v0ea();
    virtual void Actor_v0eb();
    virtual void Actor_v0ec();
    virtual void Actor_v0ed();
    virtual void Actor_v0ee();
    virtual void Actor_v0ef();
    virtual void Actor_v0f0();
    virtual void Actor_v0f1();
    virtual void Actor_v0f2();
    virtual void Actor_v0f3();
    virtual void Actor_v0f4();
    virtual void Actor_v0f5();
    virtual void Actor_v0f6();
    virtual void Actor_v0f7();
    virtual void Actor_v0f8();
    virtual void StandUp();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abSomething);

    bool IsInSittingSleepingState(bool abCheckGetUp);
    void AddFollower(Actor* apFollower, float afDistance);

    char pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess;
};

extern TESObjectREFR* DAT_145aa4388;
extern char DAT_145ac73e1;
extern float DAT_145ac73e4;
extern uint32_t DAT_145ac73e8;
extern uint32_t DAT_145ac73ec;

void AIProcess::CreateFollowforEscort(Actor* apActor, TESPackage* apEscort)
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget)
    {
        Actor* pTarget = sptarget->formType == 0x41 ? (Actor*)(TESObjectREFR*)sptarget : 0;
        if (pTarget != apActor && pTarget && pTarget != DAT_145aa4388)
        {
            if (apActor->IsInSittingSleepingState(false))
                apActor->StandUp();
            TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_FOLLOW);
            pPackage->SetPackType(PTYPE_FOLLOW);
            pPackage->iPackFlags |= 6;
            pPackage->SetPackageLocation(CurrentPackage.pPackage->pPackLoc);
            PackageLocation* pLocation = pPackage->pPackLoc;
            pLocation->SetRadius(apEscort->GetEscortFollowDistance());
            pPackage->SetPackageTarget(CurrentPackage.pPackage->pPackTarget);
            pPackage->iProcedureType = 6;
            pPackage->pPackTarget->SetTargType(PACK_TARG_REFERENCE);
            pPackage->pPackTarget->SetTargReference(apActor);
            PackageTarget* pPackTarget = pPackage->pPackTarget;
            pPackTarget->SetTargValue(apEscort->pPackTarget->GetTargValue());
            pPackage->CopyAllFlags(apEscort);
            AIProcess* pProcess = pTarget->pCurrentProcess;
            pProcess->fHourLastProcessed = DAT_145ac73e4;
            pProcess->fTimeAdjustmentsMade = 0.0f;
            pProcess->iDateLastProcessed = ((DAT_145ac73ec << 4 | DAT_145ac73e8) << 9) | DAT_145ac73e1;
            pProcess->SavePackageToExtraData(pTarget);
            apActor->AddFollower(pTarget, (float)apEscort->GetEscortFollowDistance());
            pTarget->PutCreatedPackage(pPackage, false, true, false);
            pProcess->SetTarget(apActor, BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor));
        }
    }
}
}   // namespace f4m_140e29f90
