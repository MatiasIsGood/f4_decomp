// src/f4staging/f4blk_140350000_3_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1403530f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403530f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class TBO_InstanceData;
enum ENUM_FORM_ID : int;
enum SEX : int;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    uint64_t uiUnknown08;   // meaning unknown
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// shared/formcomponents/ikeywordformbase.h: only the slot this function calls is named.
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();   // slot 0 (+0x0)
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // slot 1 (+0x8)
};


// The reference keeps its keyword interface at +0x50, behind TESForm, BSHandleRefObject, three event sinks and
// IAnimationGraphManagerHolder.
class TESObjectREFR
{
public:
    char cBases[0x50];                  // TESForm .. IAnimationGraphManagerHolder
    IKeywordFormBase KeywordBase;       // +0x50
};

class TESModel : public BaseFormComponent
{
public:
    virtual unsigned int GetFormComponentType() const;   // slot 1
    virtual void InitializeDataComponent();               // slot 2
    virtual void ClearDataComponent();                    // slot 3
    virtual void InitComponent(TESForm* apForm);          // slot 4
    virtual void CopyComponent(BaseFormComponent* apComponent, TESForm* apForm);   // slot 5
    virtual void CopyComponent(BaseFormComponent* apComponent);                    // slot 6
    virtual const char* GetModel();                       // slot 7
    char cData[0x28];
};

class TESRace : public TESForm
{
public:
    char cComponents[0x2c8];            // +0x020
    TESModel BehaviorGraph[2];          // +0x2e8, one per sex
};

class TESNPC : public TESForm
{
public:
    SEX GetSex();

    char cComponents[0x140];            // +0x020: TESActorBase components up to BGSKeywordForm
    IKeywordFormBase KeywordBase;       // +0x160: BGSKeywordForm's keyword interface
    char cKeywords[0x50];               // +0x168
    TESRace* pFormRace;                 // +0x1b8
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        char cData[0x110];
        uint32_t uiFlags;               // +0x110
    };

    char cComponents[0x138];          // +0x020: TESBoundObject .. BGSBlockBashData, BGSKeywordForm's base
    IKeywordFormBase KeywordBase;     // +0x158: BGSKeywordForm's keyword interface
    char cKeywords[0x38];             // +0x160
    InstanceData WeaponData;          // +0x198
};

extern BGSKeyword* DAT_1458e3df0;

struct SubgraphIdentifier
{
    uint64_t uiHash;
};
void FUN_1414a5bd0(SubgraphIdentifier* apIdentifier);   // SubgraphIdentifier::SubgraphIdentifier

namespace BSSubBehaviorUtils
{
    bool CreateID(const char* apName, SubgraphIdentifier& arID);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    template <class U>
    uint32_t Add(U aItem)
    {
        Functor functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }

    void Clear()
    {
        if (this->data)
            size = 0;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

struct BSTObjectArenaScrapAlloc;
template <class Key, class Value, class Entry, class Alloc, int N, int M>
class BSTBTreePolicy
{
public:
    bool SetAtIfNotPresentImpl(const Key& aKey, const Value& aValue);
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role : int {};
};

namespace InteractionUtils
{
    bool CollectQualifyingSubgraphsForRace(const TESRace& arRace, BGSAnimationSubGraphDataSingleton::Role aeRole,
        bool abFlag, const IKeywordFormBase* apKeywordForm, const BSScrapArray<const IKeywordFormBase*>& arKeywords,
        BSScrapArray<SubgraphIdentifier>& arSubgraphs);
}

// Finds the NPC that carries the weapon.
class WeaponOwnerMatch
{
public:
    WeaponOwnerMatch(TESNPC*& arpNPC, TESForm*& arpWeapon) : rpNPC(arpNPC), rpWeapon(arpWeapon) {}

    TESNPC*& rpNPC;
    TESForm*& rpWeapon;
};

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);
};
extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct lambda_ea9bc667c51182e4de43315833dfad0c
{
    bool& rbChanged;
    BSTScrapSet<SubgraphIdentifier>& rSubgraphSet;
};
void FUN_140355360(BSScrapArray<SubgraphIdentifier>& arArray, const lambda_ea9bc667c51182e4de43315833dfad0c& arFunc);

struct lambda_8cecbd2a3fd2a78540b1ac5b6725bfef
{
    BSScrapArray<SubgraphIdentifier>& rSubgraphs;
    bool& rbChanged;
    BSTScrapSet<SubgraphIdentifier>& rSubgraphSet;

    BSContainer::ForEachResult operator()(TESForm* apWeaponForm) const;
};

// src: PC_PDB_2019 0x1403530f0
BSContainer::ForEachResult lambda_8cecbd2a3fd2a78540b1ac5b6725bfef::operator()(TESForm* apWeaponForm) const
{
    if (apWeaponForm && apWeaponForm->cFormType == 0x2b) {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(apWeaponForm);
        if (!pWeapon->KeywordBase.HasKeyword(DAT_1458e3df0, 0) && !static_cast<bool>((pWeapon->WeaponData.uiFlags >> 6) & 1)) {
            TESNPC* pnpc = 0;
            const IKeywordFormBase* pKeywordSource;
            bool bUsePlayer = !(pWeapon->WeaponData.uiFlags & 0x100000);
            if (bUsePlayer) {
                pnpc = static_cast<TESNPC*>(TESForm::GetFormByNumericID(7));
                TESObjectREFR* pPlayerRef = reinterpret_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(0x14));
                pKeywordSource = pPlayerRef ? &pPlayerRef->KeywordBase : 0;
            } else {
                DAT_1458cf080->ForEachFormOfType(static_cast<ENUM_FORM_ID>(0x2d), WeaponOwnerMatch(pnpc, apWeaponForm));
                pKeywordSource = pnpc ? &pnpc->KeywordBase : 0;
            }

            BSScrapArray<const IKeywordFormBase*> targetA(1);
            targetA.Add(&pWeapon->KeywordBase);

            SubgraphIdentifier identifier;
            FUN_1414a5bd0(&identifier);
            if (pnpc && pnpc->pFormRace && pKeywordSource) {
                if (InteractionUtils::CollectQualifyingSubgraphsForRace(*pnpc->pFormRace,
                        static_cast<BGSAnimationSubGraphDataSingleton::Role>(1), false, pKeywordSource, targetA, rSubgraphs)) {
                    lambda_ea9bc667c51182e4de43315833dfad0c kFunc = { rbChanged, rSubgraphSet };
                    FUN_140355360(rSubgraphs, kFunc);
                } else {
                    TESRace* pRace = pnpc->pFormRace;
                    if (BSSubBehaviorUtils::CreateID(pRace->BehaviorGraph[pnpc->GetSex()].GetModel(), identifier))
                        rbChanged = rSubgraphSet.kTree.SetAtIfNotPresentImpl(identifier, identifier) || rbChanged;
                }
            }
            rSubgraphs.Clear();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403530f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
