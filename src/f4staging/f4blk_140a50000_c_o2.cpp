// src/f4staging/f4blk_140a50000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x140a5c000
namespace f4m_140a5c000 {
struct BSTEventSinkPlayerActivatePickRefEvent;  // BSTEventSink<PlayerActivatePickRefEvent>

// BSTArray<BSTEventSink<PlayerActivatePickRefEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActivatePickRefEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerActivatePickRefEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerActivatePickRefEvent*));
}
}   // namespace f4m_140a5c000

// @f4 0x140a5c040
namespace f4m_140a5c040 {
struct BSTEventSinkPlayerAutoAimActorEvent;  // BSTEventSink<PlayerAutoAimActorEvent>

// BSTArray<BSTEventSink<PlayerAutoAimActorEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAutoAimActorEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerAutoAimActorEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerAutoAimActorEvent*));
}
}   // namespace f4m_140a5c040

// @f4 0x140a5c080
namespace f4m_140a5c080 {
struct BSTEventSinkSaveLoadMessageStringEvent;  // BSTEventSink<SaveLoadMessageStringEvent>

// BSTArray<BSTEventSink<SaveLoadMessageStringEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSaveLoadMessageStringEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSaveLoadMessageStringEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSaveLoadMessageStringEvent*));
}
}   // namespace f4m_140a5c080

// @f4 0x140a5c0c0
namespace f4m_140a5c0c0 {
struct BSTEventSinkSaveLoadMessageTypeEvent;  // BSTEventSink<SaveLoadMessageTypeEvent>

// BSTArray<BSTEventSink<SaveLoadMessageTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSaveLoadMessageTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSaveLoadMessageTypeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSaveLoadMessageTypeEvent*));
}
}   // namespace f4m_140a5c0c0

// @f4 0x140a5c100
namespace f4m_140a5c100 {
struct BSTEventSinkVATSCommandTargetEvent;  // BSTEventSink<VATSCommandTargetEvent>

// BSTArray<BSTEventSink<VATSCommandTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkVATSCommandTargetEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkVATSCommandTargetEvent*));
}
}   // namespace f4m_140a5c100

// @f4 0x140a5c140
namespace f4m_140a5c140 {
struct BSTEventSinkVATSForcedEnemyHealthPercentEvent;  // BSTEventSink<VATSForcedEnemyHealthPercentEvent>

// BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSForcedEnemyHealthPercentEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkVATSForcedEnemyHealthPercentEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkVATSForcedEnemyHealthPercentEvent*));
}
}   // namespace f4m_140a5c140

// @f4 0x140a5c250
namespace f4m_140a5c250 {
// Holds the spin lock for its scope.
struct BSAutoLock_140a5c250
{
    explicit BSAutoLock_140a5c250(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_140a5c250() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    const char* data;
};

template <class T>
struct Optional_140a5c250
{
    Optional_140a5c250() throw() : engaged(false) {}
    Optional_140a5c250(const T& value) throw() : engaged(false)
    {
        new (storage) T(value);
        engaged = true;
    }
    ~Optional_140a5c250() throw()
    {
        if (engaged)
            ((T*)storage)->~T();
    }

    uint64_t storage[3];
    bool engaged;
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;
}

template <class Event>
class BSTEventSource;

class HUDEnemyHealthDisplayEvent;

namespace BSTGlobalEvent
{
    template <class Event>
    class EventSource
    {
    public:
        EventSource(BSTEventSource<KillSDMEvent>* killSource) throw();

        char pad[0x10];
        char sinks[0x20];
    };
}

extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>* DAT_145a60fe0;
extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> DAT_145a60ff0;
extern char* DAT_1458cec18;     // the global event manager; its KillSDMEvent source is at +0x10

struct EnemyHealthData_140a5c250
{
    BSFixedString name;     // 0x00
    float current;          // 0x08
    float maximum;          // 0x0c
    uint8_t a;              // 0x10
    uint8_t b;              // 0x11
    uint8_t c;              // 0x12
};

typedef Optional_140a5c250<EnemyHealthData_140a5c250> EnemyHealthEvent_140a5c250;

void FUN_140a5ec60(void* sinks, EnemyHealthEvent_140a5c250* ev) throw();

static BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>* GetSource_140a5c250()
{
    BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>* src = DAT_145a60fe0;
    if (!src)
    {
        src = new (&DAT_145a60ff0) BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>((BSTEventSource<BSTGlobalEvent::KillSDMEvent>*)(DAT_1458cec18 + 0x10));
        DAT_145a60fe0 = src;
    }
    return src;
}

struct EnemyHealthMeter_140a5c250
{
    char pad00[8];
    Optional_140a5c250<EnemyHealthData_140a5c250> data;   // 0x08
    BSSpinLock lock;                                        // 0x28

    void FUN_140a5c250();
};

void EnemyHealthMeter_140a5c250::FUN_140a5c250()
{
    BSAutoLock_140a5c250 guard(&lock);
    if (data.engaged)
    {
        EnemyHealthEvent_140a5c250 ev(*(EnemyHealthData_140a5c250*)data.storage);
        FUN_140a5ec60(GetSource_140a5c250()->sinks, &ev);
    }
    else
    {
        EnemyHealthEvent_140a5c250 ev;
        FUN_140a5ec60(GetSource_140a5c250()->sinks, &ev);
    }
}
}   // namespace f4m_140a5c250

// @f4 0x140a5c4c0
namespace f4m_140a5c4c0 {
struct BSTEventSinkColorUpdateEvent;  // BSTEventSink<ColorUpdateEvent>

// BSTArray<BSTEventSink<ColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkColorUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c4c0

// @f4 0x140a5c4f0
namespace f4m_140a5c4f0 {
struct BSTEventSinkDoBeforeNewOrLoadCompletedEvent;  // BSTEventSink<DoBeforeNewOrLoadCompletedEvent>

// BSTArray<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoBeforeNewOrLoadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDoBeforeNewOrLoadCompletedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c4f0

// @f4 0x140a5c520
namespace f4m_140a5c520 {
struct BSTEventSinkQueueSurvivalBumpDownMessage;  // BSTEventSink<QueueSurvivalBumpDownMessage>

// BSTArray<BSTEventSink<QueueSurvivalBumpDownMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkQueueSurvivalBumpDownMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkQueueSurvivalBumpDownMessagePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c520

// @f4 0x140a5c550
namespace f4m_140a5c550 {
struct BSTEventSinkRevertPlayerCharacterEvent;  // BSTEventSink<RevertPlayerCharacterEvent>

// BSTArray<BSTEventSink<RevertPlayerCharacterEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRevertPlayerCharacterEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRevertPlayerCharacterEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c550

// @f4 0x140a5c580
namespace f4m_140a5c580 {
struct BSTEventSinkBSTValueRequestEventConditionBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ConditionBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventConditionBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventConditionBoyEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c580

// @f4 0x140a5c5b0
namespace f4m_140a5c5b0 {
struct BSTEventSinkBSTValueRequestEventFaderMenuDisplayState;  // BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventFaderMenuDisplayStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventFaderMenuDisplayStatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c5b0

// @f4 0x140a5c5e0
namespace f4m_140a5c5e0 {
struct BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerActivatePickRefEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerActivatePickRefEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c5e0

// @f4 0x140a5c610
namespace f4m_140a5c610 {
struct BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerAutoAimActorEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c610

// @f4 0x140a5c640
namespace f4m_140a5c640 {
struct BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEvent;  // BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<SaveLoadMessageStringEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventSaveLoadMessageStringEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c640

// @f4 0x140a5c670
namespace f4m_140a5c670 {
struct BSTEventSinkBSTValueRequestEventVATSCommandTargetEvent;  // BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<VATSCommandTargetEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventVATSCommandTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventVATSCommandTargetEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c670

// @f4 0x140a5c6a0
namespace f4m_140a5c6a0 {
struct BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEvent;  // BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventVATSForcedEnemyHealthPercentEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c6a0

// @f4 0x140a5c6d0
namespace f4m_140a5c6d0 {
struct BSTEventSinkConditionBoyEvent;  // BSTEventSink<ConditionBoyEvent>

// BSTArray<BSTEventSink<ConditionBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkConditionBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkConditionBoyEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c6d0

// @f4 0x140a5c700
namespace f4m_140a5c700 {
struct BSTEventSinkFaderMenuDisplayState;  // BSTEventSink<FaderMenuDisplayState>

// BSTArray<BSTEventSink<FaderMenuDisplayState>*, BSTArrayHeapAllocator>
struct BSTEventSinkFaderMenuDisplayStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFaderMenuDisplayStatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c700

// @f4 0x140a5c730
namespace f4m_140a5c730 {
struct BSTEventSinkPlayerActivatePickRefEvent;  // BSTEventSink<PlayerActivatePickRefEvent>

// BSTArray<BSTEventSink<PlayerActivatePickRefEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActivatePickRefEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerActivatePickRefEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c730

// @f4 0x140a5c760
namespace f4m_140a5c760 {
struct BSTEventSinkPlayerAutoAimActorEvent;  // BSTEventSink<PlayerAutoAimActorEvent>

// BSTArray<BSTEventSink<PlayerAutoAimActorEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAutoAimActorEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerAutoAimActorEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c760

// @f4 0x140a5c790
namespace f4m_140a5c790 {
struct BSTEventSinkSaveLoadMessageStringEvent;  // BSTEventSink<SaveLoadMessageStringEvent>

// BSTArray<BSTEventSink<SaveLoadMessageStringEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSaveLoadMessageStringEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSaveLoadMessageStringEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c790

// @f4 0x140a5c7c0
namespace f4m_140a5c7c0 {
struct BSTEventSinkSaveLoadMessageTypeEvent;  // BSTEventSink<SaveLoadMessageTypeEvent>

// BSTArray<BSTEventSink<SaveLoadMessageTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSaveLoadMessageTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSaveLoadMessageTypeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c7c0

// @f4 0x140a5c7f0
namespace f4m_140a5c7f0 {
struct BSTEventSinkVATSCommandTargetEvent;  // BSTEventSink<VATSCommandTargetEvent>

// BSTArray<BSTEventSink<VATSCommandTargetEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandTargetEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkVATSCommandTargetEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c7f0

// @f4 0x140a5c820
namespace f4m_140a5c820 {
struct BSTEventSinkVATSForcedEnemyHealthPercentEvent;  // BSTEventSink<VATSForcedEnemyHealthPercentEvent>

// BSTArray<BSTEventSink<VATSForcedEnemyHealthPercentEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSForcedEnemyHealthPercentEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkVATSForcedEnemyHealthPercentEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a5c820

// @f4 0x140a5c860
namespace f4m_140a5c860 {
struct FixedString
{
    const char* text;
};

struct OptionalStringPair
{
    FixedString first;
    FixedString second;
    bool initialized;
};

void FUN_141b41e60(FixedString* string);
void FUN_141b427e0(FixedString* string);

void FUN_140a5c860(OptionalStringPair* pair)
{
    if (pair->initialized)
    {
        FUN_141b41e60(&pair->second);
        FUN_141b427e0(&pair->first);
        pair->initialized = false;
    }
}
}   // namespace f4m_140a5c860

// @f4 0x140a5c8e0
namespace f4m_140a5c8e0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for an eight-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields8 {
    void* vtable;      // 00
    uint64_t value;    // 08
    bool present;      // 10
    char pad11[3];     // 11
    BSSpinLock lock;   // 14
};

void FUN_140a5c180(ValueSourceFields8* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a5c8e0(ValueSourceFields8* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a5c180(source);
}
}   // namespace f4m_140a5c8e0

// @f4 0x140a5c940
namespace f4m_140a5c940 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void FUN_141b41e60(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x18 bytes): destroying it releases what it holds.
struct KeptSourceValue_18_141b41e60 {
    ~KeptSourceValue_18_141b41e60() { FUN_141b41e60(this); }

    char unk[0x18];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x20) under its spin lock at +0x28.
struct LockedValueSource_28_20 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_18_141b41e60> value;  // 8
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

void FUN_140a5c250(LockedValueSource_28_20* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void FUN_140a5c940(LockedValueSource_28_20* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    FUN_140a5c250(source);
}
}   // namespace f4m_140a5c940

// @f4 0x140a5ca50
namespace f4m_140a5ca50 {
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
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) T(other.value);
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class FaderMenuDisplayState;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// The fader menu's display state: four 32-bit values.  src: reasoned (16 bytes, copied as four dwords)
struct FaderMenuDisplayStateData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
template <>
struct BSTValueEventValue<FaderMenuDisplayState> {
    typedef FaderMenuDisplayStateData Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<FaderMenuDisplayState>::BSTEventValueData BSTValueEventSink<FaderMenuDisplayState>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace f4m_140a5ca50

// @f4 0x140a5ce40
namespace f4m_140a5ce40 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringValue {
    void* handle;  // 00
};

// src: reasoned name. An optional value made of two BSFixedStrings, and whether there is one.
struct OptionalPooledStringPair10 {
    PooledStringValue first;   // 00
    PooledStringValue second;  // 08
    bool present;              // 10
};

void FUN_141b41e60(PooledStringValue* string);  // BSFixedString's destructor (releases the handle)
void FUN_141b427e0(PooledStringValue* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases both
// strings (last first) and marks the optional empty.
void FUN_140a5ce40(OptionalPooledStringPair10* optional)
{
    FUN_141b41e60(&optional->second);
    FUN_141b427e0(&optional->first);
    optional->present = false;
}
}   // namespace f4m_140a5ce40

// @f4 0x140a5cec0
namespace f4m_140a5cec0 {
extern void* DAT_145a60a30;
extern uint8_t DAT_145a62f50[];

void* FUN_140a51910(void* source);

// src: reasoned name (creates the cached object on first use)
void FUN_140a5cec0()
{
    if (!DAT_145a60a30)
        DAT_145a60a30 = FUN_140a51910(DAT_145a62f50);
}
}   // namespace f4m_140a5cec0

// @f4 0x140a5cef0
namespace f4m_140a5cef0 {
extern unsigned char DAT_145a62f50[];
extern void* DAT_145a60a30;
void* FUN_140a51910(void*);

void FUN_140a5cef0()
{
    if (DAT_145a60a30 == 0)
    {
        DAT_145a60a30 = FUN_140a51910(DAT_145a62f50);
    }
}
}   // namespace f4m_140a5cef0

// @f4 0x140a5cf20
namespace f4m_140a5cf20 {
// src: reasoned name. An object with an enabled flag at +0x8.
struct EnabledAt8 {
    char unk00[0x8];
    bool enabled;  // 8
};

bool FUN_140bc4b40(EnabledAt8* object);  // the further test

// src: reasoned name (one instance of a test template). True when the object is enabled and passes 0x140bc4b40.
bool FUN_140a5cf20(EnabledAt8* object)
{
    if (object->enabled && FUN_140bc4b40(object)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a5cf20

// @f4 0x140a5cf50
namespace f4m_140a5cf50 {
// BSTGlobalEvent::EventSource<ColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceColorUpdateEvent* g_145a64308;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceColorUpdateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceColorUpdateEventSingleton::KillSDM()
{
    if (g_145a64308) {
        g_145a64308->~BSTGlobalEvent_EventSourceColorUpdateEvent();
        g_145a64308 = nullptr;
    }
}
}   // namespace f4m_140a5cf50

// @f4 0x140a5cf80
namespace f4m_140a5cf80 {
struct GlobalService
{
    virtual ~GlobalService();
};

extern GlobalService* DAT_145a642f8;

void FUN_140a5cf80()
{
    if (DAT_145a642f8)
    {
        DAT_145a642f8->~GlobalService();
        DAT_145a642f8 = 0;
    }
}
}   // namespace f4m_140a5cf80

// @f4 0x140a5cfb0
namespace f4m_140a5cfb0 {
// BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage();
};

extern BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage* g_145a64310;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessageSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessageSingleton::KillSDM()
{
    if (g_145a64310) {
        g_145a64310->~BSTGlobalEvent_EventSourceQueueSurvivalBumpDownMessage();
        g_145a64310 = nullptr;
    }
}
}   // namespace f4m_140a5cfb0

// @f4 0x140a5cfe0
namespace f4m_140a5cfe0 {
// BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent();
};

extern BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent* g_145a64300;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceRevertPlayerCharacterEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRevertPlayerCharacterEventSingleton::KillSDM()
{
    if (g_145a64300) {
        g_145a64300->~BSTGlobalEvent_EventSourceRevertPlayerCharacterEvent();
        g_145a64300 = nullptr;
    }
}
}   // namespace f4m_140a5cfe0
