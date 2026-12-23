// src/f4staging/f4blk_140a40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140a48170
namespace f4m_140a48170 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a477a0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a48170(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a48170(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a477a0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a48170

// @f4 0x140a48310
namespace f4m_140a48310 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a47860(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a48310(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a48310(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a47860(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a48310

// @f4 0x140a486e0
namespace f4m_140a486e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a486e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a486e0

// @f4 0x140a48730
namespace f4m_140a48730 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a48730 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a48730 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a48730* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a48730* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a48730(void* context, Entry140a48730** item)
{
    EntryManager140a48730* manager = DAT_1458cd0a0;
    Entry140a48730* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a48730

// @f4 0x140a48780
namespace f4m_140a48780 {
struct HUDInventoryChangeMessageEvent;
struct ShowHUDMessageEvent;
struct ClearHUDMessagesEvent;
struct HUDModeEvent;
class CanDisplayNextHUDMessage;
class HasHUDMessagesEvent;
class ShowingFeaturedItemVaultBoyEvent;
struct ThrottleMessageData;
struct HUDModeInitParams;

template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const E&, BSTEventSource<E>*) = 0;
};
template <class E> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<E>* pSink) throw();
};

namespace BSTGlobalEvent {
template <class E> class EventSource {
public:
    char singletonState[16];
    BSTEventSource<E> source;
};
}

extern char* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>* DAT_145a620d0;
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent>* DAT_145a620d8;
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* DAT_145a61b68;
extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;
extern char DAT_145a620e0[], DAT_145a62150[], DAT_145a61bc0[], DAT_145a60e90[];
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>* FUN_140a4a660(void*, void*) throw();
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent>* FUN_140a4a710(void*, void*) throw();
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* FUN_140a40fb0(void*, void*) throw();
extern BSTGlobalEvent::EventSource<HUDModeEvent>* FUN_140a28d70(void*, void*) throw();

class EventSource_140a4a5d0 {
public:
    char state[48];
    EventSource_140a4a5d0() throw();
};
template <class E> class BSTValueEventSink {
public:
    char state[24];
    BSTValueEventSink() throw();
};
class BSTValueEventSink_HUDQuestVaultBoySwfName {
public:
    char state[40];
    BSTValueEventSink_HUDQuestVaultBoySwfName() throw();
};

struct BSTObjectArenaHeapAlloc {};
template <class T, class A, unsigned N> class BSTObjectArena : public A {
    struct Block;
public:
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;
    BSTObjectArena() : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0), count(0) {}
};

struct ArenaLock : BSSpinLock {
    ArenaLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace nsHUDModes { const HUDModeInitParams& QMessagesModesA() throw(); }
class HUDModes {
public:
    char modes[32];
    HUDModes(const HUDModeInitParams&) throw();
};

class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
                         public BSTEventSink<ShowHUDMessageEvent>,
                         public BSTEventSink<ClearHUDMessagesEvent>,
                         public BSTEventSink<HUDModeEvent> {
public:
    HUDMessagesModel();
    virtual int ProcessEvent(const HUDInventoryChangeMessageEvent&, BSTEventSource<HUDInventoryChangeMessageEvent>*);
    virtual int ProcessEvent(const ShowHUDMessageEvent&, BSTEventSource<ShowHUDMessageEvent>*);
    virtual int ProcessEvent(const ClearHUDMessagesEvent&, BSTEventSource<ClearHUDMessagesEvent>*);
    virtual int ProcessEvent(const HUDModeEvent&, BSTEventSource<HUDModeEvent>*);

    EventSource_140a4a5d0 NextMessageData;
    BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
    BSTValueEventSink_HUDQuestVaultBoySwfName QuestVaultBoySwfName;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    ArenaLock ThrottleArenaLock;
    BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> QueuedMessagesA;
    ArenaLock QueuedMessagesLock;
    HUDModes MessagesHUDModes;
};

// src: PC_PDB_2019 0x140a48780
HUDMessagesModel::HUDMessagesModel()
    : ThrottleArenaLock(), QueuedMessagesLock(), MessagesHUDModes(nsHUDModes::QMessagesModesA())
{
    if (!DAT_145a620d0)
        DAT_145a620d0 = FUN_140a4a660(DAT_145a620e0, DAT_1458cec18 + 16);
    DAT_145a620d0->source.RegisterSink(this);
    if (!DAT_145a620d8)
        DAT_145a620d8 = FUN_140a4a710(DAT_145a62150, DAT_1458cec18 + 16);
    DAT_145a620d8->source.RegisterSink(this);
    if (!DAT_145a61b68)
        DAT_145a61b68 = FUN_140a40fb0(DAT_145a61bc0, DAT_1458cec18 + 16);
    DAT_145a61b68->source.RegisterSink(this);
    if (!DAT_145a60e70)
        DAT_145a60e70 = FUN_140a28d70(DAT_145a60e90, DAT_1458cec18 + 16);
    DAT_145a60e70->source.RegisterSink(this);
}
}   // namespace f4m_140a48780

// @f4 0x140a48f80
namespace f4m_140a48f80 {
enum BSEventNotifyControl
{
    kEventNotifyContinue = 0
};

struct TESBoundObject;

struct BSFixedStringCS
{
    const char* data;
    const char* QString() const;
};

struct HUDInventoryChangeMessageEvent
{
    enum ItemChangeType
    {
        kItemAdded = 0
    };

    TESBoundObject* pBoundObject;
    BSFixedStringCS FullDisplayName;
    unsigned int Count;
    ItemChangeType eChangeType;
};

template <class T>
class BSTEventSource;

class FixedStringBuffer260
{
public:
    char acBuffer[260];
    const char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
};

int FormatFixedString260(FixedStringBuffer260* apBuffer, const char* apFormat, ...);

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apText, const char* apSound, bool abForce, bool abShowInMenu);
}

struct InventoryAudioHandler
{
    void** vtable;
};

typedef void (__fastcall *PlayInventorySoundFn)(InventoryAudioHandler* apSelf, TESBoundObject* apObject, bool abAdded, uint32_t auiFlags);

extern "C" const char* DAT_14372e540;
extern "C" const char* DAT_14372e528;
extern "C" InventoryAudioHandler* DAT_145aa4388;

extern "C" bool FUN_140ec21d0();
extern "C" bool FUN_140ec2200();

class HUDMessagesModel
{
private:
    virtual BSEventNotifyControl ProcessEvent(
        HUDInventoryChangeMessageEvent const& arEvent,
        BSTEventSource<HUDInventoryChangeMessageEvent>* apSource);
};

// src: PC_PDB_2019 0x140a48f80
BSEventNotifyControl HUDMessagesModel::ProcessEvent(
    HUDInventoryChangeMessageEvent const& arEvent,
    BSTEventSource<HUDInventoryChangeMessageEvent>* apSource)
{
    (void)apSource;

    if (!FUN_140ec21d0())
    {
        bool bAdded = (arEvent.eChangeType == HUDInventoryChangeMessageEvent::kItemAdded);
        const char* pSuffix = bAdded ? DAT_14372e528 : DAT_14372e540;
        const char* pName = arEvent.FullDisplayName.QString();

        FixedStringBuffer260 messageString;
        messageString.pData = 0;
        messageString.sLen = 0;
        messageString.sMaxLen = 0;

        if (arEvent.Count > 1)
        {
            FormatFixedString260(&messageString, "%s (%u) %s", pName, arEvent.Count, pSuffix);
        }
        else
        {
            FormatFixedString260(&messageString, "%s %s", pName, pSuffix);
        }

        const char* pText = messageString.pData ? messageString.pData : "";
        SendHUDMessage::ShowHUDMessage(pText, 0, true, true);

        if (!FUN_140ec2200())
        {
            InventoryAudioHandler* pHandler = DAT_145aa4388;
            ((PlayInventorySoundFn)pHandler->vtable[0xc6])(pHandler, arEvent.pBoundObject, bAdded, 0);
        }
    }

    return kEventNotifyContinue;
}
}   // namespace f4m_140a48f80
