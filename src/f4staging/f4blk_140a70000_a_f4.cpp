// src/f4staging/f4blk_140a70000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140a7ad60
namespace f4m_140a7ad60 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* pSink);
};

namespace BSTGlobalEvent {

class KillSDMEventSourceBase
{
public:
    virtual ~KillSDMEventSourceBase();

    void* pOwner;
};

template <class T>
class EventSource : public KillSDMEventSourceBase
{
public:
    BSTEventSource<T> kSource;
};

}

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            ((T*)&kStorage)->~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type kStorage;
    bool bHasValue;
};

template <class T>
class BSTValueRequestEvent
{
};

struct HUDPerkVaultBoyData;
class HUDPerkVaultBoySwfDisplayEvent
{
public:
    BSFixedString sSwfName;
    unsigned __int64 uiData0;
    unsigned __int64 uiData1;
};

class ShowingPerkVaultBoyState
{
public:
    bool bShowing;
};

class ShowingVATSCritAnim
{
public:
    bool bShowing;
};

class ShowingDialogueSpeechChallengeAnim
{
public:
    bool bShowing;
};

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>* DAT_145a65370;
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* DAT_145a651a0;
extern BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>* DAT_145a651a8;
extern BSTGlobalEvent::EventSource<ShowingVATSCritAnim>* DAT_145a65378;
extern BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>* DAT_145a65388;

template <class T>
struct GlobalSource;

template <>
struct GlobalSource<ShowingPerkVaultBoyState>
{
    static BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>* Get() { return DAT_145a651a8; }
};

template <>
struct GlobalSource<ShowingVATSCritAnim>
{
    static BSTGlobalEvent::EventSource<ShowingVATSCritAnim>* Get() { return DAT_145a65378; }
};

template <>
struct GlobalSource<ShowingDialogueSpeechChallengeAnim>
{
    static BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>* Get() { return DAT_145a65388; }
};

template <>
struct GlobalSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >
{
    static BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* Get() { return DAT_145a651a0; }
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        BSTGlobalEvent::EventSource<T>* pSource = GlobalSource<T>::Get();
        if (pSource)
            pSource->kSource.UnregisterSink(this);
    }

    BSTOptional<T> Value;
    BSSpinLock ValueLock;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    virtual ~BSTValueEventSource()
    {
        BSTGlobalEvent::EventSource<BSTValueRequestEvent<T> >* pSource = GlobalSource<BSTValueRequestEvent<T> >::Get();
        if (pSource)
            pSource->kSource.UnregisterSink(this);
        ClearValue();
    }

    void ClearValue();

    BSTOptional<T> Value;
    BSSpinLock ValueLock;
};

class BSTObjectArenaHeapAlloc;
template <class T, class Alloc, int N>
class BSTObjectArena;

void FUN_140a7d530(BSTObjectArena<HUDPerkVaultBoyData, BSTObjectArenaHeapAlloc, 32>* pArena);

template <class T, class Alloc, int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena()
    {
        FUN_140a7d530(this);
    }

    void* pData[7];
};

class CountdownTimer
{
public:
    float fDuration;
    float fRemaining;
    unsigned __int64 uiStamp;
};

class HUDPerkVaultBoyModel : public BSTEventSink<HUDPerkVaultBoyData>
{
public:
    virtual ~HUDPerkVaultBoyModel();

    BSTObjectArena<HUDPerkVaultBoyData, BSTObjectArenaHeapAlloc, 32> DisplayDataA;
    BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
    BSTValueEventSink<ShowingPerkVaultBoyState> HUDShowingVaultBoy;
    BSTValueEventSink<ShowingVATSCritAnim> VATSShowingAnim;
    BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
    CountdownTimer CooldownTimer;
    BSSpinLock DataLock;
};

// src: PC_PDB_2019 0x140a7ad60
HUDPerkVaultBoyModel::~HUDPerkVaultBoyModel()
{
    BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>* pSource = DAT_145a65370;
    if (pSource)
        pSource->kSource.UnregisterSink(this);
}
}   // namespace f4m_140a7ad60
