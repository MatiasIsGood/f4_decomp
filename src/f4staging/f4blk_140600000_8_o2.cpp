// src/f4staging/f4blk_140600000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140608160
namespace f4m_140608160 {
extern "C" {
    typedef void (*VFn_140608160_vtable_offset10)(void* param_rcx, void* param_rdx);
}

struct FUN_140608160_Object {
    void* vtable;
    uint8_t unk08[0x8];
    VFn_140608160_vtable_offset10 func;
};

int32_t FUN_140608160(void* param_rcx, void* param_rdx)
{
    FUN_140608160_Object* obj_rdx = (FUN_140608160_Object*)param_rdx;
    void* vtable_ptr = *(void**)obj_rdx;
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref;

    VFn_140608160_vtable_offset10* vtable = (VFn_140608160_vtable_offset10*)vtable_ptr;
    vtable[0x10 / 8](param_rdx, param_rcx_deref_2);

    return 1;
}
}   // namespace f4m_140608160

// @f4 0x1406081b0
namespace f4m_1406081b0 {
// The owner keeps two destination lists near the end of its record. Stand-in
// fields are declared by name at their offsets.  src: reasoned name
struct BatchOwner {
    void* unused000;  // +0x000
    void* unused008;  // +0x008
    void* unused010;  // +0x010
    void* unused018;  // +0x018
    void* unused020;  // +0x020
    void* unused028;  // +0x028
    void* unused030;  // +0x030
    void* unused038;  // +0x038
    void* unused040;  // +0x040
    void* unused048;  // +0x048
    void* unused050;  // +0x050
    void* unused058;  // +0x058
    void* unused060;  // +0x060
    void* unused068;  // +0x068
    void* unused070;  // +0x070
    void* unused078;  // +0x078
    void* unused080;  // +0x080
    void* unused088;  // +0x088
    void* unused090;  // +0x090
    void* unused098;  // +0x098
    void* unused0A0;  // +0x0A0
    void* unused0A8;  // +0x0A8
    void* unused0B0;  // +0x0B0
    void* unused0B8;  // +0x0B8
    void* unused0C0;  // +0x0C0
    void* unused0C8;  // +0x0C8
    void* unused0D0;  // +0x0D0
    void* unused0D8;  // +0x0D8
    void* unused0E0;  // +0x0E0
    void* unused0E8;  // +0x0E8
    void* unused0F0;  // +0x0F0
    void* unused0F8;  // +0x0F8
    void* unused100;  // +0x100
    void* unused108;  // +0x108
    void* unused110;  // +0x110
    void* unused118;  // +0x118
    void* unused120;  // +0x120
    void* unused128;  // +0x128
    void* unused130;  // +0x130
    void* unused138;  // +0x138
    void* primaryList;    // +0x140
    void* secondaryList;  // +0x148
};

// A counted batch of entries handed to the owner.  src: reasoned name
struct EntryBatch {
    uint32_t count;  // +0x00
    void* entries;   // +0x08

    // Copies this batch into both of the owner's destination lists.  src: reasoned name
    bool DistributeTo(BatchOwner* owner);
};

extern "C" void FUN_1404c3d90(void* list, uint32_t count, void* entries, uint32_t flags);

bool EntryBatch::DistributeTo(BatchOwner* owner) {
    if (owner->primaryList) {
        FUN_1404c3d90(owner->primaryList, count, entries, 0);
    }
    if (owner->secondaryList) {
        FUN_1404c3d90(owner->secondaryList, count, entries, 0);
    }
    return true;
}
}   // namespace f4m_1406081b0

// @f4 0x1406083e0
namespace f4m_1406083e0 {
class MemoryManager;
void FUN_1406083e0(int64_t *a1);
class MemoryManager {
    friend void FUN_1406083e0(int64_t *a1);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_140607b20(uint8_t *);

void FUN_141b41e60(uint8_t *);

inline uint8_t *&Slot_FUN_1406083e0(int64_t *a1)
{
    return *(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8);
}

void FUN_1406083e0(int64_t *a1)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *self;
    uint8_t *this_00;
    int v3;

    v1 = *(int64_t *)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8);
    if (v1 != 0) {
        this_00 = *(uint8_t **)(v1 + 0x58);
        if (this_00 != (uint8_t *)0x0) {
            v3 = *(int *)(v1 + 0x3c);
            while (v3 != 0) {
                v3 = v3 + -1;
                if (*(int64_t *)(this_00 + 0x10) != 0) {
                    v2 = *(uint8_t **)(this_00 + 8);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                    }
                    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
                    *(uint64_t *)(this_00 + 0x10) = 0;
                    FUN_141b41e60(this_00);
                }
                this_00 = this_00 + 0x18;
            }
        }
        else {
            *(uint32_t *)(v1 + 0x3c) = 0;
        }
        *(uint32_t *)(v1 + 0x40) = *(uint32_t *)(v1 + 0x3c);
        *(uint32_t *)(v1 + 0x44) = *(uint32_t *)(v1 + 0x3c);
        if (*(int *)(Slot_FUN_1406083e0(a1) + 0xc) - *(int *)(Slot_FUN_1406083e0(a1) + 0x10) == 0) {
            self = Slot_FUN_1406083e0(a1);
            if (self != (uint8_t *)0x0) {
                FUN_140607b20(self);
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(self), false);
            }
            Slot_FUN_1406083e0(a1) = 0;
        }
    }
    return;
}
}   // namespace f4m_1406083e0

// @f4 0x140608540
namespace f4m_140608540 {
class MemoryManager;
void FUN_140608540(int64_t *a1);
class MemoryManager {
public:
    void Deallocate(void *, bool);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_140607b20(uint8_t *);

void FUN_141b0f450(char *, uint32_t *);
void FUN_141b41e60(uint8_t *);

inline bool IsEmpty(uint8_t *p)
{
    return *(int *)(p + 0x3c) == *(int *)(p + 0x40);
}

inline void DeleteEntry(uint8_t *p)
{
    if (p != (uint8_t *)0x0) {
        FUN_140607b20(p);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(p), false);
    }
}

void FUN_140608540(int64_t *a1)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *this_00;
    int v3;

    v1 = *(int64_t *)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8);
    if (v1 != 0) {
        this_00 = *(uint8_t **)(v1 + 0x28);
        if (this_00 != (uint8_t *)0x0) {
            v3 = *(int *)(v1 + 0xc);
            while (v3 != 0) {
                v3 = v3 + -1;
                if (*(int64_t *)(this_00 + 0x10) != 0) {
                    v2 = *(uint8_t **)(this_00 + 8);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450((char *)(&DAT_1438cc980),(uint32_t *)&DAT_1438cce00);
                    }
                    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
                    *(uint64_t *)(this_00 + 0x10) = 0;
                    FUN_141b41e60(this_00);
                }
                this_00 = this_00 + 0x18;
            }
        }
        else {
            *(uint32_t *)(v1 + 0xc) = 0;
        }
        *(uint32_t *)(v1 + 0x10) = *(uint32_t *)(v1 + 0xc);
        *(uint32_t *)(v1 + 0x14) = *(uint32_t *)(v1 + 0xc);
        if (*(int *)(*(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8) + 0x3c) - *(int *)(*(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8) + 0x40) == 0) {
            DeleteEntry(*(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8));
            *(uint64_t *)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8) = 0;
        }
    }
    return;
}
}   // namespace f4m_140608540

// @f4 0x140608780
namespace f4m_140608780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140608780(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140608780

// @f4 0x140608800
namespace f4m_140608800 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140608800(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140608800

// @f4 0x140608880
namespace f4m_140608880 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140608880(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140608880

// @f4 0x140608900
namespace f4m_140608900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140608900(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140608900

// @f4 0x140608990
namespace f4m_140608990 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140608990(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140608990

// @f4 0x1406089e0
namespace f4m_1406089e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406089e0(ManagedObject* const& object)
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
}   // namespace f4m_1406089e0

// @f4 0x140608a60
namespace f4m_140608a60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140608a60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140608a60

// @f4 0x140608a80
namespace f4m_140608a80 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140608a80(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140608a80

// @f4 0x140608af0
namespace f4m_140608af0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_140608af0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140608af0

// @f4 0x140608b40
namespace f4m_140608b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140608b40(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140608b40

// @f4 0x140608bc0
namespace f4m_140608bc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140608bc0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140608bc0

// @f4 0x140608c10
namespace f4m_140608c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140608c10(ManagedObject* const& object)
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
}   // namespace f4m_140608c10

// @f4 0x140608ce0
namespace f4m_140608ce0 {
struct Target_140608ce0
{
    char pad000[0x16c];
    uint32_t flags;         // 0x16c
    uint32_t type;          // 0x170

    bool IsDisabled() const { return (flags >> 1) & 1; }
};

struct Source_140608ce0
{
    uint32_t type;          // 0x00
};

struct Owner_140608ce0
{
    char pad000[0xa8];
    char member[1];         // 0xa8
};

struct Holder_140608ce0
{
    Owner_140608ce0* owner;     // 0x00
};

void FUN_140054d90(void* member, Target_140608ce0* target, float value);

struct Context_140608ce0
{
    Source_140608ce0* source;   // 0x00
    Holder_140608ce0* holder;   // 0x08
};

int FUN_140608ce0(Context_140608ce0* context, Target_140608ce0* target)
{
    if (target)
    {
        uint32_t type = context->source->type;
        if (type == 10 || target->type == type)
        {
            if (!target->IsDisabled())
                FUN_140054d90(context->holder->owner->member, target, 0.0f);
        }
    }
    return 1;
}
}   // namespace f4m_140608ce0

// @f4 0x140608d50
namespace f4m_140608d50 {
struct IdentifiedEntry {
    uint8_t unknown00[0x1c];
    uint16_t id;
};

struct IdentifiedEntryList {
    uint8_t unknown00[0x10];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        IdentifiedEntry** current;
        Iterator(IdentifiedEntry** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        IdentifiedEntry* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(entryCount.size == 0 ? 0 : static_cast<IdentifiedEntry**>(entries.data)); }
    Iterator end() { return Iterator(entryCount.size == 0 ? 0 : static_cast<IdentifiedEntry**>(entries.data) + entryCount.size); }
};

struct FindEntryByIdQuery {
    const uint16_t* id;
    IdentifiedEntry** found;
};

struct FindEntryByIdVisitor {
    uint32_t* keepGoing;
    FindEntryByIdQuery* query;

    uint32_t Visit(IdentifiedEntryList* list);
};

// src: reasoned name (scans the list for the entry with the wanted id; keeps going while nothing is found)
uint32_t FindEntryByIdVisitor::Visit(IdentifiedEntryList* list)
{
    uint32_t* result = keepGoing;
    FindEntryByIdQuery* search = query;
    for (IdentifiedEntryList::Iterator it = list->begin(), end = list->end(); it != end; ++it) {
        IdentifiedEntry* entry = *it;
        if (entry->id == *search->id)
            *search->found = entry;
        *result = *search->found == 0;
        if (*result != 1)
            break;
    }
    return *keepGoing;
}
}   // namespace f4m_140608d50

// @f4 0x140608df0
namespace f4m_140608df0 {
typedef uint64_t code_t(...);

struct Array
{
    uint64_t** data;    // +0x10
    uint32_t capacity;  // +0x18
    uint32_t reserved;  // +0x1c
    uint32_t size;      // +0x20
    bool empty() const { return size == 0; }
    uint64_t** begin() const { return empty() ? 0 : data; }
    uint64_t** end() const { return empty() ? 0 : data + size; }
};

uint64_t FUN_140608df0(uint64_t* a1, void* a2)
{
    Array* arr = (Array*)((uint8_t*)a2 + 0x10);
    uint64_t* target = (uint64_t*)*a1;
    uint64_t result = 1;
    for (uint64_t* element : *arr)
    {
        ((code_t**)*element)[2](element, *(uint64_t*)*target);
    }
    return result;
}
}   // namespace f4m_140608df0

// @f4 0x140608fd0
namespace f4m_140608fd0 {
struct Element_140608fd0
{
    void* object;              
    uint64_t name;             
};

struct ElementArray_140608fd0 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct VtableSlot_140608fd0
{
    void* vtable;              
};

extern "C" int DAT_1458d4178;
extern "C" char DAT_142c4bb83;
extern "C" uint64_t DAT_1458d4170;
extern "C" void* DAT_142b57d10;
extern "C" void* DAT_142c496c8;

extern "C" void FUN_141b41d40(void* dest, const char* text);
extern "C" void FUN_141b41d70(void* dest, const void* src);
extern "C" void FUN_142936bcc(void* target);

uint32_t FUN_140608fd0(ElementArray_140608fd0* array, void* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(Element_140608fd0));
    reinterpret_cast<VtableSlot_140608fd0*>(&allocator)->vtable = &DAT_142c496c8;
    if (index != uint32_t(-1))
    {
        Element_140608fd0* element = static_cast<Element_140608fd0*>(array->data) + index;
        if (element != 0)
        {
            if ((DAT_1458d4178 & 1) == 0)
            {
                DAT_1458d4178 |= 1;
                FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
                FUN_142936bcc(&DAT_142b57d10);
            }
            element->object = object;
            FUN_141b41d70(&element->name, &DAT_1458d4170);
        }
    }
    return index;
}
}   // namespace f4m_140608fd0
