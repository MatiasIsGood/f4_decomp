// src/f4staging/f4blk_140b80000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140b853c0
namespace f4m_140b853c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b853c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b853c0

// @f4 0x140b85440
namespace f4m_140b85440 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b85440(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b85440

// @f4 0x140b854d0
namespace f4m_140b854d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b854d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b854d0

// @f4 0x140b854f0
namespace f4m_140b854f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b854f0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b854f0

// @f4 0x140b85540
namespace f4m_140b85540 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b85540(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b85540

// @f4 0x140b85590
namespace f4m_140b85590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b85590(ManagedObject* const& object)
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
}   // namespace f4m_140b85590

// @f4 0x140b85640
namespace f4m_140b85640 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b85640 { uint64_t key; void* value; ScatterEntry_140b85640* next; };

struct ScatterTable_140b85640 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b85640* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b85640* entries;

    __forceinline ScatterEntry_140b85640* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b85640* result = 0;
        if (entries) {
            ScatterEntry_140b85640* e = &entries[hash & (capacity - 1)];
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

struct Owner_140b85640 {
    uint8_t pad0[0x20];
    ScatterTable_140b85640 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b85640(Owner_140b85640* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b85640* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b85640

// @f4 0x140b856d0
namespace f4m_140b856d0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b856d0 { uint64_t key; void* value; ScatterEntry_140b856d0* next; };

struct ScatterTable_140b856d0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b856d0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b856d0* entries;

    __forceinline ScatterEntry_140b856d0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b856d0* result = 0;
        if (entries) {
            ScatterEntry_140b856d0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140b856d0 {
    uint8_t pad0[0x20];
    ScatterTable_140b856d0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b856d0(Owner_140b856d0* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b856d0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b856d0

// @f4 0x140b85760
namespace f4m_140b85760 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b85760 { uint64_t key; void* value; ScatterEntry_140b85760* next; };

struct ScatterTable_140b85760 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b85760* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b85760* entries;

    __forceinline ScatterEntry_140b85760* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b85760* result = 0;
        if (entries) {
            ScatterEntry_140b85760* e = &entries[hash & (capacity - 1)];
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

struct Owner_140b85760 {
    uint8_t pad0[0x20];
    ScatterTable_140b85760 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b85760(Owner_140b85760* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b85760* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b85760

// @f4 0x140b85840
namespace f4m_140b85840 {
void FUN_141b42770(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b85840(char* arg0, char* arg1)
{
    FUN_141b42770(arg1, (arg0 + 0x18));
    return arg1;
}
}   // namespace f4m_140b85840

// @f4 0x140b85860
namespace f4m_140b85860 {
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

// src: RTTI (slot 0 of BSTEventSink<PipboyValueChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PipboyValueChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PipboyValueChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b85860

// @f4 0x140b858b0
namespace f4m_140b858b0 {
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

// src: RTTI (.?AVPipboyLogMenu@@)
class PipboyLogMenu : public PipboySubMenu {
public:
    virtual ~PipboyLogMenu() {}
};

// src: RTTI (slot 0 of PipboyLogMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyLogMenu* object, unsigned int flags)
{
    object->PipboyLogMenu::~PipboyLogMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b858b0

// @f4 0x140b85990
namespace f4m_140b85990 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b85990(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b85990

// @f4 0x140b859e0
namespace f4m_140b859e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b859e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b859e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b859e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b859e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b859e0(void* context, Entry140b859e0** item)
{
    EntryManager140b859e0* manager = DAT_1458cd0a0;
    Entry140b859e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b859e0

// @f4 0x140b85a30
namespace f4m_140b85a30 {
struct Object;
struct Owner;
Owner* FUN_140b88540(Object* object);
void FUN_140b8c830(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140b85a30(Object* object)
{
    FUN_140b8c830(FUN_140b88540(object), object);
}
}   // namespace f4m_140b85a30

// @f4 0x140b85a60
namespace f4m_140b85a60 {
struct Object;
struct Owner;
Owner* FUN_140b88540(Object* object);
void FUN_140b8ce60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140b85a60(Object* object)
{
    FUN_140b8ce60(FUN_140b88540(object), object);
}
}   // namespace f4m_140b85a60

// @f4 0x140b85a90
namespace f4m_140b85a90 {
// An empty tag object.
struct Tag140b85a90 {
};
// Get the target.
void* FUN_140b88540();
void FUN_140b8beb0(void* target, const Tag140b85a90& tag);

void FUN_140b85a90()
{
    FUN_140b8beb0(FUN_140b88540(), Tag140b85a90());
}
}   // namespace f4m_140b85a90

// @f4 0x140b85ac0
namespace f4m_140b85ac0 {
struct Object;
struct Owner;
Owner* FUN_140b885e0(Object* object);
void FUN_140b8cb90(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140b85ac0(Object* object)
{
    FUN_140b8cb90(FUN_140b885e0(object), object);
}
}   // namespace f4m_140b85ac0

// @f4 0x140b85af0
namespace f4m_140b85af0 {
struct Object;
struct Owner;
Owner* FUN_140b885e0(Object* object);
void FUN_140b8d1a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140b85af0(Object* object)
{
    FUN_140b8d1a0(FUN_140b885e0(object), object);
}
}   // namespace f4m_140b85af0

// @f4 0x140b85b20
namespace f4m_140b85b20 {
// An empty tag object.
struct Tag140b85b20 {
};
// Get the target.
void* FUN_140b885e0();
void FUN_140b8c4b0(void* target, const Tag140b85b20& tag);

void FUN_140b85b20()
{
    FUN_140b8c4b0(FUN_140b885e0(), Tag140b85b20());
}
}   // namespace f4m_140b85b20

// @f4 0x140b85b50
namespace f4m_140b85b50 {
struct Object;
struct Owner;
Owner* FUN_140b88680(Object* object);
void FUN_140b8c9e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140b85b50(Object* object)
{
    FUN_140b8c9e0(FUN_140b88680(object), object);
}
}   // namespace f4m_140b85b50

// @f4 0x140b85b80
namespace f4m_140b85b80 {
struct Object;
struct Owner;
Owner* FUN_140b88680(Object* object);
void FUN_140b8d000(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140b85b80(Object* object)
{
    FUN_140b8d000(FUN_140b88680(object), object);
}
}   // namespace f4m_140b85b80

// @f4 0x140b85bb0
namespace f4m_140b85bb0 {
struct Vec3_140b85bb0 {
    float x;
    float y;
    float z;
};

struct EventData_140b85bb0 {
    Vec3_140b85bb0 a;
    Vec3_140b85bb0 b;
    Vec3_140b85bb0 c;
};

void* FUN_140b88680();
void FUN_140b8c1b0(void* source, EventData_140b85bb0* data);

void FUN_140b85bb0(const Vec3_140b85bb0* a, const Vec3_140b85bb0* b, const Vec3_140b85bb0* c)
{
    EventData_140b85bb0 data;
    data.a.x = a->x;
    data.a.y = a->y;
    data.a.z = a->z;
    data.b.x = b->x;
    data.b.y = b->y;
    data.b.z = b->z;
    data.c.x = c->x;
    data.c.y = c->y;
    data.c.z = c->z;
    FUN_140b8c1b0(FUN_140b88680(), &data);
}
}   // namespace f4m_140b85bb0

// @f4 0x140b85c30
namespace f4m_140b85c30 {
extern uint8_t DAT_142d221c8[];
void FUN_140b9ff90();
void FUN_142114320(uint64_t);
void FUN_140b88e30();

uint64_t * FUN_140b85c30(uint64_t *argument1)

{
  FUN_140b9ff90();
  *argument1 = (uint64_t)DAT_142d221c8;
  FUN_142114320((uint64_t)(argument1 + 3));
  argument1[6] = 0;
  *(uint32_t *)(argument1 + 7) = 0;
  argument1[10] = 0;
  *(uint32_t *)(argument1 + 0xb) = 0xffffffff;
  *(uint16_t *)((int64_t)argument1 + 0x5c) = 0;
  FUN_140b88e30();
  return argument1;
}
}   // namespace f4m_140b85c30

// @f4 0x140b85c80
namespace f4m_140b85c80 {
// The event-sink handle embedded in the menu.  src: reasoned name
struct EventSinkHandle
{
    void* m_pObject;        // +0x00
    uint8_t m_auGap08[0x10];
};

// Pipboy map menu layout; the name comes from its RTTI vtable.  src: RTTI
struct PipboyMapMenu
{
    void* m_pVtable;              // +0x00
    uint8_t m_auGap08[0x10];
    EventSinkHandle m_sink;       // +0x18
    void* m_pOverflowList;        // +0x30
    uint32_t m_uiFlags;           // +0x38
    uint8_t m_auGap3c[0x04];
    void* m_pOverflowExtra;       // +0x40
};

extern "C" void FUN_140b88eb0(void* self);
extern "C" void FUN_141b0f450(void* heap, uint32_t* state);
extern "C" void* FUN_1420b9c80(void* value, void** ppSlot, void* extra);
extern "C" void FUN_1421143f0(void* obj);
extern "C" void FUN_142114350(void* obj);
extern "C" void FUN_141b0f2e0(void* heap, void* p, bool aFlag);

extern "C" unsigned char DAT_142d221c8[];  // ??_7PipboyMapMenu@@6B@
extern "C" unsigned char DAT_142d22028[];  // ??_7?$BSTEventSink@UPipboyValueChangedEvent@@@@6B@
extern "C" void* DAT_145a67ec0;            // the menu currently owned by the map
extern "C" uint32_t DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];

// Tears the menu down: detaches its sink, releases the owned menu instance,
// frees the overflow list when the flag says so and finally restores the
// event-sink vtable.  src: RTTI + reasoned name
void PipboyMapMenu_Destroy(PipboyMapMenu* self)
{
    *(void**)self = DAT_142d221c8;

    FUN_140b88eb0(self);
    FUN_1421143f0(&self->m_sink);

    if (DAT_145a67ec0)
    {
        FUN_1421143f0(DAT_145a67ec0);
        void* pDetached = DAT_145a67ec0;
        if (pDetached)
        {
            FUN_142114350(pDetached);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pDetached, false);
        }
        DAT_145a67ec0 = 0;
    }

    bool bFreeOverflow = (self->m_uiFlags >> 6) & 1;
    if (bFreeOverflow)
    {
        FUN_1420b9c80(self->m_pOverflowList, &self->m_pOverflowList, self->m_pOverflowExtra);
        self->m_pOverflowList = 0;
    }

    self->m_uiFlags = 0;
    FUN_142114350(&self->m_sink);
    *(void**)self = DAT_142d22028;
}
}   // namespace f4m_140b85c80

// @f4 0x140b85e00
namespace f4m_140b85e00 {
// Releases the held object.  src: reasoned name
extern "C" void FUN_1420b9c80(void* aObject, void* aSub, void* aExtra);

// The flag word.  src: reasoned name
struct Flags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;  // bit 6
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int b11 : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

// The flag word, also addressable as a whole.  src: reasoned name
union SubFlags
{
    unsigned int m_uValue;
    struct
    {
        unsigned int b0 : 1;
        unsigned int b1 : 1;
        unsigned int b2 : 1;
        unsigned int b3 : 1;
        unsigned int b4 : 1;
        unsigned int b5 : 1;
        unsigned int b6 : 1;  // bit 6
        unsigned int b7 : 1;
        unsigned int b8 : 1;
        unsigned int b9 : 1;
        unsigned int b10 : 1;
        unsigned int b11 : 1;
        unsigned int b12 : 1;
        unsigned int b13 : 1;
        unsigned int b14 : 1;
        unsigned int b15 : 1;
        unsigned int b16 : 1;
        unsigned int b17 : 1;
        unsigned int b18 : 1;
        unsigned int b19 : 1;
        unsigned int b20 : 1;
        unsigned int b21 : 1;
        unsigned int b22 : 1;
        unsigned int b23 : 1;
        unsigned int b24 : 1;
        unsigned int b25 : 1;
        unsigned int b26 : 1;
        unsigned int b27 : 1;
        unsigned int b28 : 1;
        unsigned int b29 : 1;
        unsigned int b30 : 1;
        unsigned int b31 : 1;
    };
};

// The sub-record.  src: reasoned name
struct Sub
{
    void* m_p0;           // 0x00
    SubFlags m_flags;     // 0x08
    char pad00c[0x04];
    void* m_p10;          // 0x10
};

// The object being reset.  src: reasoned name
struct Self
{
    char pad000[0x30];
    Sub m_sub;            // 0x30
};

// Releases the sub-record's object and marks the sub-record ready.
// src: reasoned name
void FUN_140b85e00(Self* self)
{
    Sub* sub = &self->m_sub;
    bool release = sub->m_flags.b6;
    if (release)
    {
        FUN_1420b9c80(sub->m_p0, sub, sub->m_p10);
        sub->m_p0 = NULL;
    }

    sub->m_flags.m_uValue = 1;
}
}   // namespace f4m_140b85e00

// @f4 0x140b85e40
namespace f4m_140b85e40 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned __int64 DAT_1458d0af0;
extern unsigned __int64 DAT_145aa4388;
extern const char DAT_142c4bb83[];

// src: PDB 1.10.155
struct TravelMarkerFunctor
{
	TravelMarkerFunctor(const unsigned int *puiId, bool *pbMarker)
		: puiMarkerId(puiId), pbIsTravelMarker(pbMarker) {}

	const unsigned int *puiMarkerId;
	bool *pbIsTravelMarker;
};

extern "C" void FUN_140b8aa40(void *pMarkers, const TravelMarkerFunctor &rFunctor);
extern "C" bool FUN_140e9c730(void *pPlayer, unsigned int auiMarkerId, void *pMessage);
extern "C" void FUN_140ae1e90(const char *pMessage, const void *pUnused, bool bShow, bool bInstant);
extern "C" void FUN_141b0f450(void *pCbuffer, unsigned int *puiInitFence);
extern "C" void FUN_141b0f2e0(void *pCbuffer, void *pBlock, bool bAligned);

// src: PDB 1.10.155
struct BSStringT
{
	BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

	~BSStringT() { Release(); }

	// Hands the buffer back to the game's memory manager.
	void Release()
	{
		char *pText = pString;
		if (pText)
		{
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(DAT_1438cc980, pText, false);
		}
	}

	char *pString;
	unsigned __int16 sLen;
	unsigned __int16 sMaxLen;
};

// src: PDB 1.10.155
struct PipboyMapDataLayout
{
	char pad_0000[8];
	char TravelLocationsMarkers[0x40];
};

// src: PDB 1.10.155
struct PipboyDataManagerLayout
{
	char pad_0000[0x8E0];
	PipboyMapDataLayout MapData;
};

// src: PDB 1.10.155
class PipboyMapMenu
{
public:
	bool CheckFastTravel(unsigned int auiMarkerId);
};

// src: PC_PDB_2019 0x140b85e40
bool PipboyMapMenu::CheckFastTravel(unsigned int auiMarkerId)
{
	bool isTravelMarker = false;
	FUN_140b8aa40(((PipboyDataManagerLayout *)DAT_1458d0af0)->MapData.TravelLocationsMarkers,
		TravelMarkerFunctor(&auiMarkerId, &isTravelMarker));

	if (isTravelMarker)
	{
		BSStringT fastTravelFailureMessage;
		bool canFastTravel = FUN_140e9c730((void *)DAT_145aa4388, auiMarkerId, &fastTravelFailureMessage);
		if (!canFastTravel)
			FUN_140ae1e90(fastTravelFailureMessage.pString ? fastTravelFailureMessage.pString : DAT_142c4bb83, nullptr, true, true);
		else
			return canFastTravel;
		return canFastTravel;
	}

	return false;
}
}   // namespace f4m_140b85e40

// @f4 0x140b85f30
namespace f4m_140b85f30 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce04;

struct PlayerMarkerOwner
{
    uint8_t* padding[0x178];
    uint32_t padBC0;
    uint32_t playerMarkerHandle;
};

extern PlayerMarkerOwner* DAT_145aa4388;

namespace Scaleform
{
namespace GFx
{

class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        void ObjectRelease(Value* pval, void* pdata);
    };

    union ValueUnion
    {
        bool BValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    ValueUnion mValue;

    Value()
        : pObjectInterface(0), Type(0)
    {
    }

    void SetBoolean(bool val)
    {
        Type = 2;
        mValue.BValue = val;
    }

    void Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, (Type & 0x8F) == 0x0A);
    }

    void ReleaseManaged()
    {
        if ((static_cast<uint8_t>(Type >> 6) & 1) != 0)
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }
};

}
}

struct AllocContextGuard
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

class PipboySubMenu
{
public:
    void* vftable;
    uint64_t subMenuField08;
    uint64_t subMenuField10;
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    uint64_t worldMapTexture00;
    uint64_t worldMapTexture08;
    uint64_t worldMapTexture10;
    Scaleform::GFx::Value MapPageObj;

    void CheckPlayerMarker();
};

// src: PC_PDB_2019 0x140b85f30
void PipboyMapMenu::CheckPlayerMarker()
{
    AllocContextGuard guard;
    guard.Enter(0x44);

    Scaleform::GFx::Value hasPlayerMarker;
    hasPlayerMarker.SetBoolean(DAT_145aa4388->playerMarkerHandle != DAT_1438cce04);
    MapPageObj.Invoke("HasSetPlayerMarker", 0, &hasPlayerMarker, 1);

    hasPlayerMarker.ReleaseManaged();
    guard.Leave();
}
}   // namespace f4m_140b85f30
