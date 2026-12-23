// src/f4staging/f4blk_140aa0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140aa0840
namespace f4m_140aa0840 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d18d38[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<120 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class InventoryItemDisplayData {
public:
    // src: PC_PDB_2019
    InventoryItemDisplayData(const InventoryItemDisplayData& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 0x140aa0840
template <>
uint32_t BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120 >>::Add(const InventoryItemDisplayData& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142d18d38;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(InventoryItemDisplayData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<InventoryItemDisplayData*>(GetData()) + index) InventoryItemDisplayData(value);
    }
    return index;
}
}   // namespace f4m_140aa0840

// @f4 0x140aa0ed0
namespace f4m_140aa0ed0 {
class BSFixedString { public: ~BSFixedString(); const char* data; };
class BSFixedStringCS { public: ~BSFixedStringCS(); const char* data; };

struct _SmallArr_140a8c770 {
    ~_SmallArr_140a8c770() { Clear_140a8c770(); }
    void Clear_140a8c770();
    uint8_t unk[0x90];
};

struct CopyObject {
    CopyObject(const CopyObject& a_other);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    _SmallArr_140a8c770 items;   // +0x00
    BSFixedStringCS name;        // +0x90
    BSFixedString text;          // +0x98
    BSFixedStringCS extra;       // +0xa0
    uint8_t unka8[0x10];
};

class QuickContainerStateEvent {
public:
    QuickContainerStateEvent() : hasValue(false) {}
    explicit QuickContainerStateEvent(const CopyObject& a_data) : hasValue(false)
    {
        new (storage) CopyObject(a_data);
        hasValue = true;
    }
    ~QuickContainerStateEvent()
    {
        if (hasValue) {
            reinterpret_cast<CopyObject*>(storage)->~CopyObject();
        }
    }

    uint64_t storage[sizeof(CopyObject) / 8];
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<QuickContainerStateEvent>* DAT_145a65868;
extern uint8_t DAT_145a658f0[];
extern uint8_t* DAT_1458cec18;

inline BSTEventSource<QuickContainerStateEvent>* GetEventSource_140aa0ed0()
{
    if (!DAT_145a65868) {
        DAT_145a65868 = new (DAT_145a658f0) BSTGlobalEvent::EventSource<QuickContainerStateEvent>(DAT_1458cec18 + 0x10);
    }
    return &DAT_145a65868->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    uint64_t value[sizeof(CopyObject) / 8];   // +0x08
    bool hasValue;                            // +0xc0
    uint8_t padc1[7];
    BSSpinLock lock;                          // +0xc8
};

// src: PC_PDB_2019 0x140aa0ed0
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<QuickContainerStateEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource_140aa0ed0()->Notify(QuickContainerStateEvent(*reinterpret_cast<const CopyObject*>(value)));
    } else {
        GetEventSource_140aa0ed0()->Notify(QuickContainerStateEvent());
    }
}
}   // namespace f4m_140aa0ed0
