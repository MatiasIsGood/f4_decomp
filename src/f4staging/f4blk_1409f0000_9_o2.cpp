// src/f4staging/f4blk_1409f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1409f9010
namespace f4m_1409f9010 {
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
bool FUN_1409f9010(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9010

// @f4 0x1409f9060
namespace f4m_1409f9060 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f9060 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f9060 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f9060* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409f9060* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409f9060(void* context, Entry1409f9060** item)
{
    EntryManager1409f9060* manager = DAT_1458cd0a0;
    Entry1409f9060* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f9060

// @f4 0x1409f90b0
namespace f4m_1409f90b0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned char uiValue;
};
extern void* DAT_142d12368[];
void FUN_1409f9510(Object* apThis);

Object* FUN_1409f90b0(Object* apThis)
{
	FUN_1409f9510(apThis);
	apThis->pVtable = DAT_142d12368;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1409f90b0

// @f4 0x1409f90e0
namespace f4m_1409f90e0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_140b88dc0();
void FUN_141b0f450(void*, void*);
void FUN_1409f99a0(unsigned __int64, unsigned int, unsigned char, unsigned int);

void FUN_1409f90e0(Object* apThis)
{
	FUN_140b88dc0();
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
}   // namespace f4m_1409f90e0

// @f4 0x1409f9160
namespace f4m_1409f9160 {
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
bool FUN_1409f9160(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9160

// @f4 0x1409f91e0
namespace f4m_1409f91e0 {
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
bool FUN_1409f91e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f91e0

// @f4 0x1409f9270
namespace f4m_1409f9270 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409f9270(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f9270

// @f4 0x1409f9290
namespace f4m_1409f9290 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409f9290(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409f9290

// @f4 0x1409f92e0
namespace f4m_1409f92e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f92e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409f92e0

// @f4 0x1409f9330
namespace f4m_1409f9330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f9330(ManagedObject* const& object)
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
}   // namespace f4m_1409f9330

// @f4 0x1409f93a0
namespace f4m_1409f93a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409f93a0(void* apArg1, int apArg2)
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
}   // namespace f4m_1409f93a0

// @f4 0x1409f9470
namespace f4m_1409f9470 {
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
bool FUN_1409f9470(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9470

// @f4 0x1409f94c0
namespace f4m_1409f94c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f94c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409f94c0

// @f4 0x1409f9510
namespace f4m_1409f9510 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};

extern void* DAT_142d124b8[];

Object* FUN_1409f9510(Object* apThis, unsigned int auiArg1)
{
	apThis->u8 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_142d124b8;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_1409f9510

// @f4 0x1409f9540
namespace f4m_1409f9540 {
extern "C" void* DAT_142d124b8;

struct PipboyCommand_1409f9540 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_1409f9540(PipboyCommand_1409f9540* self)
{
    self->vtable = &DAT_142d124b8;
    void* p10 = self->unk10;
    if (p10 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p10);
        reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p10, 1);
    }
    void* p18 = self->unk18;
    if (p18 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p18);
        reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p18, 1);
    }
}
}   // namespace f4m_1409f9540

// @f4 0x1409f9590
namespace f4m_1409f9590 {
// src: reasoned name unknown; kept as the placeholder.

extern void* DAT_1458d0af0;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

bool FUN_140c06490(void* obj);
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t align, bool aligned);
void* FUN_1409f99a0(void* mem, uint32_t count, uint64_t a, uint64_t b);

struct Owner1409f9590 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    uint32_t unk08val;
    uint32_t pad0c;
    void* unk10ptr;
    uint64_t unk18;
    uint8_t unk20;

    void FUN_1409f9590();
};

// Creates the backing object: a fresh heap object when allowed, otherwise the virtual default.
void Owner1409f9590::FUN_1409f9590()
{
    if (!unk20 && FUN_140c06490(DAT_1458d0af0)) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
        unk10ptr = mem ? FUN_1409f99a0(mem, unk08val, 0, 0) : mem;
    } else {
        unk10ptr = unk10();
    }
}
}   // namespace f4m_1409f9590

// @f4 0x1409f9630
namespace f4m_1409f9630 {
// src: reasoned name. An object that caches the answer of its virtual slot 3 at +0x18.
class CachesSlot3 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* Compute();  // 03 (reasoned name)

    char unk08[0x10];  // 08
    void* cached;      // 18
};

// src: reasoned name. Asks virtual slot 3 and keeps the answer.
void FUN_1409f9630(CachesSlot3* object)
{
    object->cached = object->Compute();
}
}   // namespace f4m_1409f9630

// @f4 0x1409f9650
namespace f4m_1409f9650 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void FUN_1409f99a0(void* self, uint32_t a, bool b, uint32_t c);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1409f9650 {
    uint8_t unk00[8];
    uint32_t f08;
};

extern "C" void FUN_1409f9650(Cls_1409f9650* self)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(&DAT_1438cc980, 0x10U, 0U, 0U);
    if (result != nullptr) {
        FUN_1409f99a0(result, self->f08, true, 0U);
    }
}
}   // namespace f4m_1409f9650

// @f4 0x1409f96d0
namespace f4m_1409f96d0 {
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
bool FUN_1409f96d0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f96d0

// @f4 0x1409f9750
namespace f4m_1409f9750 {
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
bool FUN_1409f9750(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9750

// @f4 0x1409f97e0
namespace f4m_1409f97e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409f97e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f97e0

// @f4 0x1409f9800
namespace f4m_1409f9800 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_1409f9800(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_1409f9800

// @f4 0x1409f9850
namespace f4m_1409f9850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f9850(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409f9850

// @f4 0x1409f98a0
namespace f4m_1409f98a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f98a0(ManagedObject* const& object)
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
}   // namespace f4m_1409f98a0

// @f4 0x1409f9900
namespace f4m_1409f9900 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    Object3* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d124b8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1409f9900(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d124b8;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
    }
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
}   // namespace f4m_1409f9900

// @f4 0x1409f99a0
namespace f4m_1409f99a0 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
};

extern void* DAT_142d12208[];

Object* FUN_1409f99a0(Object* apThis, unsigned int auiArg1, unsigned char auiArg2, unsigned char auiArg3)
{
	apThis->u8 = (unsigned int)auiArg1;
	apThis->uc = (unsigned char)auiArg2;
	apThis->pVtable = DAT_142d12208;
	apThis->ud = (unsigned char)auiArg3;
	return apThis;
}
}   // namespace f4m_1409f99a0

// @f4 0x1409f99c0
namespace f4m_1409f99c0 {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
};

struct Localm38
{
	char pad00[0x30];
};

extern char DAT_145a5fbc0[];
extern char DAT_145a5fbc8[];
unsigned __int64 FUN_141b42900(void*);
unsigned __int64 FUN_141489c90(void*, unsigned int);
unsigned __int64 FUN_14148b6d0(unsigned __int64, unsigned __int64);
void FUN_14148aae0(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_141489ea0(void*, unsigned int);

void FUN_1409f99c0(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = FUN_141b42900(DAT_145a5fbc0);
	unsigned __int64 r1 = FUN_141489c90(&kLocalm38, apThis->u8);
	unsigned __int64 r2 = FUN_14148b6d0(auiArg1, r0);
	FUN_14148aae0(r2, r1);
	unsigned __int64 r4 = FUN_141b42900(DAT_145a5fbc8);
	unsigned __int64 r5 = FUN_141489ea0(&kLocalm38, apThis->uc);
	unsigned __int64 r6 = FUN_14148b6d0(auiArg1, r4);
	FUN_14148aae0(r6, r5);
}
}   // namespace f4m_1409f99c0

// @f4 0x1409f9ad0
namespace f4m_1409f9ad0 {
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
bool FUN_1409f9ad0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9ad0

// @f4 0x1409f9b20
namespace f4m_1409f9b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f9b20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409f9b20

// @f4 0x1409f9b70
namespace f4m_1409f9b70 {
extern char DAT_142d12618;

struct VtableObject {
    void* vtable;
};

void FUN_1409f9510(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1409f9b70(VtableObject* object)
{
    FUN_1409f9510(object);
    object->vtable = &DAT_142d12618;
    return object;
}
}   // namespace f4m_1409f9b70

// @f4 0x1409f9ba0
namespace f4m_1409f9ba0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

extern unsigned __int64 DAT_145aa4388;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_140ea7250(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_1409f99a0(unsigned __int64, unsigned int, unsigned char, unsigned int);

void FUN_1409f9ba0(Object* apThis)
{
	FUN_140ea7250(DAT_145aa4388);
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
}   // namespace f4m_1409f9ba0

// @f4 0x1409f9c20
namespace f4m_1409f9c20 {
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
bool FUN_1409f9c20(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9c20

// @f4 0x1409f9ca0
namespace f4m_1409f9ca0 {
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
bool FUN_1409f9ca0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9ca0

// @f4 0x1409f9d30
namespace f4m_1409f9d30 {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* DAT_1438ccfd8;
bool FUN_140004050(ResourceRegistry* registry, const ResourceHandle& handle);

struct ResourceReleaseVisitor
{
    bool FUN_1409f9d30(const ResourceHandle& handle);
};

bool ResourceReleaseVisitor::FUN_1409f9d30(const ResourceHandle& handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f9d30

// @f4 0x1409f9d50
namespace f4m_1409f9d50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409f9d50(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409f9d50

// @f4 0x1409f9da0
namespace f4m_1409f9da0 {
struct Item_1409f9da0
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager_1409f9da0
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager_1409f9da0* DAT_1438ccfd0;

void FUN_1400041b0(void* queue, Item_1409f9da0* item);

struct Visitor_1409f9da0
{
    bool FUN_1409f9da0(Item_1409f9da0* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor_1409f9da0::FUN_1409f9da0(Item_1409f9da0* const& item)
{
    Item_1409f9da0* current = item;
    Manager_1409f9da0* manager = DAT_1438ccfd0;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace f4m_1409f9da0

// @f4 0x1409f9df0
namespace f4m_1409f9df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409f9df0(ManagedObject* const& object)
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
}   // namespace f4m_1409f9df0

// @f4 0x1409f9e60
namespace f4m_1409f9e60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409f9e60(void* apArg1, int apArg2)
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
}   // namespace f4m_1409f9e60

// @f4 0x1409f9f30
namespace f4m_1409f9f30 {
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
bool FUN_1409f9f30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9f30

// @f4 0x1409f9f80
namespace f4m_1409f9f80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f9f80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f9f80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f9f80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409f9f80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409f9f80(void* context, Entry1409f9f80** item)
{
    EntryManager1409f9f80* manager = DAT_1458cd0a0;
    Entry1409f9f80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f9f80

// @f4 0x1409f9fd0
namespace f4m_1409f9fd0 {
// src: PC_PDB_2019 0x1409f9fd0
extern "C" void FUN_1409f9510(void* self, unsigned int auiId);
extern void* DAT_142d12768;
class SetCustomMapMarkerCommand
{
public:
    SetCustomMapMarkerCommand(unsigned int auiId);
        char pad00[0x28]; float fPositionX; float fPositionY; bool isLocalMap;

};
SetCustomMapMarkerCommand::SetCustomMapMarkerCommand(unsigned int auiId)
{
    FUN_1409f9510(this, auiId);
    *(void**)this = &DAT_142d12768;
    fPositionX = 0.0f;
    fPositionY = 0.0f;
    isLocalMap = false;
}
}   // namespace f4m_1409f9fd0
