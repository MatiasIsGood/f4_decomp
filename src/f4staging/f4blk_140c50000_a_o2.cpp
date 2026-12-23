// src/f4staging/f4blk_140c50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140c5a010
namespace f4m_140c5a010 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5a010 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5a010 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5a010* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c5a010* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5a010(void* context, Entry140c5a010** item)
{
    EntryManager140c5a010* manager = DAT_1458cd0a0;
    Entry140c5a010* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5a010

// @f4 0x140c5a060
namespace f4m_140c5a060 {
// vftable of DarknessEffect.  src: RTTI
extern const void* const DAT_142d2e598[];

struct Effect140c5a060 {
    const void* const* vftable;

    Effect140c5a060* FUN_140c5a060();
};
// Base class constructor.
void FUN_140c8a820(Effect140c5a060* effect);

// src: RTTI - DarknessEffect constructor.
Effect140c5a060* Effect140c5a060::FUN_140c5a060()
{
    FUN_140c8a820(this);
    vftable = DAT_142d2e598;
    return this;
}
}   // namespace f4m_140c5a060

// @f4 0x140c5a090
namespace f4m_140c5a090 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2e598[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c8a820(void* mem, void* a, void* b, void* c);
}

struct _140c5a090_Tls {
    uint32_t prev;
    _140c5a090_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c5a090_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c5a090_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5a090(void* a, void* b, void* c) {
    _140c5a090_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5a090_Obj* obj = (_140c5a090_Obj*)FUN_141b0efd0(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        FUN_140c8a820(obj, a, b, c);
        obj->vtbl = DAT_142d2e598;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5a090

// @f4 0x140c5a200
namespace f4m_140c5a200 {
struct Menu;
struct MenuSource;
struct Movie;
struct MovieTarget;
struct MovieProperty;

struct MovieDispatch {
    void* movieMethods[140];
    MovieTarget* (*getTarget)(Movie*);
};

struct PropertyProvider;

struct PropertyDispatch {
    void* destroy;
    float (*readNumber)(PropertyProvider*, const MovieProperty*);
};

struct PropertyProvider {
    const PropertyDispatch* dispatch;
};

struct Movie {
    const MovieDispatch* dispatch;
    std::aligned_storage<0x50, 8>::type movieState;
    PropertyProvider properties;
};

struct Menu {
    std::aligned_storage<0x58, 8>::type menuState;
    MenuSource* source;
    std::aligned_storage<0x38, 8>::type propertyState;
    const MovieProperty* property;
};

void FUN_140c8b0d0(Menu*);
Movie* FUN_140c6cc60(MenuSource*);
void FUN_1427d7010(MovieTarget*, float);

void FUN_140c5a200(Menu* menu)
{
    FUN_140c8b0d0(menu);
    if (menu->source) {
        Movie* movie = FUN_140c6cc60(menu->source);
        if (movie && movie->dispatch->getTarget(movie)) {
            const float percent = movie->properties.dispatch->readNumber(&movie->properties, menu->property);
            float opacity = 1.0f - percent * 0.01f;
            if (!(opacity >= 0.0f))
                opacity = 0.0f;
            else if (opacity > 1.0f)
                opacity = 1.0f;
            FUN_1427d7010(movie->dispatch->getTarget(movie), opacity);
        }
    }
}
}   // namespace f4m_140c5a200

// @f4 0x140c5a2c0
namespace f4m_140c5a2c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5a2c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5a2c0

// @f4 0x140c5a340
namespace f4m_140c5a340 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5a340(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5a340

// @f4 0x140c5a3d0
namespace f4m_140c5a3d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5a3d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5a3d0

// @f4 0x140c5a3f0
namespace f4m_140c5a3f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5a3f0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5a3f0

// @f4 0x140c5a440
namespace f4m_140c5a440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5a440(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5a440

// @f4 0x140c5a490
namespace f4m_140c5a490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5a490(ManagedObject* const& object)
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
}   // namespace f4m_140c5a490

// @f4 0x140c5a500
namespace f4m_140c5a500 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DarknessEffect;

void FUN_140c4e550(DarknessEffect* object);  // DarknessEffect's destructor

// src: RTTI (slot 0 of DarknessEffect's vtable, .?AVDarknessEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DarknessEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c5a500

// @f4 0x140c5a5d0
namespace f4m_140c5a5d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5a5d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5a5d0

// @f4 0x140c5a620
namespace f4m_140c5a620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5a620(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5a620

// @f4 0x140c5a680
namespace f4m_140c5a680 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5a680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5a680

// @f4 0x140c5a700
namespace f4m_140c5a700 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5a700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5a700

// @f4 0x140c5a790
namespace f4m_140c5a790 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5a790(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5a790

// @f4 0x140c5a7b0
namespace f4m_140c5a7b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5a7b0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5a7b0

// @f4 0x140c5a800
namespace f4m_140c5a800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5a800(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5a800

// @f4 0x140c5a850
namespace f4m_140c5a850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5a850(ManagedObject* const& object)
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
}   // namespace f4m_140c5a850

// @f4 0x140c5a8b0
namespace f4m_140c5a8b0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2e7d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_140c5a8b0();
};
// Base class constructor.
void FUN_140c4e360(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_140c5a8b0()
{
    FUN_140c4e360(this);
    vftable = DAT_142d2e7d8;
    return this;
}
}   // namespace f4m_140c5a8b0

// @f4 0x140c5a8f0
namespace f4m_140c5a8f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DetectLifeEffect;

void FUN_140c4e550(DetectLifeEffect* object);  // DetectLifeEffect's destructor

// src: RTTI (slot 0 of DetectLifeEffect's vtable, .?AVDetectLifeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DetectLifeEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c5a8f0

// @f4 0x140c5a950
namespace f4m_140c5a950 {
uint64_t FUN_140c6cc60(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1459d6fd0;

bool FUN_140c5a950(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t value2 = FUN_140c6cc60(value1, arg2, arg3, arg4);
    const uint64_t value3 = DAT_1459d6fd0;
    return value2 != value3;
}
}   // namespace f4m_140c5a950

// @f4 0x140c5a970
namespace f4m_140c5a970 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned __int64 DAT_1459d6fd0;
unsigned __int64 FUN_140c6cc60(unsigned __int64);

unsigned char FUN_140c5a970(Object* apThis)
{
	unsigned __int64 v0 = apThis->u8;
	if (v0)
	{
	if (v0 == DAT_1459d6fd0)
	{
	unsigned __int64 v1 = apThis->u0;
	if (v1)
	{
	unsigned __int64 r0 = FUN_140c6cc60(v1);
	if (r0)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c5a970

// @f4 0x140c5a9b0
namespace f4m_140c5a9b0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2e7d8[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c4e360(void* mem, void* a, void* b, void* c);
}

struct _140c5a9b0_Tls {
    uint32_t prev;
    _140c5a9b0_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c5a9b0_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c5a9b0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5a9b0(void* a, void* b, void* c) {
    _140c5a9b0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5a9b0_Obj* obj = (_140c5a9b0_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->vtbl = DAT_142d2e7d8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5a9b0

// @f4 0x140c5aa70
namespace f4m_140c5aa70 {
void FUN_140c50a00();

void FUN_140c5aa70(void)
{
    FUN_140c50a00();
    return;
}
}   // namespace f4m_140c5aa70

// @f4 0x140c5aa80
namespace f4m_140c5aa80 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c5aa80(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c5aa80

// @f4 0x140c5aaa0
namespace f4m_140c5aaa0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c5aaa0(void **item);
};

bool HolderStub::FUN_140c5aaa0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c5aaa0

// @f4 0x140c5aae0
namespace f4m_140c5aae0 {
// Copies the 32-bit value at src into dst and returns dst.
void * FUN_140c5aae0(void * dst, const void * src)
{
    *(int *)dst = *(int *)src;
    return dst;
}
}   // namespace f4m_140c5aae0

// @f4 0x140c5aaf0
namespace f4m_140c5aaf0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5aaf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5aaf0

// @f4 0x140c5ab40
namespace f4m_140c5ab40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5ab40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5ab40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5ab40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c5ab40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5ab40(void* context, Entry140c5ab40** item)
{
    EntryManager140c5ab40* manager = DAT_1458cd0a0;
    Entry140c5ab40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5ab40

// @f4 0x140c5aba0
namespace f4m_140c5aba0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5aba0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5aba0

// @f4 0x140c5ac20
namespace f4m_140c5ac20 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5ac20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5ac20

// @f4 0x140c5aca0
namespace f4m_140c5aca0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5aca0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5aca0

// @f4 0x140c5ad30
namespace f4m_140c5ad30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5ad30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5ad30

// @f4 0x140c5ad50
namespace f4m_140c5ad50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5ad50(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5ad50

// @f4 0x140c5ada0
namespace f4m_140c5ada0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5ada0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5ada0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5ada0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c5ada0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5ada0(void* context, Entry140c5ada0** item)
{
    EntryManager140c5ada0* manager = DAT_1438ccfd0;
    Entry140c5ada0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5ada0

// @f4 0x140c5adf0
namespace f4m_140c5adf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5adf0(ManagedObject* const& object)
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
}   // namespace f4m_140c5adf0

// @f4 0x140c5ae50
namespace f4m_140c5ae50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5ae50(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5ae50

// @f4 0x140c5aea0
namespace f4m_140c5aea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5aea0(ManagedObject* const& object)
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
}   // namespace f4m_140c5aea0

// @f4 0x140c5af00
namespace f4m_140c5af00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2e9d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_140c5af00();
};
// Base class constructor.
void FUN_140c84180(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_140c5af00()
{
    FUN_140c84180(this);
    vftable = DAT_142d2e9d8;
    return this;
}
}   // namespace f4m_140c5af00

// @f4 0x140c5af50
namespace f4m_140c5af50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DisarmEffect;

void FUN_140c4e550(DisarmEffect* object);  // DisarmEffect's destructor

// src: RTTI (slot 0 of DisarmEffect's vtable, .?AVDisarmEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisarmEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c5af50

// @f4 0x140c5afb0
namespace f4m_140c5afb0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_140c6cc60(unsigned __int64);
unsigned char FUN_140d8fc20(unsigned __int64);
unsigned short FUN_140d79e90(unsigned __int64);
unsigned char FUN_140c4e230(unsigned int, Object*);

unsigned char FUN_140c5afb0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140c6cc60(v0);
	if (r0)
	{
	unsigned char r1 = FUN_140d8fc20(r0);
	if ((unsigned char)r1)
	{
	unsigned short r2 = FUN_140d79e90(r0);
	unsigned char r3 = FUN_140c4e230((unsigned short)r2, apThis);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c5afb0
