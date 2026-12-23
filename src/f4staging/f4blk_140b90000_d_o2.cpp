// src/f4staging/f4blk_140b90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140b9d580
namespace f4m_140b9d580 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9d580(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9d580

// @f4 0x140b9d600
namespace f4m_140b9d600 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9d600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9d600

// @f4 0x140b9d690
namespace f4m_140b9d690 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b9d690(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b9d690

// @f4 0x140b9d6b0
namespace f4m_140b9d6b0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b9d6b0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b9d6b0

// @f4 0x140b9d700
namespace f4m_140b9d700 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9d700(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9d700

// @f4 0x140b9d750
namespace f4m_140b9d750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9d750(ManagedObject* const& object)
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
}   // namespace f4m_140b9d750

// @f4 0x140b9d7d0
namespace f4m_140b9d7d0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b9d7d0 { uint64_t key; void* value; ScatterEntry_140b9d7d0* next; };

struct ScatterTable_140b9d7d0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b9d7d0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b9d7d0* entries;

    __forceinline ScatterEntry_140b9d7d0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b9d7d0* result = 0;
        if (entries) {
            ScatterEntry_140b9d7d0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b9d7d0 {
    uint8_t pad0[0x20];
    ScatterTable_140b9d7d0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b9d7d0(Owner_140b9d7d0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b9d7d0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b9d7d0

// @f4 0x140b9da20
namespace f4m_140b9da20 {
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

// src: RTTI (.?AVPipboyPlayerInfoMenu@@)
class PipboyPlayerInfoMenu : public PipboySubMenu {
public:
    virtual ~PipboyPlayerInfoMenu() {}
};

// src: RTTI (slot 0 of PipboyPlayerInfoMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPlayerInfoMenu* object, unsigned int flags)
{
    object->PipboyPlayerInfoMenu::~PipboyPlayerInfoMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b9da20

// @f4 0x140b9daf0
namespace f4m_140b9daf0 {
struct ResourceEntry;
struct ResourceQueue;

struct ResourceCache
{
    ResourceQueue* Queue()
    {
        return reinterpret_cast<ResourceQueue*>(reinterpret_cast<unsigned char*>(this) + 0x200);
    }
};

extern ResourceCache* DAT_1458cd0a0;
void FUN_14000eea0(ResourceQueue* queue, ResourceEntry* entry, uint32_t priority);

struct ResourceVisitor
{
    uint32_t priority;

    bool FUN_140b9daf0(ResourceEntry* const& entry) const;
};

bool ResourceVisitor::FUN_140b9daf0(ResourceEntry* const& entry) const
{
    if (entry)
        FUN_14000eea0(DAT_1458cd0a0->Queue(), entry, priority);
    return false;
}
}   // namespace f4m_140b9daf0

// @f4 0x140b9db40
namespace f4m_140b9db40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9db40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9db40

// @f4 0x140b9db90
namespace f4m_140b9db90 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_140b9ff90(ConstructedObject* object);

extern const char DAT_142d23a28;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140b9db90(ConstructedObject* object)
{
    FUN_140b9ff90(object);
    object->vtable = &DAT_142d23a28;
    return object;
}
}   // namespace f4m_140b9db90
