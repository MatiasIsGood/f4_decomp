// src/f4staging/f4blk_140d10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140d1e3b0
namespace f4m_140d1e3b0 {
struct TESGlobal
{
	char reserved[0x30];
	float fValue;
};

struct Calendar
{
	char reserved[8];
	TESGlobal* pGameYear;
	TESGlobal* pGameMonth;
	TESGlobal* pGameDay;
	TESGlobal* pGameHour;
	TESGlobal* pGameDaysPassed;
	TESGlobal* pTimeScale;
	unsigned int iMidnightsPassed;
	float fRawDaysPassed;

	int ComputeDaysbetween(int aiday, int aimonth, int aiyear) const; // src: PC_PDB_2019 0x140d1e3b0
};

extern "C" unsigned short FUN_1401ce7c0(int month); // Date::GetDaysBeforeMonth

int Calendar::ComputeDaysbetween(int aiday, int aimonth, int aiyear) const
{
	if (aiday == 0 && aimonth == 0 && aiyear == 0)
		return 0;

	float fValue = pGameDay->fValue;
	float monthValue = pGameMonth->fValue;
	float yearValue = pGameYear->fValue;
	unsigned short daysInMonth = FUN_1401ce7c0((char)aimonth);

	if (aiyear == 0)
		aiyear = (int)yearValue;
	if (aimonth == 0)
		aimonth = (int)monthValue;
	if (aiday == 0)
		aiday = (int)fValue;

	int currentYear = (int)yearValue;

	int result;
	if (aiyear == currentYear)
	{
		int targetMonth = (int)monthValue;
		if (aimonth == targetMonth)
		{
			result = (int)fValue - aiday;
		}
		else
		{
			int nextMonth = aimonth + 1;
			result = (int)daysInMonth - aiday;
			while (nextMonth != targetMonth)
			{
				if (nextMonth > 12)
					nextMonth = 1;
				result += FUN_1401ce7c0((char)nextMonth++);
			}
			if ((__int64)(result) & 1) { result += (int)fValue; } else { result += (int)fValue; }
		}
	}
	else
	{
		int targetMonth = (int)monthValue;
		int dayValue = (int)fValue;
		result = (int)daysInMonth - aiday;
		int nextMonth = aimonth + 1;
		do
		{
			while (nextMonth != targetMonth)
			{
				if (nextMonth > 12)
				{
					++aiyear;
					nextMonth = 1;
				}
				result += FUN_1401ce7c0((char)nextMonth++);
			}
			++aiyear;
			result += dayValue;
		} while (aiyear != currentYear);
	}
	return result;
}
}   // namespace f4m_140d1e3b0

// @f4 0x140d1e560
namespace f4m_140d1e560 {
extern "C" void* DAT_1436da9f0;
extern "C" void* DAT_1436daa08;
extern "C" void* DAT_1436daa20;
extern "C" void* DAT_1436daa38;

// Maps the value's tens/units digits to a table.
extern "C" void* FUN_140d1e560(void* unused, int8_t value)
{
    switch (value % 10)
    {
    case 1:
        return (value % 100 == 11) ? DAT_1436daa38 : DAT_1436da9f0;
    case 2:
        return (value % 100 == 12) ? DAT_1436daa38 : DAT_1436daa08;
    case 3:
        return (value % 100 == 13) ? DAT_1436daa38 : DAT_1436daa20;
    default:
        return DAT_1436daa38;
    }
}
}   // namespace f4m_140d1e560

// @f4 0x140d1e620
namespace f4m_140d1e620 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140d1e620 {
public:
    BSTEventSource_140d1e620() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a73b78;
extern BSTEventSource_140d1e620 DAT_145a73b20;
void FUN_142bd9230();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140d1e620* GetEventSource_140d1e620()
{
    if (!(DAT_145a73b78 & 1)) {
        DAT_145a73b78 |= 1;
        DAT_145a73b20.BSTEventSource_140d1e620::BSTEventSource_140d1e620();
        FUN_142936bcc(FUN_142bd9230);
    }
    return &DAT_145a73b20;
}
}   // namespace f4m_140d1e620

// @f4 0x140d1e6c0
namespace f4m_140d1e6c0 {
void* FUN_140d1e620();
void FUN_140d1f220(void* apThis, int* apValue);

void FUN_140d1e6c0(int aiValue)
{
	int iValue = aiValue;
	FUN_140d1f220(FUN_140d1e620(), &iValue);
}
}   // namespace f4m_140d1e6c0

// @f4 0x140d1e6f0
namespace f4m_140d1e6f0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140d1e6f0 {
public:
    BSTEventSource_140d1e6f0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a73bd8;
extern BSTEventSource_140d1e6f0 DAT_145a73b80;
void FUN_142bd9320();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140d1e6f0* GetEventSource_140d1e6f0()
{
    if (!(DAT_145a73bd8 & 1)) {
        DAT_145a73bd8 |= 1;
        DAT_145a73b80.BSTEventSource_140d1e6f0::BSTEventSource_140d1e6f0();
        FUN_142936bcc(FUN_142bd9320);
    }
    return &DAT_145a73b80;
}
}   // namespace f4m_140d1e6f0

// @f4 0x140d1e790
namespace f4m_140d1e790 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140d1e6f0();
void FUN_140d1f520(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140d1e790()
{
    Scratch scratch;
    FUN_140d1f520(FUN_140d1e6f0(), &scratch);
}
}   // namespace f4m_140d1e790

// @f4 0x140d1e860
namespace f4m_140d1e860 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void FUN_140d1e860(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d1e860

// @f4 0x140d1e890
namespace f4m_140d1e890 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void FUN_140d1e890(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d1e890

// @f4 0x140d1e8c0
namespace f4m_140d1e8c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140d1e8c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d1e8c0

// @f4 0x140d1e910
namespace f4m_140d1e910 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140d1e910(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d1e910

// @f4 0x140d1e960
namespace f4m_140d1e960 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140d1e960(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d1e960

// @f4 0x140d1e9b0
namespace f4m_140d1e9b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140d1e9b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d1e9b0

// @f4 0x140d1ea00
namespace f4m_140d1ea00 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DaysPassed::Event>*, BSTEventSink<DaysPassed::Event>*>: tells whether two items are the same.
struct BSTEventSinkDaysPassed_EventEqualFunctor {
    bool operator()(const BSTEventSinkDaysPassed_Event* a, const BSTEventSinkDaysPassed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDaysPassed_EventPtrArray& array, BSTEventSinkDaysPassed_Event*& key, BSTEventSinkDaysPassed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDaysPassed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d1ea00

// @f4 0x140d1ea60
namespace f4m_140d1ea60 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDaysPassed_EventPtrArray& array, BSTEventSinkDaysPassed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDaysPassed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d1ea60

// @f4 0x140d1eac0
namespace f4m_140d1eac0 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HourPassed::Event>*, BSTEventSink<HourPassed::Event>*>: tells whether two items are the same.
struct BSTEventSinkHourPassed_EventEqualFunctor {
    bool operator()(const BSTEventSinkHourPassed_Event* a, const BSTEventSinkHourPassed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHourPassed_EventPtrArray& array, BSTEventSinkHourPassed_Event*& key, BSTEventSinkHourPassed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHourPassed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d1eac0

// @f4 0x140d1eb20
namespace f4m_140d1eb20 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHourPassed_EventPtrArray& array, BSTEventSinkHourPassed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHourPassed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d1eb20

// @f4 0x140d1eb80
namespace f4m_140d1eb80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d1eb80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d1eb80

// @f4 0x140d1eba0
namespace f4m_140d1eba0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d1eba0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d1eba0

// @f4 0x140d1ec00
namespace f4m_140d1ec00 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D1EC00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D1EC00();
};

// Starts unlocked with empty lists.
LockedLists140D1EC00::LockedLists140D1EC00() : flag(false)
{
}
}   // namespace f4m_140d1ec00

// @f4 0x140d1ec70
namespace f4m_140d1ec70 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D1EC70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D1EC70();
};

// Starts unlocked with empty lists.
LockedLists140D1EC70::LockedLists140D1EC70() : flag(false)
{
}
}   // namespace f4m_140d1ec70

// @f4 0x140d1ed30
namespace f4m_140d1ed30 {
struct BSTEventSinkDaysPassed_Event;  // BSTEventSink<DaysPassed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DaysPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d1ed30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDaysPassed_EventPtrArray::FUN_140d1ed30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d1ed30

// @f4 0x140d1ed70
namespace f4m_140d1ed70 {
struct BSTEventSinkHourPassed_Event;  // BSTEventSink<HourPassed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HourPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHourPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d1ed70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHourPassed_EventPtrArray::FUN_140d1ed70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d1ed70

// @f4 0x140d1edf0
namespace f4m_140d1edf0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d1edf0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d1edf0

// @f4 0x140d1ee90
namespace f4m_140d1ee90 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d1ee90(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d1ee90
