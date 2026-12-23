// src/f4staging/f4blk_140b90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140b9a8a0
namespace f4m_140b9a8a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9a8a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9a8a0

// @f4 0x140b9a920
namespace f4m_140b9a920 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9a920(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9a920

// @f4 0x140b9a9b0
namespace f4m_140b9a9b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b9a9b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b9a9b0

// @f4 0x140b9a9d0
namespace f4m_140b9a9d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b9a9d0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b9a9d0

// @f4 0x140b9aa20
namespace f4m_140b9aa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9aa20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9aa20

// @f4 0x140b9aa70
namespace f4m_140b9aa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9aa70(ManagedObject* const& object)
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
}   // namespace f4m_140b9aa70

// @f4 0x140b9ac10
namespace f4m_140b9ac10 {
struct Args_140b9ac10 {
    int* first;
    int* second;
    void* third;
};

void FUN_140b9acc0(void* self, Args_140b9ac10* args);

void FUN_140b9ac10(void* self, int first, int second, void* third)
{
    Args_140b9ac10 args;
    args.first = &first;
    args.second = &second;
    args.third = third;
    FUN_140b9acc0(self, &args);
}
}   // namespace f4m_140b9ac10

// @f4 0x140b9ac50
namespace f4m_140b9ac50 {
struct ObjectWithValue28
{
    char pad00[0x18];
    void** items;           // 0x18
};

uint32_t ReadValue28(const ObjectWithValue28* object) throw();

void FUN_140b99a10(void* target, void* item) throw();

class Menu_140b9ac50
{
public:
    void FUN_140b9ac50(void* target);

    char pad00[0xb0];
    ObjectWithValue28* list;    // 0xb0
};

void Menu_140b9ac50::FUN_140b9ac50(void* target)
{
    for (uint32_t i = 0; i < ReadValue28(list); ++i)
        FUN_140b99a10(target, list->items[i]);
}
}   // namespace f4m_140b9ac50

// @f4 0x140b9aea0
namespace f4m_140b9aea0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b9aea0 { uint64_t key; void* value; ScatterEntry_140b9aea0* next; };

struct ScatterTable_140b9aea0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b9aea0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b9aea0* entries;

    __forceinline ScatterEntry_140b9aea0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b9aea0* result = 0;
        if (entries) {
            ScatterEntry_140b9aea0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140b9aea0 {
    uint8_t pad0[0x20];
    ScatterTable_140b9aea0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b9aea0(Owner_140b9aea0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b9aea0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b9aea0

// @f4 0x140b9af30
namespace f4m_140b9af30 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b9af30 { uint64_t key; void* value; ScatterEntry_140b9af30* next; };

struct ScatterTable_140b9af30 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b9af30* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b9af30* entries;

    __forceinline ScatterEntry_140b9af30* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b9af30* result = 0;
        if (entries) {
            ScatterEntry_140b9af30* e = &entries[hash & (capacity - 1)];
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

struct Owner_140b9af30 {
    uint8_t pad0[0x20];
    ScatterTable_140b9af30 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b9af30(Owner_140b9af30* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b9af30* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b9af30

// @f4 0x140b9afc0
namespace f4m_140b9afc0 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b9afc0(char* arg0, char* arg1)
{
    FUN_141b41d70(arg1, (arg0 + 0x18));
    return arg1;
}
}   // namespace f4m_140b9afc0

// @f4 0x140b9afe0
namespace f4m_140b9afe0 {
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

// src: RTTI (.?AVPipboyQuestMenu@@)
class PipboyQuestMenu : public PipboySubMenu {
public:
    virtual ~PipboyQuestMenu() {}
};

// src: RTTI (slot 0 of PipboyQuestMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyQuestMenu* object, unsigned int flags)
{
    object->PipboyQuestMenu::~PipboyQuestMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b9afe0
