// src/f4staging/f4blk_140b90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140b9f8c0
namespace f4m_140b9f8c0 {
class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    unsigned GetInventoryObjectCount(const TESBoundObject* object) const;
};

class Actor : public TESObjectREFR
{
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long m_uiRefCount;
};

class BGSEquipSlot
{
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* instance);
    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, unsigned int auiStackCount, unsigned int auiQueueMode,
                     const BGSEquipSlot* equipSlot, bool a6, bool a7, bool a8, bool a9, bool a10);
};

namespace UIUtils
{
void PlayPipboySound(const char* name);
}

extern Actor* DAT_145aa4388;
extern TESBoundObject* DAT_1459dcbb0;
extern ActorEquipManager* DAT_1459d75c8;

class PipboyStatsMenu
{
public:
    void UseStimpak();
};

// src: PC_PDB_2019 0x140b9f8c0
void PipboyStatsMenu::UseStimpak()
{
    if (DAT_145aa4388->GetInventoryObjectCount(DAT_1459dcbb0) > 0)
    {
        BGSObjectInstance object(DAT_1459dcbb0, 0);
        DAT_1459d75c8->EquipObject(DAT_145aa4388, object, 0, 1, 0, false, false, true, false, false);
        TBO_InstanceData* instanceData = object.pInstanceData;
        if (instanceData && _InterlockedDecrement(&instanceData->m_uiRefCount) == 0)
            delete instanceData;
    }
    else
    {
        UIUtils::PlayPipboySound("UIMenuCancel");
    }
}
}   // namespace f4m_140b9f8c0

// @f4 0x140b9f970
namespace f4m_140b9f970 {
void FUN_1402f7b50(void*, char*, uint32_t);
void FUN_140e1bcd0(char*, char*, void*, uint32_t, uint32_t, uint64_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t);
extern char* DAT_1459d75c8;
extern char* DAT_1459dcc20;
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b9f970()
{
    struct Local60 {
        uint64_t f0;
        char* f8;
    };
    Local60 out1;
    char* value1 = DAT_1459dcc20;
    FUN_1402f7b50(&out1, value1, 0);
    char* value3 = DAT_145aa4388;
    char* value4 = DAT_1459d75c8;
    FUN_140e1bcd0(value4, value3, &out1, 0, 0x1, 0x0, 0x0, 0x0, 0x1, 0x0, 0x0);
    char* value6 = out1.f8;
    if (value6 != 0) {
        long value7 = _InterlockedDecrement(reinterpret_cast<long*>((value6 + 0x8)));
        if (value7 == 0) {
            char* value8 = *reinterpret_cast<char**>(value6);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value6))[0](value6, 1);
        }
    }
}
}   // namespace f4m_140b9f970

// @f4 0x140b9fa00
namespace f4m_140b9fa00 {
struct BSISoundDescriptor;

struct BGSSoundDescriptor {
    BSISoundDescriptor* GetInterface() { return reinterpret_cast<BSISoundDescriptor*>(reinterpret_cast<uint8_t*>(this) + 0x20); }
};

class TESForm {
public:
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BGSSoundDescriptorForm : public TESForm {
public:
    BGSSoundDescriptor* GetDescriptor() { return *reinterpret_cast<BGSSoundDescriptor**>(reinterpret_cast<uint8_t*>(this) + 0x88); }
};

struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint32_t state;

    bool FUN_141ac8110();
    bool FUN_141ac8040();
};

struct BSAudioManager {
    bool FUN_141aca5d0(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float delay, uint32_t flags, void* source);
};

BSAudioManager* FUN_141ac9a70();
TESForm* FUN_140152c90(uint32_t formID);

struct SoundEmitter {
    void* unk00;
    void* unk08;
    void* unk10;
    BSSoundHandle sound;

    void FUN_140b9fa00(uint32_t formID);
};

// Replaces the emitter's sound with the sound descriptor form of the given ID and starts it.
void SoundEmitter::FUN_140b9fa00(uint32_t formID)
{
    BGSSoundDescriptor* descriptor = 0;
    TESForm* form = FUN_140152c90(formID);
    if (form && form->formType == 0x5f) {
        descriptor = static_cast<BGSSoundDescriptorForm*>(form)->GetDescriptor();
    }
    sound.FUN_141ac8110();
    if (descriptor) {
        FUN_141ac9a70()->FUN_141aca5d0(&sound, descriptor->GetInterface(), 0.0f, 0x10, 0);
        sound.FUN_141ac8040();
    }
}
}   // namespace f4m_140b9fa00

// @f4 0x140b9fa80
namespace f4m_140b9fa80 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_141ac8110(void*);

void FUN_140b9fa80(Object* apArg1)
{
    FUN_141ac8110(&apArg1->m18);
}
}   // namespace f4m_140b9fa80

// @f4 0x140b9fa90
namespace f4m_140b9fa90 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140b9fa90(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140b9fa90

// @f4 0x140b9faa0
namespace f4m_140b9faa0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9faa0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9faa0

// @f4 0x140b9fb20
namespace f4m_140b9fb20 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9fb20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9fb20

// @f4 0x140b9fba0
namespace f4m_140b9fba0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9fba0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9fba0

// @f4 0x140b9fc30
namespace f4m_140b9fc30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b9fc30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b9fc30

// @f4 0x140b9fc50
namespace f4m_140b9fc50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b9fc50(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b9fc50

// @f4 0x140b9fca0
namespace f4m_140b9fca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9fca0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9fca0

// @f4 0x140b9fcf0
namespace f4m_140b9fcf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9fcf0(ManagedObject* const& object)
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
}   // namespace f4m_140b9fcf0

// @f4 0x140b9fd50
namespace f4m_140b9fd50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9fd50(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9fd50

// @f4 0x140b9fda0
namespace f4m_140b9fda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b9fda0(ManagedObject* const& object)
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
}   // namespace f4m_140b9fda0

// @f4 0x140b9fe00
namespace f4m_140b9fe00 {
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

// src: RTTI (.?AVPipboyStatsMenu@@)
class PipboyStatsMenu : public PipboySubMenu {
public:
    virtual ~PipboyStatsMenu() {}
};

// src: RTTI (slot 0 of PipboyStatsMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatsMenu* object, unsigned int flags)
{
    object->PipboyStatsMenu::~PipboyStatsMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b9fe00

// @f4 0x140b9fef0
namespace f4m_140b9fef0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b9fef0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9fef0

// @f4 0x140b9ff40
namespace f4m_140b9ff40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b9ff40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b9ff40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b9ff40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b9ff40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b9ff40(void* context, Entry140b9ff40** item)
{
    EntryManager140b9ff40* manager = DAT_1458cd0a0;
    Entry140b9ff40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b9ff40

// @f4 0x140b9ff90
namespace f4m_140b9ff90 {
struct PipboySubMenu
{
    virtual ~PipboySubMenu();

    void* field08;
    void* field10;

    PipboySubMenu(void* a, void* b) throw();
};

PipboySubMenu::PipboySubMenu(void* a, void* b) throw()
{
    field08 = a;
    field10 = b;
}
}   // namespace f4m_140b9ff90

// @f4 0x140b9ffb0
namespace f4m_140b9ffb0 {
void FUN_1420b1d20(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b9ffb0(char* arg0)
{
    uint32_t value1 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x44;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    uint32_t value3 = *reinterpret_cast<uint32_t*>((value2 + 0x8));
    char* value4 = *reinterpret_cast<char**>((value2 + 0x10));
    char* value5 = *reinterpret_cast<char**>(value2);
    uint32_t value6 = value3 & 0x8f;
    bool value7 = value6 == 0xA;
    FUN_1420b1d20(value5, value4, 0, "InvalidateData", 0, 0, value7);
    DAT_146a8c9c0 = value1;
}
}   // namespace f4m_140b9ffb0
