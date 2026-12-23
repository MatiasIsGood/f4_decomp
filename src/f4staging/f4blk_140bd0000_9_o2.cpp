// src/f4staging/f4blk_140bd0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140bd9670
namespace f4m_140bd9670 {
struct Object;
struct RefCounted;

struct Object
{
    uint8_t pad0[0x1228];
    int field_1228;
};

struct RefCounted
{
    void** vtable;
    int refCount;
};

struct SmartPtr
{
    uint8_t pad0[0x20];
    RefCounted* ptr;
};

extern "C" __declspec(noalias) bool FUN_140bdb7a0(Object* a1, SmartPtr** a2);
extern "C" void FUN_140bd78c0(Object* a1, int state);

void FUN_140bd9670(Object* __restrict a1)
{
    RefCounted* target = 0;
    {
        union { SmartPtr* sptarget; unsigned char pad_1[8]; }; sptarget = 0;

        if (FUN_140bdb7a0(a1, &sptarget) && a1->field_1228 != 0)
        {
            FUN_140bd78c0(a1, 5);
        }
        target = (RefCounted*)sptarget;
    }

    if (target != 0)
    {
        auto t1 = (uint8_t*)target;
        RefCounted* ref = (RefCounted*)(t1 + 0x20);
        long oldCount = _InterlockedExchangeAdd((long*)&ref->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = (void**)ref->vtable;
            return ((void (__stdcall*)(RefCounted*))vt[1])(ref);
        }
    }
}
}   // namespace f4m_140bd9670

// @f4 0x140bd96e0
namespace f4m_140bd96e0 {
extern "C" int FUN_140bdabc0(void* self, int flag);
extern "C" void FUN_140bd8680(void* self, int index);
extern "C" void FUN_140bd78c0(void* self, int mode);
extern "C" float DAT_1436db8d0;
extern "C" float DAT_1436db8e8;
extern "C" float DAT_1458df584;
extern "C" float DAT_1458df588;

extern "C" void FUN_140bd96e0(void* self, uint8_t flag)
{
    int index = FUN_140bdabc0(self, flag == 0 ? 1 : 0);
    if (index == -1) {
        return;
    }
    FUN_140bd8680(self, index);
    FUN_140bd78c0(self, 3);
    DAT_1458df584 = DAT_1436db8d0;
    DAT_1458df588 = DAT_1436db8e8;
}
}   // namespace f4m_140bd96e0

// @f4 0x140bd9740
namespace f4m_140bd9740 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace VATSMenuPrivate
{

class VatsMenuObj
{
public:
    void FUN_140bd9740(bool forward);

    uint8_t unknown000[0x230];
    int32_t targetCount;
    uint8_t unknown234[0xFFC];
    int32_t selectedTarget;
};

}

void FUN_140bd78c0(void* object, int state);
void FUN_140bdacb0(void* object, unsigned int index);

void VATSMenuPrivate::VatsMenuObj::FUN_140bd9740(bool forward)
{
    int32_t index = (forward ? 1 : -1) + selectedTarget;
    int32_t count = targetCount;
    if (count > 0)
    {
        if (index < 0)
            index = count - ((-1 - index) % count) - 1;
        else if (index >= count)
            index = index % count;
    }
    FUN_140bd78c0(this, 3);
    FUN_140bdacb0(this, (unsigned int)index);
}
}   // namespace f4m_140bd9740

// @f4 0x140bd97c0
namespace f4m_140bd97c0 {
void FUN_140ae2c10();
char* FUN_140396840(char*, float, uint32_t);
extern char* DAT_1459dc3d0;
extern float DAT_142c48d60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bd97c0()
{
    FUN_140ae2c10();
    char* value2 = DAT_1459dc3d0;
    float value3 = DAT_142c48d60;
    char* result4 = FUN_140396840(value2, value3, 0);
    if (result4 != 0) {
        *reinterpret_cast<uint32_t*>((result4 + 0x24)) |= 0x8;
    }
}
}   // namespace f4m_140bd97c0

// @f4 0x140bd9800
namespace f4m_140bd9800 {
struct VatsMenuObj {  // src: PDB 1.10.155
    char pad0[0x8];
    char gfObject[0x8];   // BSGFxObject subobject at offset 0x8
    char pad1[0x1228];
    int eStateIndex;      // offset 0x1238
};

struct PlayerObject {  // src: PDB 1.10.155
    char pad0[0xd48];
    float fVATSCriticalCharge;        // offset 0xd48
    unsigned int uiVATSCriticalCount; // offset 0xd4c
};

struct ImageSpaceModifierInstanceForm {  // src: PDB 1.10.155
    char pad0[0x24];
    unsigned int uiFlags;  // offset 0x24
};

extern "C" float DAT_14372fae8;
extern "C" const char DAT_142d27db0[];
extern "C" void* DAT_1458e2a30;
extern "C" void* DAT_1459dc3d0;
extern "C" PlayerObject* DAT_145aa4388;

extern "C" bool FUN_140fe3fb0(void* pVATS);  // VATS::CanActivateCriticals  // src: PDB 1.10.155
extern "C" bool FUN_140fe4080(void* pVATS);  // VATS::ApplyCritical  // src: PDB 1.10.155
extern "C" void FUN_140ae2c10();             // SendHUDMessage::ShowVATSCritAppliedAnimation  // src: PDB 1.10.155
extern "C" ImageSpaceModifierInstanceForm* FUN_140396840(void* pForm, float strength, void* p);  // ImageSpaceModifierInstanceForm::Trigger  // src: PDB 1.10.155
extern "C" void FUN_1420f0aa0(void* pObject, const char* pName, void* pArg);  // BSGFxObject::Invoke  // src: PDB 1.10.155

// VATSMenuPrivate::VatsMenuObj::ExecuteCritical  // src: PDB 1.10.155
extern "C" void FUN_140bd9800(VatsMenuObj* thisPtr) {
    if (thisPtr->eStateIndex == 5 &&
        (!(DAT_14372fae8 > DAT_145aa4388->fVATSCriticalCharge) ||
         DAT_145aa4388->uiVATSCriticalCount > 0) &&
        FUN_140fe3fb0(DAT_1458e2a30) &&
        FUN_140fe4080(DAT_1458e2a30))
    {
        FUN_140ae2c10();
        ImageSpaceModifierInstanceForm* pInstance = FUN_140396840(DAT_1459dc3d0, 1.0f, nullptr);
        if (pInstance != nullptr) {
            pInstance->uiFlags |= 8u;
        }
        if (DAT_14372fae8 > DAT_145aa4388->fVATSCriticalCharge &&
            DAT_145aa4388->uiVATSCriticalCount == 0)
        {
            FUN_1420f0aa0(&thisPtr->gfObject, DAT_142d27db0, nullptr);
        }
    }
}
}   // namespace f4m_140bd9800

// @f4 0x140bd9900
namespace f4m_140bd9900 {
struct VatsMenuObj;
struct Object2;
struct Object3;

struct VatsMenuObj
{
    uint8_t pad0[0x6a0];
    unsigned char m6a0;
    uint8_t pad6a1[0xb87];
    int m1228;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0xb78];
    int mb88;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0xa0];
    int mb0;
};

extern void* DAT_1458d0ac8;
extern void* DAT_1458e2a30;
extern char DAT_142d17440[];
void FUN_140bdd3e0(VatsMenuObj*, unsigned char);
void FUN_140be6580(Object2*, int, int);
void FUN_140fe3f00(void*);
void FUN_1412be320(const char*);
void* FUN_14204c870();
void FUN_14204cb90(void*, void*, int);

void FUN_140bd9900(VatsMenuObj* apThis)
{
    if (apThis->m1228 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apThis + 0x6a0);
        void* value2;
        if ((sub->m0 & 0x80000000) != 0)
        {
            value2 = (uint8_t*)sub + 8;
        }
        else
        {
            value2 = *(void**)((uint8_t*)sub + 8);
        }
        Object3* sub2 = (Object3*)((uint8_t*)value2 + (((unsigned __int64)(unsigned int)(sub->mb88 - 1)) * 0xb8));
        void* value5;
        if (sub2->mb0 == 0)
        {
            value5 = 0;
        }
        else
        {
            void* value4;
            if ((sub2->m0 & 0x80000000) != 0)
            {
                value4 = (uint8_t*)sub2 + 8;
            }
            else
            {
                value4 = *(void**)((uint8_t*)sub2 + 8);
            }
            value5 = value4;
        }
        void* value7 = 0;
        if (sub2->mb0 != 0)
        {
            void* value6;
            if ((sub2->m0 & 0x80000000) != 0)
            {
                value6 = (uint8_t*)sub2 + 8;
            }
            else
            {
                value6 = *(void**)((uint8_t*)sub2 + 8);
            }
            value7 = (uint8_t*)value6 + (((unsigned __int64)(unsigned int)sub2->mb0) * 0x38);
        }
        if (value5 != value7)
        {
            void* cur = value5;
            do
            {
                FUN_140fe3f00(DAT_1458e2a30);
                cur = (uint8_t*)cur + 0x38;
            } while (cur != value7);
        }
        FUN_140be6580(sub, sub->mb88 - 1, 1);
        --sub->mb88;
        FUN_140bdd3e0(apThis, 1);
        FUN_1412be320("UIMenuCancel");
        return;
    }
    void* value14 = DAT_1458d0ac8;
    void* result4 = FUN_14204c870();
    FUN_14204cb90(value14, result4, 3);
}
}   // namespace f4m_140bd9900

// @f4 0x140bd9a20
namespace f4m_140bd9a20 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class ActorValueInfo;
class TBO_InstanceData;

// The weapon record; its bases are not modelled.  src: PC_PDB_2019 (TESObjectWEAP)
class TESObjectWEAP {
public:
    // The weapon's instance data.  src: PC_PDB_2019 (TESObjectWEAP::InstanceData, 312 bytes)
    struct InstanceData {
        void* vtable;
        uint32_t uiRefCount;
        void* pAttackSound;
        void* pAttackSound2D;
        void* pAttackLoop;
        void* pAttackFailSound;
        void* pIdleSound;
        void* pEquipSound;
        void* pUnEquipSound;
        void* pFastEquipSound;
        void* pBlockBashData;
        void* pImpactDataSet;
        void* pNPCAddAmmoList;
        void* pAmmo;
        void* pEquipSlot;
        void* pEffect;
        void* pKeywords;
        void* pAimModel;
        void* pZoomData;
        void* pRangedData;
        void* pEnchantments;
        void* pMaterialSwapA;
        void* pDamageTypesA;
        void* pActorValuesA;
        float fAttackSeconds;
        float fReloadSpeed;
        float fSpeed;
        float fReach;
        float fMinRange;
        float fMaxRange;
        float fAttackDelaySec;
        float fDamageToWeaponMult;
        float fOutOfRangeDamageMult;
        float fSecondaryDamage;
        float fCriticalChargeBonus;
        float fWeight;
        float fSoundLevelMult;
        float fAttackActionPointCost;
        float fFullPowerSeconds;
        float fMinPowerPerShot;
        float fColorRemappingIndex;
        float fCriticalDamageMult;
        int eStaggerValue;
        uint32_t uiValue;
        uint32_t uiFlags;
        int eSoundLevel;
        int eHitBehavior;
        ActorValueInfo* pSkill;
        ActorValueInfo* pResistance;
        uint16_t usAmmoCapacity;
        uint16_t usAttackDamage;
        uint16_t usRank;
        uint8_t cAccuracyBonus;
        char eType;
    };

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    InstanceData WeaponData;
};

// A form together with its instance data.  src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T>
struct BGSObjectInstanceT {
    T* pObject;
    TBO_InstanceData* pInstanceData;
};

// The first bases of a reference; not modelled.  src: PC_PDB_2019 (TESObjectREFR)
class Unknown140bd9a20Form {
public:
    virtual ~Unknown140bd9a20Form();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

// The actor value interface of a reference.  src: PC_PDB_2019 (ActorValueOwner); order: modding community
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& akInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& akInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& akInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& akInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& akInfo, float afDelta);
};

class TESObjectREFR : public Unknown140bd9a20Form, public ActorValueOwner {
};

class Actor : public TESObjectREFR {
public:
    const ActorValueInfo& GetActionCostActorValue() const;  // src: PC_PDB_2019 0x140df7770
};

// The player.
extern Actor* DAT_145aa4388;

// fVATSAPCostWeaponThrown.  src: image (the setting's key)
extern SettingT<GameSettingCollection> DAT_143782ec0;

// A reference-counted pointer.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    T* get() const { return m_pObject; }

    T* m_pObject;
};

class Projectile;

// Sent when a weapon fires.  src: PC_PDB_2019 (WeaponFiredEvent)
class WeaponFiredEvent {
public:
    const BGSObjectInstanceT<TESObjectWEAP>& rWeapon;
    const NiPointer<TESObjectREFR> spShooter;
    const void* rLaunchedProjectileA;
};

namespace VATSMenuPrivate {

// The VATS menu's event object.  src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj : public BSTEventSink<WeaponFiredEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent& arEvent, BSTEventSource<WeaponFiredEvent>*);
};

// Charges the player's action points for a thrown weapon (types 10 and 11) fired in VATS.
// src: PC_PDB_2019 0x140bd9a20
BSEventNotifyControl VatsMenuObj::ProcessEvent(const WeaponFiredEvent& arEvent, BSTEventSource<WeaponFiredEvent>*)
{
    Actor* pPlayer = DAT_145aa4388;
    if (arEvent.spShooter.get() == pPlayer) {
        TESObjectWEAP* pWeapon = arEvent.rWeapon.pObject;
        if (pWeapon && (pWeapon->WeaponData.eType == 10 || pWeapon->WeaponData.eType == 11)) {
            pPlayer->ModActorValue(2, pPlayer->GetActionCostActorValue(), -DAT_143782ec0.uValue.f);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_140bd9a20

// @f4 0x140bd9ab0
namespace f4m_140bd9ab0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class ActorValueInfo;
class BGSKeyword;
class TBO_InstanceData;

// A form: the form ID lies at 0x14.  src: PC_PDB_2019 (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
};

// The keyword interface of a form.  src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};

// The base form component.  src: PC_PDB_2019 (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// The keywords of a form.  src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// The first bases of a reference past the form; not modelled.  src: PC_PDB_2019 (TESObjectREFR)
class Unknown140bd9ab0RefBase : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

// The actor value interface of a reference.  src: PC_PDB_2019 (ActorValueOwner); order: modding community
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& akInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& akInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& akInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& akInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& akInfo, float afDelta);
};

class TESObjectREFR : public Unknown140bd9ab0RefBase, public ActorValueOwner {
};

class Actor : public TESObjectREFR {
public:
    const ActorValueInfo& GetActionCostActorValue() const;  // src: PC_PDB_2019 0x140df7770
};

// The player.
extern Actor* DAT_145aa4388;

// The keyword of the items whose use costs action points in VATS.
extern BGSKeyword* DAT_1459dcb78;

// src: f4decomp_symbols.json (the setting's real name)
extern SettingT<GameSettingCollection> fVATSAPCostStimpak;

// Sent when an item moves between containers.  src: PC_PDB_2019 (TESContainerChangedEvent)
struct TESContainerChangedEvent {
    uint32_t uiOldContainerFormID;
    uint32_t uiNewContainerFormID;
    uint32_t uiBaseObjFormID;
    int32_t iItemCount;
    uint32_t uiReferenceFormID;
    uint16_t usUniqueID;
};

namespace VATSMenuPrivate {

// The VATS menu's event object.  src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj); only this sink is modelled
class VatsMenuObj : public BSTEventSink<TESContainerChangedEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent& arEvent, BSTEventSource<TESContainerChangedEvent>*);
};

// Charges the player's action points when an item with the keyword leaves the player's inventory without going to
// another container.
// src: PC_PDB_2019 0x140bd9ab0
BSEventNotifyControl VatsMenuObj::ProcessEvent(const TESContainerChangedEvent& arEvent, BSTEventSource<TESContainerChangedEvent>*)
{
    if (arEvent.uiOldContainerFormID == DAT_145aa4388->iFormID && arEvent.uiNewContainerFormID == 0) {
        BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordForm(TESForm::GetFormByNumericID(arEvent.uiBaseObjFormID));
        if (pKeywords && pKeywords->HasKeyword(DAT_1459dcb78, nullptr)) {
            Actor* pPlayer = DAT_145aa4388;
            pPlayer->ModActorValue(2, pPlayer->GetActionCostActorValue(), -fVATSAPCostStimpak.uValue.f);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_140bd9ab0

// @f4 0x140bd9b60
namespace f4m_140bd9b60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_145a591e8;
extern int DAT_145a68ff8;
extern void* DAT_145a591e0;
extern void* DAT_145a68ff0;
Object3* FUN_140be7d00(void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bc3aa0();
void FUN_142bd12c0();

bool FUN_140bd9b60(void* apArg1, Object* apArg2)
{
    if ((DAT_145a591e8 & 1) == 0)
    {
        DAT_145a591e8 = DAT_145a591e8 | 1;
        FUN_141b41d40(&DAT_145a591e0, "Look");
        FUN_142936bcc(FUN_142bc3aa0);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a591e0)
    {
        if ((DAT_145a68ff8 & 1) == 0)
        {
            DAT_145a68ff8 = DAT_145a68ff8 | 1;
            FUN_141b41d40(&DAT_145a68ff0, "ChangePart");
            FUN_142936bcc(FUN_142bd12c0);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a68ff0)
        {
            Object3* result7 = (Object3*)FUN_140be7d00(DAT_145a68ff0);
            Object2* result8 = (Object2*)apArg2->vf2();
            if ((void*)result8->m0 != (void*)result7->m0 && apArg2->m10 != 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_140bd9b60

// @f4 0x140bd9f50
namespace f4m_140bd9f50 {
void FUN_140bdbab0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bd9f50(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x1188));
    if (value1 != 5) {
        FUN_140bdbab0((arg0 - 0xB0));
        *reinterpret_cast<uint32_t*>((arg1 + 0x24)) = 2;
        return;
    }
    *reinterpret_cast<uint32_t*>((arg1 + 0x24)) = 2;
}
}   // namespace f4m_140bd9f50
