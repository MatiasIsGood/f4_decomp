// src/f4staging/f4blk_140b00000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x140b08180
namespace f4m_140b08180 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& a_other);
    ~BSFixedStringCS();

    void* data;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};

struct SaveLoadMessageStringData {
    BSFixedStringCS MessageString;
    BSFixedString SoundIDString;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[16];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x10
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class SaveLoadMessageStringEvent : public BSTValueEvent<SaveLoadMessageStringData> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<SaveLoadMessageStringData> OptionalValue;     // +0x00
        bool EventReceived;     // +0x18
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x28
};

// src: PC_PDB_2019 0x140b08180
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData
BSTValueEventSink<SaveLoadMessageStringEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140b08180

// @f4 0x140b08260
namespace f4m_140b08260 {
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
class ButtonBarMenu : public IMenu {
public:
    // ButtonBarMenu::ButtonBarMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ButtonBarMenu* FUN_140b05a80(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pButtonBarMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ButtonBarMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ButtonBarMenu, &g_pButtonBarMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x138);  // sizeof(ButtonBarMenu)
    if (memory) {
        return static_cast<ButtonBarMenu*>(memory)->FUN_140b05a80(message);
    }
    return 0;
}
}   // namespace f4m_140b08260

// @f4 0x140b08a60
namespace f4m_140b08a60 {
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
    BSTOptional& operator=(BSTOptional& other) { return FUN_140b077e0(other); }

    // BSTOptional<SaveLoadMessageStringData>::operator=  // src: modding community (Buffout 4 PDB)
    BSTOptional& FUN_140b077e0(BSTOptional& other);

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class SaveLoadMessageStringEvent;

// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    void* data;
};

// The value of SaveLoadMessageStringEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (a BSFixedStringCS, then a BSFixedString)
struct SaveLoadMessageStringData {
    BSFixedStringCS first;
    BSFixedString second;
};

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<SaveLoadMessageStringEvent> {
    typedef SaveLoadMessageStringData Type;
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

    void OnEventReceived(BSTOptional<typename BSTValueEventValue<Event>::Type>& value);

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Keeps the value that came with an event and notes that one came.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSink<SaveLoadMessageStringEvent>::OnEventReceived(BSTOptional<SaveLoadMessageStringData>& value)
{
    BSAutoLock locker(dataLock);
    eventData.optionalValue = value;
    eventData.eventReceived = true;
}
}   // namespace f4m_140b08a60
