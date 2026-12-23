// src/f4staging/f4blk_1409f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1409fb030
namespace f4m_1409fb030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fb030(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fb030

// @f4 0x1409fb080
namespace f4m_1409fb080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fb080(ManagedObject* const& object)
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
}   // namespace f4m_1409fb080

// @f4 0x1409fb0f0
namespace f4m_1409fb0f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fb0f0(void* apArg1, int apArg2)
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
}   // namespace f4m_1409fb0f0

// @f4 0x1409fb1c0
namespace f4m_1409fb1c0 {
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
bool FUN_1409fb1c0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fb1c0

// @f4 0x1409fb210
namespace f4m_1409fb210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fb210(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fb210

// @f4 0x1409fb260
namespace f4m_1409fb260 {
class PipboyCommand
{
public:
    PipboyCommand(unsigned int auiId) throw();
    virtual ~PipboyCommand();
    char pad08[0x20];
};

// src: PC_PDB_2019 0x1409fb260
class ToggleComponentFavoriteCommand : public PipboyCommand
{
public:
    ToggleComponentFavoriteCommand(unsigned int auiId) throw();
    virtual ~ToggleComponentFavoriteCommand();

    unsigned int uiInventoryVersion;    // 0x28
    unsigned int uiComponentID;         // 0x2c
};

ToggleComponentFavoriteCommand::ToggleComponentFavoriteCommand(unsigned int auiId) throw()
    : PipboyCommand(auiId), uiInventoryVersion(0), uiComponentID(0)
{
}
}   // namespace f4m_1409fb260

// @f4 0x1409fb290
namespace f4m_1409fb290 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
	unsigned int u2c;
};

unsigned __int64 FUN_14148b470(unsigned __int64, unsigned int);
unsigned int FUN_141491070(unsigned __int64);

void FUN_1409fb290(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_14148b470(auiArg1, 0);
	unsigned __int64 v0 = r0;
	unsigned int r1 = FUN_141491070(v0);
	apThis->u2c = (unsigned int)r1;
	unsigned __int64 v1 = r1;
	unsigned __int64 r2 = FUN_14148b470(auiArg1, 1);
	unsigned __int64 v2 = r2;
	unsigned int r3 = FUN_141491070(v2);
	unsigned __int64 v3 = r3;
	apThis->u28 = (unsigned int)v3;
}
}   // namespace f4m_1409fb290

// @f4 0x1409fb2e0
namespace f4m_1409fb2e0 {
struct MemoryManager_1409f8070;

struct MemoryManager_1409fb2e0;
extern MemoryManager_1409f8070 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager_1409f8070*,int32_t*);
void* FUN_141b0efd0(MemoryManager_1409f8070*,size_t,uint32_t,bool);

struct Request_1409fb2e0 {
    uint8_t unk00[8];
    uint32_t id;               
    uint8_t unk0c[0x1c];
    uint32_t expected;         
};

extern uint8_t* DAT_1458d0af0;

uint32_t FUN_140c0c330(void* source);
void* FUN_1409f99a0(void* object, uint32_t id, bool satisfied, uint32_t flags);

void* FUN_1409fb2e0(Request_1409fb2e0* request)
{
    bool satisfied = request->expected == FUN_140c0c330(DAT_1458d0af0 + 0x358);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((MemoryManager_1409f8070*)&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0((MemoryManager_1409f8070*)&DAT_1438cc980, 0x10, 0, false);
    if (memory)
        return FUN_1409f99a0(memory, request->id, satisfied, 0);
    return 0;
}
}   // namespace f4m_1409fb2e0

// @f4 0x1409fb370
namespace f4m_1409fb370 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x20];
	unsigned int u2c;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_140b8f140(unsigned int);
void FUN_141b0f450(void*, void*);
void FUN_1409f99a0(unsigned __int64, unsigned int, unsigned char, unsigned int);

void FUN_1409fb370(Object* apThis)
{
	FUN_140b8f140(apThis->u2c);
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
}   // namespace f4m_1409fb370

// @f4 0x1409fb3f0
namespace f4m_1409fb3f0 {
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
bool FUN_1409fb3f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fb3f0

// @f4 0x1409fb470
namespace f4m_1409fb470 {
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
bool FUN_1409fb470(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fb470

// @f4 0x1409fb500
namespace f4m_1409fb500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409fb500(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fb500

// @f4 0x1409fb520
namespace f4m_1409fb520 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_1409fb520(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_1409fb520

// @f4 0x1409fb570
namespace f4m_1409fb570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fb570(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fb570

// @f4 0x1409fb5c0
namespace f4m_1409fb5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fb5c0(ManagedObject* const& object)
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
}   // namespace f4m_1409fb5c0

// @f4 0x1409fb630
namespace f4m_1409fb630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fb630(void* apArg1, int apArg2)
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
}   // namespace f4m_1409fb630

// @f4 0x1409fb690
namespace f4m_1409fb690 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t FUN_1409fb690(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::FUN_1409fb690(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_1409fb690

// @f4 0x1409fb6c0
namespace f4m_1409fb6c0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t FUN_1409fb6c0(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_1409fb6c0

// @f4 0x1409fb6f0
namespace f4m_1409fb6f0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* DAT_142d12b80[];
void FUN_1409f9510(Object* apThis);

Object* FUN_1409fb6f0(Object* apThis)
{
	FUN_1409f9510(apThis);
	apThis->pVtable = DAT_142d12b80;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1409fb6f0

// @f4 0x1409fb720
namespace f4m_1409fb720 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
};

unsigned __int64 FUN_14148b470(unsigned __int64, unsigned int);
unsigned int FUN_141491070(unsigned __int64);

void FUN_1409fb720(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_14148b470(auiArg1, 0);
	unsigned __int64 v0 = r0;
	unsigned int r1 = FUN_141491070(v0);
	apThis->u28 = (unsigned int)r1;
	unsigned __int64 v1 = r1;
	unsigned __int64 r2 = FUN_14148b470(auiArg1, 1);
	unsigned __int64 v2 = r2;
	unsigned int r3 = FUN_141491070(v2);
	apThis->u2c = (unsigned int)r3;
	unsigned __int64 v3 = r3;
	unsigned __int64 r4 = FUN_14148b470(auiArg1, 2);
	unsigned __int64 v4 = r4;
	unsigned int r5 = FUN_141491070(v4);
	unsigned __int64 v5 = r5;
	apThis->u30 = (unsigned int)v5;
}
}   // namespace f4m_1409fb720

// @f4 0x1409fb790
namespace f4m_1409fb790 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

class TESQuest
{
public:
	uint8_t unk00[0xf4];
	uint16_t flags;  // 0xF4

	bool IsEnabled() const { return (flags & 1) != 0; }
	bool IsCompleted() const { return (flags >> 1) & 1; }
	bool IsFailed() const { return (flags >> 6) & 1; }
};

TESQuest* FUN_140c353f0(uint32_t formID);

class PipboyCommandResult
{
public:
	PipboyCommandResult* FUN_1409f99a0(uint32_t id, bool success, bool unk0D);
};

class ToggleQuestActiveStatusCommand
{
public:
	virtual ~ToggleQuestActiveStatusCommand();

	uint32_t id;       // 0x08
	uint8_t unk0C[0x1c];
	uint32_t questID;  // 0x28
	uint32_t unk2C;
	int32_t valueType;  // 0x30

	PipboyCommandResult* FUN_1409fb790();
};

// Builds the result of toggling a quest's active status: the command succeeds when no quest is
// given with value type 6, or when the quest is enabled and neither completed nor failed.
PipboyCommandResult* ToggleQuestActiveStatusCommand::FUN_1409fb790()
{
	bool success;
	uint32_t formID = questID;
	if (formID == 0 && valueType == 6) {
		success = true;
	} else {
		success = false;
		TESQuest* quest = FUN_140c353f0(formID);
		if (quest) {
			if (quest->IsEnabled() && !quest->IsCompleted() && !quest->IsFailed())
				success = true;
			else
				success = false;
		}
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(0x10, 0, false);
	if (memory)
		return static_cast<PipboyCommandResult*>(memory)->FUN_1409f99a0(id, success, false);
	return 0;
}
}   // namespace f4m_1409fb790

// @f4 0x1409fb850
namespace f4m_1409fb850 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x1c];
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_140c4b840(unsigned int, unsigned int, unsigned int);
void FUN_141b0f450(void*, void*);
void FUN_1409f99a0(unsigned __int64, unsigned int, unsigned char, unsigned int);

void FUN_1409fb850(Object* apThis)
{
	FUN_140c4b840(apThis->u28, apThis->u2c, apThis->u30);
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
}   // namespace f4m_1409fb850

// @f4 0x1409fb8d0
namespace f4m_1409fb8d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fb8d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1409fb8d0

// @f4 0x1409fb9b0
namespace f4m_1409fb9b0 {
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
bool FUN_1409fb9b0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fb9b0

// @f4 0x1409fba00
namespace f4m_1409fba00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fba00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fba00

// @f4 0x1409fba50
namespace f4m_1409fba50 {
// The command's vtable.  src: RTTI (??_7ToggleRadioStationCommand@@6B@)
extern "C" void* DAT_142d12cc8;

// PipboyCommand constructor (the command base class).  src: reasoned name
// (0x1409f9510, the base constructor that installs ??_7PipboyCommand@@6B@)
extern "C" void FUN_1409f9510(void* self, int32_t commandType);

// A Pipboy command that toggles the radio station.  src: RTTI
// (??_7ToggleRadioStationCommand@@6B@)
struct ToggleRadioStationCommand
{
    void* vtable;             // 0x00
    uint8_t base008[0x20];    // 0x08  the PipboyCommand part
    int32_t station;          // 0x28

    ToggleRadioStationCommand(int32_t commandType);
};

// src: RTTI (??_7ToggleRadioStationCommand@@6B@)
ToggleRadioStationCommand::ToggleRadioStationCommand(int32_t commandType)
{
    FUN_1409f9510(this, commandType);
    this->vtable = &DAT_142d12cc8;
    this->station = -1;
}
}   // namespace f4m_1409fba50

// @f4 0x1409fba80
namespace f4m_1409fba80 {
// src: reasoned name. The record that keeps the computed value at +0x28.
struct ComputedAt28 {
    char unk00[0x28];
    uint32_t value;  // 28
};

void* FUN_14148b470(void* source, uint32_t index);  // the source's entry
uint32_t FUN_141491070(void* entry);  // the entry's value

// src: reasoned name (one instance of a template). Stores the value of the source's first entry.
void FUN_1409fba80(ComputedAt28* record, void* source)
{
    record->value = FUN_141491070(FUN_14148b470(source, 0));
}
}   // namespace f4m_1409fba80

// @f4 0x1409fbab0
namespace f4m_1409fbab0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xa28];
    unsigned char ma28; // +0xa28
};

extern Object2* DAT_1458d0af0;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1409f99a0(void*, int, bool, int);
void* FUN_140c4ba80(void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1409fbab0(Object* apArg1)
{
    void* result = FUN_140c4ba80(&DAT_1458d0af0->ma28, apArg1->m28);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x10, 0, 0);
    if (result3 != 0)
    {
        return FUN_1409f99a0(result3, apArg1->m8, (result != 0), 0);
    }
    return result3;
}
}   // namespace f4m_1409fbab0

// @f4 0x1409fbcf0
namespace f4m_1409fbcf0 {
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
bool FUN_1409fbcf0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fbcf0

// @f4 0x1409fbd70
namespace f4m_1409fbd70 {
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
bool FUN_1409fbd70(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fbd70

// @f4 0x1409fbdf0
namespace f4m_1409fbdf0 {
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
bool FUN_1409fbdf0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fbdf0

// @f4 0x1409fbe70
namespace f4m_1409fbe70 {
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

extern RegistryHost* DAT_1458d0800;  // the host singleton

void FUN_14010d0b0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fbe70(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14010d0b0(DAT_1458d0800->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fbe70

// @f4 0x1409fbef0
namespace f4m_1409fbef0 {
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

extern RegistryHost* DAT_1458cf070;  // the host singleton

void FUN_14010ced0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fbef0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14010ced0(DAT_1458cf070->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fbef0

// @f4 0x1409fbf80
namespace f4m_1409fbf80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409fbf80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fbf80

// @f4 0x1409fbfa0
namespace f4m_1409fbfa0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fbfa0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fbfa0

// @f4 0x1409fbff0
namespace f4m_1409fbff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fbff0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fbff0
