// src/f4staging/f4blk_140140000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "TESForm.h"

// @f4 0x140149dc0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140149dc0 {
// TESActorBaseData::LoadGame (0x140149dc0): reads the actor base data and the faction list from a save.
#define BSTARRAY_SPECIAL_MEMBERS

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class BGSLoadFormData
{
public:
    uint8_t unk00[0x18];
    uint32_t iChangeFlags;   // +0x18 (+0x40 in the buffer)
    uint8_t unk1c[0x0c];
};

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
    bool LoadFormID(unsigned int& arFormID);
    unsigned int LoadVariableSizedValue();
    uint8_t unk00[0x28];
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
public:
    bool GetChanged(uint32_t uiFlag) const { return ((iChangeFlags >> uiFlag) & 1) != 0; }
};

struct BGSChangeFlags
{
    BGSChangeFlags(uint32_t f) : iFlags(f) {}
    uint32_t iFlags;
};

class BGSSaveLoadGame
{
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags aFlags);
};
extern BGSSaveLoadGame* DAT_145a73360;

TESForm* FUN_140152c90(unsigned int auiFormID);   // TESForm::GetFormByNumericID

class TESFaction : public TESForm {};
class TESLevItem;
class BGSVoiceType;
class TESGlobal;

struct FACTION_RANK
{
    TESFaction* pFaction;
    int8_t cRank;
};

struct ACTOR_BASE_DATA
{
    uint32_t iActorBaseFlags;
    uint8_t unk04[0x10];
};

template <class T>
class FactionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* p) : pCur(p) {}
        ~iterator() {}
        bool operator!=(const iterator& r) const { return pCur != r.pCur; }
        T* operator->() const { return pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T* pCur;
    };
    T* QData() const { return (T*)data; }
    iterator begin() { T* p = 0; if (size) p = QData(); return iterator(p); }
    iterator end() { return iterator(!size ? 0 : QData() + size); }
    __forceinline void RemoveNull()
    {
        iterator it = begin();
        while (it != end() && true)
        {
            if (!it->pFaction)
                it = erase(it);
            else
                ++it;
        }
    }
    void clear() { if (data) size = 0; }
    void SetAllocSize(uint32_t n)
    {
        BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, n, sizeof(T));
    }
    void Add(const T& item)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF)
        {
            T* p = QData() + uiIndex;
            if (p) *p = item;
        }
    }
    iterator erase(iterator it)
    {
        uint32_t uiIndex = (uint32_t)(it.pCur - QData());
        if (size == 1)
            clear();
        else
        {
            MoveItems(data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(!size ? 0 : QData() + uiIndex);
    }
};

class TESActorBaseData : public BaseFormComponent
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    FactionArray<FACTION_RANK> FactionsA;
};

class TESBoundAnimObject : public TESForm
{
public:
    uint8_t unk20[0x48];
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData
{
};

void TESActorBaseData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextScope kScope(0x62);
    if (apLoadGameBuffer->GetChanged(1))
    {
        bool bFlag = (bool)(actorData.iActorBaseFlags & 1);
        apLoadGameBuffer->LoadDataEndian(&actorData, sizeof(ACTOR_BASE_DATA), 1);
        if ((bool)(actorData.iActorBaseFlags & 1) != bFlag)
        {
            TESForm* pForm = dynamic_cast<TESForm*>(this);
            if (pForm)
            {
                bool bChanged = DAT_145a73360->GetChange(pForm, 0x1000000);
                TESActorBase* pBase = static_cast<TESActorBase*>(this);
                if (!bChanged)
                {
                    if (pBase) pBase->AddChange(0x1000000);
                }
                else
                {
                    if (pBase) pBase->RemoveChange(0x1000000);
                }
            }
        }
        if (bFlag)
            actorData.iActorBaseFlags |= 1;
        else
            actorData.iActorBaseFlags &= ~1u;
    }
    if (apLoadGameBuffer->GetChanged(6))
    {
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        FactionsA.clear();
        FactionsA.SetAllocSize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            FACTION_RANK factionRank;
            factionRank.pFaction = 0;
            factionRank.cRank = 0;
            unsigned int uiFormID = 0;
            apLoadGameBuffer->LoadFormID(uiFormID);
            factionRank.pFaction = dynamic_cast<TESFaction*>(FUN_140152c90(uiFormID));
            apLoadGameBuffer->LoadDataEndian(&factionRank.cRank, 1, 1);
            FactionsA.Add(factionRank);
        }
        FactionsA.RemoveNull();
    }
}
}   // namespace f4m_140149dc0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
