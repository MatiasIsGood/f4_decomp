// src/f4staging/f4blk_140c50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x140c59000
namespace f4m_140c59000 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned int u98;
	unsigned int u9c;
};

extern void* DAT_142d2e158[];
void FUN_140c4e360();

Object* FUN_140c59000(Object* apThis, void*, void*, void*, unsigned int auiArg4)
{
	FUN_140c4e360();
	apThis->pVtable = DAT_142d2e158;
	apThis->u9c = 0xffffffff;
	apThis->u98 = (unsigned int)auiArg4;
	return apThis;
}
}   // namespace f4m_140c59000

// @f4 0x140c59040
namespace f4m_140c59040 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned int u98;
	unsigned int u9c;
};

extern void* DAT_142d2e158[];
void FUN_140c4e360();

Object* FUN_140c59040(Object* apThis, void*, void*, void*, unsigned int auiArg4)
{
	FUN_140c4e360();
	apThis->pVtable = DAT_142d2e158;
	apThis->u98 = 0;
	apThis->u9c = (unsigned int)auiArg4;
	return apThis;
}
}   // namespace f4m_140c59040

// @f4 0x140c59240
namespace f4m_140c59240 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class MagicItem;
class ActiveEffectBase_FUN_140c4e360 {
public:
    ActiveEffectBase_FUN_140c4e360(void* caster, void* target, void* effect) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
};

class CureEffect : public ActiveEffectBase_FUN_140c4e360 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    CureEffect(void* caster, void* target, void* effect)
        : ActiveEffectBase_FUN_140c4e360(caster, target, effect), flags98(10), flags9c(0xffffffff) {}
    virtual ~CureEffect() {}
    uint32_t flags98;
    uint32_t flags9c;
};

CureEffect* FUN_140c59240(void* caster, void* target, void* effect)
{
    ContextSave context(0x5c);
    CureEffect* result = new CureEffect(caster, target, effect);
    context.Restore();
    return result;
}
}   // namespace f4m_140c59240

// @f4 0x140c59400
namespace f4m_140c59400 {
// Starts a cure: dispels from the target by the value at +0x98 when the value at +0x9C is -1, otherwise by the value at +0x9C.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (MagicTarget; a base of Actor at +0x110)
class MagicTarget
{
public:
    void FUN_140c6b5f0(int32_t value);              // dispels by one kind of value
    void FUN_140c6b820(int32_t value, bool option);   // dispels by another
};

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x50];
    MagicTarget* target;   // 058
};

// src: RTTI (CureEffect)
class CureEffect : public ActiveEffect
{
public:
    void FUN_140c59400();

    unsigned char unknown060[0x38];
    int32_t unknown098;   // 098
    int32_t unknown09C;   // 09C
};

void CureEffect::FUN_140c59400()
{
    if (unknown09C == -1)
        target->FUN_140c6b5f0(unknown098);
    else
        target->FUN_140c6b820(unknown09C, false);
}
}   // namespace f4m_140c59400

// @f4 0x140c59430
namespace f4m_140c59430 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c59430(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c59430

// @f4 0x140c59440
namespace f4m_140c59440 {
struct Manager;
struct Object;
struct ObjectQueue;

extern Manager* DAT_1438ccfd8;

void FUN_140006840(ObjectQueue* queue, Object* object, uint32_t flags);

// Hands a non-null object to the manager's queue at +0x200 together with
// the entry's flags; always returns false.
bool FUN_140c59440(const uint32_t* flags, Object* const* object)
{
    Object* current = *object;
    if (current)
        FUN_140006840(reinterpret_cast<ObjectQueue*>(reinterpret_cast<uint8_t*>(DAT_1438ccfd8) + 0x200), current, *flags);
    return false;
}
}   // namespace f4m_140c59440

// @f4 0x140c594c0
namespace f4m_140c594c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c594c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c594c0

// @f4 0x140c59550
namespace f4m_140c59550 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c59550(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c59550

// @f4 0x140c59570
namespace f4m_140c59570 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c59570(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c59570

// @f4 0x140c595c0
namespace f4m_140c595c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c595c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c595c0

// @f4 0x140c59610
namespace f4m_140c59610 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c59610(ManagedObject* const& object)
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
}   // namespace f4m_140c59610

// @f4 0x140c59680
namespace f4m_140c59680 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CureEffect;

void FUN_140c4e550(CureEffect* object);  // CureEffect's destructor

// src: RTTI (slot 0 of CureEffect's vtable, .?AVCureEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CureEffect* object, unsigned int flags)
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
}   // namespace f4m_140c59680

// @f4 0x140c59750
namespace f4m_140c59750 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c59750(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c59750

// @f4 0x140c597a0
namespace f4m_140c597a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c597a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c597a0

// @f4 0x140c59800
namespace f4m_140c59800 {
struct WorldReference;

struct ReferencePointer
{
    WorldReference* reference;
};

struct ReferenceTable
{
    unsigned char tableState[0x22400];
    uint32_t lock;
};

struct ReferenceManager
{
    unsigned char managerState[0x200];
    ReferenceTable references;
};

struct ReferenceVisitor
{
    uint32_t changeFlags;
};

extern ReferenceManager* DAT_1438ccfd0;
void FUN_140006a20(ReferenceTable* table, WorldReference* reference, uint32_t changeFlags);

bool FUN_140c59800(const ReferenceVisitor* visitor, const ReferencePointer& entry)
{
    WorldReference* reference = entry.reference;
    if (reference)
    {
        FUN_140006a20(&DAT_1438ccfd0->references, reference, visitor->changeFlags);
    }
    return false;
}
}   // namespace f4m_140c59800

// @f4 0x140c59880
namespace f4m_140c59880 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c59880(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c59880

// @f4 0x140c59900
namespace f4m_140c59900 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c59900(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c59900

// @f4 0x140c59990
namespace f4m_140c59990 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c59990 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c59990 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c59990* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c59990* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c59990(void* context, Entry140c59990** item)
{
    EntryManager140c59990* manager = DAT_1438ccfd0;
    Entry140c59990* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c59990

// @f4 0x140c599e0
namespace f4m_140c599e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c599e0(ManagedObject* const& object)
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
}   // namespace f4m_140c599e0

// @f4 0x140c59a60
namespace f4m_140c59a60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c59a60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c59a60

// @f4 0x140c59a80
namespace f4m_140c59a80 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c59a80(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c59a80

// @f4 0x140c59ab0
namespace f4m_140c59ab0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c59ab0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c59ab0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c59ab0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c59ab0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c59ab0(void* context, Entry140c59ab0** item)
{
    EntryManager140c59ab0* manager = DAT_1458cd0a0;
    Entry140c59ab0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c59ab0

// @f4 0x140c59b00
namespace f4m_140c59b00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c59b00(ManagedObject* const& object)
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
}   // namespace f4m_140c59b00

// @f4 0x140c59b60
namespace f4m_140c59b60 {
char* FUN_14006b1f0();
void FUN_140c8a890(char*, char*, char*, char*, char*);
extern char DAT_142d2e358[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c59b60(char* arg0, char* arg1, char* arg2, char* arg3)
{
    char* result1 = FUN_14006b1f0();
    char* value2 = *reinterpret_cast<char**>((result1 + 0xD8));
    FUN_140c8a890(arg0, arg1, arg2, arg3, value2);
    *reinterpret_cast<char**>(arg0) = DAT_142d2e358;
    return arg0;
}
}   // namespace f4m_140c59b60

// @f4 0x140c59be0
namespace f4m_140c59be0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DamageEffect;

void FUN_140c4e550(DamageEffect* object);  // DamageEffect's destructor

// src: RTTI (slot 0 of DamageEffect's vtable, .?AVDamageEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DamageEffect* object, unsigned int flags)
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
}   // namespace f4m_140c59be0

// @f4 0x140c59fc0
namespace f4m_140c59fc0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c59fc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c59fc0
