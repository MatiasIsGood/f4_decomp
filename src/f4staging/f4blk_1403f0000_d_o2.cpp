// src/f4staging/f4blk_1403f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1403fd140
namespace f4m_1403fd140 {
// Does nothing (an empty override or callback).
void FUN_1403fd140()
{
}
}   // namespace f4m_1403fd140

// @f4 0x1403fd7c0
namespace f4m_1403fd7c0 {
class BGSKeyword;
class TESNPC;
class TBO_InstanceData;
class BGSInventoryList;
class LOADED_REF_DATA;
class TESBoundObject;
class TESContainer;

enum ENUM_FORM_ID {
    kFORM_ID_MISC = 0x1d
};

template <class T> class BSScrapArray;

// A component's keyword list: the count is all this function reads.
struct BGSKeywordForm {
    void* vtbl;           // +0x00
    void* pad08;          // +0x08
    BGSKeyword** pKeywords; // +0x10
    uint32_t uiNumKeywords; // +0x18
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:

    void* pSourceFiles;   // +0x08
    uint32_t iFormFlags;  // +0x10
    uint32_t iFormID;     // +0x14
    uint16_t sInGameFormFlags; // +0x18
    uint8_t cFormType;    // +0x1a
};

struct ContainerObject {
    int32_t iCount;           // +0x00
    TESBoundObject* pObj;     // +0x08
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectA; // +0x08
    uint32_t uiNumContainerObjects;      // +0x10
};

// TESForm::GetFormComponent (not in the shared symbol map yet)
BaseFormComponent* FUN_140154b60(const TESForm* apForm, uint32_t auiComponentType);

class TESBoundObject : public TESForm {
public:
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    void* pTemplateData;      // +0x1f8 (weapon/armor object template)
};

struct TBO_InstanceData_Keywords {
    void* vtbl;               // +0x00
    void* pad08;              // +0x08
    uint32_t uiNumKeywords;   // +0x10
};

class TBO_InstanceData {
public:
    void* vtbl;                         // +0x00
    void* pad08;                        // +0x08
    TBO_InstanceData_Keywords* pKeywordData; // +0x10
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    class TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abAllowSelf) const;
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};
struct BSTSmartPointerIntrusiveRefCount;

enum CELL_STATE {
    CS_NOT_LOADED = 0
};

class TESObjectCELL {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    CELL_STATE GetCellState() const { return (CELL_STATE)cCellState; }

    uint8_t cCellState;   // +0x44
};

__declspec(align(16)) struct NiPoint3A { float x, y, z, w; };

struct OBJ_REFR {
    NiPoint3A Angle;               // +0x00
    NiPoint3A Location;            // +0x10
    TESBoundObject* pObjectReference; // +0x20
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void ResetInventory(TESContainer* apContainer); // slot 0xa7

    bool InitInventoryIfRequired(bool abIgnoreContainerExtraData);
    void RemoveAllOutfitItems();
    void InitLeveledItems();
    void InitFromContainerExtra();
    void InitScripts();
    uint32_t GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeType, bool abIncludeEquipped, BSScrapArray<TESForm*>* apList) const;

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;    // +0xb8
    OBJ_REFR data;                 // +0xc0
    LOADED_REF_DATA* pLoadedData;  // +0xf0
    BGSInventoryList* pInventoryList; // +0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // +0x100
    uint16_t usRefScale;  // +0x108
    uint8_t eModelState;  // +0x10a
    bool bPredestroyed;   // +0x10b
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;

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
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    bool GetBoolBit12() const { return (uiBoolBits >> 12) & 1; }

    uint32_t uiBoolBits;  // +0x440
};

class TESNPC {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    void* pPowerArmorFurniture; // +0x2a8
};

// PowerArmor::GetFrameKeyword and PowerArmor::GetBatteryKeyword (not in the shared symbol map yet)
BGSKeyword* FUN_1401e2a30();
BGSKeyword* FUN_1401e2990();

namespace PowerArmor {
    void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abAnimate);
}

// src: PC_PDB_2019 0x1403fd7c0
bool TESObjectREFR::InitInventoryIfRequired(bool abIgnoreContainerExtraData)
{
    bool bInit = false;
    TESContainer* pContainer = 0;
    if (data.pObjectReference)
        pContainer = (TESContainer*)FUN_140154b60(data.pObjectReference, 0x544e4343);
    Actor* pActor = cFormType == 0x41 ? (Actor*)this : 0;
    if (pContainer) {
        ContainerObject** pEntries = pContainer->pContainerObjectA;
        uint32_t uiCount = pContainer->uiNumContainerObjects;
        // A qualifying entry ends the scan by moving the index past the end.
        for (uint32_t i = 0; i < uiCount; ++i) {
            ContainerObject* pEntry = pEntries[i];
            if (pEntry && pEntry->pObj) {
                BGSKeywordForm* pKeywords;
                if (pEntry->pObj->cFormType == 0x38) {
                    bInit = true;
                    i = uiCount;
                } else if ((pKeywords = (BGSKeywordForm*)FUN_140154b60(pEntry->pObj, 0x544a424f)) != 0 && pKeywords->uiNumKeywords) {
                    bInit = true;
                    i = uiCount;
                } else if (!bInit && pEntry->pObj->cFormType == 0x2b) {
                    bInit = pEntry->pObj->pTemplateData != 0;
                }
            }
        }

        if (pActor) {
            if (!pActor->GetBoolBit12()) {
                RemoveAllOutfitItems();
                bool bAttached = false;
                if (pParentCell) {
                    switch (pParentCell->GetCellState()) {
                    case 2: case 3: case 4: case 7: case 8:
                        bAttached = true;
                        break;
                    }
                }
                if (bAttached) {
                    bInit = true;
                } else if (!bInit) {
                    TBO_InstanceData* pInstance = spExtraList->GetInstanceData();
                    if (pInstance)
                        bInit = pInstance->pKeywordData && pInstance->pKeywordData->uiNumKeywords;
                }
            }
        }

        if (bInit) {
            if (!pInventoryList && data.pObjectReference) {
                TESContainer* pBaseContainer = (TESContainer*)FUN_140154b60(data.pObjectReference, 0x544e4343);
                if (pBaseContainer)
                    ResetInventory(pBaseContainer);
            }
            InitLeveledItems();
            if (!abIgnoreContainerExtraData)
                InitFromContainerExtra();
            InitScripts();
        }

        if (pActor && pActor->GetNPC() && pActor->GetNPC()->pPowerArmorFurniture) {
            if (!GetKeywordItemCount(FUN_1401e2a30(), kFORM_ID_MISC, true, 0) &&
                !spExtraList->GetLinkedRef(FUN_1401e2990(), true))
                PowerArmor::SwitchToPowerArmor(*pActor, 0, false);
        }
    }
    return bInit;
}
}   // namespace f4m_1403fd7c0

// @f4 0x1403fdac0
namespace f4m_1403fdac0 {
struct InventoryVisitorState {
    void* reference;
    void* callbackContext;
    uint32_t itemFlags;
    uint32_t formType;
    void* currentForm;
    bool matched;
    bool handled;
};

struct BaseContainerVisitor {
    void* entry;
    InventoryVisitorState* state;
};

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
bool FUN_14041d660(void* entries, InventoryVisitorState* state);
void* FUN_140154b60(void* baseForm, uint32_t componentId);
void* FUN_1401a5f80();
bool FUN_14041e950(void* container, BaseContainerVisitor* visitor);

// src: REASONED visits live inventory entries or falls back to the base container.
void VisitReferenceInventoryEntries(unsigned char* reference, void* callbackContext) {
    unsigned char* inventory = *reinterpret_cast<unsigned char**>(reference + 0xF8);
    InventoryVisitorState state = {reference, callbackContext, 0, 0, nullptr, false, false};
    if (inventory) {
        BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(inventory + 0x78);
        FUN_141b10930(lock);
        FUN_14041d660(inventory + 0x58, &state);
        if (lock) {
            FUN_141b10bf0(lock);
        }
    } else {
        void* baseForm = *reinterpret_cast<void**>(reference + 0xE0);
        if (baseForm) {
            const uint32_t containerComponent = 0x544E4343;  // CCNT
            void* container = FUN_140154b60(baseForm, containerComponent);
            if (container) {
                BaseContainerVisitor visitor = {FUN_1401a5f80(), &state};
                FUN_14041e950(container, &visitor);
            }
        }
    }
}
}   // namespace f4m_1403fdac0

// @f4 0x1403fdb80
namespace f4m_1403fdb80 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct EntryVisitor
{
	void* owner;
	void* target;
	uint32_t flags;
	uint32_t formType;
	void* current;
	bool active;
	bool handled;
};

struct EntryList
{
	uint8_t unk00[0x58];
	uint8_t entries[0x20];
	uint8_t lock[0x8];
};

struct ComponentContext
{
	void* data;
	EntryVisitor* visitor;
};

struct EntryOwner
{
	uint8_t unk00[0xe0];
	void* container;
	uint8_t unk08[0x10];
	EntryList* extraList;
};

uint32_t FUN_14041d660(void* entries, EntryVisitor* visitor);
void* FUN_140154b60(void* container, uint32_t signature);
void* FUN_1401a5f80();
void FUN_14041e950(void* component, ComponentContext* context);

// Visits the owner's entries: from its extra list under the list's lock, or from its container component.
void FUN_1403fdb80(EntryOwner* owner, void* target, uint32_t flags)
{
	EntryVisitor visitor = { owner, target, flags, 0, NULL, true, false };
	EntryList* list = owner->extraList;
	if (list)
	{
		void* lock = list->lock;
		FUN_141b10930(lock);
		FUN_14041d660(list->entries, &visitor);
		if (lock)
			FUN_141b10bf0(lock);
		return;
	}
	if (!owner->container)
		return;
	void* component = FUN_140154b60(owner->container, 'TNCC');
	if (!component)
		return;
	ComponentContext context = { FUN_1401a5f80(), &visitor };
	FUN_14041e950(component, &context);
}
}   // namespace f4m_1403fdb80

// @f4 0x1403fdc40
namespace f4m_1403fdc40 {
struct TESObjectREFR;
struct Object2;

struct TESObjectREFR
{
    bool pad0[0x1a];
    int8_t m1a; // +0x1a
    uint8_t pad1b[0xc5];
    void* me0; // +0xe0
    TESObjectREFR(const TESObjectREFR& rhs_) : m1a((&rhs_.m1a)[0]) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad1b, (&rhs_.pad1b)[0], sizeof(pad1b)); }
    TESObjectREFR() {}
};

struct Object2
{
    uint32_t pad0[0x1a];
    unsigned char m68; // +0x68
};

void FUN_1401497f0(void*, void*, void*);
void FUN_14047f570(void*, unsigned char);

template<class T> inline T QLoad(const T& v) { return v;
}

void FUN_1403fdc40(TESObjectREFR* apThis, void* apArg1)
{
    Object2* value = (((&apThis->m1a)[0] == 0x41 ? apThis : 0) != 0) ? ((Object2*)QLoad(apThis->me0)) : 0;
    if (value != 0)
    {
        FUN_1401497f0(&value->m68, apArg1, apThis);
        return;
    }
    FUN_14047f570(apThis, 1);
}
}   // namespace f4m_1403fdc40

// @f4 0x1403fded0
namespace f4m_1403fded0 {
extern void FUN_1401aca10(void*, void* key, uint32_t index, void* payload);

// src: REASONED forwards the consumed call arguments only when the child reference is present.
void DispatchToOptionalChild_1403fded0(void* const* fields, void* key, uint32_t index, void* payload) {
    if (void* child = fields[31]) {
        FUN_1401aca10(child, key, index, payload);
    }
}
}   // namespace f4m_1403fded0

// @f4 0x1403fdef0
namespace f4m_1403fdef0 {
uint64_t FUN_1401acaa0(uint64_t, uint64_t);

void FUN_1403fdef0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value2;
    FUN_1401acaa0(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace f4m_1403fdef0

// @f4 0x1403fdf20
namespace f4m_1403fdf20 {
extern "C" uint32_t FUN_1401abc40(void* rcx);

extern "C" uint32_t FUN_1403fdf20(void* self)
{
    void* ptr = *(void**)((uint8_t*)self + 0xf8);
    if (ptr != nullptr)
    {
        return FUN_1401abc40(ptr);
    }
    return 0xFFFFFFFF;
}
}   // namespace f4m_1403fdf20

// @f4 0x1403fdf40
namespace f4m_1403fdf40 {
uint64_t FUN_1403fdf40(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x68);
        if (!(static_cast<uint32_t>(arg2) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
            return ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) << 4) + value3);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1403fdf40

// @f4 0x1403fdf70
namespace f4m_1403fdf70 {
extern "C" uint32_t FUN_1401abc40(void* container);

// One 16-byte entry of the container's array.  src: reasoned name
struct Entry
{
    uint64_t m_uiA;  // 0x00
    uint64_t m_uiB;  // 0x08
};

// The container that owns the entry array.  src: reasoned name
struct Container
{
    uint8_t m_auGap00[0x58];
    Entry* m_pEntries;   // 0x58
    uint8_t m_auGap60[8];
    uint32_t m_uiCount;  // 0x68
};

// The object that refers to the container.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0xf8];
    Container* m_pContainer;  // 0xf8
};

// src: reasoned name — resolves an index and returns the matching entry.
Entry* FUN_1403fdf70(Owner* self)
{
    if (self->m_pContainer != NULL)
    {
        uint32_t index = FUN_1401abc40(self->m_pContainer);
        if (index < self->m_pContainer->m_uiCount)
            return &self->m_pContainer->m_pEntries[index];
    }

    return NULL;
}
}   // namespace f4m_1403fdf70

// @f4 0x1403fdfc0
namespace f4m_1403fdfc0 {
extern "C" int FUN_1401abc40(void* self, void* arg);
extern "C" int FUN_1401a6230(void* self, void* arg);

struct Cls_1403fdfc0 {
    uint8_t unk00[0xf8];
    void* unk_f8;
};

struct Vtbl_1403fdfc0 {
    uint8_t unk00[0x170];
    bool (*fn170)(void*);
};

struct Cls_1403fdfc0_b {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[8];
    uint32_t unk68;
};

extern "C" int FUN_1403fdfc0(Cls_1403fdfc0* self, void** arg)
{
    void* rcx = arg[0];
    if (rcx != nullptr) {
        Vtbl_1403fdfc0* vtbl = *reinterpret_cast<Vtbl_1403fdfc0**>(rcx);
        if (vtbl->fn170(rcx)) {
            void* p = self->unk_f8;
            if (p != nullptr) {
                int idx = FUN_1401abc40(p, arg[0]);
                Cls_1403fdfc0_b* b = static_cast<Cls_1403fdfc0_b*>(self->unk_f8);
                if (static_cast<uint32_t>(idx) < b->unk68) {
                    void* slot = reinterpret_cast<uint8_t*>(b->unk58) + (static_cast<uint64_t>(static_cast<uint32_t>(idx)) << 4);
                    if (slot != nullptr) {
                        return FUN_1401a6230(slot, arg[1]);
                    }
                }
            }
        }
    }
    return -1;
}
}   // namespace f4m_1403fdfc0
