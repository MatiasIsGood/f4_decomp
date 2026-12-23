// src/f4staging/f4blk_140e60000_e_f4_mbsintrusiverefcounted-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <stddef.h>

// @f4 0x140e6ee50
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e6ee50 {
// src: PC_PDB_2019 0x140e6ee50
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) {
        if (apObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    static void Release(T* apObject) {
        if (apObject && apObject->DecRef() == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() {
        RefCountPolicy<T>::Release(pPtr);
    }
    BSTSmartPointer& operator=(BSTSmartPointer&& arOther) {
        if (pPtr != arOther.pPtr) {
            T* pTemp = pPtr;
            pPtr = arOther.pPtr;
            arOther.pPtr = pTemp;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T>
class AnimationStanceFireLocationData {
public:
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    void FUN_1416afe80();
    ~AnimationStanceFireLocationData() {
        FUN_1416afe80();
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void DestructItems(unsigned int auiStart, unsigned int auiCount) {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            pItems[i].~T();
        }
    }
    void Clear() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

class NiAVObject {
public:
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    NiTransform m_World;
};

class IAnimationStanceData : public BSIntrusiveRefCounted {
public:
    virtual ~IAnimationStanceData();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void GenerateFireLocationDataArray(
        unsigned int auiKey,
        const NiAVObject* apRoot,
        const NiPoint3& arFireLocationOffset,
        BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arOutArray);
};

struct MiddleHighProcessData {
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0a0;
    unsigned long long unk0a8;
    unsigned long long unk0b0;
    unsigned long long unk0b8;
    unsigned long long unk0c0;
    unsigned long long unk0c8;
    unsigned long long unk0d0;
    unsigned long long unk0d8;
    unsigned long long unk0e0;
    unsigned long long unk0e8;
    unsigned long long unk0f0;
    unsigned long long unk0f8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned long long unk2c8;
    unsigned long long unk2d0;
    unsigned long long unk2d8;
    unsigned long long unk2e0;
    unsigned long long unk2e8;
    unsigned long long unk2f0;
    unsigned long long unk2f8;
    unsigned long long unk300;
    unsigned long long unk308;
    unsigned long long unk310;
    unsigned long long unk318;
    unsigned long long unk320;
    unsigned long long unk328;
    unsigned long long unk330;
    unsigned long long unk338;
    unsigned long long unk340;
    unsigned long long unk348;
    BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> spStanceData;
};

class AIProcess {
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    bool GetStanceData(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& arOutData) const;
};

class TESRace;

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

namespace ActorUtils {
    const BSFixedString& GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex);
}

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestFirst, bool abRecursive);
};

class BipedAnim {
public:
    unsigned long long unk000;
    NiAVObject* pRoot;
};

class Actor {
public:
    virtual void vfunc000(); virtual void vfunc008(); virtual void vfunc010(); virtual void vfunc018();
    virtual void vfunc020(); virtual void vfunc028(); virtual void vfunc030(); virtual void vfunc038();
    virtual void vfunc040(); virtual void vfunc048(); virtual void vfunc050(); virtual void vfunc058();
    virtual void vfunc060(); virtual void vfunc068(); virtual void vfunc070(); virtual void vfunc078();
    virtual void vfunc080(); virtual void vfunc088(); virtual void vfunc090(); virtual void vfunc098();
    virtual void vfunc0a0(); virtual void vfunc0a8(); virtual void vfunc0b0(); virtual void vfunc0b8();
    virtual void vfunc0c0(); virtual void vfunc0c8(); virtual void vfunc0d0(); virtual void vfunc0d8();
    virtual void vfunc0e0(); virtual void vfunc0e8(); virtual void vfunc0f0(); virtual void vfunc0f8();
    virtual void vfunc100(); virtual void vfunc108(); virtual void vfunc110(); virtual void vfunc118();
    virtual void vfunc120(); virtual void vfunc128(); virtual void vfunc130(); virtual void vfunc138();
    virtual void vfunc140(); virtual void vfunc148(); virtual void vfunc150(); virtual void vfunc158();
    virtual void vfunc160(); virtual void vfunc168(); virtual void vfunc170(); virtual void vfunc178();
    virtual void vfunc180(); virtual void vfunc188(); virtual void vfunc190(); virtual void vfunc198();
    virtual void vfunc1a0(); virtual void vfunc1a8(); virtual void vfunc1b0(); virtual void vfunc1b8();
    virtual void vfunc1c0(); virtual void vfunc1c8(); virtual void vfunc1d0(); virtual void vfunc1d8();
    virtual void vfunc1e0(); virtual void vfunc1e8(); virtual void vfunc1f0(); virtual void vfunc1f8();
    virtual void vfunc200(); virtual void vfunc208(); virtual void vfunc210(); virtual void vfunc218();
    virtual void vfunc220(); virtual void vfunc228(); virtual void vfunc230(); virtual void vfunc238();
    virtual void vfunc240(); virtual void vfunc248(); virtual void vfunc250(); virtual void vfunc258();
    virtual void vfunc260(); virtual void vfunc268(); virtual void vfunc270(); virtual void vfunc278();
    virtual void vfunc280(); virtual void vfunc288(); virtual void vfunc290(); virtual void vfunc298();
    virtual void vfunc2a0(); virtual void vfunc2a8(); virtual void vfunc2b0(); virtual void vfunc2b8();
    virtual void vfunc2c0(); virtual void vfunc2c8(); virtual void vfunc2d0(); virtual void vfunc2d8();
    virtual void vfunc2e0(); virtual void vfunc2e8(); virtual void vfunc2f0(); virtual void vfunc2f8();
    virtual void vfunc300(); virtual void vfunc308(); virtual void vfunc310(); virtual void vfunc318();
    virtual void vfunc320(); virtual void vfunc328(); virtual void vfunc330(); virtual void vfunc338();
    virtual void vfunc340(); virtual void vfunc348(); virtual void vfunc350(); virtual void vfunc358();
    virtual void vfunc360(); virtual void vfunc368(); virtual void vfunc370(); virtual void vfunc378();
    virtual void vfunc380(); virtual void vfunc388(); virtual void vfunc390(); virtual void vfunc398();
    virtual void vfunc3a0(); virtual void vfunc3a8(); virtual void vfunc3b0(); virtual void vfunc3b8();
    virtual void vfunc3c0(); virtual void vfunc3c8(); virtual void vfunc3d0(); virtual void vfunc3d8();
    virtual void vfunc3e0(); virtual void vfunc3e8(); virtual void vfunc3f0(); virtual void vfunc3f8();
    virtual void vfunc400(); virtual void vfunc408(); virtual void vfunc410(); virtual void vfunc418();
    virtual void vfunc420(); virtual void vfunc428(); virtual void vfunc430(); virtual void vfunc438();
    virtual void vfunc440(); virtual void vfunc448(); virtual void vfunc450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void vfunc468(); virtual void vfunc470(); virtual void vfunc478(); virtual void vfunc480();
    virtual TESRace* GetRace() const;
    virtual void vfunc490(); virtual void vfunc498(); virtual void vfunc4a0(); virtual void vfunc4a8();
    virtual void vfunc4b0(); virtual void vfunc4b8(); virtual void vfunc4c0(); virtual void vfunc4c8();
    virtual void vfunc4d0(); virtual void vfunc4d8(); virtual void vfunc4e0(); virtual void vfunc4e8();
    virtual void vfunc4f0(); virtual void vfunc4f8(); virtual void vfunc500(); virtual void vfunc508();
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;

    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0a0;
    unsigned long long unk0a8;
    unsigned long long unk0b0;
    unsigned long long unk0b8;
    unsigned long long unk0c0;
    unsigned long long unk0c8;
    unsigned long long unk0d0;
    unsigned long long unk0d8;
    unsigned long long unk0e0;
    unsigned long long unk0e8;
    unsigned long long unk0f0;
    unsigned long long unk0f8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned long long unk2c8;
    unsigned long long unk2d0;
    unsigned long long unk2d8;
    unsigned long long unk2e0;
    unsigned long long unk2e8;
    unsigned long long unk2f0;
    unsigned long long unk2f8;
    AIProcess* pCurrentProcess;
};

enum WEAPON_ATTACK_TYPE {
    WEAPON_ATTACK_TYPE_NONE = 0
};

class TESObjectWEAP {
public:
    struct InstanceData;
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0a0;
    unsigned long long unk0a8;
    unsigned long long unk0b0;
    unsigned long long unk0b8;
    unsigned long long unk0c0;
    unsigned long long unk0c8;
    unsigned long long unk0d0;
    unsigned long long unk0d8;
    unsigned long long unk0e0;
    unsigned long long unk0e8;
    unsigned long long unk0f0;
    unsigned long long unk0f8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned int unk2c8;
    unsigned short unk2cc;
    unsigned char unk2ce;
    signed char eWeaponType;

    bool IsRangedWeapon() const {
        int iType = eWeaponType;
        return iType < -1 || iType > 6;
    }

    NiAVObject* GetFireNode(NiAVObject* apRoot, NiAVObject* apWeaponNode, bool abFirstPerson) const;
    WEAPON_ATTACK_TYPE GetWeaponAttackType(const InstanceData* apInstanceData) const;
};

template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    const typename T::InstanceData* pInstanceData;
};

unsigned int GetStanceFireLocationKey(unsigned int auiStance, unsigned int auiAttackType, unsigned int auiEquipIndex);

class TESAmmo;
class AimModel;
class MuzzleFlash;

class EquippedWeaponData {
public:
    unsigned long long unk000;
    unsigned long long unk008;
    TESAmmo* pAmmo;
    unsigned int uiAmmoCount;
    unsigned int unk01c;
    AimModel* pAimModel;
    MuzzleFlash* pMuzzleFlash;
    NiAVObject* pFireNode;
    unsigned int eAttackState;
    unsigned int unk03c;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator> FireLocationArray;

    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

// Transforms a world-space offset into the weapon bone local frame via rotation transpose.
static inline NiPoint3 MultiplyTranspose(const NiMatrix3& arMat, const NiPoint3& arPt) {
    NiPoint3 kResult;
    // Q14: component assignment order matches original SSE scheduling
    kResult.y = arPt.x * arMat.m_pEntry[1].v.x + arPt.y * arMat.m_pEntry[1].v.y + arPt.z * arMat.m_pEntry[1].v.z;
    kResult.z = arPt.x * arMat.m_pEntry[2].v.x + arPt.y * arMat.m_pEntry[2].v.y + arPt.z * arMat.m_pEntry[2].v.z;
    kResult.x = arPt.x * arMat.m_pEntry[0].v.x + arPt.y * arMat.m_pEntry[0].v.y + arPt.z * arMat.m_pEntry[0].v.z;
    return kResult;
}

void EquippedWeaponData::GenerateFireLocationData(
    const Actor& arActor,
    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
    BGSEquipIndex aEquipIndex)
{
    BSTSmartPointer<IAnimationStanceData> spstanceData;
    AIProcess* pProcess = arActor.pCurrentProcess;
    if (pProcess->GetStanceData(spstanceData) &&
        arWeapon.pObject->IsRangedWeapon())
    {
        NiPoint3 fireLocationOffset = NiPoint3::ZERO;
        BGSEquipIndex equipIdx = aEquipIndex; // Q14: local copy keeps equip index in register across GetCurrentBiped/GetRace
        const BSTSmartPointer<BipedAnim>& spBiped = arActor.GetCurrentBiped();
        const BSFixedString& weaponBoneName = ActorUtils::GetWeaponBoneName(*arActor.GetRace(), equipIdx);
        NiAVObject* pWeaponNode = spBiped ? BSUtilities::GetObjectByName(spBiped->pRoot, weaponBoneName, true, true) : 0;
        NiAVObject* pFire = pFireNode;
        if (!pFire) {
            if (pWeaponNode) {
                TESObjectWEAP* pWeap = arWeapon.pObject;
                pFire = pWeap->GetFireNode(arActor.Get3D(), pWeaponNode, true);
            } else {
                pFire = 0;
            }
        }
        pFireNode = pFire;
        if (pWeaponNode && pFireNode) {
            NiPoint3 kDelta = pFireNode->m_World.m_Translate - pWeaponNode->m_World.m_Translate;
            fireLocationOffset = MultiplyTranspose(pWeaponNode->m_World.m_Rotate, kDelta);
        }
        WEAPON_ATTACK_TYPE eAttackType = arWeapon.pObject->GetWeaponAttackType(arWeapon.pInstanceData);
        unsigned int uiKey = GetStanceFireLocationKey(0, eAttackType, aEquipIndex.uiIndex);
        spstanceData->GenerateFireLocationDataArray(uiKey, arActor.Get3D(false), fireLocationOffset, FireLocationArray);
    } else {
        FireLocationArray.Clear();
    }
}

// @f4-second-body 0x140e72820
bool AIProcess::GetStanceData(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& arOutData) const {
    arOutData = pMiddleHigh ? pMiddleHigh->spStanceData : BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>();
    return arOutData != 0;
}

static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor::pCurrentProcess");
static_assert(offsetof(TESObjectWEAP, eWeaponType) == 0x2cf, "TESObjectWEAP::eWeaponType");
static_assert(offsetof(NiAVObject, m_World) == 0x70, "NiAVObject::m_World");
static_assert(offsetof(EquippedWeaponData, pFireNode) == 0x30, "EquippedWeaponData::pFireNode");
static_assert(offsetof(EquippedWeaponData, FireLocationArray) == 0x40, "EquippedWeaponData::FireLocationArray");
static_assert(offsetof(MiddleHighProcessData, spStanceData) == 0x350, "MiddleHighProcessData::spStanceData");
static_assert(sizeof(BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >) == 0x30, "FireLocationArray entry size");
}   // namespace f4m_140e6ee50
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
