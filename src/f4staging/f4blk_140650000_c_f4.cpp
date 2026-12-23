// src/f4staging/f4blk_140650000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x14065cbf0
namespace f4m_14065cbf0 {
class PlayerCharacter : public Actor {};

enum CHARISMA_CHALLENGE_DIFFICULTY
{
    kEasy = 1,
    kMedium,
    kHard,
    kAlwaysSucceed,
    kEasyAlternate,
    kMediumAlternate,
    kHardAlternate
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kModSpeechChallengeChance = 0x5f };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

extern PlayerCharacter* DAT_145aa4388;
extern SettingT<GameSettingCollection> DAT_14371a6b0; // fAVDCharismaMultEasy
extern SettingT<GameSettingCollection> DAT_14371a668; // fAVDCharismaBaseEasy
extern SettingT<GameSettingCollection> DAT_14371a6c8; // fAVDCharismaMultMedium
extern SettingT<GameSettingCollection> DAT_14371a680; // fAVDCharismaBaseMedium
extern SettingT<GameSettingCollection> DAT_14371a6e0; // fAVDCharismaMultHard
extern SettingT<GameSettingCollection> DAT_14371a698; // fAVDCharismaBaseHard
extern SettingT<GameSettingCollection> DAT_14371a6f8; // fAVDCharismaMin
extern SettingT<GameSettingCollection> DAT_14371a710; // fAVDCharismaMax

class AiFormulas
{
public:
    static float GetSpeechChallengeChance(float charisma, CHARISMA_CHALLENGE_DIFFICULTY challengeLevel,
                                          TESObjectREFR* target);
};

// src: PC_PDB_2019 0x14065cbf0
float AiFormulas::GetSpeechChallengeChance(float charisma, CHARISMA_CHALLENGE_DIFFICULTY challengeLevel,
                                            TESObjectREFR* target)
{
    float chance;
    switch (challengeLevel) {
    case kAlwaysSucceed:
        chance = 100.0f;
        break;
    case kEasy:
    case kEasyAlternate:
        chance = DAT_14371a6b0.uValue.f * charisma + DAT_14371a668.uValue.f;
        break;
    case kMedium:
    case kMediumAlternate:
        chance = DAT_14371a6c8.uValue.f * charisma + DAT_14371a680.uValue.f;
        break;
    case kHard:
    case kHardAlternate:
        chance = DAT_14371a6e0.uValue.f * charisma + DAT_14371a698.uValue.f;
        break;
    default:
        goto useMinimum;
    }
    if (!(chance > DAT_14371a6f8.uValue.f)) {
    useMinimum:
        chance = DAT_14371a6f8.uValue.f;
    }
    if (chance >= DAT_14371a710.uValue.f)
        chance = DAT_14371a710.uValue.f;
    BGSObjectInstance instance(target, nullptr);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModSpeechChallengeChance, DAT_145aa4388, &instance, &chance);
    return chance;
}
}   // namespace f4m_14065cbf0

// @f4 0x14065cdc0
namespace f4m_14065cdc0 {
extern const float DAT_142c48d60;         // src: PDB 1.10.155  one
extern const float DAT_142c5442c;         // src: PDB 1.10.155  tenth
extern float DAT_14371a778;               // src: PDB 1.10.155  fBarterMax
extern float DAT_14371a790;               // src: PDB 1.10.155  fBarterMin
extern float DAT_14371a7a8;               // src: PDB 1.10.155  fBarterBuyMax
extern float DAT_14371a7c0;               // src: PDB 1.10.155  fBarterSellMax
extern unsigned __int64 DAT_145aa4388;    // src: PDB 1.10.155  pPlayer.m_pObject

class TESObjectREFR : public TESForm {};  // src: PDB 1.10.155
class Actor;

class TBO_InstanceData                    // src: PDB 1.10.155
{
public:
    void** vfptr;
    volatile long refCount;
};

class BSTSmartPointer                     // src: PDB 1.10.155
{
public:
    TBO_InstanceData* pPtr;

    ~BSTSmartPointer()
    {
        TBO_InstanceData* p = pPtr;
        if (p != nullptr && _InterlockedDecrement(&p->refCount) == 0)
            reinterpret_cast<void(__fastcall*)(TBO_InstanceData*, __int64)>(p->vfptr[0])(p, 1);
    }
};

class BGSObjectInstance                   // src: PDB 1.10.155
{
public:
    BGSObjectInstance(TESForm* pObject, TBO_InstanceData* pInstanceData); // src: PC_PDB_2019 0x1402f7b50

    TESForm* pObject;
    BSTSmartPointer spInstanceData;
};

class BGSEntryPoint                       // src: PDB 1.10.155
{
public:
    enum ENTRY_POINT
    {
        eBarterBuy = 8,                   // src: reasoned
        eBarterSell = 60,                 // src: reasoned
    };
    static bool HandleEntryPoint(ENTRY_POINT eEntryPoint, Actor* pActor, ...); // src: PC_PDB_2019 0x140560d00
};

class AiFormulas                          // src: PDB 1.10.155
{
public:
    static float GetBarterValue(float afBaseValue, float afCharisma, bool abSelling, TESObjectREFR* apRefTarget); // src: PC_PDB_2019 0x14065cdc0
};

float AiFormulas::GetBarterValue(float afBaseValue, float afCharisma, bool abSelling, TESObjectREFR* apRefTarget)
{
    float fPriceFactor;
    if (abSelling)
    {
        fPriceFactor = DAT_142c48d60 / (DAT_14371a778 - (DAT_14371a778 - DAT_14371a790) * afCharisma * DAT_142c5442c);
        fPriceFactor = (fPriceFactor >= 0.0f)
            ? ((fPriceFactor > DAT_142c48d60) ? DAT_142c48d60 : fPriceFactor)
            : DAT_142c48d60;
    }
    else
    {
        fPriceFactor = DAT_14371a778 - (DAT_14371a778 - DAT_14371a790) * afCharisma * DAT_142c5442c;
        fPriceFactor = (fPriceFactor >= DAT_142c48d60) ? fPriceFactor : DAT_142c48d60;
    }

    float fNewPrice = fPriceFactor * afBaseValue;
    BGSObjectInstance instance(apRefTarget, nullptr);
    BGSEntryPoint::HandleEntryPoint(
        abSelling ? BGSEntryPoint::eBarterSell : BGSEntryPoint::eBarterBuy,
        reinterpret_cast<Actor*>(DAT_145aa4388), &instance, &fNewPrice);

    float fResult = fNewPrice;
    float fRatio = fNewPrice / afBaseValue;
    float fLimit;
    if (abSelling)
    {
        fLimit = DAT_14371a7c0;
        if (!(fRatio > fLimit))
            goto done;
    }
    else
    {
        fLimit = DAT_14371a7a8;
        if (fRatio >= fLimit)
            goto done;
    }
    fResult = fLimit * afBaseValue;
    fNewPrice = fResult;
done:
    return fResult;
}
}   // namespace f4m_14065cdc0
