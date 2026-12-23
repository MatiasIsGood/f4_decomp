// src/f4staging/f4blk_141050000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14105a0a0
namespace f4m_14105a0a0 {
extern uint32_t DAT_1436e000c;
extern float DAT_143722070;

extern "C" uint8_t FUN_140e00a20(void* actor, uint32_t index);
extern "C" uint8_t FUN_140db86a0(void* actor);
extern "C" uint8_t FUN_140e13750(void* actor, void* magic);
extern "C" float FUN_1410ae940(void* a, void* b);
extern "C" float FUN_1410b6a90(void* a, void* b);

bool FUN_14105a0a0(void* a1, void* a2, void* a3)
{
    void* attacker = a3;
    void* target = a2;
    float radius;
    float measured;
    float distance;

    if (FUN_140e00a20(attacker, DAT_1436e000c) == 0)
    {
        if (FUN_140db86a0(attacker) == 0)
        {
            if (FUN_140e13750(attacker, 0) == 0)
            {
                radius = DAT_143722070;
                measured = FUN_1410ae940(target, attacker);
                (&distance)[0] = FUN_1410b6a90(target, attacker);
                float sum = measured + radius;
                if (distance >= sum * sum)
                    return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_14105a0a0

// @f4 0x14105a180
namespace f4m_14105a180 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14105a180(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14105a180

// @f4 0x14105a200
namespace f4m_14105a200 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14105a200(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14105a200

// @f4 0x14105a280
namespace f4m_14105a280 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14105a280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14105a280

// @f4 0x14105a310
namespace f4m_14105a310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14105a310(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14105a310

// @f4 0x14105a360
namespace f4m_14105a360 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14105a360(ManagedObject* const& object)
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
}   // namespace f4m_14105a360

// @f4 0x14105a3e0
namespace f4m_14105a3e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14105a3e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14105a3e0

// @f4 0x14105a400
namespace f4m_14105a400 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_14105a400(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_14105a400

// @f4 0x14105a450
namespace f4m_14105a450 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14105a450 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14105a450 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14105a450* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14105a450* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14105a450(void* context, Entry14105a450** item)
{
    EntryManager14105a450* manager = DAT_1458cd0a0;
    Entry14105a450* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14105a450

// @f4 0x14105a4a0
namespace f4m_14105a4a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14105a4a0(ManagedObject* const& object)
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
}   // namespace f4m_14105a4a0

// @f4 0x14105a520
namespace f4m_14105a520 {
// src: modding community (TESForm_14105a520, formType at 0x1A)
struct TESForm_14105a520
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_14105a520* const& form);

struct FormTypeFilter_14105a520
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_14105a520(const FormTypeFilter_14105a520* filter, TESForm_14105a520* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_14105a520

// @f4 0x14105a560
namespace f4m_14105a560 {
void FUN_1400115b0(void* apArg1);

int FUN_14105a560(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14105a560

// @f4 0x14105a6a0
namespace f4m_14105a6a0 {
struct Form_14105a6a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14105a6a0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_14105a6a0** form);

struct Functor_14105a6a0
{
    const uint8_t* formType;
    Collector_14105a6a0** collector;

    uint32_t operator()(Form_14105a6a0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_14105a6a0(Functor_14105a6a0* self, Form_14105a6a0** form)
{
    return (*self)(form);
}
}   // namespace f4m_14105a6a0

// @f4 0x14105a800
namespace f4m_14105a800 {
struct Actor;
struct Position;
struct CombatGroup;
struct CombatController;
struct CandidateFilter;

struct SearchOrigin
{
    const Position* position;
    Actor* actor;
};

struct ActorHandle
{
    uint32_t value;
};

float FUN_1410b6b10(Actor*, const Position*);
bool FUN_141054800(CombatGroup*, Actor*, CombatController*);
bool FUN_14105a0a0(CandidateFilter*, Actor*, Actor*);
ActorHandle* FUN_140d89690(Actor*, ActorHandle*);

struct NearbyActorVisitor
{
    SearchOrigin* origin;
    const Position* center;
    const float* radius;
    CombatGroup** group;
    CombatController** controller;
    CandidateFilter* filter;
    ActorHandle* result;

    bool FUN_14105a800(Actor* candidate);
};

bool NearbyActorVisitor::FUN_14105a800(Actor* candidate)
{
    if (candidate != origin->actor)
    {
        const float distanceSquared = FUN_1410b6b10(candidate, center);
        const float searchRadius = *radius;
        if (!(distanceSquared >= searchRadius * searchRadius) &&
            FUN_141054800(*group, candidate, *controller))
        {
            Actor* source = origin->actor;
            if (FUN_14105a0a0(filter, source, candidate))
            {
                ActorHandle handle;
                *result = *FUN_140d89690(candidate, &handle);
            }
        }
    }
    return result->value == 0;
}
}   // namespace f4m_14105a800

// @f4 0x14105ab70
namespace f4m_14105ab70 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d62da8;
extern char DAT_142d62e68;
extern char DAT_142d62f28;
extern char DAT_142d62fe8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105ab70(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62da8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62e68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62f28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62fe8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105ab70

// @f4 0x14105ad20
namespace f4m_14105ad20 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d62aa8;
extern char DAT_142d62b68;
extern char DAT_142d62c28;
extern char DAT_142d62ce8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105ad20(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62aa8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62b68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62c28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62ce8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105ad20

// @f4 0x14105aed0
namespace f4m_14105aed0 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d627a8;
extern char DAT_142d62868;
extern char DAT_142d62928;
extern char DAT_142d629e8;

void* FUN_141b0efd0(void* heap, size_t size, size_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_14104ffe0(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* FUN_14105aed0(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d627a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62868;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d62928;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            FUN_14104ffe0(object, argument, value);
            object->vtable = &DAT_142d629e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105aed0
