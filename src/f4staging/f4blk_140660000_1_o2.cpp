// src/f4staging/f4blk_140660000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140661300
namespace f4m_140661300 {
struct ValueHolder {
    char pad[0x78];
    float value;
};

struct FlagData {
    char pad[0x21];
    uint8_t flag;
};

struct SubObject {
    char pad[0x48];
    FlagData* flag;
};

struct Owner {
    char pad[0x328];
    SubObject* sub;
};

extern float DAT_1437272a8;
extern float DAT_1437272c0;
extern float DAT_1437272d8;
extern float DAT_1437272f0;

extern ValueHolder* FUN_140dfcb30();
extern float FUN_14123b8e0(Owner* owner);
extern float FUN_14123ba30(float a, float b, float c);
extern bool FUN_140e00d30(Owner* owner);

float FUN_140661300(Owner* owner) {
    float result = FUN_140dfcb30()->value;
    result *= FUN_14123ba30(FUN_14123b8e0(owner), DAT_1437272a8, DAT_1437272c0);
    if (FUN_140e00d30(owner))
        result *= DAT_1437272d8;
    SubObject* sub = owner->sub;
    if (sub && sub->flag->flag != 0)
        result *= DAT_1437272f0;
    return result;
}
}   // namespace f4m_140661300

// @f4 0x140661380
namespace f4m_140661380 {
extern SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty;

class ActorValueInfo;
class BGSBodyPartData;

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// The table of the game's actor value forms; this function reads the one at +0x20.
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown00;
    ActorValueInfo* pUnknown08;
    ActorValueInfo* pUnknown10;
    ActorValueInfo* pUnknown18;
    ActorValueInfo* pUnknown20;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// Everything of Actor before its ActorValueOwner base (+0x58).
class ActorBase58 {
public:
    virtual ~ActorBase58();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class Actor : public ActorBase58, public ActorValueOwner {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

// <lambda_057807cb1de61585380160c06cc4c0cd>: counts the actor's crippled arm parts. Its third capture is not read by
// the ForEachPart instance this function calls.
struct CrippledArmCounter {
    uint32_t& ruiCrippledArms;
    const Actor& rActor;
    uint16_t& rusUnused;
};

class BGSBodyPartData {
public:
    // BGSBodyPartData::ForEachPart<<lambda_057807cb1de61585380160c06cc4c0cd> >
    void FUN_140663060(const CrippledArmCounter& arFunctor);
};

class CombatFormulas {
public:
    static float CalculateActorAimStability(const Actor& arActor);
};

// src: PC_PDB_2019 0x140661380
float CombatFormulas::CalculateActorAimStability(const Actor& arActor) {
    const ActorValueInfo& rStabilityInfo = *ActorValue::QInstance().pUnknown20;
    float fBaseStability = arActor.GetBaseActorValue(rStabilityInfo);
    uint32_t uiCrippledArms = 0;
    uint16_t usUnused;
    BGSBodyPartData* pBodyPartData = arActor.GetBodyPartData();
    if (pBodyPartData) {
        CrippledArmCounter counter = { uiCrippledArms, arActor, usUnused };
        pBodyPartData->FUN_140663060(counter);
    }
    float fStability = static_cast<float>(uiCrippledArms) * fAimStabilityCrippledArmPenalty.uValue.f + fBaseStability;
    if (fStability > 1.0f) {
        return 1.0f;
    }
    if (fStability >= 0.0f) {
        return fStability;
    }
    return 0.0f;
}
}   // namespace f4m_140661380

// @f4 0x140661430
namespace f4m_140661430 {
class ActorValueInfo;
class AIProcess;

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown000;
    ActorValueInfo* pUnknown008;
    ActorValueInfo* pUnknown010;
    ActorValueInfo* pUnknown018;
    ActorValueInfo* pUnknown020;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    unsigned int uiRefCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pUnknown08;
    void* pUnknown10;
};

class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    unsigned int GetFlags2Bits11() const { return (uiFlags2 >> 11) & 7; }

    unsigned int uiFlags1;
    unsigned int uiFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    void* pUnknown2F0;
    void* pUnknown2F8;
    AIProcess* pCurrentProcess;    // +0x300
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    void* pUnknown408;
    void* pUnknown410;
    void* pUnknown418;
    void* pUnknown420;
    void* pUnknown428;
    void* pUnknown430;
    void* pUnknown438;
    void* pUnknown440;
    void* pUnknown448;
    void* pUnknown450;
    void* pUnknown458;
    void* pUnknown460;
    void* pUnknown468;
    void* pUnknown470;
    void* pUnknown478;
    void* pUnknown480;
    void* pUnknown488;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class PlayerCharacter : public Actor {
public:
    UnknownBlock100 Unknown490[9];
    void* pUnknownD90;
    void* pUnknownD98;
    void* pUnknownDA0;
    void* pUnknownDA8;
    void* pUnknownDB0;
    void* pUnknownDB8;
    void* pUnknownDC0;
    void* pUnknownDC8;
    void* pUnknownDD0;
    void* pUnknownDD8;
    void* pUnknownDE0;
    void* pUnknownDE8;
    void* pUnknownDF0;
    void* pUnknownDF8;
    unsigned char ucUnknownE00;
    unsigned char ucFlagsE01;
};

// Actor pointer in uninitialized data (set at runtime).
extern Actor* DAT_1459d6fd0;

// PlayerCharacter pointer in uninitialized data (set at runtime).
extern PlayerCharacter* DAT_145aa4388;

// Multiplier applied to the stability factor in the case below (initialized data; 1.0 in the file).
extern float DAT_143729d68;

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// Capture chain of the per-item callback. FUN_140662eb0 (AIProcess::ForEachEquippedItem<lambda>) visits the
// equipped items whose form type matches (0x2b here) and, through this chain, lowers *pStability to a per-item
// float (item entry +0x20, then +0x20, then +0x3c) when that is smaller.
struct WeaponStabilityCallback {
    float* pStability;
};

struct EquippedWeaponCallback {
    WeaponStabilityCallback* pCallback;
};

struct EquippedItemCallback {
    EquippedWeaponCallback* pCallback;
};

void FUN_140662eb0(AIProcess* apProcess, unsigned char aeFormType, EquippedItemCallback& arCallback);

class CombatFormulas {
public:
    static float CalculateAimModelWobble(Actor& arActor);
};

// src: PC_PDB_2019 0x140661430
float CombatFormulas::CalculateAimModelWobble(Actor& arActor)
{
    ActorValue& rActorValue = ActorValue::QInstance();
    float factorStability = arActor.GetActorValue(*rActorValue.pUnknown020);
    if (&arActor == DAT_1459d6fd0 && arActor.GetFlags2Bits11() - 1 <= 3 && (DAT_145aa4388->ucFlagsE01 & 4)) {
        factorStability *= DAT_143729d68;
    }

    float fweaponStability = 1.0f;
    if (arActor.pCurrentProcess) {
        WeaponStabilityCallback kStability = {&fweaponStability};
        EquippedWeaponCallback kWeapon = {&kStability};
        EquippedItemCallback kItem = {&kWeapon};
        FUN_140662eb0(arActor.pCurrentProcess, 0x2b, kItem);
    }
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x66), &arActor, &factorStability);

    float fWobble = 1.0f - fweaponStability * factorStability;
    if (fWobble > 1.0f) {
        return 1.0f;
    }
    return fWobble >= 0.0f ? fWobble : 0.0f;
}
}   // namespace f4m_140661430

// @f4 0x140661530
namespace f4m_140661530 {
// addr: 0x140661530
// src: reasoned; PC_PDB_2019 0x140661530 (CombatFormulas::CalculateAimCrippleWobble, param arActor, local weapon)

struct BGSBodyPartData_140661530;

// weapon flag word
struct WeaponFlags_140661530 {
    uint32_t uiLow : 21;
    uint32_t bFlag21 : 1;
};

// BSIntrusiveRefCounted with a virtual deleting destructor
struct BSIntrusiveRefCounted_140661530 {
    virtual void DeleteThis(unsigned int aFlags);
    long m_uiRefCount;
};

// TESObjectWEAP::InstanceData
struct WeaponInstanceData_140661530 : BSIntrusiveRefCounted_140661530 {
    char pad10[0x100];
    WeaponFlags_140661530 flags;
};

// TESObjectWEAP
struct TESObjectWEAP_140661530 {
    char pad00[0x2a8];
    WeaponFlags_140661530 flags;
};

// BGSObjectInstanceT<TESObjectWEAP>
struct BGSObjectInstanceT_140661530 {
    TESObjectWEAP_140661530* pObject;
    WeaponInstanceData_140661530* spInstanceData;

    ~BGSObjectInstanceT_140661530() throw() {
        WeaponInstanceData_140661530* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->m_uiRefCount) == 0) {
                data->DeleteThis(1);
            }
        }
    }
};

// BGSEquipIndex
struct BGSEquipIndex_140661530 {
    uint32_t uiIndex;
};

// Actor
struct Actor_140661530 {
    char pad00[0x134];
    uint32_t uiStateFlags;

    // GetBodyPartData
    BGSBodyPartData_140661530* FUN_140d6fdc0() const;
    // GetCurrentWeapon
    BGSObjectInstanceT_140661530 FUN_140dffd00(BGSEquipIndex_140661530 aIndex) const;
};

struct EmptyFunctor_140661530 {
};

// captured lambda state
struct Closure_140661530 {
    uint32_t* pCount;
    Actor_140661530* pActor;
    EmptyFunctor_140661530* pFunctor;
};

void FUN_140663060(BGSBodyPartData_140661530* apData, Closure_140661530& arClosure);

extern float DAT_143729db0;
extern float DAT_143729d98;
extern float DAT_143729df8;
extern float DAT_143729de0;
extern float DAT_143729dc8;
extern BGSEquipIndex_140661530 DAT_1458e2998;

float FUN_140661530(Actor_140661530& arActor) {
    uint32_t count = 0;
    BGSBodyPartData_140661530* data = arActor.FUN_140d6fdc0();
    if (data) {
        EmptyFunctor_140661530 functor;
        Closure_140661530 closure;
        closure.pCount = &count;
        closure.pActor = &arActor;
        closure.pFunctor = &functor;
        FUN_140663060(data, closure);
    }
    float wobble;
    if (count > 1) {
        wobble = DAT_143729db0;
    } else if (count != 0) {
        wobble = DAT_143729d98;
    } else {
        wobble = 0.0f;
    }
    BGSObjectInstanceT_140661530 weapon = arActor.FUN_140dffd00(DAT_1458e2998);
    uint32_t state = (arActor.uiStateFlags >> 14) & 0xf;
    if (((state - 6) & 0xfffffffd) == 0) {
        bool flagSet = false;
        if (weapon.pObject) {
            if (weapon.spInstanceData) {
                flagSet = weapon.spInstanceData->flags.bFlag21;
            } else {
                flagSet = weapon.pObject->flags.bFlag21;
            }
        }
        if (flagSet) {
            wobble *= DAT_143729df8;
        } else {
            wobble *= DAT_143729de0;
        }
    } else {
        wobble *= DAT_143729dc8;
    }
    return wobble;
}
}   // namespace f4m_140661530

// @f4 0x140661640
namespace f4m_140661640 {
struct Slot_140661640 {
    char pad[0x100];
    void* link;
};

struct Mgr_140661640 {
    char pad[0x58];
    Slot_140661640* slots[26];
};

Mgr_140661640* FUN_140d6fdc0();
bool FUN_140df7870(void* self, void* link);

int FUN_140661640(void* self, void* match) {
    int count = 0;
    Mgr_140661640* mgr = FUN_140d6fdc0();
    if (mgr) {
        for (int i = 0; i < 26; ++i) {
            Slot_140661640* s = mgr->slots[i];
            if (s && s->link && s->link == match) {
                if (FUN_140df7870(self, s->link))
                    ++count;
            }
        }
    }
    return count;
}
}   // namespace f4m_140661640

// @f4 0x1406616d0
namespace f4m_1406616d0 {
// src: PC_PDB_2019 0x1406616d0

class ActorValueInfo;

class BGSBodyPart {
public:
    uint8_t unk000[0x100];
    const ActorValueInfo* pActorValue;
};

class BGSBodyPartData {
public:
    uint8_t unk00[0x58];
    BGSBodyPart* PartDataA[26];
};

class ActorValueOwner {
public:
    virtual void V00();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class Actor {
public:
    virtual void V00();
    BGSBodyPartData* GetBodyPartData() const;

    uint8_t unk08[0x58 - 0x08];
    ActorValueOwner ValueOwner;
};

class CombatFormulas {
public:
    static bool IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue);
};

// True when a body part tracked by this condition value has the value at or below zero.
bool CombatFormulas::IsConditionCrippled(const Actor& arActor, const ActorValueInfo& arActorValue)
{
    bool bCrippled = false;
    BGSBodyPartData* pData = arActor.GetBodyPartData();
    if (pData) {
        bool bContinue = true;
        for (uint32_t i = 0; i < 26 && bContinue; ++i) {
            BGSBodyPart* pPart = pData->PartDataA[i];
            if (pPart) {
                const ActorValueInfo* pValue = pPart->pActorValue;
                if (pValue && pValue == &arActorValue) {
                    if (!(arActor.ValueOwner.GetActorValue(*pValue) > 0.0f))
                        bCrippled = true;
                }
                bContinue = !bCrippled;
            }
        }
    }
    return bCrippled;
}
}   // namespace f4m_1406616d0

// @f4 0x140661790
namespace f4m_140661790 {
struct Functor_140661790
{
    int* result;
    void* self;
    bool* found;
};

void* FUN_140d6fdc0();
void FUN_140663060(void* obj, Functor_140661790* f);

int FUN_140661790(void* self)
{
    bool found;
    int result = 0;
    void* obj = FUN_140d6fdc0();
    if (obj) {
        Functor_140661790 f = { &result, self, &found };
        FUN_140663060(obj, &f);
    }
    return result;
}
}   // namespace f4m_140661790

// @f4 0x140661a00
namespace f4m_140661a00 {
extern "C" void FUN_140560d00(int a, void* b, void* c, float* d);
extern "C" float DAT_142c48d60;

struct Cls_140661a00 {
    void* unk00;
    uint8_t* unk08;
};

extern "C" void FUN_140661a00(void* a, Cls_140661a00* b, float* outX, float* outY)
{
    *outY = 0.0f;
    *outX = 0.0f;
    if (b->unk00 == nullptr) {
        return;
    }
    float scale = DAT_142c48d60;
    if (a != nullptr) {
        FUN_140560d00(0x8d, a, b, &scale);
    }
    uint8_t* p = b->unk08;
    float v0;
    if (p != nullptr) {
        v0 = *reinterpret_cast<float*>(p + 0xd0);
    } else {
        v0 = *reinterpret_cast<float*>(static_cast<uint8_t*>(b->unk00) + 0x268);
    }
    *outX = v0 * scale;
    float v1;
    if (p != nullptr) {
        v1 = *reinterpret_cast<float*>(p + 0xd4);
    } else {
        v1 = *reinterpret_cast<float*>(static_cast<uint8_t*>(b->unk00) + 0x26c);
    }
    *outY = v1 * scale;
}
}   // namespace f4m_140661a00

// @f4 0x140661be0
namespace f4m_140661be0 {
struct ObjectReference;
extern const float DAT_142c48d60;
extern float DAT_143728610;

bool FUN_140560d00(int32_t condition, ObjectReference* subject, float* result, ...);

float FUN_140661be0(ObjectReference* subject, float magnitude)
{
    float multiplier = DAT_142c48d60;
    FUN_140560d00(0x8e, subject, &multiplier);
    return -(DAT_143728610 * multiplier * magnitude);
}
}   // namespace f4m_140661be0

// @f4 0x140661c40
namespace f4m_140661c40 {
class TESForm;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct TESFormVtbl {
  void *slots[0x57];
  TBO_InstanceData *(*GetBaseInstanceData)(const TESForm *);
};
class TESForm {
public:
  TESFormVtbl *vtbl;
  TBO_InstanceData *GetBaseInstanceData() const {
    return vtbl->GetBaseInstanceData(this);
  }
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  float GetValue(const ActorValueInfo &info) const { return GetActorValue(info); }
};
class TESObjectREFR : public TESForm {
public:
  char refrData[0x58 - 8];
  ActorValueOwner actorValues;
  float GetActorValue(const ActorValueInfo &info) const {
    return actorValues.GetActorValue(info);
  }
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *DAT_145aa4388;
inline PlayerCharacter *GetPlayer() { return DAT_145aa4388; }

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char values[0x48];
  ActorValueInfo *pDamageValue;
};

class TESAmmo;
class BGSExplosion {
public:
  char formData[0x120];
  float fDamage;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned int uiFlags;
  char projectileData[0xe8 - 0xc4];
  BGSExplosion *pExplosionType;
  bool IsExplosion() const { return (uiFlags >> 1) & 1; }
  BGSExplosion *GetExplosion() const {
    if (IsExplosion() && pExplosionType)
      return pExplosionType;
    return 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : public TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *apAmmo,
                               const InstanceData *apData) const throw();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && _InterlockedDecrement(&data->refCount) == 0)
      delete data;
  }
  TBO_InstanceData *GetInstanceData() const {
    if (pInstanceData)
      return pInstanceData;
    return pObject ? pObject->GetBaseInstanceData() : 0;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class BGSEntryPoint {
public:
  enum ENTRY_POINT { MOD_WEAPON_DAMAGE = 0x23, MOD_EXPLOSION_DAMAGE = 0x63 };
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner,
                               ...) throw();
};

extern const float DAT_142c48d60;

class CombatFormulas {
public:
  static float CalcWeaponDamage(const TESForm *apActorForm,
                                const TESObjectWEAP::InstanceData *apWeapon,
                                const TESAmmo *apAmmo, float afCondition,
                                float afDamageMultiplier) throw();
  static float
  GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                         const TESAmmo *apAmmo, float aCondition);
};

static inline float ModExplosionDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDamage) {
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_EXPLOSION_DAMAGE, DAT_145aa4388, &arWeapon, &afDamage);
  return afDamage;
}
// src: PC_PDB_2019 0x140661c40
float CombatFormulas::GetWeaponDisplayDamage(
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo,
    float aCondition) {
  float fretVal = 0.0f;
  float explosionDmg = 0.0f;
  fretVal = CalcWeaponDamage(
      DAT_145aa4388,
      static_cast<const TESObjectWEAP::InstanceData *>(
          arWeapon.GetInstanceData()),
      apAmmo, aCondition, DAT_142c48d60);
  if (arWeapon.pObject) {
    BGSObjectInstance playerInstance(DAT_145aa4388, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_WEAPON_DAMAGE,
                                    DAT_145aa4388, &arWeapon, 0, &fretVal);
  }
  fretVal *= GetPlayer()->actorValues.GetValue(*ActorValue::QInstance().pDamageValue);
  BGSProjectile *projectile = arWeapon.pObject ? static_cast<TESObjectWEAP *>(arWeapon.pObject)->GetProjectile(apAmmo, static_cast<const TESObjectWEAP::InstanceData *>(arWeapon.pInstanceData)) : 0;
  BGSExplosion *explosion = projectile ? projectile->GetExplosion() : 0;
  if (explosion)
    explosionDmg = explosion->fDamage;
  fretVal += ModExplosionDamage(arWeapon, explosionDmg);
  return fretVal;
}
}   // namespace f4m_140661c40

// @f4 0x140661dd0
namespace f4m_140661dd0 {
class Actor;
class TESForm;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};

class TESObjectWEAP {
public:
    class InstanceData {
    public:
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        void* pUnknown28;
        void* pUnknown30;
        void* pUnknown38;
        void* pUnknown40;
        void* pUnknown48;
        void* pUnknown50;
        void* pUnknown58;
        void* pUnknown60;
        void* pUnknown68;
        void* pUnknown70;
        void* pUnknown78;
        void* pUnknown80;
        void* pUnknown88;
        void* pUnknown90;
        void* pUnknown98;
        void* pUnknownA0;
        void* pUnknownA8;
        void* pUnknownB0;
        void* pUnknownB8;
        void* pUnknownC0;
        void* pUnknownC8;
        float fMinRange;
        float fMaxRange;
    };

    static float GetMinRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMinRange : arWeapon.GetObject()->weaponData.fMinRange;
    }
    static float GetMaxRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
        const InstanceData* pData = reinterpret_cast<const InstanceData*>(arWeapon.pInstanceData);
        return pData ? pData->fMaxRange : arWeapon.GetObject()->weaponData.fMaxRange;
    }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    InstanceData weaponData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_UNKNOWN
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class CombatFormulas {
public:
    static float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// Actor pointer in uninitialized data (set at runtime), passed as HandleEntryPoint's Actor argument.
extern Actor* DAT_145aa4388;
extern SettingT<GameSettingCollection> fDispRangeMinRangeMult;
extern SettingT<GameSettingCollection> fDispRangeMaxRangeMult;

// src: PC_PDB_2019 0x140661dd0
float CombatFormulas::GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
    float fMinRange;
    float fMaxRange;
    fMinRange = fMaxRange = 0.0f;
    if (arWeapon.pObject) {
        float fRangeMult = 1.0f;
        if (DAT_145aa4388) {
            BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x8D), DAT_145aa4388, &arWeapon, &fRangeMult);
        }
        fMinRange = TESObjectWEAP::GetMinRange(arWeapon) * fRangeMult;
        fMaxRange = TESObjectWEAP::GetMaxRange(arWeapon) * fRangeMult;
    }
    return fDispRangeMaxRangeMult.uValue.f * fMaxRange + fDispRangeMinRangeMult.uValue.f * fMinRange;
}
}   // namespace f4m_140661dd0

// @f4 0x140661e80
namespace f4m_140661e80 {
extern "C" float DAT_143729348;

extern "C" float FUN_14034d0b0();

float FUN_140661e80(float scalar)
{
    float val = FUN_14034d0b0();
    float factor = DAT_143729348;
    return val * factor;
}
}   // namespace f4m_140661e80

// @f4 0x140661eb0
namespace f4m_140661eb0 {
extern "C" float FUN_14065f6d0(void* self);

// The tag word of the shared value object.  src: reasoned name
extern "C" const uint64_t DAT_1459dc258;

// Per-unit conversion factors: -0.01 and 100.  src: reasoned name
extern "C" const float DAT_142c72c90;
extern "C" const float DAT_142c4b7a8;

// The embedded object the node exposes at +0x08.  src: reasoned name
struct NodeInner
{
    virtual void v0();
    virtual bool Check(uint64_t uiTag, void* pOwner);   // slot +0x08
};

// The node returned by the holder's query.  src: reasoned name
struct Node
{
    uint64_t  m_uiUnknown00;
    NodeInner m_inner;      // +0x08
};

// The holder stored at owner+0x08.  src: reasoned name
struct Holder
{
    virtual void v0();
    virtual Node* Query();   // slot +0x08
    uint8_t m_auGap08[0x136 - 8];
    uint8_t m_ucIndex136;    // +0x136
};

// The owner's alternate source of the index.  src: reasoned name
struct Fallback
{
    uint8_t m_auGap00[0x2ce];
    uint8_t m_ucIndex2ce;    // +0x2ce
};

// The object this conversion runs on.  src: reasoned name
struct Unit
{
    Fallback* m_pFallback;   // +0x00
    Holder*   m_pHolder;     // +0x08
};

// Returns the unit's condition offset scaled to a percentage.  src: reasoned name
float FUN_140661eb0(Unit* self)
{
    float fValue = FUN_14065f6d0(self);

    if (self->m_pHolder != 0)
    {
        Node* pNode = self->m_pHolder->Query();
        if (pNode != 0 && pNode->m_inner.Check(DAT_1459dc258, self->m_pHolder))
        {
            uint8_t ucIndex;
            if (self->m_pHolder != 0)
                ucIndex = self->m_pHolder->m_ucIndex136;
            else
                ucIndex = self->m_pFallback->m_ucIndex2ce;

            fValue += (float)ucIndex * DAT_142c72c90;
        }
    }

    float& refValue = fValue;
    refValue *= DAT_142c4b7a8;
    return fValue;
}
}   // namespace f4m_140661eb0

// @f4 0x140661f60
namespace f4m_140661f60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140661f60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140661f60

// @f4 0x140661fb0
namespace f4m_140661fb0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140661fb0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140661fb0
