// src/f4staging/f4blk_140a50000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140a59670
namespace f4m_140a59670 {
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
class HUDEnemyHealthDisplayEvent;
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

// The value of HUDEnemyHealthDisplayEvent: a string and 16 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (one BSFixedString destroyed, 24 bytes before the flag)
struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    uint32_t pad08;
    uint32_t pad0C;
    uint32_t pad10;
    uint32_t pad14;
};
template <>
struct BSTValueEventValue<HUDEnemyHealthDisplayEvent> {
    typedef HUDEnemyHealthDisplayData Type;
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
    // BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_140a631b0(BSTEventSink<Event>* sink);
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
    // BSTValueEventSource<HUDEnemyHealthDisplayEvent>::ClearValue  // src: modding community (Buffout 4 PDB)
    void FUN_140a5c940();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// The global source of value requests for HUDEnemyHealthDisplayEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >* DAT_145a60fe8;

// Stops answering requests and announces that the value is gone.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSource<HUDEnemyHealthDisplayEvent>::~BSTValueEventSource()
{
    if (DAT_145a60fe8) {
        DAT_145a60fe8->source.FUN_140a631b0(this);
    }
    FUN_140a5c940();
}
}   // namespace f4m_140a59670

// @f4 0x140a59760
namespace f4m_140a59760 {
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
class SaveLoadMessageStringEvent
{
public:
	PooledStringB m_first;
	BSFixedString m_second;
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

extern ValueRequestEventSourceLayout* DAT_145a64360;

void FUN_140a634f0(void* a_sinks, void* a_sink);
void FUN_140a5c9c0(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock after the value).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VSaveLoadMessageStringEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through FUN_140a5c9c0, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<SaveLoadMessageStringEvent>::~BSTValueEventSource()
{
	if (DAT_145a64360)
		FUN_140a634f0(&DAT_145a64360->m_sinks, this);
	FUN_140a5c9c0(this);
}
}   // namespace f4m_140a59760

// @f4 0x140a59bb0
namespace f4m_140a59bb0 {
// src: PC_PDB_2019 0x140a59bb0
// CalculateCompassMarkersFunctor::~CalculateCompassMarkersFunctor() (Game/Interface/HUD/HUDDataModel.cpp): frees the
// compass location indices, then the marker arena.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTObjectArenaHeapAlloc)
struct BSTObjectArenaHeapAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Alloc, N>; its destructor is out of line)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    ~BSTObjectArena();

    void* pHead;          // 00
    void** ppTail;        // 08
    void* pCurr;          // 10
    void* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

class HUDMarkerData;

// src: PC_PDB_2019 (CalculateCompassMarkersFunctor)
class CalculateCompassMarkersFunctor
{
public:
    ~CalculateCompassMarkersFunctor();

    BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;   // 00
    BSTArray<unsigned int, BSTArrayHeapAllocator> CompassLocationIndices;       // 38
    unsigned int uiLocationUpdateIndex;                                          // 50
};

CalculateCompassMarkersFunctor::~CalculateCompassMarkersFunctor()
{
}
}   // namespace f4m_140a59bb0

// @f4 0x140a59c40
namespace f4m_140a59c40 {
struct BSFixedString
{
    const char* data;
    ~BSFixedString();
};

class HUDEnemyHealthDisplayEvent
{
public:
    BSFixedString name;
    char pad[16];
};

template <class T>
struct BSTOptional
{
    char storage[sizeof(T)];
    bool hasValue;
    T* GetPtr() { return reinterpret_cast<T*>(storage); }
    ~BSTOptional()
    {
        if (hasValue)
        {
            GetPtr()->~T();
            hasValue = false;
        }
    }
};
class VATSCommandTargetEvent;
class PlayerAutoAimActorEvent;
class PlayerActivatePickRefEvent;
class VATSForcedEnemyHealthPercentEvent;

template <class T> class BSTValueRequestEvent;

template <class T>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& a_event) {}
};

typedef BSTOptional<unsigned int> BSTOptionalHandle;

struct GlobalSource { char pad[0x10]; char source[1]; };

void FUN_140a5c940(void* source);
void FUN_140a631b0(void* source, void* sink);
void FUN_140a63830(void* source, void* sink);
void FUN_140a639d0(void* source, void* sink);
void FUN_140a63d10(void* source, void* sink);
void FUN_140a63eb0(void* source, void* sink);

extern GlobalSource* DAT_145a60fe8;
extern GlobalSource* DAT_145a64320;
extern GlobalSource* DAT_145a64330;
extern GlobalSource* DAT_145a64338;
extern GlobalSource* DAT_145a64348;

template <class T> struct BSTValueEventSink : BSTEventSink<T>
{
    BSTOptional<unsigned int> optionalValue;
    char pad[0x10];
    ~BSTValueEventSink();
};

template <> inline BSTValueEventSink<VATSCommandTargetEvent>::~BSTValueEventSink()
{
    if (DAT_145a64320) FUN_140a63d10(DAT_145a64320->source, this);
}
template <> inline BSTValueEventSink<PlayerAutoAimActorEvent>::~BSTValueEventSink()
{
    if (DAT_145a64330) FUN_140a639d0(DAT_145a64330->source, this);
}
template <> inline BSTValueEventSink<PlayerActivatePickRefEvent>::~BSTValueEventSink()
{
    if (DAT_145a64338) FUN_140a63830(DAT_145a64338->source, this);
}
template <> inline BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::~BSTValueEventSink()
{
    if (DAT_145a64348) FUN_140a63eb0(DAT_145a64348->source, this);
}

template <class T>
struct BSTValueEventSource : BSTEventSink<BSTValueRequestEvent<T> >
{
    BSTOptional<T> optionalValue;
    char pad[0x08];
    ~BSTValueEventSource()
    {
        if (DAT_145a60fe8) FUN_140a631b0(DAT_145a60fe8->source, this);
        FUN_140a5c940(this);
    }
};

struct HUDTargetHealthModel
{
    BSTValueEventSink<VATSCommandTargetEvent> VatsTargetEvent;
    BSTValueEventSink<PlayerAutoAimActorEvent> PlayerAutoAimActor;
    BSTValueEventSink<PlayerActivatePickRefEvent> PlayerActivatePickRef;
    BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> ForcedEnemyHealthPercent;
    char HealthDisplayTimer[24];
    BSTOptionalHandle hCurrentHealthTarget;
    int eCurrentTargetType;
    int padTarget;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;
    ~HUDTargetHealthModel();
};

// src: PC_PDB_2019 0x140a59c40
HUDTargetHealthModel::~HUDTargetHealthModel()
{
}
}   // namespace f4m_140a59c40
