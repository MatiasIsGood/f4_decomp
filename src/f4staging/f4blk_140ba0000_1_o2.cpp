// src/f4staging/f4blk_140ba0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140ba1010
namespace f4m_140ba1010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba1010(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba1010

// @f4 0x140ba1070
namespace f4m_140ba1070 {
// Hands every item of the owner's list (+0xa8: items at +0x18, count read by ReadValue28) to FUN_140ba0570 with
// the given target; the count is re-read each step. Real names unknown.

// src: symbol map (ReadValue28 is bound; it reads the item count)
struct ObjectWithValue28
{
    char unk00[0x18];
    void** items;   // 18
};

unsigned int ReadValue28(const ObjectWithValue28* object);

struct Target140ba1070;
void FUN_140ba0570(Target140ba1070* target, void* item);

struct Owner140ba1070
{
    void ForEachItem(Target140ba1070* target);

    char unk00[0xa8];
    ObjectWithValue28* list;   // a8
};

void Owner140ba1070::ForEachItem(Target140ba1070* target)
{
    for (unsigned int i = 0; i < ReadValue28(list); ++i)
        FUN_140ba0570(target, list->items[i]);
}
}   // namespace f4m_140ba1070

// @f4 0x140ba10e0
namespace f4m_140ba10e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyWorkshopMenu@@)
class PipboyWorkshopMenu : public PipboySubMenu {
public:
    virtual ~PipboyWorkshopMenu() {}
};

// src: RTTI (slot 0 of PipboyWorkshopMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyWorkshopMenu* object, unsigned int flags)
{
    object->PipboyWorkshopMenu::~PipboyWorkshopMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ba10e0

// @f4 0x140ba13b0
namespace f4m_140ba13b0 {
void FUN_140b325a0(char*);
void FUN_141b41e60(char*);
extern char DAT_142d23f10[];
extern char DAT_142d23f28[];
extern char DAT_142d23fd8[];
extern char DAT_142d24028[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140ba13b0(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0xF8)) = DAT_142d23f28;
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0xE8)) = DAT_142d23fd8;
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0x18)) = DAT_142d24028;
    FUN_141b41e60((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d23f10;
    FUN_140b325a0(arg0);
}
}   // namespace f4m_140ba13b0

// @f4 0x140ba1780
namespace f4m_140ba1780 {
// src: modding community (BSFixedString: one pooled string pointer, compared by pointer)
struct BinkControlName {
    const char* data;
};

// src: reasoned layout: the object at +0x18 of the UI singleton, its count at +0x30
struct BinkMenuStack {
    uint8_t unk00[0x30];
    uint32_t count;  // 30

    bool HasEntries() const
    {
        return count != 0;
    }
};

// src: reasoned layout from this function (a UI singleton)
struct BinkUIView {
    void* unk00;
    void* unk08;
    void* unk10;
    BinkMenuStack* stack;  // 18
    uint8_t unk20[0x21];
    bool unk41;            // 41

    bool HasMenus() const
    {
        return stack ? stack->HasEntries() : false;
    }
};

extern BinkUIView* DAT_146593be8;

// src: modding community (InputEvent: its event type at +0x10; slot 2 gives the user-event name)
class BinkInputEvent {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const BinkControlName* GetUserEvent();  // slot 2

    void* unk08;
    int eventType;  // 10
};

const BinkControlName* FUN_140b040e0();  // the control name the menu waits for

// src: RTTI (.?AVPlayBinkMenu@@, its BSInputEventUser part); fields from this function
struct PlayBinkMenuInputView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    uint64_t unkE0;  // E0
    void* unkE8;
    uint32_t flagsF0;  // F0
};

// src: modding community (BSInputEventUser::ShouldHandleEvent, slot 1) and RTTI (PlayBinkMenu). Takes button
// (type 0) and type-3 events while the UI's stack has entries and the menu's flag is set; when the menu has a count
// at +0xE0 only the event whose name is the wanted control.
bool ShouldHandleEvent(PlayBinkMenuInputView* menu, BinkInputEvent* event)
{
    BinkUIView* ui = DAT_146593be8;
    if (ui->HasMenus() && !ui->unk41 && (menu->flagsF0 & 1)) {
        if (event->eventType == 0 || event->eventType == 3) {
            const BinkControlName* name = event->GetUserEvent();
            if (menu->unkE0 > 0 && name->data != FUN_140b040e0()->data) {
                return false;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ba1780

// @f4 0x140ba18d0
namespace f4m_140ba18d0 {
uint64_t FUN_14204bdf0();
uint64_t FUN_14204cb90(uint64_t, uint64_t, uint32_t);
uint64_t FUN_1412b95b0();

extern uint64_t DAT_1458d0ac8;

uint32_t FUN_140ba18d0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    if ((static_cast<uint8_t>((value1 >> 4)) & 1) == 0) {
        const uint64_t value2 = DAT_1458d0ac8;
        const uint64_t callResult1 = FUN_14204bdf0();
        const uint64_t callResult2 = FUN_14204cb90(value2, callResult1, 3);
        return 0;
    }
    const uint64_t callResult1 = FUN_1412b95b0();
    const uint64_t value3 = DAT_1458d0ac8;
    const uint64_t callResult2 = FUN_14204bdf0();
    FUN_14204cb90(value3, callResult2, 3);
    return 0;
}
}   // namespace f4m_140ba18d0

// @f4 0x140ba1920
namespace f4m_140ba1920 {
extern unsigned char DAT_1430a2050[];
void FUN_1400395c0(void*, void*);
void FUN_14003b0a0(void*, const char*, int) throw();
__forceinline void Help_1(void* apArg2, int apArg1)
{
    auto t1 = (void**)DAT_1430a2050;
    FUN_1400395c0(apArg2, ((((t1))))[(__int64)apArg1]);
}

__forceinline void Help_2(void*& apArg2, int& apArg1)
{
    Help_1(apArg2, apArg1);
}

static __forceinline bool Cond_1(int apArg1)
{
    return ((unsigned int)(apArg1 - 1)) > 4;
}

static __forceinline void Help_3(void* apArg2)
{
    FUN_14003b0a0(apArg2, "_", 0);
}

__forceinline bool Cond_2(int apArg1)
{
    return Cond_1(apArg1);
}

__forceinline void Help_4(void*& apArg2, int& apArg1)
{
    Help_3(apArg2);
    Help_2(apArg2, apArg1);
}

static __forceinline void Help_5(void* apArg2, int apArg1, bool& ret_p2)
{
    ret_p2 = true;
    Help_4(apArg2, apArg1);
}

bool FUN_140ba1920(int apArg1, void* apArg2)
{
    bool ret_p2;
    if (Cond_2(apArg1))
    {
        Help_5(apArg2, apArg1, ret_p2); goto exit_p2;
    }
    ret_p2 = false;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140ba1920

// @f4 0x140ba1980
namespace f4m_140ba1980 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140ba1980(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[1](arg0);
    return (result2 + 0x18);
}
}   // namespace f4m_140ba1980

// @f4 0x140ba19b0
namespace f4m_140ba19b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba19b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba19b0

// @f4 0x140ba1a30
namespace f4m_140ba1a30 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba1a30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba1a30

// @f4 0x140ba1ac0
namespace f4m_140ba1ac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba1ac0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba1ac0

// @f4 0x140ba1b10
namespace f4m_140ba1b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba1b10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba1b10

// @f4 0x140ba1b90
namespace f4m_140ba1b90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ba1b90(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba1b90

// @f4 0x140ba1bb0
namespace f4m_140ba1bb0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140ba1bb0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba1bb0

// @f4 0x140ba1d60
namespace f4m_140ba1d60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140ba1d60(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ba1d60

// @f4 0x140ba1db0
namespace f4m_140ba1db0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ba1db0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ba1db0

// @f4 0x140ba1e00
namespace f4m_140ba1e00 {
extern unsigned char DAT_145a68660[];
extern void* DAT_145a68650;
void* FUN_140ba20c0(void*, void*);

void FUN_140ba1e00(void* apArg1)
{
    if (DAT_145a68650 == 0)
    {
        DAT_145a68650 = FUN_140ba20c0(DAT_145a68660, apArg1);
    }
}
}   // namespace f4m_140ba1e00

// @f4 0x140ba1e30
namespace f4m_140ba1e30 {
extern unsigned char DAT_145a68660[];
extern void* DAT_145a68650;
void* FUN_140ba20c0(void*, void*);

void FUN_140ba1e30(void* apArg1)
{
    if (DAT_145a68650 == 0)
    {
        DAT_145a68650 = FUN_140ba20c0(DAT_145a68660, apArg1);
    }
}
}   // namespace f4m_140ba1e30

// @f4 0x140ba1e60
namespace f4m_140ba1e60 {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTEventSink<BinkMovieStoppedPlayingEvent>*>: tells whether two items are the same.
struct BSTEventSinkBinkMovieStoppedPlayingEventEqualFunctor {
    bool operator()(const BSTEventSinkBinkMovieStoppedPlayingEvent* a, const BSTEventSinkBinkMovieStoppedPlayingEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBinkMovieStoppedPlayingEventPtrArray& array, BSTEventSinkBinkMovieStoppedPlayingEvent*& key, BSTEventSinkBinkMovieStoppedPlayingEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBinkMovieStoppedPlayingEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ba1e60

// @f4 0x140ba1ec0
namespace f4m_140ba1ec0 {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBinkMovieStoppedPlayingEventPtrArray& array, BSTEventSinkBinkMovieStoppedPlayingEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBinkMovieStoppedPlayingEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ba1ec0

// @f4 0x140ba1f20
namespace f4m_140ba1f20 {
struct Manager140ba1f20 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ba1f20 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ba1f20* DAT_145a68650;
extern Source140ba1f20* DAT_1458cec18;
extern char DAT_145a68660[];
Manager140ba1f20* FUN_140ba20c0(void* storage, void* source);
void FUN_140ba2900(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ba1f20(void* item)
{
    Manager140ba1f20* manager = DAT_145a68650;
    if (manager == NULL)
    {
        manager = FUN_140ba20c0(DAT_145a68660, DAT_1458cec18->data);
        DAT_145a68650 = manager;
    }
    FUN_140ba2900(manager->items, item);
}
}   // namespace f4m_140ba1f20

// @f4 0x140ba1fb0
namespace f4m_140ba1fb0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ba1fb0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ba1fb0

// @f4 0x140ba1fe0
namespace f4m_140ba1fe0 {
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
struct LockedLists140BA1FE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140BA1FE0();
};

// Starts unlocked with empty lists.
LockedLists140BA1FE0::LockedLists140BA1FE0() : flag(false)
{
}
}   // namespace f4m_140ba1fe0
