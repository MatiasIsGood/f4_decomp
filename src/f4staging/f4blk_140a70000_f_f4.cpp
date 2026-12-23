// src/f4staging/f4blk_140a70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>

// @f4 0x140a7fc80
namespace f4m_140a7fc80 {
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

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 BGSSoundDescriptorForm
class BGSSoundDescriptorForm;

// What the perk Vault Boy shows.  src: PC_PDB_2019 HUDPerkVaultBoyData
struct HUDPerkVaultBoyData {
    BSFixedString SwfName;
    const BGSSoundDescriptorForm* pSoundForm;
    bool VATSCritAppliedAnim;
    bool VATSCritFilledAnim;
    bool DialogueSpeechChallengeAnim;
};

// An optional value in aligned storage.  src: PC_PDB_2019 BSTOptional<HUDPerkVaultBoyData> (layout);
// f4decomp_symbols.json (BSTOptional::Create, BSTOptional::DestructValue)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& aValue) : hasValue(false) { Create(aValue); }
    ~BSTOptional() { DestructValue(); }

    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }

private:
    void Create(const T& aValue)
    {
        new (&AlignedBuffer) T(aValue);
        hasValue = true;
    }
    void DestructValue()
    {
        if (hasValue) {
            Value().~T();
        }
    }

public:
    std::_Align_type<double, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

// An event that carries an optional value.  src: PC_PDB_2019 BSTValueEvent<HUDPerkVaultBoyData>
template <class T>
class BSTValueEvent {
public:
    BSTValueEvent() {}
    BSTValueEvent(const T& aValue) : OptionalValue(aValue) {}

    BSTOptional<T> OptionalValue;
};

// Sent to show a perk Vault Boy animation.  src: PC_PDB_2019 HUDPerkVaultBoySwfDisplayEvent
class HUDPerkVaultBoySwfDisplayEvent : public BSTValueEvent<HUDPerkVaultBoyData> {
public:
    HUDPerkVaultBoySwfDisplayEvent() {}
    HUDPerkVaultBoySwfDisplayEvent(const HUDPerkVaultBoyData& aValue) : BSTValueEvent<HUDPerkVaultBoyData>(aValue) {}
};

// Asks a value event source to send its current value to one sink.  src: PC_PDB_2019 BSTValueRequestEvent
template <class T>
class BSTValueRequestEvent {
public:
    BSTEventSink<T>& rValueEventSink;
};

// The source of the perk Vault Boy's value.  src: PC_PDB_2019 (BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>)
class Unknown140a7fc80ValueEventSource : public BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > {
public:
    // ProcessEvent.  src: PC_PDB_2019 0x140a7fc80
    BSEventNotifyControl FUN_140a7fc80(const BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >*);

    BSTOptional<HUDPerkVaultBoyData> OptionalValue;
    BSSpinLock DataLock;
};

// Sends the current value, or none, to the sink that asked for it.
// src: PC_PDB_2019 0x140a7fc80
BSEventNotifyControl Unknown140a7fc80ValueEventSource::FUN_140a7fc80(const BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >*)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>& rSink = arEvent.rValueEventSink;
    if (OptionalValue.hasValue) {
        rSink.ProcessEvent(HUDPerkVaultBoySwfDisplayEvent(OptionalValue.Value()), nullptr);
    } else {
        rSink.ProcessEvent(HUDPerkVaultBoySwfDisplayEvent(), nullptr);
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140a7fc80
