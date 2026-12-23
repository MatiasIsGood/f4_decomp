// src/f4staging/f4blk_140a00000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140a01430
namespace f4m_140a01430 {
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
class FunctionHandler { public: struct Params; };
} }

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* s) throw();
    ~BSFixedStringCS() throw();
    void* pNode;
};

class BSGFxObject
{
public:
    bool Invoke(const char* name, Scaleform::GFx::Value* result) throw();
    bool GetMemberBool(const char* name) const throw();

    Scaleform::GFx::Value value;
};

class ButtonHintBar;

class UsesBSGFXFunctionHandler
{
public:
    template <class T>
    void AddFunction(T& obj, void (T::*func)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& name) throw();

    unsigned char state[0x28];
};

class BSGFxDisplayObject : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
    virtual void UpdateDisplay() = 0;
};

struct ApplyColorUpdateEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

    unsigned char effects[0x58];
};

class ButtonHintBar : public BSGFxShaderFXTarget
{
public:
    ButtonHintBar(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName);

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

    Scaleform::GFx::Value SourceButtons;    // 0xb0
    bool bRedirectToButtonBarMenu;          // 0xd0
    bool bIsTopButtonBar;                   // 0xd1

private:
    void Redirect_SetButtonHintData(const Scaleform::GFx::FunctionHandler::Params& params);
};

// src: PC_PDB_2019 0x140a01430
ButtonHintBar::ButtonHintBar(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName)
    : BSGFxShaderFXTarget(arFlashObject, pMemberName)
{
    bRedirectToButtonBarMenu = GetMemberBool("bRedirectToButtonBarMenu");
    bIsTopButtonBar = false;
    if (bRedirectToButtonBarMenu) {
        AddFunction(*this, &ButtonHintBar::Redirect_SetButtonHintData, BSFixedStringCS("SetButtonHintData"));
        Invoke("onAcquiredByNativeCode", 0);
    }
}
}   // namespace f4m_140a01430

// @f4 0x140a01820
#pragma push_macro("BSFixedStringCS_140a76cb0")
#pragma push_macro("BSGFxFunctionBase_140a76cb0")
#pragma push_macro("BSTFunction_140a76cb0")
#pragma push_macro("ButtonHintBar_140a76cb0")
#pragma push_macro("FunctionHandler_140a76cb0")
#pragma push_macro("MemoryManager_140a76cb0")
#pragma push_macro("Params_140a76cb0")
#pragma push_macro("UsesBSGFXFunctionHandler_140a76cb0")
#pragma push_macro("Value_140a76cb0")
namespace f4m_140a01820 {
// addr: 0x140a01820
// src: Fallout UsesBSGFXFunctionHandler AddFunction for ButtonHintBar (PC_PDB_2019 0x140a01820)

#define MemoryManager_140a76cb0 MemoryManager
#define Value_140a76cb0 Value
#define Params_140a76cb0 Params
#define FunctionHandler_140a76cb0 FunctionHandler
#define BSFixedStringCS_140a76cb0 BSFixedStringCS
#define BSGFxFunctionBase_140a76cb0 BSGFxFunctionBase
#define UsesBSGFXFunctionHandler_140a76cb0 UsesBSGFXFunctionHandler
#define ButtonHintBar_140a76cb0 ButtonHintBar
#define BSTFunction_140a76cb0 BSTFunction

class MemoryManager_140a76cb0
{
    friend class BSGFxFunctionBase_140a76cb0;
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140a76cb0 DAT_1438cc980;

namespace Scaleform
{
    namespace GFx
    {
        class Value_140a76cb0
        {
        public:
            char pad00[0x18];
        };

        class FunctionHandler_140a76cb0
        {
        public:
            struct Params_140a76cb0
            {
                char pad00[0x8];
            };
        };
    }
}

class BSFixedStringCS_140a76cb0
{
public:
    void* pData;
};

class UsesBSGFXFunctionHandler_140a76cb0;

class BSGFxFunctionBase_140a76cb0
{
public:
    BSGFxFunctionBase_140a76cb0(UsesBSGFXFunctionHandler_140a76cb0& arHandler, const BSFixedStringCS_140a76cb0& arName, const Scaleform::GFx::Value_140a76cb0& arValue);
    virtual ~BSGFxFunctionBase_140a76cb0();
    virtual void Call(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0& arParams);

    static void* operator new(unsigned __int64 auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_140a76cb0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }

    char pad08[0x18];
};

// One slot of the handler's function array (an owning pointer).
template <class T>
struct UniquePtr_140a76cb0
{
    T* pPtr;
};

class UsesBSGFXFunctionHandler_140a76cb0
{
public:
    template <class T>
    void FUN_140a76cb0(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0& arFuncName);

    void PushFunction(BSGFxFunctionBase_140a76cb0* apFunction)
    {
        unsigned int capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = base.AddUninitialized(functor, capacity, sizeof(UniquePtr_140a76cb0<BSGFxFunctionBase_140a76cb0>));
        if (index != 0xffffffff)
        {
            UniquePtr_140a76cb0<BSGFxFunctionBase_140a76cb0>* pSlot = (UniquePtr_140a76cb0<BSGFxFunctionBase_140a76cb0>*)allocator.data + index;
            if (pSlot)
                pSlot->pPtr = apFunction;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ButtonHintBarBase_140a76cb0
{
public:
    virtual ~ButtonHintBarBase_140a76cb0();

    Scaleform::GFx::Value_140a76cb0 value;
    char pad20[0x8];
};

class ButtonHintBar_140a76cb0 : public ButtonHintBarBase_140a76cb0, public UsesBSGFXFunctionHandler_140a76cb0
{
};

template <class T>
class BSTFunction_140a76cb0 : public BSGFxFunctionBase_140a76cb0
{
public:
    typedef void (T::*MemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&);

    BSTFunction_140a76cb0(T* apOwner, MemberFunc apFunc, const BSFixedStringCS_140a76cb0& arName)
        : BSGFxFunctionBase_140a76cb0(*apOwner, arName, apOwner->value)
    {
        pOwner = apOwner;
        pFunc = apFunc;
    }
    virtual ~BSTFunction_140a76cb0();
    virtual void Call(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0& arParams);

    MemberFunc pFunc;
    T* pOwner;
};

template <class T>
void UsesBSGFXFunctionHandler_140a76cb0::FUN_140a76cb0(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0& arFuncName)
{
    BSGFxFunctionBase_140a76cb0* pFunction = new BSTFunction_140a76cb0<T>(&arOwner, pMemberFunc, arFuncName);
    PushFunction(pFunction);
}

template void UsesBSGFXFunctionHandler_140a76cb0::FUN_140a76cb0<ButtonHintBar_140a76cb0>(ButtonHintBar_140a76cb0&, void (ButtonHintBar_140a76cb0::*)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0&);
}   // namespace f4m_140a01820
#pragma pop_macro("BSFixedStringCS_140a76cb0")
#pragma pop_macro("BSGFxFunctionBase_140a76cb0")
#pragma pop_macro("BSTFunction_140a76cb0")
#pragma pop_macro("ButtonHintBar_140a76cb0")
#pragma pop_macro("FunctionHandler_140a76cb0")
#pragma pop_macro("MemoryManager_140a76cb0")
#pragma pop_macro("Params_140a76cb0")
#pragma pop_macro("UsesBSGFXFunctionHandler_140a76cb0")
#pragma pop_macro("Value_140a76cb0")

// @f4 0x140a01d00
namespace f4m_140a01d00 {
// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString(const BSFixedString& arOther);
    const char* pData;
};
// The interface's shared names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFlatScreenModel();
}

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };
    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* DAT_1458cec18;
struct UIAdvanceMenusFunctionCompleteEvent;
// The menu-advance event's source, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* DAT_145a600f8;
extern uint64_t DAT_145a60100[];
__forceinline BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* GetAdvanceMenusEventSource()
{
    if (!DAT_145a600f8) {
        DAT_145a600f8 = new (DAT_145a60100) BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a600f8;
}

// The singleton base that keeps its instance in a static.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { DAT_145a600f0 = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
    // The instance.  src: reasoned
    static T* DAT_145a600f0;
};

class NiNode;
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    T* pObject;
};
// The engine's resource loaders.  src: PC_PDB_2019 (namespace and class names)
namespace BSResource {
    enum ErrorCode {
    };
    template <class Traits>
    class EntryDB;
    template <class Traits, class DB>
    class EntryDBTraits {
    public:
        struct CArgs;
    };
    template <class T, class Args>
    class Entry;
    // A handle to a loaded resource.  src: PC_PDB_2019 (class name); layout src: reasoned
    template <class EntryType, class DB>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        EntryType* pEntry;
    };
}
// The model loader.  src: PC_PDB_2019 (namespace name)
namespace BSModelDB {
    // src: PC_PDB_2019 (class name)
    struct DBTraits {
        // How a model is loaded.  src: PC_PDB_2019 (class name); layout src: reasoned
        struct ArgsType {
            ArgsType() : uiLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
                         bPostProcess(true), bLoadTextures(true), bUseErrorMarker(true), bAllowBlocking(true) {}
            uint32_t uiLODFadeMult;
            uint32_t uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bPostProcess : 1;
            bool bLoadTextures : 1;
            bool bUseErrorMarker : 1;
            bool bAllowBlocking : 1;
        };
    };
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
        BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >
        HandleType;
    // src: PC_PDB_2019 (bound name)
    BSResource::ErrorCode Demand(const char* apName, HandleType& arHandle, const DBTraits::ArgsType& arArgs);
}

// Whether textures may be loaded at a lower level.  src: PC_PDB_2019 (class name)
class NiTexture {
public:
    // src: PC_PDB_2019 (bound name)
    static void SetAllowDegrade(bool abAllow);
};

// How far in front a 3D menu draws.  src: PC_PDB_2019 (enum name)
enum UI_DEPTH_PRIORITY {
};
// The 3D side of the interface.  src: PC_PDB_2019 (namespace name)
namespace Interface3D {
    // Draws one 3D interface model.  src: PC_PDB_2019 (class name); layout src: reasoned
    class Renderer {
    public:
        // src: PC_PDB_2019 (bound names)
        static Renderer* Create(const BSFixedString& arName, UI_DEPTH_PRIORITY aeDepth, float afFOV, bool abAlwaysRender);
        void Enable(bool abOnlyOffscreen);
        uint8_t pad00[0x4e];
        bool bUseFullPremultAlpha;    // +4E
    };
}

// The screen size.  src: reasoned
extern uint32_t DAT_146541f68;
extern uint32_t DAT_146541f6c;
inline float Abs(float afValue) { return afValue < 0.0f ? -afValue : afValue; }
// The model paths for a 16:10 screen and for other screens.  src: reasoned
extern const char* DAT_14375ab70;
extern const char* DAT_14375ab58;

// The 3D frame model of the flat screen menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class FlatScreenModel : public BSTSingletonSDM<FlatScreenModel>, public BSTEventSink<UIAdvanceMenusFunctionCompleteEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    FlatScreenModel();
private:
    // src: PC_PDB_2019 (bound name)
    void InitModel();
public:
    BSFixedString CustomRendererName;     // +10
    BSModelDB::HandleType hModel;         // +18
};

// Makes the renderer, loads the model for the screen's shape, and registers for the menu-advance event.
// src: PC_PDB_2019 0x140a01d00
FlatScreenModel::FlatScreenModel() : CustomRendererName(InterfaceStrings::QFlatScreenModel())
{
    Interface3D::Renderer* pRenderer = Interface3D::Renderer::Create(InterfaceStrings::QFlatScreenModel(), UI_DEPTH_PRIORITY(16),
        0.0f, true);
    pRenderer->bUseFullPremultAlpha = true;
    BSModelDB::DBTraits::ArgsType kArgs;
    NiTexture::SetAllowDegrade(false);
    if (!(Abs(1.6f - (float)DAT_146541f68 / (float)DAT_146541f6c) > 0.0001f))
        BSModelDB::Demand(DAT_14375ab70, hModel, kArgs);
    else
        BSModelDB::Demand(DAT_14375ab58, hModel, kArgs);
    InitModel();
    NiTexture::SetAllowDegrade(true);
    pRenderer->Enable(false);
    GetAdvanceMenusEventSource()->source.RegisterSink(this);
}
}   // namespace f4m_140a01d00
