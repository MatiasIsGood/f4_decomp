// src/f4staging/f4blk_140a10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include "BSTArray.h"
#include <new>

// @f4 0x140a16040
namespace f4m_140a16040 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    FUN_1400244d0(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a16040

// @f4 0x140a16420
namespace f4m_140a16420 {
struct ManagedObject;

struct ManagedObjectDispatch
{
    void (*destroy)(ManagedObject* object, uint32_t deletionFlags);
};

struct ManagedObject
{
    const ManagedObjectDispatch* dispatch;
};

extern ManagedObject* DAT_145a60558;

void FUN_140a16420()
{
    ManagedObject* object = DAT_145a60558;
    if (object)
    {
        object->dispatch->destroy(object, 0);
        DAT_145a60558 = 0;
    }
}
}   // namespace f4m_140a16420

// @f4 0x140a16450
namespace f4m_140a16450 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent* g_145a60568;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSingleton::KillSDM()
{
    if (g_145a60568) {
        g_145a60568->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
        g_145a60568 = nullptr;
    }
}
}   // namespace f4m_140a16450

// @f4 0x140a16480
namespace f4m_140a16480 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent* g_145a60588;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSingleton::KillSDM()
{
    if (g_145a60588) {
        g_145a60588->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
        g_145a60588 = nullptr;
    }
}
}   // namespace f4m_140a16480

// @f4 0x140a164b0
namespace f4m_140a164b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent* g_145a60598;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSingleton::KillSDM()
{
    if (g_145a60598) {
        g_145a60598->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
        g_145a60598 = nullptr;
    }
}
}   // namespace f4m_140a164b0

// @f4 0x140a164e0
namespace f4m_140a164e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent* g_145a60578;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSingleton::KillSDM()
{
    if (g_145a60578) {
        g_145a60578->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
        g_145a60578 = nullptr;
    }
}
}   // namespace f4m_140a164e0

// @f4 0x140a16510
namespace f4m_140a16510 {
struct ManagedObject;
struct ManagedObjectDispatch
{
    void (*destroy)(ManagedObject* object, uint32_t flags);
};

struct ManagedObject
{
    const ManagedObjectDispatch* dispatch;
};

extern ManagedObject* DAT_145a60560;

void FUN_140a16510()
{
    if (DAT_145a60560)
    {
        DAT_145a60560->dispatch->destroy(DAT_145a60560, 0);
        DAT_145a60560 = 0;
    }
}
}   // namespace f4m_140a16510

// @f4 0x140a16540
namespace f4m_140a16540 {
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent* g_145a60580;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSingleton::KillSDM()
{
    if (g_145a60580) {
        g_145a60580->~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
        g_145a60580 = nullptr;
    }
}
}   // namespace f4m_140a16540

// @f4 0x140a16570
namespace f4m_140a16570 {
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent* g_145a60590;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSingleton::KillSDM()
{
    if (g_145a60590) {
        g_145a60590->~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
        g_145a60590 = nullptr;
    }
}
}   // namespace f4m_140a16570

// @f4 0x140a165a0
namespace f4m_140a165a0 {
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent* g_145a60570;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSingleton::KillSDM()
{
    if (g_145a60570) {
        g_145a60570->~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
        g_145a60570 = nullptr;
    }
}
}   // namespace f4m_140a165a0

// @f4 0x140a165d0
namespace f4m_140a165d0 {
// BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData();
};

extern BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData* g_145a60558;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>
struct BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterDataSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterDataSingleton::KillSDM()
{
    if (g_145a60558) {
        g_145a60558->~BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData();
        g_145a60558 = nullptr;
    }
}
}   // namespace f4m_140a165d0

// @f4 0x140a16600
namespace f4m_140a16600 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent* g_145a60568;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSDMBase::KillSDM()
{
    if (g_145a60568) {
        g_145a60568->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
        g_145a60568 = nullptr;
    }
}
}   // namespace f4m_140a16600

// @f4 0x140a16630
namespace f4m_140a16630 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent* g_145a60588;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSDMBase::KillSDM()
{
    if (g_145a60588) {
        g_145a60588->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
        g_145a60588 = nullptr;
    }
}
}   // namespace f4m_140a16630

// @f4 0x140a16660
namespace f4m_140a16660 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent* g_145a60598;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSDMBase::KillSDM()
{
    if (g_145a60598) {
        g_145a60598->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
        g_145a60598 = nullptr;
    }
}
}   // namespace f4m_140a16660

// @f4 0x140a16690
namespace f4m_140a16690 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent* g_145a60578;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSDMBase::KillSDM()
{
    if (g_145a60578) {
        g_145a60578->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
        g_145a60578 = nullptr;
    }
}
}   // namespace f4m_140a16690

// @f4 0x140a166c0
namespace f4m_140a166c0 {
// BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourcePlayerAmmoCountEvent* g_145a60560;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerAmmoCountEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerAmmoCountEventSingleton::KillSDM()
{
    if (g_145a60560) {
        g_145a60560->~BSTGlobalEvent_EventSourcePlayerAmmoCountEvent();
        g_145a60560 = nullptr;
    }
}
}   // namespace f4m_140a166c0

// @f4 0x140a166f0
namespace f4m_140a166f0 {
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent* g_145a60580;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSDMBase::KillSDM()
{
    if (g_145a60580) {
        g_145a60580->~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
        g_145a60580 = nullptr;
    }
}
}   // namespace f4m_140a166f0

// @f4 0x140a16720
namespace f4m_140a16720 {
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent* g_145a60590;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSDMBase::KillSDM()
{
    if (g_145a60590) {
        g_145a60590->~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
        g_145a60590 = nullptr;
    }
}
}   // namespace f4m_140a16720

// @f4 0x140a16750
namespace f4m_140a16750 {
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent* g_145a60570;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSDMBase::KillSDM()
{
    if (g_145a60570) {
        g_145a60570->~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
        g_145a60570 = nullptr;
    }
}
}   // namespace f4m_140a16750

// @f4 0x140a16780
namespace f4m_140a16780 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a16780(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16780

// @f4 0x140a167b0
namespace f4m_140a167b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a167b0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a167b0

// @f4 0x140a167e0
namespace f4m_140a167e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a167e0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a167e0

// @f4 0x140a16810
namespace f4m_140a16810 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a16810(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16810

// @f4 0x140a16840
namespace f4m_140a16840 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a16840(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16840

// @f4 0x140a16870
namespace f4m_140a16870 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a16870(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16870

// @f4 0x140a168a0
namespace f4m_140a168a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a168a0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a168a0

// @f4 0x140a168d0
namespace f4m_140a168d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a168d0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a168d0

// @f4 0x140a16900
namespace f4m_140a16900 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a16900(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16900

// @f4 0x140a16930
namespace f4m_140a16930 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a16930Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a16930Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a16930;
class Unknown140a16930;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a16930 {
public:
    virtual ~UnknownSink140a16930();
    virtual int ProcessEvent(const UnknownEvent140a16930* event, Unknown140a16930* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a16930 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a16930*> sinks;
    BSTArray<UnknownSink140a16930*> pendingRegisters;
    BSTArray<UnknownSink140a16930*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a16930(const UnknownEvent140a16930* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a16930::FUN_140a16930(const UnknownEvent140a16930* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a16930

// @f4 0x140a16c30
namespace f4m_140a16c30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a16c30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a16c30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a16c30;
class Unknown140a16c30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a16c30 {
public:
    virtual ~UnknownSink140a16c30();
    virtual int ProcessEvent(const UnknownEvent140a16c30* event, Unknown140a16c30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a16c30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a16c30*> sinks;
    BSTArray<UnknownSink140a16c30*> pendingRegisters;
    BSTArray<UnknownSink140a16c30*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a16c30(const UnknownEvent140a16c30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a16c30::FUN_140a16c30(const UnknownEvent140a16c30* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a16c30

// @f4 0x140a16f30
namespace f4m_140a16f30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a16f30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a16f30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a16f30;
class Unknown140a16f30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a16f30 {
public:
    virtual ~UnknownSink140a16f30();
    virtual int ProcessEvent(const UnknownEvent140a16f30* event, Unknown140a16f30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a16f30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a16f30*> sinks;
    BSTArray<UnknownSink140a16f30*> pendingRegisters;
    BSTArray<UnknownSink140a16f30*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a16f30(const UnknownEvent140a16f30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a16f30::FUN_140a16f30(const UnknownEvent140a16f30* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a16f30
