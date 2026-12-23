// src/f4staging/f4blk_140b90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b9b0b0
namespace f4m_140b9b0b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9b0b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b0b0

// @f4 0x140b9b100
namespace f4m_140b9b100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9b100(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9b100

// @f4 0x140b9b150
namespace f4m_140b9b150 {
void FUN_140b9ff90(char*);
extern char DAT_142d23668[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140b9b150(char* arg0)
{
    FUN_140b9ff90(arg0);
    *reinterpret_cast<char**>(arg0) = DAT_142d23668;
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = 0x0;
    return arg0;
}
}   // namespace f4m_140b9b150

// @f4 0x140b9b660
namespace f4m_140b9b660 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9b660(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b660

// @f4 0x140b9b6e0
namespace f4m_140b9b6e0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9b6e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b6e0

// @f4 0x140b9b760
namespace f4m_140b9b760 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9b760(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b760

// @f4 0x140b9b7e0
namespace f4m_140b9b7e0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9b7e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b7e0

// @f4 0x140b9b860
namespace f4m_140b9b860 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9b860(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b860

// @f4 0x140b9b8f0
namespace f4m_140b9b8f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b9b8f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b9b8f0

// @f4 0x140b9b910
namespace f4m_140b9b910 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b9b910(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b9b910

// @f4 0x140b9b960
namespace f4m_140b9b960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9b960(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9b960

// @f4 0x140b9b9b0
namespace f4m_140b9b9b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9b9b0(ManagedObject* const& object)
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
}   // namespace f4m_140b9b9b0

// @f4 0x140b9ba10
namespace f4m_140b9ba10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b9ba10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b9ba10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b9ba10* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b9ba10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b9ba10(void* context, Entry140b9ba10** item)
{
    EntryManager140b9ba10* manager = DAT_1458cd0a0;
    Entry140b9ba10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b9ba10

// @f4 0x140b9ba60
namespace f4m_140b9ba60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9ba60(ManagedObject* const& object)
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
}   // namespace f4m_140b9ba60

// @f4 0x140b9bac0
namespace f4m_140b9bac0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b9bac0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b9bac0

// @f4 0x140b9bae0
namespace f4m_140b9bae0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b9bae0(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b9bae0

// @f4 0x140b9bb10
namespace f4m_140b9bb10 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b9bb10(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b9bb10

// @f4 0x140b9bb30
namespace f4m_140b9bb30 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b9bb30(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b9bb30

// @f4 0x140b9bf90
namespace f4m_140b9bf90 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b9bf90 { uint64_t key; void* value; ScatterEntry_140b9bf90* next; };

struct ScatterTable_140b9bf90 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b9bf90* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b9bf90* entries;

    __forceinline ScatterEntry_140b9bf90* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140b9bf90* result = 0;
        if (entries) {
            ScatterEntry_140b9bf90* e = &entries[hash & (capacity - 1)];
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

struct Owner_140b9bf90 {
    uint8_t pad0[0x20];
    ScatterTable_140b9bf90 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b9bf90(Owner_140b9bf90* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b9bf90* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b9bf90
