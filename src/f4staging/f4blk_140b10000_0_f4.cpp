// src/f4staging/f4blk_140b10000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x140b10ce0
namespace f4m_140b10ce0 {
extern "C" {
    void FUN_141b10fc0(BSTArrayBase* self);
    void FUN_141b11250(BSTArrayHeapAllocator* self);
}

class BGSConstructibleObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint64_t pad08;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
};

class ExamineMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual ~ExamineMenu();
    uint8_t pad18[0x810 - 0x18];
};

class CookingMenu : public ExamineMenu {
public:
    virtual ~CookingMenu();

    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> AvailableRecipes;
    bool bFilledModSlots;
    bool bSelectedValidRecipe;
};

// src: PC_PDB_2019 0x140b10ce0
CookingMenu::~CookingMenu() {
}
}   // namespace f4m_140b10ce0

// @f4 0x140b10dc0
namespace f4m_140b10dc0 {
class ExtraDataList;
class TBO_InstanceData;
class BGSKeyword;
class BGSSoundDescriptorForm;
class TESFurniture : public TESForm {};
class TESBoundObject : public TESForm {};
class BGSConstructibleObject : public TESForm {
public:
    char recipeComponents[0x40];
    TESForm* pCreatedItem;
    BGSKeyword* pBenchKeyword;
    struct { unsigned short numConstructed; } Data;
};
extern TBO_InstanceData* FUN_14008a430(const ExtraDataList*);
struct IKeywordFormBase {
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
struct ReferenceEventBases { virtual ~ReferenceEventBases(); char events[0x28]; };
class TESObjectREFR : public TESForm, public ReferenceEventBases, public IKeywordFormBase {
public:
    char referenceState[0xe0-0x58];
    TESForm* objectReference;
    char loadedState[0x18];
    ExtraDataList* spExtraList;
    bool HasKeyword(const BGSKeyword* keyword) const {
        const IKeywordFormBase* keywordForm = this;
        TBO_InstanceData* data = FUN_14008a430(spExtraList);
        return keywordForm->HasKeyword(keyword, data);
    }
    TESForm* GetObjectReference() const { return objectReference; }
};
class PlayerCharacter : public TESObjectREFR {
public:
    class ScopedInventoryChangeMessageContext {
        bool showAdd, showDrop;
    public:
        ScopedInventoryChangeMessageContext(bool, bool);
        ~ScopedInventoryChangeMessageContext();
    };
};
extern PlayerCharacter* DAT_145aa4388;
extern BGSKeyword* DAT_1458e3448;
extern BGSSoundDescriptorForm* DAT_1458d30f0;
extern BGSSoundDescriptorForm* DAT_1458d3128;
extern float DAT_143732458, DAT_143732440, DAT_143732470;
extern TBO_InstanceData* FUN_14008a430(const ExtraDataList*);
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRef(); }
    ~BSTSmartPointer() { if (ptr) ptr->DecRef(); }
};
class ExtraDataList { public: void IncRef(); void DecRef(); };
typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> ExtraListPtr;
extern void FUN_1403fbb00(TESObjectREFR*, TESBoundObject*, ExtraListPtr, unsigned, TESObjectREFR*, const void*, const TESObjectREFR*);
struct TutorialEvent { BSFixedString eventName; TESForm* associatedForm; };
struct TutorialEventSources { char otherSources[0x120]; char tutorialSource; };
extern TutorialEventSources* DAT_1458d0898;
extern BSFixedString* FUN_141b41d40(BSFixedString*, const char*);
extern BSFixedString* FUN_141b41d70(BSFixedString*, const BSFixedString&);
extern void FUN_141b41e60(BSFixedString*);
extern void FUN_140b14510(void*, const TutorialEvent&);
extern void FUN_140e96250(const TESFurniture*, const BGSConstructibleObject*);

namespace Scaleform { namespace GFx {
class Value;
extern bool FUN_1420a8060(void*, void*, const char*, Value*, bool);
extern void FUN_1420b9c80(void*, Value*, void*);
class Value {
public:
    void* pObjectInterface;
    unsigned Type;
    union { bool BValue; void* pData; } mValue;
    unsigned __int64 DataAux;
    Value(): pObjectInterface(0), Type(0) {}
    ~Value() {
        if (IsManagedValue())
            FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    bool GetMember(const char* name, Value* value) const {
        return FUN_1420a8060(pObjectInterface, mValue.pData, name, value, (Type & 0x8f) == 10);
    }
};
}}
struct ModChoiceData {
    TESForm* object;
    const BGSConstructibleObject* recipe;
    void* requiredItems;
    BSTArrayHeapAllocator requiredPerkStorage;
    BSTArrayBase requiredPerks;
    unsigned char rank, index;
    char choiceState[6];
};
class ExamineMenu {
public:
    struct Methods { void* menuFunctions[63]; void (*UpdateModChoiceList)(ExamineMenu*); }* methods;
    char inputState[0x18];
    Scaleform::GFx::Value MenuObj;
    char workbenchState[0x2d0-0x40];
    ModChoiceData* ModChoiceArray;
    char arrayState[0x10];
    unsigned uiModChoiceIndex;
    char selectionState[0xc];
    TESObjectREFR* spWorkbenchRef;
    char examineState[0x558-0x300];
    bool bQueueItemHighlight;
protected:
    void ConsumeSelectedItems(bool, const BGSSoundDescriptorForm*);
public:
    void RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject*, float, float, float);
    void UpdateRequiredPartsList();
};
class CookingMenu : public ExamineMenu {
protected:
    void BuildConfirmed(bool);
};

// src: PC_PDB_2019 0x140b10dc0
void CookingMenu::BuildConfirmed(bool)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext suppressDropSounds(false, true);
    const BGSConstructibleObject* recipe = ModChoiceArray[uiModChoiceIndex].recipe;
    if (recipe) {
        TESForm* item = recipe->pCreatedItem;
        TESBoundObject* bound = item && item->IsBoundObject() ? static_cast<TESBoundObject*>(item) : 0;
        FUN_1403fbb00(DAT_145aa4388, bound, ExtraListPtr(), recipe->Data.numConstructed, 0, 0, 0);

        Scaleform::GFx::Value autoBuild;
        MenuObj.GetMember("autoBuild", &autoBuild);
        TESObjectREFR* bench = spWorkbenchRef;
        BGSKeyword* keyword = DAT_1458e3448;
        const BGSSoundDescriptorForm* sound = bench && keyword && bench->HasKeyword(keyword)
            ? DAT_1458d30f0 : DAT_1458d3128;
        ConsumeSelectedItems(autoBuild.mValue.BValue, sound);
        RewardExperienceForBuildingConstructibleObject(recipe, DAT_143732458, DAT_143732440, DAT_143732470);
        bQueueItemHighlight = true;
        methods->UpdateModChoiceList(this);
        UpdateRequiredPartsList();
        {
            BSFixedString name;
            TutorialEvent event;
            FUN_141b41d70(&event.eventName, *FUN_141b41d40(&name, "CookingSuccess"));
            event.associatedForm = 0;
            FUN_140b14510(&DAT_1458d0898->tutorialSource, event);
            FUN_141b41e60(&event.eventName);
            FUN_141b41e60(&name);
        }
        TESFurniture* furniture = spWorkbenchRef && spWorkbenchRef->GetObjectReference()->cFormType == 0x2a
            ? static_cast<TESFurniture*>(spWorkbenchRef->GetObjectReference()) : 0;
        if (furniture != 0) FUN_140e96250(furniture, recipe);
    }
}
}   // namespace f4m_140b10dc0
