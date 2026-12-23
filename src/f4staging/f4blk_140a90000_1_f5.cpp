// src/f4staging/f4blk_140a90000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTEventSink.h"
#include <new>
#include <stdlib.h>
#include <type_traits>

// @f4 0x140a911d0
namespace f4m_140a911d0 {
// src: PC_PDB_2019 0x140a911d0 (function name, parameter)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout of the stand-in types; untouched ranges
// are gaps named by their offset)

class CharacterEvent;
class CursorMoveEvent;
class DeviceConnectEvent;
class KinectEvent;
class MouseMoveEvent;
class ThumbstickEvent;
enum INPUT_DEVICE {};
enum INPUT_EVENT_TYPE {};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, members, the constructors, the destructor and the assignment): a private stand-in because
// the shared header leaves these members unresolved
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class InputEvent, HANDLED_RESULT, SetHandled_Continue, layout)
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    void SetHandled_Continue() const { eHandled = HR_HANDLED_CONTINUE; }

    INPUT_DEVICE eDevice;               // 08
    int _DeviceID;                      // 0c
    INPUT_EVENT_TYPE eEventType;        // 10
    InputEvent* pNext;                  // 18
    unsigned int uiTimeCode;            // 20
    mutable HANDLED_RESULT eHandled;    // 24
};

// src: PDB 1.10.155 (class IDEvent, layout)
class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent;         // 28
    int iIDCode;                        // 30
    bool bDisabled;                     // 34
};

// src: PDB 1.10.155 (class ButtonEvent, QJustPressed, QReleased, QHeldDown, layout)
class ButtonEvent : public IDEvent
{
public:
    bool QJustPressed() const { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
    bool QReleased(float afTime) const { return fValue == 0.0f && afTime <= fHeldDownSecs; }
    bool QHeldDown(float afTime) const { return fValue != 0.0f && afTime <= fHeldDownSecs; }
    float QHeldDownSecs() const { return fHeldDownSecs; }

    float fValue;                       // 38
    float fHeldDownSecs;                // 3c
};

// src: PDB 1.10.155 (class, the member at 0xce8 and its enumeration)
class PlayerCharacter
{
public:
    enum GrabbingType
    {
        GRAB_NONE = 0,
        GRAB_NORMAL = 1,
        GRAB_TELEKINESIS = 2
    };

    uint8_t unknown000[0xce8];
    GrabbingType eGrabType;             // ce8
};

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& arValue) : hasValue(false)
    {
        new (&AlignedBuffer) T(arValue);
        hasValue = true;
    }

    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    void SetValue(T&& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    void ClearValue()
    {
        if (hasValue) DestructValue();
    }

    void DestructValue()
    {
        QValue().~T();
        hasValue = false;
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;                                 // 04
};

// src: PDB 1.10.155 (class template over its event: the sink arrays' size and Notify)
template <class TEvent>
class BSTEventSource
{
public:
    // src: PC_PDB_2019 0x140aa34e0 (Notify over QuickContainerStateRequiresUpdate)
    void Notify(const TEvent& arEvent);

    uint64_t unknown000[0xb];
};

// src: PDB 1.10.155 (class template over its value: the optional member and its constructors)
template <class T>
class BSTValueEvent
{
public:
    BSTValueEvent() {}
    BSTValueEvent(const bool& abValue) : OptionalValue(abValue) {}

    BSTOptional<T> OptionalValue;       // 00
};

// src: PDB 1.10.155 (class, the value-event base, the default constructor)
class QuickContainerStateRequiresUpdate : public BSTValueEvent<bool>
{
public:
    QuickContainerStateRequiresUpdate() : BSTValueEvent<bool>(true) {}
};

// src: PDB 1.10.155 (struct BSTSingletonSDMOpStaticBuffer: the static-buffer operation the singleton is parameterised on)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct BSTSDMTraits: the singleton's type and its operation)
template <class T, class TOperation>
struct BSTSDMTraits
{
    typedef T Type;
    typedef TOperation Operation;
};

// src: PDB 1.10.155 (struct BSTSingletonSDMBase: the traits base and the private operation base)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::Operation
{
};

// src: PDB 1.10.155 (struct BSTSingletonSDM: the singleton base, its lazy construction InitSDM and its instance accessor
// QInstance; their bodies for the one instance this text uses follow the externs)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
    template <class TArg>
    static void InitSDM(TArg arArg);

    static T& QInstance();
};

// src: PDB 1.10.155 (class, the nested KillSDMEventSource and EventSource, member EventSourceSDMKiller; the size, 0x68)
class BSTGlobalEvent
{
public:
    struct KillSDMEvent
    {
    };

    class KillSDMEventSource : public BSTEventSource<KillSDMEvent>
    {
    };

    uint8_t unknown000[0x10];
    KillSDMEventSource EventSourceSDMKiller;  // 10

    template <class TEvent>
    class EventSource : public BSTSingletonSDM<EventSource<TEvent>, BSTSingletonSDMOpStaticBuffer>,
                        public BSTEventSink<KillSDMEvent>,
                        public BSTEventSource<TEvent>
    {
    public:
        // src: PDB 1.10.155 (the constructor and its parameter)
        EventSource(KillSDMEventSource* apKiller);
    };
};

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>* DAT_145a65b10;
extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate> DAT_145a65bc0;

// src: PDB 1.10.155 0x140a98e10 (InitSDM over the global event's killer source); the lazy source's pointer and its static
// storage are read through their placeholders here, because the checker binds only placeholders
template <>
template <>
inline void BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource*>(BSTGlobalEvent::KillSDMEventSource* apKiller)
{
    if (!DAT_145a65b10)
        DAT_145a65b10 = new (&DAT_145a65bc0) BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>(apKiller);
}

// src: PDB 1.10.155 0x140aa4550 (QInstance)
template <>
inline BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>& BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>, BSTSingletonSDMOpStaticBuffer>::QInstance()
{
    return *DAT_145a65b10;
}

// src: PDB 1.10.155 (class template, the dereference)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// a .data global with no name in the shared map: the player (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// src: PDB 1.10.155 (class, OtherEventEnabled with its parameter)
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned int auiOtherEventFlags) const;
};

// the singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised static pinstanceS of the singleton base (src: PDB 1.10.155), which the game
// reads where the code calls QInstance()
extern BSInputEnableManager* DAT_1458d0780;

// src: PDB 1.10.155 (class, the nested enumeration and OnButtonRelease with its parameter)
class MultiActivateManager
{
public:
    enum BUTTON_INDEX
    {
        BTN_A = 0,
        BTN_B = 1,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X = 2,
        BTN_Y = 3,
        BTN_COUNT = 4
    };

    void OnButtonRelease(BUTTON_INDEX aeButton);
};

extern MultiActivateManager* DAT_145a65b00;

// src: PDB 1.10.155 (class BSInputEventUser: vtable slots and member)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent*);
    virtual void HandleEvent(const ButtonEvent*);
    virtual void HandleEvent(const CharacterEvent*);
    virtual void HandleEvent(const MouseMoveEvent*);
    virtual void HandleEvent(const CursorMoveEvent*);
    virtual void HandleEvent(const ThumbstickEvent*);
    virtual void HandleEvent(const DeviceConnectEvent*);
    virtual void HandleEvent(const KinectEvent*);

    bool InputEventHandlingEnabled;             // 08
};

// src: PDB 1.10.155 (class, members, the methods the code calls; the size, 0x288)
class HUDQuickContainerDataModel : public BSInputEventUser
{
public:
    uint8_t unknown010[0x258];
    BSTOptional<float> LastRepeatTime;          // 268
    uint8_t unknown270[0x11];
    bool ReceivedActivatePress;                 // 281

private:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    inline float GetHoldDownTime() const;
    void OnActivate();
    void OnTransfer();
    void NavigateUp();
    void NavigateDown();
};

// The placeholders of the two event-name accessors' function-local statics: each static BSFixedString, its guard
// word and the game's thunk that destroys it at exit (src: PDB 1.10.155; no map names).
extern BSFixedString DAT_145a65ae0;
extern uint32_t DAT_145a65ae8;
void FUN_142bcab60();
extern BSFixedString DAT_145a65ac0;
extern uint32_t DAT_145a65ac8;
void FUN_142bcab90();

namespace UserEvents
{
    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PC_PDB_2019 0x140aa4740 (QQCTakeItem)
    inline const BSFixedString& QQCTakeItem()
    {
        if ((DAT_145a65ae8 & 1) == 0)
        {
            DAT_145a65ae8 |= 1;
            new (&DAT_145a65ae0) BSFixedString("QCTakeItem");
            atexit(FUN_142bcab60);
        }
        return DAT_145a65ae0;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PC_PDB_2019 0x140aa4860 (QQuickContainerUp)
    inline const BSFixedString& QQuickContainerUp()
    {
        if ((DAT_145a65ac8 & 1) == 0)
        {
            DAT_145a65ac8 |= 1;
            new (&DAT_145a65ac0) BSFixedString("QuickContainerUp");
            atexit(FUN_142bcab90);
        }
        return DAT_145a65ac0;
    }

    // src: PC_PDB_2019 0x140aa47a0 (QQuickContainerDown)
    const BSFixedString& QQuickContainerDown();

    // src: PC_PDB_2019 0x140aa46e0 (QQCOpenTransferMenu)
    const BSFixedString& QQCOpenTransferMenu();

    // src: PC_PDB_2019 0x140aa4800 (QQuickContainerPerk)
    const BSFixedString& QQuickContainerPerk();
}

// .rdata float with no name in the shared map (0.05 in the executable)
extern const float DAT_143809420;

// src: PDB 1.10.155 0x140a91a10 (GetHoldDownTime)
inline float HUDQuickContainerDataModel::GetHoldDownTime() const
{
    return LastRepeatTime.QHasValue() ? DAT_143809420 + LastRepeatTime.QValue() : 0.3f;
}

// src: PC_PDB_2019 0x140a911d0
void HUDQuickContainerDataModel::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->QUserEvent() == UserEvents::QQCTakeItem())
    {
        if (DAT_145aa4388->eGrabType != PlayerCharacter::GRAB_NONE)
        {
            ReceivedActivatePress = false;
            apEvent->SetHandled_Continue();
            return;
        }

        if (apEvent->QJustPressed())
        {
            ReceivedActivatePress = true;
            apEvent->SetHandled_Continue();
            return;
        }

        if (ReceivedActivatePress && apEvent->QReleased(0.0f))
        {
            if (DAT_1458d0780->OtherEventEnabled(2)) OnActivate();
            ReceivedActivatePress = false;
            apEvent->SetHandled_Continue();
            return;
        }

        return;
    }
    else if (apEvent->QUserEvent() == UserEvents::QQuickContainerUp())
    {
        if (apEvent->QJustPressed())
        {
            LastRepeatTime.ClearValue();
        }
        else if (apEvent->QHeldDown(GetHoldDownTime()))
        {
            NavigateUp();
            LastRepeatTime.SetValue(apEvent->QHeldDownSecs());
        }
        else if (apEvent->QReleased(0.0f))
        {
            if (!LastRepeatTime.QHasValue()) NavigateUp();
            LastRepeatTime.ClearValue();
        }

        apEvent->SetHandled_Continue();
        return;
    }
    else if (apEvent->QUserEvent() == UserEvents::QQuickContainerDown())
    {
        if (apEvent->QJustPressed()) LastRepeatTime.ClearValue();

        if (apEvent->QHeldDown(GetHoldDownTime()))
        {
            NavigateDown();
            LastRepeatTime.SetValue(apEvent->QHeldDownSecs());
        }
        else if (apEvent->QReleased(0.0f))
        {
            if (!LastRepeatTime.QHasValue()) NavigateDown();
            LastRepeatTime.ClearValue();
        }

        apEvent->SetHandled_Continue();
        return;
    }
    else if (apEvent->QUserEvent() == UserEvents::QQCOpenTransferMenu())
    {
        if (apEvent->QReleased(0.0f)) OnTransfer();

        apEvent->SetHandled_Continue();
        return;
    }
    else if (apEvent->QUserEvent() == UserEvents::QQuickContainerPerk())
    {
        if (apEvent->QReleased(0.0f))
        {
            DAT_145a65b00->OnButtonRelease(MultiActivateManager::BTN_SECONDARYACTIVATE);

            // Q14: the event Notify is sent, kept for the bytes (the PDB lists no such local)
            QuickContainerStateRequiresUpdate requiresUpdate;
            if (!DAT_145a65b10)
                BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>, BSTSingletonSDMOpStaticBuffer>::InitSDM(&DAT_1458cec18->EventSourceSDMKiller);
            BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>, BSTSingletonSDMOpStaticBuffer>::QInstance().Notify(requiresUpdate);
        }

        apEvent->SetHandled_Continue();
        return;
    }
}
}   // namespace f4m_140a911d0
