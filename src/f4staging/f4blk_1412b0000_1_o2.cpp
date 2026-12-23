// src/f4staging/f4blk_1412b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1412b1380
namespace f4m_1412b1380 {
void FUN_141b41d40(char**, const char*);
void FUN_142936bcc(char*);
void FUN_1412b1720(char*);
char* FUN_140b03dc0();
char* FUN_14204c2d0(char*);
void FUN_14204cb90(char*, char*, uint32_t);
extern char DAT_142bcaa20[];
extern char DAT_142bcbf90[];
extern char* DAT_1458d0ac8;
extern char* DAT_145a65830;
extern char* DAT_145a67198;
extern uint32_t DAT_145a65838;
extern uint32_t DAT_145a671a0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_1412b1380(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a671a0;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a671a0 = value2;
        FUN_141b41d40(&DAT_145a67198, "Accept");
        FUN_142936bcc(DAT_142bcbf90);
    }
    char* value6 = DAT_145a67198;
    char* value7 = *reinterpret_cast<char**>(arg1);
    if (value7 != value6) {
        uint32_t value8 = DAT_145a65838;
        if ((value8 & 1) == 0) {
            uint32_t value9 = value8 | 1;
            DAT_145a65838 = value9;
            FUN_141b41d40(&DAT_145a65830, "Activate");
            FUN_142936bcc(DAT_142bcaa20);
        }
        char* value13 = DAT_145a65830;
        char* value14 = *reinterpret_cast<char**>(arg1);
        if (value14 != value13) {
            char* result16 = FUN_140b03dc0();
            char* value17 = *reinterpret_cast<char**>(result16);
            char* value18 = *reinterpret_cast<char**>(arg1);
            if (value18 == value17) {
                char* value19 = DAT_1458d0ac8;
                char* result20 = FUN_14204c2d0(value17);
                FUN_14204cb90(value19, result20, 3);
                return true;
            }
            return false;
        }
        FUN_1412b1720(arg0);
        return true;
    }
    FUN_1412b1720(arg0);
    return true;
}
}   // namespace f4m_1412b1380

// @f4 0x1412b1470
namespace f4m_1412b1470 {
void FUN_142110390(void*, const char*, int);

void FUN_1412b1470(void* apArg1)
{
    FUN_142110390(apArg1, "Accept", 0);
    FUN_142110390(apArg1, "Cancel", 1);
}
}   // namespace f4m_1412b1470

// @f4 0x1412b14b0
namespace f4m_1412b14b0 {
class BSFixedString;

// Arguments of a call from the menu's movie into code; the user data holds the function index given at registration.
struct FunctionParams {
    void* returnValue;
    void* movie;
    void* thisValue;
    void* argsWithThis;
    void* args;
    uint32_t argCount;
    void* userData;

    uint32_t GetFunctionIndex() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(userData)); }
};

struct UIMessageQueue {
    void FUN_14204cb90(const BSFixedString& menuName, uint32_t message);
};

extern UIMessageQueue* DAT_1458d0ac8;
const BSFixedString& FUN_14204c2d0();

class SleepWaitMenu {
public:
    void FUN_1412b14b0(const FunctionParams& params);
    void FUN_1412b1720();
};

// Dispatches the menu's code functions by index: 0 runs the menu's handler, 1 queues message 3 (hide) for the menu.
void SleepWaitMenu::FUN_1412b14b0(const FunctionParams& params)
{
    switch (params.GetFunctionIndex()) {
    case 0:
        FUN_1412b1720();
        break;
    case 1: {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->FUN_14204cb90(FUN_14204c2d0(), 3);
        break;
    }
    }
}
}   // namespace f4m_1412b14b0

// @f4 0x1412b1650
namespace f4m_1412b1650 {
struct Record_1412b1650
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int field20;
    unsigned short field24;
    unsigned char value;
};

// src: reasoned - copies a byte into the record and returns zero.
int CopyRecordByte(Record_1412b1650* record, const unsigned char* value)
{
    record->value = *value;
    return 0;
}
}   // namespace f4m_1412b1650

// @f4 0x1412b1660
namespace f4m_1412b1660 {
struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
};

extern void* DAT_1458d0ac0;
void FUN_140d1dca0(void*, void*, int, int) throw();
void FUN_1420b1d20(void*, void*, int, const char*, void*, __int64, unsigned char) throw();
void FUN_1420b9c80(void*, void*, void*) throw();

struct StackObj40
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;

    bool HasManagedValue() const throw()
    {
        return ((m8 >> 6) & 1) != 0;
    }

    ~StackObj40() throw()
    {
        if (HasManagedValue())
        {
            FUN_1420b9c80(m0, this, m10);
        }
    }
};

void FUN_1412b1660(Object* apArg1)
{
    unsigned char tmp[272];
    if (((unsigned int)((apArg1->m28 & 0x8f) - 8)) <= 3)
    {
        FUN_140d1dca0(DAT_1458d0ac0, tmp, 0x104, 0);
        void* value2 = apArg1->m30;
        void* value3 = apArg1->m20;
        StackObj40 tmp2;
        tmp2.m0 = 0;
        tmp2.m10 = tmp;
        int value4 = apArg1->m28;
        tmp2.m8 = 6;
        FUN_1420b1d20(value3, value2, 0, "SetCurrentTime", &tmp2, 1, ((value4 & 0x8f) == 0xa));
    }
}
}   // namespace f4m_1412b1660

// @f4 0x1412b18d0
namespace f4m_1412b18d0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1412b18d0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1412b18d0

// @f4 0x1412b1900
namespace f4m_1412b1900 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1412b1900(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1412b1900

// @f4 0x1412b1920
namespace f4m_1412b1920 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145adc488;
extern EventSource DAT_145adc430;
void FUN_142bf5410();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_1412b1920()
{
	if (!(DAT_145adc488 & 1))
	{
		DAT_145adc488 |= 1;
		DAT_145adc430.kLock.owningThread = 0;
		DAT_145adc430.kLock.lockCount = 0;
		(void)DAT_145adc430.kLock;
		InitArray(&DAT_145adc430.kSinks);
		InitArray(&DAT_145adc430.kPendingRegister);
		InitArray(&DAT_145adc430.kPendingUnregister);
		DAT_145adc430.ucNotifying = 0;
		FUN_142936bcc(FUN_142bf5410);
	}
	return &DAT_145adc430;
}
}   // namespace f4m_1412b1920

// @f4 0x1412b19c0
namespace f4m_1412b19c0 {
char* FUN_1412b1920();
void FUN_1412b2400(char*, uint8_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412b19c0(uint8_t arg0)
{
    uint8_t out1;
    out1 = arg0;
    char* result1 = FUN_1412b1920();
    FUN_1412b2400(result1, &out1);
}
}   // namespace f4m_1412b19c0

// @f4 0x1412b1a00
namespace f4m_1412b1a00 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b1a00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b1a00

// @f4 0x1412b1a80
namespace f4m_1412b1a80 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b1a80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b1a80

// @f4 0x1412b1b10
namespace f4m_1412b1b10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412b1b10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412b1b10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412b1b10* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1412b1b10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412b1b10(void* context, Entry1412b1b10** item)
{
    EntryManager1412b1b10* manager = DAT_1438ccfd0;
    Entry1412b1b10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412b1b10

// @f4 0x1412b1b60
namespace f4m_1412b1b60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412b1b60(ManagedObject* const& object)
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
}   // namespace f4m_1412b1b60

// @f4 0x1412b1be0
namespace f4m_1412b1be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412b1be0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412b1be0

// @f4 0x1412b1c00
namespace f4m_1412b1c00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412b1c00(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412b1c00

// @f4 0x1412b1c70
namespace f4m_1412b1c70 {
struct EntryFilter1412b1c70 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1412b1c70(const EntryFilter1412b1c70* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412b1c70

// @f4 0x1412b1cb0
namespace f4m_1412b1cb0 {
// One weapon equipped on an actor.  src: PDB 1.10.155
struct EquippedWeapon;

// The game's fixed-allocation array.  src: PDB 1.10.155
template <class T> struct BSScrapArray;

// BSTArray<EquippedWeapon, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
void FUN_1400115b0(BSScrapArray<EquippedWeapon>* arArray, const EquippedWeapon* arEquippedWeapon);

// The functor the weapon walk fills; it owns the array the lambda appends to.  src: reasoned
struct EquippedWeaponCollector
{
    BSScrapArray<EquippedWeapon>* arEquippedWeaponArray;   // src: PDB 1.10.155
};

// The lambda's closure: it captures the collector functor by pointer.  src: reasoned
struct EquippedWeaponCollectorLambda
{
    const EquippedWeaponCollector* arFunctor;   // src: PDB 1.10.155
};

// <lambda_5dc8ed8761222225c1d82e55fdd552cb>::operator(): appends the weapon to the collector's array.  src: PDB 1.10.155
__int64 FUN_1412b1cb0(const EquippedWeaponCollectorLambda* self, const EquippedWeapon* arEquippedWeapon)
{
    FUN_1400115b0(self->arFunctor->arEquippedWeaponArray, arEquippedWeapon);
    return 1;
}
}   // namespace f4m_1412b1cb0

// @f4 0x1412b1cf0
namespace f4m_1412b1cf0 {
struct Form_1412b1cf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1412b1cf0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1412b1cf0** form);

struct Functor_1412b1cf0
{
    const uint8_t* formType;
    Collector_1412b1cf0** collector;

    uint32_t operator()(Form_1412b1cf0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1412b1cf0(Functor_1412b1cf0* self, Form_1412b1cf0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1412b1cf0

// @f4 0x1412b1d50
namespace f4m_1412b1d50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1412b1d50(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412b1d50

// @f4 0x1412b1da0
namespace f4m_1412b1da0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1412b1da0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412b1da0

// @f4 0x1412b1df0
namespace f4m_1412b1df0 {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HoursPassed::Event>*, BSTEventSink<HoursPassed::Event>*>: tells whether two items are the same.
struct BSTEventSinkHoursPassed_EventEqualFunctor {
    bool operator()(const BSTEventSinkHoursPassed_Event* a, const BSTEventSinkHoursPassed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHoursPassed_EventPtrArray& array, BSTEventSinkHoursPassed_Event*& key, BSTEventSinkHoursPassed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHoursPassed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412b1df0

// @f4 0x1412b1e50
namespace f4m_1412b1e50 {
struct BSTEventSinkHoursPassed_Event;  // BSTEventSink<HoursPassed::Event>

// BSTArray<BSTEventSink<HoursPassed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHoursPassed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHoursPassed_EventPtrArray& array, BSTEventSinkHoursPassed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHoursPassed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412b1e50

// @f4 0x1412b1eb0
namespace f4m_1412b1eb0 {
struct RegistryEntry;
struct RegistryStorage;
struct RegistryKey;

struct Registry
{
    void* methods;
    void* owner;
    RegistryEntry* entries;
};

extern Registry* DAT_145adc2e0;
extern Registry* DAT_1458cec18;
extern RegistryStorage DAT_145adc2f0;

Registry* FUN_1412a9780(RegistryStorage* storage, RegistryEntry** sourceEntries);
RegistryEntry* FUN_1412b2710(RegistryEntry** entries, const RegistryKey* key);

RegistryEntry* FUN_1412b1eb0(const RegistryKey* key)
{
    Registry* registry = DAT_145adc2e0;
    if (!registry)
    {
        registry = FUN_1412a9780(&DAT_145adc2f0, &DAT_1458cec18->entries);
        DAT_145adc2e0 = registry;
    }

    return FUN_1412b2710(&registry->entries, key);
}
}   // namespace f4m_1412b1eb0

// @f4 0x1412b1f20
namespace f4m_1412b1f20 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1412b1f20(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1412b1f20

// @f4 0x1412b1f70
namespace f4m_1412b1f70 {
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
struct LockedLists1412B1F70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412B1F70();
};

// Starts unlocked with empty lists.
LockedLists1412B1F70::LockedLists1412B1F70() : flag(false)
{
}
}   // namespace f4m_1412b1f70

// @f4 0x1412b1fe0
namespace f4m_1412b1fe0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_1412b2340(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the SleepWaitMenu creator with the UI, creating the UI on first use.  src: STRING "SleepWaitMenu"
Registration* FUN_1412b1fe0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "SleepWaitMenu", FUN_1412b2340, argument);
    return registration;
}
}   // namespace f4m_1412b1fe0
