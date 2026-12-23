// src/f4staging/f4blk_140be0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>

// @f4 0x140bea0e0
namespace f4m_140bea0e0 {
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
    uint8_t pad00[0x28];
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
// Whether the crafting menus sort in reverse.  src: PC_PDB_2019 (bool bReverseSort)
extern bool DAT_145a690d0;
// A flag the crafting menus clear when one opens.  src: reasoned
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

// Builds the base of a crafting menu: a new extra data list for the recipes, the menu hidden at first, the input
// contexts, the opening sound, the inspect HUD mode with no messages, and the VATS effect switched off when it was on.
// src: PC_PDB_2019 0x140bea0e0
WorkbenchMenuBase::WorkbenchMenuBase(HighlightMode aeHighlightMode)
    : OptimizedAutoBuildInv(0, DAT_1438cce04), uiModChoiceIndex(0), uiLastModChoiceIndex(0), bRepairing(false),
      bQueueHide(false), bHiding(false), VATSWasEnabled(false), uiSoundTimer(0), eHighlightMode(aeHighlightMode),
      bInitialized(false), bSoundsQueued(false)
{
    spRecipeExtraDataList = new ExtraDataList();
    SetMenuCanBeVisible(false);
    DAT_145a690d0 = false;
    uiMenuFlags |= 0x8040000;
    DAT_1459da210->PushInputContext(UserEvents::kContext_Gameplay);
    DAT_1459da210->PushInputContext(UserEvents::kContext_Console);
    DAT_1459da210->PushInputContext(UserEvents::kContext_Menu);
    UIUtils::PlayMenuSound("UIModsMenuEnter");
    FUN_140ae1ff0(HUDMode::QInspectMode());
    SendHUDMessage::ClearMessages();
    if (DAT_1458df4c0) {
        VatsEffectControl::Disable(false);
        VATSWasEnabled = true;
    }
    DAT_143791d70 = false;
}
}   // namespace f4m_140bea0e0

// @f4 0x140bea5a0
#pragma push_macro("SF_INLINE")
namespace f4m_140bea5a0 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    void* pData;
};

// Sent to the tutorial system.  src: PC_PDB_2019 (class name); layout src: reasoned (a name and a null pointer)
class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& name, const void* data) : eventName(name), pData(data) {}
    BSFixedString eventName;
    const void* pData;
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void Notify(const Event& event);
};

// The menu system.  src: PC_PDB_2019 (class name); layout src: reasoned (the tutorial event source at +120)
class UI {
public:
    uint8_t pad000[0x120];
    BSTEventSource<TutorialEvent> tutorialEventSource;   // +120
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* DAT_1458d0898;

// The tutorial events the crafting menus send, by index.  src: reasoned
extern const char* DAT_143783370[4];

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name); virtual order src: PC_PDB_2019 (the vtable's names) and modding community
// (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float timeDelta, uint64_t time);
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
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); virtual names src: PC_PDB_2019 (the vtables) where
// known, reasoned (what the movie's call does) for the others
class WorkbenchMenuBase : public IMenu {
public:
    // One modification the menu offers.  src: PC_PDB_2019 (struct name)
    struct ModChoiceData;

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void OnCancelConfirm();
    virtual void BuildConfirmed(bool ownerIsWorkbench) = 0;
    virtual bool VirtualSlot24();
    virtual const ModChoiceData* GetSelectedModChoice();
    virtual void ShowBuildFailureMessage();
    virtual bool CanBuildSelectedModChoice() = 0;
};

// Handles a call from a crafting menu's movie: menu sounds, the build and its confirmation, and tutorial events.
// src: PC_PDB_2019 0x140bea5a0
void WorkbenchMenuBase::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 1:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    case 2:
        params.pRetVal->SetBoolean(true);
        break;
    case 3:
        params.pRetVal->SetBoolean(true);
        BuildConfirmed(false);
        break;
    case 4:
        params.pRetVal->SetBoolean(false);
        if (GetSelectedModChoice() && CanBuildSelectedModChoice()) {
            params.pRetVal->SetBoolean(true);
        } else {
            ShowBuildFailureMessage();
        }
        break;
    case 5:
        params.pRetVal->SetBoolean(true);
        OnCancelConfirm();
        break;
    case 7:
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt()) {
            if (params.pArgs[0].GetUInt() < 4 && DAT_143783370[params.pArgs[0].GetUInt()]) {
                DAT_1458d0898->tutorialEventSource.Notify(TutorialEvent(BSFixedString(DAT_143783370[params.pArgs[0].GetUInt()]), 0));
            }
        }
        break;
    }
}
}   // namespace f4m_140bea5a0
#pragma pop_macro("SF_INLINE")

// @f4 0x140beab10
namespace f4m_140beab10 {
// WorkbenchMenuBase::ProcessMessage: the workbench menu's message handler. While the menu is closing it only passes
// its hide message on; otherwise a show finds the workbench, sends the entered tutorial event for the workbench's kind,
// opens the vignette, triggers the inspect image space and turns motion blur and temporal AA off, a hide sends the
// exited tutorial event and hides the menu, and an update refreshes it.
// Types are private stand-ins after the Fallout 4 1.10.155 PDB until include/ has them.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (the
// verified form of 0x141c95bc0 and 0x1400fccb0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    struct Entry;
}

// src: PDB 1.10.155 (member, the constructors, the destructor, QString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& aString);
    ~BSFixedString();

    const char* QString() const;

    // two pooled strings are equal when they are the same pool entry
    bool operator!=(const BSFixedString& aString) const { return pData != aString.pData; }

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (InterfaceStrings' menu names)
namespace InterfaceStrings
{
    const BSFixedString& QVignetteMenu();
    const BSFixedString& QRobotModMenu();
}

// src: PDB 1.10.155 (the values this function uses)
enum UI_MESSAGE_TYPE
{
    UIMT_UPDATE = 0,
    UIMT_SHOW = 1,
    UIMT_HIDE = 3,
    UIMT_SCALEFORM_EVENT = 5
};

enum UI_MESSAGE_RESULTS
{
    UIMR_HANDLED = 0,
    UIMR_IGNORE = 1,
    UIMR_PASS_ON = 2
};

class IUIMessageData;

// src: PDB 1.10.155 (members, virtual slots 0 to 2; the two QData overloads take their slots in reverse order)
class UIMessage
{
public:
    virtual ~UIMessage();
    virtual IUIMessageData* QData();
    virtual const IUIMessageData* QData() const;

    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

// src: PDB 1.10.155 (base)
class IUIMessageData : public UIMessage
{
};

class BSStringT;

// src: PDB 1.10.155 (base, members; pData sits in an unnamed union of four members, of which this function reads one)
class BSUIMessageData : public IUIMessageData
{
public:
    BSStringT* pString;
    BSFixedString FixedString;
    union
    {
        void* pData;
        uint8_t unknown028[0x8];
    };
};

// src: PDB 1.10.155 (member, operator!=)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator!=(const BSUntypedPointerHandle& aHandle) const { return iBits != aHandle.iBits; }

    unsigned int iBits;
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle: one instance of a class-template static the
// shared map does not name, read through its placeholder
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// src: PDB 1.10.155 (base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (member, the conversion, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer), called out of line
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (the virtual destructor, cFormType; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x12];
    unsigned char cFormType;  // 1A
    uint8_t unknown01B[0x5];
};

// src: PDB 1.10.155 (the value this function uses)
enum ENUM_FORM_ID
{
    FURN_ID = 0x2a
};

// src: PDB 1.10.155 (base)
class TESBoundObject : public TESForm
{
};

// src: PDB 1.10.155 (member)
struct WorkbenchData
{
    enum Type
    {
        SMITHING_WEAPON = 2,
        ALCHEMY = 5,
        SMITHING_ARMOR = 7,
        POWER_ARMOR_MOD = 8,
        ROBOT_MOD = 9
    };

    char cType;
};

// src: PDB 1.10.155 (member; the base chain to TESBoundObject)
class TESFurniture : public TESBoundObject
{
public:
    uint8_t unknown020[0x158];
    WorkbenchData WBData;  // 178
};

// src: PDB 1.10.155 (member)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;  // 20
};

// src: PDB 1.10.155 (member, GetObjectReference)
class TESObjectREFR : public TESForm
{
public:
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    uint8_t unknown020[0xa0];
    OBJ_REFR data;  // C0
};

class BGSMessage;

// src: PDB 1.10.155 (members, the constructor and its parameters)
class TutorialEvent
{
public:
    TutorialEvent(const BSFixedString& aEventName, const BGSMessage* apAssocMsg)
        : EventName(aEventName), pAssocMsg(apAssocMsg)
    {
    }

    BSFixedString EventName;
    const BGSMessage* pAssocMsg;
};

// src: PDB 1.10.155 (Notify, called out of line; the size, 0x58)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& aEvent);

    uint64_t unknown000[0xb];
};

class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class MenuModeCounterChangedEvent;

// src: PDB 1.10.155 (the virtual destructor, member)
class BSInputEventReceiver
{
public:
    virtual ~BSInputEventReceiver();

    unsigned int uiCurrInputTimeCount;
};

// src: PDB 1.10.155 (the singleton's empty bases)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class StaticBuffer>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class StaticBuffer>
struct BSTSingletonSDMBase<BSTSDMTraits<T, StaticBuffer> > : public BSTSDMTraits<T, StaticBuffer>, private StaticBuffer
{
};

template <class T, template <class> class StaticBuffer>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, StaticBuffer<T> > >
{
};

// src: PDB 1.10.155 (bases, in their order)
class UI : public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSInputEventReceiver,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent>
{
};

// The UI's instance: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<UI,BSTSingletonSDMOpStaticBuffer<UI> > >
// ::QInstancePtr (src: PDB 1.10.155), not named in the shared map
extern UI* DAT_1458d0898;

// src: PDB 1.10.155 (AddMessage, called out of line)
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& aMenu, UI_MESSAGE_TYPE aType);
};

// The message queue's instance: the pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue,
// BSTSingletonSDMOpStaticBuffer<UIMessageQueue> > >::QInstancePtr (src: PDB 1.10.155), not named in the shared map
extern UIMessageQueue* DAT_1458d0ac8;

class NiAVObject;

// src: PDB 1.10.155 (GetInspectIMod)
class TESImageSpaceModifier
{
public:
    static TESImageSpaceModifier* GetInspectIMod(const char* apMenuName);
};

// src: PDB 1.10.155 (Trigger)
class ImageSpaceModifierInstanceForm
{
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* apImod, float afStrength, NiAVObject* apTarget);
};

class BSTriShape;
class ImageSpaceManager;
class ImageSpaceEffectParam;

// src: PDB 1.10.155 (virtual slots 0 to 8, member)
class ImageSpaceEffect
{
public:
    struct EffectDesc;

    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apScreenShape, ImageSpaceEffectParam* apParam);
    virtual void Dispatch(ImageSpaceEffectParam* apParam, bool abAll, unsigned int auiRenderTarget, EffectDesc* apDesc);
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam* apParam);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(unsigned int auiParam);
    virtual bool IsActive() const;

    bool bIsActive;
};

template <class T>
class NiTMallocInterface;

// src: PDB 1.10.155 (the virtual destructor, members, GetAt; its body in our words)
template <class T, class MemoryInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base)
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

// src: PDB 1.10.155 (members, GetEffect)
class ImageSpaceManager
{
public:
    enum ImageSpaceEffectEnum
    {
        EFFECT_MOTIONBLUR = 10
    };

    ImageSpaceEffect* GetEffect(ImageSpaceEffectEnum eEffect) const { return pEffectList.GetAt(eEffect); }

    uint8_t unknown000[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;  // 10
    uint8_t unknown028[0x188];
    unsigned int ForceNoBokehDepthOfField;  // 1B0
};

// ImageSpaceManager::pInstance (src: PDB 1.10.155), a static member the shared map does not name
extern ImageSpaceManager* DAT_1467220e8;

namespace BSGraphics
{
    // src: PDB 1.10.155 (member)
    struct State
    {
        uint8_t unknown000[0xac];
        unsigned int TaaDisableCounter;  // AC
    };
}

// BSGraphics::gState (src: PDB 1.10.155), a global the shared map does not name
extern BSGraphics::State DAT_146541ef0;

// (anonymous namespace)::bMotionBlurActive (src: PDB 1.10.155), a file-static of this unit the shared map does not name
extern bool DAT_145a690d1;

namespace Scaleform
{
    namespace GFx
    {
        class FunctionHandler
        {
        public:
            struct Params;
        };
    }
}

class ButtonEvent;
template <class T> class NiRect;
enum MENU_RENDER_CONTEXT
{
};

// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT eContext, const BSFixedString& aText) const;
    virtual void SetIsTopButtonBar(bool abIsTop);
    virtual void OnMenuStackChanged(const BSFixedString& aTopMenuName, bool abPassesTopMenuTest);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent* apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString& aEventName);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString& aRendererName);
    virtual void SetViewportRect(const NiRect<float>& aViewportRect);

    uint8_t unknown020[0x30];
    BSFixedString MenuName;  // 50
    uint8_t unknown058[0x18];
};

struct UIShaderFXInfo;
template <unsigned int Alignment> struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};
template <class T, class ArrayAllocator> class BSTArray;

// src: PDB 1.10.155 (base, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& aColorFXInfos,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& aBackgroundFXInfos) const;

    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base, members, InitParams and its member, HighlightMode, virtual slots 20 and 21, the methods used)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    struct InitParams
    {
        BSPointerHandle<TESObjectREFR> hWorkbenchFurniture;
    };

    enum HighlightMode
    {
        Highlight_ModMenu = 0,
        Highlight_All = 1
    };

    // src: PC_PDB_2019 0x140beab10
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void OnHideMenu();
    virtual void UpdateMenu();

protected:
    void SendAlchemyTutorialEvent(bool abEntered);
    void UpdateOptimizedAutoBuildInv();

public:
    uint8_t unknown0E0[0x211];
    bool bQueueHide;  // 2F1
    bool bHiding;     // 2F2
    uint8_t unknown2F3[0x5];
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 2F8
    uint8_t unknown300[0x30];
    HighlightMode eHighlightMode;  // 330
};

UI_MESSAGE_RESULTS WorkbenchMenuBase::ProcessMessage(UIMessage& arMessage)
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);
    UI_MESSAGE_RESULTS eResult = UIMR_PASS_ON;

    if (bQueueHide || bHiding)
    {
        if (arMessage.eType == UIMT_HIDE)
            OnHideMenu();
    }
    else
    {
        switch (arMessage.eType)
        {
        case UIMT_UPDATE:
            UpdateMenu();
            break;

        case UIMT_SHOW:
        {
            BSUIMessageData* pData = static_cast<BSUIMessageData*>(arMessage.QData());
            if (pData)
            {
                InitParams* pParams = static_cast<InitParams*>(pData->pData);
                if (pParams && pParams->hWorkbenchFurniture != DAT_1438cce04)
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pParams->hWorkbenchFurniture, spWorkbenchRef);
            }
            UpdateOptimizedAutoBuildInv();

            if (spWorkbenchRef && spWorkbenchRef->GetObjectReference() && spWorkbenchRef->GetObjectReference()->cFormType == FURN_ID)
            {
                switch (static_cast<TESFurniture*>(spWorkbenchRef->GetObjectReference())->WBData.cType)
                {
                case WorkbenchData::SMITHING_WEAPON:
                    eHighlightMode = Highlight_ModMenu;
                    DAT_1458d0898->BSTEventSource<TutorialEvent>::Notify(TutorialEvent(BSFixedString("WeaponsWorkbenchEntered"), 0));
                    break;
                case WorkbenchData::ALCHEMY:
                    SendAlchemyTutorialEvent(true);
                    break;
                case WorkbenchData::SMITHING_ARMOR:
                    eHighlightMode = Highlight_All;
                    DAT_1458d0898->BSTEventSource<TutorialEvent>::Notify(TutorialEvent(BSFixedString("ArmorWorkbenchEntered"), 0));
                    break;
                case WorkbenchData::POWER_ARMOR_MOD:
                    DAT_1458d0898->BSTEventSource<TutorialEvent>::Notify(TutorialEvent(BSFixedString("PowerArmorWorkbenchEntered"), 0));
                    break;
                case WorkbenchData::ROBOT_MOD:
                    DAT_1458d0898->BSTEventSource<TutorialEvent>::Notify(TutorialEvent(BSFixedString("RobotWorkbenchEntered"), 0));
                    break;
                }
            }

            UIMessageQueue* pMessageQueue = DAT_1458d0ac8;
            pMessageQueue->AddMessage(InterfaceStrings::QVignetteMenu(), UIMT_SHOW);
            if (MenuName != InterfaceStrings::QRobotModMenu())
                ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier::GetInspectIMod(MenuName.QString()), 1.0f, 0);

            // motion blur and temporal AA stay off while the menu is open
            DAT_145a690d1 = DAT_1467220e8->GetEffect(ImageSpaceManager::EFFECT_MOTIONBLUR)->IsActive();
            DAT_1467220e8->GetEffect(ImageSpaceManager::EFFECT_MOTIONBLUR)->bIsActive = false;
            ++DAT_1467220e8->ForceNoBokehDepthOfField;
            ++DAT_146541ef0.TaaDisableCounter;
            break;
        }

        case UIMT_HIDE:
            if (spWorkbenchRef && spWorkbenchRef->GetObjectReference() && spWorkbenchRef->GetObjectReference()->cFormType == FURN_ID)
            {
                switch (static_cast<TESFurniture*>(spWorkbenchRef->GetObjectReference())->WBData.cType)
                {
                case WorkbenchData::SMITHING_WEAPON:
                    DAT_1458d0898->BSTEventSource<TutorialEvent>::Notify(TutorialEvent(BSFixedString("WeaponsWorkbenchExited"), 0));
                    break;
                case WorkbenchData::ALCHEMY:
                    SendAlchemyTutorialEvent(false);
                    break;
                case WorkbenchData::SMITHING_ARMOR:
                    DAT_1458d0898->BSTEventSource<TutorialEvent>::Notify(TutorialEvent(BSFixedString("ArmorWorkbenchExited"), 0));
                    break;
                case WorkbenchData::POWER_ARMOR_MOD:
                    DAT_1458d0898->BSTEventSource<TutorialEvent>::Notify(TutorialEvent(BSFixedString("PowerArmorWorkbenchExited"), 0));
                    break;
                }
            }
            OnHideMenu();
            break;

        case UIMT_SCALEFORM_EVENT:
            eResult = GameMenuBase::ProcessMessage(arMessage);
            break;

        default:
            GameMenuBase::ProcessMessage(arMessage);
            break;
        }
    }

    return eResult;
}
}   // namespace f4m_140beab10
