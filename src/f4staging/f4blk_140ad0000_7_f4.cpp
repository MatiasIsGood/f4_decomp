// src/f4staging/f4blk_140ad0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140ad71b0
namespace f4m_140ad71b0 {
class BSFixedStringCS { public: ~BSFixedStringCS(); const char* data; };
struct HUDSubtitleDisplayData { BSFixedStringCS SpeakerName,SubtitleText; };
class HUDSubtitleDisplayEvent;
class ShowingLongSubtitleEvent;
class ShowingWideSubtitleEvent;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink() {} };
template<class T> class BSTEventSource { public: void UnregisterSink(BSTEventSink<T>*); };
template<class T> class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    unsigned char valueState[16];
};
struct SubtitleEventHub {
    uint64_t sourceState[2];
    BSTEventSource<HUDSubtitleDisplayEvent> source;
};
extern SubtitleEventHub* DAT_145a66968;
template<class T> struct __declspec(align(8)) OptionalSubtitleValue {
    unsigned char storage[sizeof(T)];
    bool initialized;
    ~OptionalSubtitleValue() {
        if(initialized) {
            reinterpret_cast<T*>(storage)->~T();
            initialized=false;
        }
    }
};
template<class T> class BSTValueEventSink : public BSTEventSink<T> {
public:
    virtual ~BSTValueEventSink() {
        if(DAT_145a66968) DAT_145a66968->source.UnregisterSink(this);
    }
    struct BSTEventValueData {
        OptionalSubtitleValue<HUDSubtitleDisplayData> OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
    unsigned char shaderState[168];
};
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual ~HUDComponentBase();
    unsigned char componentState[72];
};
class __declspec(novtable) HUDSubtitleText : public HUDComponentBase {
public:
    virtual ~HUDSubtitleText();
    BSGFxShaderFXTarget SpeakerName_tf,SubtitleText_tf;
    BSTValueEventSink<HUDSubtitleDisplayEvent> SubtitleDisplayData;
    BSTValueEventSource<ShowingLongSubtitleEvent> ShowingLongSubtitle;
    BSTValueEventSource<ShowingWideSubtitleEvent> ShowingWideSubtitle;
    const unsigned int OriginalFontSize;
    const float OriginalSubtitleWidth,OriginalSubtitleHeight,OriginalSubtitleX;
    bool LongSubtitle,WideSubtitle;
};
// src: PC_PDB_2019 0x140ad71b0
HUDSubtitleText::~HUDSubtitleText() {}

}   // namespace f4m_140ad71b0

// @f4 0x140ad7510
namespace f4m_140ad7510 {
// src: PC_PDB_2019 0x140ad7510
// Game/Interface/HUD/HUDSubtitleText.cpp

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

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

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

// HUDSubtitleDisplayData (named by BSTValueEventSource<HUDSubtitleDisplayEvent>::SetValueIfDifferent, 0x1412b4b20):
// two case-sensitive strings, destroyed from this sink's destructor.  Member names are reasoned.
struct HUDSubtitleDisplayData
{
    BSFixedStringCS strSpeakerName;
    BSFixedStringCS strSubtitleText;
};

class HUDSubtitleDisplayEvent
{
public:
    typedef HUDSubtitleDisplayData ValueType;
};

// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>* DAT_145a66968;

template <>
inline BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>* BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::GetInstance()
{
    return DAT_145a66968;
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

// BSTValueEventSink<HUDSubtitleDisplayEvent>::`scalar deleting destructor'
void* FUN_140ad7510(BSTValueEventSink<HUDSubtitleDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDSubtitleDisplayEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140ad7510
