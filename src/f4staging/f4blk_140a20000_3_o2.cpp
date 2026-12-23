// src/f4staging/f4blk_140a20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include "BSTArray_inst.h"
#include <memory>
#include "MemoryManager.h"

// @f4 0x140a23020
namespace f4m_140a23020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a23020(ManagedObject* const& object)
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
}   // namespace f4m_140a23020

// @f4 0x140a23090
namespace f4m_140a23090 {
// src: RTTI, primary display object and color update sink
struct ApplyColorUpdateEvent;

class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();

private:
    // src: reasoned from display object creation and child removal
    Scaleform::GFx::Value displayObject;
    Scaleform::GFx::Value parentObject;
    BSGFxDisplayObject* parent;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~BSGFxShaderFXTarget();
};

// src: PC_PDB_2019 0x140a23090
class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    virtual ~HUDComponentBase();
};

// The virtual destructor also supplies the secondary color update sink entry.
HUDComponentBase::~HUDComponentBase()
{
}
}   // namespace f4m_140a23090

// @f4 0x140a230a0
namespace f4m_140a230a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a04fa0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a230a0(void* apArg1, int apArg2)
{
    FUN_140a04fa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a230a0

// @f4 0x140a231f0
namespace f4m_140a231f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a231f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a231f0

// @f4 0x140a23240
namespace f4m_140a23240 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a23240 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a23240 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a23240* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a23240* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a23240(void* context, Entry140a23240** item)
{
    EntryManager140a23240* manager = DAT_1458cd0a0;
    Entry140a23240* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a23240

// @f4 0x140a233b0
namespace f4m_140a233b0 {
// src: reasoned name. An object with a shown flag at +0x32c.
struct ShownFlagOwner {
    char unk000[0x32c];
    bool shown;  // 32C
};

void FUN_140a22ce0(ShownFlagOwner* owner);  // handles being hidden

// src: reasoned name. Stores the shown flag; when it is cleared, handles being hidden.
void FUN_140a233b0(ShownFlagOwner* owner, bool shown)
{
    owner->shown = shown;
    if (!shown) {
        FUN_140a22ce0(owner);
    }
}
}   // namespace f4m_140a233b0

// @f4 0x140a233d0
namespace f4m_140a233d0 {
// src: reasoned name. The fields this function touches.
struct Record_140a233d0 {
    char unk0[0xd48];
    float value;  // d48
};

extern Record_140a233d0* DAT_145aa4388;  // the object that holds the value

// src: reasoned name. Returns the float at +0xd48 of the global object.
float FUN_140a233d0()
{
    return DAT_145aa4388->value;
}
}   // namespace f4m_140a233d0

// @f4 0x140a23520
namespace f4m_140a23520 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a23520(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a23520

// @f4 0x140a235a0
namespace f4m_140a235a0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a235a0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a235a0

// @f4 0x140a23630
namespace f4m_140a23630 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a23630 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a23630 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a23630* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a23630* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a23630(void* context, Entry140a23630** item)
{
    EntryManager140a23630* manager = DAT_1438ccfd0;
    Entry140a23630* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a23630

// @f4 0x140a23680
namespace f4m_140a23680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a23680(ManagedObject* const& object)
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
}   // namespace f4m_140a23680

// @f4 0x140a23700
namespace f4m_140a23700 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a23700(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a23700

// @f4 0x140a23720
namespace f4m_140a23720 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a23720(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a23720

// @f4 0x140a23800
namespace f4m_140a23800 {
// src: reasoned name. A part embedded at +0x330 that is handled first.
class EmbeddedPart330 {
public:
    void FUN_1420f16d0();
};

// src: reasoned name. An object that handles its embedded part and then itself.
class PartOwner330 {
public:
    void FUN_140a05030();  // handles the object itself
    void FUN_140a23800();

    char unk000[0x330];
    EmbeddedPart330 part;  // 330
};

// Handles the part at +0x330, then the object.
void PartOwner330::FUN_140a23800()
{
    part.FUN_1420f16d0();
    FUN_140a05030();
}
}   // namespace f4m_140a23800

// @f4 0x140a23824
namespace f4m_140a23824 {
// src: RTTI for HUDCriticalMeter and its display object and event sink vtables.
struct ApplyColorUpdateEvent;

class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();

private:
    // src: reasoned display state from child management and bounds queries.
    Scaleform::GFx::Value displayObject;
    BSGFxDisplayObject* parent;
    BSTArray<BSGFxDisplayObject*, BSTArrayHeapAllocator> children;
    float width;
    float height;
};

static_assert(sizeof(BSGFxDisplayObject) == 0x50, "Event sink offset");

class HUDCriticalMeter : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~HUDCriticalMeter();
};

// Instantiate construction so the virtual tables include the event sink destructor thunk.
template class std::allocator<HUDCriticalMeter>;
}   // namespace f4m_140a23824

// @f4 0x140a23830
namespace f4m_140a23830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDCriticalMeter), seen only as the member destroyed at +0x330.
struct HUDCriticalMeterView {
    char unk000[0x330];
    char member[8];  // 330
};

void FUN_1420f16d0(void* member);  // the member's destructor
void FUN_140a05030(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDCriticalMeter's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0x330 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* FUN_140a23830(HUDCriticalMeterView* object, unsigned int flags)
{
    FUN_1420f16d0(object->member);
    FUN_140a05030(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a23830

// @f4 0x140a23970
namespace f4m_140a23970 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a23970(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a23970

// @f4 0x140a239c0
namespace f4m_140a239c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a239c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a239c0

// @f4 0x140a23c80
namespace f4m_140a23c80 {
class FixedString_FUN_141b427e0 {
public:
    ~FixedString_FUN_141b427e0() throw();
    const char* characters;
};

struct HUDCrosshair {
    char base[0x600];
    FixedString_FUN_141b427e0 name;
    char reserved[0x24];
    bool state;
};

extern bool DAT_143782760;

extern void FUN_140a22d40(HUDCrosshair*, bool) throw();
extern void FUN_141b42770(FixedString_FUN_141b427e0*, const FixedString_FUN_141b427e0*) throw();
extern void FUN_140a23d00(HUDCrosshair*) throw();
extern void FUN_140a23dc0(HUDCrosshair*) throw();
extern void FUN_140a22b10(HUDCrosshair*) throw();
extern void FUN_140a23e40(HUDCrosshair*) throw();
extern void FUN_140a24010(HUDCrosshair*) throw();

void FUN_140a23c80(HUDCrosshair* crosshair)
{
    if (crosshair->state != DAT_143782760) {
        crosshair->state = DAT_143782760;
        FUN_140a22d40(crosshair, DAT_143782760);
    }

    FixedString_FUN_141b427e0 name;
    FUN_141b42770(&name, &crosshair->name);
    FUN_140a23d00(crosshair);
    FUN_140a23dc0(crosshair);
    FUN_140a22b10(crosshair);
    FUN_140a23e40(crosshair);
    FUN_140a24010(crosshair);
}
}   // namespace f4m_140a23c80
