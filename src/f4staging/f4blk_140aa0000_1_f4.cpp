// src/f4staging/f4blk_140aa0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>

// @f4 0x140aa1470
namespace f4m_140aa1470 {
// src: PC_PDB_2019 0x140aa1470
// void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the entries (small array, then inventory handle) and,
// when asked, frees the heap block.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace InventoryInterface {

// src: PC_PDB_2019 (InventoryInterface::Handle; its destructor is FUN_1401a3530)
struct Handle
{
    ~Handle() { FUN_1401a3530(); }
    void FUN_1401a3530();

    uint32_t uiID;
};

}   // namespace InventoryInterface

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, reduced)
struct InventoryUserUIInterfaceEntry
{
    InventoryInterface::Handle hItem;           // 00
    BSTSmallArray<unsigned short, 4> StacksA;   // 08
};

template void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Clear(bool abFreeMemory);
}   // namespace f4m_140aa1470

// @f4 0x140aa1640
namespace f4m_140aa1640 {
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

class QuickContainerStateEvent;

template <class T>
struct BSTOptional {
    void Reset()
    {
        if (hasValue) {
            reinterpret_cast<T*>(storage)->~T();
            hasValue = false;
        }
    }

    uint64_t storage[sizeof(T) / 8];
    bool hasValue;
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    void ClearValue();

    uint64_t unk00;
    BSTOptional<CopyObject> OptionalValue;   // +0x08
    BSSpinLock DataLock;                     // +0xc8
};

// src: PC_PDB_2019 0x140aa1640
// Destroys the held value (if any), marks it empty and broadcasts, under the lock.
template <>
void BSTValueEventSource<QuickContainerStateEvent>::ClearValue()
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    OptionalValue.Reset();
    BroadcastEvent();
}
}   // namespace f4m_140aa1640

// @f4 0x140aa17c0
namespace f4m_140aa17c0 {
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

class __declspec(align(8)) ViewCasterUpdateState {
public:
    bool bData28;
    BSTOptional<uint32_t> optData2C;
};

class ViewCasterUpdateEvent {
public:
    uint32_t uiData00;
    uint32_t uiData04;
    uint32_t uiData08;
    uint32_t uiData0C;
    uint64_t uiData10;
    uint64_t uiData18;
    uint32_t uiData20;
    ViewCasterUpdateState kState;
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

    BSTEventValueData kEventData;  // +0x08
    BSSpinLock kLock;              // +0x50
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<ViewCasterUpdateEvent>::BSTEventValueData BSTValueEventSink<ViewCasterUpdateEvent>::CopyEventData(CopyEventDataAction aeAction)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (aeAction & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (aeAction & kCopyEventData_ClearEvent) && kEventData.optEvent.bHasValue)
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace f4m_140aa17c0

// @f4 0x140aa1c90
namespace f4m_140aa1c90 {
extern void FUN_141b10fc0(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void FUN_141b11be0();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->FUN_141b11be0();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void FUN_1401a3530();
    public:
        ~Handle() { FUN_1401a3530(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140aa1c90
void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    InventoryUserUIInterfaceEntry* next = static_cast<InventoryUserUIInterfaceEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~InventoryUserUIInterfaceEntry();
}
}   // namespace f4m_140aa1c90
