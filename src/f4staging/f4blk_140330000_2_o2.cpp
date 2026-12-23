// src/f4staging/f4blk_140330000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <type_traits>
#include "BSTArray_inst.h"
#include "MemoryManager.h"

// @f4 0x140332610
namespace f4m_140332610 {
uint64_t FUN_140154610();
uint64_t FUN_140332660(uint64_t, uint64_t);

void FUN_140332610(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value151 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
        if (!(value151 != 0x1d)) {
            FUN_140154610();
            FUN_140332660(arg1, arg2);
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg2 + 0x2c0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x2c0) = value431;
        }
    }
}
}   // namespace f4m_140332610

// @f4 0x140332740
namespace f4m_140332740 {
class TESForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* owner);
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};
} }

class TESForm : public BaseFormComponent
{
public:
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual BGSMod::Template::Items* Unk44();

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    BGSMod::Template::Items templateItems;  // 30
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
    uint64_t unk60;                         // 60
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
};

class TESRaceForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    struct ModelData
    {
        uint64_t unk00;  // 00
        uint64_t unk08;  // 08
        uint64_t unk10;  // 10
        uint64_t unk18;  // 18
        uint64_t unk20;  // 20
        uint64_t unk28;  // 28
        uint64_t unk30;  // 30
        uint64_t unk38;  // 38
    };

    ModelData unk08;  // 08
    ModelData unk48;  // 48
    ModelData unk88;  // 88
    ModelData unkC8;  // C8
};

class BGSEquipType : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

class TESDescription : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class TESObjectARMO :
    public TESBoundObject,
    public TESFullName,
    public TESRaceForm,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public TESBipedModelForm,
    public BGSEquipType,
    public BGSBipedObjectForm,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    void CopyFromTemplate();
    void CopyHelper(TESObjectARMO* source);

    uint64_t unk250;                // 250
    uint64_t unk258;                // 258
    uint64_t unk260;                // 260
    uint64_t unk268;                // 268
    uint64_t unk270;                // 270
    uint64_t unk278;                // 278
    uint64_t unk280;                // 280
    uint64_t unk288;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2A0;                // 2A0
    uint64_t unk2A8;                // 2A8
    uint64_t unk2B0;                // 2B0
    uint64_t unk2B8;                // 2B8
    TESObjectARMO* armorTemplate;   // 2C0
};

// Copies every component and the object template from the template armor, if this armor has one.
// src: PC_PDB_2019 0x140332740
void TESObjectARMO::CopyFromTemplate()
{
    if (armorTemplate) {
        TESRaceForm::CopyComponent(static_cast<TESRaceForm*>(armorTemplate));
        BGSDestructibleObjectForm::CopyComponent(static_cast<BGSDestructibleObjectForm*>(armorTemplate));
        BGSPickupPutdownSounds::CopyComponent(static_cast<BGSPickupPutdownSounds*>(armorTemplate));
        TESBipedModelForm::CopyComponent(static_cast<TESBipedModelForm*>(armorTemplate));
        BGSEquipType::CopyComponent(static_cast<BGSEquipType*>(armorTemplate));
        BGSBipedObjectForm::CopyComponent(static_cast<BGSBipedObjectForm*>(armorTemplate));
        BGSBlockBashData::CopyComponent(static_cast<BGSBlockBashData*>(armorTemplate));
        BGSKeywordForm::CopyComponent(static_cast<BGSKeywordForm*>(armorTemplate));
        TESDescription::CopyComponent(static_cast<TESDescription*>(armorTemplate));
        BGSInstanceNamingRulesForm::CopyComponent(static_cast<BGSInstanceNamingRulesForm*>(armorTemplate));
        templateItems.CopyComponent(armorTemplate->Unk44(), this);
        CopyHelper(armorTemplate);
    }
}
}   // namespace f4m_140332740

// @f4 0x140332900
namespace f4m_140332900 {
// src: symbol map (TESFile)
class TESFile;

// The base of every form.  src: RTTI (TESForm), modding community (flags at 0x10, form id at 0x14)
class TESForm {
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFile)
    TESFile* GetFile(int index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
};

TESForm* FUN_140152c90(uint32_t formID);
void FUN_140152bc0(TESForm* form);
void FUN_140153d70(TESForm* form, bool value);

// src: RTTI (TESObjectARMA)
class TESObjectARMA : public TESForm {
};

// One armor addon of an armor.
struct Unknown140332900Addon {
    uint64_t unk00;
    TESObjectARMA* addon;
};

inline uint32_t Unknown140332900Min(uint32_t a, uint32_t b)
{
    return b < a ? b : a;
}

// A list of armor addons.
struct Unknown140332900AddonList {
    Unknown140332900Addon* Data() { return static_cast<Unknown140332900Addon*>(allocator.data); }

    void RemoveFast(uint32_t index)
    {
        uint32_t count = Unknown140332900Min(1u, base.size - index - 1);
        base.MoveItems(allocator.data, index, base.size - count, count, sizeof(Unknown140332900Addon));
        --base.size;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A component of the armor.
struct Unknown140332900Component {
    uint64_t unk00;
};

void FUN_1401558d0(Unknown140332900Component* component, TESForm* form);

// src: RTTI (TESObjectARMO)
class TESObjectARMO : public TESForm {
public:
    void FUN_140332740();
    void FUN_140332900();

    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    Unknown140332900Component unk280;
    Unknown140332900Component unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    Unknown140332900AddonList addons;
    TESObjectARMO* templateArmor;
};

// Resolves the template armor and the armor addons from their form ids, dropping addons that do not resolve.
void TESObjectARMO::FUN_140332900()
{
    if (!IsInitialized()) {
        FUN_1401558d0(&unk280, this);
        FUN_1401558d0(&unk288, this);
        if (templateArmor) {
            uint32_t id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(templateArmor));
            if (id) {
                AddCompileIndex(id, GetFile(-1));
                templateArmor = dynamic_cast<TESObjectARMO*>(FUN_140152c90(id));
            }
        }
        if (templateArmor) {
            if (!templateArmor->IsInitialized()) {
                FUN_140152bc0(templateArmor);
            }
            FUN_140332740();
        } else {
            for (uint32_t i = 0; i < addons.base.size; ++i) {
                uint32_t id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(addons.Data()[i].addon));
                AddCompileIndex(id, GetFile(-1));
                TESObjectARMA* addon = dynamic_cast<TESObjectARMA*>(FUN_140152c90(id));
                if (addon) {
                    addons.Data()[i].addon = addon;
                } else {
                    addons.RemoveFast(i);
                    --i;
                }
            }
        }
        FUN_140153d70(this, true);
    }
}
}   // namespace f4m_140332900

// @f4 0x140332ac0
namespace f4m_140332ac0 {
struct Object_140332ac0;
struct Inner_140332ac0;
struct Owner_140332ac0;

bool FUN_14032eb00(Object_140332ac0* object, void* context);
void FUN_14032ee10(Object_140332ac0* object, Owner_140332ac0* owner, void* extra, uint32_t flags);

struct Entry_140332ac0 {
    uint16_t code;
    Object_140332ac0* object;
};

struct Table_140332ac0 {
    Entry_140332ac0* items;
    uint64_t unk08;
    uint32_t count;
};

struct Inner_140332ac0 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    Table_140332ac0 table;
};

struct EntryView_140332ac0 {
    const Entry_140332ac0* pItems;
    EntryView_140332ac0(const Table_140332ac0& arTable) : pItems(arTable.items) {}
    const Entry_140332ac0& operator[](uint32_t auiIndex) const { return pItems[auiIndex]; }
};

struct Owner_140332ac0 {
    Inner_140332ac0* inner;
};

void FUN_140332ac0(Owner_140332ac0* owner, void* context, void* extra, uint32_t flags, uint16_t target)
{
    Table_140332ac0* table = &owner->inner->table;
    uint16_t maxCode = 0;

    for (uint32_t i = 0; i < table->count; ++i)
    {
        const EntryView_140332ac0& kEntries = EntryView_140332ac0(owner->inner->table);
        Object_140332ac0* object = kEntries[i].object;
        if (object && FUN_14032eb00(object, context))
        {
            uint16_t code = table->items[i].code;
            if (code <= target && code > maxCode)
                maxCode = code;
            if (code == 0 || code == target)
                FUN_14032ee10(table->items[i].object, owner, extra, flags);
        }
    }

    if (maxCode == 0 || maxCode == target)
        return;

    for (uint32_t i = 0; i < table->count; ++i)
    {
        const EntryView_140332ac0& kEntries = EntryView_140332ac0(owner->inner->table);
        Object_140332ac0* object = kEntries[i].object;
        if (object && FUN_14032eb00(object, context) && table->items[i].code == maxCode)
            FUN_14032ee10(table->items[i].object, owner, extra, flags);
    }
}
}   // namespace f4m_140332ac0

// @f4 0x140332c00
namespace f4m_140332c00 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_NONE = -1
};

class EnchantmentItem;
class BGSMaterialSwap;
class BGSBlockBashData;
class BGSKeywordForm;

class TESObjectARMA
{
public:
    const char* GetBipedModel(SEX aeSex);
};

class TESObjectARMO : public TESForm
{
public:
    struct ArmorAddon
    {
        uint16_t usIndex;

        TESObjectARMA* pArmorAddon;
    };

    TESObjectARMA* GetAddon(uint32_t index) const
    {
        return static_cast<ArmorAddon*>(ModelArray.data)[index].pArmorAddon;
    }

    void FUN_140332c00(BSSimpleList<char const*>& arList, SEX aeSex);

    // The base component sizes and offsets are known. Their internals are
    // unused by the model lookup and are represented as opaque subobjects.
    struct BoundData
    {
        int16_t minimum[3];
        int16_t maximum[3];
    };
    BoundData bounds;
    std::aligned_storage<32, 8>::type objectTemplate;
    std::aligned_storage<16, 8>::type previewTransform;
    std::aligned_storage<8, 8>::type soundTagComponent;
    std::aligned_storage<16, 8>::type fullName;
    std::aligned_storage<16, 8>::type raceForm;
    std::aligned_storage<24, 8>::type enchantableForm;
    std::aligned_storage<16, 8>::type destructibleObject;
    std::aligned_storage<24, 8>::type pickupPutdownSounds;
    std::aligned_storage<264, 8>::type bipedModelForm;
    std::aligned_storage<16, 8>::type equipType;
    std::aligned_storage<16, 8>::type bipedObjectForm;
    std::aligned_storage<24, 8>::type blockBashData;
    std::aligned_storage<32, 8>::type keywordForm;
    std::aligned_storage<24, 8>::type description;
    std::aligned_storage<16, 8>::type instanceNamingRules;

    struct InstanceData
    {
        std::aligned_storage<16, 8>::type instanceBase;
        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* enchantments;
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* materialSwaps;
        BGSBlockBashData* blockBashData;
        BGSKeywordForm* keywords;
        void* damageTypes;
        void* actorValues;
        float weight;
        float colorRemappingIndex;
        uint32_t value;
        uint32_t health;
        uint32_t staggerRating;
        uint16_t rating;
        uint16_t index;
    };
    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* armorTemplate;
    std::aligned_storage<24, 8>::type attachParents;
};

static_assert(offsetof(TESObjectARMO, ModelArray) == 0x2a8, "Armor model array offset");

static_assert(sizeof(TESObjectARMO) == 0x2e0, "Armor object size");

struct ModelListNode : public BSSimpleList<const char*>
{
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    explicit ModelListNode(const char* item)
    {
        m_item = item;
        m_pkNext = nullptr;
    }
};

__forceinline void AddModelToList(BSSimpleList<const char*>& arList, const char* apModel)
{
    if (!apModel)
        return;

    if (arList.m_item)
    {
        ModelListNode* pNode = new ModelListNode(arList.m_item);
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
        arList.m_item = apModel;
    }
    else
    {
        arList.m_item = apModel;
    }
}

// Build the default armor model list for one sex or for both.
void TESObjectARMO::FUN_140332c00(BSSimpleList<const char*>& arList, SEX aeSex)
{
    for (uint32_t i = 0; i < ModelArray.size; ++i)
    {
        if (aeSex != SEX_NONE)
        {
            AddModelToList(arList, GetAddon(i)->GetBipedModel(aeSex));
        }
        else
        {
            AddModelToList(arList, GetAddon(i)->GetBipedModel(SEX_MALE));
            AddModelToList(arList, GetAddon(i)->GetBipedModel(SEX_FEMALE));
        }
    }
}
}   // namespace f4m_140332c00

// @f4 0x140332db0
namespace f4m_140332db0 {
struct ChildEntry_140332db0 {
    uint64_t unk00;
    void* item;
};

struct ChildList_140332db0 {
    uint8_t unk00[0x2a8];
    ChildEntry_140332db0* entries;
    uint8_t unk2b0[0x8];
    uint32_t count;
};

bool FUN_14032eb00(void* item, void* arg);

bool FUN_140332db0(ChildList_140332db0* list, void* arg)
{
    bool found = false;
    for (uint32_t i = 0; i < list->count && !found; ++i) {
        void* item = list->entries[i].item;
        if (item != 0 && FUN_14032eb00(item, arg)) {
            found = true;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace f4m_140332db0

// @f4 0x140332e20
namespace f4m_140332e20 {
struct ArmorInstanceEntry {
  void *key;
  void *instance;
};
extern bool FUN_14032eb00(void *instance, void *context);
// src: reasoned — tests an indexed armor instance using the supplied context.
bool TestIndexedArmorInstance(const void *armor, void *context,
                              uint32_t index) {
  ArmorInstanceEntry *entries = *reinterpret_cast<ArmorInstanceEntry *const *>(
      static_cast<const uint8_t *>(armor) + 0x2A8);
  void *instance = entries[index].instance;
  return instance && FUN_14032eb00(instance, context);
}
}   // namespace f4m_140332e20

// @f4 0x140332e60
namespace f4m_140332e60 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x1e0];
    Base m_base;
};

void FUN_140332e60(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140332e60

// @f4 0x140332e80
namespace f4m_140332e80 {
// FUN_140332e80: the pointer at +0x758 of the object FUN_14006b2a0 returns.
// src: reasoned (name unknown)
struct Inner_140332e80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    void*    value;  // 758
};

Inner_140332e80* FUN_14006b2a0();

void* FUN_140332e80()
{
    return FUN_14006b2a0()->value;
}
}   // namespace f4m_140332e80

// @f4 0x140332ea0
namespace f4m_140332ea0 {
class ActorValueInfo
{
public:
    char pad00[0x170];
    int eAVType;            // 0x170
};

class TESRace
{
public:
    char pad00[0x4d8];
    const ActorValueInfo* pSlotAVs[32];     // 0x4d8
};

class BGSBipedObjectForm
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool HasPartOf(uint32_t aiSlot) const;
    char pad08[0x10 - 8];
};

class TESObjectARMO
{
public:
    char pad00[0x80];
    TESRace* pRace;                         // 0x80
    char pad88[0x1e0 - 0x88];
    BGSBipedObjectForm bipedObjectData;     // 0x1e0
    bool Protects(const ActorValueInfo& arCondition, bool abOnly) const;
};

// src: PC_PDB_2019 0x140332ea0
bool TESObjectARMO::Protects(const ActorValueInfo& arCondition, bool abOnly) const
{
    bool bFound = false;
    bool bOther = false;
    TESRace* pRaceForm = pRace;
    if (pRaceForm && arCondition.eAVType == 5)
    {
        for (int i = 0; i < 32u; ++i)
        {
            if (!abOnly)
            {
                if (bFound)
                    break;
            }
            else if (bOther)
                break;
            if (bipedObjectData.HasPartOf(i) && i < 32 && pRaceForm->pSlotAVs[i])
            {
                if (pRaceForm->pSlotAVs[i] == &arCondition)
                {
                    bFound = true;
                }
                else
                {
                    bFound = false;
                    bOther = true;
                }
            }
        }
    }
    return bFound;
}
}   // namespace f4m_140332ea0

// @f4 0x140332f70
namespace f4m_140332f70 {
// src: RTTI for TESObjectARMO and public TESForm virtual slot 73,
// GetDesirability.
float GetArmorDesirability(const void *armor, void *instance,
                           const void *user) {
  if (user && *(static_cast<const uint8_t *>(user) + 0x1A) == 65) {
    typedef float (*GetDesirability)(const void *, void *, const void *);
    GetDesirability *methods = *static_cast<GetDesirability *const *>(user);
    return methods[73](user, instance, armor);
  }
  return static_cast<float>(*reinterpret_cast<const uint16_t *>(
      static_cast<const uint8_t *>(armor) + 0x2A4));
}
}   // namespace f4m_140332f70

// @f4 0x140332fb0
namespace f4m_140332fb0 {
void FUN_140141880();

void FUN_140332fb0(void)
{
    FUN_140141880();
    return;
}
}   // namespace f4m_140332fb0

// @f4 0x140332fc0
namespace f4m_140332fc0 {
extern "C" void FUN_140155580(void* self, void* a, void* b, void* c, uint8_t d);

struct Cls_140332fc0 {
    uint8_t unk00[0x30];
};

extern "C" void FUN_140332fc0(Cls_140332fc0* self, void* a, void* b, uint8_t c)
{
    void** vtbl = *reinterpret_cast<void***>(b);
    typedef void* (__fastcall *Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtbl[0x2b8 / 8])(b);
    void* r9 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x30);
    FUN_140155580(reinterpret_cast<uint8_t*>(self) + 0x30, a, b, r9, c);
}
}   // namespace f4m_140332fc0
