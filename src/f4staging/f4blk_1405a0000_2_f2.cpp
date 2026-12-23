// src/f4staging/f4blk_1405a0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1405a26e0
namespace f4m_1405a26e0 {
class ActorValueInfo;

// The actor value singleton: one ActorValueInfo pointer per hard-coded actor value.
class ActorValue
{
public:
    void* pVTable;
    void* pUnused08;
    ActorValueInfo* pAggression;            // 0x10
    ActorValueInfo* pPrecedingAssistance[5];
    ActorValueInfo* pAssistance;            // 0x40
    ActorValueInfo* pPrecedingConfidence[10];
    ActorValueInfo* pConfidence;            // 0x98
    ActorValueInfo* pPrecedingMorality[23];
    ActorValueInfo* pMorality;              // 0x158
    ActorValueInfo* pPrecedingEnergy[54];
    ActorValueInfo* pEnergy;                // 0x310
};

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue& FUN_14006b1f0();

class TESAIForm
{
public:
    virtual ~TESAIForm();
    uint64_t uiAIData;
    uint32_t uiNoiseInfo;
    uint32_t uiUnused14;
    void* pAIPackList;
    void* pAIPackListNext;

    void FUN_14014ca80(uint8_t aucAggression, bool abSet);   // SetAggression
    void FUN_14014cac0(uint8_t aucAssistance);               // SetAssistance
    void FUN_14014cc00(uint8_t aucConfidence, bool abSet);   // SetConfidence
    void FUN_14014cc50(uint8_t aucEnergy, bool abSet);       // SetEnergy
    void FUN_14014cc90(uint8_t aucMorality, bool abSet);     // SetMorality
};

class TESFullName
{
public:
    virtual ~TESFullName();
    const char* pFullName;
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

class BGSDestructibleObjectForm
{
public:
    virtual ~BGSDestructibleObjectForm();
    void* pData;
};

class BGSSkinForm
{
public:
    virtual ~BGSSkinForm();
    void* pFormSkin;
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    void* pKeywords;
    uint32_t uiNumKeywords;
    uint32_t uiUnused14;
    void* pUnused18;
};

class BGSAttackDataForm
{
public:
    virtual ~BGSAttackDataForm();
    void* pAttackDataMap;
};

class BGSPerkRankArray
{
public:
    virtual ~BGSPerkRankArray();
    void* pPerkRanks;
    uint32_t uiPerkRankCount;
};

class BGSPropertySheet
{
public:
    virtual ~BGSPropertySheet();
    void* pProperties;

    void FUN_140054d90(const ActorValueInfo& arInfo, float afValue);   // SetPropertyValue
};

class TESActorBase :
    public TESAIForm,
    public TESFullName,
    public ActorValueOwner,
    public BGSDestructibleObjectForm,
    public BGSSkinForm,
    public BGSKeywordForm,
    public BGSAttackDataForm,
    public BGSPerkRankArray,
    public BGSPropertySheet
{
public:
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 0x1405a26e0
void TESActorBase::SetBaseActorValue(const ActorValueInfo& arInfo, float afValue)
{
    if (&arInfo == FUN_14006b1f0().pAggression)
    {
        FUN_14014ca80(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == FUN_14006b1f0().pAssistance)
    {
        FUN_14014cac0(static_cast<uint8_t>(afValue));
    }
    else if (&arInfo == FUN_14006b1f0().pConfidence)
    {
        FUN_14014cc00(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == FUN_14006b1f0().pEnergy)
    {
        FUN_14014cc50(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == FUN_14006b1f0().pMorality)
    {
        FUN_14014cc90(static_cast<uint8_t>(afValue), true);
    }
    else
    {
        BGSPropertySheet::FUN_140054d90(arInfo, floorf(afValue));
    }
}
}   // namespace f4m_1405a26e0
