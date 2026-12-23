// src/f4staging/f4blk_1405f0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405fe110
namespace f4m_1405fe110 {
class BSFixedString { public: const char* data; ~BSFixedString(); };
class BSFixedStringCS { public: const char* data; ~BSFixedStringCS(); };
class BaseFormComponent { public: virtual ~BaseFormComponent() {} };
class TESForm { public: virtual ~TESForm(); char formData[24]; };
class TESFullName : public BaseFormComponent { public: BSFixedStringCS cFullName; };
class TESDescription : public BaseFormComponent { public: char descriptionData[16]; };
class TESSpellList { public: virtual ~TESSpellList(); void* spellData; };
class BGSSkinForm : public BaseFormComponent { public: void* pSkin; };
class BGSBipedObjectForm { public: virtual ~BGSBipedObjectForm(); unsigned bipedObjectSlots; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase() {} };
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual ~BGSKeywordForm();
    void** keywords;
    unsigned keywordCount;
};
class BGSAttackDataForm { public: virtual ~BGSAttackDataForm(); void* attackData; };
class BGSPropertySheet { public: virtual ~BGSPropertySheet(); void* properties; };
class BGSPreloadable : public BaseFormComponent {};
class TESModel { public: virtual ~TESModel(); char modelData[40]; };
class BGSTextureModel : public TESModel {};
class BGSBehaviorGraphModel : public TESModel {};
class BGSSoundTagComponent { public: virtual ~BGSSoundTagComponent(); };
class BGSAttachParentArray { public: virtual ~BGSAttachParentArray(); void* keywords; unsigned count; };
class TESTexture { public: virtual ~TESTexture(); const char* texture; };

extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);
template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    ~BSTArray() {
        T* items = static_cast<T*>(this->data);
        if (items) {
            if (size) {
                size_t left = size;
                do {
                    items->~T();
                    ++items;
                } while (--left);
            }
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};
struct EquipSlotData;
template <> BSTArray<EquipSlotData>::~BSTArray();

struct MorphSliderTable;
extern void FUN_14060ce20(MorphSliderTable*);
struct MorphSliderTable {
    char tableData[40];
    ~MorphSliderTable() { FUN_14060ce20(this); }
};
struct MorphSlidersMap { void* allocatorState; MorphSliderTable table; };
struct RACE_DATA { char data[256]; };
class BGSMovementType;
namespace Movement { struct MaxSpeeds { float speeds[7][4]; }; }
class TESRace : public TESForm, public TESFullName, public TESDescription,
                public TESSpellList, public BGSSkinForm, public BGSBipedObjectForm,
                public BGSKeywordForm, public BGSAttackDataForm,
                public BGSPropertySheet, public BGSPreloadable {
public:
    struct MOVEMENT_SPEED_OVERRIDE { BGSMovementType* moveType; Movement::MaxSpeeds overrideData; };
    TESModel pSkeletonModel[2];
    TESModel pSkeletonChargenModel[2];
    RACE_DATA Data;
    float fClampFaceGeoValue, fClampFaceGeoValue2;
    BGSTextureModel pBodyTextureModels[2];
    BGSBehaviorGraphModel pBehaviorGraph[2];
    BSFixedString pRootBehaviorGraphName[2], pBehaviorGraphProjectName[2];
    class BGSVoiceType* pDefaultVoiceType[2];
    class BGSBodyPartData* pBodyPartData;
    BGSSoundTagComponent SoundTagComponent;
    BGSAttachParentArray AttachParents;
    BSFixedString cFormEditorID;
    class BGSMaterialType* pBloodImpactMaterial;
    class BGSArtObject* pDismemberBlood;
    class BGSTextureSet *pMeatCapTextureSet, *pMeatCollarTextureSet;
    class BGSSoundDescriptorForm *pCorpseOpenSound, *pCorpseCloseSound;
    BSFixedString cBipedObjectNameA[32];
    class ActorValueInfo* pBipedObjectConditionA[32];
    BSTArray<EquipSlotData> EquipSlotArray;
    unsigned uiValidEquipTypes;
    class TESObjectWEAP* pUnarmedWeapon;
    TESRace *pMorphRace, *pArmorParentRace;
    class TESQuest* pDialogueQuest;
    BSTArray<MOVEMENT_SPEED_OVERRIDE> SpeedOverrideA;
    BSTArray<BSFixedString> pPhonemeTargetsA;
    MorphSlidersMap MorphSliders;
    BGSMovementType* pBaseMoveTypesA[4];
    struct FaceRelatedData* pFaceRelatedData[2];
    struct BodyMorphData* pBodyMorphData[2];
    TESTexture HairColorLookupTexture, HairColorLookupTextureExt;
    virtual ~TESRace();
};
static_assert(sizeof(TESRace) == 0x6d8, "TESRace layout");
extern void FUN_1405fe910(TESRace* self);

// src: PC_PDB_2019 0x1405fe110
TESRace::~TESRace() {
    FUN_1405fe910(this);
}
}   // namespace f4m_1405fe110
