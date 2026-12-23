// src/f4staging/f4blk_140a40000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a43100
namespace f4m_140a43100 {
// src: PC_PDB_2019 0x140a43100
// Game/Interface/HUD/HUDMessages.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            reinterpret_cast<T*>(auiStorage)->~T();
            bHasValue = false;
        }
    }

    unsigned __int64 auiStorage[(sizeof(T) + 7) / 8];  // a T, constructed only while bHasValue is set
    bool bHasValue;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// From BSTValueEventSource<HUDMessageDisplayDataEvent>::SetValue(const ShowHUDMessageEvent&) (0x140a4d8b0) and the
// optional's copy (0x140a478c0): two strings and three bytes.  Member names are reasoned.
struct ShowHUDMessageEvent
{
    BSFixedString strMessage;
    BSFixedString strSound;
    bool bThrottle;
    bool bWarning;
    bool bAlwaysShow;
};

class HUDMessageDisplayDataEvent
{
public:
    typedef ShowHUDMessageEvent ValueType;
};

// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>* DAT_145a61b90;

template <>
inline BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>* BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::GetInstance()
{
    return DAT_145a61b90;
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> optValue;
        bool bEventReceived;
    };

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<Event>(this); }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// BSTValueEventSink<HUDMessageDisplayDataEvent>::`scalar deleting destructor'
void* FUN_140a43100(BSTValueEventSink<HUDMessageDisplayDataEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDMessageDisplayDataEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140a43100

// @f4 0x140a431b0
namespace f4m_140a431b0 {
// src: PC_PDB_2019 0x140a431b0
// Game/Interface/HUD/HUDMessages.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            reinterpret_cast<T*>(auiStorage)->~T();
            bHasValue = false;
        }
    }

    unsigned __int64 auiStorage[(sizeof(T) + 7) / 8];  // a T, constructed only while bHasValue is set
    bool bHasValue;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// The value type, from BSTValueEventSource<HUDQuestVaultBoySwfName>::SetValue(const BSFixedString&) (0x140a74fd0).
class HUDQuestVaultBoySwfName
{
public:
    typedef BSFixedString ValueType;
};

// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>* DAT_145a61b80;

template <>
inline BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>* BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>::GetInstance()
{
    return DAT_145a61b80;
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> optValue;
        bool bEventReceived;
    };

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<Event>(this); }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// BSTValueEventSink<HUDQuestVaultBoySwfName>::`scalar deleting destructor'
void* FUN_140a431b0(BSTValueEventSink<HUDQuestVaultBoySwfName>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140a431b0
