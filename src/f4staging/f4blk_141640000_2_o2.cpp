// src/f4staging/f4blk_141640000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x1416420b0
namespace f4m_1416420b0 {
// FUN_1416420b0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 72-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1416420b0 {
    void FUN_1416420b0(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1416420b0::FUN_1416420b0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 72);
}
}   // namespace f4m_1416420b0

// @f4 0x1416420f0
namespace f4m_1416420f0 {
// FUN_1416420f0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 24-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1416420f0 {
    void FUN_1416420f0(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1416420f0::FUN_1416420f0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 24);
}
}   // namespace f4m_1416420f0

// @f4 0x141642130
namespace f4m_141642130 {
// FUN_141642130: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141642130 {
    void FUN_141642130(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141642130::FUN_141642130(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 16);
}
}   // namespace f4m_141642130

// @f4 0x141642170
namespace f4m_141642170 {
// FUN_141642170: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 252-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141642170 {
    void FUN_141642170(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141642170::FUN_141642170(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 252);
}
}   // namespace f4m_141642170

// @f4 0x1416421b0
namespace f4m_1416421b0 {
class BSScrapArrayAllocator {};

// Reserves storage for a scrap array and initialises its elements.
extern bool FUN_141b10d50(void* array, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
extern void FUN_14163fc00(void* array, uint32_t first, uint32_t count);

struct ScrapArray : BSScrapArrayAllocator {
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase entries; // size at +0x18

    bool FUN_1416421b0(uint32_t capacityHint, uint32_t count);
};

bool ScrapArray::FUN_1416421b0(uint32_t capacityHint, uint32_t count)
{
    entries.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = FUN_141b10d50(&entries, &functor, capacityHint > count ? capacityHint : count, 0x48u);
    if (ok && count) {
        FUN_14163fc00(this, 0, count);
        entries.size = count;
    }
    return ok;
}
}   // namespace f4m_1416421b0

// @f4 0x141642240
namespace f4m_141642240 {
class BSFixedString_FUN_141b41ca0
{
public:
    BSFixedString_FUN_141b41ca0() throw();

    const char* data;
};

struct Element_141642240
{
    Element_141642240() throw() {}

    BSFixedString_FUN_141b41ca0 first;      // 0x00
    BSFixedString_FUN_141b41ca0 second;     // 0x08
    void* unknown10;                        // 0x10
};

class ScrapArray_141642240 : public BSScrapArrayAllocator
{
public:
    bool FUN_141642240(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

bool ScrapArray_141642240::FUN_141642240(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t reserve = minCount > count ? minCount : count;
    bool ok = FUN_141b10d50(&base, functor, reserve, sizeof(Element_141642240));
    if (ok && count)
    {
        Element_141642240* items = (Element_141642240*)data;
        for (uint32_t i = 0; i < count; ++i)
            new (&items[i]) Element_141642240();
        base.size = count;
    }
    return ok;
}
}   // namespace f4m_141642240

// @f4 0x1416424d0
namespace f4m_1416424d0 {
// src: PC_PDB_2019 0x1416424d0
struct PushediStateInfo {
    unsigned __int64 a;
    unsigned __int64 b;
};
struct BSTTuple_PSI {
    int First;
    PushediStateInfo Second;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* data;
        char local[N];
    };
    void* Items() { return (capacity & 0x80000000) ? (void*)local : data; }
};

bool FUN_141b10e10(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arAllocator, void* apItems, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

class BSTArray_PSI : public BSTSmallArrayHeapAllocator<24>, public BSTArrayBase {
public:
    bool Insert(unsigned int aiIndex, const BSTTuple_PSI& aValue);
};

bool BSTArray_PSI::Insert(unsigned int aiIndex, const BSTTuple_PSI& aValue)
{
    uint32_t uiCapacity = capacity & 0x7fffffff;
    void* pData = Items();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > kFunctor(this);
    bool bResult = FUN_141b10e10(this, kFunctor, pData, uiCapacity, aiIndex, sizeof(BSTTuple_PSI));
    if (bResult) {
        BSTTuple_PSI* pItems = (BSTTuple_PSI*)Items();
        BSTTuple_PSI* pDst = &pItems[aiIndex];
        if (pDst) {
            pDst->First = aValue.First;
            pDst->Second = aValue.Second;
        }
    }
    return bResult;
}
}   // namespace f4m_1416424d0

// @f4 0x141642710
namespace f4m_141642710 {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[24];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<24> allocator;
    BSTArrayBase                   base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void FUN_141642710(InlineArray* array, uint32_t index)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&array->allocator);

    FUN_141b10e10(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace f4m_141642710

// @f4 0x141642760
namespace f4m_141642760 {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[24];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<24> allocator;
    BSTArrayBase                   base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void FUN_141642710(InlineArray* array, uint32_t index)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&array->allocator);

    FUN_141b10e10(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace f4m_141642760

// @f4 0x1416427b0
namespace f4m_1416427b0 {
struct BSTTupleIntBShkbAnimationGraph_PushediStateInfo;  // BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>, BSTSmallArrayHeapAllocator<24>>
struct BSTTupleIntBShkbAnimationGraph_PushediStateInfoArraySmall24 : BSTSmallArrayHeapAllocator<24>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleIntBShkbAnimationGraph_PushediStateInfoArraySmall24::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 24  /* sizeof(BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>) */);
}
}   // namespace f4m_1416427b0

// @f4 0x1416427f0
namespace f4m_1416427f0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_1416427f0(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_1416427f0

// @f4 0x141642820
namespace f4m_141642820 {
struct BShkbAnimationGraph_PushedSpeedContourInfo;  // BShkbAnimationGraph::PushedSpeedContourInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24>>
struct BShkbAnimationGraph_PushedSpeedContourInfoArraySmall24 : BSTSmallArrayHeapAllocator<24>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BShkbAnimationGraph_PushedSpeedContourInfoArraySmall24::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 24  /* sizeof(BShkbAnimationGraph::PushedSpeedContourInfo) */);
}
}   // namespace f4m_141642820

// @f4 0x141642860
namespace f4m_141642860 {
// Does nothing (an empty override or callback).
void FUN_141642860()
{
}
}   // namespace f4m_141642860

// @f4 0x141642870
namespace f4m_141642870 {
// Does nothing (an empty override or callback).
void FUN_141642870()
{
}
}   // namespace f4m_141642870

// @f4 0x141642880
namespace f4m_141642880 {
// Does nothing (an empty override or callback).
void FUN_141642880()
{
}
}   // namespace f4m_141642880

// @f4 0x141642890
namespace f4m_141642890 {
// Does nothing (an empty override or callback).
void FUN_141642890()
{
}
}   // namespace f4m_141642890

// @f4 0x1416428a0
namespace f4m_1416428a0 {
// Does nothing (an empty override or callback).
void FUN_1416428a0()
{
}
}   // namespace f4m_1416428a0

// @f4 0x1416428b0
namespace f4m_1416428b0 {
// Does nothing (an empty override or callback).
void FUN_1416428b0()
{
}
}   // namespace f4m_1416428b0

// @f4 0x1416428c0
namespace f4m_1416428c0 {
// Does nothing (an empty override or callback).
void FUN_1416428c0()
{
}
}   // namespace f4m_1416428c0

// @f4 0x1416428d0
namespace f4m_1416428d0 {
// Does nothing (an empty override or callback).
void FUN_1416428d0()
{
}
}   // namespace f4m_1416428d0

// @f4 0x1416428e0
namespace f4m_1416428e0 {
// Does nothing (an empty override or callback).
void FUN_1416428e0()
{
}
}   // namespace f4m_1416428e0

// @f4 0x1416428f0
namespace f4m_1416428f0 {
// Does nothing (an empty override or callback).
void FUN_1416428f0()
{
}
}   // namespace f4m_1416428f0

// @f4 0x141642900
namespace f4m_141642900 {
// Does nothing (an empty override or callback).
void FUN_141642900()
{
}
}   // namespace f4m_141642900

// @f4 0x141642910
namespace f4m_141642910 {
// Does nothing (an empty override or callback).
void FUN_141642910()
{
}
}   // namespace f4m_141642910

// @f4 0x141642920
namespace f4m_141642920 {
// Does nothing (an empty override or callback).
void FUN_141642920()
{
}
}   // namespace f4m_141642920

// @f4 0x141642930
namespace f4m_141642930 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141642930Functor {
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
        Unknown141642930Functor functor;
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

class UnknownEvent141642930;
class Unknown141642930;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141642930 {
public:
    virtual ~UnknownSink141642930();
    virtual int ProcessEvent(const UnknownEvent141642930* event, Unknown141642930* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141642930 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141642930*> sinks;
    BSTArray<UnknownSink141642930*> pendingRegisters;
    BSTArray<UnknownSink141642930*> pendingUnregisters;
    int8_t notifying;

    void FUN_141642930(const UnknownEvent141642930* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141642930::FUN_141642930(const UnknownEvent141642930* event)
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
}   // namespace f4m_141642930

// @f4 0x141642c30
namespace f4m_141642c30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141642c30Functor {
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
        Unknown141642c30Functor functor;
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

class UnknownEvent141642c30;
class Unknown141642c30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141642c30 {
public:
    virtual ~UnknownSink141642c30();
    virtual int ProcessEvent(const UnknownEvent141642c30* event, Unknown141642c30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141642c30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141642c30*> sinks;
    BSTArray<UnknownSink141642c30*> pendingRegisters;
    BSTArray<UnknownSink141642c30*> pendingUnregisters;
    int8_t notifying;

    void FUN_141642c30(const UnknownEvent141642c30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141642c30::FUN_141642c30(const UnknownEvent141642c30* event)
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
}   // namespace f4m_141642c30
