// src/f4staging/f4blk_1409f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1409f8070
namespace f4m_1409f8070 {
struct MemoryManager_1409f8070;
extern MemoryManager_1409f8070 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager_1409f8070* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager_1409f8070* manager, size_t size, uint32_t alignment, bool aligned);

struct CountTable_1409f8070;
struct Registry_1409f8070;
struct Entry_1409f8070;

struct Request_1409f8070 {
    uint8_t unk00[8];
    uint32_t id;               // 08
    uint8_t unk0c[0x1c];
    uint32_t formId;           // 28
    uint32_t expected;         // 2c
    uint8_t unk30[0x18];
    uint32_t required;         // 48
};

extern uint8_t* DAT_1458d0af0;
extern CountTable_1409f8070* DAT_1458d4980;

uint32_t FUN_140c0c330(void* source);
bool FUN_1401a3730(uint32_t* formId);
Entry_1409f8070* FUN_1401a3650(CountTable_1409f8070* table, uint32_t* formId);
uint32_t FUN_1401a7c40(Entry_1409f8070* entry);
void* FUN_1409f99a0(void* object, uint32_t id, bool satisfied, uint32_t flags);

static __forceinline bool IsSatisfied_1409f8070(Request_1409f8070* request)
{
    if (request->expected == FUN_140c0c330(DAT_1458d0af0 + 0x358) && FUN_1401a3730(&request->formId)) {
        uint32_t required = request->required;
        Entry_1409f8070* entry = FUN_1401a3650(DAT_1458d4980, &request->formId);
        if (FUN_1401a7c40(entry) >= required)
            return true;
    }
    return false;
}

void* FUN_1409f8070(Request_1409f8070* request)
{
    bool satisfied = IsSatisfied_1409f8070(request);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    if (memory)
        return FUN_1409f99a0(memory, request->id, satisfied, 0);
    return 0;
}
}   // namespace f4m_1409f8070

// @f4 0x1409f8140
namespace f4m_1409f8140 {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x1c];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_140b8f370(unsigned int, void*, unsigned int);
void FUN_141b0f450(void*, void*);
void FUN_1409f99a0(unsigned __int64, unsigned int, unsigned char, unsigned int);

void FUN_1409f8140(Object* apThis)
{
	FUN_140b8f370(apThis->u28, &apThis->k38, apThis->u30);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x10, 0, false);
	if (r2)
	{
	FUN_1409f99a0(r2, apThis->u8, 1, 0);
	return;
	}
}
}   // namespace f4m_1409f8140

// @f4 0x1409f81d0
namespace f4m_1409f81d0 {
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
bool FUN_1409f81d0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f81d0

// @f4 0x1409f8250
namespace f4m_1409f8250 {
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
bool FUN_1409f8250(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f8250

// @f4 0x1409f82e0
namespace f4m_1409f82e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409f82e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f82e0

// @f4 0x1409f8300
namespace f4m_1409f8300 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409f8300(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409f8300

// @f4 0x1409f8350
namespace f4m_1409f8350 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f8350 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f8350 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f8350* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1409f8350* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409f8350(void* context, Entry1409f8350** item)
{
    EntryManager1409f8350* manager = DAT_1438ccfd0;
    Entry1409f8350* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f8350

// @f4 0x1409f83a0
namespace f4m_1409f83a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f83a0(ManagedObject* const& object)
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
}   // namespace f4m_1409f83a0

// @f4 0x1409f8400
namespace f4m_1409f8400 {
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&heap);
    }
};

// An object whose array sits at +0x38.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x38];
    HeapArray array;

    void FUN_1409f8400();
};

void FUN_1409f9540(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::FUN_1409f8400()
{
    array.Destroy();
    FUN_1409f9540(this);
}
}   // namespace f4m_1409f8400

// @f4 0x1409f8450
namespace f4m_1409f8450 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1409f9540(Object*);
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_1409f8450(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        FUN_141b111f0(&apArg1->m38, apArg2);
        apArg1->m48 = 0;
    }
    FUN_141b10fc0(&apArg1->m48);
    FUN_141b11250(&apArg1->m38);
    FUN_1409f9540(apArg1);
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
}   // namespace f4m_1409f8450

// @f4 0x1409f8560
namespace f4m_1409f8560 {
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
bool FUN_1409f8560(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f8560

// @f4 0x1409f85b0
namespace f4m_1409f85b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f85b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f85b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f85b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409f85b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409f85b0(void* context, Entry1409f85b0** item)
{
    EntryManager1409f85b0* manager = DAT_1458cd0a0;
    Entry1409f85b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f85b0

// @f4 0x1409f8600
namespace f4m_1409f8600 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiValue;
};
extern void* DAT_142d121b8[];
void FUN_1409f9510(Object* apThis);

Object* FUN_1409f8600(Object* apThis)
{
	FUN_1409f9510(apThis);
	apThis->pVtable = DAT_142d121b8;
	apThis->uiValue = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1409f8600

// @f4 0x1409f8630
namespace f4m_1409f8630 {
// src: reasoned name. The record that keeps the computed value at +0x28.
struct ComputedAt28 {
    char unk00[0x28];
    uint32_t value;  // 28
};

void* FUN_14148b470(void* source, uint32_t index);  // the source's entry
uint32_t FUN_141491070(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void FUN_1409f8630(ComputedAt28* record, void* source)
{
    record->value = FUN_141491070(FUN_14148b470(source, 0));
}
}   // namespace f4m_1409f8630

// @f4 0x1409f8660
namespace f4m_1409f8660 {
class BSString_140044040;
class FastTravelCommand;
class MemoryManager;
class PipboyCommandResult;
namespace SendHUDMessage { void ShowHUDMessage(char const *, char const *, bool, bool); }
namespace nsPipboyMenu { bool CheckHardcoreFastTravel(unsigned int); }
class BSString_140044040 {
public:
    bool Set(char const *, unsigned __int64);
};
class FastTravelCommand {
public:
    virtual PipboyCommandResult const * DoValidate() const;
};
class MemoryManager {
    friend class FastTravelCommand;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t * DAT_14372f038;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_145aa4388;

uint64_t FUN_1409f8d30(uint8_t *, uint32_t, bool, bool, uint8_t *);

bool FUN_140e9c730(uint8_t *, uint32_t, uint8_t *);

// src: PC_PDB_2019 0x1409f8660
PipboyCommandResult const * FastTravelCommand::DoValidate() const
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    uint8_t *this_00;
    uint8_t *v2;
    char *v3;
    struct { char *f0; uint32_t f1; } m_s18;

    v2 = (uint8_t *)0x0;
    m_s18.f0 = (char *)0x0;
    m_s18.f1 = 0;
    v1 = nsPipboyMenu::CheckHardcoreFastTravel(*(uint32_t *)(self + 0x28));
    if (!v1) {
        ((BSString_140044040 *)((uint8_t *)&m_s18.f0))->Set((char const *)((char *)(DAT_14372f038)), 0);
    }
    else {
        v1 = FUN_140e9c730(DAT_145aa4388,*(uint32_t *)(self + 0x28), (uint8_t *)&m_s18.f0);
        if (v1) goto LAB_1409f86de;
    }
    v3 = "";
    if (m_s18.f0 != (char *)0x0) {
        v3 = m_s18.f0;
    }
    SendHUDMessage::ShowHUDMessage((char const *)(v3), (char const *)((char *)0x0), true, true);
LAB_1409f86de:
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x28, 0, false)));
    if (this_00 != (uint8_t *)0x0) {
        v2 = (uint8_t *) FUN_1409f8d30 (this_00,*(uint32_t *)(self + 8),v1,v1, (uint8_t *)&m_s18.f0);
    }
    v3 = m_s18.f0;
    if (m_s18.f0 != (char *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)((uint8_t *)(v3)), false);
    }
    return (PipboyCommandResult const *)(v2);
}
}   // namespace f4m_1409f8660

// @f4 0x1409f88b0
namespace f4m_1409f88b0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiValue;
};
extern void* DAT_142d121e0[];
void FUN_1409f9510(Object* apThis);

Object* FUN_1409f88b0(Object* apThis)
{
	FUN_1409f9510(apThis);
	apThis->pVtable = DAT_142d121e0;
	apThis->uiValue = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1409f88b0

// @f4 0x1409f88e0
namespace f4m_1409f88e0 {
// src: reasoned name. The record that keeps the computed value at +0x28.
struct ComputedAt28 {
    char unk00[0x28];
    uint32_t value;  // 28
};

void* FUN_14148b470(void* source, uint32_t index);  // the source's entry
uint32_t FUN_141491070(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void FUN_1409f88e0(ComputedAt28* record, void* source)
{
    record->value = FUN_141491070(FUN_14148b470(source, 0));
}
}   // namespace f4m_1409f88e0

// @f4 0x1409f8a10
namespace f4m_1409f8a10 {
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
bool FUN_1409f8a10(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f8a10

// @f4 0x1409f8a90
namespace f4m_1409f8a90 {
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
bool FUN_1409f8a90(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f8a90

// @f4 0x1409f8b20
namespace f4m_1409f8b20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409f8b20(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f8b20

// @f4 0x1409f8b40
namespace f4m_1409f8b40 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409f8b40(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409f8b40

// @f4 0x1409f8b90
namespace f4m_1409f8b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f8b90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409f8b90

// @f4 0x1409f8be0
namespace f4m_1409f8be0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f8be0(ManagedObject* const& object)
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
}   // namespace f4m_1409f8be0

// @f4 0x1409f8c60
namespace f4m_1409f8c60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409f8c60(void* apArg1, int apArg2)
{
    FUN_1409f9540(apArg1, apArg2);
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
}   // namespace f4m_1409f8c60

// @f4 0x1409f8cc0
namespace f4m_1409f8cc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409f8cc0(void* apArg1, int apArg2)
{
    FUN_1409f9540(apArg1, apArg2);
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
}   // namespace f4m_1409f8cc0

// @f4 0x1409f8da0
namespace f4m_1409f8da0 {
extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_145a5fb30[];
extern uint8_t DAT_145a5fb38[];
void FUN_1409f99c0();
uint64_t FUN_141b42900(uint64_t);
uint64_t FUN_141489ea0(uint64_t, uint8_t);
uint64_t FUN_14148b6d0(uint64_t, uint64_t);
void FUN_14148aae0(uint64_t, uint64_t);
uint64_t FUN_141489d30(uint64_t, uint64_t);

void FUN_1409f8da0(int64_t argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t *value3;
  uint8_t value4 [48];
  
  FUN_1409f99c0();
  value1 = FUN_141b42900((uint64_t)(reinterpret_cast<uintptr_t>(DAT_145a5fb30)));
  value2 = FUN_141489ea0((uint64_t)(value4),(uint8_t)(*(uint8_t *)(argument1 + 0x10)));
  value1 = FUN_14148b6d0((uint64_t)(argument2),(uint64_t)(value1));
  FUN_14148aae0((uint64_t)(value1),(uint64_t)(value2));
  if (*(char *)(argument1 + 0x10) == '\0') {
    value3 = DAT_142c4bb83;
    if (*(uint8_t **)(argument1 + 0x18) != (uint8_t *)0x0) {
      value3 = *(uint8_t **)(argument1 + 0x18);
    }
    value1 = FUN_141b42900((uint64_t)(reinterpret_cast<uintptr_t>(DAT_145a5fb38)));
    value2 = FUN_141489d30((uint64_t)(value4),(uint64_t)(value3));
    value1 = FUN_14148b6d0((uint64_t)(argument2),(uint64_t)(value1));
    FUN_14148aae0((uint64_t)(value1),(uint64_t)(value2));
  }
  return;
}
}   // namespace f4m_1409f8da0

// @f4 0x1409f8e60
namespace f4m_1409f8e60 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d12208[];
void FUN_141b0f450(void*, void*);

void FUN_1409f8e60(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u18 = 0;
	apThis->pVtable = DAT_142d12208;
	return;
	}
	apThis->pVtable = DAT_142d12208;
}
}   // namespace f4m_1409f8e60

// @f4 0x1409f8ef0
namespace f4m_1409f8ef0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f8e60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409f8ef0(void* apArg1, int apArg2)
{
    FUN_1409f8e60(apArg1, apArg2);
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
}   // namespace f4m_1409f8ef0

// @f4 0x1409f8f50
namespace f4m_1409f8f50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (PipboyCommandResult, vtable slot 0 is its scalar deleting destructor)
class PipboyCommandResult
{
public:
	virtual ~PipboyCommandResult() {}

	void* FUN_1409f8f50(unsigned int flags);
};

void* PipboyCommandResult::FUN_1409f8f50(unsigned int flags)
{
	this->PipboyCommandResult::~PipboyCommandResult();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409f8f50
