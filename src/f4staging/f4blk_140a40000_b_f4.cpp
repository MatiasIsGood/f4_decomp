// src/f4staging/f4blk_140a40000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a4b670
namespace f4m_140a4b670 {
// src: PC_PDB_2019 0x140a4b670
// BSTObjectArena<ThrottleMessageData>::Add (by rvalue): reserves a slot, constructs the element into it from the
// given one and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

struct ThrottleMessageData
{
    BSFixedString message;
    unsigned int data[3];
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x30];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Add(ThrottleMessageData&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) ThrottleMessageData(static_cast<ThrottleMessageData&&>(amValue));
    return uiSize - 1;
}
}   // namespace f4m_140a4b670

// @f4 0x140a4b750
namespace f4m_140a4b750 {
// src: symbol map (BSFixedString copy constructor and destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

// Message built from two strings and three flag bytes; the strings are live only when it was filled in.
struct Message_140a4b750 {
    Message_140a4b750() : valid(false) {}
    ~Message_140a4b750()
    {
        if (valid) {
            reinterpret_cast<BSFixedString*>(&second)->~BSFixedString();
            reinterpret_cast<BSFixedString*>(&first)->~BSFixedString();
        }
    }

    const char* first;
    const char* second;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t unk14;
    bool valid;
};

struct Object_140a4b750 {
    uint8_t unk00[0x10];
    uint8_t sink[8];
};

// The object this function runs on.
struct Owner_140a4b750 {
    uint32_t unk00;
    uint32_t unk04;
    BSFixedString first;
    BSFixedString second;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint8_t unk1b;
    uint32_t unk1c;
    bool enabled;
    uint8_t unk21[7];
    BSSpinLock lock;
};

void FUN_140a4c5a0(void* sink, Message_140a4b750* message);
Object_140a4b750* FUN_140a41480(void* storage, void* context);

extern uint8_t DAT_145a61df0;
extern uint8_t* DAT_1458cec18;
extern Object_140a4b750* DAT_145a61b90;

void FUN_140a4b750(Owner_140a4b750* self)
{
    BSSpinLock* held = &self->lock;
    held->Lock(0);

    if (self->enabled) {
        Message_140a4b750 message;
        new (reinterpret_cast<BSFixedString*>(&message.first)) BSFixedString(self->first);
        new (reinterpret_cast<BSFixedString*>(&message.second)) BSFixedString(self->second);
        message.flag0 = self->flag0;
        message.valid = true;
        message.flag1 = self->flag1;
        message.flag2 = self->flag2;
        Object_140a4b750* source = DAT_145a61b90;
        if (source == 0) {
            source = FUN_140a41480(&DAT_145a61df0, DAT_1458cec18 + 0x10);
            DAT_145a61b90 = source;
        }
        FUN_140a4c5a0(source->sink, &message);
    } else {
        Message_140a4b750 message;
        Object_140a4b750* source = DAT_145a61b90;
        if (source == 0) {
            source = FUN_140a41480(&DAT_145a61df0, DAT_1458cec18 + 0x10);
            DAT_145a61b90 = source;
        }
        FUN_140a4c5a0(source->sink, &message);
    }

    if (held != 0)
        held->Unlock();
}
}   // namespace f4m_140a4b750

// @f4 0x140a4b8f0
namespace f4m_140a4b8f0 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a4b8f0 {
    BSFixedString first;
    BSFixedString second;
    uint64_t payload[1];
};

struct QueuePage_140a4b8f0 {
    QueueElem_140a4b8f0 items[8];
    QueuePage_140a4b8f0* next;
};

struct PagedQueue_140a4b8f0 {
    QueuePage_140a4b8f0* headPage;
    QueuePage_140a4b8f0** tailNextPtr;
    QueuePage_140a4b8f0* tailPage;
    QueuePage_140a4b8f0* freePages;
    QueueElem_140a4b8f0* writePtr;
    QueueElem_140a4b8f0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140a4b8f0* queue, QueuePage_140a4b8f0* page);

inline void PagedQueue_140a4b8f0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a4b8f0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear dual-BSFixedString paged queue entries and optionally release page pool)
void ClearPagedQueue_140a4b8f0(PagedQueue_140a4b8f0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a4b8f0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a4b8f0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a4b8f0

// @f4 0x140a4bc30
namespace f4m_140a4bc30 {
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
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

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
class HUDMessageDisplayDataEvent;
template <class Event>
struct BSTValueRequestEvent;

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

// The value of HUDMessageDisplayDataEvent: two strings and 8 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (two BSFixedString destroyed, 24 bytes before the flag)
struct ShowHUDMessageEvent {
    BSFixedString first;
    BSFixedString second;
    uint32_t pad10;
    uint32_t pad14;
};
template <>
struct BSTValueEventValue<HUDMessageDisplayDataEvent> {
    typedef ShowHUDMessageEvent Type;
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
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<HUDMessageDisplayDataEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void FUN_140a4b750();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDMessageDisplayDataEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    FUN_140a4b750();
}
}   // namespace f4m_140a4bc30
