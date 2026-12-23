// src/f4staging/f4blk_140ba0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140ba0030
namespace f4m_140ba0030 {
struct ActivationState;
extern ActivationState* DAT_1458d0af0;
bool FUN_140c06470(ActivationState* state);

struct Activatable
{
    virtual ~Activatable();
    virtual void Reset();
    virtual void OnActivate();
};

void FUN_140b9ffb0(Activatable* object);

uint32_t FUN_140ba0030(Activatable* object)
{
    if (FUN_140c06470(DAT_1458d0af0))
    {
        object->OnActivate();
        FUN_140b9ffb0(object);
    }
    return 0;
}
}   // namespace f4m_140ba0030

// @f4 0x140ba0080
namespace f4m_140ba0080 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140ba0080(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140ba0080

// @f4 0x140ba0100
namespace f4m_140ba0100 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba0100(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba0100

// @f4 0x140ba0190
namespace f4m_140ba0190 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ba0190(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba0190

// @f4 0x140ba01b0
namespace f4m_140ba01b0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140ba01b0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba01b0

// @f4 0x140ba0200
namespace f4m_140ba0200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba0200(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ba0200

// @f4 0x140ba0250
namespace f4m_140ba0250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ba0250(ManagedObject* const& object)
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
}   // namespace f4m_140ba0250

// @f4 0x140ba02c0
namespace f4m_140ba02c0 {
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

// src: RTTI (slot 0 of PipboySubMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboySubMenu* object, unsigned int flags)
{
    object->PipboySubMenu::~PipboySubMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ba02c0

// @f4 0x140ba0380
namespace f4m_140ba0380 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba0380(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba0380

// @f4 0x140ba03d0
namespace f4m_140ba03d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba03d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba03d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba03d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140ba03d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ba03d0(void* context, Entry140ba03d0** item)
{
    EntryManager140ba03d0* manager = DAT_1458cd0a0;
    Entry140ba03d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba03d0

// @f4 0x140ba0420
namespace f4m_140ba0420 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_140b9ff90(ConstructedObject* object);

extern const char DAT_142d23eb8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140ba0420(ConstructedObject* object)
{
    FUN_140b9ff90(object);
    object->vtable = &DAT_142d23eb8;
    return object;
}
}   // namespace f4m_140ba0420

// @f4 0x140ba0450
namespace f4m_140ba0450 {
struct Object_140ba0450 {
    uint64_t unk00;                    
    void* field08;                     
};

struct MovieValue_140ba0450 {
    void* objectInterface;             
    uint32_t type;                     
    const char* string;                
};

struct MenuState_140ba0450 {
    Object_140ba0450* movie;            
    uint32_t flags;                    
    uint32_t unk0c;                    
    void* root;                        
};

struct Closure_140ba0450 {
    uint64_t unk00;                    
    MenuState_140ba0450* menu;         
};

struct ObjectWithValues_140ba0450 {
    uint8_t unk000[0x18];              
    void** entries;                    
};

struct Manager_140ba0450 {
    uint8_t unk000[0x680];             
    ObjectWithValues_140ba0450* values; 
};

extern uint8_t DAT_145a685e0;
extern Manager_140ba0450* DAT_1458d0af0;

const char* FUN_141b42900(void* data);
void FUN_1420a8060(void* movie, void* root, const char* name, MovieValue_140ba0450* value, bool isDisplayObject);
void FUN_1420c74f0(void* objectInterface, const char* data, int a, int b);
uint32_t FUN_140c04260(ObjectWithValues_140ba0450* object);
void FUN_140ba0570(void** array, void* entry);
void FUN_1420b9c80(void* objectInterface, MovieValue_140ba0450* value, const char* data);

void FUN_140ba0450(Closure_140ba0450* closure)
{
    MovieValue_140ba0450 value;
    value.objectInterface = 0;
    value.type = 0;

    const char* name = FUN_141b42900(&DAT_145a685e0);

    FUN_1420a8060(closure->menu->movie, closure->menu->root, name, &value, (closure->menu->flags & 0x8F) == 0xA);

    void* field08 = closure->menu->movie->field08;
    FUN_1420c74f0(value.objectInterface, value.string, 0, -1);

    Manager_140ba0450* manager = DAT_1458d0af0;
    ObjectWithValues_140ba0450* values = manager->values;

    void* array[2];
    array[0] = &field08;
    array[1] = &value;

    uint32_t count = FUN_140c04260(values);
    for (uint32_t index = 0; index < count; ++index) {
        FUN_140ba0570(array, manager->values->entries[index]);
        count = FUN_140c04260(manager->values);
    }

    if ((uint8_t)(value.type >> 6) & 1)
        FUN_1420b9c80(value.objectInterface, &value, value.string);
}
}   // namespace f4m_140ba0450

// @f4 0x140ba0e40
namespace f4m_140ba0e40 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba0e40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba0e40

// @f4 0x140ba0ec0
namespace f4m_140ba0ec0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba0ec0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba0ec0

// @f4 0x140ba0f50
namespace f4m_140ba0f50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ba0f50(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba0f50

// @f4 0x140ba0f70
namespace f4m_140ba0f70 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140ba0f70(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba0f70

// @f4 0x140ba0fc0
namespace f4m_140ba0fc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba0fc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba0fc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba0fc0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140ba0fc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ba0fc0(void* context, Entry140ba0fc0** item)
{
    EntryManager140ba0fc0* manager = DAT_1438ccfd0;
    Entry140ba0fc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba0fc0
