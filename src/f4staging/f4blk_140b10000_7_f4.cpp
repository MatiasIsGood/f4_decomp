// src/f4staging/f4blk_140b10000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <memory>

// @f4 0x140b17220
namespace f4m_140b17220 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class ExamineConfirmMenu : public IMenu {
public:
    // ExamineConfirmMenu::ExamineConfirmMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ExamineConfirmMenu* FUN_140b14dc0(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pExamineConfirmMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ExamineConfirmMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ExamineConfirmMenu, &g_pExamineConfirmMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x100);  // sizeof(ExamineConfirmMenu)
    if (memory) {
        return static_cast<ExamineConfirmMenu*>(memory)->FUN_140b14dc0(message);
    }
    return 0;
}
}   // namespace f4m_140b17220

// @f4 0x140b176c0
namespace f4m_140b176c0 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    Value() : pObjectInterface(0), Type(0) {}

    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
} }

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    void* pMovieRoot;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class WorkbenchMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    enum HighlightMode { HIGHLIGHT_NONE = 0 };
    WorkbenchMenuBase(HighlightMode aeHighlightMode);
    char pad20[0x340 - 0x20];
};

extern char DAT_1438cc980[];             // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;       // uiinitFence

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_FUN_141b10fd0();
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
};

class TESBoundObject;
class NiAVObject;
class BGSKeyword;
class BGSComponent;

class ExtraDataList
{
public:
    ExtraDataList();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*);
    volatile long iRefCount;
    char pad04[0x24];
};

template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    T* pPtr;
};

class InventoryUserUIInterface
{
public:
    InventoryUserUIInterface();
    char pad[0x80];
};

// InventoryInterface::Handle (its constructor FUN_1401a34b0 is not in the symbol map)
class Handle_FUN_1401a34b0
{
public:
    Handle_FUN_1401a34b0(const Handle_FUN_1401a34b0& arHandle);
    unsigned int uiID;
};

extern const Handle_FUN_1401a34b0 DAT_142c5c8e0;     // invalid inventory handle
extern char DAT_1436cdad4[];                              // deadbeef sentinel

class BGSInventoryItem
{
public:
    BGSInventoryItem(TESBoundObject* apObject, ExtraDataList* apExtra, unsigned int auiCount);
    TESBoundObject* pObject;
    void* pStackData;
};

template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(DAT_1436cdad4), pEntries(0) {}
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;        // 0x0c
    uint32_t uiFree;        // 0x10
    uint32_t uiLastFree;    // 0x14
    void* pSentinel;        // 0x18
    uint64_t pad20;
    void* pEntries;         // 0x28
};

template <class A, class B> struct BSTTuple { A first; B second; };

class BSInputEnableLayer;

class UIMessage;

class ExamineMenu : public WorkbenchMenuBase
{
public:
    class ComponentBuilderFunctor
    {
    public:
        ComponentBuilderFunctor() : uiCount(0) {}
        BSTArray<BGSComponent*> Components;     // 0x00
        void* pOwner;                           // 0x18
        uint32_t uiCount;                       // 0x20
    };

    enum INSPECT_MODE_STATE { INSPECT_MODE_NONE = 0 };

    ExamineMenu(const UIMessage&);
    virtual ~ExamineMenu();

private:
    void SetUpExamineMenu();

    ComponentBuilderFunctor ComponentFunctor;                       // 0x340
    INSPECT_MODE_STATE eInspectModeState;                           // 0x368
    unsigned int InventorySource;                                   // 0x36c
    InventoryUserUIInterface InvInterface;                          // 0x370
    Handle_FUN_1401a34b0 hModItem;                                  // 0x3f0
    unsigned int ModStack;                                          // 0x3f4
    BSTHashMap<unsigned int, unsigned int> ScrappableItemsMap;      // 0x3f8
    BSTArray<BSTTuple<TESBoundObject*, unsigned int> > ScrappingArrayA;   // 0x428
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;      // 0x440
    BSTSmartPointer<ExtraDataList> spExtraDataList;                 // 0x458
    unsigned int uiSlotObjectIndex;                                 // 0x460
    Scaleform::GFx::Value ButtonAnimBase;                           // 0x468
    Scaleform::GFx::Value ItemList;                                 // 0x488
    Scaleform::GFx::Value ItemNameTextField;                        // 0x4a8
    Scaleform::GFx::Value ItemInfoList;                             // 0x4c8
    Scaleform::GFx::Value ModChoiceList;                            // 0x4e8
    Scaleform::GFx::Value ModSlotList;                              // 0x508
    Scaleform::GFx::Value CurrentModsList;                          // 0x528
    BGSInventoryItem ModdedInventoryItem;                           // 0x548
    bool bQueueItemHighlight;                                       // 0x558
    float ZoomDistance;                                             // 0x55c
    float LastFrameDelta;                                           // 0x560
    float MenuCursorLeftPct;
    float MenuCursorRightPct;
    float MenuCursorTopPct;
    float MenuCursorBottomPct;
    BSTArray<BGSComponent*> QueuedSoundArray;                       // 0x578
    void* hattachPointSource3D;                                     // 0x590
    const void* pNullMod;                                           // 0x598
    Scaleform::GFx::Value RequirementsList;                         // 0x5a0
    Scaleform::GFx::Value ItemSelectList;                           // 0x5c0
    const BGSKeyword* pKeyword;                                     // 0x5e0
    bool bQueueChangeCameraPosition;                                // 0x5e8
    bool bReturnToInspect;
    bool bHighlightStoredItem;
    bool bTextEntry;
    bool bVirtualKeyboardPendingEvt;
    bool InspectMode;
    bool InspectingSingleItem;
    bool InspectingFeaturedItem;
    bool ShowFeaturedItemMessage;                                   // 0x5f0
    char renameItemTo[260];                                         // 0x5f1
    char renameItemCancelState[260];                                // 0x6f5
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;               // 0x800
};

// src: PC_PDB_2019 0x140b176c0
ExamineMenu::ExamineMenu(const UIMessage&)
    : WorkbenchMenuBase(HIGHLIGHT_NONE),
      eInspectModeState(INSPECT_MODE_NONE),
      InventorySource(0),
      hModItem(DAT_142c5c8e0),
      ModStack(0),
      spExtraDataList(new ExtraDataList),
      uiSlotObjectIndex(0),
      ModdedInventoryItem(0, spExtraDataList.pPtr, 1),
      bQueueItemHighlight(false),
      ZoomDistance(0.0f),
      LastFrameDelta(0.0f),
      hattachPointSource3D(0),
      pNullMod(0),
      bQueueChangeCameraPosition(false),
      bReturnToInspect(false),
      bHighlightStoredItem(false),
      bTextEntry(false),
      bVirtualKeyboardPendingEvt(false),
      InspectMode(false),
      InspectingSingleItem(false),
      InspectingFeaturedItem(false),
      ShowFeaturedItemMessage(true)
{
    SetUpExamineMenu();
}
}   // namespace f4m_140b176c0

// @f4 0x140b178e0
namespace f4m_140b178e0 {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    Value() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void SetMenuCanBeVisible(bool canBeVisible);

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// The handle of a game object, without its type.  src: PC_PDB_2019 (class name)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;
// The empty handle.  src: reasoned
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// A counted pointer of the engine's scene objects.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object) {}
    T* object;
};
class NiNode;

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    // src: PC_PDB_2019 (bound name)
    const BSTSmartPointer& operator=(T* object);
    T* ptr;
};

// The extra data of a form or reference.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    ExtraDataList();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    long refCount;           // +00  src: reasoned (the count the smart pointer raises)
    uint8_t pad04[0x24];
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    Allocator allocator;
    BSTArrayBase base;
};

// The 3D models of a menu's items.  src: PC_PDB_2019 (class name); alignment src: reasoned (its offset +110)
class __declspec(align(16)) Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    Inventory3DManager();
    uint8_t pad000[0x140];
};
class TESContainer;
// A list of the items in a container.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInventoryList(const TESContainer* container, BSPointerHandle<TESObjectREFR> owner);
    uint8_t pad00[0x80];
};
class TESForm;

// The controller rumble.  src: PC_PDB_2019 (namespace name)
namespace Rumble {
    // Pauses the rumble while it lives.  src: PC_PDB_2019 (class name)
    class AutoRumblePause {
    public:
        // src: PC_PDB_2019 (bound name)
        AutoRumblePause();
        uint8_t pad00;
    };
}

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_Gameplay = 1,
        kContext_Console = 2,
        kContext_Menu = 3,
    };
}
// The map of the game's controls.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}
// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QInspectMode();
}
// The messages to the HUD.  src: PC_PDB_2019 (namespace name)
namespace SendHUDMessage {
    // src: PC_PDB_2019 (bound name)
    void ClearMessages();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void FUN_140ae1ff0(const HUDModeType& mode);

// The VATS screen effect.  src: PC_PDB_2019 (class name)
class VatsEffectControl {
public:
    // src: PC_PDB_2019 (bound name)
    static void Disable(bool immediate);
};
// Whether the VATS screen effect is on.  src: reasoned
extern bool DAT_1458df4c0;
// Flags the crafting menus clear when one opens.  src: reasoned
extern bool DAT_145a690d0;
extern bool DAT_143791d70;

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public GameMenuBase {
public:
    // What the menu highlights.  src: PC_PDB_2019 (enum name)
    enum HighlightMode {
    };
    // One mod choice.  src: PC_PDB_2019 (class name)
    class ModChoiceData;

    // src: PC_PDB_2019 (bound name)
    WorkbenchMenuBase(HighlightMode aeHighlightMode);
    virtual ~WorkbenchMenuBase();

    NiPointer<TESObjectREFR> spSharedContainerRef;                                // +E0
    NiPointer<TESObjectREFR> spWorkbenchContainerRef;                             // +E8
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> SharedContainersA;  // +F0
    Inventory3DManager _3DModelManager;                                           // +110
    BGSInventoryList OptimizedAutoBuildInv;                                       // +250
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;                // +2D0
    unsigned int uiModChoiceIndex;                                                // +2E8
    unsigned int uiLastModChoiceIndex;                                            // +2EC
    bool bRepairing;                                                              // +2F0
    bool bQueueHide;                                                              // +2F1
    bool bHiding;                                                                 // +2F2
    bool VATSWasEnabled;                                                          // +2F3
    NiPointer<TESObjectREFR> spWorkbenchRef;                                      // +2F8
    BSTSmartPointer<ExtraDataList> spRecipeExtraDataList;                         // +300
    NiPointer<NiNode> spdbItem3DGeometry;                                         // +308
    BSTArray<TESForm*, BSTArrayHeapAllocator> QueuedCraftingComponentsA;          // +310
    uint64_t uiSoundTimer;                                                        // +328
    HighlightMode eHighlightMode;                                                 // +330
    Rumble::AutoRumblePause AutoRumblePause;                                      // +334
    bool bInitialized;                                                            // +335
    bool bSoundsQueued;                                                           // +336
};


class TESBoundObject;
class NiAVObject;
class BGSKeyword;
class BGSComponent;

// One item of an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInventoryItem(TESBoundObject* object, ExtraDataList* extraData, unsigned int count);
    uint8_t pad00[0x10];
};

// The menus' view of an inventory.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterface {
public:
    // src: PC_PDB_2019 (bound name)
    InventoryUserUIInterface();
    uint8_t pad00[0x80];
};

// The menus' inventory handles.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    class Handle;
}
// InventoryInterface::Handle::Handle  // src: PC_PDB_2019 0x1401a34b0
void FUN_1401a34b0(InventoryInterface::Handle* handle, const unsigned int& id);
namespace InventoryInterface {
    // A handle to one item of an inventory.  src: PC_PDB_2019 (class name); layout src: reasoned
    class Handle {
    public:
        explicit Handle(const unsigned int& id) { FUN_1401a34b0(this, id); }
        unsigned int id;
    };
}
// The empty item handle.  src: reasoned
extern const unsigned int DAT_142c5c8e0;

// The empty entry that ends every hash map's chains.  src: PC_PDB_2019 (deadbeef); use src: modding community
// (CommonLibF4: the sentinel)
extern void* DAT_1436cdad4;
// A hash map of numbers.  src: PC_PDB_2019 (class name BSTHashMap); layout src: modding community (CommonLibF4)
struct ScrappableItemsHashMap {
    struct Entry;
    ScrappableItemsHashMap() : capacity(0), free(0), good(0), sentinel(&DAT_1436cdad4), entries(0) {}

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};

// A counted pointer that counts the object at +0.  src: PC_PDB_2019 (class name BSTSmartPointer)
class ExtraDataListPointer {
public:
    explicit ExtraDataListPointer(ExtraDataList* object) : ptr(object)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ExtraDataList* ptr;
};

// A loaded model.  src: PC_PDB_2019 (class name BSResource::RHandleType); layout src: reasoned
class ModelHandle {
public:
    ModelHandle() : entry(0) {}
    void* entry;
};
// A mod.  src: PC_PDB_2019 (namespace names)
namespace BGSMod {
    namespace Attachment {
        class Mod;
    }
}
class BSInputEnableLayer;

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    ExamineMenu(WorkbenchMenuBase::HighlightMode aeHighlightMode);
    virtual ~ExamineMenu();

private:
    // src: PC_PDB_2019 (bound name)
    void SetUpExamineMenu();

public:
    // Gathers the components of the items.  src: PC_PDB_2019 (class name); layout src: reasoned
    class ComponentBuilderFunctor {
    public:
        ComponentBuilderFunctor() : count(0) {}
        BSTArray<BGSComponent*, BSTArrayHeapAllocator> components;   // +00
        uint64_t pad18;
        unsigned int count;                                           // +20
    };
    // Where the inspect mode is.  src: PC_PDB_2019 (enum name)
    enum INSPECT_MODE_STATE {
        kInspect_Off = 0,
    };

    ComponentBuilderFunctor ComponentFunctor;                       // +340
    INSPECT_MODE_STATE eInspectModeState;                           // +368
    unsigned int InventorySource;                                   // +36C
    InventoryUserUIInterface InvInterface;                          // +370
    InventoryInterface::Handle hModItem;                            // +3F0
    unsigned int ModStack;                                          // +3F4
    ScrappableItemsHashMap ScrappableItemsMap;                      // +3F8
    BSTArray<void*, BSTArrayHeapAllocator> ScrappingArrayA;         // +428
    BSTArray<void*, BSTArrayHeapAllocator> SlotObjects;             // +440
    ExtraDataListPointer spExtraDataList;                           // +458
    unsigned int uiSlotObjectIndex;                                 // +460
    Scaleform::GFx::Value ButtonAnimBase;                           // +468
    Scaleform::GFx::Value ItemList;                                 // +488
    Scaleform::GFx::Value ItemNameTextField;                        // +4A8
    Scaleform::GFx::Value ItemInfoList;                             // +4C8
    Scaleform::GFx::Value ModChoiceList;                            // +4E8
    Scaleform::GFx::Value ModSlotList;                              // +508
    Scaleform::GFx::Value CurrentModsList;                          // +528
    BGSInventoryItem ModdedInventoryItem;                           // +548
    bool bQueueItemHighlight;                                       // +558
    float ZoomDistance;                                             // +55C
    float LastFrameDelta;                                           // +560
    float MenuCursorLeftPct;                                        // +564
    float MenuCursorRightPct;                                       // +568
    float MenuCursorTopPct;                                         // +56C
    float MenuCursorBottomPct;                                      // +570
    BSTArray<BGSComponent*, BSTArrayHeapAllocator> QueuedSoundArray;  // +578
    ModelHandle hattachPointSource3D;                               // +590
    const BGSMod::Attachment::Mod* pNullMod;                        // +598
    Scaleform::GFx::Value RequirementsList;                         // +5A0
    Scaleform::GFx::Value ItemSelectList;                           // +5C0
    const BGSKeyword* pKeyword;                                     // +5E0
    bool bQueueChangeCameraPosition;                                // +5E8
    bool bReturnToInspect;                                          // +5E9
    bool bHighlightStoredItem;                                      // +5EA
    bool bTextEntry;                                                // +5EB
    bool bVirtualKeyboardPendingEvt;                                // +5EC
    bool InspectMode;                                               // +5ED
    bool InspectingSingleItem;                                      // +5EE
    bool InspectingFeaturedItem;                                    // +5EF
    bool ShowFeaturedItemMessage;                                   // +5F0
    char renameItemTo[260];                                         // +5F1
    char renameItemCancelState[260];                                // +6F5
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;               // +800
};

// Builds the examine menu on the crafting menu base: its lists, item, values and flags, then sets it up.
// src: PC_PDB_2019 0x140b178e0
ExamineMenu::ExamineMenu(WorkbenchMenuBase::HighlightMode aeHighlightMode)
    : WorkbenchMenuBase(aeHighlightMode), eInspectModeState(kInspect_Off), InventorySource(0), hModItem(DAT_142c5c8e0),
      ModStack(0), spExtraDataList(new ExtraDataList()), uiSlotObjectIndex(0),
      ModdedInventoryItem(0, spExtraDataList.ptr, 1), bQueueItemHighlight(false), ZoomDistance(0.0f),
      LastFrameDelta(0.0f), pNullMod(0), bQueueChangeCameraPosition(false), bReturnToInspect(false),
      bHighlightStoredItem(false), bTextEntry(false), bVirtualKeyboardPendingEvt(false), InspectMode(false),
      InspectingSingleItem(false), InspectingFeaturedItem(false), ShowFeaturedItemMessage(true)
{
    SetUpExamineMenu();
}
}   // namespace f4m_140b178e0

// @f4 0x140b17b00
namespace f4m_140b17b00 {
class BSFixedString;
class UI {
public:
  bool GetMenuOpen(const BSFixedString &);
};
class BSFixedString;
class MenuCursor;
class BGSInventoryInterface;
class ControlMap;
class PipboyManager;
class PlayerCharacter;
class BSInputDeviceManager;
class BSKeyboardDevice;
struct BSKeyboardDeviceVirtuals {
  void *slots0[8];
  void (*Unk08)(BSKeyboardDevice *, bool);
};
class BSKeyboardDevice {
public:
  BSKeyboardDeviceVirtuals *pVirtuals;
  void Unk08(bool abValue) { pVirtuals->Unk08(this, abValue); }
};
class BSInputEnableLayer;
extern UI *DAT_1458d0898;
extern MenuCursor *DAT_145a67210;
extern BGSInventoryInterface *DAT_1458d4980;
struct InputState {
  char controls[0x251];
  bool active;
};
extern InputState *DAT_1459da218;
extern BSInputDeviceManager *DAT_145a5f668;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern bool DAT_145aa425c;
extern PipboyManager *DAT_1459d9dd0;
extern PlayerCharacter *DAT_145aa4388;
extern ControlMap *DAT_1459da210;
extern BSFixedString const &FUN_14204bd30();
class InventoryUserUIInterface;
extern void FUN_140aed510(InventoryUserUIInterface *);
extern void FUN_142113d40(MenuCursor *, float, float, float, float);
extern void FUN_1401a3a70(BGSInventoryInterface *, const unsigned &, unsigned);
extern BSKeyboardDevice *FUN_141b2bfd0(BSInputDeviceManager *);
extern unsigned FUN_141b22460(BSInputEnableLayer *);
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(void *, void *, bool);
extern void FUN_140c1f950(PipboyManager *);
extern void FUN_140eb98b0(PlayerCharacter *);
extern void FUN_140b14ee0(void *);
extern void FUN_141b28970(ControlMap *, bool);
extern bool FUN_141b6e100(void *);
extern void FUN_14000e6f0(void *, void *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);
extern void FUN_140080790(void *);
extern void FUN_140034fd0(void *);
extern void FUN_1401a3530(void *);
extern void FUN_140aa1470(void *, bool);
extern void FUN_140a9cd20(void *);

inline void FreeMemory(void *memory) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(DAT_1438cc980, memory, false);
}
struct InputLayerPointer {
  BSInputEnableLayer *ptr;
  void clear() {
    BSInputEnableLayer *old = ptr;
    if (old) {
      ptr = 0;
      if (!FUN_141b22460(old))
        FreeMemory(old);
    }
  }
  ~InputLayerPointer() {
    BSInputEnableLayer *old = ptr;
    if (old && !FUN_141b22460(old))
      FreeMemory(old);
  }
};
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *object;
  unsigned __int64 DataAux;
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, object);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform
template <class T> struct MenuArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~MenuArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
struct InventoryEntries {
  BSTArrayHeapAllocator storage;
  BSTArrayBase elements;
  ~InventoryEntries() {
    FUN_140aa1470(this, true);
    FUN_141b10fc0(&elements);
    FUN_141b11250(&storage);
  }
};
struct ChangeEvents {
  char state[0x60];
  ~ChangeEvents() { FUN_140a9cd20(this); }
};
class InventoryUserUIInterface {
  ChangeEvents events;
  InventoryEntries entries;
  unsigned char state[8];
};
struct ModItemHandle {
  unsigned id;
  ~ModItemHandle() { FUN_1401a3530(this); }
};
struct ScrapMap {
  char policy[8], table[40];
  ~ScrapMap() { FUN_140034fd0(table); }
};
class BGSInventoryItem {
  char state[16];

public:
  ~BGSInventoryItem();
};
struct ExtraDataList {
  long refCount;
};
struct ExtraListPtr {
  ExtraDataList *ptr;
  ~ExtraListPtr() {
    ExtraDataList *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount)) {
      FUN_140080790(old);
      FreeMemory(old);
    }
  }
};
struct ModelEntry;
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void FUN_14000e6f0(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    FUN_14000e6f0(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool FUN_141b6e100(void *);

struct ModelHandle {
  ModelEntry *entry;
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (FUN_141b6e100(current))
        db->queue.Push(current, 511);
    }
  }
};
class SWFToCodeFunctionHandler {
public:
  virtual ~SWFToCodeFunctionHandler();
  void *movie;
};
class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
};
class WorkbenchMenuBase : public SWFToCodeFunctionHandler,
                          public BSInputEventUser {
public:
  char menuState[0x120 - 0x18];
  unsigned char menuFlags;
  char workbenchState[0x340 - 0x121];
  virtual ~WorkbenchMenuBase();
};
class ExamineMenu : public WorkbenchMenuBase {
public:
  MenuArray<void *> componentItems;
  char componentState[0x370 - 0x358];
  InventoryUserUIInterface InvInterface;
  ModItemHandle hModItem;
  unsigned ModStack;
  ScrapMap ScrappableItemsMap;
  MenuArray<void *> ScrappingArrayA, SlotObjects;
  ExtraListPtr spExtraDataList;
  unsigned uiSlotObjectIndex;
  Scaleform::GFx::Value ButtonAnimBase, ItemList, ItemNameTextField,
      ItemInfoList, ModChoiceList, ModSlotList, CurrentModsList;
  BGSInventoryItem ModdedInventoryItem;
  bool bQueueItemHighlight;
  float ZoomDistance, LastFrameDelta, MenuCursorLeftPct, MenuCursorRightPct,
      MenuCursorTopPct, MenuCursorBottomPct;
  MenuArray<void *> QueuedSoundArray;
  ModelHandle hattachPointSource3D;
  void *pNullMod;
  Scaleform::GFx::Value RequirementsList, ItemSelectList;
  void *pKeyword;
  bool bQueueChangeCameraPosition, bReturnToInspect, bHighlightStoredItem,
      bTextEntry, bVirtualKeyboardPendingEvt, InspectMode, InspectingSingleItem,
      InspectingFeaturedItem, ShowFeaturedItemMessage;
  char renameItemTo[260], renameItemCancelState[260];
  InputLayerPointer spInputLayer;
  virtual ~ExamineMenu();
};
// src: PC_PDB_2019 0x140b17b00
ExamineMenu::~ExamineMenu() {
  UI *ui = DAT_1458d0898;
  if (ui->GetMenuOpen(FUN_14204bd30()))
    FUN_140aed510(&InvInterface);
  menuFlags &= ~0x20;
  FUN_142113d40(DAT_145a67210, MenuCursorLeftPct, MenuCursorRightPct,
                MenuCursorTopPct, MenuCursorBottomPct);
  if (InspectingFeaturedItem)
    FUN_1401a3a70(DAT_1458d4980, hModItem.id, ModStack);
  DAT_1459da218->active = false;
  FUN_141b2bfd0(DAT_145a5f668)->Unk08(true);
  spInputLayer.clear();
  ZoomDistance = 0.0f;
  if (DAT_145aa425c && DAT_1459d9dd0)
    FUN_140c1f950(DAT_1459d9dd0);
  FUN_140eb98b0(DAT_145aa4388);
  FUN_140b14ee0(0);
  if (bTextEntry)
    FUN_141b28970(DAT_1459da210, false);
}
}   // namespace f4m_140b17b00

// @f4 0x140b17fe0
namespace f4m_140b17fe0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The message queue singleton.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QExamineConfirmMenu();
}

// The menu system.  src: PC_PDB_2019 (class name)
class UI {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetMenuOpen(const BSFixedString& menu);
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* DAT_1458d0898;
// The menu system.  src: reasoned
inline UI* GetUI() { return DAT_1458d0898; }

// How an actor sits or sleeps.  src: PC_PDB_2019 (enum name)
enum SIT_SLEEP_STATE {
    kSitSleep_IsSitting = 3,   // src: reasoned
};

// An actor's movement and stance state.  src: PC_PDB_2019 (class name and the virtual order up to slot 36)
class ActorState {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    // src: PC_PDB_2019 (vtable entry name)
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

// The parts of an actor before its state.  src: reasoned (the actor state at +128)
class ActorHead {
public:
    virtual ~ActorHead();
    uint8_t pad08[0x120];
};

// An actor.  src: PC_PDB_2019 (class name)
class Actor : public ActorHead, public ActorState {
};
// The player.  src: reasoned
extern Actor* DAT_145aa4388;

// The confirmation box of the examine menu.  src: PC_PDB_2019 (class name)
class ExamineConfirmMenu {
public:
    // What runs when the box is confirmed.  src: PC_PDB_2019 (class name); virtual order src: reasoned
    class ICallback {
    public:
        virtual ~ICallback();
        virtual void Run();
    };
    // src: PC_PDB_2019 (bound names)
    static bool QLastResult();
    static void SetConfirmCallback(ICallback* callback);
};
// The waiting callback and whether the box was just opened.  src: reasoned
extern ExamineConfirmMenu::ICallback* DAT_145a67180;
extern bool DAT_145a67188;
// The menus' cursor state.  src: reasoned
extern int DAT_146732944;

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the filter holder at +88)
class GameMenuBase : public IMenu {
public:
    uint8_t pad40[0x48];
    BSGFxShaderFXTarget* filterHolder;   // +88
    uint8_t pad90[0x50];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned
class WorkbenchMenuBase : public GameMenuBase {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    // src: PC_PDB_2019 (vtable entry name)
    virtual bool GetCurrent3DLoaded();
    virtual void VirtualSlot53();
    // src: PC_PDB_2019 (vtable entry name)
    virtual const char* GetMenuName();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void UpdateModSlotList();
    virtual void VirtualSlot63();
    // src: PC_PDB_2019 (bound name)
    void ShutdownMenu();

    uint8_t padE0[0x211];
    bool unknown2F1;                             // +2F1
    bool unknown2F2;                             // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // The examine menu's movie root.  src: PC_PDB_2019 (class name)
    class FXExamineMenu : public BSGFxShaderFXTarget {
    public:
        // src: PC_PDB_2019 (bound name)
        void OnAdvanceMovie();
    };

    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    uint8_t pad340[0x218];
    bool bQueueItemHighlight;                    // +558
    uint8_t pad559[7];
    float LastFrameDelta;                        // +560
    uint8_t pad564[0x88];
    bool bVirtualKeyboardPendingEvt;             // +5EC
};

// Advances the examine menu: ends text editing when the keyboard is pending, advances the movie, runs the queued
// actions once the item's 3D is loaded, closes the menu when the player sits down, and runs the confirmation box's
// callback once the box has closed.
// src: PC_PDB_2019 0x140b17fe0
void ExamineMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    if (bVirtualKeyboardPendingEvt) {
        menuObj.Invoke("AbortTextEditing");
        bVirtualKeyboardPendingEvt = false;
    }
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    if (filterHolder) {
        static_cast<FXExamineMenu*>(filterHolder)->OnAdvanceMovie();
    }
    if (bQueueItemHighlight && GetCurrent3DLoaded()) {
        UpdateModSlotList();
        menuObj.Invoke("ExecuteQueuedActions");
    }
    if (unknown2F1 && DAT_145aa4388->DoGetSitSleepState() == kSitSleep_IsSitting) {
        ShutdownMenu();
        unknown2F1 = false;
        unknown2F2 = true;
        BSFixedString menuName(GetMenuName());
        DAT_1458d0ac8->AddMessage(menuName, kMessage_Hide);
    }
    bool justOpened = DAT_145a67188;
    DAT_145a67188 = false;
    if (!justOpened && DAT_145a67180 && !GetUI()->GetMenuOpen(InterfaceStrings::QExamineConfirmMenu())) {
        if (ExamineConfirmMenu::QLastResult()) {
            DAT_145a67180->Run();
        }
        ExamineConfirmMenu::SetConfirmCallback(0);
    }
    DAT_146732944 = 4;
    LastFrameDelta = afTimeDelta;
}
}   // namespace f4m_140b17fe0
