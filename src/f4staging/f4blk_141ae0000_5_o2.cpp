// src/f4staging/f4blk_141ae0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x141ae5100
namespace f4m_141ae5100 {
extern const void* const DAT_142c4b9d0[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor4ByteEntries_141ae5100(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c4b9d0, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x4);
}
}   // namespace f4m_141ae5100

// @f4 0x141ae5140
namespace f4m_141ae5140 {
extern const void* const DAT_142c62ea8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c62ea8, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x28), callback, count, 0x8);
}
}   // namespace f4m_141ae5140

// @f4 0x141ae5180
namespace f4m_141ae5180 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141ae5180 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_141ae5180(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141ae5180::FUN_141ae5180(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_141ae5180

// @f4 0x141ae51c0
namespace f4m_141ae51c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141ae51c0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141ae51c0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 64);
}
}   // namespace f4m_141ae51c0

// @f4 0x141ae5400
namespace f4m_141ae5400 {
// Hands out array blocks from the thread's scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase with the insert entry point (not in the shared header yet).
struct BSTArrayBaseInsert : BSTArrayBase {
    // Opens a gap of one item at index, growing the block through the functor when needed.  src: modding community
    bool FUN_141b10e10(const IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBaseInsert {
public:
    bool Insert(uint32_t aiIndex, T&& amValue);
};

// Inserts amValue at aiIndex.  src: PC_PDB_2019 0x141ae5400
template <class T, class Allocator>
bool BSTArray<T, Allocator>::Insert(uint32_t aiIndex, T&& amValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    bool inserted = this->FUN_141b10e10(functor, this->data, this->capacity, aiIndex, sizeof(T));
    if (inserted)
        new (static_cast<T*>(this->data) + aiIndex) T(static_cast<T&&>(amValue));
    return inserted;
}

template bool BSTArray<uint32_t, BSScrapArrayAllocator>::Insert(uint32_t aiIndex, uint32_t&& amValue);
}   // namespace f4m_141ae5400

// @f4 0x141ae5480
namespace f4m_141ae5480 {
// src: reasoned; two pointers
struct Pair_141ae5480 {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned; true when both pointers are null. Name unknown.
bool FUN_141ae5480(const Pair_141ae5480* pair)
{
    return pair->first == 0 && pair->second == 0;
}
}   // namespace f4m_141ae5480

// @f4 0x141ae54a0
namespace f4m_141ae54a0 {
struct Object;

struct Object
{
	char pad00[0x94];
	unsigned int u94;
	unsigned int u98;
};



unsigned char FUN_141ae54a0(Object* apThis)
{
	if (((unsigned char)(apThis->u94 >> 4) & 1))
	{
	unsigned int v0 = apThis->u98;
	if (((unsigned char)(v0 >> 8) & 1))
	{
	if (!((unsigned char)(v0 >> 7) & 1))
	{
	if (!((unsigned char)(v0 >> 9) & 1))
	{
	if (!((unsigned char)(v0 >> 0xd) & 1))
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_141ae54a0

// @f4 0x141ae54e0
namespace f4m_141ae54e0 {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned FUN_141ae54e0(Obj* self) { return (self->m_value >> 13) & 1; }
}   // namespace f4m_141ae54e0

// @f4 0x141ae54f0
namespace f4m_141ae54f0 {
// src: reasoned - checks whether the unsigned value is one or two.
bool IsOneOrTwo(const void*, unsigned int value)
{
    return value - 1u <= 1u;
}
}   // namespace f4m_141ae54f0

// @f4 0x141ae5500
namespace f4m_141ae5500 {
// An object with packed flags at +0x94.  src: reasoned name
struct Flags {
    char unknown000[0x94];
    uint32_t bits;

    uint32_t FUN_141ae5500() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::FUN_141ae5500() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_141ae5500

// @f4 0x141ae5510
namespace f4m_141ae5510 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt98By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[38]) & 0x1;
}
}   // namespace f4m_141ae5510

// @f4 0x141ae5520
namespace f4m_141ae5520 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t FUN_141ae5520() const;
};

// The 1-bit field at bit 9.
uint32_t Flags::FUN_141ae5520() const
{
    return (bits >> 9) & 1;
}
}   // namespace f4m_141ae5520

// @f4 0x141ae5530
namespace f4m_141ae5530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
};

unsigned int FUN_141ae5530(UnkObject* self) {
    return self->unk25;
}
}   // namespace f4m_141ae5530

// @f4 0x141ae5540
namespace f4m_141ae5540 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t FUN_141ae5540() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::FUN_141ae5540() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_141ae5540

// @f4 0x141ae5550
namespace f4m_141ae5550 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t FUN_141ae5550() const;
};

// The 1-bit field at bit 7.
uint32_t Flags::FUN_141ae5550() const
{
    return (bits >> 7) & 1;
}
}   // namespace f4m_141ae5550

// @f4 0x141ae5560
namespace f4m_141ae5560 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

unsigned int FUN_141ae5560(UnkObject* self) {
    return self->unk24;
}
}   // namespace f4m_141ae5560

// @f4 0x141ae5570
namespace f4m_141ae5570 {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned FUN_141ae5570(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace f4m_141ae5570

// @f4 0x141ae5580
namespace f4m_141ae5580 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
    uint8_t unk61;
};

unsigned int FUN_141ae5580(UnkObject* self) {
    return self->unk61;
}
}   // namespace f4m_141ae5580

// @f4 0x141ae5590
namespace f4m_141ae5590 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t FUN_141ae5590() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::FUN_141ae5590() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_141ae5590

// @f4 0x141ae55a0
namespace f4m_141ae55a0 {
// An object with packed flags at +0x98.  src: reasoned name
struct Flags {
    char unknown000[0x98];
    uint32_t bits;

    uint32_t FUN_141ae55a0() const;
};

// The 1-bit field at bit 6.
uint32_t Flags::FUN_141ae55a0() const
{
    return (bits >> 6) & 1;
}
}   // namespace f4m_141ae55a0

// @f4 0x141ae55b0
namespace f4m_141ae55b0 {
void FUN_141ae55b0(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint32_t *>(bytes + 0x94) |= 0x10;
}
}   // namespace f4m_141ae55b0

// @f4 0x141ae55c0
namespace f4m_141ae55c0 {
// src: reasoned
struct Object_141ae55c0
{
    bool FUN_141ae55c0(uint64_t id) const;

    uint8_t  unk00[0x48];
    uint32_t idLow;  // 0x48
    uint32_t unk4C;
    uint32_t idHigh; // 0x50
};

// Whether the 64-bit id (high word at 0x50, low word at 0x48) equals the given id.
bool Object_141ae55c0::FUN_141ae55c0(uint64_t id) const
{
    return id == (((uint64_t)idHigh << 32) | idLow);
}
}   // namespace f4m_141ae55c0

// @f4 0x141ae55e0
namespace f4m_141ae55e0 {
struct SmallArray_141ae55e0
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[8];
    };
    BSTArrayBase base;          // 0x10

    void FUN_141ae55e0(uint32_t a, uint32_t b, uint32_t c);
};

void SmallArray_141ae55e0::FUN_141ae55e0(uint32_t a, uint32_t b, uint32_t c)
{
    void* data = (flags & 0x80000000) ? (void*)inlineData : heapData;
    base.MoveItems(data, a, b, c, 4);
}
}   // namespace f4m_141ae55e0

// @f4 0x141ae5620
namespace f4m_141ae5620 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*));
}
}   // namespace f4m_141ae5620

// @f4 0x141ae5650
namespace f4m_141ae5650 {
struct BSTSmallArrayUint2;  // BSTSmallArray<uint,2>

// BSTArray<BSTSmallArray<uint,2>*, BSTArrayHeapAllocator>
struct BSTSmallArrayUint2PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmallArrayUint2PtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTSmallArrayUint2*));
}
}   // namespace f4m_141ae5650

// @f4 0x141ae5680
namespace f4m_141ae5680 {
struct Anonymous_namespace_PendingAudioIO;  // `anonymous_namespace'::PendingAudioIO

// BSTArray<`anonymous_namespace'::PendingAudioIO, BSTArrayHeapAllocator>
struct Anonymous_namespace_PendingAudioIOArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PendingAudioIOArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 64  /* sizeof(`anonymous_namespace'::PendingAudioIO) */);
}
}   // namespace f4m_141ae5680

// @f4 0x141ae56b0
namespace f4m_141ae56b0 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_141ae56b0(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_141ae56b0

// @f4 0x141ae5730
namespace f4m_141ae5730 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_141ae5730(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_141ae5730

// @f4 0x141ae5780
namespace f4m_141ae5780 {
// Does nothing (an empty override or callback).
void FUN_141ae5780()
{
}
}   // namespace f4m_141ae5780

// @f4 0x141ae5790
namespace f4m_141ae5790 {
// Does nothing (an empty override or callback).
void FUN_141ae5790()
{
}
}   // namespace f4m_141ae5790

// @f4 0x141ae57a0
namespace f4m_141ae57a0 {
// Does nothing (an empty override or callback).
void FUN_141ae57a0()
{
}
}   // namespace f4m_141ae57a0

// @f4 0x141ae57b0
namespace f4m_141ae57b0 {
// Does nothing (an empty override or callback).
void FUN_141ae57b0()
{
}
}   // namespace f4m_141ae57b0

// @f4 0x141ae57c0
namespace f4m_141ae57c0 {
// Does nothing (an empty override or callback).
void FUN_141ae57c0()
{
}
}   // namespace f4m_141ae57c0

// @f4 0x141ae57d0
namespace f4m_141ae57d0 {
// Does nothing (an empty override or callback).
void FUN_141ae57d0()
{
}
}   // namespace f4m_141ae57d0

// @f4 0x141ae57e0
namespace f4m_141ae57e0 {
// Does nothing (an empty override or callback).
void FUN_141ae57e0()
{
}
}   // namespace f4m_141ae57e0

// @f4 0x141ae57f0
namespace f4m_141ae57f0 {
// Does nothing (an empty override or callback).
void FUN_141ae57f0()
{
}
}   // namespace f4m_141ae57f0

// @f4 0x141ae5800
namespace f4m_141ae5800 {
// Does nothing (an empty override or callback).
void FUN_141ae5800()
{
}
}   // namespace f4m_141ae5800

// @f4 0x141ae5810
namespace f4m_141ae5810 {
// Does nothing (an empty override or callback).
void FUN_141ae5810()
{
}
}   // namespace f4m_141ae5810

// @f4 0x141ae5820
namespace f4m_141ae5820 {
// Does nothing (an empty override or callback).
void FUN_141ae5820()
{
}
}   // namespace f4m_141ae5820

// @f4 0x141ae5830
namespace f4m_141ae5830 {
// Does nothing (an empty override or callback).
void FUN_141ae5830()
{
}
}   // namespace f4m_141ae5830

// @f4 0x141ae5840
namespace f4m_141ae5840 {
// Does nothing (an empty override or callback).
void FUN_141ae5840()
{
}
}   // namespace f4m_141ae5840

// @f4 0x141ae5850
namespace f4m_141ae5850 {
// Does nothing (an empty override or callback).
void FUN_141ae5850()
{
}
}   // namespace f4m_141ae5850

// @f4 0x141ae5860
namespace f4m_141ae5860 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141ae5860Functor {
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
        Unknown141ae5860Functor functor;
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

class UnknownEvent141ae5860;
class Unknown141ae5860;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141ae5860 {
public:
    virtual ~UnknownSink141ae5860();
    virtual int ProcessEvent(const UnknownEvent141ae5860* event, Unknown141ae5860* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141ae5860 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141ae5860*> sinks;
    BSTArray<UnknownSink141ae5860*> pendingRegisters;
    BSTArray<UnknownSink141ae5860*> pendingUnregisters;
    int8_t notifying;

    void FUN_141ae5860(const UnknownEvent141ae5860* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141ae5860::FUN_141ae5860(const UnknownEvent141ae5860* event)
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
}   // namespace f4m_141ae5860

// @f4 0x141ae5c60
namespace f4m_141ae5c60 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_141ae5c60()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_141ae5c60

// @f4 0x141ae5e10
namespace f4m_141ae5e10 {
// src: PC_PDB_2019 0x141ae5e10
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSAudio>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSAudio;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143841be4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143841be4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145b0d494;
extern uint32_t DAT_145b0d588;
extern FactoryInstance DAT_145b0d4a0;
void FUN_142bfccf0();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145b0d494;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145b0d494, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145b0d494;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145b0d588 & 1))
    {
        DAT_145b0d588 |= 1;
        new (&DAT_145b0d4a0) FactoryInstance;
        atexit(FUN_142bfccf0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145b0d494 = 2;
    }
    return DAT_145b0d4a0;
}
}   // namespace f4m_141ae5e10
