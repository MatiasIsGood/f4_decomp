// src/f4staging/f4blk_140cd0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x140cd76a0
namespace f4m_140cd76a0 {
// Decides whether a value belongs to the accepted value set of a few record
// kinds (0x40-0x49 and 0x50), with a narrower set for kind 0x41.
// src: reasoned name from the accepted value sets

bool FUN_140cd76a0(int value, int kind)
{
    if (kind >= 0x40)
    {
        if (kind > 0x49)
        {
            if (kind == 0x50 && value == 0x40000000)
                return true;
            return false;
        }

        if (value == 0)
            return true;
        if (value == 0x10000000)
            return true;
        if (value == 0x02000000)
            return true;
        if (value == 0x08000000)
            return true;
        if (kind == 0x41 && value == 0x00040000)
            return true;
        return false;
    }

    return false;
}
}   // namespace f4m_140cd76a0

// @f4 0x140cd76f0
namespace f4m_140cd76f0 {
class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t formID);
};

extern "C" TESDataHandler* DAT_1458cf080;
bool ForwardObjectToGlobalManager_1403f4d40(void* form);

struct TESForm {
    uint8_t pad00[0x14];
    uint32_t formID;  // +0x14
    uint16_t pad18;
    uint8_t formType; // +0x1A
};

struct ChangeFlags {
    volatile uint32_t bits;
    bool HasBit(uint32_t shift) const {
        return (bits >> shift) & 1;
    }
};

bool FUN_140cd76f0(ChangeFlags* flagsPtr, TESForm* form) {
    int32_t ft = form->formType;
    uint32_t newFlags = 0;
    bool keep = false;
    switch (ft) {
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
        if (DAT_1458cf080->IsFormIDCreated(form->formID)) {
            keep = true;
        }
        if (ForwardObjectToGlobalManager_1403f4d40(form)) {
            if (flagsPtr->HasBit(28)) {
                newFlags |= 0x10000000u;
            }
            if (flagsPtr->HasBit(27)) {
                newFlags |= 0x08000000u;
            }
        }
        if (ft == 0x41) {
            if (flagsPtr->HasBit(18)) {
                newFlags |= 0x00040000u;
            }
        }
        break;
    case 0x50:
        if (flagsPtr->HasBit(30)) {
            newFlags |= 0x40000000u;
        }
        break;
    default:
        break;
    }
    flagsPtr->bits = newFlags;
    return (newFlags != 0 || keep);
}
}   // namespace f4m_140cd76f0

// @f4 0x140cd77d0
namespace f4m_140cd77d0 {
// Form flags built for a query.
struct QueryFlags {
    explicit QueryFlags(uint32_t value) : value(value) {}

    uint32_t value;
};

// Clears the masked flags; for actors (type 0x41) also clears 0x400 when asked.
QueryFlags FUN_140cd77d0(uint32_t flags, uint32_t mask, uint32_t formType, bool clearActorFlag) {
    flags &= ~mask & 0xffff;
    if (clearActorFlag && formType == 0x41) {
        flags &= ~0x400u;
    }
    return QueryFlags(flags);
}
}   // namespace f4m_140cd77d0

// @f4 0x140cd7800
namespace f4m_140cd7800 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* FUN_140cd7800(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140cd7800

// @f4 0x140cd7810
namespace f4m_140cd7810 {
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
bool FUN_140cd7810(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140cd7810

// @f4 0x140cd7890
namespace f4m_140cd7890 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cd7890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd7890

// @f4 0x140cd7920
namespace f4m_140cd7920 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cd7920(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cd7920

// @f4 0x140cd7940
namespace f4m_140cd7940 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cd7940(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cd7940

// @f4 0x140cd7990
namespace f4m_140cd7990 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cd7990 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cd7990 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cd7990* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140cd7990* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140cd7990(void* context, Entry140cd7990** item)
{
    EntryManager140cd7990* manager = DAT_1438ccfd0;
    Entry140cd7990* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cd7990

// @f4 0x140cd79e0
namespace f4m_140cd79e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cd79e0(ManagedObject* const& object)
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
}   // namespace f4m_140cd79e0

// @f4 0x140cd7ae0
namespace f4m_140cd7ae0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cd7ae0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd7ae0

// @f4 0x140cd7b30
namespace f4m_140cd7b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cd7b30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140cd7b30

// @f4 0x140cd7b80
namespace f4m_140cd7b80 {
void FUN_140178be0(void* apThis);

void* FUN_140cd7b80(void* apThis)
{
	FUN_140178be0(apThis);
	return apThis;
}
}   // namespace f4m_140cd7b80

// @f4 0x140cd7ba0
namespace f4m_140cd7ba0 {
void FUN_140178c50();

void FUN_140cd7ba0(void)
{
    FUN_140178c50();
    return;
}
}   // namespace f4m_140cd7ba0

// @f4 0x140cd7bb0
namespace f4m_140cd7bb0 {
extern __declspec(thread) uint32_t DAT_146a8c8bc;   // thread flags

struct ScopedThreadFlag_140cd7bb0
{
    ScopedThreadFlag_140cd7bb0() throw() { DAT_146a8c8bc |= 4; }
    ~ScopedThreadFlag_140cd7bb0() throw() { DAT_146a8c8bc &= ~4u; }
};

struct Owner_140cd7bb0
{
    void FUN_140cd7bb0(void* arg) throw();
    char pad00[0x30];
    char member[1];     // 0x30
};

void FUN_140179470(Owner_140cd7bb0* owner, void* arg) throw();
void FUN_140179fd0(void* member, void (*callback)()) throw();
void FUN_140cd7c10() throw();

void Owner_140cd7bb0::FUN_140cd7bb0(void* arg) throw()
{
    ScopedThreadFlag_140cd7bb0 scope;
    FUN_140179470(this, arg);
    FUN_140179fd0(member, FUN_140cd7c10);
}
}   // namespace f4m_140cd7bb0

// @f4 0x140cd7c10
namespace f4m_140cd7c10 {
class Actor;
class TESForm;
class TESObjectREFR;
struct FormMethods {
    void* baseSlots[51];
    TESObjectREFR* (*getReference)(TESForm*);
    void* refSlots[88];
    void* (*getEquipment)(TESObjectREFR*);
};
class TESForm { public: FormMethods* methods; char formData[18]; unsigned char formType; };
class TESObjectREFR : public TESForm { public: void InitDefaultWorn(bool, bool); };
class Actor : public TESObjectREFR {};
class BGSReconstructFormsInAllFilesMap;
class BGSSaveLoadGame { friend class BGSReconstructFormsInAllFilesMap; protected: void QueueInitPackageLocations(Actor*); };
extern BGSSaveLoadGame* DAT_145a73360;
struct ConstructFormData { TESForm* pForm; unsigned lowFlags : 16; unsigned initializeWorn : 1; unsigned highFlags : 15; };
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BGSReconstructFormsInAllFilesMap { public: static BSContainer::ForEachResult InitReconstructedForm(const ConstructFormData&); };
// src: PC_PDB_2019 0x140cd7c10
BSContainer::ForEachResult BGSReconstructFormsInAllFilesMap::InitReconstructedForm(const ConstructFormData& data) {
    TESObjectREFR* ref = data.pForm->methods->getReference(data.pForm);
    if (ref) {
        Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            DAT_145a73360->QueueInitPackageLocations(actor);
            if (data.initializeWorn && actor->methods->getEquipment(actor))
                actor->InitDefaultWorn(true, true);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140cd7c10

// @f4 0x140cd7cb0
namespace f4m_140cd7cb0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cd7cb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd7cb0

// @f4 0x140cd7d30
namespace f4m_140cd7d30 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cd7d30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cd7d30

// @f4 0x140cd7dc0
namespace f4m_140cd7dc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cd7dc0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cd7dc0

// @f4 0x140cd7de0
namespace f4m_140cd7de0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cd7de0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cd7de0

// @f4 0x140cd7e30
namespace f4m_140cd7e30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cd7e30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cd7e30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cd7e30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140cd7e30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140cd7e30(void* context, Entry140cd7e30** item)
{
    EntryManager140cd7e30* manager = DAT_1438ccfd0;
    Entry140cd7e30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cd7e30

// @f4 0x140cd7e80
namespace f4m_140cd7e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cd7e80(ManagedObject* const& object)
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
}   // namespace f4m_140cd7e80

// @f4 0x140cd7f70
namespace f4m_140cd7f70 {
extern unsigned char DAT_143789860[];
class BSReadWriteLock {
public:
    BSReadWriteLock();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};
class ChangesHashTable {
public:
    unsigned int unknown0, unknown4, unknown8;
    unsigned int size, freeCount, lastFree;
    void* sentinel;
    unsigned int unknown32, unknown36;
    void* table;
    ChangesHashTable() : size(0), freeCount(0), lastFree(0), sentinel(DAT_143789860), table(0) {}
};
class BGSSaveLoadChangesMap : public ChangesHashTable {
public:
    BSReadWriteLock RWLock;
    BGSSaveLoadChangesMap();
};
// src: PC_PDB_2019 0x140cd7f70
BGSSaveLoadChangesMap::BGSSaveLoadChangesMap() : RWLock(BSReadWriteLock()) {}
}   // namespace f4m_140cd7f70

// @f4 0x140cd7fb0
namespace f4m_140cd7fb0 {
extern "C" {
    void FUN_140cd7fe0(void* param);
    void FUN_140cd9320(void* param2);
}

void FUN_140cd7fb0(void* param) {
    FUN_140cd7fe0(param);
    FUN_140cd9320((uint8_t*)param + 8);
}
}   // namespace f4m_140cd7fb0
