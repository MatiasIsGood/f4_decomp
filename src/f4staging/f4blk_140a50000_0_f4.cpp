// src/f4staging/f4blk_140a50000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140a50ac0
namespace f4m_140a50ac0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019
class HUDModeType {
public:
    BSFixedString value;
};

// src: PC_PDB_2019 0x140a50ac0
template <>
uint32_t BSTArray<HUDModeType, BSTArrayHeapAllocator>::Add(HUDModeType&& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HUDModeType));
    functor.vtable = DAT_142c496c8;
    new (static_cast<HUDModeType*>(data) + index) HUDModeType(value);
    return index;
}
}   // namespace f4m_140a50ac0

// @f4 0x140a50d30
namespace f4m_140a50d30 {
// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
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

struct ColorUpdateEvent;
struct RevertPlayerCharacterEvent;
struct DoBeforeNewOrLoadCompletedEvent;
class SaveLoadMessageTypeEvent;
struct QueueSurvivalBumpDownMessage;

// The source of the ColorUpdateEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<ColorUpdateEvent>* DAT_145a64308;
extern uint64_t DAT_145a644e0[];
__forceinline BSTGlobalEvent::EventSource<ColorUpdateEvent>* GetEventSource(ColorUpdateEvent*)
{
    if (!DAT_145a64308) {
        DAT_145a64308 = new (DAT_145a644e0) BSTGlobalEvent::EventSource<ColorUpdateEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a64308;
}
// The source of the RevertPlayerCharacterEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>* DAT_145a64300;
extern uint64_t DAT_145a64470[];
__forceinline BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>* GetEventSource(RevertPlayerCharacterEvent*)
{
    if (!DAT_145a64300) {
        DAT_145a64300 = new (DAT_145a64470) BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a64300;
}
// The source of the DoBeforeNewOrLoadCompletedEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* DAT_145a642f8;
extern uint64_t DAT_145a64400[];
__forceinline BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* GetEventSource(DoBeforeNewOrLoadCompletedEvent*)
{
    if (!DAT_145a642f8) {
        DAT_145a642f8 = new (DAT_145a64400) BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a642f8;
}
// The source of the SaveLoadMessageTypeEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* DAT_145a642f0;
extern uint64_t DAT_145a64390[];
__forceinline BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* GetEventSource(SaveLoadMessageTypeEvent*)
{
    if (!DAT_145a642f0) {
        DAT_145a642f0 = new (DAT_145a64390) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a642f0;
}
// The source of the QueueSurvivalBumpDownMessage events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* DAT_145a64310;
extern uint64_t DAT_145a64550[];
__forceinline BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* GetEventSource(QueueSurvivalBumpDownMessage*)
{
    if (!DAT_145a64310) {
        DAT_145a64310 = new (DAT_145a64550) BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>(DAT_1458cec18->eventSources);
    }
    return DAT_145a64310;
}

// The singleton base that keeps its instance in a static.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { DAT_145a62f40 = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
    // The instance.  src: reasoned
    static T* DAT_145a62f40;
};

// The save and load message source, BSTValueEventSource<SaveLoadMessageStringEvent> (src: PC_PDB_2019), under the
// name the symbols bind its constructor to.
class EventSource_140a56c90 {
public:
    EventSource_140a56c90();
    uint64_t pad00[5];
};
// The fader menu state sink, BSTValueEventSink<FaderMenuDisplayState> (src: PC_PDB_2019), under the name the symbols
// bind its constructor to.
class BSTValueEventSink_FaderMenuDisplayState {
public:
    BSTValueEventSink_FaderMenuDisplayState();
    uint64_t pad00[5];
};
// A value that may be absent.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
struct BSTOptional {
    BSTOptional() : bHasValue(false) {}
    T value;
    bool bHasValue;
};
// The kinds of save and load message.  src: PC_PDB_2019 (enum name)
enum SaveLoadMessageType {
};

// The game's UI data: colors and the save and load state.  src: PC_PDB_2019 (class name, bases, field names and
// types)
class GameUIModel : public BSTSingletonSDM<GameUIModel>, public BSTEventSink<ColorUpdateEvent>,
    public BSTEventSink<RevertPlayerCharacterEvent>, public BSTEventSink<DoBeforeNewOrLoadCompletedEvent>,
    public BSTEventSink<SaveLoadMessageTypeEvent>, public BSTEventSink<QueueSurvivalBumpDownMessage> {
public:
    // A timer counted down by the UI.  src: PC_PDB_2019 (class name); layout src: reasoned
    class UICountdownTimer {
    public:
        UICountdownTimer() : pCallback(0), pUserData(0), bRunning(false) {}
        void* pCallback;
        void* pUserData;
        bool bRunning;
    };

    // src: PC_PDB_2019 (bound name)
    GameUIModel();
private:
    // src: PC_PDB_2019 (bound name)
    void SetGameColors() const;
public:
    EventSource_140a56c90 SaveLoadMessage;                        // +30
    BSTValueEventSink_FaderMenuDisplayState FaderDisplayState;    // +58
    BSTOptional<SaveLoadMessageType> eSaveLoadMessageType;        // +80
    UICountdownTimer SaveLoadMessageDisplayTimer;                 // +88
    int SurvivalBumpDownMessageDelayCount;                        // +A0
};

// Starts the model and registers it for its five global events, then sets the colors.  src: PC_PDB_2019 0x140a50d30
GameUIModel::GameUIModel() : SurvivalBumpDownMessageDelayCount(0)
{
    GetEventSource(static_cast<SaveLoadMessageTypeEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<SaveLoadMessageTypeEvent>*>(this));
    GetEventSource(static_cast<DoBeforeNewOrLoadCompletedEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*>(this));
    GetEventSource(static_cast<RevertPlayerCharacterEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<RevertPlayerCharacterEvent>*>(this));
    GetEventSource(static_cast<ColorUpdateEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<ColorUpdateEvent>*>(this));
    GetEventSource(static_cast<QueueSurvivalBumpDownMessage*>(0))->source.RegisterSink(static_cast<BSTEventSink<QueueSurvivalBumpDownMessage>*>(this));
    SetGameColors();
}
}   // namespace f4m_140a50d30
