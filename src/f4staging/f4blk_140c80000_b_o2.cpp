// src/f4staging/f4blk_140c80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c8b5e0
namespace f4m_140c8b5e0 {
// src: PC_PDB_2019 0x140c8b5e0 (declaration types; members are read and written at byte offsets)

class Actor;
class ActorValueInfo;

struct ActorVtbl140c8b5e0 {
    void* unk000[0x7f0 / 8];
    bool (*CanUseSkill)(Actor* self);  // 7F0
};

class Actor {
public:
    ActorVtbl140c8b5e0* vtbl;  // 00
    uint8_t unk008[0x2d0 - 0x8];
    uint32_t boolFlags;        // 2D0

    bool GetSkillFlag() const { return (boolFlags >> 18) & 1; }
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class ActorValue {
public:
    uint8_t unk000[0xa8];
    ActorValueInfo* avA8;   // A8
    uint8_t unk0b0[0x270 - 0xb0];
    ActorValueInfo* av270;  // 270
    uint8_t unk278[0x8];
    ActorValueInfo* av280;  // 280
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ValueModifierEffect {
public:
    virtual ~ValueModifierEffect();

protected:
    virtual bool CheckCustomSkillUseConditions() const;

public:
    uint8_t unk008[0x58 - 0x8];
    MagicTarget* target;          // 58
    uint8_t unk060[0x98 - 0x60];
    ActorValueInfo* actorValue;   // 98
};

bool ValueModifierEffect::CheckCustomSkillUseConditions() const
{
    bool result = true;
    Actor* targetActor = target->GetTargetAsActor();
    if (actorValue == BSTSingletonImplicit<ActorValue>::QInstance().av270
        || actorValue == BSTSingletonImplicit<ActorValue>::QInstance().avA8) {
        result = targetActor->vtbl->CanUseSkill(targetActor);
    } else if (actorValue == BSTSingletonImplicit<ActorValue>::QInstance().av280) {
        result = targetActor->GetSkillFlag();
    }
    return result;
}
}   // namespace f4m_140c8b5e0

// @f4 0x140c8b800
namespace f4m_140c8b800 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c8b800(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140c8b800

// @f4 0x140c8b830
namespace f4m_140c8b830 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c8b830(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140c8b830

// @f4 0x140c8b860
namespace f4m_140c8b860 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c8b860(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8b860

// @f4 0x140c8b8e0
namespace f4m_140c8b8e0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c8b8e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8b8e0

// @f4 0x140c8b960
namespace f4m_140c8b960 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c8b960(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8b960

// @f4 0x140c8b9f0
namespace f4m_140c8b9f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c8b9f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c8b9f0

// @f4 0x140c8ba10
namespace f4m_140c8ba10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c8ba10(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c8ba10

// @f4 0x140c8ba60
namespace f4m_140c8ba60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c8ba60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c8ba60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c8ba60* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c8ba60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c8ba60(void* context, Entry140c8ba60** item)
{
    EntryManager140c8ba60* manager = DAT_1438ccfd0;
    Entry140c8ba60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c8ba60

// @f4 0x140c8bab0
namespace f4m_140c8bab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c8bab0(ManagedObject* const& object)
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
}   // namespace f4m_140c8bab0

// @f4 0x140c8bb30
namespace f4m_140c8bb30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c8bb30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c8bb30

// @f4 0x140c8bb80
namespace f4m_140c8bb80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c8bb80(ManagedObject* const& object)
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
}   // namespace f4m_140c8bb80

// @f4 0x140c8bc00
namespace f4m_140c8bc00 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140c8bc00(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c8bc00

// @f4 0x140c8bc40
namespace f4m_140c8bc40 {
void FUN_1400115b0(void* apArg1);

int FUN_140c8bc40(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140c8bc40

// @f4 0x140c8bc80
namespace f4m_140c8bc80 {
struct SourceByte {
    uint8_t value;              // +0x00
};

struct CompareByte {
    uint64_t unk00;             // +0x00
    uint64_t unk08;             // +0x08
    uint64_t unk10;             // +0x10
    uint16_t unk18;             // +0x18
    uint8_t  code;              // +0x1a
};

struct CallArg;
struct Holder { CallArg* target; };
struct Wrapper { Holder* holder; };
struct Arg1 { SourceByte* byteSource; Wrapper* chain; };
struct Arg2 { CompareByte* cmp; };
void FUN_1400115b0(CallArg*, Arg2*);

int FUN_140c8bc80(Arg1* a, Arg2* b) {
    if (b->cmp->code == a->byteSource->value)
        FUN_1400115b0(a->chain->holder->target, b);
    return 1;
}
}   // namespace f4m_140c8bc80

// @f4 0x140c8bcb0
namespace f4m_140c8bcb0 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* FUN_140c8bcb0(RefObject* rhs);
};

PtrHolder* PtrHolder::FUN_140c8bcb0(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140c8bcb0

// @f4 0x140c8bd00
namespace f4m_140c8bd00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ValueModifierEffect;

void FUN_140c4e550(ValueModifierEffect* object);  // ValueModifierEffect's destructor

// src: RTTI (slot 0 of ValueModifierEffect's vtable, .?AVValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ValueModifierEffect* object, unsigned int flags)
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
}   // namespace f4m_140c8bd00

// @f4 0x140c8bd60
namespace f4m_140c8bd60 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot280() {
    return FUN_14006b1f0()[80];
}
}   // namespace f4m_140c8bd60

// @f4 0x140c8bdf0
namespace f4m_140c8bdf0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c8bdf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8bdf0

// @f4 0x140c8be40
namespace f4m_140c8be40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c8be40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c8be40
