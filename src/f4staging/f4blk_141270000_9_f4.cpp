// src/f4staging/f4blk_141270000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "MemoryManager.h"
#include <memory>
#include <stdlib.h>

// @f4 0x141279160
namespace f4m_141279160 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141279160Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An interned string.  src: f4decomp_symbols.json (BSFixedString constructors, destructor, QString)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

// The name of a HUD mode.  src: PC_PDB_2019 HUDMenu (HUDModesA element type)
class HUDModeType : public BSFixedString {
public:
    explicit HUDModeType(const char* name) : BSFixedString(name) {}
};

// ArrayEqualFunctor<HUDModeType, HUDModeType>: compares with ==.
struct Unknown141279160EqualFunctor {
};

// A BSTArray<HUDModeType, BSTArrayHeapAllocator>.  src: PC_PDB_2019 HUDMenu (layout)
class Unknown141279160ModeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const HUDModeType& item)
    {
        Unknown141279160Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HUDModeType));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<HUDModeType*>(data) + index) HUDModeType(item);
        }
    }
};

// RemoveAllEqual<HUDModeType, ArrayEqualFunctor<HUDModeType, HUDModeType>, BSTArrayHeapAllocator, HUDModeType>:
// removes every item equal to the value and returns how many went.  src: f4decomp_symbols.json
uint32_t FUN_141281a00(Unknown141279160ModeArray& array, const HUDModeType& value, const Unknown141279160EqualFunctor& equal);

// The base of the HUD messages: a reference-counted UI message.  src: PC_PDB_2019 HUDData (bases)
class Unknown141279160DataBase {
public:
    virtual ~Unknown141279160DataBase();

    uint32_t refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// A message to the HUD.  src: PC_PDB_2019 HUDData (layout)
class HUDData : public Unknown141279160DataBase {
public:
    const char* String;
    BSFixedString FixedStringData;
    uint32_t hPickRefFar;
    bool bFlag;
    uint32_t uiValue;
    uint32_t uiValue2;
    float fValue;
};

// GameMenuBase, the base of the game's menus (224 bytes).  src: PC_PDB_2019 GameMenuBase (size)
class Unknown141279160MenuBase {
public:
    virtual ~Unknown141279160MenuBase();

    uint64_t unk08;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
};

class HUDComponentBase;

// A BSTSmallArray<std::unique_ptr<HUDComponentBase>, 32>.
struct Unknown141279160ComponentArray {
    uint32_t capacityAndFlag;
    union {
        HUDComponentBase** heap;
        HUDComponentBase* local[32];
    };
    BSTArrayBase base;
};

// The HUD.  src: PC_PDB_2019 HUDMenu (layout)
class HUDMenu : public Unknown141279160MenuBase {
private:
    void OnHUDModeChanged();
    void OnHUDMessage_SetMode(const HUDData& arHUDData);

    void* userEventEnabledSink;
    void* requestHUDModesSink;
    Unknown141279160ComponentArray HUDObjectsA;
    Unknown141279160ModeArray HUDModesA;
    uint32_t eHUDShowMenuState;
};

// Switches the HUD mode named by the message on (bFlag set) or off.
// src: PC_PDB_2019 0x141279160
void HUDMenu::OnHUDMessage_SetMode(const HUDData& arHUDData)
{
    HUDModeType mode(arHUDData.FixedStringData.QString());
    Unknown141279160EqualFunctor equal;
    uint32_t removed = FUN_141281a00(HUDModesA, mode, equal);
    if (arHUDData.bFlag) {
        HUDModesA.Add(mode);
    }
    if (removed != 0 || arHUDData.bFlag) {
        OnHUDModeChanged();
    }
}
}   // namespace f4m_141279160

// @f4 0x141279260
namespace f4m_141279260 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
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
    virtual void ProcessMessage(void* message);
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The HUD.  src: PC_PDB_2019 (class name)
class HUDMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

private:
    // src: PC_PDB_2019 (bound name)
    void UpdateHUD();
};

// Advances the HUD: updates its parts, then its movie, with the HUD's memory context set.
// src: PC_PDB_2019 0x141279260
void HUDMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    MemoryContextScope context(0x44);
    UpdateHUD();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}
}   // namespace f4m_141279260

// @f4 0x141279330
#pragma push_macro("SF_INLINE")
namespace f4m_141279330 {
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

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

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

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        C* string = pString;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
            pString = 0;
        }
    }
    const C* c_str() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The engine's shared string that keeps the case.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedStringCS(const char* string);
    ~BSFixedStringCS();
    void* pData;
};

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound names)
    void PlayMenuSound(const char* sound);
    bool GetButtonHTMLFromUserEvent(const BSFixedStringCS& userEvent, BSString& html, unsigned int size);
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* string);
}

// The heads-up display.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: IMenu::uiMovie at
// +40)
class HUDMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

    uint8_t pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;   // +40
};

// Handles a call from the HUD's movie: the button text for a control, and menu sounds.
// src: PC_PDB_2019 0x141279330
void HUDMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1) {
            BSFixedStringCS userEvent(params.pArgs[0].GetString());
            BSString html;
            UIUtils::GetButtonHTMLFromUserEvent(userEvent, html, 14);
            UIUtils::CreateManagedString(*uiMovie, params.pRetVal, html.c_str());
        }
        break;
    case 1:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    }
}
}   // namespace f4m_141279330
#pragma pop_macro("SF_INLINE")

// @f4 0x141279470
namespace f4m_141279470 {
class BSFixedString
{
public:
    const char* data;
};

struct PickRefStateChangedEvent
{
    bool a;
    bool b;
};

struct HUDReinitializedEvent
{
    bool a;
    bool b;
};

template <class T>
class BSTEventSource
{
public:
    uint8_t pad0[0x50];
    void Notify(const T& arEvent);
};

namespace BSTGlobalEvent
{
    template <class T>
    class EventSource
    {
    public:
        uint8_t pad0[0x10];
        BSTEventSource<T> source;
        EventSource(void* apArg);
    };
}

extern "C" uint8_t* DAT_1458cec18;
extern "C" BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* DAT_1458d42c0;
extern "C" uint8_t DAT_1458d42d0[];
extern "C" BSTGlobalEvent::EventSource<HUDReinitializedEvent>* DAT_145a66358;
extern "C" uint8_t DAT_145a66500[];

class HUDModeType
{
public:
    const char* name;
    bool operator!=(const HUDModeType& rhs) const { return name != rhs.name; }
};

namespace HUDMode
{
    const HUDModeType& QMovementDisabled();
    const HUDModeType& QPowerArmor();
    const HUDModeType& QLoading();
    const HUDModeType& QInsideMemory();
    const HUDModeType& QInvalid();
}

namespace nsHUDModes
{
    const HUDModeType& GetCharGenHUDMode(unsigned int auiVal);
}

namespace InterfaceStrings
{
    const BSFixedString& QLoadingMenu();
}

namespace Interface3D
{
    class Renderer
    {
    public:
        uint8_t pad0[0x48];
        float m_f48;
        static Renderer* GetByName(const BSFixedString& arName);
    };
}

class UI
{
public:
    void UpdateControllerType();
    bool GetMenuOpen(const BSFixedString& arName);
};
extern "C" UI* DAT_1458d0898;

__forceinline UI* GetUI()
{
    return DAT_1458d0898;
}

class BSInputEnableManager
{
public:
    bool UserEventEnabled(unsigned int auiEvent) const;
};
extern "C" BSInputEnableManager* DAT_1458d0780;

class Actor;
template <class T> class NiPointer;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

class VertibirdMenu
{
public:
    static void OnBeginFastTravel();
};

class TESObjectREFR;
template <unsigned int A = 21, unsigned int B = 5>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& o) { this->m_handle = o.m_handle; }
    BSPointerHandle() {}
};

class SitWaitMenu
{
public:
    static void OnEnterFurniture(BSPointerHandle<TESObjectREFR> aHandle);
};

extern "C" const uint32_t DAT_1438cce04;
extern "C" void* DAT_1458df158;
extern "C" float DAT_143782628;

struct BSIntrusiveRefCountedBase
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long m_refCount; // +0x08
    void DecRef()
    {
        if ((_InterlockedExchangeAdd(&m_refCount, -1) - 1 & 0x3ff) == 0)
            DeleteThis();
    }
};

struct KeywordHolder
{
    virtual void v0();
    virtual bool HasKeyword(void* apKeyword, uint32_t aUnk);
};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e753a0();
};

class Actor
{
public:
    uint8_t pad0[0x20];
    BSIntrusiveRefCountedBase m_ref; // +0x20
    uint8_t pad30[0x20];
    KeywordHolder m_keywords; // +0x50
    uint8_t pad58[0xd8];
    uint32_t m_flags130; // +0x130
    uint8_t pad134[0x1cc];
    AIProcess* m_process; // +0x300
    uint8_t pad308[0xaf0];
    uint32_t m_df8; // +0xdf8
    uint32_t m_dfc; // +0xdfc

    __forceinline AIProcess* GetProcess() const { return m_process; }
    bool GetMount(NiPointer<Actor>& arOut) const;
};

extern "C" Actor* DAT_145aa4388;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer(T* apObj = 0) : m_pObject(apObj) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->m_ref.DecRef();
    }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }
};

class BSTArrayHeapAllocator;

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray
{
public:
    void* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;
    uint32_t Add(const T& arVal);
};

class HUDMenu
{
public:
    uint8_t pad0[0x48];
    BSFixedString m_unk48; // +0x48
    uint8_t pad50[0x1b0];
    BSTArray<HUDModeType, BSTArrayHeapAllocator> HUDModesA; // +0x200

private:
    void SetHUDColor();
    void OnHUDModeChanged();
    // src: PC_PDB_2019 0x141279470
    void InitializeHUD();
};

__forceinline BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* GetPickRefSource()
{
    if (!DAT_1458d42c0)
        DAT_1458d42c0 = new (DAT_1458d42d0) BSTGlobalEvent::EventSource<PickRefStateChangedEvent>(DAT_1458cec18 + 0x10);
    return DAT_1458d42c0;
}

__forceinline BSTGlobalEvent::EventSource<HUDReinitializedEvent>* GetHudReinitSource()
{
    if (!DAT_145a66358)
        DAT_145a66358 = new (DAT_145a66500) BSTGlobalEvent::EventSource<HUDReinitializedEvent>(DAT_1458cec18 + 0x10);
    return DAT_145a66358;
}

// src: PC_PDB_2019 0x141279470
void HUDMenu::InitializeHUD()
{
    PickRefStateChangedEvent ev1 = { true, true };
    GetPickRefSource()->source.Notify(ev1);

    Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(m_unk48);
    if (pRenderer)
        pRenderer->m_f48 = DAT_143782628;

    SetHUDColor();
    GetUI()->UpdateControllerType();

    if (!DAT_1458d0780->UserEventEnabled(1))
        HUDModesA.Add(HUDMode::QMovementDisabled());
    if (PowerArmor::QActorInPowerArmor(*DAT_145aa4388))
        HUDModesA.Add(HUDMode::QPowerArmor());
    if (GetUI()->GetMenuOpen(InterfaceStrings::QLoadingMenu()))
        HUDModesA.Add(HUDMode::QLoading());
    if (DAT_145aa4388->m_dfc & 1)
        HUDModesA.Add(HUDMode::QInsideMemory());

    const HUDModeType& charGenMode = nsHUDModes::GetCharGenHUDMode(DAT_145aa4388->m_df8);
    if (charGenMode != HUDMode::QInvalid())
        HUDModesA.Add(charGenMode);

    OnHUDModeChanged();

    {
        NiPointer<Actor> spmount;
        if (DAT_145aa4388->GetMount(spmount))
        {
            uint32_t t = (spmount->m_flags130 >> 14) & 7;
            if (t != 0 && t != 5 && spmount->m_keywords.HasKeyword(DAT_1458df158, 0))
                VertibirdMenu::OnBeginFastTravel();
        }
    }

    if (DAT_145aa4388->GetProcess() && DAT_145aa4388->GetProcess()->FUN_140e753a0().m_handle != DAT_1438cce04)
        SitWaitMenu::OnEnterFurniture(DAT_145aa4388->GetProcess()->FUN_140e753a0());

    HUDReinitializedEvent ev2 = { true, true };
    GetHudReinitSource()->source.Notify(ev2);
}
}   // namespace f4m_141279470

// @f4 0x1412799d0
namespace f4m_1412799d0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AutoMemContext
{
    int32_t oldContext;
    AutoMemContext(int32_t ctx)
    {
        oldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~AutoMemContext()
    {
        DAT_146a8c9c0 = oldContext;
    }
};

struct HUDModeEvent {};
struct RequestHUDModesEvent
{
    void* menu;
    RequestHUDModesEvent(void* m) : menu(m) {}
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
        };

        class Movie
        {
        public:
            enum ScaleModeType
            {
                SM_NoScale = 2
            };
        };
    }

    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };
}

class UIMessage
{
public:
    virtual ~UIMessage();
    BSFixedString Menu;
    int32_t eType;
};

class IMenu {};

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    uint64_t unk08;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
};

class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();
    Scaleform::GFx::Value val;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
};

class BSGFxObject
{
public:
    template <class T, class U>
    static void make_unique_ptr(std::unique_ptr<T>& out, U& val);
};

class HUDComponentBase
{
public:
    virtual ~HUDComponentBase();
};

class PowerArmorHUDCompass : public HUDComponentBase
{
public:
    PowerArmorHUDCompass(const Scaleform::GFx::Value& val, const char* name);
    uint64_t unk08;
};

struct ComponentsArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    uint32_t Add(HUDComponentBase* item)
    {
        uint32_t cap = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, cap, 8);
        if (idx != 0xFFFFFFFF)
        {
            HUDComponentBase** slot = static_cast<HUDComponentBase**>(data) + idx;
            if (slot)
                *slot = item;
        }
        return idx;
    }
};

class GameMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser
{
protected:
    GameMenuBase();
public:
    virtual ~GameMenuBase();

    uint64_t unk18;
    Scaleform::GFx::Value gfxValue20;
    uint64_t unk30;
    uint64_t unk38;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString menuName;
    uint64_t unk50;
    uint32_t menuFlags;
    uint32_t unk5c;
    uint32_t unk60;
    uint8_t depthPriority;
    uint64_t unk68;
    ComponentsArray components;
    std::unique_ptr<BSGFxShaderFXTarget> shaderTarget;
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
};

class BSScaleformManager
{
public:
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* root, Scaleform::GFx::Movie::ScaleModeType scaleMode, float scale);
};

extern BSScaleformManager* DAT_1458de410;

namespace BSTGlobalEvent
{
    template <class T>
    class EventSource
    {
    public:
        EventSource(void* killSource);
        uint64_t unk00;
        uint64_t unk08;
        BSTEventSource<T> source;
    };
}

struct GlobalEventHub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t killSource;
};

extern GlobalEventHub* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;
extern uint8_t DAT_145a60e90;
extern BSTGlobalEvent::EventSource<RequestHUDModesEvent>* DAT_145adbc48;
extern uint8_t DAT_145adbc60;

extern BSFixedString DAT_145adb9f0;
extern int DAT_145adb9f8;
extern void* DAT_142bf1b40;

void FUN_140a2ac40(BSTEventSource<HUDModeEvent>* eventSource, BSTEventSink<HUDModeEvent>* sink);
void FUN_141286440(BSTEventSource<RequestHUDModesEvent>* eventSource, const RequestHUDModesEvent& ev);
void FUN_141b41d40(BSFixedString* str, const char* text);
void FUN_142936bcc(void* arg);
void FUN_141b41ed0(BSFixedString* dest, const BSFixedString* src);

class PowerArmorHUDMenu : public GameMenuBase, public BSTEventSink<HUDModeEvent>
{
public:
    PowerArmorHUDMenu(const UIMessage& __formal);
    std::unique_ptr<HUDComponentBase> spPowerArmorCompass;
};

// src: PC_PDB_2019 0x1412799d0
PowerArmorHUDMenu::PowerArmorHUDMenu(const UIMessage& __formal)
    : GameMenuBase()
    , spPowerArmorCompass()
{
    AutoMemContext memCtx(0x42);

    BSTGlobalEvent::EventSource<HUDModeEvent>* hudSource = DAT_145a60e70;
    if (!hudSource)
    {
        hudSource = new (&DAT_145a60e90) BSTGlobalEvent::EventSource<HUDModeEvent>(&DAT_1458cec18->killSource);
        DAT_145a60e70 = hudSource;
    }
    FUN_140a2ac40(&hudSource->source, this);

    int guard = DAT_145adb9f8;
    menuFlags |= 0x80c800;
    if (!(guard & 1))
    {
        DAT_145adb9f8 = guard | 1;
        FUN_141b41d40(&DAT_145adb9f0, "PowerArmorRenderer");
        FUN_142936bcc(&DAT_142bf1b40);
    }
    FUN_141b41ed0(&menuName, &DAT_145adb9f0);
    depthPriority = 5;

    DAT_1458de410->LoadMovie(*reinterpret_cast<IMenu*>(this), uiMovie, "PowerArmorHUDMenu", "root1", Scaleform::GFx::Movie::SM_NoScale, 0.0f);
    BSGFxObject::make_unique_ptr(shaderTarget, gfxValue20);

    BSGFxShaderFXTarget* target = shaderTarget.get();
    const Scaleform::GFx::Value& val = target->val;
    void* mem = MemoryManager::Instance().Allocate(0x568, 0, false);
    PowerArmorHUDCompass* newCompass = 0;
    if (mem)
        newCompass = new (mem) PowerArmorHUDCompass(val, "CompassWidget_mc");
    spPowerArmorCompass = std::unique_ptr<HUDComponentBase>(newCompass);

    components.Add(spPowerArmorCompass.get());

    {
        RequestHUDModesEvent ev(this);
        BSTGlobalEvent::EventSource<RequestHUDModesEvent>* reqSource = DAT_145adbc48;
        if (!reqSource)
        {
            reqSource = new (&DAT_145adbc60) BSTGlobalEvent::EventSource<RequestHUDModesEvent>(&DAT_1458cec18->killSource);
            DAT_145adbc48 = reqSource;
        }
        FUN_141286440(&reqSource->source, ev);
    }
}
}   // namespace f4m_1412799d0
