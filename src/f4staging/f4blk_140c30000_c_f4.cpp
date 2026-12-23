// src/f4staging/f4blk_140c30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140c3c740
namespace f4m_140c3c740 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// An event source; only its lock and sink array are modelled.  src: RTTI (BSTEventSource)
template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* apSink);
    void UnregisterSink(BSTEventSink<T>* apSink);

    BSSpinLock SourceLock;
    BSTArrayHeapAllocator SinksAllocator;
    BSTArrayBase Sinks;
};

// The empty singleton base.  src: PC_PDB_2019 (BSTSingletonSDM)
template <class T, class Storage>
struct BSTSingletonSDM {
    uint8_t unk00;
};
struct BSTSingletonSDMOpStaticBuffer;

// Sent when the player is updated.  src: RTTI (PlayerUpdateEvent)
struct PlayerUpdateEvent;

// The owner of the global event sources.  src: PC_PDB_2019 (BSTGlobalEvent)
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer> {
public:
    // Sent to the global event sources when they are to be destroyed.  src: PC_PDB_2019 (BSTGlobalEvent::KillSDMEvent)
    struct KillSDMEvent;

    // The source of the kill events.  src: PC_PDB_2019 (BSTGlobalEvent::KillSDMEventSource)
    class KillSDMEventSource {
    public:
        uint64_t unk00;
    };

    // A global source of one event type.  src: PC_PDB_2019 (BSTGlobalEvent::EventSource<PlayerUpdateEvent>)
    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T>, BSTSingletonSDMOpStaticBuffer> {
    public:
        EventSource(KillSDMEventSource* apKillSource);

        virtual BSEventNotifyControl ProcessEvent(const KillSDMEvent& arEvent, BSTEventSource<KillSDMEvent>* source);

        BSTEventSource<T> Source;
    };

    virtual ~BSTGlobalEvent();

    KillSDMEventSource EventSourceSDMKiller;
};

// The global event owner.
extern BSTGlobalEvent* DAT_1458cec18;

// The global PlayerUpdateEvent source, once it is made, and the static buffer it is made in.
extern BSTGlobalEvent::EventSource<PlayerUpdateEvent>* DAT_145a697b0;
extern unsigned char DAT_145a697c0[];

// The global PlayerUpdateEvent source, made on first use.
inline BSTGlobalEvent::EventSource<PlayerUpdateEvent>* Unknown140c3c740GetPlayerUpdateSource()
{
    if (!DAT_145a697b0) {
        DAT_145a697b0 = new (DAT_145a697c0) BSTGlobalEvent::EventSource<PlayerUpdateEvent>(&DAT_1458cec18->EventSourceSDMKiller);
    }
    return DAT_145a697b0;
}

// Adds a sink to the global PlayerUpdateEvent source, making the source first if needed.
inline void Unknown140c3c740RegisterSink(BSTEventSink<PlayerUpdateEvent>* apSink)
{
    Unknown140c3c740GetPlayerUpdateSource()->Source.RegisterSink(apSink);
}

// Removes a sink from the global PlayerUpdateEvent source, if the source exists.
inline void Unknown140c3c740UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink)
{
    if (DAT_145a697b0) {
        DAT_145a697b0->Source.UnregisterSink(apSink);
    }
}

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {
struct Event;
}
struct PerkPointIncreaseEvent;
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    // Lock and unlock the group's data.  src: PC_PDB_2019 0x140c05110, 0x140c05130
    void FUN_140c05110();
    void FUN_140c05130();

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
};

// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData); only the sinks up to this one are modelled
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*);

private:
    bool UpdateHPGain();
};

// Updates the health gain; while the player gains health the data group listens to the player updates.
// src: PC_PDB_2019 0x140c3c740
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*)
{
    FUN_140c05110();
    if (UpdateHPGain()) {
        Unknown140c3c740RegisterSink(this);
    } else {
        Unknown140c3c740UnregisterSink(this);
    }
    FUN_140c05130();
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c3c740
