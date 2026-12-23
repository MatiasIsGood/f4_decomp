// src/f4staging/f4blk_141270000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>

// @f4 0x14127a3e0
namespace f4m_14127a3e0 {
// src: PC_PDB_2019 0x14127a3e0

// src: PDB 1.10.155
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace BSStringPool { struct Entry; }
class BSFixedString
{
public:
    BSStringPool::Entry* pData;
    BSFixedString(const char* text);
    ~BSFixedString();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void SetAppCulled(bool culled);
};

class ActorValueInfo;
class TESRace;
class TESBoundObject { };
class TESAmmo : public TESBoundObject { };

template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class ActorValue
{
public:
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
};

enum ACTOR_VALUE_MODIFIER { AVM_PERMANENT, AVM_TEMPORARY, AVM_DAMAGE };

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&);
    virtual float GetBaseActorValue(const ActorValueInfo&);
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info) const;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    bool NotifyAnimationGraph(const BSFixedString& eventName) { return NotifyAnimationGraphImpl(eventName); }
    bool SetGraphVariable(const BSFixedString& name, float value);
};

class TESForm
{
public:
    virtual ~TESForm();
    const class TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    unsigned int m_uiRefCount;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual ~TESObjectREFR();
    uint32_t GetInventoryObjectCount(const TESBoundObject* object) const;
};

class Actor : public TESObjectREFR
{
public:
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual TESRace* GetRace();
};

class PlayerCharacter : public Actor
{
public:
    bool IsPipboyLightOn() const;
};

class PowerArmorGeometry;
class TESCamera
{
public:
    virtual ~TESCamera();
    float RotationInput[2];
    NiPoint3 TranslationInput;
    float fZoomInput;
    class NiNode* spCameraRoot;
    class TESCameraState* spCurrentState;
    bool bEnabled;
};
class InputEvent;
class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const InputEvent*);
    uint32_t uiCurrInputTimeCount;
};
struct IdleInputEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};

struct CameraReturnStates
{
    uint32_t capacity;
    union {
        TESCameraState** heap;
        TESCameraState* local[13];
    };
    uint32_t size;
};

class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTEventSink<IdleInputEvent>,
    public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>
{
private:
    friend class PowerArmorGeometry;
    bool QCameraEquals(uint32_t camera) const;
public:
    BSTSingletonSDMOpStaticBuffer<PlayerCamera> singleton;
    uint32_t hCameraTarget;
    CameraReturnStates TempReturnStatesA;
    TESCameraState* CameraStatesA[13];
    uint32_t CameraBodyId;
    class hknpShape* spCameraShape;
    class hknpBSWorld* spPhysicsWorld;
    uint32_t hSavedCollidedActor;
    uint32_t hCollisionIgnoredReference;
    float fWorldFOV, f1stPersonFOV;
    float fFOVAdjustCurrent, fFOVAdjustTarget, fFOVAdjustPerSec, fFOVAnimatorAdjust;
    float fCollisionDistPercent, fCurPlayerVisible;
    NiPoint3 bufferedCameraPos;
    float fHeading;
};

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_SHOW = 1 };

class PowerArmorGeometry;
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
    TESAmmo* GetDefaultBatteryObject();
}
namespace HUDMenuUtils
{
    float CalculatePercentRelativeToAdjustedMaximumValue(const ActorValueInfo& info);
}
namespace PowerArmorHUDUtils
{
    void UpdateModStatusIndicator();
}
namespace InterfaceStrings
{
    const BSFixedString& QPowerArmorHUDMenu();
}
namespace UIUtils
{
    void PlayMenuSound(const char* name);
}
namespace Interface3D
{
    class Renderer
    {
    public:
        void Enable(bool enable);
    };
}

struct PowerArmorLightData
{
    bool LightOn;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& data);
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSTGlobalEvent
{
public:
    virtual ~BSTGlobalEvent();
    BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent> singleton;
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource EventSourceSDMKiller;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>
    {
    public:
        explicit EventSource(KillSDMEventSource*);
        BSTSingletonSDMOpStaticBuffer<EventSource> singleton;
        BSTEventSource<Event> source;
    };
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&AlignedBuffer) T(other.QValue());
            hasValue = true;
        }
    }
    ~BSTOptional() { ClearValue(); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    bool QHasValue() const { return hasValue; }
    void ClearValue()
    {
        if (hasValue) {
            reinterpret_cast<T*>(&AlignedBuffer)->~T();
            hasValue = false;
        }
    }

private:
    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
    bool hasValue;
};

struct LockGuard
{
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct PlayerAmmoCounts { uint32_t ClipAmmo, ReserveAmmo; };
template <class T> class BSTValueEvent { public: typedef T ValueType; };
class PipboyLightEvent : public BSTValueEvent<bool> {};
class PlayerAmmoCountEvent : public BSTValueEvent<PlayerAmmoCounts> {};
class PlayerWeaponReloadEvent : public BSTValueEvent<bool> {};
struct CurrentRadsDisplayMagnitude : BSTValueEvent<float> {};
struct CurrentRadsPercentOfLethal : BSTValueEvent<float> {};
struct CurrentRadiationSourceCount : BSTValueEvent<uint32_t> {};
enum CopyEventDataAction { DO_NOT_CLEAR, CLEAR_EVENT_RECEIVED_FLAG, CLEAR_EVENT_VALUE, CLEAR_FLAG_AND_VALUE };

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> OptionalValue;
        bool EventReceived;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction action)
    {
        LockGuard guard(&DataLock);
        BSTEventValueData result(EventDataStruct);
        if (action & CLEAR_EVENT_RECEIVED_FLAG)
            EventDataStruct.EventReceived = false;
        if (action & CLEAR_EVENT_VALUE)
            EventDataStruct.OptionalValue.ClearValue();
        return result;
    }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
    class BSAnimationGraphManager* spAnimationGraphManager;
    class SimpleAnimationGraphManagerLoadingTask* spLoadingTask;
};
namespace PreloadPowerArmor { struct Event; }
namespace ExitPowerArmor { struct Event; }
class HUDModeType;
class HUDModes
{
public:
    BSTArray<HUDModeType> ValidHUDModesA;
    int ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder, public BSTEventSink<PreloadPowerArmor::Event>,
    public BSTEventSink<ExitPowerArmor::Event>
{
public:
    void UpdatePowerArmorHUD();
    bool GetPowerArmorShouldBeVisible() const;

private:
    void HidePowerArmorGeometry();
    void InitModels();
    void RequestPowerArmorGeometry();
    void UpdateAmmoCount();
    void UpdateRadsMeter();
    void Update(float deltaTime);
    void SetLight(bool on);
    Interface3D::Renderer* GetRenderer(const BSFixedString& name);

    unsigned int uiRefCount;
    BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry> singletonState;
    BSTValueEventSink<PipboyLightEvent> PipboySpotLightEvent;
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloaded;
    BSTValueEventSink<CurrentRadsDisplayMagnitude> RadsCount;
    BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;
    BSTValueEventSink<CurrentRadiationSourceCount> RadiationSourceCount;
    class TESImageSpaceModifier* pPAPipboyEffect;
    NiAVObject* spPADashDials;
    NiAVObject* spPipboyPAGlass;
    NiAVObject* pPADashLightSpot;
    NiAVObject* pPADashLightScope;
    NiAVObject* pPADashLightAux;
    NiAVObject* pPADash;
    NiAVObject* pPlane;
    NiAVObject* pCompass;
    BSTArray<class QueuedModelHandle> Queued3D;
    HUDModes ValidHUDModes;
    float fRadiationSmoother;
    NiAVObject* spdbHUDRain;
    bool bHudRain;
    bool bPrevShouldBeVisible;
    bool bPowerArmorEmergencyLightOn;
    bool bQueueInit;
    bool bPrevIsFirstPerson;
    bool bAmmoDirty;
    bool bInitialized;
};

extern PlayerCharacter* DAT_145aa4388;
extern PlayerCamera* DAT_1458ceb28;
extern UIMessageQueue* DAT_1458d0ac8;
extern PowerArmorGeometry* DAT_145a601b0;
extern BSTGlobalEvent* DAT_1458cec18;
extern char DAT_145adbcd0[];
extern BSTGlobalEvent::EventSource<PowerArmorLightData>* DAT_145adbc50;
extern uint64_t DAT_145b5b6d8;
extern uint64_t DAT_145adb7c0;
extern float DAT_145b5b6d0;
extern float DAT_143806644;
extern float DAT_14372a848;
extern float DAT_14372c510;
extern float DAT_14372c528;
extern float DAT_143806828;
extern uint32_t DAT_143806840;

extern "C" float fmodf(float x, float y);

const BSFixedString& FUN_14127d8e0();  // QPowerArmorRenderer
const BSFixedString& FUN_14127d040();  // QfHUD_CompassDial
const BSFixedString& FUN_14127cec0();  // QfHUD_HPDial
const BSFixedString& FUN_14127cf20();  // QfHUD_PowerDial
const BSFixedString& FUN_14127d0a0();  // QfHUD_MaxPowerDial
const BSFixedString& FUN_14127d100();  // QfHUD_FatigueDial
const BSFixedString& FUN_14127cf80();  // QfHUD_RadioDial
const BSFixedString& FUN_14127d400();  // QfHUD_RadsCounterOnes
const BSFixedString& FUN_14127d3a0();  // QfHUD_RadsCounterTens

void PowerArmorGeometry::UpdatePowerArmorHUD()
{
    bool visible = DAT_145aa4388->GetRace() == PowerArmor::GetPowerArmorRace() && ValidHUDModes.bCanBeVisible;
    bool firstPerson = DAT_1458ceb28->QCameraEquals(0);
    if (bPrevShouldBeVisible != visible || bPrevIsFirstPerson != firstPerson)
    {
        bPrevShouldBeVisible = visible;
        bPrevIsFirstPerson = firstPerson;
        if (visible)
        {
            bQueueInit = true;
        }
        else
        {
            HidePowerArmorGeometry();
            if (bPowerArmorEmergencyLightOn)
            {
                bPowerArmorEmergencyLightOn = false;
                PowerArmorLightData lightData;
                lightData.LightOn = false;
                if (!DAT_145adbc50)
                    DAT_145adbc50 = new (DAT_145adbcd0) BSTGlobalEvent::EventSource<PowerArmorLightData>(
                        &DAT_1458cec18->EventSourceSDMKiller);
                DAT_145adbc50->source.Notify(lightData);
            }
        }
    }

    if (bQueueInit)
    {
        if (spPADashDials && spdbHUDRain && spPipboyPAGlass)
        {
            if (GetPowerArmorShouldBeVisible())
            {
                bool culled = !firstPerson;
                GetRenderer(FUN_14127d8e0())->Enable(false);
                if (pPADash)
                    pPADash->SetAppCulled(culled);
                if (pPlane)
                    pPlane->SetAppCulled(culled);
                spPADashDials->SetAppCulled(false);
                pPADashLightSpot->SetAppCulled(!DAT_145aa4388->IsPipboyLightOn());
                UIMessageQueue* queue = DAT_1458d0ac8;
                queue->AddMessage(InterfaceStrings::QPowerArmorHUDMenu(), UI_MESSAGE_TYPE_SHOW);
                bQueueInit = false;
            }
        }
        else if (!bInitialized)
        {
            RequestPowerArmorGeometry();
        }
        else
        {
            InitModels();
        }
        return;
    }

    PowerArmorGeometry* instance = DAT_145a601b0;
    if (DAT_145aa4388->GetRace() != PowerArmor::GetPowerArmorRace() || !instance->ValidHUDModes.bCanBeVisible)
        return;

    float heading = DAT_143806644 * DAT_1458ceb28->fHeading;
    if (heading > 360.0f)
        heading = fmodf(heading, 360.0f);
    else if (heading < 0.0f)
        heading = fmodf(heading, 360.0f) + 360.0f;
    SetGraphVariable(FUN_14127d040(), 1.0f - heading / 360.0f);

    SetGraphVariable(FUN_14127cec0(), HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH) * 0.01f);
    SetGraphVariable(FUN_14127cf20(), HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(*BSTSingletonImplicit<ActorValue>::QInstance().pACTION_POINTS) * 0.01f);

    PlayerCharacter* radsOwner = DAT_145aa4388;
    float powerDivisor = DAT_14372c510;
    const ActorValueInfo& rads = *BSTSingletonImplicit<ActorValue>::QInstance().pRADS;
    float maxPower = radsOwner->GetActorValue(rads) / powerDivisor;
    if (maxPower > 1.0f)
        maxPower = 1.0f;
    else if (maxPower < 0.0f)
        maxPower = 0.0f;
    SetGraphVariable(FUN_14127d0a0(), 1.0f - maxPower);

    PlayerCharacter* fatigueOwner = DAT_145aa4388;
    float fatigueDivisor = DAT_14372c528;
    const ActorValueInfo& fatigueInfo = *BSTSingletonImplicit<ActorValue>::QInstance().pFATIGUE;
    float fatigue = fatigueOwner->GetActorValue(fatigueInfo) / fatigueDivisor;
    if (fatigue > 1.0f)
        fatigue = 1.0f;
    else if (fatigue < 0.0f)
        fatigue = 0.0f;
    SetGraphVariable(FUN_14127d100(), 1.0f - fatigue);

    const ActorValueInfo& battery = *BSTSingletonImplicit<ActorValue>::QInstance().pPOWER_ARMOR_BATTERY;
    float current = DAT_145aa4388->GetActorValue(battery);
    float available = [](PlayerCharacter* owner, const ActorValueInfo& info) { return owner->GetActorValue(info) - owner->GetModifier(AVM_DAMAGE, info); }(DAT_145aa4388, battery);
    float capacity = DAT_14372a848;
    SetGraphVariable(FUN_14127cf80(), current / capacity);
    float level = available / capacity;

    if (level < DAT_143806828 && DAT_145b5b6d8 - DAT_145adb7c0 > DAT_143806840)
    {
        SetLight(true);
        DAT_145adb7c0 = DAT_145b5b6d8;
        PowerArmorGeometry* geometry = DAT_145a601b0;
        geometry->NotifyAnimationGraph(BSFixedString("PADashLightOn"));
        UIUtils::PlayMenuSound("UIPowerArmorBatteryLevelLowLightFlash");
    }
    else if (level >= DAT_143806828)
    {
        SetLight(false);
    }

    auto pipboyLightEvent = PipboySpotLightEvent.CopyEventData(CLEAR_FLAG_AND_VALUE);
    if (pipboyLightEvent.EventReceived)
    {
        bool on = pipboyLightEvent.OptionalValue.QHasValue() && pipboyLightEvent.OptionalValue.QValue();
        NiAVObject* spot = DAT_145a601b0->pPADashLightSpot;
        if (spot)
            spot->SetAppCulled(!on);
    }

    PlayerCharacter* inventoryOwner = DAT_145aa4388;
    uint32_t count = inventoryOwner->GetInventoryObjectCount(PowerArmor::GetDefaultBatteryObject());
    if (count == 0)
    {
        SetGraphVariable(FUN_14127d400(), 0.0f);
        SetGraphVariable(FUN_14127d3a0(), 0.0f);
    }
    else if (count > 99)
    {
        SetGraphVariable(FUN_14127d400(), 0.9f);
        SetGraphVariable(FUN_14127d3a0(), 0.9f);
    }
    else
    {
        SetGraphVariable(FUN_14127d400(), (float)(count % 10) * 0.1f);
        SetGraphVariable(FUN_14127d3a0(), (float)((count / 10 * 10) % 100) * 0.01f);
    }

    UpdateAmmoCount();
    PowerArmorHUDUtils::UpdateModStatusIndicator();
    UpdateRadsMeter();
    Update(DAT_145b5b6d0);
}
}   // namespace f4m_14127a3e0
