// src/f4staging/f4blk_140fe0000_1_f4_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "ActorValue.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140fe15b0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("VPAD8")
namespace f4m_140fe15b0 {
#define VPAD8(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7();

#define NIPOINT3A_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) : m_pObject(p) {
        AddRef(m_pObject);
    }
    NiPointer(const NiPointer& o) {
        T* value = o.m_pObject;
        AddRef(value);
        m_pObject = value;
    }
    void Release(T* p) { if (p) p->DecRefCount(); }
    void AddRef(T* p) { if (p) p->IncRefCount(); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            AddRef(p);
            m_pObject = p;
            Release(old);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct HandleEntry {
    unsigned state;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    unsigned value = aHandle.iBits;
    if (value) {
        unsigned index = value & 0x1fffff;
        unsigned age = value & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != 0;
}

extern const __m128 DAT_142c4a520;

static inline float Length(const NiPoint3A& delta)
{
    __m128 v = _mm_load_ps(&delta.x);
    __m128 squares = _mm_mul_ps(v, v);
    __m128 zy = _mm_shuffle_ps(squares, squares, 0x66);
    squares = _mm_add_ss(squares, zy);
    zy = _mm_shuffle_ps(zy, zy, 0x55);
    squares = _mm_add_ss(squares, zy);
    squares = _mm_shuffle_ps(squares, squares, 0);
    __m128 length = _mm_sqrt_ps(squares);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
}

static inline float Distance(const NiPoint3A& a, const NiPoint3A& b)
{
    __declspec(align(16)) NiPoint3A delta = a - b;
    return Length(delta);
}

static inline float GetValue(const Actor* actor, const ActorValueInfo& info)
{
    return actor->GetActorValue(info);
}

struct ActorMethods {
    void* slots[192];
    bool (*IsDead)(const Actor*, bool);
};

static inline bool IsDead(const Actor* actor)
{
    return (*reinterpret_cast<const ActorMethods* const*>(actor))->IsDead(actor, false);
}

static inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

class TESObjectWEAP;
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    void DeleteThis() { delete this; }
};

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(reinterpret_cast<long*>(&data->uiRefCount)) == 0)
            data->DeleteThis();
    }
};

class BGSEquipIndex {
public:
    unsigned uiIndex;
};
extern BGSEquipIndex DAT_1458e2998;

class MagicItem;
class bhkCharacterController {
public:
    char pad[0x300];
    unsigned iFlags;
    bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
};

// The caller passes the result buffer after the object and reads the returned pointer.
extern RefHandle& FUN_140411410(TESObjectREFR* self, RefHandle& result);
// The returned instance lives in a caller-owned buffer passed before the equipment index.
extern BGSObjectInstanceT<TESObjectWEAP>& FUN_140dffd00(const Actor* self, BGSObjectInstanceT<TESObjectWEAP>& result, BGSEquipIndex aEquipIndex);

class PlayerCharacter : public Actor {};
extern PlayerCharacter* DAT_145aa4388;

extern bool FUN_140024370(const Actor*);
extern bhkCharacterController* FUN_140d73a00(const Actor*);
extern bool FUN_140e13a10(const Actor*);
extern bool FUN_140078b20(MagicItem*);
extern void FUN_140efe5b0(const PlayerCharacter*, NiPointer<Actor>&);
extern bool FUN_140023870(const ActorHandle&, NiPointer<Actor>&);
extern void FUN_140efd420(PlayerCharacter*, float, bool);
extern bool FUN_140e03ea0(Actor*);
extern bool FUN_140e140f0(Actor*, Actor*, MagicItem*, bool, float&, float&, bool);

extern ActorHandle DAT_1438cce04;

inline NiPointer<Actor> GetNullActor()
{
    NiPointer<Actor> result;
    ActorHandle handle(DAT_1438cce04);
    FUN_140023870(handle, result);
    return result;
}

struct BGSProjectileData {
    char pad[0xc];
    float fRange;
};
class BGSProjectile {
public:
    char pad[0xc0];
    BGSProjectileData Data;
};
class EffectSetting;
extern EffectSetting* FUN_140078040(MagicItem*);
extern BGSProjectile* FUN_14006fea0(EffectSetting*, bool);

class MagicItem {
public:
    VPAD8(magic00)
    VPAD8(magic01)
    VPAD8(magic02)
    VPAD8(magic03)
    VPAD8(magic04)
    VPAD8(magic05)
    VPAD8(magic06)
    VPAD8(magic07)
    VPAD8(magic08)
    VPAD8(magic09)
    VPAD8(magic10)
    VPAD8(magic11)
    VPAD8(magic12)
    virtual void magicx0();
    // Both virtual calls return enum values tested as 32-bit integers.
    virtual int GetCastingTypeImpl() const;
    virtual void magicx1();
    virtual int GetDeliveryImpl() const;
    int GetCastingType() const { return GetCastingTypeImpl(); }
    int GetDelivery() const { return GetDeliveryImpl(); }
};

class ActorMagicCaster {
public:
    VPAD8(caster00)
    VPAD8(caster01)
    virtual void casterx0();
    virtual void casterx1();
    virtual void casterx2();
    virtual void casterx3();
    virtual void casterx4();
    virtual void casterx5();
    // The virtual call returns the casting source in a 32-bit register.
    virtual int GetCastingSourceImpl() const;
    int GetCastingSource() const { return GetCastingSourceImpl(); }
    char pad[0x20];
    MagicItem* pCurrentSpell;
};

class ViewCasterBase {
public:
    RefHandle FUN_1409dddf0() const;
};
extern ViewCasterBase* DAT_1458e2b30;

struct IdentifyNearestCombatantFunctor {
    NiPointer<Actor> spNearest;
    float fNearestDistance;
    IdentifyNearestCombatantFunctor() : spNearest(GetNullActor()), fNearestDistance(6250000.0f) {}
};

struct WouldKillAllCombatantsAlreadyHaveTargetFunctor {
    MagicItem* pSpell;
    bool bDualCast;
    bool bResult;
    WouldKillAllCombatantsAlreadyHaveTargetFunctor(MagicItem* apSpell, bool abDualCast) : pSpell(apSpell), bDualCast(abDualCast), bResult(true) {}
};

struct WouldKillAllCombatantsIdentifyNearestTargetFunctor {
    MagicItem* pSpell;
    NiPointer<Actor> spNearest;
    float fNearestDistance;
    bool bDualCast;
    bool bFound;
    WouldKillAllCombatantsIdentifyNearestTargetFunctor(MagicItem* apSpell, bool abDualCast)
        : pSpell(apSpell), spNearest(GetNullActor()), fNearestDistance(6250000.0f), bDualCast(abDualCast), bFound(false) {}
};

class CombatManager;
extern CombatManager* DAT_1459d9dc8;
extern int FUN_140fea640(CombatManager*, IdentifyNearestCombatantFunctor&, Actor*);
extern int FUN_140fea6d0(CombatManager*, WouldKillAllCombatantsAlreadyHaveTargetFunctor&, Actor*);
extern int FUN_140fea760(CombatManager*, WouldKillAllCombatantsIdentifyNearestTargetFunctor&, Actor*);
extern unsigned FUN_141084ef0(const CombatManager*, Actor*);

class VATSCommand;
extern void FUN_1402bfcd0(VATSCommand*);

class VATSCommand : public BSIntrusiveRefCounted {
public:
    int eAction;
    RefHandle hTarget;
    char actionData[0x114];
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    char pad[0xe];
    VATSCommand();
    static __forceinline void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

template <class T, template<class> class Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer(T* p) : m_pObject(p) {
        if (m_pObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->uiRefCount));
    }
    ~BSTSmartPointer() { FUN_1402bfcd0(m_pObject); }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

extern Setting DAT_1437b30b8;
extern Setting DAT_1437b3100;
extern Setting DAT_1437b30e8;
extern Setting DAT_1437b3130;
extern Setting DAT_1437b3118;

template <class T>
inline T Clamp(T value, T low, T high)
{
    return value > high ? high : (value >= low ? value : low);
}

class Projectile;
class VATS {
public:
    void ProcessSpell(ActorMagicCaster& arCaster);
    void FUN_140fe1d30(VATSCommand& arCommand, bool abForce);
    bool FUN_140fe6840(Actor* apAttacker, Actor* apTarget, TESObjectWEAP* apWeapon);
    // The casting source enum occupies the fourth integer argument.
    TESObjectREFR* FUN_140fe6510(TESObjectREFR& arTarget, MagicItem* apSpell, int aeSource);

    char sinks[0x40];
    int eMode;
    char pad0[0x64];
    NiPointer<Projectile> spPredictionProjectile;
};

// src: PC_PDB_2019 0x140fe15b0
void VATS::ProcessSpell(ActorMagicCaster& arCaster)
{
    if (eMode != 0 || DAT_1437b30b8.uValue.b || FUN_140024370(DAT_145aa4388))
        return;
    bhkCharacterController* pController = FUN_140d73a00(DAT_145aa4388);
    if (!pController || !pController->HasFlag(8) || spPredictionProjectile || !arCaster.pCurrentSpell)
        return;

    bool bDualCast = FUN_140e13a10(DAT_145aa4388);
    MagicItem* pSpell = arCaster.pCurrentSpell;
    NiPointer<Actor> sppickRef;
    int eType = 0;
    if (pSpell->GetCastingType() == 1 && pSpell->GetDelivery() == 0 && FUN_140078b20(pSpell))
        eType = 1;
    else if (pSpell->GetCastingType() == 2 && pSpell->GetDelivery() == 2)
        eType = 2;
    FUN_140efe5b0(DAT_145aa4388, sppickRef);

    Actor* pTarget;
    if (eType == 1) {
        if (DAT_1437b3100.uValue.b) {
            if (sppickRef) {
                pTarget = sppickRef;
            } else {
                IdentifyNearestCombatantFunctor functor;
                FUN_140fea640(DAT_1459d9dc8, functor, DAT_145aa4388);
                pTarget = functor.spNearest;
            }
        } else if (sppickRef) {
            WouldKillAllCombatantsAlreadyHaveTargetFunctor functor(pSpell, bDualCast);
            FUN_140fea6d0(DAT_1459d9dc8, functor, DAT_145aa4388);
            pTarget = functor.bResult ? sppickRef : nullptr;
        } else {
            WouldKillAllCombatantsIdentifyNearestTargetFunctor functor(pSpell, bDualCast);
            FUN_140fea760(DAT_1459d9dc8, functor, DAT_145aa4388);
            pTarget = functor.bFound ? functor.spNearest.m_pObject : 0;
        }
    } else {
        if (FUN_141084ef0(DAT_1459d9dc8, DAT_145aa4388) > 1 && !DAT_1437b30e8.uValue.b)
            return;
        float fRange;
        EffectSetting* pEffect = FUN_140078040(pSpell);
        if (pEffect) {
            BGSProjectile* pProjectile = FUN_14006fea0(pEffect, bDualCast);
            if (pProjectile)
                fRange = Clamp(pProjectile->Data.fRange, 0.0f, 10000.0f);
            else
                fRange = 0.0f;
        } else {
            fRange = 0.0f;
        }
        bool bViewPick = false;
        if (!sppickRef && eType != 2) {
            RefHandle hviewPickRef = DAT_1458e2b30->FUN_1409dddf0();
            if (hviewPickRef.iBits) {
                NiPointer<TESObjectREFR> spviewPickRef;
                FUN_14000ab60(hviewPickRef, spviewPickRef);
                sppickRef = AsActor(spviewPickRef);
                bViewPick = sppickRef != 0;
            }
            if (!sppickRef) {
                FUN_140efd420(DAT_145aa4388, fRange, false);
                FUN_140efe5b0(DAT_145aa4388, sppickRef);
                FUN_140efd420(DAT_145aa4388, 0.0f, false);
            }
        }
        float fdelay = 0.0f;
        float fdamage = 0.0f;
        if (!sppickRef)
            return;
        if (IsDead(sppickRef))
            return;
        if ((FUN_140e03ea0(sppickRef) || !FUN_140e140f0(sppickRef, DAT_145aa4388, pSpell, bDualCast, fdelay, fdamage, false) || fdelay > 0.0f)
            && !DAT_1437b3100.uValue.b)
            return;
        if (!FUN_140fe6840(DAT_145aa4388, sppickRef, 0) && DAT_1437b3130.uValue.b)
            return;
        if (eType == 2) {
            Actor* pActor = AsActor(sppickRef);
            if (!pActor)
                sppickRef = 0;
            else if (fdamage > GetValue(pActor, *ActorValue::QInstance().pHEALTH) * 2.0f
                || Distance(DAT_145aa4388->data.Location, sppickRef->data.Location) > fRange)
                sppickRef = 0;
        } else if (eType == 0 && !bViewPick) {
            Actor* target = sppickRef;
            if (target != FUN_140fe6510(*target, pSpell, arCaster.GetCastingSource()) || DAT_1437b3118.uValue.b)
                sppickRef = 0;
        }
        if (!sppickRef)
            return;
        pTarget = AsActor(sppickRef);
    }

    if (pTarget) {
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCommand(new VATSCommand);
        RefHandle handle;
        const RefHandle& hTarget = FUN_140411410(pTarget, handle);
        {
            BGSObjectInstanceT<TESObjectWEAP> weapon;
            FUN_140dffd00(DAT_145aa4388, weapon, DAT_1458e2998);
        }
        spCommand->eAction = 3;
        spCommand->hTarget = hTarget;
        spCommand->bActionExecuteSuccess = false;
        spCommand->ucFireShots = 1;
        FUN_140fe1d30(*spCommand, false);
    }
}
}   // namespace f4m_140fe15b0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("VPAD8")
