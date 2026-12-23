// src/f4staging/f4blk_140ab0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140ab6060
namespace f4m_140ab6060 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ab6060(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ab6060

// @f4 0x140ab60b0
namespace f4m_140ab60b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ab60b0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ab60b0

// @f4 0x140ab66a0
namespace f4m_140ab66a0 {
void FUN_1400244d0(BSSpinLock*, uint32_t);
struct SpinGuard {
    BSSpinLock* lock;
    SpinGuard(BSSpinLock& value) : lock(&value) { FUN_1400244d0(lock, 0); }
    ~SpinGuard() {
        if (lock) {
            unsigned count = lock->lockCount;
            long* depth = (long*)&lock->lockCount;
            unsigned remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(depth, remaining, count);
            } else {
                _InterlockedDecrement(depth);
            }
        }
    }
};

template <size_t ValueSize, size_t Gap>
struct EventSlot {
    char value[ValueSize];
    bool changed;
    char state[Gap - 1];
    BSSpinLock lock;
    bool Consume() {
        SpinGuard guard(lock);
        bool previous = changed;
        changed = false;
        return previous;
    }
};

struct HUDRolloverModel {
    char base[0x20];
    char rolloverData[0x288];
    EventSlot<10, 2> pickRef;
    char pickState[0x378 - 0x2bc];
    EventSlot<16, 8> extraData;
    EventSlot<10, 2> hudReinitialized;
    char reinitializeState[4];
    EventSlot<0x48, 8> viewCaster;
    EventSlot<0x20, 8> autoLoadDoor;
    EventSlot<16, 4> commandType;
    char commandState[4];
    EventSlot<16, 4> multiActivate;
    char activateState[4];
    EventSlot<10, 2> companionMenu;
    char companionState[4];
    EventSlot<16, 4> inventory;
    char inventoryState[4];
    EventSlot<10, 2> quickContainer;
    char containerState[4];
    EventSlot<10, 2> suppressed;
    char suppressedState[4];
    EventSlot<10, 2> pipboyActive;
};

struct PipboyLightEvent { bool enabled, hasValue; };
struct GlobalEvents { char base[16]; char sources; };
struct LightSource { char base[16]; char listeners; };
struct PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;
extern GlobalEvents* DAT_1458cec18;
extern LightSource* DAT_145a66340;
extern LightSource DAT_145a663b0;
void FUN_140a903a0(void*);
void FUN_140ab6bc0(HUDRolloverModel*);
void FUN_140ae2110();
bool FUN_140eb93f0(PlayerCharacter*);
LightSource* FUN_140ac3430(LightSource*, void*);
void FUN_140acf270(void*, const PipboyLightEvent&);

// src: HUDRolloverModel and its event sink RTTI, including the Pipboy light event source.
void UpdateRolloverChanges(HUDRolloverModel& hud) {
    bool pick = hud.pickRef.Consume();
    bool door = hud.autoLoadDoor.Consume();
    bool command = hud.commandType.Consume();
    bool view = hud.viewCaster.Consume();
    bool activate = hud.multiActivate.Consume();
    bool companion = hud.companionMenu.Consume();
    bool reinitialized = hud.hudReinitialized.Consume();
    bool inventory = hud.inventory.Consume();
    bool container = hud.quickContainer.Consume();
    bool suppress = hud.suppressed.Consume();
    bool pipboy = hud.pipboyActive.Consume();
    bool changed = pick || door || command || view || activate || companion || reinitialized ||
                   inventory || container || suppress || pipboy;
    if (changed)
        FUN_140a903a0(hud.rolloverData);
    bool extra = hud.extraData.Consume();
    if (changed || extra)
        FUN_140ab6bc0(&hud);
    if (reinitialized) {
        FUN_140ae2110();
        PipboyLightEvent event = { FUN_140eb93f0(DAT_145aa4388), true };
        if (!DAT_145a66340)
            DAT_145a66340 = FUN_140ac3430(&DAT_145a663b0, &DAT_1458cec18->sources);
        FUN_140acf270(&DAT_145a66340->listeners, event);
    }
}
}   // namespace f4m_140ab66a0

// @f4 0x140ab6aa0
namespace f4m_140ab6aa0 {
class InputEvent {
public:
    enum INPUT_EVENT_TYPE {
        kButton,
        kMouseMove,
        kCursorMove,
        kCharacter,
        kThumbstick,
        kDeviceConnect,
        kKinect
    };
    enum HANDLED_RESULT { kUnhandled, kContinueProcessing, kHandled };

    virtual ~InputEvent();

    int eDevice;
    int deviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

class ButtonEvent : public InputEvent {};
class MouseMoveEvent : public InputEvent {};
class CursorMoveEvent : public InputEvent {};
class CharacterEvent : public InputEvent {};
class ThumbstickEvent : public InputEvent {};
class DeviceConnectEvent : public InputEvent {};
class KinectEvent : public InputEvent {};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event);
    virtual void OnKinectEvent(const KinectEvent* event);
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event);
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);
    virtual void OnCharacterEvent(const CharacterEvent* event);
    virtual void OnButtonEvent(const ButtonEvent* event);

protected:
    void ProcessEvent(const InputEvent* event)
    {
        if (inputEventHandlingEnabled && event && event->eHandled != InputEvent::kHandled && ShouldHandleEvent(event)) {
            switch (event->eEventType) {
            case InputEvent::kButton:
                OnButtonEvent(static_cast<const ButtonEvent*>(event));
                break;
            case InputEvent::kCharacter:
                OnCharacterEvent(static_cast<const CharacterEvent*>(event));
                break;
            case InputEvent::kMouseMove:
                OnMouseMoveEvent(static_cast<const MouseMoveEvent*>(event));
                break;
            case InputEvent::kCursorMove:
                OnCursorMoveEvent(static_cast<const CursorMoveEvent*>(event));
                break;
            case InputEvent::kThumbstick:
                OnThumbstickEvent(static_cast<const ThumbstickEvent*>(event));
                break;
            case InputEvent::kDeviceConnect:
                OnDeviceConnectEvent(static_cast<const DeviceConnectEvent*>(event));
                break;
            case InputEvent::kKinect:
                OnKinectEvent(static_cast<const KinectEvent*>(event));
                break;
            }
        }
    }

private:
    bool inputEventHandlingEnabled;
};

struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl : int;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDQuickContainerDataModel {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);
};

class HUDRolloverModel : public BSTEventSink<TESCommandModeEnterEvent>,
                         public BSTEventSink<TESCommandModeExitEvent>,
                         public BSInputEventUser {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);

private:
    HUDQuickContainerDataModel QuickContainerModel;
};

// src: PC_PDB_2019 0x140ab6aa0
void HUDRolloverModel::ProcessInputEventQueue(const InputEvent* apQueueHead)
{
    QuickContainerModel.ProcessInputEventQueue(apQueueHead);
    for (const InputEvent* event = apQueueHead; event; event = event->pNext) {
        BSInputEventUser::ProcessEvent(event);
    }
}
}   // namespace f4m_140ab6aa0
