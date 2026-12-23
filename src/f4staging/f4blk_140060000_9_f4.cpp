// src/f4staging/f4blk_140060000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140069920
namespace f4m_140069920 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    // src: PC_PDB_2019 (bound name)
    void SetString(const char* text);
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A form's icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESIcon();
    virtual ~TESIcon();
    uint8_t pad08[0x8];
};
// A form's message icon.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSMessageIcon : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSMessageIcon();
    virtual ~BGSMessageIcon();
    uint8_t pad08[0x10];
};
// A form's weight.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESWeightForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESWeightForm();
    virtual ~TESWeightForm();
    uint8_t pad08[0x8];
};
// A form's equip slot type.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A form's pick-up and put-down sounds.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad08[0x10];
};
// A form's crafting sound.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSCraftingUseSound : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSCraftingUseSound();
    virtual ~BGSCraftingUseSound();
    uint8_t pad08[0x8];
};
// A form's description.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};

class SpellItem;
class BGSSoundDescriptorForm;
// A form with magic effects.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
public:
    // src: PC_PDB_2019 (bound name)
    MagicItem();
    virtual ~MagicItem();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    // The data every magic item has.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
    struct Data {
        Data() : iCostOverride(-1), iFlags(0) {}
        int iCostOverride;
        unsigned int iFlags;
    };
    uint8_t pad98[0x38];
};

// A potion, food or drug.  src: PC_PDB_2019 (class name, bases, field names)
class AlchemyItem : public MagicItem, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon, public TESWeightForm,
                    public BGSEquipType, public BGSDestructibleObjectForm, public BGSPickupPutdownSounds,
                    public BGSCraftingUseSound, public TESDescription {
public:
    // src: PC_PDB_2019 (bound name)
    AlchemyItem();
    virtual ~AlchemyItem();
    // Clears the data, then the magic item's.  src: reasoned
    virtual void InitializeData()
    {
        data.Clear();
        MagicItem::InitializeData();
    }

    // The potion's data.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
    struct Data : public MagicItem::Data {
        Data() { Clear(); }
        // src: reasoned
        void Clear()
        {
            iCostOverride = -1;
            iFlags = 0;
            pAddictionItem = 0;
            fAddictionChance = 0;
            pConsumptionSound = 0;
        }
        SpellItem* pAddictionItem;
        float fAddictionChance;
        BGSSoundDescriptorForm* pConsumptionSound;
        BGSLocalizedString AddictionName;
    };

    Data data;                     // +1A8
    TESIcon MessageIcon;           // +1D0
};

// Builds an empty potion.
// src: PC_PDB_2019 0x140069920
AlchemyItem::AlchemyItem()
{
    formType = 0x30;
    InitializeData();
}
}   // namespace f4m_140069920
