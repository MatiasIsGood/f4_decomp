// src/f4staging/f4blk_140b00000_9_f4_mbsfixedstring-bstarrayheap-bstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <intrin.h>
#include <memory>
#include <new>

// @f4 0x140b09860
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140b09860 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class NiNode;
class NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    NiObject* Clone();
};

template <class TPtrObject>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TPtrObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    TPtrObject* operator->() const { return m_pObject; }
    operator TPtrObject*() const { return m_pObject; }

private:
    TPtrObject* m_pObject;
};

class NiUpdateData {
public:
    NiUpdateData(float aTime, unsigned int aFlags) : fTime(aTime), pCamera(0), uiFlags(aFlags), uiUpdateMask(0), uiRenderObjects(0) {}

    float fTime;
    void* pCamera;
    uint32_t uiFlags;
    uint32_t uiUpdateMask;
    uint32_t uiRenderObjects;
    uint32_t unknown001c;
    void* unknown0020;
};

class NiAVObject : public NiObject {
public:
    void Update(NiUpdateData& aData);
    char unknown0010[0x60 - 0x10];
    NiPoint3 kLocalTranslate;
    char unknown006c[0xa0 - 0x6c];
    NiPoint3 kWorldTranslate;
};

class NiNode : public NiAVObject {
};

namespace BSResource {
enum ErrorCode {
    EC_NONE
};
}

enum ENUM_LOD_MULT {
    LOD_MULT_NONE,
    LOD_MULT_OBJECTS,
    LOD_MULT_ITEMS,
    LOD_MULT_ACTORS,
    LOD_MULT_TREES,
    LOD_MULT_LANDSCAPE,
    LOD_MULT_DISTANTLOD,
    LOD_MULT_ACTOR_BODY_PART,
    LOD_MULT_RENDEREDMENU,
    LOD_MULT_INVISIBLE,
    LOD_MULT_SKY_CELL,
    LOD_MULT_TOTAL
};

namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        ArgsType() : eLODFadeMult(LOD_MULT_NONE), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false), bUseErrorMarker(true),
            bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true)
        {
        }
        ArgsType(ENUM_LOD_MULT aeLODFadeMult, bool abPrepareAfterLoad, bool abFaceGenModel, unsigned int auiTextureLoadLevel,
            bool abUseErrorMarker, bool abPerformProcess, bool abCreateFadeNode, bool abLoadTextures) : eLODFadeMult(aeLODFadeMult),
            uiLoadLevel(auiTextureLoadLevel), bPrepareAfterLoad(abPrepareAfterLoad), bFaceGenModel(abFaceGenModel),
            bUseErrorMarker(abUseErrorMarker), bPerformProcess(abPerformProcess), bCreateFadeNode(abCreateFadeNode),
            bLoadTextures(abLoadTextures)
        {
        }

        ENUM_LOD_MULT eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};

BSResource::ErrorCode Demand(const char* apPath, NiPointer<NiNode>& aspNode, const DBTraits::ArgsType& aArgs);
}

namespace Scaleform {
// src: PDB 1.10.155 (class and virtual slots 0 to 12)
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t auiSize, void* apArena) = 0;
    virtual void DestroyArena(uint64_t auiSize) = 0;
    virtual bool ArenaIsEmpty(uint64_t auiSize) = 0;
    virtual MemoryHeap* CreateHeap(const char* apName, const void* apDesc) = 0;
    virtual void SetLimitHandler(void* apHandler) = 0;
    virtual void SetLimit(uint64_t auiLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t auiSize, uint64_t auiAlignment, const void* apInfo) = 0;
    virtual void* Alloc(uint64_t auiSize, const void* apInfo) = 0;
    virtual void* Realloc(void* apMem, uint64_t auiSize) = 0;
    virtual void Free(void* apMem) = 0;
};

// src: PDB 1.10.155 (class, member pGlobalHeap and member Free)
class Memory {
public:
    static void Free(void* p) { pGlobalHeap->Free(p); }

    static MemoryHeap* pGlobalHeap;
};

template <class TPtrObject>
class Ptr {
public:
    TPtrObject& operator*() const { return *pObject; }

    TPtrObject* pObject;
};

namespace GFx {
namespace FunctionHandler {
class Params;
}
class Movie {
public:
    enum ScaleModeType {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder
    };
};
}
}

namespace UserEvents {
enum INPUT_CONTEXT_ID {
    ICI_MAIN_GAMEPLAY,
    ICI_CONSOLE,
    ICI_ITEM_MENU,
    ICI_MENU_MODE
};
}

enum HUDColorTypes {
    HUDCT_NONE,
    HUDCT_NORMAL,
    HUDCT_PLAYER_SET
};

enum BackgroundColorTypes {
    BCT_NONE,
    BCT_NORMAL
};

enum UI_DEPTH_PRIORITY {
    UIDP_INVENTORY = 7
};

enum UI_MESSAGE_TYPE {
    UIMT_UPDATE,
    UIMT_SHOW,
    UIMT_RESHOW,
    UIMT_HIDE,
    UIMT_FORCE_HIDE,
    UIMT_SCALEFORM_EVENT,
    UIMT_USER_EVENT,
    UIMT_INVENTORY_UPDATE,
    UIMT_USER_PROFILE_CHANGE,
    UIMT_MU_STATUS_CHANGE,
    UIMT_RESUME_CACHING,
    UIMT_UPDATE_CONTROLLER,
    UIMT_CHATTER_EVENT,
    UIMT_COUNT
};

class InputEvent;

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);
    virtual void MapCodeObjectFunctions();

    static void operator delete(void* apPtr) { Scaleform::Memory::Free(apPtr); }

    uint32_t uiRefCount;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);

    bool bInputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual void PostDisplay();

    char unknown0020[0x40 - 0x20];
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    uint32_t uiMenuFlags;
    uint32_t uiAdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCustomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    UserEvents::INPUT_CONTEXT_ID eInputContext;
};

class BSGFxObject {
public:
    template <class TUniqueObject, class TParentObject, class TPathObject>
    static void make_unique_ptr(std::unique_ptr<TUniqueObject>& aspObject, TParentObject& aParent, TPathObject& aPath);
};

class BSGFxShaderFXTarget : public BSGFxObject {
public:
    virtual ~BSGFxShaderFXTarget();

    void CreateAndSetFiltersToHUD(HUDColorTypes aeColor, float afBrightness);
    void EnableShadedBackground(BackgroundColorTypes aeColor, float afBrightness);
};

class TESBoundObject;

template <class TArrayElement, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        Clear(true);
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer()) {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        TArrayElement* pItem = &static_cast<TArrayElement*>(QBuffer())[aiStartIndex];
        for (uint32_t i = 0; i < aiCount; ++i) {
            pItem->~TArrayElement();
            ++pItem;
        }
    }

public:

    uint32_t Add(TArrayElement&& aItem)
    {
        uint32_t uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<TArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(TArrayElement));
        TArrayElement* pItem = &static_cast<TArrayElement*>(this->data)[uiIndex];
        new (pItem) TArrayElement(std::move(aItem));
        return uiIndex;
    }

    uint32_t Push(const TArrayElement& aItem)
    {
        uint32_t uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<TArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(TArrayElement));
        if (uiIndex != 0xffffffff) {
            TArrayElement* pItem = &static_cast<TArrayElement*>(this->data)[uiIndex];
            new (pItem) TArrayElement(aItem);
        }
        return uiIndex;
    }
};

class GameMenuBase : public IMenu {
protected:
    GameMenuBase();
    virtual ~GameMenuBase();

    void SetUpButtonBar(BSGFxShaderFXTarget& aParent, const char* apPath, HUDColorTypes aeColor);

public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjects;
    std::unique_ptr<BSGFxShaderFXTarget> spFilterHolder;
    char unknown0090[0xe0 - 0x90];
};

class BSScaleformManager {
public:
    bool LoadMovie(IMenu& aMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& aMovie, const char* apMovieName, const char* apMovieRoot,
        Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};

class ControlMap {
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& aMenu, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings {
const BSFixedString& QVignetteMenu();
}

class HUDModeType;

namespace HUDMode {
const HUDModeType& QContainerMode();
}

void FUN_140ae1ff0(const HUDModeType& aMode); // SendHUDMessage::PushHudMode

namespace SendHUDMessage {
void PopHudMode(const HUDModeType& arHUDMode);
}

namespace Interface3D {
enum BackgroundMode {
    BM_LIVE,
    BM_STATIC
};

enum OffscreenMenuSize {
    OMS_FULLSCREEN,
    OMS_HALF
};

enum ScreenMode {
    SM_NONE,
    SM_WORLD,
    SM_SCREEN
};

enum PostEffect {
    PE_NONE,
    PE_PIPBOY = 5
};

class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& aName);
    static Renderer* Create(const BSFixedString& aName, UI_DEPTH_PRIORITY aeDepth, float afFov, bool abAlwaysRender);

    void MainScreen_SetBackgroundMode(BackgroundMode aeMode);
    void MainScreen_SetScreenAttached3D(NiAVObject* apObject);
    void MainScreen_RegisterGeometryRequiringFullViewport(NiAVObject* apObject);
    void Offscreen_SetRenderTargetSize(OffscreenMenuSize aeSize);
    void Offscreen_SetDisplayMode(ScreenMode aeMode, const char* apScreenName, const char* apMaterialName);
    void MainScreen_EnableScreenAttached3DMasking(const char* apMaskName, const char* apMaterialName);
    void Offscreen_SetPostEffect(PostEffect aeEffect);
    void Enable(bool abEnable);
    void Release();
};
}

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <>
class BSUntypedPointerHandle<21, 5> {
public:
    BSUntypedPointerHandle() : uiHandle(hNull.uiHandle) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    static const BSUntypedPointerHandle<21, 5> hNull;
    uint32_t uiHandle;
};

class TESObjectREFR;

template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : THandleType(aRhs) {}
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct InvInterfaceStateChangeEvent;
class MenuOpenCloseEvent;

enum BSEventNotifyControl {
    BSEVENT_CONTINUE,
    BSEVENT_STOP
};

template <class TSourceEvent>
class BSTEventSource;

template <class TSinkEvent>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const TSinkEvent& aEvent, BSTEventSource<TSinkEvent>* apSource) = 0;
};

template <class TSourceEvent>
class BSTEventSource {
public:
    ~BSTEventSource();

    void RegisterSink(BSTEventSink<TSourceEvent>* apSink);
    void UnregisterSink(BSTEventSink<TSourceEvent>* apSink);
};

namespace InventoryInterface {
// src: PDB 1.10.155 (class, member uiID and the destructor)
class Handle {
public:
    ~Handle();

    unsigned int uiID;
};
}

// src: PDB 1.10.155 (the allocator core: its flag word, the buffer union and QBuffer)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char unknown0000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (base)
template <class TArrayElement, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<TArrayElement, BSTSmallArrayHeapAllocator<sizeof(TArrayElement) * ItemCount> > {
};

// src: PDB 1.10.155 (class and members)
class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
public:
    InventoryUserUIInterface();

    void SetInventoryRef(BSPointerHandle<TESObjectREFR> ahRef);
    void ClearEntries();

    char unknown0000[0x58];
    BSPointerHandle<TESObjectREFR> hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
};

class Inventory3DManager : public BSInputEventUser {
public:
    Inventory3DManager();
    virtual ~Inventory3DManager();

    void Begin3D();
    void End3D();
    void SetModelScreenPosition(const NiPoint3& aPosition, bool abScreenCoords);

    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    char unknown0011[0xc0 - 0x11];
    BSFixedString str3DRendererName;
    char unknown00c8[0xe8 - 0xc8];
    uint8_t DisableInputUserCount;
    char unknown00e9[0x140 - 0xe9];
};

class UI {
public:
    char unknown0000[0x18];
    BSTEventSource<MenuOpenCloseEvent> MenuOpenCloseEventSource;
};

namespace Rumble {
class AutoRumblePause {
public:
    AutoRumblePause();
    ~AutoRumblePause();

    char cPad;
};
}

enum ContainerMenuMode {
    CMM_LOOT,
    CMM_STEAL,
    CMM_PICKPOCKET
};

class DisableHeavyItemsFunc {
public:
    DisableHeavyItemsFunc() : uiCount(0), fMaxWeight(FLT_MAX), fPlayerWeight(0), fContainerMaxWeight(FLT_MAX) {}

    uint32_t uiCount;
    float fMaxWeight;
    float fPlayerWeight;
    float fContainerMaxWeight;
};

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern BSScaleformManager* DAT_1458de410;
extern ControlMap* DAT_1459da210;
extern BSFixedString DAT_145a670e0;
extern float DAT_145a670e8;
extern float DAT_145a670ec;
extern float DAT_145a670f0;
class PlayerCharacter : public TESObjectREFR {
};

extern NiPointer<PlayerCharacter> pPlayer;
extern const char* DAT_14375abb8;
extern const uint32_t DAT_14377d258;
extern const float DAT_14377d2c8;
extern const float DAT_14377d2e0;
extern const char* DAT_14377d2f8;
extern const char* DAT_14377d310;
extern const float DAT_14377d328;
extern const float DAT_14377d340;
extern const float DAT_14377d358;
extern const char DAT_142d1b4d0[54];
extern const char DAT_142d1b508[60];

class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent> {
public:
    ContainerMenuBase(const char* apMovieName);
    ~ContainerMenuBase();

    virtual BSEventNotifyControl ProcessEvent(const InvInterfaceStateChangeEvent& aEvent, BSTEventSource<InvInterfaceStateChangeEvent>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& aEvent, BSTEventSource<MenuOpenCloseEvent>* apSource);

    class ItemSorter {
    public:
        ItemSorter() : uiCount(0)
        {
            for (uint32_t i = 0; i < DAT_14377d258; ++i)
                uiSortOrder[i] = 0;
        }

        uint32_t uiSortOrder[14];
        uint32_t uiCount;
    };

    class FXQuantityMenu : public BSGFxShaderFXTarget {
    };

    ItemSorter ContainerItemSorter;
    ItemSorter PlayerItemSorter;
    std::unique_ptr<BSGFxShaderFXTarget> pPlayerBracketBackground_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pContainerBracketBackground_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pContainerList_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pPlayerInventory_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pContainerInventory_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pItemCard_mc;
    std::unique_ptr<FXQuantityMenu> pQuantityMenu_mc;
    InventoryUserUIInterface PlayerInv;
    InventoryUserUIInterface ContainerInv;
    Inventory3DManager _3DModelManager;
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialPlayerUpdateList;
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialContainerUpdateList;
    ContainerMenuMode eMode;
    Rumble::AutoRumblePause AutoRumblePause;
    DisableHeavyItemsFunc DisableHeavyFunc;
    BSPointerHandle<TESObjectREFR> hContainerRef;
    bool Suppressed;
    bool bMenuOpening;
};

// src: PC_PDB_2019 0x140b09860
ContainerMenuBase::ContainerMenuBase(const char* apMovieName) : eMode(CMM_LOOT), Suppressed(false), bMenuOpening(true)
{
    uiMenuFlags |= 0x801a509;
    DAT_1458de410->LoadMovie(*this, pUIMovie, apMovieName, "root1.FilterHolder_mc.Menu_mc", Scaleform::GFx::Movie::SM_NoBorder, 0.0f);
    DAT_1459da210->PushInputContext(UserEvents::ICI_MENU_MODE);
    ucDepthPriority = 6;

    BSGFxObject::make_unique_ptr(spFilterHolder, *pUIMovie, "root1.FilterHolder_mc");
    BSGFxShaderFXTarget& filterHolder = *spFilterHolder; // the filter holder object, a reference used by every target created below (the PDB lists no such local)
    ShaderFXObjects.Add(&filterHolder);
    SetUpButtonBar(filterHolder, "Menu_mc.ButtonHintBar_mc", HUDCT_PLAYER_SET);

    BSGFxObject::make_unique_ptr(pPlayerInventory_mc, filterHolder, "Menu_mc.PlayerInventory_mc");
    BSGFxObject::make_unique_ptr(pContainerInventory_mc, filterHolder, "Menu_mc.ContainerInventory_mc");
    BSGFxObject::make_unique_ptr(pItemCard_mc, filterHolder, "Menu_mc.ItemCard_mc");
    BSGFxObject::make_unique_ptr(pPlayerBracketBackground_mc, filterHolder, DAT_142d1b4d0);
    BSGFxObject::make_unique_ptr(pContainerBracketBackground_mc, filterHolder, DAT_142d1b508);
    BSGFxObject::make_unique_ptr(pContainerList_mc, filterHolder, "Menu_mc.ContainerList_mc");

    pContainerList_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);
    pPlayerBracketBackground_mc->EnableShadedBackground(BCT_NORMAL, 1.0f);
    pContainerBracketBackground_mc->EnableShadedBackground(BCT_NORMAL, 1.0f);
    pPlayerInventory_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);
    pContainerInventory_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);
    pItemCard_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);

    ShaderFXObjects.Add(pPlayerInventory_mc.get());
    ShaderFXObjects.Add(pContainerInventory_mc.get());
    ShaderFXObjects.Add(pItemCard_mc.get());
    ShaderFXObjects.Add(pPlayerBracketBackground_mc.get());
    ShaderFXObjects.Add(pContainerBracketBackground_mc.get());
    ShaderFXObjects.Add(pContainerList_mc.get());

    BSGFxObject::make_unique_ptr(pQuantityMenu_mc, filterHolder, "Menu_mc.QuantityMenu_mc");
    pQuantityMenu_mc->CreateAndSetFiltersToHUD(HUDCT_PLAYER_SET, 1.0f);
    ShaderFXObjects.Push(pQuantityMenu_mc.get());

    FUN_140ae1ff0(HUDMode::QContainerMode());

    if (!Interface3D::Renderer::GetByName(DAT_145a670e0)) {
        NiPointer<NiNode> spdbGlass;
        BSModelDB::DBTraits::ArgsType dbArgs(LOD_MULT_NONE, true, false, 0, true, true, true, true);
        BSModelDB::Demand(DAT_14377d2f8, spdbGlass, dbArgs);
        NiNode* spglass = spdbGlass->Clone()->IsNode(); // the cloned glass node, used by the renderer calls and the node update below (the PDB lists no such local)
        if (spglass)
            spglass->IncRefCount();

        Interface3D::Renderer* prenderer = Interface3D::Renderer::Create(DAT_145a670e0, UIDP_INVENTORY, 0.0f, false); // the created renderer, configured by the calls below (the PDB lists no such local)
        prenderer->MainScreen_SetBackgroundMode(Interface3D::BM_LIVE);
        prenderer->MainScreen_SetScreenAttached3D(spglass);
        prenderer->MainScreen_RegisterGeometryRequiringFullViewport(spglass);
        prenderer->Offscreen_SetRenderTargetSize(Interface3D::OMS_HALF);
        prenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN, 0, DAT_14375abb8);
        prenderer->MainScreen_EnableScreenAttached3DMasking(DAT_14377d310, 0);
        prenderer->Offscreen_SetPostEffect(Interface3D::PE_PIPBOY);
        prenderer->Enable(true);

        NiPoint3 kglassPos(DAT_14377d328, DAT_14377d340, DAT_14377d358); // Q14: the glass position, kept for the bytes (the PDB lists no such local); 2083 B with it, still 2083 B but 38 bytes differ with the point built inline (the three globals are read in another order)
        DAT_145a670e8 = spglass->kWorldTranslate.x;
        DAT_145a670ec = spglass->kWorldTranslate.y;
        DAT_145a670f0 = spglass->kWorldTranslate.z;
        spglass->kLocalTranslate = kglassPos;
        NiUpdateData updateData(0.0f, 0);
        spglass->Update(updateData);
        spglass->DecRefCount();
    }

    NiPoint3 itemLoc(DAT_14377d2c8, DAT_14377d2e0, 1.0f);
    Inventory3DManager& manager = _3DModelManager; // Q14: the model manager, kept for the bytes (the PDB lists no such local); 2083 B with it, 2053 B with the member spelled at every use
    manager.Begin3D();
    manager.SetModelScreenPosition(itemLoc, true);
    _3DModelManager.str3DRendererName = DAT_145a670e0;
    manager.bCenterOnBoundCenter = true;
    ++manager.DisableInputUserCount;

    UIMessageQueue* pmessageQueue = DAT_1458d0ac8; // Q14: the message queue, kept for the bytes (the PDB lists no such local); 2083 B with it, 2080 B with the global used directly
    pmessageQueue->AddMessage(InterfaceStrings::QVignetteMenu(), UIMT_SHOW);
    BSPointerHandle<TESObjectREFR> hplayerRef = pPlayer->GetHandle();
    PlayerInv.SetInventoryRef(hplayerRef);
    PlayerInv.RegisterSink(this);
    DAT_1458d0898->MenuOpenCloseEventSource.RegisterSink(this);
}

ContainerMenuBase::~ContainerMenuBase()
{
    DAT_1459da210->PopInputContext(UserEvents::ICI_MENU_MODE);
    PlayerInv.UnregisterSink(this);
    ContainerInv.UnregisterSink(this);
    DAT_1458d0898->MenuOpenCloseEventSource.UnregisterSink(this);
    PlayerInv.ClearEntries();
    ContainerInv.ClearEntries();
    SendHUDMessage::PopHudMode(HUDMode::QContainerMode());
    _3DModelManager.End3D();
    static BSFixedString kEmptyString("");
    _3DModelManager.str3DRendererName = kEmptyString;
    if (Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(DAT_145a670e0))
        pRenderer->Release();
    hContainerRef = BSPointerHandle<TESObjectREFR>();
    UIMessageQueue* pMessageQueue = DAT_1458d0ac8; // Q14: the message queue, kept for the bytes (the PDB lists no such local); the destructor is 772 B with it, 769 B with the global used directly
    pMessageQueue->AddMessage(InterfaceStrings::QVignetteMenu(), UIMT_HIDE);
}
}   // namespace f4m_140b09860
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
