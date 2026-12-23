// src/f4staging/f4blk_1404b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x1404be020
namespace f4m_1404be020 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*));
}
}   // namespace f4m_1404be020

// @f4 0x1404be080
namespace f4m_1404be080 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1404be080

// @f4 0x1404be0b0
namespace f4m_1404be0b0 {
class MemoryManager;
class BGSSoundCategory;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSSoundCategory* FUN_1404bcfa0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSSoundCategory, static_cast<ENUM_FORM_ID>(134)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSSoundCategory* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSSoundCategory* ConcreteFormFactory<BGSSoundCategory, static_cast<ENUM_FORM_ID>(134)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x78;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1404bcfa0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404be0b0

// @f4 0x1404be110
namespace f4m_1404be110 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundCategory factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundCategoryFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x86);
}
}   // namespace f4m_1404be110

// @f4 0x1404be120
namespace f4m_1404be120 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404be120(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404be120

// @f4 0x1404be130
namespace f4m_1404be130 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundCategory factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundCategoryFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404be130

// @f4 0x1404be140
namespace f4m_1404be140 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404be140(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404be140

// @f4 0x1404be150
namespace f4m_1404be150 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSSoundCategory factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSSoundCategoryFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x60);
}
}   // namespace f4m_1404be150

// @f4 0x1404be160
namespace f4m_1404be160 {
bool FUN_1404be160(unsigned int value)
{
    return value <= 0x2u;
}
}   // namespace f4m_1404be160

// @f4 0x1404be170
namespace f4m_1404be170 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*));
}
}   // namespace f4m_1404be170

// @f4 0x1404be1a0
namespace f4m_1404be1a0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404be1a0Functor {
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
        Unknown1404be1a0Functor functor;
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

class UnknownEvent1404be1a0;
class Unknown1404be1a0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1404be1a0 {
public:
    virtual ~UnknownSink1404be1a0();
    virtual int ProcessEvent(const UnknownEvent1404be1a0* event, Unknown1404be1a0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1404be1a0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1404be1a0*> sinks;
    BSTArray<UnknownSink1404be1a0*> pendingRegisters;
    BSTArray<UnknownSink1404be1a0*> pendingUnregisters;
    int8_t notifying;

    void FUN_1404be1a0(const UnknownEvent1404be1a0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1404be1a0::FUN_1404be1a0(const UnknownEvent1404be1a0* event)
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
}   // namespace f4m_1404be1a0

// @f4 0x1404be550
namespace f4m_1404be550 {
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
void FUN_1404be550(RegistrationLists* lists, void* item)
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
}   // namespace f4m_1404be550

// @f4 0x1404be700
namespace f4m_1404be700 {
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent;  // BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>

// BSTArray<BSTEventSink<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1404be700(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEventPtrArray::FUN_1404be700(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBGSSoundCategoryUtils_MenuCategoryVolumeChangedEvent*));
    size -= count;
}
}   // namespace f4m_1404be700

// @f4 0x1404be780
namespace f4m_1404be780 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_1404be700(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_1404be780(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_1404be700(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1404be780

// @f4 0x1404be970
namespace f4m_1404be970 {
// The destructor of BSISoundDescriptor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSISoundDescriptor {
public:
    virtual ~BSISoundDescriptor();
};

BSISoundDescriptor::~BSISoundDescriptor()
{
}
}   // namespace f4m_1404be970

// @f4 0x1404be990
namespace f4m_1404be990 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d14d8[];
extern unsigned char DAT_1436cb140[];

void FUN_1404be990(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = FUN_140152c90(value521);
            const uint64_t callResult881 = FUN_142936c62(callResult561, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d14d8), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
        }
    }
}
}   // namespace f4m_1404be990

// @f4 0x1404bea00
namespace f4m_1404bea00 {
struct RecordReader;
uint32_t FUN_1401316e0(RecordReader* reader);
bool FUN_1401317f0(RecordReader* reader, void* destination, uint32_t bytes);

struct MovementSettings
{
    void* dispatch;
    uint64_t managerId;
    uint32_t state;

    void FUN_1404bea00(RecordReader* reader);
};

void MovementSettings::FUN_1404bea00(RecordReader* reader)
{
    if (reader)
    {
        const uint32_t tag = FUN_1401316e0(reader);
        uint32_t savedManagerId;
        if (tag == 'MANG')
        {
            savedManagerId = 0;
            FUN_1401317f0(reader, &savedManagerId, sizeof(savedManagerId));
            managerId = savedManagerId;
        }
        else if (tag == 'MANS')
        {
            FUN_1401317f0(reader, &state, sizeof(state));
        }
    }
}
}   // namespace f4m_1404bea00

// @f4 0x1404bea80
namespace f4m_1404bea80 {
class BGSSoundDescriptor;

bool FUN_1404bea80(const BGSSoundDescriptor*)
{
    return false;
}
}   // namespace f4m_1404bea80

// @f4 0x1404bea90
namespace f4m_1404bea90 {
// A form that describes a sound; only the fields this constructor writes.
// src: RTTI (??_7BGSSoundDescriptorForm@@6B@)
struct BGSSoundDescriptorForm
{
    void* vtable;                 // 0x00
    unsigned char unknown08[0x12]; // 0x08
    unsigned char field1a;        // 0x1a
    unsigned char unknown1b[5];   // 0x1b
    void* field20;                // 0x20
    void* field28;                // 0x28

    BGSSoundDescriptorForm();
};

extern "C" unsigned char DAT_142c921a8[];  // src: RTTI - BGSSoundDescriptorForm vtable
extern "C" unsigned char DAT_142c92400[];  // src: reasoned name - default sound data
extern "C" void FUN_140151e30(void* form);

// Constructs the form: initializes the base form, installs the vtable and the
// default sound data.
// src: RTTI (??_7BGSSoundDescriptorForm@@6B@)
BGSSoundDescriptorForm::BGSSoundDescriptorForm()
{
    FUN_140151e30(this);
    this->vtable = DAT_142c921a8;
    this->field20 = DAT_142c92400;
    this->field28 = 0;
    this->field1a = 0x84;
}
}   // namespace f4m_1404bea90

// @f4 0x1404bead0
namespace f4m_1404bead0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* DAT_142c921a8[];
extern void* DAT_142c92400[];
void FUN_1404beb60(Object* apThis);
extern void* DAT_142c6c228[];
void FUN_140152030(Object* apThis);

void FUN_1404bead0(Object* apThis)
{
	apThis->pVtable = DAT_142c921a8;
	apThis->pVtable20 = DAT_142c92400;
	FUN_1404beb60(apThis);
	apThis->pVtable20 = DAT_142c6c228;
	FUN_140152030(apThis);
}
}   // namespace f4m_1404bead0

// @f4 0x1404beb20
namespace f4m_1404beb20 {
extern "C" void FUN_140153d70(void* self, uint8_t flag);

struct FUN_1404beb20_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void FUN_1404beb20(FUN_1404beb20_Struct* self)
{
    uint32_t flags = self->unk10;
    uint8_t bit = static_cast<uint8_t>(flags >> 3) & 1;
    if (bit != 0) {
        return;
    }
    void* obj = self->unk28;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*VFunc)(void*, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[5]);
        func(obj, self);
    }
    FUN_140153d70(self, 1);
}
}   // namespace f4m_1404beb20

// @f4 0x1404beb60
namespace f4m_1404beb60 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual unsigned int GetType() const;
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;
    virtual void Destroy(T* apObject) const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key Key;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0xe0 - 0x20];
    Entry* pEntries;                  // +E0
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> SoundDescriptorFactory;

class BGSSoundDescriptorForm
{
public:
    virtual ~BGSSoundDescriptorForm();
    virtual void ClearData();

    char pad08[0x28 - 0x08];
    BGSSoundDescriptor* pImpl;        // +28
};

// src: PC_PDB_2019 0x1404beb60
void BGSSoundDescriptorForm::ClearData()
{
    if (pImpl)
    {
        const unsigned int uiType = pImpl->GetType();
        BGSSoundDescriptor* pObject = pImpl;
        const SoundDescriptorFactory::Entry* pEntry = BSTSingletonImplicit<SoundDescriptorFactory>::QInstance().Find(uiType);
        if (pEntry)
        {
            const IBSTCreator<BGSSoundDescriptor>* pCreator = pEntry->pValue;
            if (pCreator)
                pCreator->Destroy(pObject);
        }
        pImpl = 0;
    }
}
}   // namespace f4m_1404beb60

// @f4 0x1404bec30
namespace f4m_1404bec30 {
// src: RTTI (BGSSoundDescriptorForm, vtable slot 9). Loads a sound descriptor
// form from the plugin file: reads every chunk, creates the descriptor from
// its type and records the descriptor's category in a global set.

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

void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

static inline uint32_t HashKey(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class BSSoundDescriptor
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void LoadData(TESFile* file);

    uint64_t unk08;
    uint32_t category;           // +0x10
};

class DescriptorCreator
{
public:
    virtual void V00(); virtual BSSoundDescriptor* Create();
};

struct CreatorEntry
{
    uint32_t key;
    uint32_t pad04;
    DescriptorCreator* creator;  // +0x08
    CreatorEntry* next;          // +0x10
};

struct DescriptorFactory
{
    CreatorEntry* Find(const uint32_t& key)
    {
        uint32_t hash = HashKey(key);
        CreatorEntry* result = 0;
        if (entries) {
            CreatorEntry* entry = &entries[size_t(hash) & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;           // +0x0c
    uint32_t freeCount;          // +0x10
    uint32_t freeIndex;          // +0x14
    CreatorEntry* sentinel;      // +0x18
    uint64_t unk20[24];
    CreatorEntry* entries;       // +0xe0
};

struct CategoryEntry
{
    uint32_t key;
    uint32_t pad04;
    CategoryEntry* next;         // +0x08
};

struct CategorySet
{
    void FUN_1400b3e50();

    CategoryEntry* GetFreeEntry()
    {
        CategoryEntry* result = 0;
        if (freeCount) {
            do {
                freeIndex = (freeIndex - 1) & (capacity - 1);
                CategoryEntry* entry = &entries[freeIndex];
                if (!entry->next)
                    result = entry;
            } while (!result);
            --freeCount;
        }
        return result;
    }

    uint32_t unk00;
    uint32_t capacity;           // +0x04
    uint32_t freeCount;          // +0x08
    uint32_t freeIndex;          // +0x0c
    CategoryEntry* sentinel;     // +0x10
    uint64_t unk18;
    CategoryEntry* entries;      // +0x20
};

extern CategorySet DAT_1436effd0;

class SoundFormPart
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

    void FUN_140154230(TESFile* file);
    void FUN_1401544d0(TESFile* file);
    void FUN_140154520(TESFile* file);

    uint64_t unk08[4];
};

class BGSSoundDescriptorForm : public SoundFormPart
{
public:
    bool FUN_1404bec30(TESFile* file);

    BSSoundDescriptor* descriptor;   // +0x28
};

int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140051400(void* objectTemplate, TESFile* file);
DescriptorFactory* FUN_1402ccd30();

bool BGSSoundDescriptorForm::FUN_1404bec30(TESFile* file)
{
    bool ok = true;
    FUN_140154520(file);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 'DNBO':
            LoadBounds(file);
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
        case 'DAMV':
            FUN_140154230(file);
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
        case 'PCTS':
            FUN_1401544d0(file);
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'MANC':
            {
                uint32_t type = 0;
                FUN_1401317f0(file, &type, 4);
                BSSoundDescriptor* created = 0;
                CreatorEntry* found = FUN_1402ccd30()->Find(type);
                if (found) {
                    DescriptorCreator* creator = found->creator;
                    if (creator)
                        created = creator->Create();
                }
                descriptor = created;
                if (created) {
                if (FUN_140131730(file))
                    descriptor->LoadData(file);
                uint32_t key = descriptor->category;
                if (!key)
                    break;
                CategorySet* set = &DAT_1436effd0;
                uint32_t hash = HashKey(key);
                for (;;) {
                    CategoryEntry* table = set->entries;
                    if (table) {
                        CategoryEntry* bucket = &table[size_t(hash) & (set->capacity - 1)];
                        if (!bucket->next) {
                            CategoryEntry* end = set->sentinel;
                            bucket->key = key;
                            bucket->next = end;
                            --set->freeCount;
                            goto inserted;
                        }
                        CategoryEntry* entry = bucket;
                        do {
                            if (entry->key == key)
                                goto inserted;
                            entry = entry->next;
                        } while (entry != set->sentinel);
                        CategoryEntry* freeEntry = set->GetFreeEntry();
                        if (freeEntry) {
                            CategoryEntry* home = &table[size_t(HashKey(bucket->key)) & (set->capacity - 1)];
                            if (bucket == home) {
                                CategoryEntry* next = bucket->next;
                                freeEntry->key = key;
                                freeEntry->next = next;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                                home->next = freeEntry;
                                bucket->next = set->sentinel;
                                bucket->key = key;
                            }
                            goto inserted;
                        }
                    }
                    set->FUN_1400b3e50();
                }
            inserted:;
                } else {
                    ok = false;
                }
            }
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return ok;
}
}   // namespace f4m_1404bec30
