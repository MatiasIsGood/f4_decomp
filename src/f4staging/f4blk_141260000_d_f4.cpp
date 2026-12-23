// src/f4staging/f4blk_141260000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <cmath>
#include <memory>

// @f4 0x14126d030
namespace f4m_14126d030 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_14126c730(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool FUN_14126d030(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        FUN_14126c730(object);
    }
    return changed;
}
}   // namespace f4m_14126d030

// @f4 0x14126d330
namespace f4m_14126d330 {
class UIMessage;

inline float NiAbs(float fValue)
{
    return fValue < 0.0f ? -fValue : fValue;
}

namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    namespace GFx
    {
        class Value
        {
        public:
            void* pObjectInterface;
            unsigned int Type;
            void* mValue;
            void* DataAux;
        };

        class Movie
        {
        public:
            enum ScaleModeType
            {
                SM_NoScale,
                SM_ShowAll,
                SM_ExactFit,
                SM_NoBorder
            };
        };
    }
}

enum HUDColorTypes
{
    HUDCT_NONE,
    HUDCT_1,
    HUDCT_2,
    HUDCT_3
};

class BSGFxShaderFXTarget
{
public:
    void CreateAndSetFiltersToHUD(HUDColorTypes aeColor, float afStrength);
};

class BSGFxObject
{
public:
    template <class T, class V>
    static void make_unique_ptr(std::unique_ptr<T>& arObject, V& arParent);
    template <class T, class V, class P>
    static void make_unique_ptr(std::unique_ptr<T>& arObject, V& arParent, P& arPath);
};

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    void* pad08;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();

    Scaleform::GFx::Value uiMovieClip;          // 20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;  // 40
    BSFixedString CustomRendererName;          // 48
    BSFixedString MenuName;                    // 50
    unsigned int uiMenuFlags;                  // 58
    char pad5c[0x14];
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(const T& arValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        T* pSlot = (T*)data + uiIndex;
        if (pSlot)
        {
            *pSlot = arValue;
        }
    }
};

class GameMenuBase : public IMenu
{
public:
    virtual ~GameMenuBase();

protected:
    GameMenuBase();

public:
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjects;  // 70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;  // 88
    char pad90[0x50];
};

class BSScaleformManager
{
public:
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& arMovie, const char* apFileName, const char* apMenuPath, Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};

class EventSource_14126e260
{
public:
    EventSource_14126e260();
    char pad00[0x28];
};

extern BSScaleformManager* DAT_1458de410;
extern unsigned int DAT_146541f68;
extern unsigned int DAT_146541f6c;

class FaderMenu : public GameMenuBase
{
public:
    FaderMenu(const UIMessage&);
    virtual ~FaderMenu();

    class FadeCallbackAccessor
    {
    public:
        FadeCallbackAccessor() : pCallback(0) {}
        void* pCallback;
    };

    std::unique_ptr<BSGFxShaderFXTarget> FadeRect_mc;
    std::unique_ptr<BSGFxShaderFXTarget> LoadingIcon;
    FadeCallbackAccessor m_FadeCallback;
    EventSource_14126e260 FaderDisplayState;
    bool bFadeIsVisible;
    bool bFadeIsBlack;
    bool bFadeIsActive;
    bool bRemainVisible;
    bool bBlockPlayerInput;
};

// src: PC_PDB_2019 0x14126d330
FaderMenu::FaderMenu(const UIMessage&)
{
    uiMenuFlags |= 0x802;
    bFadeIsVisible = false;
    bFadeIsBlack = true;
    bFadeIsActive = false;
    bRemainVisible = false;
    bBlockPlayerInput = true;

    if (!(NiAbs(1.6f - (float)DAT_146541f68 / (float)DAT_146541f6c) > 0.0001f))
    {
        DAT_1458de410->LoadMovie(*this, uiMovie, "FaderMenu16x10", "root1.Menu_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f);
    }
    else
    {
        DAT_1458de410->LoadMovie(*this, uiMovie, "FaderMenu", "root1.Menu_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f);
    }

    BSGFxObject::make_unique_ptr(filterHolder, uiMovieClip);
    BSGFxObject::make_unique_ptr(FadeRect_mc, uiMovieClip, "FadeRect_mc");
    BSGFxObject::make_unique_ptr(LoadingIcon, uiMovieClip, "SpinnerIcon_mc");
    LoadingIcon->CreateAndSetFiltersToHUD(HUDCT_3, 1.0f);

    BSGFxShaderFXTarget* pLoadingIcon = LoadingIcon.get();
    ShaderFXObjects.push_back(pLoadingIcon);
}
}   // namespace f4m_14126d330

// @f4 0x14126d9d0
namespace f4m_14126d9d0 {
namespace Scaleform {
namespace GFx {
class Movie;
class Value;
// A Scaleform callback.  src: PC_PDB_2019 (class name)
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

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFaderMenu();
}

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSGFxShaderFXTarget;

// The callback a fade runs when it ends.  src: reasoned (the virtual destructor, the call, the count at +8)
class FadeCallback {
public:
    virtual ~FadeCallback();
    virtual void Run();
    volatile long refCount;           // +08
};

// A pointer that keeps its object alive with the object's own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* object = pointer;
        if (object) {
            pointer = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }
    }
    T* operator->() const { return pointer; }
    operator bool() const { return pointer != 0; }
    T* pointer;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    uint8_t pad08[0xd8];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The screen fade.  src: PC_PDB_2019 (class name and layout)
class FaderMenu : public GameMenuBase {
public:
    // Holds the fade's callback.  src: PC_PDB_2019 (class name)
    class FadeCallbackAccessor : public BSTSmartPointer<FadeCallback> {
    public:
        // Runs the callback, if any.  src: reasoned
        void Run()
        {
            if (pointer) {
                pointer->Run();
            }
        }
    };

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

    std::unique_ptr<BSGFxShaderFXTarget> FadeRect_mc;               // +E0
    std::unique_ptr<BSGFxShaderFXTarget> LoadingIcon;               // +E8
    FadeCallbackAccessor m_FadeCallback;                            // +F0
    uint8_t padF8[0x28];                                            // +F8: FaderDisplayState
    bool bFadeIsVisible;                                            // +120
    bool bFadeIsBlack;                                              // +121
    bool bFadeIsActive;                                             // +122
    bool bRemainVisible;                                            // +123
    bool bBlockPlayerInput;                                         // +124
};

// Answers the fader's movie: its first callback (the fade has ended) closes the fader unless it stays visible, and
// runs and drops the fade's callback.
// src: PC_PDB_2019 0x14126d9d0
void FaderMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    if (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData)) == 0) {
        MemoryContextScope context(0x42);
        if (!bRemainVisible) {
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QFaderMenu(), kMessage_Hide);
        }
        bFadeIsActive = false;
        m_FadeCallback.Run();
        m_FadeCallback.reset();
    }
}
}   // namespace f4m_14126d9d0

// @f4 0x14126dbb0
namespace f4m_14126dbb0 {
namespace Scaleform {
namespace GFx {

// A value exchanged with the Flash movie.
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* pstring)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
    }
    void SetBoolean(bool v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    void SetNumber(double v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Number;
        mValue.NValue = v;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UInt = v;
    }
    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        double NValue;
        bool BValue;
        unsigned int UInt;
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform


class BSFixedString;
class IFadeDoneCallback;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<IFadeDoneCallback,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    void reset()
    {
        T* pOld = pObject;
        if (pOld)
        {
            pObject = 0;
            if (_InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (IFadeDoneCallback)
class IFadeDoneCallback
{
public:
    virtual ~IFadeDoneCallback();
    virtual void Run();

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (FaderData)
struct FaderData
{
    char pad000[0x18];
    BSTSmartPointer<IFadeDoneCallback> spCallback;
    unsigned int DataFlags;
    float fMinSeconds;
    float fFadeDurationSecs;
    unsigned char ucFaderDepth;
    bool bFadeOut;
    bool bBlackFade;
    bool bRemainVisible;
    bool bFreezeFrame;
    bool bBlockPlayerInput;
};

// src: PC_PDB_2019 (FaderMenuDisplayState)
class FaderMenuDisplayState
{
};

// src: PC_PDB_2019 (BSTValueEventSource<FaderMenuDisplayState>)
template <class T> class BSTValueEventSource
{
public:
    void ClearValueIfHasValue();

    char pad000[0x28];
};

// src: PC_PDB_2019 (UI)
class UI
{
public:
    static UI* GetSingleton();
    void UpdateMenuMode(const BSFixedString& arMenuName, bool abOpening);
};

namespace InterfaceStrings
{
const BSFixedString& QFaderMenu();
}

// src: PC_PDB_2019 (IMenu)
class IMenu
{
public:
    virtual ~IMenu();

    uint8_t menuData[0x18];
    Scaleform::GFx::Value MenuObj;
    char pad040[0x18];
    unsigned int uiMenuFlags;
    char pad05c[0x8];
    unsigned char ucDepthPriority;
};

// src: PC_PDB_2019 (FaderMenu)
class FaderMenu : public IMenu
{
public:
    // src: PC_PDB_2019 (FaderMenu::FadeCallbackAccessor)
    class FadeCallbackAccessor
    {
    public:
        void Set(const BSTSmartPointer<IFadeDoneCallback>& arspCallback);

        BSTSmartPointer<IFadeDoneCallback> spFadeDoneCallback;
    };

    void InitFade(const FaderData& arFaderData, bool abOnCreate);

    char pad068[0x88];
    FadeCallbackAccessor m_FadeCallback;
    BSTValueEventSource<FaderMenuDisplayState> FaderDisplayState;
    bool bFadeIsVisible;
    bool bFadeIsBlack;
    bool bFadeIsActive;
    bool bRemainVisible;
};

extern UI* DAT_1458d0898;

inline UI* UI::GetSingleton() { return DAT_1458d0898; }

// src: PC_PDB_2019 0x14126dbb0
void FaderMenu::InitFade(const FaderData& arFaderData, bool abOnCreate)
{
    if (static_cast<bool>((arFaderData.DataFlags >> 1) & 1))
    {
        MenuObj.Invoke("SetImmediateWhiteFullFade", 0, 0, 0);
        bRemainVisible = true;
        bFadeIsVisible = true;
        bFadeIsBlack = false;
        ucDepthPriority = arFaderData.ucFaderDepth;
        UI::GetSingleton()->UpdateMenuMode(InterfaceStrings::QFaderMenu(), false);
        bFadeIsActive = false;
        m_FadeCallback.spFadeDoneCallback.reset();
    }
    else if (MenuObj.IsDisplayObject() && (!bFadeIsVisible || arFaderData.bFadeOut))
    {
        Scaleform::GFx::Value fadeArgsA[6] = {arFaderData.bFadeOut, arFaderData.bBlackFade, arFaderData.fFadeDurationSecs, arFaderData.fMinSeconds,
                                              !arFaderData.bBlackFade, static_cast<bool>(arFaderData.DataFlags & 1)};
        MenuObj.Invoke("initFade", 0, fadeArgsA, 6);
        bRemainVisible = !arFaderData.bFadeOut && arFaderData.bRemainVisible;
        bFadeIsBlack = arFaderData.bBlackFade;
        bFadeIsVisible = true;
        ucDepthPriority = arFaderData.ucFaderDepth;
        if (abOnCreate)
        {
            if (arFaderData.bFreezeFrame)
                uiMenuFlags |= 1;
            else
                uiMenuFlags &= ~1;
        }
        else
        {
            if (arFaderData.bFreezeFrame)
                UI::GetSingleton()->UpdateMenuMode(InterfaceStrings::QFaderMenu(), true);
            else
                UI::GetSingleton()->UpdateMenuMode(InterfaceStrings::QFaderMenu(), false);
        }
        bFadeIsActive = !(arFaderData.fFadeDurationSecs <= 0.0f);
        m_FadeCallback.Set(arFaderData.spCallback);
    }
    else
    {
        FaderDisplayState.ClearValueIfHasValue();
        if (arFaderData.spCallback)
            arFaderData.spCallback->Run();
    }
}
}   // namespace f4m_14126dbb0
