// src/f4staging/f4blk_1409b0000_6_f5_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include <float.h>
#include <math.h>

// @f4 0x1409b6040
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409b6040 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern float DAT_145a5d0d0;

class Actor;
class BGSKeyword;
class CombatController;
class CombatGroup;
class ActorValueInfo;
class TESBoundObject : public TESForm
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xc0 - 0x20];
    OBJ_REFR data;
    uint8_t unknown0e8[0x110 - 0xe8];
    const BGSKeyword* CheckKeywordAttraction(const TESObjectREFR& arOther) const;
    bool IsAnOwner(const Actor* apActor, bool abFlag1, bool abFlag2) const;
};

class CombatGroup
{
public:
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

class CombatController
{
public:
    uint8_t unknown000[0x40];
    CombatGroup* pCombatGroup;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x328 - 0x110];
    CombatController* pCombatController;
    uint8_t unknown330[0x490 - 0x330];
    bool CanAimAtPoint(const NiPoint3& arPoint, float afTolerance) const;
    float GetDamagePerSecond(Actor* apTarget);
    float GetArmorRating() const;
};

class CombatRange
{
public:
    float fMinRange;
    float fMaxRange;
};

class BGSExplosionData
{
public:
    uint8_t unknown000[0x48];
    float fDamage;
    float fInnerRadius;
    float fOuterRadius;
};

class BGSExplosion : public TESForm
{
public:
    uint8_t unknown020[0xd8 - 0x20];
    BGSExplosionData Data;
};

class BGSAttractionRule
{
public:
    uint8_t unknown000[0x2d];
    uint8_t unknown02d;
};

class BGSKeyword
{
public:
    static BGSAttractionRule* GetAttractionRuleForKeyword(const BGSKeyword* apKeyword);
};

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    struct Iter
    {
        T* p;
        explicit Iter(T* q) : p(q) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        Iter& operator++() { ++p; return *this; }
        bool operator!=(const Iter& o) const { return p != o.p; }
    };
    Iter begin() { T* first = static_cast<T*>(this->data); if (!this->size) first = 0; return Iter(first); }
    Iter end() { T* last; if (!this->size) last = 0; else last = static_cast<T*>(this->data) + this->size; return Iter(last); }
};

class DestructibleObjectData
{
public:
    uint8_t unknown000[5];
    uint8_t unknown005;
};

class BGSDestructibleObjectForm
{
public:
    uint8_t unknown000[8];
    DestructibleObjectData* pData;
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    static bool CalculateDangerousExplosionResults(TESObjectREFR& arReference, float afDPS, float afTime, BSScrapArray<BSTTuple<BGSExplosion*, float> >& arArray);
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apReference, const NiPoint3& arPoint);
    static float CalculateBoundDistanceSquared(const TESObjectREFR& arReference, const NiPoint3& arPoint);
};

class CombatFormulas
{
public:
    static float CalcExplosionPower(float afInnerRadius, float afOuterRadius, float afDistance);
    static float CalcResistedPercentage(const ActorValueInfo& arInfo, float afDamage, float afArmorRating);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t unknown000[0xa8];
    ActorValueInfo* pDAMAGE_RESISTANCE;
};

extern SettingT<GameSettingCollection> fCombatAlternateTargetSearchDistance;
extern SettingT<GameSettingCollection> fCombatAlternateTargetSearchBoundDistance;
extern SettingT<GameSettingCollection> fCombatAlternateTargetDPSMult;
extern SettingT<GameSettingCollection> fCombatAlternateTargetAttackTime;
extern SettingT<GameSettingCollection> fCombatAlternateTargetAttractionMaximumRange;
extern SettingT<GameSettingCollection> iCombatAlternateTargetAttractionMinGroupCount;

class CombatTacticalUtilities
{
public:
    static float CalculateAlternateTargetDPS(Actor& arActor, Actor& arTarget, TESObjectREFR& arAlternateTarget, const CombatRange& arRange);
};

// src: PC_PDB_2019 0x1409b6040
float CombatTacticalUtilities::CalculateAlternateTargetDPS(Actor& arActor, Actor& arTarget, TESObjectREFR& arAlternateTarget, const CombatRange& arRange)
{
    float fResult = -FLT_MAX;
    Actor* pAlternateActor = arAlternateTarget.cFormType == 0x41 ? reinterpret_cast<Actor*>(&arAlternateTarget) : 0; // kFormType // Q14: the alternate target viewed as an actor, kept for the bytes (the PDB lists no such local)
    if (pAlternateActor != 0)
        goto Done;
    bool bFormFlag023 = ((arAlternateTarget.iFormFlags >> 23) & 1) != 0; // Q14: form flag bit 23, kept for the bytes (the PDB lists no such local)
    if (bFormFlag023)
        goto Done;
    bool bFormFlag011 = ((arAlternateTarget.iFormFlags >> 11) & 1) != 0; // Q14: form flag bit 11, kept for the bytes (the PDB lists no such local)
    if (bFormFlag011)
        goto Done;
    bool bFormFlag005 = ((arAlternateTarget.iFormFlags >> 5) & 1) != 0; // Q14: form flag bit 5, kept for the bytes (the PDB lists no such local)
    if (bFormFlag005)
        goto Done;

    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(&arActor, arAlternateTarget.data.Location);
    if (fDistanceSquared >= arRange.fMinRange * arRange.fMinRange && fDistanceSquared <= arRange.fMaxRange * arRange.fMaxRange)
    {
        BGSDestructibleObjectForm* pDestructionForm = BGSDestructibleObjectForm::GetDestructionForm(arAlternateTarget.data.pObjectReference);
        if (pDestructionForm->pData != 0 && (pDestructionForm->pData->unknown005 & 0x80) > 0)
        {
            float fTargetDistanceSquared = CombatUtilities::CalculateDistanceSquared(&arTarget, arAlternateTarget.data.Location);
            if (fTargetDistanceSquared < fCombatAlternateTargetSearchDistance.Float() * fCombatAlternateTargetSearchDistance.Float())
            {
                if (arActor.CanAimAtPoint(arAlternateTarget.data.Location, DAT_145a5d0d0))
                {
                    float fSearchBoundDistance = fCombatAlternateTargetSearchBoundDistance.Float(); // Q14: the search bound distance, kept for the bytes (the PDB lists no such local)
                    float fBoundDistanceSquared = CombatUtilities::CalculateBoundDistanceSquared(arAlternateTarget, arTarget.data.Location);
                    if (fBoundDistanceSquared < fSearchBoundDistance * fSearchBoundDistance)
                    {
                        BSScrapArray<BSTTuple<BGSExplosion*, float> > explosionArray;
                        float fDPS = arActor.GetDamagePerSecond(0);
                        if (BGSDestructibleObjectForm::CalculateDangerousExplosionResults(arAlternateTarget, fDPS, fCombatAlternateTargetAttackTime.Float(), explosionArray))
                        {
                            float fDistance = sqrtf(fTargetDistanceSquared);
                            float fExplosionDamage = 0.0f;
                            float fTargetDPS = arActor.GetDamagePerSecond(&arTarget);
                            for (auto& arTuple : explosionArray)
                            {
                                BGSExplosion* pExplosion = arTuple.First;
                                float fBaseDamage = pExplosion->Data.fDamage; // Q14: the explosion base damage, kept for the bytes (the PDB lists no such local)
                                float fDamage = CombatFormulas::CalcExplosionPower(pExplosion->Data.fInnerRadius, pExplosion->Data.fOuterRadius, fDistance) * fBaseDamage;
                                float fResistedDamage;
                                if (fDamage > 0.0f)
                                {
                                    ActorValueInfo* pDamageResistance = ActorValue::QInstance().pDAMAGE_RESISTANCE; // Q14: the damage resistance info, kept for the bytes (the PDB lists no such local)
                                    fResistedDamage = CombatFormulas::CalcResistedPercentage(*pDamageResistance, fDamage, arTarget.GetArmorRating()) * fDamage;
                                }
                                else
                                    fResistedDamage = 0.0f;
                                fExplosionDamage += fResistedDamage;
                                float fCandidate = fExplosionDamage / arTuple.Second - fCombatAlternateTargetDPSMult.Float() * fTargetDPS;
                                if (fResult <= fCandidate)
                                    fResult = fCandidate;
                            }
                        }
                    }
                }
            }
        }
    }
    if (fResult > 0.0f)
        goto Done;

    bool bActorInGameFlag = ((arActor.sInGameFormFlags >> 5) & 1) != 0; // Q14: the actor in-game flag bit, kept for the bytes (the PDB lists no such local)
    bool bAlternateInGameFlag = ((arAlternateTarget.sInGameFormFlags >> 5) & 1) != 0; // Q14: the alternate target in-game flag bit, kept for the bytes (the PDB lists no such local)
    if (bActorInGameFlag && bAlternateInGameFlag &&
        fDistanceSquared < fCombatAlternateTargetAttractionMaximumRange.Float() * fCombatAlternateTargetAttractionMaximumRange.Float() &&
        arActor.pCombatController != 0 &&
        arActor.pCombatController->pCombatGroup->unknown030 >= static_cast<uint32_t>(iCombatAlternateTargetAttractionMinGroupCount.uValue.i) &&
        fDistanceSquared >= arRange.fMinRange * arRange.fMinRange &&
        fDistanceSquared <= arRange.fMaxRange * arRange.fMaxRange &&
        arActor.CanAimAtPoint(arAlternateTarget.data.Location, DAT_145a5d0d0))
    {
        const BGSKeyword* pKeyword = arActor.CheckKeywordAttraction(arAlternateTarget);
        if (pKeyword != 0)
        {
            BGSAttractionRule* pRule = BGSKeyword::GetAttractionRuleForKeyword(pKeyword);
            if (pRule != 0 && pRule->unknown02d != 0 && arAlternateTarget.IsAnOwner(&arTarget, true, true))
                fResult = 1.0f - fDistanceSquared / (fCombatAlternateTargetAttractionMaximumRange.Float() * fCombatAlternateTargetAttractionMaximumRange.Float());
        }
    }
Done:
    return fResult;
}
}   // namespace f4m_1409b6040
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
