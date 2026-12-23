// src/f4staging/f4blk_140a70000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>
#include <new>
#include "BSTArray.h"

// @f4 0x140a76600
namespace f4m_140a76600 {
class BSFixedString {const char* data;public:~BSFixedString();};
class BGSSoundDescriptorForm;
struct HUDPerkVaultBoyData {
    BSFixedString SwfName;
    const BGSSoundDescriptorForm* pSoundForm;
    bool VATSCritAppliedAnim,VATSCritFilledAnim,DialogueSpeechChallengeAnim;
};
template<class T>class BSTOptional {
    typename std::aligned_storage<sizeof(T),__alignof(T)>::type storage;
    bool initialized;
public:
    ~BSTOptional() {if(initialized){reinterpret_cast<T*>(&storage)->~T();initialized=false;}}
};
template<class T>class BSTValueEvent {BSTOptional<T> OptionalValue;};
class HUDPerkVaultBoySwfDisplayEvent:public BSTValueEvent<HUDPerkVaultBoyData> {};
class ShowingPerkVaultBoyState:public BSTValueEvent<bool> {};
template<class T>class BSTEventSink {public:virtual ~BSTEventSink() {}};
template<class T>class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T>class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* DAT_145a65198;
template<class T>class BSTValueEventSink:public BSTEventSink<T> {
public:
    struct BSTEventValueData {BSTOptional<HUDPerkVaultBoyData> OptionalValue;bool EventReceived;} EventDataStruct;
    BSSpinLock DataLock;
    virtual ~BSTValueEventSink() {if(DAT_145a65198)DAT_145a65198->source.UnregisterSink(this);}
};
template<class T>class BSTValueEventSource {unsigned char storage[16];public:virtual ~BSTValueEventSource();};
struct ApplyColorUpdateEvent;
class BSGFxDisplayObject {unsigned char storage[72];public:virtual ~BSGFxDisplayObject();};
class BSGFxShaderFXTarget:public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {unsigned char storage[88];public:virtual ~BSGFxShaderFXTarget();};
class HUDComponentBase:public BSGFxShaderFXTarget {unsigned char storage[72];public:virtual ~HUDComponentBase();};
class HUDPerkVaultBoy:public HUDComponentBase {
    BSTValueEventSource<ShowingPerkVaultBoyState> HUDShowingVaultBoy;
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
    bool QueueUnloadSwfAfterFadeOut;
public:virtual ~HUDPerkVaultBoy();
};
// src: PC_PDB_2019 0x140a76600
HUDPerkVaultBoy::~HUDPerkVaultBoy() {}
}   // namespace f4m_140a76600

// @f4 0x140a766a0
namespace f4m_140a766a0 {
// src: PC_PDB_2019 0x140a766a0

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    const char* pData;
};

class BGSSoundDescriptorForm;

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abForce);
}

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(const BSFixedString& arString) : pObjectInterface(0), uiType(6) { mValue.pString = arString.QString(); }
            ~Value()
            {
                if (static_cast<bool>((uiType >> 6) & 1))
                    pObjectInterface->ObjectRelease(this, mValue.pData);
            }

            ObjectInterface* pObjectInterface;   // +00
            unsigned int uiType;                 // +08
            union
            {
                const char* pString;
                void* pData;
            } mValue;                            // +10
            void* pDataAux;                      // +18
        };
    }
}

class BSGFxObject
{
public:
    void* pMovieView;
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult);
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (cStorage) T(arOther.QValue());
            bHasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (bHasValue)
            QValue().~T();
    }
    T& QValue() { return *reinterpret_cast<T*>(cStorage); }
    const T& QValue() const { return *reinterpret_cast<const T*>(cStorage); }
    union
    {
        char cStorage[sizeof(T)];
        void* pAlign;
    };
    bool bHasValue;
};

class HUDPerkVaultBoySwfDisplayEvent
{
public:
    BSFixedString sSwfName;                 // +00
    const BGSSoundDescriptorForm* pSound;   // +08
    bool bFlag10;                           // +10
    bool bFlag11;                           // +11
    bool bFlag12;                           // +12
};

class ShowingPerkVaultBoyState;

template <class Event>
class BSTValueEventSink
{
public:
    struct ValueState
    {
        BSTOptional<Event> kOptional;   // +00
        bool bChanged;                  // +20
    };
    virtual ~BSTValueEventSink();
    __forceinline ValueState QValueAndClearChanged()
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        ValueState kResult(kState);
        kState.bChanged = false;
        return kResult;
    }
    ValueState kState;     // +08
    BSSpinLock kLock_;     // +30
};

template <class Event>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();
    __forceinline void SetValue(bool abValue)
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        if (bHasValue) {
            bValue = abValue;
        }
        else {
            bValue = abValue;
            bHasValue = true;
        }
        BroadcastEvent();
    }
    void BroadcastEvent();
    bool bValue;           // +08
    bool bHasValue;        // +09
    BSSpinLock kLock_;     // +0C
};

class HUDComponentBase
{
public:
    virtual ~HUDComponentBase();
    virtual void UpdateDisplayObject();
    bool IsWidgetDisplayEnabled() const;

    BSGFxObject kUIObject;    // +08
    char pad10[0xec - 0x10];
    int iDisplayState;        // +EC
    char padF0[0xf8 - 0xf0];
};

void FUN_140a22cc0(HUDComponentBase* apComponent);   // HUDComponentBase::DisableWidgetDisplay

class HUDPerkVaultBoy : public HUDComponentBase
{
private:
    virtual void UpdateDisplayObject();

    BSTValueEventSource<ShowingPerkVaultBoyState> HUDShowingVaultBoy;      // +F8
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;       // +110
    bool QueueUnloadSwfAfterFadeOut;                                       // +148
};

void HUDPerkVaultBoy::UpdateDisplayObject()
{
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::ValueState currentVBEvent = CurrentPerkVB.QValueAndClearChanged();
    if (currentVBEvent.bChanged && currentVBEvent.kOptional.bHasValue && !currentVBEvent.kOptional.QValue().bFlag11 && !currentVBEvent.kOptional.QValue().bFlag10 && !currentVBEvent.kOptional.QValue().bFlag12) {
        {
            Scaleform::GFx::Value kArg(currentVBEvent.kOptional.QValue().sSwfName);
            kUIObject.Invoke("SWFLoad", 0, &kArg, 1);
        }
        UIUtils::PlayMenuSound(currentVBEvent.kOptional.QValue().pSound, true);
        FUN_140a22cc0(this);
        HUDShowingVaultBoy.SetValue(true);
        QueueUnloadSwfAfterFadeOut = false;
    }
    if (QueueUnloadSwfAfterFadeOut && iDisplayState == 1 && !IsWidgetDisplayEnabled()) {
        QueueUnloadSwfAfterFadeOut = false;
        kUIObject.Invoke("SWFUnload", 0);
        HUDShowingVaultBoy.SetValue(false);
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a766a0

// @f4 0x140a76900
namespace f4m_140a76900 {
namespace Scaleform {
namespace GFx {
namespace FunctionHandler {
struct Params {
    void* pRetVal;
    void* pMovie;
    void* pThis;
    void* pArgsWithThisRef;
    void* pArgs;
    unsigned int ArgCount;
    void* pUserData;
};
} // namespace FunctionHandler
} // namespace GFx
} // namespace Scaleform

class BSFixedString {
public:
    BSFixedString() {}
    BSFixedString(const char* value);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString() {}

    const char* data;
};

struct FixedStringStorage {
    uint64_t raw;
};

struct GFxValueStub {
    uint64_t unk0;
    volatile uint32_t flags;
    uint32_t pad;
    const char* str;
};

struct VaultBoyEvent {
    FixedStringStorage swfName;
    uint64_t value;
    bool b1;
    bool b2;
    bool b3;
    bool padding[5];
    bool valid;
    bool pad1[7];
    bool b4;
    bool pad2[7];

    VaultBoyEvent() {}
};

class HUDPerkVaultBoy;

void FUN_140a22ce0(HUDPerkVaultBoy* self);
void FUN_141b41e60(BSFixedString* self);

class HUDComponentBase {
public:
};

class HUDPerkVaultBoy : public HUDComponentBase {
    void onLastFrame(const Scaleform::GFx::FunctionHandler::Params& arParams);

    char pad0[0x118];
    VaultBoyEvent currentPerkVB;
    BSSpinLock spinLock;
    bool queueUnloadSwfAfterFadeOut;

    friend void f4m_140a76900::FUN_140a22ce0(HUDPerkVaultBoy* self);
};

// src: PC_PDB_2019 0x140a76900
void HUDPerkVaultBoy::onLastFrame(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    const GFxValueStub* arg = static_cast<const GFxValueStub*>(arParams.pArgs);
    const uint32_t shifted = arg->flags >> 6;
    const char* name;
    if (shifted & 1)
        name = *reinterpret_cast<const char* const*>(arg->str);
    else
        name = arg->str;
    FixedStringStorage swfName;
    new (&swfName.raw) BSFixedString(name);

    BSSpinLock* lockPtr = &spinLock;
    lockPtr->Lock();
    VaultBoyEvent* src = &currentPerkVB;
    VaultBoyEvent curPerkSwfEvent;
    curPerkSwfEvent.valid = false;
    if (src->valid)
    {
        new (&curPerkSwfEvent.swfName.raw) BSFixedString(*reinterpret_cast<BSFixedString*>(&src->swfName.raw));
        const uint64_t value = src->value;
        curPerkSwfEvent.valid = true;
        curPerkSwfEvent.value = value;
        curPerkSwfEvent.b1 = src->b1;
        curPerkSwfEvent.b2 = src->b2;
        curPerkSwfEvent.b3 = src->b3;
    }
    curPerkSwfEvent.b4 = src->b4;
    if (lockPtr)
        lockPtr->Unlock();

    if (curPerkSwfEvent.valid)
    {
        if (reinterpret_cast<BSFixedString*>(&curPerkSwfEvent.swfName.raw)->data == reinterpret_cast<BSFixedString*>(&swfName.raw)->data)
        {
            queueUnloadSwfAfterFadeOut = true;
            FUN_140a22ce0(this);
        }
    }
    if (curPerkSwfEvent.valid)
    {
        FUN_141b41e60(reinterpret_cast<BSFixedString*>(&curPerkSwfEvent.swfName.raw));
        curPerkSwfEvent.valid = false;
    }
    FUN_141b41e60(reinterpret_cast<BSFixedString*>(&swfName.raw));
}
}   // namespace f4m_140a76900

// @f4 0x140a76cb0
#pragma push_macro("BSFixedStringCS_140a76cb0")
#pragma push_macro("BSGFxFunctionBase_140a76cb0")
#pragma push_macro("BSTFunction_140a76cb0")
#pragma push_macro("FunctionHandler_140a76cb0")
#pragma push_macro("HUDPerkVaultBoy_140a76cb0")
#pragma push_macro("MemoryManager_140a76cb0")
#pragma push_macro("Params_140a76cb0")
#pragma push_macro("UsesBSGFXFunctionHandler_140a76cb0")
#pragma push_macro("Value_140a76cb0")
namespace f4m_140a76cb0 {
// addr: 0x140a76cb0
// src: Fallout UsesBSGFXFunctionHandler AddFunction for HUDPerkVaultBoy (PC_PDB_2019 0x140a76cb0)

#define MemoryManager_140a76cb0 MemoryManager
#define Value_140a76cb0 Value
#define Params_140a76cb0 Params
#define FunctionHandler_140a76cb0 FunctionHandler
#define BSFixedStringCS_140a76cb0 BSFixedStringCS
#define BSGFxFunctionBase_140a76cb0 BSGFxFunctionBase
#define UsesBSGFXFunctionHandler_140a76cb0 UsesBSGFXFunctionHandler
#define HUDPerkVaultBoy_140a76cb0 HUDPerkVaultBoy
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

class HUDPerkVaultBoyBase_140a76cb0
{
public:
    virtual ~HUDPerkVaultBoyBase_140a76cb0();

    Scaleform::GFx::Value_140a76cb0 value;
    char pad20[0x8];
};

class HUDPerkVaultBoy_140a76cb0 : public HUDPerkVaultBoyBase_140a76cb0, public UsesBSGFXFunctionHandler_140a76cb0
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

template void UsesBSGFXFunctionHandler_140a76cb0::FUN_140a76cb0<HUDPerkVaultBoy_140a76cb0>(HUDPerkVaultBoy_140a76cb0&, void (HUDPerkVaultBoy_140a76cb0::*)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0&);
}   // namespace f4m_140a76cb0
#pragma pop_macro("BSFixedStringCS_140a76cb0")
#pragma pop_macro("BSGFxFunctionBase_140a76cb0")
#pragma pop_macro("BSTFunction_140a76cb0")
#pragma pop_macro("FunctionHandler_140a76cb0")
#pragma pop_macro("HUDPerkVaultBoy_140a76cb0")
#pragma pop_macro("MemoryManager_140a76cb0")
#pragma pop_macro("Params_140a76cb0")
#pragma pop_macro("UsesBSGFXFunctionHandler_140a76cb0")
#pragma pop_macro("Value_140a76cb0")
