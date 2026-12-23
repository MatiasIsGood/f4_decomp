// src/f4staging/f4blk_140b10000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <memory>
#include <new>

// @f4 0x140b13630
namespace f4m_140b13630 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b13630Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESForm;
class TESBoundObject;
class TESObjectREFR;
class BGSConstructibleObject;
class BGSPerk;
class BSGFxShaderFXTarget;
class ButtonHintBar;
class ExtraDataList;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and a Flash movie.  src: PC_PDB_2019 Scaleform::GFx::Value (layout)
class Value {
public:
    class ObjectInterface;

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
}
}

// A keyword form.  src: PC_PDB_2019 BGSKeyword
class BGSKeyword {
public:
    enum KeywordType {
        KT_NONE = 0
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausIndex);
};

// A BSTArray on the heap allocator whose items this function never reaches.
struct Unknown140b13630HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock (layout)
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// The input handler part of a menu.  src: PC_PDB_2019 BSInputEventUser (layout)
class BSInputEventUser {
public:
    const void* const* vtable;
    bool InputEventHandlingEnabled;
};

// The Flash callback part of a menu.  src: PC_PDB_2019 SWFToCodeFunctionHandler
class SWFToCodeFunctionHandler {
public:
    const void* const* vtable;
    void* pRefCountImpl;
};

// The base of every menu.  src: PC_PDB_2019 IMenu (layout)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    const char* CustomRendererName;
    const char* MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown140b13630HUDMode {
    const char* Value;
    bool bHasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    Unknown140b13630HeapArray ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    Unknown140b13630HeapArray CachedColorFXInfosA;
    Unknown140b13630HeapArray CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown140b13630HUDMode MenuHUDMode;
};

// A 2-float point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

// A 3x3 rotation.  src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    NiPoint3 entry[3];
};

// A rotation quaternion.  src: PC_PDB_2019 NiQuaternion
struct NiQuaternion {
    float w;
    float x;
    float y;
    float z;
};

// One item of an inventory.  src: PC_PDB_2019 BGSInventoryItem (layout)
struct BGSInventoryItem {
    TESBoundObject* pObject;
    void* spStackData;
};

// A set of strings in a scatter table.  src: PC_PDB_2019 BSTSet<BSFixedString> (layout)
struct Unknown140b13630StringSet {
    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocSize;
    void* pEntries;
};

// Shows the 3D model of the selected item of a menu.  src: PC_PDB_2019 Inventory3DManager (layout)
class Inventory3DManager : public BSInputEventUser {
public:
    uint8_t bUseBoundForScale : 1;
    uint8_t bStartedZoomThisFrame : 1;
    uint8_t bUseStoredModelPosition : 1;
    uint8_t bRotating : 1;
    uint8_t bModelPositionInScreenCoords : 1;
    uint8_t bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) Unknown140b13630HeapArray LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    __declspec(align(16)) NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    void* spLoadTask;
    TESObjectREFR* pTempRef;
    ExtraDataList* spOriginalExtra;
    const char* str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    uint32_t uiItemExtraIndex;
    TESForm* pItemBase;
    uint8_t DisableInputUserCount;
    Unknown140b13630StringSet DisableRendererUsers;
    float fStoredXRotation;
    float fZoomDirection;
    float fZoomProgress;
    float MinZoomModifier;
    float MaxZoomModifier;
    uint32_t uiHightlightedPart;
    bool bQueueShowItem;
    bool bMouseRotation;
    bool bPrevUsesCursorFlag;
    bool bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;
};

// The event source of an inventory list.  src: PC_PDB_2019 BSTEventSource<BGSInventoryListEvent::Event> (layout)
struct Unknown140b13630EventSource {
    BSSpinLock mLock;
    Unknown140b13630HeapArray pSinksA;
    Unknown140b13630HeapArray pPendingRegistersA;
    Unknown140b13630HeapArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// A list of inventory items.  src: PC_PDB_2019 BGSInventoryList (layout)
class BGSInventoryList : public Unknown140b13630EventSource {
public:
    Unknown140b13630HeapArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// The base of the workbench menus.  src: PC_PDB_2019 WorkbenchMenuBase (layout)
class WorkbenchMenuBase : public GameMenuBase {
public:
    // One mod or object the menu offers.  src: PC_PDB_2019 WorkbenchMenuBase::ModChoiceData
    struct ModChoiceData {
        ModChoiceData(BGSConstructibleObject* apRecipe, TESBoundObject* apObj, uint8_t aucIndex);
        ModChoiceData(const ModChoiceData& aCopy);
        ~ModChoiceData();

        union {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;
        void* pRequiredItems;
        Unknown140b13630HeapArray RequiredPerksA;
        uint8_t cRank;
        uint8_t Index;
    };

    // A BSTArray<ModChoiceData> on the heap allocator.
    struct ModChoiceDataArray {
        void Add(const ModChoiceData& item)
        {
            Unknown140b13630Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(ModChoiceData));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                ModChoiceData* slot = static_cast<ModChoiceData*>(allocator.data) + index;
                if (slot) {
                    new (slot) ModChoiceData(item);
                }
            }
        }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    TESObjectREFR* spSharedContainerRef;
    TESObjectREFR* spWorkbenchContainerRef;
    Unknown140b13630HeapArray SharedContainersA;
    Inventory3DManager _3DModelManager;
    BGSInventoryList OptimizedAutoBuildInv;
    ModChoiceDataArray ModChoiceArray;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(Inventory3DManager) == 320, "Inventory3DManager");
static_assert(sizeof(BGSInventoryList) == 128, "BGSInventoryList");
static_assert(sizeof(WorkbenchMenuBase::ModChoiceData) == 56, "ModChoiceData");
static_assert(offsetof(WorkbenchMenuBase, ModChoiceArray) == 720, "ModChoiceArray");

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// The cooking menu's lambda: adds a mod choice for the recipe when the keyword is the one it looks for.
struct Unknown140b13630Lambda {
    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword) const
    {
        if (apKeyword == *ppKeyword) {
            WorkbenchMenuBase::ModChoiceData data(*ppRecipe, *ppObject, 0);
            pMenu->ModChoiceArray.Add(data);
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    BGSKeyword** ppKeyword;
    BGSConstructibleObject** ppRecipe;
    TESBoundObject** ppObject;
    WorkbenchMenuBase* pMenu;
};

// One keyword of a typed keyword array.  src: PC_PDB_2019 BGSTypedKeywordValue<9>
struct Unknown140b13630Value {
    uint16_t KeywordIndex;
};

// A BGSTypedKeywordValueArray<9>.  src: PC_PDB_2019 (layout)
class Unknown140b13630 {
public:
    // ForEachKeyword with the cooking menu's lambda.  src: PC_PDB_2019 0x140b13630
    void FUN_140b13630(const Unknown140b13630Lambda& aFunc) const;

    Unknown140b13630Value* pArray;
    uint32_t uiSize;
};

void Unknown140b13630::FUN_140b13630(const Unknown140b13630Lambda& aFunc) const
{
    for (uint32_t i = 0; i < uiSize; ++i) {
        if (aFunc(BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(9), pArray[i].KeywordIndex)) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140b13630
