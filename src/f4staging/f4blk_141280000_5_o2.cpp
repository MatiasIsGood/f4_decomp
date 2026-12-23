// src/f4staging/f4blk_141280000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141285040
namespace f4m_141285040 {
extern unsigned __int64 DAT_146577eb0;
extern unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;

struct UIMessage;
struct PowerArmorHUDMenu;

struct MemoryHeap {
    void** vtable;
};

void* FUN_1412799d0(void* pMenu, const UIMessage* pMessage);

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

// TMenuFactory<PowerArmorHUDMenu,&g_pPowerArmorHUDMenuNameA>::CreateMenu  // src: PDB 1.10.155
PowerArmorHUDMenu* FUN_141285040(const UIMessage* arMessage)
{
    AllocationTagScope scope(0x42);
    MemoryHeap* heap = (MemoryHeap*)DAT_146577eb0;
    PowerArmorHUDMenu* result = (PowerArmorHUDMenu*)((void* (__fastcall*)(MemoryHeap*, unsigned int, void*))heap->vtable[10])(heap, 240, nullptr);
    if (result != nullptr)
    {
        result = (PowerArmorHUDMenu*)FUN_1412799d0(result, arMessage);
        DAT_146a8c9c0 = scope.saved;
        return result;
    }
    DAT_146a8c9c0 = scope.saved;
    return result;
}
}   // namespace f4m_141285040

// @f4 0x141285100
namespace f4m_141285100 {
// Does nothing (an empty override or callback).
void FUN_141285100()
{
}
}   // namespace f4m_141285100

// @f4 0x141285110
namespace f4m_141285110 {
// Does nothing (an empty override or callback).
void FUN_141285110()
{
}
}   // namespace f4m_141285110

// @f4 0x141285120
namespace f4m_141285120 {
// Does nothing (an empty override or callback).
void FUN_141285120()
{
}
}   // namespace f4m_141285120

// @f4 0x141285130
namespace f4m_141285130 {
// Does nothing (an empty override or callback).
void FUN_141285130()
{
}
}   // namespace f4m_141285130

// @f4 0x141285140
namespace f4m_141285140 {
// Does nothing (an empty override or callback).
void FUN_141285140()
{
}
}   // namespace f4m_141285140

// @f4 0x141285150
namespace f4m_141285150 {
struct Element
{
    virtual ~Element();
};

struct ElementStorage
{
    uint32_t capacityAndFlags;
    union
    {
        Element** allocation;
        Element* inlineElements[1];
    };

    Element** Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineElements : allocation;
    }
};

void FUN_141285150(ElementStorage* storage, uint32_t first, uint32_t count)
{
    Element** cursor = storage->Data() + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            delete *cursor;
            ++cursor;
        } while (--remaining);
    }
}
}   // namespace f4m_141285150

// @f4 0x141285230
namespace f4m_141285230 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a601b0;
extern SingletonSource DAT_145adbad0;
Singleton* FUN_141279ea0(SingletonSource* source);

// Creates the global object on first use.
void FUN_141285230()
{
    if (!DAT_145a601b0)
        DAT_145a601b0 = FUN_141279ea0(&DAT_145adbad0);
}
}   // namespace f4m_141285230

// @f4 0x141285260
namespace f4m_141285260 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a601b0;
extern SingletonSource DAT_145adbad0;
Singleton* FUN_141279ea0(SingletonSource* source);

// Creates the global object on first use.
void FUN_141285260()
{
    if (!DAT_145a601b0)
        DAT_145a601b0 = FUN_141279ea0(&DAT_145adbad0);
}
}   // namespace f4m_141285260

// @f4 0x141285290
namespace f4m_141285290 {
// BSTGlobalEvent::EventSource<PowerArmorLightData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePowerArmorLightData {
public:
    virtual ~BSTGlobalEvent_EventSourcePowerArmorLightData();
};

extern BSTGlobalEvent_EventSourcePowerArmorLightData* g_145adbc50;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePowerArmorLightDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePowerArmorLightDataSDM::KillSDM()
{
    if (g_145adbc50) {
        g_145adbc50->~BSTGlobalEvent_EventSourcePowerArmorLightData();
        g_145adbc50 = nullptr;
    }
}
}   // namespace f4m_141285290

// @f4 0x1412852c0
namespace f4m_1412852c0 {
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRequestHUDModesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
};

extern BSTGlobalEvent_EventSourceRequestHUDModesEvent* g_145adbc48;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceRequestHUDModesEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRequestHUDModesEventSDM::KillSDM()
{
    if (g_145adbc48) {
        g_145adbc48->~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
        g_145adbc48 = nullptr;
    }
}
}   // namespace f4m_1412852c0

// @f4 0x1412852f0
namespace f4m_1412852f0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent* g_145adbc58;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDM::KillSDM()
{
    if (g_145adbc58) {
        g_145adbc58->~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
        g_145adbc58 = nullptr;
    }
}
}   // namespace f4m_1412852f0

// @f4 0x141285320
namespace f4m_141285320 {
// PowerArmorGeometry: the singleton object (destroyed through its virtual destructor).
class PowerArmorGeometry {
public:
    virtual ~PowerArmorGeometry();
};

extern PowerArmorGeometry* g_145a601b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer>
struct PowerArmorGeometrySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PowerArmorGeometrySDM::KillSDM()
{
    if (g_145a601b0) {
        g_145a601b0->~PowerArmorGeometry();
        g_145a601b0 = nullptr;
    }
}
}   // namespace f4m_141285320

// @f4 0x141285350
namespace f4m_141285350 {
// BSTGlobalEvent::EventSource<PowerArmorLightData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePowerArmorLightData {
public:
    virtual ~BSTGlobalEvent_EventSourcePowerArmorLightData();
};

extern BSTGlobalEvent_EventSourcePowerArmorLightData* g_145adbc50;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>
struct BSTGlobalEvent_EventSourcePowerArmorLightDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePowerArmorLightDataSDMBase::KillSDM()
{
    if (g_145adbc50) {
        g_145adbc50->~BSTGlobalEvent_EventSourcePowerArmorLightData();
        g_145adbc50 = nullptr;
    }
}
}   // namespace f4m_141285350

// @f4 0x141285380
namespace f4m_141285380 {
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRequestHUDModesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
};

extern BSTGlobalEvent_EventSourceRequestHUDModesEvent* g_145adbc48;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>
struct BSTGlobalEvent_EventSourceRequestHUDModesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRequestHUDModesEventSDMBase::KillSDM()
{
    if (g_145adbc48) {
        g_145adbc48->~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
        g_145adbc48 = nullptr;
    }
}
}   // namespace f4m_141285380

// @f4 0x1412853b0
namespace f4m_1412853b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent* g_145adbc58;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDMBase::KillSDM()
{
    if (g_145adbc58) {
        g_145adbc58->~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
        g_145adbc58 = nullptr;
    }
}
}   // namespace f4m_1412853b0

// @f4 0x1412853e0
namespace f4m_1412853e0 {
// PowerArmorGeometry: the singleton object (destroyed through its virtual destructor).
class PowerArmorGeometry {
public:
    virtual ~PowerArmorGeometry();
};

extern PowerArmorGeometry* g_145a601b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>
struct PowerArmorGeometrySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PowerArmorGeometrySDMBase::KillSDM()
{
    if (g_145a601b0) {
        g_145a601b0->~PowerArmorGeometry();
        g_145a601b0 = nullptr;
    }
}
}   // namespace f4m_1412853e0

// @f4 0x141285420
namespace f4m_141285420 {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExitPowerArmor_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkExitPowerArmor_Event*));
}
}   // namespace f4m_141285420

// @f4 0x141285450
namespace f4m_141285450 {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPreloadPowerArmor_Event*));
}
}   // namespace f4m_141285450

// @f4 0x141285480
namespace f4m_141285480 {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPowerArmorLightDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPowerArmorLightData*));
}
}   // namespace f4m_141285480

// @f4 0x1412854b0
namespace f4m_1412854b0 {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRequestHUDModesEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRequestHUDModesEvent*));
}
}   // namespace f4m_1412854b0

// @f4 0x1412854e0
namespace f4m_1412854e0 {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
}
}   // namespace f4m_1412854e0

// @f4 0x141285510
namespace f4m_141285510 {
struct HUDModeType;  // HUDModeType

// BSTArray<HUDModeType, BSTArrayHeapAllocator>
struct HUDModeTypeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HUDModeTypeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(HUDModeType) */);
}
}   // namespace f4m_141285510

// @f4 0x141285540
namespace f4m_141285540 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141285540Functor {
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
        Unknown141285540Functor functor;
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

class UnknownEvent141285540;
class Unknown141285540;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141285540 {
public:
    virtual ~UnknownSink141285540();
    virtual int ProcessEvent(const UnknownEvent141285540* event, Unknown141285540* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141285540 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141285540*> sinks;
    BSTArray<UnknownSink141285540*> pendingRegisters;
    BSTArray<UnknownSink141285540*> pendingUnregisters;
    int8_t notifying;

    void FUN_141285540(const UnknownEvent141285540* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141285540::FUN_141285540(const UnknownEvent141285540* event)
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
}   // namespace f4m_141285540

// @f4 0x141285840
namespace f4m_141285840 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141285840Functor {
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
        Unknown141285840Functor functor;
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

class UnknownEvent141285840;
class Unknown141285840;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141285840 {
public:
    virtual ~UnknownSink141285840();
    virtual int ProcessEvent(const UnknownEvent141285840* event, Unknown141285840* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141285840 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141285840*> sinks;
    BSTArray<UnknownSink141285840*> pendingRegisters;
    BSTArray<UnknownSink141285840*> pendingUnregisters;
    int8_t notifying;

    void FUN_141285840(const UnknownEvent141285840* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141285840::FUN_141285840(const UnknownEvent141285840* event)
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
}   // namespace f4m_141285840

// @f4 0x141285b40
namespace f4m_141285b40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141285b40Functor {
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
        Unknown141285b40Functor functor;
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

class UnknownEvent141285b40;
class Unknown141285b40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141285b40 {
public:
    virtual ~UnknownSink141285b40();
    virtual int ProcessEvent(const UnknownEvent141285b40* event, Unknown141285b40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141285b40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141285b40*> sinks;
    BSTArray<UnknownSink141285b40*> pendingRegisters;
    BSTArray<UnknownSink141285b40*> pendingUnregisters;
    int8_t notifying;

    void FUN_141285b40(const UnknownEvent141285b40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141285b40::FUN_141285b40(const UnknownEvent141285b40* event)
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
}   // namespace f4m_141285b40

// @f4 0x141285e40
namespace f4m_141285e40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141285e40Functor {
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
        Unknown141285e40Functor functor;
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

class UnknownEvent141285e40;
class Unknown141285e40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141285e40 {
public:
    virtual ~UnknownSink141285e40();
    virtual int ProcessEvent(const UnknownEvent141285e40* event, Unknown141285e40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141285e40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141285e40*> sinks;
    BSTArray<UnknownSink141285e40*> pendingRegisters;
    BSTArray<UnknownSink141285e40*> pendingUnregisters;
    int8_t notifying;

    void FUN_141285e40(const UnknownEvent141285e40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141285e40::FUN_141285e40(const UnknownEvent141285e40* event)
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
}   // namespace f4m_141285e40
