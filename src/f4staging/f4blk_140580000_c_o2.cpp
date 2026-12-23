// src/f4staging/f4blk_140580000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14058c480
namespace f4m_14058c480 {
class Controller {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void SetActive(bool active);
};

class TESObjectREFR {
public:
    bool IsDisabled() const { return ((formFlags >> 14) & 1) != 0; }
    bool IsPersistent() const { return ((formFlags >> 3) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t formFlags;
    uint8_t unk14[0x94];
    Controller* controller;
};

void FUN_140153d90(TESObjectREFR* ref, bool enable);

// Activates the controller when enabling a persistent, not disabled reference, then applies the change.
void FUN_14058c480(TESObjectREFR* ref, bool enable) {
    if (!ref->IsDisabled() && enable && ref->IsPersistent() && ref->controller) {
        ref->controller->SetActive(true);
    }
    FUN_140153d90(ref, enable);
}
}   // namespace f4m_14058c480

// @f4 0x14058c4e0
namespace f4m_14058c4e0 {
// addr: 0x140560680
// src: public PC_PDB_2019 0x140560680 BGSDialogueBranch::BelongsInGroup

struct GroupForm_140560680
{
    unsigned int form;
    unsigned int length;
    unsigned int label;
    unsigned int groupType;
};

struct Quest_140560680
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool BelongsInGroup(GroupForm_140560680* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

struct Branch_140560680
{
    char pad00[0x20];
    unsigned int uiFlags;
    char pad24[4];
    uint8_t gap1[0x80];
    Quest_140560680* pQuest;
};

extern unsigned int DAT_1436d6810;
extern unsigned int DAT_1436d73b0;

bool FUN_1401547e0(const Quest_140560680* apForm, unsigned int aiFormID);

bool FUN_14058c4e0(Branch_140560680* self, GroupForm_140560680* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == DAT_1436d6810)
    {
        Quest_140560680* quest = self->pQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->groupType == 10 && FUN_1401547e0(quest, apGroupFORM->label))
                    result = true;
                else if (apGroupFORM->groupType == 0 && apGroupFORM->label == DAT_1436d73b0)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_14058c4e0

// @f4 0x14058c5b0
namespace f4m_14058c5b0 {
// Fills a group header for the form's quest when there is a header, a top-level quest group as the parent, and a quest: group type 10 labelled with the quest's form ID. Without that, only the header's record code is cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

// FORM_GROUP (CommonLibF4 TESFile.h names the type only); its fields are named by their offset.
struct FORM_GROUP
{
    unsigned char unknown00[0x8];
    uint32_t unknown08;   // 08
    uint32_t unknown0C;   // 0C
};

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry DAT_1436d67e0[];   // the form type table

// src: RTTI (TESForm); formID after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0xC];
    uint32_t formID;   // 014
    unsigned char unknown018[0x8];
};

// src: RTTI (TESQuest)
class TESQuest : public TESForm
{
};

// src: RTTI (BGSScene); parentQuest after CommonLibF4 TESForms.h
class BGSScene : public TESForm
{
public:
    void FUN_14058c5b0(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x88];
    TESQuest* parentQuest;   // 0A8
};

void BGSScene::FUN_14058c5b0(FORM* header, FORM_GROUP* group)
{
    if (header)
    {
        header->form = 0;
        if (group)
        {
            TESQuest* owner = parentQuest;
            if (owner && group->unknown0C == 0 && group->unknown08 == DAT_1436d67e0[0x50].recordCode)
            {
                header->form = DAT_1436d67e0[2].recordCode;
                header->formID = 10;
                header->flags = owner->formID;
                header->length = 0;
                header->versionControl = 0;
            }
        }
    }
}
}   // namespace f4m_14058c5b0

// @f4 0x14058c610
namespace f4m_14058c610 {
struct LayerData
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;

    uint32_t Find(uint32_t id) const;
};

struct LayerState
{
    uint8_t objectState[0x48];
    LayerData layerIds;
    void* layerIdAllocator;
    void* flagsAllocator;
    void* flagsStorage;
    LayerData layerFlags;

    void FUN_14058c610(uint32_t layerId, uint32_t channel, uint32_t mode);
};

inline uint32_t LayerData::Find(uint32_t id) const
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < count && index == uint32_t(-1); ++i)
        if (entries[i] == id)
            index = i;
    return index;
}

void LayerState::FUN_14058c610(uint32_t layerId, uint32_t channel, uint32_t mode)
{
    const uint32_t bit = channel * 2;
    uint32_t index = layerIds.Find(layerId);
    if (index < layerFlags.count)
    {
        uint32_t& word = layerFlags.entries[index];
        uint32_t updated = word;
        if (mode == 1)
            updated |= 1u << bit;
        else
            updated &= ~(1u << bit);

        if (mode == 2)
            updated |= 1u << (bit + 1);
        else
            updated &= ~(1u << (bit + 1));
        word = updated;
    }
}
}   // namespace f4m_14058c610

// @f4 0x14058c6c0
namespace f4m_14058c6c0 {
// An array of ids: the heap allocator followed by the shared base with its size.
// src: BSTArray layout
struct IdArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The object this function belongs to: two inline id arrays and the pointer to
// the shared owner that holds the live ones.  src: reasoned name
struct SlotObject
{
    uint8_t pad00[0x48];  // 0x00
    IdArray ids;          // 0x48
    uint8_t pad60[0x18];  // 0x60
    IdArray flags;        // 0x78
    uint8_t pad90[0x20];  // 0x90
    void* owner;          // 0xb0
};

// Returns the live id array of the owner.  src: reasoned name
extern "C" IdArray* FUN_14058cb40(void* owner);
// Returns the live flag array of the owner.  src: reasoned name
extern "C" IdArray* FUN_14058cbd0(void* owner);

// Finds the key's position in the id array, then reads the two flag bits that
// belong to the slot and returns 1 for the first set bit, 2 for the second, or
// 0 when neither is set.  src: reasoned name
uint32_t FUN_14058c6c0(SlotObject* self, uint32_t key, uint32_t slot)
{
    void* owner = self->owner;
    uint32_t result = 0;
    IdArray* ids = owner ? FUN_14058cb40(owner) : &self->ids;
    uint32_t count = ids->base.size;
    uint32_t bitBase = slot * 2;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
        if (((uint32_t*)ids->allocator.data)[i] == key)
            found = i;
    }
    IdArray* flags = owner ? FUN_14058cbd0(owner) : &self->flags;
    if (found < flags->base.size) {
        uint32_t bits = ((uint32_t*)flags->allocator.data)[found];
        uint32_t i = 1;
        uint32_t bit = bitBase - 1;
        while (result == 0) {
            if (i - 1 >= 2)
                break;
            uint8_t b = (uint8_t)(bit + i);
            if (bits & (1u << b))
                result = i;
            ++i;
        }
    }
    return result;
}
}   // namespace f4m_14058c6c0

// @f4 0x14058c7a0
namespace f4m_14058c7a0 {
// src: PC_PDB_2019 (class key; members as the game's BSTArray: heap block, then the count)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    // src: PC_PDB_2019 GetItemIndex (kept copy 0x14018d660): the index of the first item equal to the given one, or -1
    int GetItemIndex(const T& aItem, uint32_t auiStartIndex = 0) const
    {
        int iIndex = -1;
        for (uint32_t i = auiStartIndex; i < size && iIndex == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }
};

// src: PC_PDB_2019 (enum key; the value is a bit number in the actor flag words)
enum SCENE_ACTOR_FLAG
{
};

class BGSScenePhase;
class BGSSceneAction;
class TESQuest;

// src: PC_PDB_2019 (layout from offset 0x28; the TESForm / IKeywordFormBase bases are not used here)
class BGSScene
{
public:
    // src: PC_PDB_2019 GetActors (kept copy 0x14058cb40): the template scene's actors when there is one
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

    // src: reasoned name (the actor flags twin of GetActors; kept copy 0x14058cbb0, not in the map)
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& FUN_14058cbb0() const
    {
        return pTemplateScene ? pTemplateScene->FUN_14058cbb0() : ActorFlagsA;
    }

    bool GetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag) const;

    uint8_t unk000[0x28];                                                   // 00 TESForm, IKeywordFormBase
    uint32_t m_uFlags;                                                      // 28 NiTFlags<unsigned int,BGSScene>
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;                // 30
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;                  // 48
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;              // 60
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorProgressionFlagsA;   // 78
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;              // 90
    TESQuest* pParentQuest;                                                 // a8
    BGSScene* pTemplateScene;                                               // b0
};

// src: PC_PDB_2019 0x14058c7a0
bool BGSScene::GetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag) const
{
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& rActors = GetActors();
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& rFlags = FUN_14058cbb0();
    const uint32_t uiIndex = rActors.GetItemIndex(aiAliasID);
    int iValue;  // Q14: an int result with if/else gives the game's mov eax,1 / jb select; a bool local or a return expression gives setb
    if (uiIndex < rFlags.size && (rFlags[uiIndex] & (1 << aeFlag)))
        iValue = 1;
    else
        iValue = 0;
    return iValue != 0;
}
}   // namespace f4m_14058c7a0

// @f4 0x14058c870
namespace f4m_14058c870 {
// Scene actor flag index. The routine only shifts by it, so no enumerators are
// needed here.
enum SCENE_ACTOR_FLAG : unsigned int;

// One engine array of 32-bit values: element block at 0, the shared element
// count at 0x10.
struct SceneValueArray
{
    unsigned int* data;  // 0x00
    uint64_t data08;     // 0x08
    BSTArrayBase base;   // 0x10
};

// A scene. Only the two actor arrays are used by this routine; the rest of the
// layout follows the original class.
struct BGSScene
{
    uint64_t data00;                         // 0x00
    uint64_t data08;                         // 0x08
    uint64_t data10;                         // 0x10
    uint64_t data18;                         // 0x18
    uint64_t data20;                         // 0x20
    uint32_t m_uFlags;                       // 0x28
    uint32_t data2c;                         // 0x2c
    SceneValueArray PhasesA;                 // 0x30
    SceneValueArray ActorsA;                 // 0x48
    SceneValueArray ActorFlagsA;             // 0x60
    SceneValueArray ActorProgressionFlagsA;  // 0x78
    SceneValueArray ActionsA;                // 0x90
    void* pParentQuest;                      // 0xa8
    void* pTemplateScene;                    // 0xb0
    uint32_t uiFlags;                        // 0xb8
    uint32_t dataBc;                         // 0xbc
    uint64_t RepeatConditions;               // 0xc0
    uint32_t iSpeakerID;                     // 0xc8
    uint32_t iCurrentActivePhase;            // 0xcc
    uint32_t iStartPhase;                    // 0xd0
    float fRandomSceneTimer;                 // 0xd4
    float fMaxREFDistanceCenter;             // 0xd8
    uint32_t hTargetRef;                     // 0xdc
    bool bShouldNotRotateToTrack;            // 0xe0

    void SetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag, bool abValue);
};

// Finds the actor's slot and sets or clears its bit in the parallel flag array.
// src: PC_PDB_2019 0x14058c870
void BGSScene::SetSceneActorFlagValue(unsigned int aiAliasID, SCENE_ACTOR_FLAG aeFlag, bool abValue)
{
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = 0; i < ActorsA.base.size && index == 0xFFFFFFFF; ++i)
    {
        if (ActorsA.data[i] == aiAliasID)
            index = i;
    }

    if (abValue)
        ActorFlagsA.data[index] |= 1u << aeFlag;
    else
        ActorFlagsA.data[index] &= ~(1u << aeFlag);
}
}   // namespace f4m_14058c870

// @f4 0x14058c8e0
namespace f4m_14058c8e0 {
extern "C" void* FUN_14058cb40(void* self);

struct Cls_14058c8e0 {
    uint8_t unk00[0x48];
    uint8_t unk48[0x68];
    void* ptrB0;
};

struct Table_14058c8e0 {
    uint32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" bool FUN_14058c8e0(Cls_14058c8e0* self, uint32_t value)
{
    void* p = self->ptrB0;
    Table_14058c8e0* table;
    if (p != nullptr) {
        table = static_cast<Table_14058c8e0*>(FUN_14058cb40(p));
    } else {
        table = reinterpret_cast<Table_14058c8e0*>(self->unk48);
    }
    uint32_t count = table->count;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && idx == 0xFFFFFFFF; ++i) {
        if (table->data[i] == value) {
            idx = i;
        }
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_14058c8e0

// @f4 0x14058c950
namespace f4m_14058c950 {
// addr: 0x14058c950
// src: reasoned, PC_PDB_2019 0x14058c950

class BGSSceneAction_14058c950;

struct BSTArray_14058c950
{
    BGSSceneAction_14058c950** pData;
    uint32_t uiCapacity;
    uint32_t unk0c;
    uint32_t uiSize;
    uint32_t unk14;
};

bool FUN_1405918e0(BGSSceneAction_14058c950* apAction, unsigned int aiUniqueID);

class BGSScene_14058c950
{
public:
    BGSSceneAction_14058c950* FUN_14058c950(unsigned int aiUniqueID);
    char pad000[0x90];
    BSTArray_14058c950 ActionsA;
};

BGSSceneAction_14058c950* BGSScene_14058c950::FUN_14058c950(unsigned int aiUniqueID)
{
    BGSSceneAction_14058c950* result = nullptr;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t n = ActionsA.uiSize;
    for (uint32_t i = 0; i < n && idx == 0xFFFFFFFF; i++)
    {
        BGSSceneAction_14058c950** p = ActionsA.pData;
        if (FUN_1405918e0(p[i], aiUniqueID))
            idx = i;
    }
    if (idx != 0xFFFFFFFF)
        result = ActionsA.pData[idx];
    return result;
}
}   // namespace f4m_14058c950

// @f4 0x14058c9e0
namespace f4m_14058c9e0 {
struct TESObjectREFR;
struct TESQuest;
struct BGSBaseAlias;
struct BGSScene;

enum SCENE_ACTOR_FLAG : unsigned int
{
    SCENE_ACTOR_FLAG_NONE = 0
};

struct BGSBaseAlias
{
    uint8_t pad0[0x1f];
    uint8_t flags;
};

struct TESQuest
{
    BGSBaseAlias* GetAlias(unsigned int aliasID) const;
};

struct BGSScene
{
    uint8_t pad0[0xa8];
    TESQuest* pParentQuest;

    unsigned int GetReferencesSceneID(const TESObjectREFR* apRef) const;
    bool GetSceneActorFlagValue(unsigned int auiSceneID, SCENE_ACTOR_FLAG aeFlag) const;
    bool ComputeSceneActorFlagValue(const TESObjectREFR* apRef, SCENE_ACTOR_FLAG aeFlag) const;
};

unsigned int FUN_14058f5e0(const BGSScene* scene, const TESObjectREFR* ref);
BGSBaseAlias* FUN_1405d98e0(const TESQuest* quest, unsigned int aliasID);
bool FUN_14058c7a0(const BGSScene* scene, unsigned int sceneID, SCENE_ACTOR_FLAG flag);

// src: PC_PDB_2019 0x14058c9e0
bool BGSScene::ComputeSceneActorFlagValue(const TESObjectREFR* apRef, SCENE_ACTOR_FLAG aeFlag) const
{
    unsigned int sceneID = FUN_14058f5e0(this, apRef);
    bool result = false;
    if (aeFlag == (SCENE_ACTOR_FLAG)1)
    {
        BGSBaseAlias* alias = FUN_1405d98e0(pParentQuest, sceneID);
        if (alias != nullptr)
        {
            result = (alias->flags & (uint8_t)aeFlag) != 0;
        }
    }
    if (!result)
    {
        result = FUN_14058c7a0(this, sceneID, aeFlag);
    }
    return result;
}
}   // namespace f4m_14058c9e0

// @f4 0x14058ca40
namespace f4m_14058ca40 {
class BGSScene;

class BGSScenePhase
{
public:
	bool IsFlagA() const { return (flags & 1) != 0; }
	bool IsFlagC() const { return ((flags >> 2) & 1) != 0; }

	uint8_t unk00[0x10];
	uint16_t flags;  // 10
};

struct PhaseArray
{
	BGSScenePhase** data;  // 00
	uint32_t capacity;     // 08
	uint32_t pad0C;
	uint32_t size;         // 10
	uint32_t pad14;
};

struct ActionCopier
{
	uint32_t* phaseIndex;
	BGSScene* scene;
	uint32_t* newPhaseIndex;
};

struct ActionArray
{
	void FUN_140592610(ActionCopier& a_func);
	uint8_t unk00[0x18];
};

class BGSScene
{
public:
	void CopyInheritedPhasesAndActions();
	void AddPhase(BGSScenePhase* a_phase, uint32_t a_index);

	bool InheritedCopied() const { return ((formFlags >> 11) & 1) != 0; }

	uint8_t unk00[0x28];
	uint32_t formFlags;       // 28
	uint32_t unk2C;
	PhaseArray phases;        // 30
	uint8_t unk48[0x90 - 0x48];
	ActionArray actions;      // 90
	uint8_t unkA8[0xB0 - 0xA8];
	BGSScene* parentScene;    // B0
};

// src: PC_PDB_2019 0x14058ca40
void BGSScene::CopyInheritedPhasesAndActions()
{
	if (!InheritedCopied() && parentScene) {
		uint32_t count = parentScene->phases.size;
		for (uint32_t i = 0; i < count; ++i) {
			BGSScenePhase* phase = parentScene->phases.data[i];
			if (phase && phase->IsFlagA() && phase->IsFlagC()) {
				AddPhase(phase, 0xFFFFFFFF);
				uint32_t newIndex = phases.size - 1;
				ActionCopier copier = { &i, this, &newIndex };
				parentScene->actions.FUN_140592610(copier);
			}
		}
	}
	formFlags |= 0x800;
}
}   // namespace f4m_14058ca40

// @f4 0x14058cb40
namespace f4m_14058cb40 {
struct ParentedRecord_14058cb40
{
    char reserved00[0x48];
    char block[0xb0 - 0x48];
    ParentedRecord_14058cb40* parent;
};

char* FUN_14058cb40(ParentedRecord_14058cb40* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x48)
char* ParentedRecord_GetRootBlock_14058cb40(ParentedRecord_14058cb40* record)
{
    if (record->parent)
        return FUN_14058cb40(record->parent);
    return record->block;
}
}   // namespace f4m_14058cb40

// @f4 0x14058cb60
namespace f4m_14058cb60 {
struct Result { void* field00; void* field08; uint32_t value; };
struct Node {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    Result embedded;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fieldA0;
    void* fieldA8;
    Node* parent;
};
Result* FUN_14058cb40(Node*);
uint32_t FUN_14058cb60(Node* node)
{
    Node* parent = node->parent;
    if (parent) {
        Result* result = parent->parent ? FUN_14058cb40(parent->parent) : &parent->embedded;
        return result->value;
    }
    return node->embedded.value;
}
}   // namespace f4m_14058cb60

// @f4 0x14058cbb0
namespace f4m_14058cbb0 {
struct ParentedRecord_14058cbb0
{
    char reserved00[0x60];
    char block[0xb0 - 0x60];
    ParentedRecord_14058cbb0* parent;
};

char* FUN_14058cbb0(ParentedRecord_14058cbb0* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x60)
char* ParentedRecord_GetRootBlock_14058cbb0(ParentedRecord_14058cbb0* record)
{
    if (record->parent)
        return FUN_14058cbb0(record->parent);
    return record->block;
}
}   // namespace f4m_14058cbb0

// @f4 0x14058cbd0
namespace f4m_14058cbd0 {
struct ParentedRecord_14058cbd0
{
    char reserved00[0x78];
    char block[0xb0 - 0x78];
    ParentedRecord_14058cbd0* parent;
};

char* FUN_14058cbd0(ParentedRecord_14058cbd0* record);

// src: reasoned name (walks to the root through the parent pointer at +0xb0, returns the root's block at +0x78)
char* ParentedRecord_GetRootBlock_14058cbd0(ParentedRecord_14058cbd0* record)
{
    if (record->parent)
        return FUN_14058cbd0(record->parent);
    return record->block;
}
}   // namespace f4m_14058cbd0

// @f4 0x14058cbf0
namespace f4m_14058cbf0 {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern const unsigned short DAT_142cbbbc0; // the "no stage" value (0xffff)

// Scatter-table hash map keyed by pointer (24-byte entries: key, value, next; a sentinel marks the chain end).
template <class Key, class Value> class BSTHashMap
{
public:
	struct Entry
	{
		Key key;
		Value value;
		Entry* pNext;
	};

	Entry* Find(const Key& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
		if (!pEntries)
			return 0;
		Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
		if (!pEntry || !pEntry->pNext)
			return 0;
		Entry* pResult = 0;
		do
		{
			if (pEntry->key == arKey)
			{
				pResult = pEntry;
				break;
			}
			pEntry = pEntry->pNext;
		} while (pEntry && pEntry != pSentinel);
		return pResult;
	}

	bool GetAt(const Key& arKey, Value& arValue) const
	{
		Entry* pEntry = Find(arKey);
		if (!pEntry)
			return false;
		arValue = pEntry->value;
		return true;
	}

	char pad00[0xc];
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	Entry* pSentinel;
	char pad20[0x8];
	Entry* pEntries;
};

class BGSScene
{
public:
	struct QuestStageData
	{
		unsigned short usBeginStage;
		unsigned short usEndStage;
	};

	void GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const;
};

extern BSTHashMap<const BGSScene*, BGSScene::QuestStageData> DAT_143714718; // scene -> quest stage range

// src: PC_PDB_2019 0x14058cbf0
void BGSScene::GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const
{
	QuestStageData kstageData;
	kstageData.usBeginStage = DAT_142cbbbc0;
	kstageData.usEndStage = DAT_142cbbbc0;
	DAT_143714718.GetAt(this, kstageData);
	arusBeginStage = kstageData.usBeginStage;
	arusEndStage = kstageData.usEndStage;
}
}   // namespace f4m_14058cbf0

// @f4 0x14058ccb0
namespace f4m_14058ccb0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t gap;
    HashEntry* entries;
};

struct KeyPair
{
    uint16_t first;
    uint16_t second;
};

extern HashTable DAT_143714720;
extern uint16_t DAT_142cbbbc0;

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);
extern bool FUN_1405939e0(HashTable* table, HashEntry* entries, uint32_t hash, uint64_t* key, KeyPair* pair, uint8_t* result);
extern void FUN_140596170(HashTable* table);

// Removes the entry for a key from a chained hash table when both values equal the default, otherwise inserts it.
void FUN_14058ccb0(uint64_t key, uint16_t first, uint16_t second)
{
    if (first == DAT_142cbbbc0 && second == DAT_142cbbbc0) {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        HashEntry* entries = DAT_143714720.entries;
        if (entries) {
            HashEntry* entry = &entries[hash & (DAT_143714720.capacity - 1)];
            if (entry->next) {
                HashEntry* previous = 0;
                do {
                    if (entry->key == key) {
                        HashEntry* next = entry->next;
                        if (next == DAT_143714720.chainEnd) {
                            if (previous)
                                previous->next = DAT_143714720.chainEnd;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++DAT_143714720.freeCount;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != DAT_143714720.chainEnd);
            }
        }
    } else {
        uint64_t keyCopy = key;
        KeyPair pair;
        pair.first = first;
        pair.second = second;
        uint32_t hash;
        uint8_t result;
        FUN_141b10830(&hash, key, 0);
        uint32_t hashCopy = hash;
        if (!FUN_1405939e0(&DAT_143714720, DAT_143714720.entries, hashCopy, &keyCopy, &pair, &result)) {
            do {
                FUN_140596170(&DAT_143714720);
            } while (!FUN_1405939e0(&DAT_143714720, DAT_143714720.entries, hashCopy, &keyCopy, &pair, &result));
        }
    }
}
}   // namespace f4m_14058ccb0
