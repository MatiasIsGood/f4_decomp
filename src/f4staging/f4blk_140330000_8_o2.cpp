// src/f4staging/f4blk_140330000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140338020
namespace f4m_140338020 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void FUN_140338020(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140338020

// @f4 0x140338050
namespace f4m_140338050 {
class MemoryManager;
class TESObjectBOOK;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectBOOK* FUN_140335e80(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectBOOK, static_cast<ENUM_FORM_ID>(30)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectBOOK* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectBOOK* ConcreteFormFactory<TESObjectBOOK, static_cast<ENUM_FORM_ID>(30)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1a8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140335e80(storage);
    }
    return nullptr;
}
}   // namespace f4m_140338050

// @f4 0x1403380a0
namespace f4m_1403380a0 {
// Does nothing (an empty override or callback).
void FUN_1403380a0()
{
}
}   // namespace f4m_1403380a0

// @f4 0x1403380b0
namespace f4m_1403380b0 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t FUN_1403380b0() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::FUN_1403380b0() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_1403380b0

// @f4 0x1403380c0
namespace f4m_1403380c0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt170By1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[368]) & 0x1;
}
}   // namespace f4m_1403380c0

// @f4 0x1403380d0
namespace f4m_1403380d0 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t FUN_1403380d0() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::FUN_1403380d0() const
{
    return (bits >> 1) & 1;
}
}   // namespace f4m_1403380d0

// @f4 0x1403380e0
namespace f4m_1403380e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectBOOK factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectBOOKFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1e);
}
}   // namespace f4m_1403380e0

// @f4 0x1403380f0
namespace f4m_1403380f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403380f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403380f0

// @f4 0x140338100
namespace f4m_140338100 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t FUN_140338100() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::FUN_140338100() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_140338100

// @f4 0x140338110
namespace f4m_140338110 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectBOOK factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectBOOKFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140338110

// @f4 0x140338120
namespace f4m_140338120 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140338120(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140338120

// @f4 0x140338130
namespace f4m_140338130 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectBOOK factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_140338130(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(2);
}
}   // namespace f4m_140338130

// @f4 0x140338140
namespace f4m_140338140 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t FUN_140338140() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::FUN_140338140() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_140338140

// @f4 0x140338150
namespace f4m_140338150 {
void FUN_14014faf0(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140338150(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_14014faf0(auiArg0 + 0xe8, auiArg1, 0);
}
}   // namespace f4m_140338150

// @f4 0x140338160
namespace f4m_140338160 {
bool FUN_140338160(uint8_t* flags, uint32_t bit)
{
    return (*flags & (1 << bit)) != 0;
}
}   // namespace f4m_140338160

// @f4 0x140338180
namespace f4m_140338180 {
bool FUN_140338180(uint8_t* flags, uint32_t bit)
{
    return (*flags & (1 << bit)) != 0;
}
}   // namespace f4m_140338180

// @f4 0x1403381a0
namespace f4m_1403381a0 {
// src: reasoned — recognizes the three even operation codes at the start of the
// range.
bool IsInitialEvenOperation(uint32_t operation) {
  bool supported = false;
  switch (operation) {
  case 0:
  case 2:
  case 4:
    supported = true;
  }
  return supported;
}
}   // namespace f4m_1403381a0

// @f4 0x1403381c0
namespace f4m_1403381c0 {
// A buffer being read byte by byte.
struct ReadBuffer {
    // Copies the next bytes of the buffer into the value.
    template <class Type>
    void Read(Type& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (uint32_t i = 0; i < sizeof(Type); ++i) {
            bytes[i] = *cursor++;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* cursor;
};

// A flagged id: flag 4 keeps it as a 64-bit value, flag 1 as a 32-bit one.
struct FlaggedId {
    void FUN_1403381c0(ReadBuffer& buffer);

    uint8_t flags;
    union {
        uint64_t wide;
        uint32_t narrow;
    } id;
};

// Reads the flags byte and a 32-bit id from the buffer and stores the id in the form the flags ask for.
void FlaggedId::FUN_1403381c0(ReadBuffer& buffer)
{
    buffer.Read(flags);
    uint32_t value = 0;
    buffer.Read(value);
    if (flags & 4) {
        id.wide = value;
    } else if (flags & 1) {
        id.narrow = value;
    }
}
}   // namespace f4m_1403381c0

// @f4 0x140338240
namespace f4m_140338240 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBooksRead_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBooksRead_Event*));
}
}   // namespace f4m_140338240

// @f4 0x140338270
namespace f4m_140338270 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140338270Functor {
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
        Unknown140338270Functor functor;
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

class UnknownEvent140338270;
class Unknown140338270;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140338270 {
public:
    virtual ~UnknownSink140338270();
    virtual int ProcessEvent(const UnknownEvent140338270* event, Unknown140338270* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140338270 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140338270*> sinks;
    BSTArray<UnknownSink140338270*> pendingRegisters;
    BSTArray<UnknownSink140338270*> pendingUnregisters;
    int8_t notifying;

    void FUN_140338270(const UnknownEvent140338270* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140338270::FUN_140338270(const UnknownEvent140338270* event)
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
}   // namespace f4m_140338270

// @f4 0x140338570
namespace f4m_140338570 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140338570(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140338570

// @f4 0x140338720
namespace f4m_140338720 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140338720(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBooksRead_EventPtrArray::FUN_140338720(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBooksRead_Event*));
    size -= count;
}
}   // namespace f4m_140338720

// @f4 0x140338780
namespace f4m_140338780 {
// Per-object channel state; the flags byte comes first.
struct ChannelBlock
{
    uint8_t flags;
};

void FUN_140338870(ChannelBlock* block, int channel, uint64_t value);

// Object owning the channel state at 0x170.
struct ChannelOwner
{
    uint8_t pad000[0x170];
    ChannelBlock channels;  // 0x170

    void FUN_140338780(bool enable);
};

// Sets or clears flag 0x10; when setting it, resets channels 0 and 2.
void ChannelOwner::FUN_140338780(bool enable)
{
    ChannelBlock* block = &channels;
    if (enable)
    {
        block->flags |= 0x10;
        for (int channel = 0; channel < 5; ++channel)
        {
            if (channel == 0 || channel == 2)
                FUN_140338870(block, channel, 0);
        }
    }
    else
    {
        block->flags &= ~0x10;
    }
}
}   // namespace f4m_140338780

// @f4 0x1403387d0
namespace f4m_1403387d0 {
extern "C" void FUN_140338870(void* self, uint32_t index, uint32_t flag);

extern "C" void FUN_1403387d0(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x170;
    if (flag) {
        *p |= 1;
        for (int i = 0; i < 5; ++i) {
            if ((i - 2) == 0 || (i - 2) == 2) {
                FUN_140338870(p, i, 0);
            }
        }
    } else {
        *p &= 0xfe;
    }
}
}   // namespace f4m_1403387d0

// @f4 0x140338830
namespace f4m_140338830 {
void FUN_140338870(void* group, unsigned int slot, unsigned int value);

struct SlotOwner {
    char unk00[0x170];
    char groups[0x08];

    void FUN_140338830();
};

void SlotOwner::FUN_140338830()
{
    for (int slot = 0; slot < 5; ++slot) {
        switch (slot) {
        case 0:
        case 2:
        case 4:
            FUN_140338870(&this->groups, slot, 0);
            break;
        }
    }
}
}   // namespace f4m_140338830

// @f4 0x140338870
namespace f4m_140338870 {
void FUN_140338870(uint8_t* flags, int index, uint8_t set)
{
    if (set)
    {
        *flags |= 1 << index;
        if ((index & 0xfffffff9) == 0 && index != 6)
        {
            for (int other = 0; other < 5; ++other)
            {
                if ((other & 0xfffffff9) == 0 && other != 6 && other != index)
                    FUN_140338870(flags, other, 0);
            }
        }
    }
    else
    {
        *flags &= ~(1 << index);
    }
}
}   // namespace f4m_140338870

// @f4 0x140338910
namespace f4m_140338910 {
extern "C" void FUN_140338870(void* self, int index, int value);

extern "C" void FUN_140338910(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x170;
    if (flag) {
        *p |= 4;
        for (int i = 0; i < 5; ++i) {
            if ((i & 0xfffffffb) == 0) {
                FUN_140338870(p, i, 0);
            }
        }
    } else {
        *p &= 0xfb;
    }
}
}   // namespace f4m_140338910

// @f4 0x140338960
namespace f4m_140338960 {
struct ModeFlags
{
    uint8_t enabled;
};

void FUN_140338870(ModeFlags* flags, int32_t mode, bool enable);

void FUN_140338960(ModeFlags* flags, int32_t keepMode)
{
    for (int32_t mode = 0; mode < 5; ++mode)
    {
        if ((mode == 0 || mode == 2 || mode == 4) && mode != keepMode)
            FUN_140338870(flags, mode, false);
    }
}
}   // namespace f4m_140338960

// @f4 0x1403389b0
namespace f4m_1403389b0 {
extern "C" {
// src: reasoned
void FUN_1400244d0(BSSpinLock* lock, const char* name);
// src: reasoned
void FUN_140338720(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_1403389b0(BSTEventSink* sink);
};

void BSTEventSource::FUN_1403389b0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140338720(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1403389b0

// @f4 0x140338c10
namespace f4m_140338c10 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140338c10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140338c10

// @f4 0x140338c60
namespace f4m_140338c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140338c60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140338c60

// @f4 0x140338cb0
namespace f4m_140338cb0 {
uint64_t FUN_140326c70();
uint64_t FUN_14014e520(uint64_t);
uint64_t FUN_1401b2cf0(uint64_t);
uint64_t FUN_140052c50(uint64_t);
uint64_t FUN_14016a1e0(uint64_t);
uint64_t FUN_140139560(uint64_t);
uint64_t FUN_140140f00(uint64_t);
uint64_t FUN_140049d80(uint64_t);
uint64_t FUN_1400544c0(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c790c8[];
extern unsigned char DAT_142c4c508[];
extern unsigned char DAT_142c7cca8[];
extern unsigned char DAT_142c7cfe8[];
extern unsigned char DAT_142c7d028[];
extern unsigned char DAT_142c7d078[];
extern unsigned char DAT_142c7d0d8[];
extern unsigned char DAT_142c7d118[];
extern unsigned char DAT_142c7d158[];
extern unsigned char DAT_142c7d188[];
extern unsigned char DAT_142c7d1d0[];
extern unsigned char DAT_142c7d1f8[];
extern unsigned char DAT_142c7d238[];
extern unsigned char DAT_142c7d278[];

uint64_t FUN_140338cb0(uint64_t arg1)
{
    FUN_140326c70();
    FUN_14014e520(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    FUN_1401b2cf0(arg1 + 0x88);
    FUN_140052c50(arg1 + 0x90);
    FUN_14016a1e0(arg1 + 0xd0);
    FUN_140139560(arg1 + 0xe0);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c790c8);
    FUN_140140f00(arg1 + 0xf8);
    FUN_140049d80(arg1 + 0x118);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = reinterpret_cast<uintptr_t>(DAT_142c4c508);
    *reinterpret_cast<uint64_t*>(arg1 + 0x130) = 0;
    FUN_1400544c0(arg1 + 0x138);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x1f;
    *reinterpret_cast<uint8_t*>(arg1 + 0x149) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7cca8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c7cfe8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = reinterpret_cast<uintptr_t>(DAT_142c7d028);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = reinterpret_cast<uintptr_t>(DAT_142c7d078);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = reinterpret_cast<uintptr_t>(DAT_142c7d0d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xe0) = reinterpret_cast<uintptr_t>(DAT_142c7d118);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c7d158);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = reinterpret_cast<uintptr_t>(DAT_142c7d188);
    *reinterpret_cast<uint64_t*>(arg1 + 0x100) = reinterpret_cast<uintptr_t>(DAT_142c7d1d0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x118) = reinterpret_cast<uintptr_t>(DAT_142c7d1f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = reinterpret_cast<uintptr_t>(DAT_142c7d238);
    *reinterpret_cast<uint64_t*>(arg1 + 0x138) = reinterpret_cast<uintptr_t>(DAT_142c7d278);
    *reinterpret_cast<uint64_t*>(arg1 + 0x150) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x158) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x160) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x168) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_140338cb0

// @f4 0x140338e60
namespace f4m_140338e60 {
struct BaseFormComponent;
void ConstructBaseFormComponent_14016a200(BaseFormComponent *);
void FUN_140338e60(uint8_t *self);

extern uint8_t DAT_142c4bf38;
extern uint8_t DAT_142c790c8;
extern uint8_t DAT_142c7cca8;
extern uint8_t DAT_142c7cfe8;
extern uint8_t DAT_142c7d028;
extern uint8_t DAT_142c7d078;
extern uint8_t DAT_142c7d0d8;
extern uint8_t DAT_142c7d118;
extern uint8_t DAT_142c7d158;
extern uint8_t DAT_142c7d188;
extern uint8_t DAT_142c7d1d0;
extern uint8_t DAT_142c7d1f8;
extern uint8_t DAT_142c7d238;
void FUN_140052c90(uint8_t *);
void FUN_140054d30(uint8_t *);
void FUN_140139580(uint8_t *);
void FUN_140140f30(uint8_t *);
void FUN_14014e540(uint8_t *);

void FUN_140326ca0(uint8_t *);
void FUN_141b427e0(uint8_t *);

void FUN_140338e60(uint8_t *self)
{
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c7cca8);
    *(uint8_t ***)(self + 0x68) = (uint8_t **)(&DAT_142c7cfe8);
    *(uint8_t ***)(self + 0x80) = (uint8_t **)(&DAT_142c7d028);
    *(uint8_t ***)(self + 0x90) = (uint8_t **)(&DAT_142c7d078);
    *(uint8_t ***)(self + 0xd0) = (uint8_t **)(&DAT_142c7d0d8);
    *(uint8_t ***)(self + 0xe0) = (uint8_t **)(&DAT_142c7d118);
    *(uint8_t ***)(self + 0xf0) = (uint8_t **)(&DAT_142c7d158);
    *(uint8_t ***)(self + 0xf8) = (uint8_t **)(&DAT_142c7d188);
    *(uint8_t ***)(self + 0x100) = (uint8_t **)(&DAT_142c7d1d0);
    *(uint8_t ***)(self + 0x118) = (uint8_t **)(&DAT_142c7d1f8);
    *(uint8_t ***)(self + 0x128) = (uint8_t **)(&DAT_142c7d238);
    *(uint8_t ***)(self + 0x138) = (uint8_t **)(&DAT_142c4bf38);
    FUN_140054d30((uint8_t *)(self + 0x128));
    *(uint8_t ***)(self + 0x118) = (uint8_t **)(&DAT_142c4bf38);
    FUN_140140f30((uint8_t *)(self + 0xf8));
    *(uint8_t ***)(self + 0xf0) = (uint8_t **)(&DAT_142c790c8);
    FUN_140139580((uint8_t *)(self + 0xe0));
    ConstructBaseFormComponent_14016a200((BaseFormComponent *)((uint8_t *)(self + 0xd0)));
    FUN_140052c90((uint8_t *)(self + 0x90));
    FUN_141b427e0((uint8_t *)(self + 0x88));
    *(uint8_t ***)(self + 0x80) = (uint8_t **)(&DAT_142c4bf38);
    FUN_14014e540((uint8_t *)(self + 0x68));
    FUN_140326ca0((uint8_t *)self);
    return;
}
}   // namespace f4m_140338e60

// @f4 0x140338fb0
namespace f4m_140338fb0 {
// Sets a container form's data to its defaults: no container flags, no sounds, no contains-only list.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h and TESBoundAnimObjects.h.
class BGSSoundDescriptorForm;
class BGSListForm;

struct CONT_DATA
{
    int8_t contFlags;
};

// src: RTTI (TESObjectCONT)
class TESObjectCONT
{
public:
    void FUN_140338fb0();

    unsigned char unknown000[0x149];
    CONT_DATA data;
    unsigned char unknown14A[0x6];
    BGSSoundDescriptorForm* openSound;
    BGSSoundDescriptorForm* closeSound;
    BGSSoundDescriptorForm* takeAllSound;
    BGSListForm* containsOnlyList;
};

void TESObjectCONT::FUN_140338fb0()
{
    data.contFlags = 0;
    openSound = 0;
    closeSound = 0;
    takeAllSound = 0;
    containsOnlyList = 0;
}
}   // namespace f4m_140338fb0

// @f4 0x140338fe0
namespace f4m_140338fe0 {
// src: RTTI (TESObjectCONT, vtable slot 9). Loads a container record from
// the plugin file: reads every chunk, including the item list chunks.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

struct ContainerObjectData
{
    uint64_t value;
};

struct ContainerItemEntry
{
    uint64_t unk00;
    uint64_t unk08;
    void*    extraData;          // +0x10
};

class ContFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    void FUN_1401523a0(TESFile* file, uint8_t* data, int count);
    void FUN_140154230(TESFile* file);
    void FUN_1401544d0(TESFile* file);
    void FUN_140154520(TESFile* file);
    void FUN_140153d70(uint32_t value);
    void* FUN_140154b60(uint32_t type);

    uint64_t unk08[15];
};

class ContFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class ContModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t sound;              // +0x30
    float    scale;              // +0x38
    uint32_t unk3c;
    uint64_t unk40[2];
};

class ContDestructible
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class ContKeywords
{
public:
    virtual void Unk00();
    void FUN_1401410d0(TESFile* file);
    uint64_t unk08[4];
    uint64_t pickupSound;        // +0x28
};

class ContPropertySheet
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class TESObjectCONT : public ContFormPart, public ContFullName, public ContModel, public ContDestructible,
                     public ContKeywords, public ContPropertySheet
{
public:
    bool FUN_140338fe0(TESFile* file);

    uint64_t closeSound;         // +0x140
    uint8_t  unk148;
    uint8_t  data;               // +0x149
    uint8_t  unk14a[6];
    uint64_t openSound;          // +0x150
    uint64_t lockSound;          // +0x158
    uint64_t takeAllSound;       // +0x160
    uint64_t unk168;             // +0x168
};

uint8_t FUN_1401312a0(TESFile* file);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140139650(ContDestructible* destructible, TESFile* file);
void    FUN_140159870(ContFullName* fullName, TESFile* file);
void    FUN_1401600f0(ContModel* model, TESFile* file);
void    FUN_140054e20(ContPropertySheet* sheet, TESFile* file);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_14033a870(TESFile* file, uint64_t* field);
void    FUN_140319620(void* items, uint32_t count);
ContainerItemEntry* FUN_14014eba0(void* items, ContainerObjectData* entry);
void*   FUN_14007e920(void* mem);
void    FUN_14007e950(void* extra, TESFile* file);
void*   AllocateDefaultAlignedBytes(uint64_t size);
extern ContainerItemEntry* DAT_1458e3ab0;

bool TESObjectCONT::FUN_140338fe0(TESFile* file)
{
    if (FUN_1401312a0(file) != 0x1f)
        return false;
    FUN_140154520(file);
    FUN_140153d70(0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 'CMAD':
        case 'DTSD':
        case 'TSED':
            FUN_140139650(static_cast<ContDestructible*>(this), file);
            break;
        case 'CDOM':
            {
                float value = 0.0f;
                FUN_1401317f0(file, &value, 4);
                static_cast<ContModel*>(this)->scale = value;
            }
            break;
        case 'ATAD':
            FUN_1401523a0(file, &data, 1);
            break;
        case 'DAMV':
            FUN_140154230(file);
            break;
        case 'DDOM':
        case 'LDOM':
        case 'DSOM':
        case 'TDOM':
            FUN_1401600f0(static_cast<ContModel*>(this), file);
            break;
        case 'DEOC':
        case 'OTNC':
        case 'TCOC':
            {
                ContextSave context(0x62);
                switch (FUN_1401316e0(file)) {
                case 'TCOC':
                    {
                        uint32_t count = 0;
                        FUN_1401317f0(file, &count, 4);
                        if (count)
                            FUN_140319620(FUN_140154b60('TNCC'), count);
                    }
                    break;
                case 'OTNC':
                    {
                        ContainerObjectData entry = ContainerObjectData();
                        FUN_1401317f0(file, &entry, 8);
                        DAT_1458e3ab0 = FUN_14014eba0(FUN_140154b60('TNCC'), &entry);
                    }
                    break;
                case 'DEOC':
                    if (DAT_1458e3ab0) {
                        void* mem = AllocateDefaultAlignedBytes(0x18);
                        void* extra = mem ? FUN_14007e920(mem) : 0;
                        DAT_1458e3ab0->extraData = extra;
                        FUN_14007e950(extra, file);
                        DAT_1458e3ab0 = 0;
                    }
                    break;
                }
                context.Restore();
            }
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 'LLUF':
            FUN_140159870(static_cast<ContFullName*>(this), file);
            break;
        case 'MANO':
            FUN_14033a870(file, &unk168);
            break;
        case 'MANQ':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                lockSound = value;
            }
            break;
        case 'MANS':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                openSound = value;
            }
            break;
        case 'MANT':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                takeAllSound = value;
            }
            break;
        case 'MRTN':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                closeSound = value;
            }
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'PYTF':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                pickupSound = value;
            }
            break;
        case 'PCTS':
            FUN_1401544d0(file);
            break;
        case 'SDOM':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                static_cast<ContModel*>(this)->sound = value;
            }
            break;
        case 'SPRP':
            FUN_140054e20(static_cast<ContPropertySheet*>(this), file);
            break;
        case 'ZISK':
            FUN_1401410d0(file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_140338fe0
