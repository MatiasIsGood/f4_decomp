// src/f4staging/f4blk_140070000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140073440
namespace f4m_140073440 {
class BaseFormComponent {public: virtual ~BaseFormComponent();};
class TESForm : public BaseFormComponent
{
public:
    void* SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {unsigned char boundLayout[72];};
class TESFullName {public: virtual ~TESFullName(); void* name;};
class IKeywordFormBase {public: virtual ~IKeywordFormBase();};
class BGSKeyword;
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {BGSKeyword** pKeywordsA;unsigned int uiNumKeywords;};
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {};
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
    EffectArray listOfEffects;
    int iHostileCount;
    void* pAVEffectSetting;
    unsigned int uiPreloadCount;
    void* spPreloadedItem;
public:
    class Data {public: int iCostOverride;unsigned int iFlags;Data() : iCostOverride(-1) {}};
    MagicItem();
    virtual void InitializeData();
};
class BGSListForm;
class EnchantmentItem : public MagicItem
{
public:
    class Data : public MagicItem::Data
    {
    public:
        int eCastingType, iChargeOverride, eDelivery, eSpellType;
        float fChargeTime;
        EnchantmentItem* pBaseEnchantment;
        BGSListForm* pWornRestrictions;
        Data() {iChargeOverride=-1;eSpellType=6;eCastingType=3;eDelivery=5;fChargeTime=0;}

    } data;
    EnchantmentItem();
    virtual ~EnchantmentItem();
    virtual void InitializeData()
    {
        data.iCostOverride=-1;
        data.iChargeOverride=-1;
        data.eCastingType=3;
        data.iFlags=0;
        (&data.eDelivery)[0]=5;

        data.fChargeTime=0;
        data.pBaseEnchantment=0;
        data.pWornRestrictions=0;
        MagicItem::InitializeData();
    }
};
// src: PC_PDB_2019 0x140073440
EnchantmentItem::EnchantmentItem() {data.eSpellType=6;cFormType=24;InitializeData();}





}   // namespace f4m_140073440
