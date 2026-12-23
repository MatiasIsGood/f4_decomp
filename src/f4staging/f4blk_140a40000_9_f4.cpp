// src/f4staging/f4blk_140a40000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140a49090
namespace f4m_140a49090 {
// src: PC_PDB_2019 0x140a49090

enum BSEventNotifyControl {
    kBSEventNotifyContinue = 0,
    kBSEventNotifyStop = 1
};

class BSFixedString {
public:
    unsigned int QLength() const;
    ~BSFixedString();

    const char* data;
};

template <class T>
class BSTEventSource {};

struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

struct ThrottleMessageData {
    ThrottleMessageData(BSFixedString const& text);

    BSFixedString text;
    unsigned char rest[24];
};

struct BSTObjectArenaHeapAlloc {};

template <class T, class Alloc, unsigned int Capacity>
struct BSTObjectArena {
    unsigned int Add(T&& item);
    unsigned int Add(T const& item);

    unsigned char storage[56];
};

class HUDMessagesModel;

struct HUDModelView {
    unsigned char padding[0xb8];
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    BSSpinLock ThrottleArenaLock;
    BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> QueuedMessagesA;
    BSSpinLock QueuedMessagesLock;
};

class HUDMessagesModel {
    friend BSEventNotifyControl FUN_140a49090(HUDModelView* pThis, ShowHUDMessageEvent const& arEvent, BSTEventSource<ShowHUDMessageEvent>* apSource);

    bool IsThrottled(BSFixedString const& text) const;
};

extern bool DAT_1437664c8;

BSEventNotifyControl FUN_140a49090(HUDModelView* pThis, ShowHUDMessageEvent const& arEvent, BSTEventSource<ShowHUDMessageEvent>* apSource)
{
    BSEventNotifyControl result = kBSEventNotifyContinue;
    if (DAT_1437664c8 && arEvent.MessageText.QLength() != 0) {
        if (!(arEvent.CanBeThrottled && reinterpret_cast<HUDMessagesModel*>(reinterpret_cast<char*>(pThis) - 8)->IsThrottled(arEvent.MessageText))) {
            if (arEvent.CanBeThrottled) {
                BSAutoLock<BSSpinLock> lock(pThis->ThrottleArenaLock);
                pThis->ThrottleA.Add(ThrottleMessageData(arEvent.MessageText));
            }

            BSAutoLock<BSSpinLock> queueLock(pThis->QueuedMessagesLock);
            pThis->QueuedMessagesA.Add(arEvent);
        }
    }
    return result;
}
}   // namespace f4m_140a49090

// @f4 0x140a49420
namespace f4m_140a49420 {
namespace BSStringPool { struct Entry; }
class BSFixedString
{
public:
    BSStringPool::Entry* pData;
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

struct HUDInventoryChangeMessageEvent;
struct ClearHUDMessagesEvent;
struct HUDModeEvent;
struct ShowHUDMessageEvent
{
    BSFixedString messageText; // inferred from IsThrottled
    BSFixedString uiUnknown08; // meaning unknown
    bool uiUnknown10; // meaning unknown
    bool uiUnknown11; // meaning unknown
    bool uiUnknown12; // meaning unknown
};

template<class T> struct BSTEventSink { virtual ~BSTEventSink(); };
template<class T> struct BSTValueRequestEvent;
template<class T> struct BSTOptional { T value; bool hasValue; };
class HUDMessageDisplayDataEvent { public: typedef ShowHUDMessageEvent Value; };
class CanDisplayNextHUDMessage { public: typedef bool Value; };
class HUDQuestVaultBoySwfName { public: typedef BSFixedString Value; };
class HasHUDMessagesEvent { public: typedef bool Value; };
class ShowingFeaturedItemVaultBoyEvent { public: typedef bool Value; };

template<class E> struct BSTValueEventSource : BSTEventSink<BSTValueRequestEvent<E> >
{
    BSTOptional<typename E::Value> data;
    mutable BSSpinLock lock;
    bool HasValue() const
    {
        BSAutoLock<BSSpinLock> guard(lock);
        return data.hasValue;
    }
};

template<class E> struct BSTValueEventSink : BSTEventSink<E>
{
    BSTOptional<typename E::Value> data;
    bool changed;
    mutable BSSpinLock lock;
};

struct ThrottleMessageData
{
    BSFixedString messageText; // inferred from IsThrottled
    float uiUnknown08; // meaning unknown
    float uiUnknown0C; // meaning unknown
    bool uiUnknown10; // meaning unknown
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
struct BSTObjectArenaHeapAlloc {};
template<class T, class Alloc, unsigned N> struct BSTObjectArena : Alloc
{
    struct Page
    {
        T entries[N]; // arena page holds N objects before its next-page link
        Page* next;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;

    template<class F> BSContainer::ForEachResult ForEach(const F& visit) const
    {
        Page* page = pHead;
        const T* entry = reinterpret_cast<const T*>(pCurrHeadPos);
        const T* end = page->entries + N;
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned remaining = Size; remaining-- && result == BSContainer::Continue; )
        {
            result = visit(*entry++);
            if (entry >= end && (page = page->next))
            {
                entry = page->entries;
                end = entry + N;
            }
        }
        return result;
    }
};

class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
    public BSTEventSink<ShowHUDMessageEvent>, public BSTEventSink<ClearHUDMessagesEvent>,
    public BSTEventSink<HUDModeEvent>
{
    BSTValueEventSource<HUDMessageDisplayDataEvent> NextMessageData;
    BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    mutable BSSpinLock ThrottleArenaLock;
    bool IsThrottled(const BSFixedString& arMessageText) const;
};

// src: PC_PDB_2019 0x140a49420
bool HUDMessagesModel::IsThrottled(const BSFixedString& arMessageText) const
{
    bool isThrottled = false;
    {
        BSAutoLock<BSSpinLock> guard(NextMessageData.lock);
        if (NextMessageData.HasValue())
            isThrottled = NextMessageData.data.value.messageText == arMessageText;
    }
    if (!isThrottled)
    {
        BSAutoLock<BSSpinLock> guard(ThrottleArenaLock);
        ThrottleA.ForEach([&](const ThrottleMessageData& item) {
            isThrottled = item.messageText == arMessageText;
            return isThrottled ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return isThrottled;
}
}   // namespace f4m_140a49420
