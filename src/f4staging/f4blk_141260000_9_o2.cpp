// src/f4staging/f4blk_141260000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141269030
namespace f4m_141269030 {
void FUN_141269a60(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141269030(void* apArg1)
{
    FUN_141269a60(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141269030

// @f4 0x141269090
namespace f4m_141269090 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141269090();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_141269090()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141269090

// @f4 0x141269190
namespace f4m_141269190 {
unsigned char FUN_1409cb2f0(__int64);
void FUN_141267ed0(__int64, int, __int64, int);

static bool IsValid(const void* cur, const void* end)
{
    return cur != end && cur != nullptr;
}

int FUN_141269190(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1012;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;

    *(__int64*)((char*)a0 + 24) = a1;
    *(int*)((char*)a0 + 32) = 0;
    v1004 = *(__int64*)((char*)a1 + 8);
    v1005 = a0;
    while (IsValid((const void*)v1004, 0))
    {
        v1006 = *(__int64*)((char*)v1005 + 24);
        v1007 = *(__int64*)((char*)v1006);
        v1012 = FUN_1409cb2f0(v1007);
        if (v1012 != 0)
        {
            v1021 = *(__int64*)((char*)v1005 + 24);
            v1022 = *(unsigned int*)((char*)v1005 + 32);
            v1023 = *(unsigned int*)((char*)v1004 + 32);
            v1024 = *(__int64*)((char*)v1021);
            v1025 = v1005;
            FUN_141267ed0(v1025, (int)v1023, v1024, (int)v1022);
        }
        *(int*)((char*)v1005 + 32) += 1;
        v1004 = *(__int64*)((char*)v1004 + 16);
    }
    return 1;
}
}   // namespace f4m_141269190

// @f4 0x141269200
namespace f4m_141269200 {
uint8_t FUN_1409cb2f0(char*);
void FUN_141267ed0(char*, uint32_t, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141269200(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value2 = *reinterpret_cast<char**>(value1);
    uint8_t result3 = FUN_1409cb2f0(value2);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
        uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x20));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
        char* value7 = *reinterpret_cast<char**>(value4);
        FUN_141267ed0(arg0, value6, value7, value5);
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) += 1;
    return 1;
}
}   // namespace f4m_141269200

// @f4 0x141269250
namespace f4m_141269250 {
struct FUN_141269250_Data
{
    uint8_t  unk00[0x1c];
    uint32_t unkLow : 21; // 0x1c
    uint32_t bit21 : 1;
    uint32_t unkHigh : 10;
    bool IsBit21() const { return bit21 ? true : false; }
};

// Reasoned: records whether bit 21 of the data's flags is clear; returns it as 0 or 1.
struct FUN_141269250_Object
{
    uint32_t FUN_141269250(const FUN_141269250_Data* data);

    uint64_t unk00;
    bool     clear; // 0x08
};

uint32_t FUN_141269250_Object::FUN_141269250(const FUN_141269250_Data* data)
{
    clear = data->IsBit21() ? false : true;
    return clear ? 1 : 0;
}
}   // namespace f4m_141269250

// @f4 0x141269270
namespace f4m_141269270 {
char* FUN_14204ab90();
void FUN_14204f6a0(char*, uint32_t, char*);
void FUN_140b0ae40(char*, uint32_t);
extern char DAT_145adb588[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141269270(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* result1 = FUN_14204ab90();
        FUN_14204f6a0(result1, 6, DAT_145adb588);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    FUN_140b0ae40(value3, 0);
}
}   // namespace f4m_141269270

// @f4 0x141269790
namespace f4m_141269790 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVCanPickPocketAliasChecker@nsContainerMenu@@)
namespace nsContainerMenu {
    class CanPickPocketAliasChecker : public TESObjectREFRDef::IAliasFunctor {
    public:
        virtual ~CanPickPocketAliasChecker() {}
    };
}

// src: RTTI (slot 0 of nsContainerMenu::CanPickPocketAliasChecker's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsContainerMenu::CanPickPocketAliasChecker* object, unsigned int flags)
{
    object->nsContainerMenu::CanPickPocketAliasChecker::~CanPickPocketAliasChecker();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141269790

// @f4 0x1412697e0
namespace f4m_1412697e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* FUN_1412697e0(unsigned int flags);
};

void* IMessageBoxCallback::FUN_1412697e0(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412697e0

// @f4 0x141269830
namespace f4m_141269830 {
extern "C" void FUN_141263850(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_141269830(unsigned int flag);
};

void *ObjectStub::FUN_141269830(unsigned int flag)
{
    FUN_141263850(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_141269830

// @f4 0x141269870
namespace f4m_141269870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142050260(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { FUN_142050260(this); }

	void* FUN_141269870(unsigned int flags);
};

void* IUIMessageData::FUN_141269870(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141269870

// @f4 0x141269990
namespace f4m_141269990 {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NsContainerMenu_BatteryCollector_DataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(nsContainerMenu::BatteryCollector::Data) */);
}
}   // namespace f4m_141269990

// @f4 0x1412699d0
namespace f4m_1412699d0 {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry
class ScrapHeap;

// BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>
struct InventoryUserUIInterfaceEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InventoryUserUIInterfaceEntryArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(InventoryUserUIInterfaceEntry) */);
}
}   // namespace f4m_1412699d0

// @f4 0x141269a10
namespace f4m_141269a10 {
unsigned char FUN_141266820();

bool FUN_141269a10()
{
    unsigned char result = FUN_141266820();
    return result == 0;
}
}   // namespace f4m_141269a10

// @f4 0x141269a30
namespace f4m_141269a30 {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NsContainerMenu_BatteryCollector_DataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141269a30

// @f4 0x141269c30
namespace f4m_141269c30 {
// The allocator of a small array.  src: RTTI (class key of the allocator functor)
// The sign bit of the capacity selects the block stored in the object itself.
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData()
    {
        return (static_cast<uint32_t>(capacity) & 0x80000000u) != 0 ? static_cast<void*>(local) : data;
    }

    uint32_t GetCapacity() const
    {
        return static_cast<uint32_t>(capacity) & 0x7FFFFFFFu;
    }

    int32_t capacity;
    union
    {
        void* data;
        char local[N];
    };
};

typedef uint32_t Element;

// Shared insert helper: makes room for one element at index and moves the tail.
bool FUN_141b10e10(void* base,
                   const BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >& functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct SmallArray
{
    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase base;
};

// FUN_141269c30: inserts one element at the given index and reports success.
bool FUN_141269c30(SmallArray* self, uint32_t index, const Element& value)
{
    bool result = FUN_141b10e10(&self->base,
                                BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&self->allocator),
                                self->allocator.GetData(), self->allocator.GetCapacity(), index,
                                static_cast<uint32_t>(sizeof(Element)));
    if (result)
    {
        Element* slot = static_cast<Element*>(self->allocator.GetData()) + index;
        if (slot)
            *slot = value;
    }
    return result;
}
}   // namespace f4m_141269c30

// @f4 0x141269cd0
namespace f4m_141269cd0 {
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
    uint8_t data[4];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase                   base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void FUN_141269cd0(InlineArray* array, uint32_t index)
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

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(&array->allocator);

    FUN_141b10e10(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace f4m_141269cd0

// @f4 0x141269d20
namespace f4m_141269d20 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141269d20Functor {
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
        Unknown141269d20Functor functor;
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

class UnknownEvent141269d20;
class Unknown141269d20;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141269d20 {
public:
    virtual ~UnknownSink141269d20();
    virtual int ProcessEvent(const UnknownEvent141269d20* event, Unknown141269d20* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141269d20 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141269d20*> sinks;
    BSTArray<UnknownSink141269d20*> pendingRegisters;
    BSTArray<UnknownSink141269d20*> pendingUnregisters;
    int8_t notifying;

    void FUN_141269d20(const UnknownEvent141269d20* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141269d20::FUN_141269d20(const UnknownEvent141269d20* event)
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
}   // namespace f4m_141269d20
