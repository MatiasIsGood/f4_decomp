// src/f4staging/f4blk_140c50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <type_traits>

// @f4 0x140c5d070
namespace f4m_140c5d070 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5d070(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d070

// @f4 0x140c5d0f0
namespace f4m_140c5d0f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5d0f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d0f0

// @f4 0x140c5d180
namespace f4m_140c5d180 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5d180(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5d180

// @f4 0x140c5d1a0
namespace f4m_140c5d1a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5d1a0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5d1a0

// @f4 0x140c5d1f0
namespace f4m_140c5d1f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5d1f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5d1f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5d1f0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c5d1f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5d1f0(void* context, Entry140c5d1f0** item)
{
    EntryManager140c5d1f0* manager = DAT_1438ccfd0;
    Entry140c5d1f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5d1f0

// @f4 0x140c5d240
namespace f4m_140c5d240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5d240(ManagedObject* const& object)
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
}   // namespace f4m_140c5d240

// @f4 0x140c5d2a0
namespace f4m_140c5d2a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5d2a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5d2a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5d2a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c5d2a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5d2a0(void* context, Entry140c5d2a0** item)
{
    EntryManager140c5d2a0* manager = DAT_1458cd0a0;
    Entry140c5d2a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5d2a0

// @f4 0x140c5d2f0
namespace f4m_140c5d2f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5d2f0(ManagedObject* const& object)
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
}   // namespace f4m_140c5d2f0

// @f4 0x140c5d360
namespace f4m_140c5d360 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DualValueModifierEffect;

void FUN_140c4e550(DualValueModifierEffect* object);  // DualValueModifierEffect's destructor

// src: RTTI (slot 0 of DualValueModifierEffect's vtable, .?AVDualValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DualValueModifierEffect* object, unsigned int flags)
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
}   // namespace f4m_140c5d360

// @f4 0x140c5d430
namespace f4m_140c5d430 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5d430(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d430

// @f4 0x140c5d480
namespace f4m_140c5d480 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5d480 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5d480 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5d480* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c5d480* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5d480(void* context, Entry140c5d480** item)
{
    EntryManager140c5d480* manager = DAT_1458cd0a0;
    Entry140c5d480* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5d480

// @f4 0x140c5d500
namespace f4m_140c5d500 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2f268[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c4e360(void* mem, void* a, void* b, void* c);
}

struct _140c5d500_Tls {
    uint32_t prev;
    _140c5d500_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c5d500_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c5d500_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5d500(void* a, void* b, void* c) {
    _140c5d500_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5d500_Obj* obj = (_140c5d500_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->vtbl = DAT_142d2f268;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5d500

// @f4 0x140c5d5c0
namespace f4m_140c5d5c0 {
class EtherealizationEffect;

// src: RTTI (slot 5 of EtherealizationEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c5d5c0(EtherealizationEffect* object)
{
}
}   // namespace f4m_140c5d5c0

// @f4 0x140c5d5d0
namespace f4m_140c5d5d0 {
// Starts the effect: when the target is an actor, makes it a ghost.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (Actor)
class Actor
{
public:
    void FUN_140d74000(bool ghost);   // makes the actor a ghost or not
};

// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    Actor* FUN_140c6cc60();   // the target as an actor, or null
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;   // 058
};

// src: RTTI (EtherealizationEffect)
class EtherealizationEffect : public ActiveEffect
{
public:
    void FUN_140c5d5d0();
};

void EtherealizationEffect::FUN_140c5d5d0()
{
    if (target)
    {
        Actor* actor = target->FUN_140c6cc60();
        if (actor)
            actor->FUN_140d74000(true);
    }
}
}   // namespace f4m_140c5d5d0

// @f4 0x140c5d600
namespace f4m_140c5d600 {
// Finishes the effect: when the target is an actor, makes it no longer a ghost.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (Actor)
class Actor
{
public:
    void FUN_140d74000(bool ghost);   // makes the actor a ghost or not
};

// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    Actor* FUN_140c6cc60();   // the target as an actor, or null
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;   // 058
};

// src: RTTI (EtherealizationEffect)
class EtherealizationEffect : public ActiveEffect
{
public:
    void FUN_140c5d600();
};

void EtherealizationEffect::FUN_140c5d600()
{
    if (target)
    {
        Actor* actor = target->FUN_140c6cc60();
        if (actor)
            actor->FUN_140d74000(false);
    }
}
}   // namespace f4m_140c5d600

// @f4 0x140c5d640
namespace f4m_140c5d640 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5d640(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d640

// @f4 0x140c5d6c0
namespace f4m_140c5d6c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5d6c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d6c0

// @f4 0x140c5d750
namespace f4m_140c5d750 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5d750(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5d750

// @f4 0x140c5d770
namespace f4m_140c5d770 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5d770(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5d770

// @f4 0x140c5d7c0
namespace f4m_140c5d7c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5d7c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5d7c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5d7c0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c5d7c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5d7c0(void* context, Entry140c5d7c0** item)
{
    EntryManager140c5d7c0* manager = DAT_1438ccfd0;
    Entry140c5d7c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5d7c0

// @f4 0x140c5d810
namespace f4m_140c5d810 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5d810(ManagedObject* const& object)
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
}   // namespace f4m_140c5d810

// @f4 0x140c5d880
namespace f4m_140c5d880 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class EtherealizationEffect;

void FUN_140c4e550(EtherealizationEffect* object);  // EtherealizationEffect's destructor

// src: RTTI (slot 0 of EtherealizationEffect's vtable, .?AVEtherealizationEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EtherealizationEffect* object, unsigned int flags)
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
}   // namespace f4m_140c5d880

// @f4 0x140c5d950
namespace f4m_140c5d950 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5d950(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5d950

// @f4 0x140c5d9a0
namespace f4m_140c5d9a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5d9a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c5d9a0

// @f4 0x140c5d9f0
namespace f4m_140c5d9f0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140c5d9f0: notify the optional object, then report success.
int FUN_140c5d9f0(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c5d9f0

// @f4 0x140c5da20
namespace f4m_140c5da20 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140c5da20(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140c5da20

// @f4 0x140c5dc50
namespace f4m_140c5dc50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5dc50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5dc50

// @f4 0x140c5dcd0
namespace f4m_140c5dcd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5dcd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5dcd0

// @f4 0x140c5dd50
namespace f4m_140c5dd50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5dd50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5dd50

// @f4 0x140c5dde0
namespace f4m_140c5dde0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5dde0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5dde0

// @f4 0x140c5de00
namespace f4m_140c5de00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5de00(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5de00

// @f4 0x140c5de50
namespace f4m_140c5de50 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1438ccfd0;
void FUN_1400041b0(AssetRegistry* registry, Asset* asset);

bool FUN_140c5de50(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1438ccfd0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // Apply the registry operation to the first two asset kinds.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        FUN_1400041b0(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140c5de50

// @f4 0x140c5dea0
namespace f4m_140c5dea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5dea0(ManagedObject* const& object)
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
}   // namespace f4m_140c5dea0

// @f4 0x140c5df00
namespace f4m_140c5df00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5df00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5df00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5df00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c5df00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5df00(void* context, Entry140c5df00** item)
{
    EntryManager140c5df00* manager = DAT_1458cd0a0;
    Entry140c5df00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5df00

// @f4 0x140c5df50
namespace f4m_140c5df50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5df50(ManagedObject* const& object)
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
}   // namespace f4m_140c5df50
