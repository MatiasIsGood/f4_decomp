// src/f4staging/f4blk_140350000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"

// @f4 0x140352780
namespace f4m_140352780 {
class TESObjectREFR;
class TESRace;

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
uint32_t FUN_141b42170(const BSFixedString* apString);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    __forceinline ~BSScrapArray()
    {
        T* pItems = (T*)data;
        if (pItems) {
             uint32_t uiCount = size; T* p = pItems; for (uint32_t i = 0; i < uiCount; ++i, ++p) p->~T(); 
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

class BSFixedString_FUN_141b41e60 : public BSFixedString
{
public:
    ~BSFixedString_FUN_141b41e60();
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData();

        uint8_t pad00[0x20];
    };

    float GetAnimationEndTime(const BSScrapArray<UtilsClipData>& arClips);
    bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>& arClips, const BSFixedString& arEvent, float& afTime, bool abWarn);
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
        void* pUnk20;
        BSFixedString_FUN_141b41e60 EventName;
        void* pUnk30;
    };
}

struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();

    uint8_t pad00[0x8];
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint8_t pad10[0x8];
};

enum SEX { SEX_MALE, SEX_FEMALE };

namespace BGSAnimationSubGraphDataSingleton
{
    enum Role { ROLE_0, ROLE_1 };
}
class BGSAnimationSubGraphDataSingleton_Holder;

namespace InteractionUtils
{
    bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFlag, BGSAnimationSubGraphDataSingleton::Role aeRole,
                                unsigned int auiAction, const TESObjectREFR* apActor, const IKeywordFormBase* apKeywords,
                                const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arData);
}

class TESObjectWEAP
{
public:
    uint8_t pad000[0x150];
    BGSKeywordForm Keywords;
    uint8_t pad168[0x2cf - 0x168];
    char cType;

    bool IsMelee() const
    {
        int itype = cType;
        return itype >= -1 && itype <= 6;
    }
};

class TESRace
{
public:
    float CalculateMeleeAttackTime(const TESObjectWEAP* apWeapon) const;
};

class TESNPC
{
public:
    SEX GetSex();

    uint8_t pad000[0x1b8];
    TESRace* pRace;
};

enum DEFAULT_OBJECT { DEFAULT_OBJECT_0 };

extern const float DAT_142c4b1f0;

namespace WeaponUtils
{
    float CalculateWeaponAnimationTime(TESNPC& arNPC, TESObjectREFR* apActor, const TESObjectWEAP& arWeapon, BGSKeywordForm* apWeaponKeywords,
                                       DEFAULT_OBJECT aeAction, const char* apQueryReasonForWarning, const BSFixedString& arEventName);
}

// src: PC_PDB_2019 0x140352780
float WeaponUtils::CalculateWeaponAnimationTime(TESNPC& arNPC, TESObjectREFR* apActor, const TESObjectWEAP& arWeapon, BGSKeywordForm* apWeaponKeywords,
                                                DEFAULT_OBJECT aeAction, const char* apQueryReasonForWarning, const BSFixedString& arEventName)
{
    float factionAnimTime = DAT_142c4b1f0;
    TESRace* prace = arNPC.pRace;
    if (prace) {
        if (!arWeapon.IsMelee()) {
            EVENT_COLLECT_FILTER filter;
            BSScrapArray<InteractionUtils::InteractionData> exitData(9);
            if (!InteractionUtils::CollectInteractionData(*prace, arNPC.GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_1, aeAction, apActor,
                                                          apWeaponKeywords ? apWeaponKeywords : &arWeapon.Keywords, &filter, exitData)
                && aeAction == 0x76) {
                InteractionUtils::CollectInteractionData(*prace, arNPC.GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_0, 0x76, apActor,
                                                         apWeaponKeywords ? apWeaponKeywords : &arWeapon.Keywords, &filter, exitData);
            }
            if (exitData.QSize()) {
                if (FUN_141b42170(&arEventName) == 0)
                    factionAnimTime = AnimationSystemUtils::GetAnimationEndTime(exitData[exitData.QSize() - 1].ClipData);
                else
                    AnimationSystemUtils::GetEventTimeFromClipData(exitData[exitData.QSize() - 1].ClipData, arEventName, factionAnimTime, false);
            }
        } else if (aeAction == 0x25) {
            return prace->CalculateMeleeAttackTime(&arWeapon);
        }
    }
    return factionAnimTime;
}
}   // namespace f4m_140352780
