// src/f4staging/f4blk_140190000_9_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <new>

// @f4 0x140199140
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140199140 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        InitialReserve(kAllocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Appends an item made from the argument.
    template <class Arg>
    void Add(const Arg& arArg)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        const uint32_t uiIndex = AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(arArg);
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 (IKeywordFormBase: the keyword holder interface of forms and references)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;
};

// The bases of TESObjectREFR between TESForm and IKeywordFormBase (BSHandleRefObject, three event sinks,
// IAnimationGraphManagerHolder): 0x30 bytes.
struct TESObjectREFRBases
{
    virtual ~TESObjectREFRBases();

    char cData[0x28];
};

// src: PC_PDB_2019 (TESObjectREFR: its IKeywordFormBase base at 0x50)
class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase
{
};

// src: PC_PDB_2019 (TESRace)
class TESRace : public TESForm
{
};

// src: PC_PDB_2019 (SEX)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

struct EVENT_COLLECT_FILTER;
struct SubGraphData;

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

// src: PC_PDB_2019 (IRaceSubGraphDataFunctor)
class IRaceSubGraphDataFunctor
{
private:
    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData& arData) = 0;
};

// src: PC_PDB_2019 (BGSAnimationSubGraphDataSingleton)
class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role
    {
    };

    void ForEachDataOfRace(uint32_t auiRaceID, const Role& arRole, bool abIncludeShared, IRaceSubGraphDataFunctor& arFunctor) const;
};

extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;   // the singleton

// src: PC_PDB_2019 (SubgraphIdentifier: 8 bytes)
struct SubgraphIdentifier
{
    unsigned __int64 uiID;
};

// src: PC_PDB_2019 (CollectQualifyingSubgraphsHelperData: 0x30 bytes, the subgraph at 0x20)
struct CollectQualifyingSubgraphsHelperData
{
    char cKeywordData[0x20];
    SubgraphIdentifier kSubgraph;   // 0x20
    char cData28[8];
};

template <>
BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::~BSTArray();

uint32_t FUN_14019e650(BSScrapArray<SubgraphIdentifier>* apArray, const SubgraphIdentifier& arSubgraph);   // BSScrapArray<SubgraphIdentifier>::AddUnique

namespace InteractionUtils
{
    struct InteractionData;
}

bool FUN_14019ccf0(const TESRace& arRace, SEX aeSex, uint32_t auiFlags, const TESObjectREFR* apTarget, const TESObjectREFR* apOther, const EVENT_COLLECT_FILTER* apFilter, const BSScrapArray<SubgraphIdentifier>& arSubgraphs, BSScrapArray<InteractionUtils::InteractionData>& arInteractions);   // (anon)::GetIdlesAndCreateInteractionData

namespace
{
    // src: PC_PDB_2019 (CollectQualifyingSubgraphsFunctor)
    class CollectQualifyingSubgraphsFunctor : public IRaceSubGraphDataFunctor
    {
    public:
        CollectQualifyingSubgraphsFunctor(const IKeywordFormBase* apKeywordBase, const BSScrapArray<const IKeywordFormBase*>& arKeywordForms, BSScrapArray<SubgraphIdentifier>& arSubgraphs) :
            pKeywordBase(apKeywordBase),
            kKeywords(32),
            pKeywordForms(&arKeywordForms),
            pSubgraphs(&arSubgraphs),
            uiBestScore(0),
            bFound(false)
        {
            if (pKeywordBase)
                pKeywordBase->CollectAllKeywords(kKeywords, 0);
        }

        // Adds each qualifying subgraph once.
        void CollateData()
        {
            for (uint32_t i = 0; i < kData.size; ++i)
                FUN_14019e650(pSubgraphs, kData[i].kSubgraph);
        }

    private:
        BSContainer::ForEachResult ForEachOperator(const SubGraphData& arData);

        const IKeywordFormBase* pKeywordBase;                                          // 0x08
        BSScrapArray<const BGSKeyword*> kKeywords;                                      // 0x10
        const BSScrapArray<const IKeywordFormBase*>* pKeywordForms;                     // 0x30
        BSScrapArray<SubgraphIdentifier>* pSubgraphs;                                   // 0x38
        BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator> kData;    // 0x40
        uint32_t uiBestScore;                                                           // 0x60
        bool bFound;                                                                    // 0x64
    };
}

namespace InteractionUtils
{
    // Collects the interactions of the race's subgraphs that qualify for the keywords of the action reference and the interaction reference.
    // src: PC_PDB_2019 0x140199140
    bool CollectInteractionData(const TESRace& arRaceC, SEX aeSexC, bool abFirstC, BGSAnimationSubGraphDataSingleton::Role aeRoleC, uint32_t auiActionC, const TESObjectREFR* apActionRefrC, const TESObjectREFR& arInteractionRefrC, const EVENT_COLLECT_FILTER* apFilterC, BSScrapArray<InteractionData>& arEntryDataA)
    {
        BSScrapArray<SubgraphIdentifier> subGraphIDA(16);
        {
            BSScrapArray<const IKeywordFormBase*> targetA(1);
            targetA.Add(&arInteractionRefrC);
            const IKeywordFormBase* pTargetKeywords = apActionRefrC;
            const uint32_t uiRaceID = arRaceC.iFormID;
            const BGSAnimationSubGraphDataSingleton::Role eRole = aeRoleC;
            CollectQualifyingSubgraphsFunctor kFunctor(pTargetKeywords, targetA, subGraphIDA);
            DAT_1458ced70->ForEachDataOfRace(uiRaceID, eRole, abFirstC, kFunctor);
            kFunctor.CollateData();
        }
        return FUN_14019ccf0(arRaceC, aeSexC, auiActionC, apActionRefrC, &arInteractionRefrC, apFilterC, subGraphIDA, arEntryDataA);
    }
}
}   // namespace f4m_140199140
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
