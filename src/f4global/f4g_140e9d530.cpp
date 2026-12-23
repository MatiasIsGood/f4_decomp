#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorValue.h"
#include "NiPoint2.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>

#define VPAD(n) virtual void VirtualPad##n();

class BGSAction;
class BSInputEnableManager;
class BSSoundHandle;
class ExtraDataList;
class NiAVObject;
class PlayerCamera;
class SubtitleManager;
class TESIdleForm;
class TESTopic;
class TESTopicInfo;
class UI;
class VATS;
class bhkRagdollPenetrationUtil;
class hkVector4f;
class hknpBSMouseSpringAction;
template <class T> class hkRefPtr;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

enum PLAYER_ACTION {};

// Restore the thread's previous allocation context on every exit.
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~BSMemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    unsigned int uiPrevious;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(T* apObject) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other) { return *this = other.m_pObject; }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    void reset() {
        if (m_pObject) {
            NiPointer<T> previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T* pobject = pPtr;
        if (pobject && _InterlockedDecrement(reinterpret_cast<long*>(&pobject->uiRefCount)) == 0)
            delete pobject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class NiAVObject : public NiRefObject {};

class bhkRagdollPenetrationUtil {
public:
    virtual ~bhkRagdollPenetrationUtil();
    unsigned int uiRefCount;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    unsigned int uiRefCount;
};

class TESBoundObject : public TESForm {};

class TESObjectWEAP : public TESBoundObject {
public:
    struct InstanceData : public TBO_InstanceData {};
    char components[0x2cf - sizeof(TESBoundObject)];
    signed char eWeaponType;   // WeaponData.eType (0x198 + 0x137)
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* GetInstanceData() const {
        return static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    }
};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { Immediate = 0, Queued = 1, Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

public:
    virtual ~ActionInput();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager : public TESForm {
public:
    BGSAction* pObjectArray[394];
};

class bhkCharacterController {
public:
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7) VPAD(8) VPAD(9) VPAD(10) VPAD(11)
    VPAD(12) VPAD(13) VPAD(14) VPAD(15) VPAD(16) VPAD(17) VPAD(18) VPAD(19) VPAD(20) VPAD(21) VPAD(22) VPAD(23)
    VPAD(24) VPAD(25) VPAD(26) VPAD(27) VPAD(28) VPAD(29) VPAD(30) VPAD(31) VPAD(32) VPAD(33) VPAD(34) VPAD(35)
    VPAD(36) VPAD(37) VPAD(38) VPAD(39) VPAD(40) VPAD(41) VPAD(42) VPAD(43) VPAD(44) VPAD(45) VPAD(46) VPAD(47)
    VPAD(48) VPAD(49) VPAD(50) VPAD(51) VPAD(52) VPAD(53) VPAD(54) VPAD(55) VPAD(56) VPAD(57)
    virtual void SetLinearVelocityImpl(const hkVector4f& arVelocity);   // slot 58 (+0x1d0)
    unsigned int uiRefCount;
    NiAVObject* p3D;   // +0x10
};
extern const hkVector4f DAT_143828470;   // the zero vector of the Havok constant table

class PlayerCharacter : public Actor {
public:
    VPAD(74) VPAD(75) VPAD(76) VPAD(77) VPAD(78) VPAD(79) VPAD(80)
    virtual void UpdateSoundCallBack(bool abEndSceneAction);   // slot 81 (+0x288)
    VPAD(82) VPAD(83) VPAD(84) VPAD(85) VPAD(86) VPAD(87) VPAD(88) VPAD(89) VPAD(90) VPAD(91) VPAD(92) VPAD(93)
    VPAD(94) VPAD(95) VPAD(96) VPAD(97) VPAD(98) VPAD(99) VPAD(100) VPAD(101) VPAD(102) VPAD(103) VPAD(104) VPAD(105)
    VPAD(106) VPAD(107) VPAD(108) VPAD(109) VPAD(110) VPAD(111) VPAD(112) VPAD(113) VPAD(114) VPAD(115) VPAD(116) VPAD(117)
    VPAD(118) VPAD(119) VPAD(120) VPAD(121) VPAD(122) VPAD(123) VPAD(124) VPAD(125) VPAD(126) VPAD(127) VPAD(128) VPAD(129)
    VPAD(130) VPAD(131) VPAD(132) VPAD(133) VPAD(134) VPAD(135) VPAD(136) VPAD(137) VPAD(138)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)
    VPAD(140) VPAD(141)
    virtual bool Is3rdPersonVisible() const;   // slot 142 (+0x470)
    VPAD(143) VPAD(144) VPAD(145) VPAD(146) VPAD(147) VPAD(148) VPAD(149) VPAD(150) VPAD(151) VPAD(152) VPAD(153) VPAD(154)
    VPAD(155) VPAD(156) VPAD(157) VPAD(158) VPAD(159) VPAD(160) VPAD(161) VPAD(162) VPAD(163) VPAD(164) VPAD(165) VPAD(166)
    VPAD(167) VPAD(168) VPAD(169) VPAD(170) VPAD(171) VPAD(172) VPAD(173) VPAD(174) VPAD(175) VPAD(176) VPAD(177) VPAD(178)
    VPAD(179) VPAD(180) VPAD(181) VPAD(182) VPAD(183) VPAD(184) VPAD(185) VPAD(186) VPAD(187) VPAD(188) VPAD(189) VPAD(190)
    VPAD(191)
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
    VPAD(193) VPAD(194) VPAD(195) VPAD(196) VPAD(197) VPAD(198) VPAD(199) VPAD(200) VPAD(201)
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdateCharController);   // slot 202 (+0x650)
    VPAD(203) VPAD(204) VPAD(205) VPAD(206)
    virtual void Update(float afDelta);   // slot 207 (+0x678)
    VPAD(208) VPAD(209) VPAD(210) VPAD(211) VPAD(212) VPAD(213) VPAD(214) VPAD(215) VPAD(216) VPAD(217) VPAD(218) VPAD(219)
    VPAD(220) VPAD(221) VPAD(222) VPAD(223) VPAD(224) VPAD(225) VPAD(226) VPAD(227) VPAD(228) VPAD(229) VPAD(230) VPAD(231)
    VPAD(232) VPAD(233) VPAD(234) VPAD(235) VPAD(236) VPAD(237) VPAD(238) VPAD(239) VPAD(240) VPAD(241) VPAD(242) VPAD(243)
    VPAD(244) VPAD(245) VPAD(246) VPAD(247) VPAD(248) VPAD(249) VPAD(250) VPAD(251) VPAD(252) VPAD(253) VPAD(254) VPAD(255)
    VPAD(256) VPAD(257) VPAD(258) VPAD(259) VPAD(260) VPAD(261) VPAD(262) VPAD(263) VPAD(264) VPAD(265) VPAD(266) VPAD(267)
    VPAD(268) VPAD(269) VPAD(270) VPAD(271) VPAD(272) VPAD(273) VPAD(274) VPAD(275) VPAD(276) VPAD(277) VPAD(278) VPAD(279)
    VPAD(280) VPAD(281) VPAD(282) VPAD(283) VPAD(284) VPAD(285) VPAD(286) VPAD(287) VPAD(288) VPAD(289) VPAD(290) VPAD(291)
    VPAD(292) VPAD(293) VPAD(294) VPAD(295) VPAD(296) VPAD(297) VPAD(298) VPAD(299) VPAD(300)
    virtual void ProcessTracking(float afDelta, NiAVObject* apObj3D);   // slot 301 (+0x968)

    void UpdateHighSpeedLoadingFlag();
    bool UpdateDialogueMenuFOV(bool abClose);
    TESObjectREFR* GetBumpedRef();
    void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject);
    void RemovePlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject);
    bool IsStandingOnFurniture();
    void ReturnToLastKnownGoodPosition(bool abPositionPlayer);
    bool TryDialogueCamera(bool abForceResume, bool abPlayerIsSpeaker);
    void UpdateDialogueRotation();
    void DestroyMouseSprings();
    void UpdateCamera();
    void CheckPlayerGreetFlag();
    void HavokActivateDroppedReference();
    void PlayerSleep();
    void CheckBorderRegion();
    void UpdateMouseSprings();
    void ShowStealthMeter(float afDelta);
    void CheckOverEncumbered(bool abInventoryChange);
    void UpdateCover(float afDelta);
    void UpdateLastKnownGoodNavmeshPosition();
    BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd00(BGSEquipIndex aEquipIndex) const;   // Actor::GetCurrentWeapon

protected:
    void UpdatePlayerActions();
    void PreloadLinkedAreas();
    void UpdateControllerSprint();
    void UpdateWhenAIControlledOrDead(float afDelta);

public:
    char playerData0[0xa1c - sizeof(Actor)];
    AITimeStamp UsingTeleportDoorTimeStamp;   // 0xa1c
    char playerData1[0xa58 - 0xa20];
    ObjectRefHandle hForceActivateRef;   // 0xa58
    ObjectRefHandle hLoopingActivateRef;   // 0xa5c
    unsigned int uiDialogueCameraLastSceneID;   // 0xa60
    struct PlayerActionObject {
        float fTimer;
        ObjectRefHandle hRefObj;
        int eNext;
    } PlayerActionObjectsA[15];   // 0xa64
    char playerData2[0xb38 - 0xb18];
    BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator> GrabSpringA;   // 0xb38
    char playerData3[0xb94 - 0xb50];
    float fGreetTimer;   // 0xb94
    char playerData4[0xba0 - 0xb98];
    float fAutoReloadTimer;   // 0xba0
    char playerData5[0xc48 - 0xba4];
    float fDropAngleMod;   // 0xc48
    float fLastDropAngleMod;   // 0xc4c
    char playerData6[0xc70 - 0xc50];
    NiPointer<NiAVObject> spTargeted3D;   // 0xc70
    char playerData7[0xcb8 - 0xc78];
    float fYieldTimer;   // 0xcb8
    float fChaseTimer;   // 0xcbc
    float fDrawSheatheSafetyTimer;   // 0xcc0
    char playerData8[0xce8 - 0xcc4];
    int eGrabType;   // 0xce8
    char playerData9[0xd68 - 0xcec];
    ObjectRefHandle hWorkstationBeingLeft;   // 0xd68
    ActorHandle hActorLeavingWorkstation;   // 0xd6c
    char playerData10[0xdfc - 0xd70];
    bool bInsideMemoryHUDMode : 1;   // 0xdfc
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;   // 0xdfd
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;   // 0xdfe
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
};
#undef VPAD

extern PlayerCharacter* DAT_145aa4388;   // the player

// Actor stores its flag word in the byte array m_uFlags.
inline unsigned int& ActorFlags(Actor* apActor) { return *reinterpret_cast<unsigned int*>(apActor->m_uFlags); }

// The two unnamed virtual slots return a state and a boolean, respectively.
inline int DoGetSitSleepState(const ActorState* apState) {
    typedef int (*Fn)(const ActorState*);
    return (*reinterpret_cast<Fn* const*>(apState))[36](apState);
}
inline bool IsInvulnerable(const MagicTarget* apTarget) {
    typedef bool (*Fn)(const MagicTarget*);
    return (*reinterpret_cast<Fn* const*>(apTarget))[4](apTarget);
}
// ActorState adds DoGetSprinting after the unnamed base slots. Dispatch by
// index to keep the observed calls in slots 33 and 34.
inline bool SetWeaponMagicDrawn(ActorState* apState, bool abTF) {
    typedef bool (*Fn)(ActorState*, bool);
    return (*reinterpret_cast<Fn* const*>(apState))[33](apState, abTF);
}
inline bool SetWeaponState(ActorState* apState, WEAPON_STATE aeState) {
    typedef bool (*Fn)(ActorState*, WEAPON_STATE);
    return (*reinterpret_cast<Fn* const*>(apState))[34](apState, aeState);
}
// ActorValueOwner::GetActorValue through the base pointer (the game calls it through the ActorValueOwner subobject).
inline float GetAV(const ActorValueOwner* apOwner, const ActorValueInfo& arInfo) { return apOwner->GetActorValue(arInfo); }

// Both handle results use a hidden return pointer after the process pointer.
class AIProcessCalls {
public:
    ObjectRefHandle FUN_140e753a0() const;   // AIProcess::GetOccupiedFurniture
    ObjectRefHandle FUN_140e45d60() const;   // AIProcess::GetCurrentHeadTrackTarget
};
inline const AIProcessCalls* Calls(const AIProcess* apProcess) { return reinterpret_cast<const AIProcessCalls*>(apProcess); }

// The equipped item visitor forwards its captures through two nested closures.
struct MuzzleFlashUpdateClosure {
    float* pfDelta;
    PlayerCharacter* pPlayer;
};
struct EquippedItemClosure {
    MuzzleFlashUpdateClosure* pFunctor;
};
struct lambda_65b6c220d309e753342ba8b46d6d2240 {
    EquippedItemClosure* pFunctor;
};
extern int FUN_140ecf7d0(const AIProcess* self, unsigned char aeFormType, const lambda_65b6c220d309e753342ba8b46d6d2240& arFunctor);

extern NiPoint2 DAT_145c08fd8;   // NiPoint2::ZERO
struct PlayerControlsData {
    char pad[0x44];
    NiPoint2 MoveInput;   // +0x44
};
extern PlayerControlsData* DAT_1459da218;   // PlayerControls

struct MenuTopicManagerData {
    char pad[0x14];
    ObjectRefHandle hSpeaker;   // +0x14
    char pad2[0x4c - 0x18];
    bool bIsInDialogue;   // +0x4c
    char pad3[0x51 - 0x4d];
    bool bDialogueMenuOpen;   // +0x51
};
extern MenuTopicManagerData* DAT_1458ceb30;   // MenuTopicManager
struct PlayerCameraData {
    char pad[0x1a5];
    bool bBowZoom;   // +0x1a5
};
extern PlayerCameraData* DAT_1458ceb28;   // PlayerCamera
extern BSInputEnableManager* DAT_1458d0780;
extern VATS* DAT_1458e2a30;
extern SubtitleManager* DAT_1458d0ae0;
extern UI* DAT_1458d0898;
extern bool DAT_1458d08b0;
extern unsigned int DAT_145ac7bac;

class BSTimer {
public:
    long long iHighPrecisionInitTime;
    float fClamp, fClampRemainder;
    float fDelta;
    float fRealTimeDelta;
};
extern BSTimer DAT_145b5b6c0;
extern float DAT_145ac7a08;   // current game time stamp
extern float DAT_1438457d4;   // the time scale divisor (1.0)
inline float GetRealFrameDelta() { return DAT_145b5b6c0.fRealTimeDelta; }
inline float GetFrameDelta() { return DAT_145b5b6c0.fDelta; }
inline UI* GetUI() { return DAT_1458d0898; }   // UI::GetSingleton
extern BGSEquipIndex DAT_1458e2998;
extern BGSEquipIndex DAT_1436e000c;
extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the null handle
extern BSFixedString DAT_1458d50d0;   // the bow zoom graph variable

extern SettingT<GameSettingCollection> iSoundLevelLoud;
extern SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult;
extern SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay;
extern SettingT<INISettingCollection> fPlayerAutoReloadDelaySec;
extern SettingT<INISettingCollection> bDisablePlayerCollision;

extern void FUN_140d71e60(Actor* self);   // Actor::CalculateEssentialProtected
extern TESObjectREFR* FUN_140408580(NiAVObject* apAVObjectIn);   // TESObjectREFR::FindReferenceFor3D
extern void FUN_140e3c9c0(AIProcess* self, Actor* apActor, bool abQueueUpdate);   // AIProcess::Update3dModel
extern bhkCharacterController* FUN_140d73a00(const Actor* self);   // Actor::GetCharController
extern bhkCharacterController* FUN_141d9a930(const bhkCharacterController* self);   // GetBumpedCharacterController
extern void FUN_140da6df0(Actor* self, int aiValue);   // Actor::SetActionSoundValue
extern void FUN_140e76a60(AIProcess* self, Actor* apActor, bool abIgnoreTorch);   // AIProcess::CalculateLightValue
extern bool FUN_140024370(const Actor* self);   // Actor::IsOnMount
extern bool FUN_14040c6d0(const TESObjectREFR* self);   // TESObjectREFR::IsActivationBlocked
extern bool FUN_141b20ce0(const BSInputEnableManager* self, unsigned int auiUserEventFlags);   // UserEventEnabled
extern bool FUN_14040c750(TESObjectREFR* self, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aiCount,
                          bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);   // TESObjectREFR::ActivateRef
extern void FUN_140d82700(Actor* self, TESObjectREFR* apWorkstation);   // Actor::InitiateLeaveWorkstationPackage
extern ObjectRefHandle FUN_14000a8a0(TESObjectREFR* apPtr);   // CreateHandle
extern bool FUN_140d73bd0(const Actor* self, BSTSmartPointer<bhkRagdollPenetrationUtil>& arRagdollPen);
extern void FUN_141db5aa0(bhkRagdollPenetrationUtil* self);   // bhkRagdollPenetrationUtil::Update
extern void FUN_140fe23e0(VATS* self);   // VATS::Update
extern bool FUN_140e00a20(const Actor* self, BGSEquipIndex aEquipIndex);   // Actor::IsAttacking
extern float FUN_14034caa0();   // TESObjectWEAP::QDefaultFOVMult
extern float FUN_14034c8d0(const TESObjectWEAP* self, const TESObjectWEAP::InstanceData* apData);   // GetIronSightFOV
extern bool FUN_140560d00(int aeEntryPoint, Actor* apPerkOwner, ...);   // BGSEntryPoint::HandleEntryPoint
extern bool FUN_14081d410(IAnimationGraphManagerHolder* self, const BSFixedString& arVariable, float afValue);
extern void FUN_1412b33e0(SubtitleManager* self);   // SubtitleManager::UpdateSubtitles
extern int FUN_140e44ad0(const AIProcess* self);   // AIProcess::GetFadeState
extern bool FUN_140e44cd0(AIProcess* self, Actor* apActor, float afFadeDuration);   // AIProcess::FadeUpdate
extern void FUN_140d7b020(Actor* self, float afDelta);   // Actor::Update
extern void FUN_140e35ef0(AIProcess* self, Actor* apActor);   // AIProcess::UpdateHoldFaceTimer
extern void FUN_140e2a670(AIProcess* self, Actor& arActor);   // AIProcess::ClearCurrentPackage
extern TESPackage* FUN_140e72bb0(AIProcess* self);   // AIProcess::GetRunOncePackage
extern void FUN_140e72c50(AIProcess* self, Actor& arActor);   // AIProcess::ClearRunOncePackage
extern bool FUN_140e3b300(const AIProcess* self);   // AIProcess::GetGreetingFlag
extern bool FUN_140e390b0(const AIProcess* self);   // AIProcess::IsPCapLineFired
extern bool FUN_140e2aaa0(AIProcess* self, Actor* apActor, TESTopic* apGreetTopic, TESTopicInfo* apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);   // AIProcess::ProcessGreet
extern void FUN_140da9af0(Actor* self, bool abForce);   // Actor::UpdateVoiceTimer
extern bool FUN_140e3ab10(const AIProcess* self);   // AIProcess::GetGreetingsQueued
extern void FUN_140e3a9c0(AIProcess* self, Actor* apActor);   // AIProcess::PlayQueuedGreeting
extern const BSSoundHandle& FUN_140e3cb10(const AIProcess* self, int aeType);   // AIProcess::GetSoundHandle
// The validity test uses only the low byte returned by GetSoundType.
extern bool FUN_141ac81f0(const BSSoundHandle* self);
extern bool FUN_141ac8150(const BSSoundHandle* self);   // BSSoundHandle::IsPlaying
extern void FUN_140e465d0(AIProcess* self, Actor* apOwner);   // AIProcess::UpdateDetection
extern void FUN_140e47140(AIProcess* self, const ActorValueInfo& arInfo, float afValue);   // AIProcess::SetRegenDelay
extern void FUN_140094a10(ExtraDataList* self);   // ExtraDataList::RemoveTrespassPackage
extern void FUN_140e73f80(AIProcess* self, Actor& arActor);   // AIProcess::UpdateKnockState
extern void FUN_1403edee0(TESObjectREFR* self, bool abNoCollide);   // TESObjectREFR::SetNoCollision
extern bool FUN_1403edf10(const TESObjectREFR* self);   // TESObjectREFR::GetNoCollision
extern void FUN_141d985e0(bhkCharacterController* self, const NiPoint3& arPos);   // SetPosition
extern void FUN_141b63170(unsigned int auiStage);   // BSThreadStagesManager::SetThreadStage
extern void FUN_1403c2470(TESObjectCELL* self, TESObjectREFR* apRef, bool aForceRoomTest, bool aMultipleRoomTest);
extern void FUN_1403c10f0(const NiPoint3& aWorldCoord, TESObjectCELL* apParentCell);   // UpdateSeenDataForPlayerLoc
extern void FUN_140e38070(AIProcess* self);   // AIProcess::CheckForExpiredDetectionEvent
extern bool FUN_1400243e0(const Actor* self);   // Actor::IsSneaking
extern bool FUN_14124e7f0(const PlayerCamera* self, unsigned int auiState);   // PlayerCamera::QCameraEquals
extern void FUN_140e452b0(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);   // SetScriptHeadTrackTarget
extern int FUN_140e45df0(const AIProcess* self);   // AIProcess::GetCurrentHeadTrackType
// Only the low byte of the return value is tested here.
extern bool FUN_140e3c5b0(const AIProcess* self);
extern void FUN_140e3c5f0(AIProcess* self, Actor& arActor);   // AIProcess::DisableLookAt
extern float FUN_140fe3ab0(const VATS* self);   // VATS::GetPlayerUpdateMult
extern const BSFixedString& FUN_14204bc10();   // InterfaceStrings::QPauseMenu
extern bool FUN_142042160(UI* self, const BSFixedString& aMenuName);   // UI::GetMenuOpen
extern bool FUN_1409e6e10();   // BuildABot::QEnabled
extern const BSFixedString& FUN_140bedb80();   // InterfaceStrings::QRobotModMenu
extern void FUN_1409e79a0();   // BuildABot::Update
extern bool FUN_140023f30(const ExtraDataList* self, unsigned char acType);   // ExtraDataList::HasExtra
extern void FUN_1409d0050(Actor& arWearer, float afDelta);   // PowerArmor::Update
extern void FUN_140ec3d70();   // PerkUtilities::UpdateHighlightedObjects
extern void FUN_1403f7650(TESObjectREFR* self);   // TESObjectREFR::ReenableInputForPlayer

static inline BGSDefaultObjectManager& GetDefaultObjects() { return BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance(); }
static inline NiPointer<TESObjectREFR> ResolveReference(const ObjectRefHandle &handle) {
    NiPointer<TESObjectREFR> ref;
    FUN_14000ac90(handle, ref);
    return ref;
}

// src: PC_PDB_2019 0x140e9d530
void PlayerCharacter::Update(float afDelta) {
    BSMemoryContextScope kMemoryContext(0x66);
    UpdateHighSpeedLoadingFlag();
    if (!DAT_1458ceb30->bDialogueMenuOpen)
        DAT_145aa4388->UpdateDialogueMenuFOV(true);
    FUN_140d71e60(this);
    DAT_145ac7bac = 0;
    {
        NiPointer<TESObjectREFR> spTargetedRef(FUN_140408580(spTargeted3D));
        spTargeted3D = 0;
        fDropAngleMod = 0.0f;
        fLastDropAngleMod = 0.0f;
        FUN_140e3c9c0(pCurrentProcess, this, true);
    }
    if (GetBumpedRef())
        AddPlayerAction(PLAYER_ACTION(6), GetBumpedRef());
    bhkCharacterController* pController = FUN_140d73a00(this);
    if (pController) {
        bhkCharacterController* pBumped = FUN_141d9a930(pController);
        if (pBumped) {
            Actor* pBumpedActor = 0;
            {
                NiPointer<TESObjectREFR> spBumpedRef(FUN_140408580(pBumped->p3D));
                if (spBumpedRef)
                    pBumpedActor = spBumpedRef->cFormType == 0x41 ? static_cast<Actor*>(spBumpedRef.m_pObject) : 0;
            }
            if (pBumpedActor && !(bool)((ActorFlags(pBumpedActor) >> 26) & 1) && fTimeronAction <= 0.0f)
                FUN_140da6df0(this, iSoundLevelLoud.uValue.i);
        }
    }
    UpdatePlayerActions();
    FUN_140e76a60(pCurrentProcess, this, false);
    if (IsStandingOnFurniture() && DoGetSitSleepState(this) == 0) {
        if (PlayerActionObjectsA[7].eNext == 0x10)
            AddPlayerAction(PLAYER_ACTION(7), 0);
    } else {
        RemovePlayerAction(PLAYER_ACTION(7), 0);
    }
    if (!FUN_140024370(this) && DoGetSitSleepState(this) == 3) {
        NiPointer<TESObjectREFR> spcurrFurniture = ResolveReference(Calls(pCurrentProcess)->FUN_140e753a0());
        if (spcurrFurniture) {
            if ((DAT_145c08fd8.x != DAT_1459da218->MoveInput.x || DAT_145c08fd8.y != DAT_1459da218->MoveInput.y) &&
                spcurrFurniture->data.pObjectReference->cFormType != 0x37 && !FUN_14040c6d0(this) &&
                FUN_141b20ce0(DAT_1458d0780, 4)) {
                spcurrFurniture->AddChange(0x80000000);
                FUN_14040c750(spcurrFurniture, this, 0, 1, false, false, false);
            }
        }
    }
    {
        NiPointer<Actor> spworkstationActor;
        FUN_140023740(hActorLeavingWorkstation, spworkstationActor);
        if (spworkstationActor && DoGetSitSleepState(spworkstationActor) == 0) {
            NiPointer<TESObjectREFR> spworkstation;
            FUN_14000ab60(hWorkstationBeingLeft, spworkstation);
            FUN_140d82700(spworkstationActor, spworkstation);
            hActorLeavingWorkstation.iBits = DAT_1438cce04.iBits;
            hWorkstationBeingLeft.iBits = DAT_1438cce04.iBits;
        }
        if (bReturnToLastKnownGoodPosition) {
            bReturnToLastKnownGoodPosition = false;
            ReturnToLastKnownGoodPosition(true);
            return;
        }
        NiPointer<TESObjectREFR> spforce;
        ObjectRefHandle hForce = hForceActivateRef;
        FUN_14000ac90(hForce, spforce);
        if (spforce) {
            if (!nLifeState)
                FUN_14040c750(spforce, this, 0, 1, false, false, false);
            // Copy the temporary handle before leaving this scope.
            ObjectRefHandle hNull = FUN_14000a8a0(0);
            hForceActivateRef = hNull;
            return;
        }
        BSTSmartPointer<bhkRagdollPenetrationUtil> spragdollPenUtil;
        if (FUN_140d73bd0(this, spragdollPenUtil))
            FUN_141db5aa0(spragdollPenUtil.pPtr);
        FUN_140fe23e0(DAT_1458e2a30);
        TryDialogueCamera(false, false);
        UpdateDialogueRotation();
        BGSObjectInstanceT<TESObjectWEAP> weapon = FUN_140dffd00(DAT_1458e2998);
        if (weapon.pObject && weapon.GetObject()->eWeaponType == 7 && FUN_140e00a20(this, DAT_1436e000c)) {
            float fbowZoom = FUN_14034caa0();
            if (DAT_1458ceb28->bBowZoom) {
                fbowZoom = FUN_14034c8d0(weapon.GetObject(), weapon.GetInstanceData());
                FUN_140560d00(0x14, this, &weapon, &fbowZoom);
            }
            FUN_14081d410(this, DAT_1458d50d0, fbowZoom);
        }
        FUN_1412b33e0(DAT_1458d0ae0);
        if (FUN_140e44ad0(pCurrentProcess) && FUN_140e44cd0(pCurrentProcess, this, 0.0f)) {
            if (GrabSpringA.size)
                DestroyMouseSprings();
            FUN_140d7b020(this, afDelta);
            UpdateCamera();
            return;
        }
        if (bAiControlledFromPos || bAiControlledToPos || bAiControlledPackage || IsDead(false)) {
            UpdateWhenAIControlledOrDead(afDelta);
            return;
        }
        FUN_140e35ef0(pCurrentProcess, this);
        if (DAT_145aa4388->pCurrentProcess->CurrentPackage.pPackage)
            FUN_140e2a670(pCurrentProcess, *DAT_145aa4388);
        if (FUN_140e72bb0(pCurrentProcess))
            FUN_140e72c50(pCurrentProcess, *DAT_145aa4388);
        if (FUN_140e3b300(pCurrentProcess)) {
            if (!FUN_140e390b0(pCurrentProcess))
                FUN_140e2aaa0(pCurrentProcess, this, 0, 0, false, false, true, false);
            FUN_140da9af0(this, false);
            UpdateSoundCallBack(true);
        } else if (FUN_140e3ab10(pCurrentProcess)) {
            FUN_140e3a9c0(pCurrentProcess, DAT_145aa4388);
            UpdateSoundCallBack(true);
            FUN_140da9af0(this, false);
        } else {
            ActorFlags(this) &= ~0x1000000u;
            if (fVoiceTimer > 0.0f) {
                if (!FUN_141ac81f0(&FUN_140e3cb10(pCurrentProcess, 0)) || !FUN_141ac8150(&FUN_140e3cb10(pCurrentProcess, 0)))
                    fVoiceTimer = 0.0f;
            }
        }
        FUN_140e465d0(pCurrentProcess, this);
        if (bGreetingPlayer)
            fGreetTimer += DAT_145b5b6c0.fDelta;
        CheckPlayerGreetFlag();
        const NiPoint3& kPosition = data.Location;
        NiPoint3 kOldPosition = kPosition;
        HavokActivateDroppedReference();
        if (DAT_1458ceb28->bBowZoom && !IsInvulnerable(this)) {
            float fActionPoints = GetAV(this, *ActorValue::QInstance().pACTION_POINTS);
            float fdrainMult = fBowZoomActionPointsDrainMult.uValue.f;
            FUN_140560d00(0x1b, this, &weapon, &fdrainMult);

            float fTimeScale = DAT_1438457d4;
            const ActorValueInfo* pActionPoints = ActorValue::QInstance().pACTION_POINTS;
            ModActorValue(ACTOR_VALUE_MODIFIER(2), *pActionPoints, -(afDelta / fTimeScale * fdrainMult));
            if (fActionPoints > 0.0f && !(GetAV(this, *ActorValue::QInstance().pACTION_POINTS) > 0.0f)) {
                float fRegenDelay = fBowZoomActionPointsRegenDelay.uValue.f;
                FUN_140e47140(pCurrentProcess, *ActorValue::QInstance().pACTION_POINTS, fRegenDelay);
                bWantBlocking = false;
            }
        }
        if (!(bool)((uiFlags >> 12) & 1))
            FUN_140094a10(spExtraList.pPtr);
        FUN_140e73f80(pCurrentProcess, *this);
        if (bIsSleeping)
            PlayerSleep();
        if (DAT_1458d08b0 || bDisablePlayerCollision.uValue.b) {
            if (!FUN_1403edf10(this)) {
                bhkCharacterController* pCharController = FUN_140d73a00(this);
                if (pCharController) {
                    FUN_141d985e0(pCharController, kPosition);
                    pCharController->SetLinearVelocityImpl(DAT_143828470);
                }
                FUN_1403edee0(this, true);
            }
            NiPoint3 kNewPosition(kOldPosition.x, kOldPosition.y, (kPosition.z - kOldPosition.z) * afDelta + kOldPosition.z);
            SetPosition(kNewPosition, true);
        } else {
            FUN_1403edee0(this, false);
        }
    }
    FUN_140d7b020(this, afDelta);
    CheckBorderRegion();
    FUN_141b63170(0);
    UpdateCamera();
    if (eGrabType == 1 && GrabSpringA.size)
        UpdateMouseSprings();
    PreloadLinkedAreas();
    FUN_1403c2470(pParentCell, this, true, false);
    MuzzleFlashUpdateClosure kUpdate = {&afDelta, this};
    EquippedItemClosure kForward = {&kUpdate};
    lambda_65b6c220d309e753342ba8b46d6d2240 kForEach = {&kForward};
    FUN_140ecf7d0(pCurrentProcess, 0x2b, kForEach);
    FUN_1403c10f0(data.Location, pParentCell);
    FUN_140e38070(pCurrentProcess);
    if (FUN_1400243e0(this))
        ShowStealthMeter(afDelta);
    CheckOverEncumbered(false);
    {
        ObjectRefHandle hspeaker = DAT_1458ceb30->hSpeaker;
        if (FUN_14124e7f0(reinterpret_cast<const PlayerCamera*>(DAT_1458ceb28), 0) && DAT_1458ceb30->bIsInDialogue &&
            hspeaker.iBits != DAT_1438cce04.iBits && hspeaker.iBits != Calls(pCurrentProcess)->FUN_140e45d60().iBits) {
            NiPointer<TESObjectREFR> spspeaker;
            FUN_14000ab60(hspeaker, spspeaker);
            if (spspeaker) {
                FUN_140e452b0(pCurrentProcess, this, spspeaker);
                ProcessTracking(afDelta, Get3D(false));
            }
        } else if (Is3rdPersonVisible() || FUN_140e45df0(pCurrentProcess) >= 3) {
            ProcessTracking(afDelta, 0);
        } else if (pCurrentProcess && FUN_140e3c5b0(pCurrentProcess)) {
            FUN_140e3c5f0(pCurrentProcess, *this);
        }
    }
    if (fYieldTimer > 0.0f) {
        fYieldTimer -= afDelta;
        fYieldTimer = fYieldTimer > 0.0f ? fYieldTimer : 0.0f;
    }
    if (fDrawSheatheSafetyTimer > 0.0f) {
        fDrawSheatheSafetyTimer -= FUN_140fe3ab0(DAT_1458e2a30) * GetFrameDelta();
        if (!(fDrawSheatheSafetyTimer > 0.0f)) {
            ::SetWeaponState(this, WEAPON_STATE(3));
            BGSDefaultObjectManager& rDefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            TESActionData actionData(ActionInput::Queued, this, rDefaults.pObjectArray[72], 0, 0.0f);
            if (!actionData.DoIt())
                ::SetWeaponMagicDrawn(this, false);
            fDrawSheatheSafetyTimer = -FLT_MAX;
        }
    }
    UpdateControllerSprint();
    FUN_141b63170(1);
    UpdateCover(afDelta);
    UpdateLastKnownGoodNavmeshPosition();
    if (!FUN_142042160(GetUI(), FUN_14204bc10()) && (FUN_1409e6e10() || FUN_142042160(GetUI(), FUN_140bedb80())))
        FUN_1409e79a0();
    if (FUN_140023f30(spExtraList.pPtr, 0xbb))
        FUN_1409d0050(*this, afDelta);
    FUN_140ec3d70();
    if (fAutoReloadTimer >= 0.0f) {
        fAutoReloadTimer += GetRealFrameDelta();
        if (fAutoReloadTimer >= fPlayerAutoReloadDelaySec.uValue.f) {
            fAutoReloadTimer = -1.0f;
            TESActionData reloadAction(ActionInput::Normal, this, GetDefaultObjects().pObjectArray[108], 0, 0.0f);
            reloadAction.DoIt();
        }
    }
    if (UsingTeleportDoorTimeStamp.fTimeStamp > -FLT_MAX && !(UsingTeleportDoorTimeStamp.fTimeStamp - DAT_145ac7a08 > 0.0f)) {
        FUN_1403f7650(this);
        UsingTeleportDoorTimeStamp.fTimeStamp = -FLT_MAX;
    }
}
