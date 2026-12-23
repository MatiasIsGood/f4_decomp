// src/f4staging/f4blk_141280000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>

// @f4 0x141284d50
namespace f4m_141284d50 {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (static_cast<void*>(acStorage)) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

struct HUDDirectionalHitIndicatorData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
        FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(this));
    }
};

class DirectionalHitIndicatorResultEvent {
public:
    BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> kData;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;
    BSSpinLock kLock;
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData BSTValueEventSink<DirectionalHitIndicatorResultEvent>::CopyEventData(CopyEventDataAction aeAction)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (aeAction & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (aeAction & kCopyEventData_ClearEvent))
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace f4m_141284d50

// @f4 0x141284e30
namespace f4m_141284e30 {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (static_cast<void*>(acStorage)) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

class Unknown140a32570 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140a32570(const Unknown140a32570& arOther);
    ~Unknown140a32570()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
        FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(this));
    }
};

class ExplosiveIndicatorResultEvent {
public:
    Unknown140a32570 kData;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;
    BSSpinLock kLock;
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData BSTValueEventSink<ExplosiveIndicatorResultEvent>::CopyEventData(CopyEventDataAction aeAction)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (aeAction & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (aeAction & kCopyEventData_ClearEvent))
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace f4m_141284e30

// @f4 0x141284fc0
namespace f4m_141284fc0 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class HUDMenu : public IMenu {
public:
    // HUDMenu::HUDMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    HUDMenu* FUN_141278970(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pHUDMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a HUDMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<HUDMenu, &g_pHUDMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x220);  // sizeof(HUDMenu)
    if (memory) {
        return static_cast<HUDMenu*>(memory)->FUN_141278970(message);
    }
    return 0;
}
}   // namespace f4m_141284fc0
