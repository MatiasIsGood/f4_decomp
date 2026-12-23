// src/f4staging/f4blk_140a10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140a1c8e0
namespace f4m_140a1c8e0 {
struct Settings_140a1c8e0
{
    char pad00[0x194];
    float value;                // 0x194
};

struct Manager_140a1c8e0
{
    char pad00[0xb8];
    void* object;               // 0xb8
};

struct Child_140a1c8e0;

extern Settings_140a1c8e0* DAT_1458ceb28;
extern Manager_140a1c8e0* DAT_145aa4388;
extern float DAT_145a60a00;

float FUN_1403c0960(void* object) throw();
void FUN_140a21260(Child_140a1c8e0* child, float a, float b, float c) throw();

class Owner_140a1c8e0
{
public:
    void FUN_140a1c8e0();

    char pad00[0x548];
    Child_140a1c8e0** children;     // 0x548
    uint32_t capacity;              // 0x550
    uint32_t pad554;
    uint32_t count;                 // 0x558
    uint32_t pad55c;
    float start;                    // 0x560
    float elapsed;                  // 0x564

    Child_140a1c8e0** begin() { return count == 0 ? 0 : children; }
    Child_140a1c8e0** end() { return count == 0 ? 0 : children + count; }
};

void Owner_140a1c8e0::FUN_140a1c8e0()
{
    elapsed = DAT_1458ceb28->value;
    void* object = DAT_145aa4388->object;
    if (object)
        elapsed += FUN_1403c0960(object);
    Child_140a1c8e0** it = begin();
    Child_140a1c8e0** last = end();
    for (; it != last; ++it)
        FUN_140a21260(*it, start, elapsed, DAT_145a60a00);
}
}   // namespace f4m_140a1c8e0

// @f4 0x140a1cad0
namespace f4m_140a1cad0 {
// addr: 0x140a1cad0
// src: public symbol name, PC_PDB_2019 0x140a1cad0
// HUDCompass::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

extern bool DAT_14375f3c0;             // compass display setting
class UI_140a1cad0
{
public:
    bool FUN_142042070(const void* menuName); // UI::IsMenuVisible
};

extern UI_140a1cad0* DAT_1458d0898; // UI singleton instance

class HUDCompass_140a1cad0
{
public:
    bool FUN_140a1cad0();

    char base[0x570];
    bool showingLongSubtitle;           // optional value payload
    bool showingLongSubtitleSet;        // optional value presence flag
    char pad[2];
    BSSpinLock dataLock;
    char pad2[4];
    bool testWhetherSitWaitIsVisible;
};

bool FUN_140a22db0(HUDCompass_140a1cad0* self);     // HUDComponentBase::Impl_IsVisible
const void* FUN_14204c270();                        // InterfaceStrings::QSitWaitMenu

// Reads the long subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByLongSubtitle(HUDCompass_140a1cad0* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->showingLongSubtitleSet)
    {
        hidden = self->showingLongSubtitle == true;
    }
    return hidden;
}

// Asks the UI whether the sit and wait menu is open; expanded in place in the caller.
static inline bool IsSitWaitMenuVisible()
{
    UI_140a1cad0* ui = DAT_1458d0898;
    return ui->FUN_142042070(FUN_14204c270());
}

bool HUDCompass_140a1cad0::FUN_140a1cad0()
{
    return FUN_140a22db0(this) && DAT_14375f3c0 && !IsHiddenByLongSubtitle(this)
        && (!testWhetherSitWaitIsVisible || !IsSitWaitMenuVisible());
}
}   // namespace f4m_140a1cad0

// @f4 0x140a1cba0
namespace f4m_140a1cba0 {
// src: reasoned name. The fields this function touches.
struct Record_140a1cba0 {
    char unk0[0xf8];
    void* part;  // f8
};

extern float DAT_142c48d60;  // the value passed

void FUN_1420f1d90(void* part, uint32_t mode, float value);  // sets the part
void FUN_140a1bd20(Record_140a1cba0* record);  // the follow-up

// src: reasoned name. Sets the part at +0xf8 (mode 2, DAT_142c48d60), then runs 0x140a1bd20.
void FUN_140a1cba0(Record_140a1cba0* record)
{
    FUN_1420f1d90(&record->part, 2, DAT_142c48d60);
    FUN_140a1bd20(record);
}
}   // namespace f4m_140a1cba0

// @f4 0x140a1cbe0
namespace f4m_140a1cbe0 {
struct CompassMarkerList {
    BSTArrayHeapAllocator entries;
    BSTArrayBase count;
};

struct CompassMarker {
    void* identity;
};

struct CompassView {
    char base[0x580];
    bool hasCurrentMarker;
};

extern void FUN_140a22c10(CompassView*, CompassMarkerList*);
extern const CompassMarker* FUN_140a505c0();

void FUN_140a1cbe0(CompassView* compass, CompassMarkerList* markers)
{
    FUN_140a22c10(compass, markers);
    const CompassMarker* current = FUN_140a505c0();

    const uint32_t missing = UINT32_MAX;
    uint32_t found = missing;
    for (uint32_t index = 0; index < markers->count.size && found == missing; ++index) {
        void* const* entries = static_cast<void* const*>(markers->entries.data);
        if (entries[index] == current->identity)
            found = index;
    }

    compass->hasCurrentMarker = found != missing;
}
}   // namespace f4m_140a1cbe0

// @f4 0x140a1cc50
namespace f4m_140a1cc50 {
extern uint8_t DAT_142d14598[];
extern uint8_t DAT_142d145e8[];
uint64_t FUN_140a4f9f0();
void FUN_140a1b760(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_14210dbe0(uint64_t, uint64_t);
void FUN_14210dfb0(uint64_t, uint64_t);
void FUN_14210dd70(uint64_t);

uint64_t * FUN_140a1cc50(uint64_t *argument1,uint64_t argument2,uint64_t argument3)

{
  uint64_t value1;
  uint8_t value2 [464];
  
  value1 = FUN_140a4f9f0();
  FUN_140a1b760((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(value1));
  *argument1 = (uint64_t)DAT_142d14598;
  argument1[10] = (uint64_t)DAT_142d145e8;
  value1 = FUN_14210dbe0((uint64_t)(value2),(uint64_t)(argument1 + 0x1f));
  FUN_14210dfb0((uint64_t)(value1),(uint64_t)(0));
  FUN_14210dd70((uint64_t)(value2));
  value1 = FUN_14210dbe0((uint64_t)(value2),(uint64_t)(argument1 + 0x35));
  FUN_14210dfb0((uint64_t)(value1),(uint64_t)(0));
  FUN_14210dd70((uint64_t)(value2));
  return argument1;
}
}   // namespace f4m_140a1cc50

// @f4 0x140a1cd10
namespace f4m_140a1cd10 {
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
bool FUN_140a1cd10(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1cd10

// @f4 0x140a1cd90
namespace f4m_140a1cd90 {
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
bool FUN_140a1cd90(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1cd90

// @f4 0x140a1ce20
namespace f4m_140a1ce20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a1ce20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a1ce20

// @f4 0x140a1ce70
namespace f4m_140a1ce70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a1ce70(ManagedObject* const& object)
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
}   // namespace f4m_140a1ce70

// @f4 0x140a1cef0
namespace f4m_140a1cef0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a1cef0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a1cef0

// @f4 0x140a1cf10
namespace f4m_140a1cf10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a1cf10(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a1cf10

// @f4 0x140a1cfa0
namespace f4m_140a1cfa0 {
// src: engine handle-resolution pattern (resolve a subobject handle, cache pointer, report result)
bool FUN_140a39150(char* object, void* value);

struct FUN_140a1cfa0_Context {
    void*   target;    // +0x00
    char**  outPtr;    // +0x08
    bool*   outFlag;   // +0x10
};

bool FUN_140a1cfa0(FUN_140a1cfa0_Context* ctx, char** handle, bool* found)
{
    if (FUN_140a39150(*handle + 0xb8, ctx->target))
    {
        *ctx->outPtr = *handle;
        *found = true;
        *ctx->outFlag = true;
    }
    return !*found;
}
}   // namespace f4m_140a1cfa0
