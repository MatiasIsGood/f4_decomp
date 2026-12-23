// src/f4staging/f4blk_140a60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140a6d510
namespace f4m_140a6d510 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

void FUN_141b427e0(void* a_string);

// The other one-pointer string kind the value holds; its destructor is the routine at 0x141b427e0.
struct PooledStringB
{
	~PooledStringB() { FUN_141b427e0(this); }

	const char* m_data;
};

// The value this source holds: two one-pointer strings (layout from this destructor).
class HUDNotificationDisplayEvent
{
public:
	PooledStringB m_first;
	PooledStringB m_second;
};

template <class T>
class BSTValueRequestEvent
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};

// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	~BSTOptional() { Reset(); }

	void Reset()
	{
		if (m_hasValue)
		{
			reinterpret_cast<T*>(m_storage)->~T();
			m_hasValue = false;
		}
	}

	__declspec(align(8)) char m_storage[sizeof(T)];
	bool m_hasValue;
};

// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* DAT_145a64c08;

void FUN_140a756a0(void* a_sinks, void* a_sink);
void FUN_140a70360(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock after the value).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDNotificationDisplayEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through FUN_140a70360, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDNotificationDisplayEvent>::~BSTValueEventSource()
{
	if (DAT_145a64c08)
		FUN_140a756a0(&DAT_145a64c08->m_sinks, this);
	FUN_140a70360(this);
}
}   // namespace f4m_140a6d510

// @f4 0x140a6d580
namespace f4m_140a6d580 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { Reset(); }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDObjectiveDisplayEvent;
template <class Event>
class BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return FUN_141b41ed0(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& FUN_141b41ed0(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { FUN_141b42770(other); }
    ~BSFixedStringCS() { FUN_141b427e0(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return FUN_141b42850(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& FUN_141b42850(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void FUN_141b42770(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void FUN_141b427e0();

    void* data;
};

namespace nsHUDTypes {
// The value of HUDObjectiveDisplayEvent: a string and 8 bytes of plain data.  src: modding community (Buffout 4 PDB,
// name); layout src: reasoned (one BSFixedStringCS destroyed, 16 bytes before the flag)
struct ObjectiveData {
    BSFixedStringCS text;
    uint32_t pad08;
    uint32_t pad0C;
};
}
template <>
struct BSTValueEventValue<HUDObjectiveDisplayEvent> {
    typedef nsHUDTypes::ObjectiveData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent>>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_140a75840(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
class BSTValueRequestEvent {
public:
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    ~BSTValueEventSource();
    // BSTValueEventSource<HUDObjectiveDisplayEvent>::ClearValue  // src: modding community (Buffout 4 PDB)
    void FUN_140a703f0();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// The global source of value requests for HUDObjectiveDisplayEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDObjectiveDisplayEvent> >* DAT_145a64c00;

// Stops answering requests and announces that the value is gone.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSource<HUDObjectiveDisplayEvent>::~BSTValueEventSource()
{
    if (DAT_145a64c00) {
        DAT_145a64c00->source.FUN_140a75840(this);
    }
    FUN_140a703f0();
}
}   // namespace f4m_140a6d580

// @f4 0x140a6da70
namespace f4m_140a6da70 {
// src: PC_PDB_2019 0x140a6da70

class TESQuest;

// An array's destructor is not declared by the shared header yet.
void FUN_141b10fc0(void* arrayBase);
void FUN_141b11250(void* arrayAllocator);

// A reference-counted string the game keeps in a fixed-string cache.
class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;                    // 0x00
};

// A fixed string whose text carries its code page in a tag.
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    void* pData;                    // 0x00
};

// The experience change a notification may carry.
struct XPChangeData
{
    uint32_t amount;                // 0x00
    float    delay;                 // 0x04
    float    duration;              // 0x08
    bool     showMeter;             // 0x0C
};

// A value that remembers whether it currently holds one.
template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (m_present)
        {
            m_value.~T();
            m_present = false;
        }
    }

    T    m_value;                   // 0x00
    bool m_present;                 // sizeof(T)
};

// Three 64-bit tick counts.
struct CountdownTimer
{
    int64_t duration;               // 0x00
    int64_t accumulatedTicks;       // 0x08
    int64_t startTick;              // 0x10
};

namespace nsHUDTypes
{

// One objective line of a notification.
struct ObjectiveData
{
    BSFixedStringCS text;           // 0x00
    uint32_t        index;          // 0x08
    uint32_t        state;          // 0x0C
};

// An array that owns the heap block its allocator hands out.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            T* pItem = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
            {
                pItem[i].~T();
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
        FUN_141b11250(static_cast<Alloc*>(this));
    }
};

class NotificationInfo
{
public:
    ~NotificationInfo();

    BSFixedStringCS Title;                                      // 0x00
    BSFixedStringCS Prefix;                                     // 0x08
    BSFixedString   strSoundName;                               // 0x10
    BSTArray<ObjectiveData, BSTArrayHeapAllocator> ObjectivesA; // 0x18
    BSFixedString   MessageType;                                // 0x30
    TESQuest*       pQuest;                                     // 0x38
    CountdownTimer  WaitTime;                                   // 0x40
    BSTOptional<XPChangeData> XPChange;                         // 0x58
};

NotificationInfo::~NotificationInfo()
{
}

}
}   // namespace f4m_140a6da70
