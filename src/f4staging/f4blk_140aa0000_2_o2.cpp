// src/f4staging/f4blk_140aa0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140aa2040
namespace f4m_140aa2040 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTSmallArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x2-byte items, passing the current items (inline or on the heap) and capacity with the allocator functor.
void FUN_140aa2040(SmallArray8* array, uint32_t count)
{
    uint32_t flags = array->capacityAndFlag;
    uint32_t capacity = flags & 0x7fffffff;
    void* data = (flags & 0x80000000) ? array->inlineData : array->heapData;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x8> > allocator(array);
    FUN_141b10e10(array, allocator, data, capacity, count, 0x2);
}
}   // namespace f4m_140aa2040

// @f4 0x140aa2090
namespace f4m_140aa2090 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x20-byte items, passing the current block and capacity with a heap-allocator functor.
void FUN_140aa2090(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10e10(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x20);
}
}   // namespace f4m_140aa2090

// @f4 0x140aa20d0
namespace f4m_140aa20d0 {
// src: reasoned name. The fields this function touches.
struct Record_140aa20d0 {
    char unk0[0xb8];
    bool enabled;  // b8
};

bool FUN_140a8fb70(Record_140aa20d0* record);  // the further test

// src: reasoned name. True when the record is enabled and passes 0x140a8fb70.
bool FUN_140aa20d0(Record_140aa20d0* record)
{
    if (record->enabled && FUN_140a8fb70(record)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aa20d0

// @f4 0x140aa2100
namespace f4m_140aa2100 {
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceOpenContainerMenuEventData {
public:
    virtual ~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
};

extern BSTGlobalEvent_EventSourceOpenContainerMenuEventData* g_145a65b08;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDM::KillSDM()
{
    if (g_145a65b08) {
        g_145a65b08->~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
        g_145a65b08 = nullptr;
    }
}
}   // namespace f4m_140aa2100

// @f4 0x140aa2130
namespace f4m_140aa2130 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent* g_145a65b20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDM::KillSDM()
{
    if (g_145a65b20) {
        g_145a65b20->~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
        g_145a65b20 = nullptr;
    }
}
}   // namespace f4m_140aa2130

// @f4 0x140aa2160
namespace f4m_140aa2160 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent* g_145a65b30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDM::KillSDM()
{
    if (g_145a65b30) {
        g_145a65b30->~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
        g_145a65b30 = nullptr;
    }
}
}   // namespace f4m_140aa2160

// @f4 0x140aa2190
namespace f4m_140aa2190 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent* g_145a65b18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDM::KillSDM()
{
    if (g_145a65b18) {
        g_145a65b18->~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
        g_145a65b18 = nullptr;
    }
}
}   // namespace f4m_140aa2190

// @f4 0x140aa21c0
namespace f4m_140aa21c0 {
struct GlobalResource;

struct GlobalResourceDispatch
{
    void (*Destroy)(GlobalResource* resource, uint32_t flags);
};

struct GlobalResource
{
    const GlobalResourceDispatch* dispatch;
};

extern GlobalResource* DAT_145a65b40;

void FUN_140aa21c0()
{
    GlobalResource* resource = DAT_145a65b40;
    if (resource)
    {
        resource->dispatch->Destroy(resource, 0);
        DAT_145a65b40 = 0;
    }
}
}   // namespace f4m_140aa21c0

// @f4 0x140aa21f0
namespace f4m_140aa21f0 {
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceIsPipboyActiveEvent* g_145a65b28;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceIsPipboyActiveEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceIsPipboyActiveEventSDM::KillSDM()
{
    if (g_145a65b28) {
        g_145a65b28->~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
        g_145a65b28 = nullptr;
    }
}
}   // namespace f4m_140aa21f0

// @f4 0x140aa2220
namespace f4m_140aa2220 {
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate* g_145a65b10;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDM::KillSDM()
{
    if (g_145a65b10) {
        g_145a65b10->~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
        g_145a65b10 = nullptr;
    }
}
}   // namespace f4m_140aa2220

// @f4 0x140aa2250
namespace f4m_140aa2250 {
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceRolloverSuppressedEvent* g_145a65b38;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceRolloverSuppressedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRolloverSuppressedEventSDM::KillSDM()
{
    if (g_145a65b38) {
        g_145a65b38->~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
        g_145a65b38 = nullptr;
    }
}
}   // namespace f4m_140aa2250

// @f4 0x140aa2280
namespace f4m_140aa2280 {
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceOpenContainerMenuEventData {
public:
    virtual ~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
};

extern BSTGlobalEvent_EventSourceOpenContainerMenuEventData* g_145a65b08;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>>>>
struct BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDMBase::KillSDM()
{
    if (g_145a65b08) {
        g_145a65b08->~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
        g_145a65b08 = nullptr;
    }
}
}   // namespace f4m_140aa2280

// @f4 0x140aa22b0
namespace f4m_140aa22b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent* g_145a65b20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDMBase::KillSDM()
{
    if (g_145a65b20) {
        g_145a65b20->~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
        g_145a65b20 = nullptr;
    }
}
}   // namespace f4m_140aa22b0

// @f4 0x140aa22e0
namespace f4m_140aa22e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent* g_145a65b30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDMBase::KillSDM()
{
    if (g_145a65b30) {
        g_145a65b30->~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
        g_145a65b30 = nullptr;
    }
}
}   // namespace f4m_140aa22e0

// @f4 0x140aa2310
namespace f4m_140aa2310 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent* g_145a65b18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDMBase::KillSDM()
{
    if (g_145a65b18) {
        g_145a65b18->~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
        g_145a65b18 = nullptr;
    }
}
}   // namespace f4m_140aa2310

// @f4 0x140aa2340
namespace f4m_140aa2340 {
// BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent* g_145a65b40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>>>>
struct BSTGlobalEvent_EventSourceBlockPipboyOpeningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlockPipboyOpeningEventSDMBase::KillSDM()
{
    if (g_145a65b40) {
        g_145a65b40->~BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent();
        g_145a65b40 = nullptr;
    }
}
}   // namespace f4m_140aa2340

// @f4 0x140aa2370
namespace f4m_140aa2370 {
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceIsPipboyActiveEvent* g_145a65b28;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>>>>
struct BSTGlobalEvent_EventSourceIsPipboyActiveEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceIsPipboyActiveEventSDMBase::KillSDM()
{
    if (g_145a65b28) {
        g_145a65b28->~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
        g_145a65b28 = nullptr;
    }
}
}   // namespace f4m_140aa2370

// @f4 0x140aa23a0
namespace f4m_140aa23a0 {
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate* g_145a65b10;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>>>>
struct BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDMBase::KillSDM()
{
    if (g_145a65b10) {
        g_145a65b10->~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
        g_145a65b10 = nullptr;
    }
}
}   // namespace f4m_140aa23a0

// @f4 0x140aa23d0
namespace f4m_140aa23d0 {
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceRolloverSuppressedEvent* g_145a65b38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>>>>
struct BSTGlobalEvent_EventSourceRolloverSuppressedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRolloverSuppressedEventSDMBase::KillSDM()
{
    if (g_145a65b38) {
        g_145a65b38->~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
        g_145a65b38 = nullptr;
    }
}
}   // namespace f4m_140aa23d0

// @f4 0x140aa2400
namespace f4m_140aa2400 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInvInterfaceStateChangeEvent*));
}
}   // namespace f4m_140aa2400

// @f4 0x140aa2430
namespace f4m_140aa2430 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkOpenContainerMenuEventData*));
}
}   // namespace f4m_140aa2430

// @f4 0x140aa2460
namespace f4m_140aa2460 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*));
}
}   // namespace f4m_140aa2460

// @f4 0x140aa2490
namespace f4m_140aa2490 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*));
}
}   // namespace f4m_140aa2490

// @f4 0x140aa24c0
namespace f4m_140aa24c0 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*));
}
}   // namespace f4m_140aa24c0

// @f4 0x140aa24f0
namespace f4m_140aa24f0 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBlockPipboyOpeningEvent*));
}
}   // namespace f4m_140aa24f0

// @f4 0x140aa2520
namespace f4m_140aa2520 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkIsPipboyActiveEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkIsPipboyActiveEvent*));
}
}   // namespace f4m_140aa2520

// @f4 0x140aa2550
namespace f4m_140aa2550 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuModeChangeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMenuModeChangeEvent*));
}
}   // namespace f4m_140aa2550

// @f4 0x140aa2580
namespace f4m_140aa2580 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkQuickContainerStateRequiresUpdate*));
}
}   // namespace f4m_140aa2580

// @f4 0x140aa25b0
namespace f4m_140aa25b0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRolloverSuppressedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRolloverSuppressedEvent*));
}
}   // namespace f4m_140aa25b0

// @f4 0x140aa25e0
namespace f4m_140aa25e0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa25e0Functor {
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
        Unknown140aa25e0Functor functor;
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

class UnknownEvent140aa25e0;
class Unknown140aa25e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa25e0 {
public:
    virtual ~UnknownSink140aa25e0();
    virtual int ProcessEvent(const UnknownEvent140aa25e0* event, Unknown140aa25e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa25e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa25e0*> sinks;
    BSTArray<UnknownSink140aa25e0*> pendingRegisters;
    BSTArray<UnknownSink140aa25e0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140aa25e0(const UnknownEvent140aa25e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa25e0::FUN_140aa25e0(const UnknownEvent140aa25e0* event)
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
}   // namespace f4m_140aa25e0

// @f4 0x140aa28e0
namespace f4m_140aa28e0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa28e0Functor {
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
        Unknown140aa28e0Functor functor;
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

class UnknownEvent140aa28e0;
class Unknown140aa28e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa28e0 {
public:
    virtual ~UnknownSink140aa28e0();
    virtual int ProcessEvent(const UnknownEvent140aa28e0* event, Unknown140aa28e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa28e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa28e0*> sinks;
    BSTArray<UnknownSink140aa28e0*> pendingRegisters;
    BSTArray<UnknownSink140aa28e0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140aa28e0(const UnknownEvent140aa28e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa28e0::FUN_140aa28e0(const UnknownEvent140aa28e0* event)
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
}   // namespace f4m_140aa28e0

// @f4 0x140aa2be0
namespace f4m_140aa2be0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa2be0Functor {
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
        Unknown140aa2be0Functor functor;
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

class UnknownEvent140aa2be0;
class Unknown140aa2be0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa2be0 {
public:
    virtual ~UnknownSink140aa2be0();
    virtual int ProcessEvent(const UnknownEvent140aa2be0* event, Unknown140aa2be0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa2be0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa2be0*> sinks;
    BSTArray<UnknownSink140aa2be0*> pendingRegisters;
    BSTArray<UnknownSink140aa2be0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140aa2be0(const UnknownEvent140aa2be0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa2be0::FUN_140aa2be0(const UnknownEvent140aa2be0* event)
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
}   // namespace f4m_140aa2be0

// @f4 0x140aa2ee0
namespace f4m_140aa2ee0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa2ee0Functor {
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
        Unknown140aa2ee0Functor functor;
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

class UnknownEvent140aa2ee0;
class Unknown140aa2ee0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa2ee0 {
public:
    virtual ~UnknownSink140aa2ee0();
    virtual int ProcessEvent(const UnknownEvent140aa2ee0* event, Unknown140aa2ee0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa2ee0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa2ee0*> sinks;
    BSTArray<UnknownSink140aa2ee0*> pendingRegisters;
    BSTArray<UnknownSink140aa2ee0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140aa2ee0(const UnknownEvent140aa2ee0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa2ee0::FUN_140aa2ee0(const UnknownEvent140aa2ee0* event)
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
}   // namespace f4m_140aa2ee0
