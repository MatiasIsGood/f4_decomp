// src/f4staging/f4blk_140fe0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x140fe6300
namespace f4m_140fe6300 {
class HandleManager;
class NiAVObject;
class SpellItem;
class VATSCameraContext;
class Projectile;
class BSLight;
class TESIdleForm;
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class TESDeathEvent;
class BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESBoundObject; 0x68 bytes)
class TESBoundObject : public TESForm
{
public:
    // src: PC_PDB_2019 (the bounds and the rest of TESBoundObject, 20 to 68)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
};

// src: PC_PDB_2019 (TESFullName; 0x10 bytes)
class TESFullName
{
public:
    virtual ~TESFullName();

    void* fullName;             // 08  BSFixedString
};

// src: PC_PDB_2019 (TESModel)
class TESModel
{
public:
    virtual ~TESModel();
};

// src: PC_PDB_2019 (TESObjectWEAP: TESBoundObject at 0, TESFullName at 68, BGSModelMaterialSwap at 78)
// src: modding-community layout (the animation type at 2cf)
class TESObjectWEAP : public TESBoundObject, public TESFullName, public TESModel
{
public:
    // src: PC_PDB_2019 (the rest of BGSModelMaterialSwap, the other base sub-objects and the weapon data, 80 to 2c8)
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t unk118;                // 118
    uint64_t unk120;                // 120
    uint64_t unk128;                // 128
    uint64_t unk130;                // 130
    uint64_t unk138;                // 138
    uint64_t unk140;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    uint64_t unk158;                // 158
    uint64_t unk160;                // 160
    uint64_t unk168;                // 168
    uint64_t unk170;                // 170
    uint64_t unk178;                // 178
    uint64_t unk180;                // 180
    uint64_t unk188;                // 188
    uint64_t unk190;                // 190
    uint64_t unk198;                // 198
    uint64_t unk1a0;                // 1a0
    uint64_t unk1a8;                // 1a8
    uint64_t unk1b0;                // 1b0
    uint64_t unk1b8;                // 1b8
    uint64_t unk1c0;                // 1c0
    uint64_t unk1c8;                // 1c8
    uint64_t unk1d0;                // 1d0
    uint64_t unk1d8;                // 1d8
    uint64_t unk1e0;                // 1e0
    uint64_t unk1e8;                // 1e8
    uint64_t unk1f0;                // 1f0
    uint64_t unk1f8;                // 1f8
    uint64_t unk200;                // 200
    uint64_t unk208;                // 208
    uint64_t unk210;                // 210
    uint64_t unk218;                // 218
    uint64_t unk220;                // 220
    uint64_t unk228;                // 228
    uint64_t unk230;                // 230
    uint64_t unk238;                // 238
    uint64_t unk240;                // 240
    uint64_t unk248;                // 248
    uint64_t unk250;                // 250
    uint64_t unk258;                // 258
    uint64_t unk260;                // 260
    uint64_t unk268;                // 268
    uint64_t unk270;                // 270
    uint64_t unk278;                // 278
    uint64_t unk280;                // 280
    uint64_t unk288;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2a0;                // 2a0
    uint64_t unk2a8;                // 2a8
    uint64_t unk2b0;                // 2b0
    uint64_t unk2b8;                // 2b8
    uint64_t unk2c0;                // 2c0
    uint32_t unk2c8;                        // 2c8
    uint16_t unk2cc;                        // 2cc
    uint8_t unk2ce;                         // 2ce
    int8_t animationType;                   // 2cf
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count at 00)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;            // 00
};

// src: PC_PDB_2019 (TBO_InstanceData, the counted instance data of an object)
// src: modding-community layout (a virtual destructor, then its BSIntrusiveRefCounted base with the count at 08)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
// Drops its reference when it goes out of scope; the last reference deletes the object.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        // Q14: the pointer is read into a local once; testing and deleting through the member reads it again
        // after the count is dropped and is 20 bytes longer.
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;                 // 00
};

// src: PC_PDB_2019 (BGSObjectInstance: the object, then a counted pointer to its instance data)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                   // 00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;           // 00
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dffdd0
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    // src: PC_PDB_2019 0x140dffd00
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>, NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by its owner.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (drops the reference that a handle lookup added to the pointer it filled, when it goes out of
// scope; it is made only where the lookup found the reference)
template <class T>
class BSScopedHandleRelease
{
public:
    explicit BSScopedHandleRelease(NiPointer<T>& arspPointer) : rspPointer(arspPointer) {}
    ~BSScopedHandleRelease() { rspPointer->DecRefCount(); }

    NiPointer<T>& rspPointer;

private:
    BSScopedHandleRelease(const BSScopedHandleRelease&);
    BSScopedHandleRelease& operator=(const BSScopedHandleRelease&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (ActionPoints::Action)
namespace ActionPoints
{
    // The actions themselves are not used here.
    enum Action
    {
    };
}

// src: PC_PDB_2019 0x140699530 (ActionPoints::IsMeleeAttackAction)
bool FUN_140699530(ActionPoints::Action aeAction);

// src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        // src: reasoned name (no limb)
        LIMB_NONE = -1
    };
}

// src: PC_PDB_2019 (HitData; 0xe0 bytes, the size taken from the layout of VATSCommand)
// src: reasoned layout (16-byte aligned, as its offset in VATSCommand shows; the members are not used here and
// stand as 8-byte words)
class __declspec(align(16)) HitData
{
public:
    uint64_t unk00;       // 00
    uint64_t unk08;       // 08
    uint64_t unk10;       // 10
    uint64_t unk18;       // 18
    uint64_t unk20;       // 20
    uint64_t unk28;       // 28
    uint64_t unk30;       // 30
    uint64_t unk38;       // 38
    uint64_t unk40;       // 40
    uint64_t unk48;       // 48
    uint64_t unk50;       // 50
    uint64_t unk58;       // 58
    uint64_t unk60;       // 60
    uint64_t unk68;       // 68
    uint64_t unk70;       // 70
    uint64_t unk78;       // 78
    uint64_t unk80;       // 80
    uint64_t unk88;       // 88
    uint64_t unk90;       // 90
    uint64_t unk98;       // 98
    uint64_t unka0;       // a0
    uint64_t unka8;       // a8
    uint64_t unkb0;       // b0
    uint64_t unkb8;       // b8
    uint64_t unkc0;       // c0
    uint64_t unkc8;       // c8
    uint64_t unkd0;       // d0
    uint64_t unkd8;       // d8
};

// src: PC_PDB_2019 (VATSCommand: BSIntrusiveRefCounted at 00; 0x130 bytes)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    ActionPoints::Action eAction;             // 04
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    BGSBodyPartDefs::LIMB_ENUM eLimb;         // 0c
    NiAVObject* spAimAtObj;                   // 10  NiPointer<NiAVObject>
    HitData hitData;                          // 20
    SpellItem* pMeleeImpactEffect;            // 100
    float fActionPointCost;                   // 108
    float fMinActionTime;                     // 10c
    float fActionExecuteDelay;                // 110
    float fFakeShotFrequency;                 // 114
    float fDamageMult;                        // 118
    unsigned int uiLoadedAmmoCount;           // 11c
    unsigned char ucFireShots;                // 120
    bool bStranger : 1;                       // 121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;                      // 122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

static_assert(sizeof(VATSCommand) == 0x130, "VATSCommand is 0x130 bytes");

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410aeac0
    static float GetWeaponReach(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// src: PC_PDB_2019 (VATSUtils)
namespace VATSUtils
{
    // src: PC_PDB_2019 0x140fe7bb0
    bool SetupDeferredPath(const NiPointer<Actor>& arspActor, const NiPointer<TESObjectREFR>& arspTarget,
        float afDistance);
    // src: PC_PDB_2019 0x140fe7e10
    bool SetupDeferredClosePointPath(const NiPointer<Actor>& arspActor, const NiPointer<TESObjectREFR>& arspTarget,
        float afMinDistance, float afMaxDistance);
}

// src: PC_PDB_2019 0x143726c10
extern SettingT<GameSettingCollection> fVATSStrangerDistance;
// src: PC_PDB_2019 0x143726c28
extern SettingT<GameSettingCollection> fVATSStrangerMaxDistance;
// src: PC_PDB_2019 0x143726ca0
extern SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult;
// src: PC_PDB_2019 0x143726cb8
extern SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult;

// src: PC_PDB_2019 (BSTEventSink<WeaponFiredEvent> and the other event sinks of VATS)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>, at 20)
template <class T, class Buffer>
class BSTSingletonSDM
{
public:
    bool bInitialized;   // 00  src: reasoned name (the one byte of the singleton base)
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the allocator at 00, the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (VATS: four event sinks at 00 to 18, the singleton base at 20, CommandsA at 28)
class VATS : public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<ProjectileBeginUpdateEvent>,
    public BSTEventSink<TESHitEvent>, public BSTEventSink<TESDeathEvent>,
    public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 (VATS::VATS_MODE_ENUM)
    // The modes themselves are not used here.
    enum VATS_MODE_ENUM
    {
    };

protected:
    void SetupAttackerWarp(VATSCommand& arCommand);

public:
    BSTArray<BSTSmartPointer<VATSCommand> > CommandsA;   // 28
    VATS_MODE_ENUM eMode;                            // 40
    VATSCameraContext* pCameraContext;               // 48  a reference in the source
    float fCastingAfterKillDelay;                    // 50
    NiPointer<Projectile> spFirstProjectile;         // 58
    NiPointer<Projectile> spLastProjectile;          // 60
    float fFakeShotCounter;                          // 68
    TESIdleForm* pMeleeAttack;                       // 70
    NiPointer<BSLight> spVATSLight;                  // 78
    int iKillCount;                                  // 80
    float fMagicTimeSlowdown;                        // 84
    float fPlayerMagicTimeSlowdown;                  // 88
    NiPointer<TESObjectREFR> spVATSTarget;           // 90
    NiPointer<Actor> spVATSAttacker;                 // 98
    NiPointer<Actor> spStranger;                     // a0
};

// src: PC_PDB_2019 0x140fe6300
// Sets up the path on which VATS warps the attacker for a command: the stranger goes to a point close to the
// command's target, an attacker making a melee attack goes towards the VATS target until it is within the reach of
// its current weapon.
void VATS::SetupAttackerWarp(VATSCommand& arCommand)
{
    // Only a command that fires and is not played as a synced animation warps the attacker.
    if (arCommand.ucFireShots && !arCommand.bSyncedAnim) {
        // Look up the reference the command targets.
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arCommand.hTarget, spref);
        if (spref) {
            // Q14: the reference the lookup added is dropped through a holder that refers to spref itself and does
            // not test it again; one owning pointer with a destructor that tests for null tests it again before the
            // release (406 bytes), and a holder that copies the pointer keeps the copy in a stack slot of its own.
            BSScopedHandleRelease<TESObjectREFR> sprefRelease(spref);
            // The stranger always warps; any other attacker only for a melee attack.
            if (spVATSAttacker && (spVATSAttacker == spStranger || FUN_140699530(arCommand.eAction))) {
                if (spVATSAttacker == spStranger) {
                    // The stranger paths to a point near the target, between the two stranger distances.
                    VATSUtils::SetupDeferredClosePointPath(spVATSAttacker, spref, fVATSStrangerDistance.uValue.f,
                        fVATSStrangerMaxDistance.uValue.f);
                } else {
                    // The reach of the attacker's current weapon, scaled for hand to hand (no weapon) and for the
                    // animation types -1 to 6, is how close the attacker paths to the VATS target.
                    BGSObjectInstanceT<TESObjectWEAP> weapon = spVATSAttacker->GetCurrentWeapon(
                        spVATSAttacker->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)));
                    float fReach = CombatUtilities::GetWeaponReach(spVATSAttacker, weapon);
                    if (!weapon.pObject) {
                        fReach *= fVATSH2HWarpDistanceMult.uValue.f;
                    } else {
                        // Q14: the animation type is read into an int before the range test; tested on the byte
                        // member itself, as a range or as a switch over the same values, the test is done on the
                        // byte and the code is one byte shorter.
                        int iType = static_cast<TESObjectWEAP*>(weapon.pObject)->animationType;
                        if (iType >= -1 && iType <= 6)
                            fReach *= fVATSMeleeWarpDistanceMult.uValue.f;
                    }
                    VATSUtils::SetupDeferredPath(spVATSAttacker, spVATSTarget, fReach);
                }
            }
        }
    }
}
}   // namespace f4m_140fe6300

// @f4 0x140fe6510
namespace f4m_140fe6510 {
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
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
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        if (pOld != arPointer.m_pObject)
        {
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle) { iBits = arHandle.iBits; return *this; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle) { Handle::operator=(arHandle); return *this; }
};

class MagicItem;
namespace MagicSystem { enum CastingSource { kLeftHand = 0 }; }

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Unused250();
    virtual void Unused258();
    virtual void Unused260();
    virtual void Unused268();
    virtual void Unused270();
    virtual void Unused278();
    virtual void Unused280();
    virtual void Unused288();
    virtual void Unused290();
    virtual void Unused298();
    virtual void Unused2A0();
    virtual void Unused2A8();
    virtual void Unused2B0();
    virtual void Unused2B8();
    virtual void Unused2C0();
    virtual void Unused2C8();
    virtual void Unused2D0();
    virtual void Unused2D8();
    virtual void Unused2E0();
    virtual void Unused2E8();
    virtual void Unused2F0();
    virtual void Unused2F8();
    virtual void Unused300();
    virtual void Unused308();
    virtual void Unused310();
    virtual void Unused318();
    virtual void Unused320();
    virtual void Unused328();
    virtual void Unused330();
    virtual void Unused338();
    virtual void Unused340();
    virtual void Unused348();
    virtual void Unused350();
    virtual void Unused358();
    virtual void Unused360();
    virtual void Unused368();
    virtual void Unused370();
    virtual void Unused378();
    virtual void Unused380();
    virtual void Unused388();
    virtual void Unused390();
    virtual void Unused398();
    virtual void Unused3A0();
    virtual void Unused3A8();
    virtual void Unused3B0();
    virtual void Unused3B8();
    virtual void Unused3C0();
    virtual void Unused3C8();
    virtual void Unused3D0();
    virtual void Unused3D8();
    virtual void Unused3E0();
    virtual void Unused3E8();
    virtual void Unused3F0();
    virtual void Unused3F8();
    virtual void Unused400();
    virtual void Unused408();
    virtual void Unused410();
    virtual void Unused418();
    virtual void Unused420();
    virtual void Unused428();
    virtual void Unused430();
    virtual void Unused438();
    virtual void Unused440();
    virtual void Unused448();
    virtual void Unused450();
    virtual void Unused458();
    virtual void Unused460();
    virtual void Unused468();
    virtual void Unused470();
    virtual void Unused478();
    virtual void Unused480();
    virtual void Unused488();
    virtual void Unused490();
    virtual void Unused498();
    virtual void Unused4A0();
    virtual void Unused4A8();
    virtual void Unused4B0();
    virtual void Unused4B8();
    virtual void Unused4C0();
    virtual void Unused4C8();
    virtual void Unused4D0();
    virtual void Unused4D8();
    virtual void Unused4E0();
    virtual void Unused4E8();
    virtual void Unused4F0();
    virtual void Unused4F8();
    virtual void Unused500();
    virtual void Unused508();
    virtual void Unused510();
    virtual void Unused518();
    virtual void Unused520();
    virtual void Unused528();
    virtual void Unused530();
    virtual void Unused538();
    virtual void Unused540();
    virtual void Unused548();
    virtual void Unused550();
    virtual void Unused558();
    virtual void Unused560();
    virtual void Unused568();
    virtual void Unused570();
    virtual void Unused578();
    virtual void Unused580();
    virtual void Unused588();
    virtual void Unused590();
    virtual void Unused598();
    virtual void Unused5A0();
    virtual void Unused5A8();
    virtual void Unused5B0();
    virtual void Unused5B8();
    virtual void Unused5C0();
    virtual void Unused5C8();
    virtual void Unused5D0();
    virtual void Unused5D8();
    virtual void Unused5E0();
    virtual void Unused5E8();
    virtual void Unused5F0();
    virtual void Unused5F8();
    virtual void Unused600();
    virtual void Unused608();
    virtual void Unused610();
    virtual void Unused618();
    virtual void Unused620();
    virtual void Unused628();
    virtual void Unused630();
    virtual void Unused638();
    virtual void Unused640();

    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Projectile : public TESObjectREFR
{
public:
    virtual bool IsMissileProjectile();   // name is a guess; slot +0x648

    void AimProjectile();
    void UpdateInstant();
    void CalcVelocityVector();
    void Kill();

    bool IsAutoAim() const { return (uiFlags >> 21) & 1; }   // name is a guess
    bool IsInstant() const { return (uiFlags & 1) != 0; }   // name is a guess

    unsigned char pad010[0x1ac - 0x30];
    BSPointerHandle<TESObjectREFR> hDesiredTarget;   // +0x1ac, name is a guess
    unsigned char pad1b0[0x260 - 0x1b0];
    unsigned __int64 uiFlags;   // +0x260
};

namespace VATSUtils
{
    __declspec(noalias) void CreateAttackPredictionProjectile(NiPointer<Projectile>& arspProjectile);
    __declspec(noalias) void CreateSpellPredictionProjectile(MagicItem& arSpell, MagicSystem::CastingSource aeSource, NiPointer<Projectile>& arspProjectile);
    __declspec(noalias) void SimulatePredictionProjectile(Projectile& arProjectile, NiPointer<TESObjectREFR>& arspCollidee);
}

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

class VATS
{
public:
    TESObjectREFR* PredictRangedAttackCollision(TESObjectREFR& arTarget, MagicItem* apSpell, MagicSystem::CastingSource aeSource);

    unsigned char pad000[0xa8];
    NiPointer<Projectile> spPredictionProjectile;   // +0xa8
};

// src: PC_PDB_2019 0x140fe6510
TESObjectREFR* VATS::PredictRangedAttackCollision(TESObjectREFR& arTarget, MagicItem* apSpell, MagicSystem::CastingSource aeSource)
{
    NiPointer<TESObjectREFR> spcollidee;
    NiPointer<Projectile> spdummyProj;
    if (apSpell)
        VATSUtils::CreateSpellPredictionProjectile(*apSpell, aeSource, spdummyProj);
    else
        VATSUtils::CreateAttackPredictionProjectile(spdummyProj);

    if (spdummyProj)
    {

        if (spdummyProj->IsAutoAim())
        {
            spdummyProj->hDesiredTarget = arTarget.GetHandle();
            spdummyProj->AimProjectile();
        }
        if (spdummyProj->IsInstant())
            spdummyProj->UpdateInstant();
        spdummyProj->CalcVelocityVector();
        if (spdummyProj->IsMissileProjectile())
        {
            spPredictionProjectile = spdummyProj;
        }
        else
        {
            VATSUtils::SimulatePredictionProjectile(*spdummyProj, spcollidee);
            spdummyProj->Kill();
            DeferredDeleter::Add(spdummyProj->GetHandle());
        }
    }
    return spcollidee;
}
}   // namespace f4m_140fe6510

// @f4 0x140fe6b30
namespace f4m_140fe6b30 {
class TESForm;
class TESObjectWEAP;
class TESObjectREFR;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy) throw();
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = instanceData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class BGSEquipIndex {
public:
    unsigned int index;
};
extern BGSEquipIndex DAT_1458e2998;

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { CALCULATE_VATS_CRITICAL = 0x9b };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...) throw();
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class SpellItem;

class VATSCommand {
public:
    long refCount;
    int eAction;
    char actionData[0x100 - 8];
    SpellItem* pCriticalSpell;
    char playbackData[0x121 - 0x108];
    unsigned char bUnk0 : 1;
    unsigned char bHasCriticalSpell : 1;
    unsigned char bUnk2 : 3;
    unsigned char bCriticalFlags : 3;
    unsigned char ucFlags;
};

extern void FUN_1402bfcd0(VATSCommand* apPtr) throw();

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(T* apPtr) : ptr(apPtr) { _InterlockedIncrement(&apPtr->refCount); }
    ~BSTSmartPointer() { FUN_1402bfcd0(ptr); }
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> CommandPtr;

class VATS {
public:
    static bool IsValidForCritical(const VATSCommand& arCommand) throw();
protected:
    void ClearCurrentCamera() throw();
    void EvaluateCommand(const CommandPtr& aspCommand) throw();
    void SetNextAttackAsCritical();

    char eventSinks[0x28];
    struct {
        CommandPtr* data;
        unsigned __int64 capacity;
        unsigned int size;
    } CommandsA;
    char state[0x90 - 0x40];
    NiPointer<TESObjectREFR> spVATSTarget;
    NiPointer<Actor> spVATSAttacker;
    char state2[0xc9 - 0xa0];
    bool bApplyCritical;
};

// src: PC_PDB_2019 0x140fe6b30
void VATS::SetNextAttackAsCritical()
{
    bool bFound = false;
    if (spVATSAttacker) {
        for (unsigned int i = 0; i < CommandsA.size && !bFound; ++i) {
            VATSCommand* pCommand = CommandsA.data[i].ptr;
            if (IsValidForCritical(*pCommand)) {
                if (i == 0 || (i == 1 && CommandsA.data[0].ptr->eAction == 0xb))
                    ClearCurrentCamera();
                pCommand->ucFlags |= 2;
                pCommand->bCriticalFlags = 7;
                bApplyCritical = false;
                bFound = true;
                if (pCommand->eAction == 0) {
                    pCommand->pCriticalSpell = 0;
                    Actor* pAttacker = spVATSAttacker;
                    BGSObjectInstanceT<TESObjectWEAP> weapon = pAttacker->GetCurrentWeapon(DAT_1458e2998);
                    if (!weapon.object)
                        weapon = pAttacker->GetUnarmedWeapon();
                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::CALCULATE_VATS_CRITICAL, spVATSAttacker, &weapon, &spVATSTarget, &pCommand->pCriticalSpell);
                    pCommand->bHasCriticalSpell = pCommand->pCriticalSpell != 0;
                }
                EvaluateCommand(CommandPtr(pCommand));
            }
        }
    }
}
}   // namespace f4m_140fe6b30

// @f4 0x140fe6cf0
namespace f4m_140fe6cf0 {
class TESObjectREFR;
template <unsigned Bits, unsigned Shift> class BSUntypedPointerHandle {};
template <class T, class Base> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(const BSPointerHandle &other) : value(other.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
class TESObjectREFR {
public:
  ReferenceHandle GetHandle();
};
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern bool FUN_140811870(const BGSSynchronizedAnimationManager *,
                          const ReferenceHandle &);
extern float FUN_141b12ec0();
extern float DAT_143726c90;

template <class T> class BGSObjectInstanceT;
class TESObjectWEAP;
class BGSEquipIndex;
class Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  char referenceAndState[0x134];
  unsigned weaponState;
};
class TESObjectWEAP {
public:
  struct InstanceData {
    virtual ~InstanceData();
    long refCount;
    char weaponProperties[0x110 - 12];
    unsigned uiFlags;
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    char weaponSettings[0x137 - 0x114];
    char eType;
  };
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  TESObjectWEAP *object;
  TESObjectWEAP::InstanceData *instanceData;
  ~BGSObjectInstanceT() {
    TESObjectWEAP::InstanceData *held = instanceData;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
  bool TestFlag(unsigned bit) const {
    return instanceData ? instanceData->TestFlag(bit)
                        : object->WeaponData.TestFlag(bit);
  }
};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
extern const BGSEquipIndex DAT_1458e2998;

extern int FUN_140ca5b80(const Actor &);
extern bool FUN_140699520(int), FUN_140699530(int);
class BGSDefaultObjectManager {
public:
  char form[32];
  void *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0();
class TESActionData {
public:
  struct Methods {
    void *base[5];
    bool (*Process)(TESActionData *);
  } *methods;
  TESObjectREFR *source;
  TESObjectREFR *target;
  void *action;
  char output[56];
  unsigned uiFlags;
};
class VATSCommand {
public:
  unsigned refs;
  int eAction;
  char targeting[32 - 8];
  struct HitData {
    char impact[196];
    unsigned uiFlags;
    char remainder[24];
  } hitData;
  bool HitFlag(unsigned bit) const {
    return ((hitData.uiFlags >> bit) & 1) != 0;
  }
  char timing[0x120 - 0x100];
  unsigned char ucFireShots;
  bool bStranger : 1, bParalyzingPalm : 1, bLeftHandCast : 1,
      bExecuteAction : 1, bActionExecuteSuccess : 1,
      bNextShotCausesCritical : 1, bSpendCriticalCharge : 1,
      bAttackChanceHit : 1;
  bool bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1;
};
class VATS {
public:
  void QueryCommandAction(Actor &, VATSCommand &, TESActionData &);
};
// src: PC_PDB_2019 0x140fe6cf0
void VATS::QueryCommandAction(Actor &arActor, VATSCommand &arCommand,
                              TESActionData &arActionData) {
  if (!arCommand.bExecuteAction)
    return;
  arCommand.bSyncedAnim = false;
  arActionData.uiFlags = 1;
  const bool melee = FUN_140699530(arCommand.eAction);
  if (!arCommand.bActionExecuteSuccess && melee && arActionData.target) {
    BGSSynchronizedAnimationManager *manager = DAT_1459d7608;

    if (!FUN_140811870(manager, arActionData.target->GetHandle())) {
      if (arCommand.HitFlag(5)) {
        if (!arCommand.bCriticalAttack) {
          float chance = DAT_143726c90;
          if (FUN_141b12ec0() > chance)
            goto checkSync;
        }
        arActionData.action = FUN_14006b2a0().objects[62];
        arCommand.bSyncedAnim = arActionData.methods->Process(&arActionData);
      }
    checkSync:
      if (arCommand.bSyncedAnim) {
        (&arCommand.hitData.uiFlags)[0] |= 32;
        if (arCommand.ucFireShots)
          --arCommand.ucFireShots;
      }
    }
  }
  if (arCommand.bSyncedAnim)
    return;
  int action;
  if (FUN_140699520(arCommand.eAction) &&
      (arActor.weaponState & 0x3c000) != 0x10000) {
    if (melee && arCommand.bCriticalAttack)
      action = 59;
    else {
      action = FUN_140ca5b80(arActor);
      if (action >= 394)
        return;
    }
  } else if (arCommand.eAction == 5)
    action = 108;
  else if (arCommand.eAction == 11)
    action = 110;
  else
    return;
  BGSObjectInstanceT<TESObjectWEAP> weapon =
      arActor.GetCurrentWeapon(DAT_1458e2998);
  if (weapon.object) {
    if (weapon.TestFlag(9)) {
      if (action == 110)
        action = 143;
      else if (action == 114) {
        if (weapon.TestFlag(15))
          action = 116;
        else if (weapon.object->WeaponData.eType == 9)
          action = 113;
      }
    } else if ((weapon.TestFlag(11)) && action == 115)
      action = 113;
  }
  arActionData.action = FUN_14006b2a0().objects[action];
  arActionData.methods->Process(&arActionData);
}
}   // namespace f4m_140fe6cf0
