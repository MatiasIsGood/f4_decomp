// src/f4staging/f4blk_140c80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x140c84010
namespace f4m_140c84010 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SoulTrapEffect;

void FUN_140c4e550(SoulTrapEffect* object);  // SoulTrapEffect's destructor

// src: RTTI (slot 0 of SoulTrapEffect's vtable, .?AVSoulTrapEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SoulTrapEffect* object, unsigned int flags)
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
}   // namespace f4m_140c84010

// @f4 0x140c840e0
namespace f4m_140c840e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c840e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c840e0

// @f4 0x140c84130
namespace f4m_140c84130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c84130(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c84130

// @f4 0x140c84180
namespace f4m_140c84180 {
struct DispatchObject140c84180 { const void* dispatch; };
extern const char DAT_142d326a8[];
void FUN_140c4e360(DispatchObject140c84180* self);

DispatchObject140c84180* FUN_140c84180(DispatchObject140c84180* self)
{
    FUN_140c4e360(self);
    self->dispatch = DAT_142d326a8;
    return self;
}
}   // namespace f4m_140c84180

// @f4 0x140c841b0
namespace f4m_140c841b0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d326a8[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c4e360(void* mem, void* a, void* b, void* c);
}

struct _140c841b0_Tls {
    uint32_t prev;
    _140c841b0_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c841b0_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c841b0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c841b0(void* a, void* b, void* c) {
    _140c841b0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c841b0_Obj* obj = (_140c841b0_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->vtbl = DAT_142d326a8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c841b0

// @f4 0x140c84270
namespace f4m_140c84270 {
// FUN_140c84270: tests a holder's object for a blocking state.

struct Vtbl_140c84270
{
    uint8_t pad[0x600];
    bool (__fastcall *fn)(void *self, int arg);
};

struct Inner_140c84270
{
    Vtbl_140c84270 *table;
    uint8_t pad[0x130 - 8];
    uint32_t flags;
};

struct Holder_140c84270
{
    Inner_140c84270 *first;
};

extern Inner_140c84270 *FUN_140c6cc60(Inner_140c84270 *a);

bool FUN_140c84270(Holder_140c84270 *h)
{
    Inner_140c84270 *a = h->first;
    Inner_140c84270 *b = a ? FUN_140c6cc60(a) : nullptr;
    return b && !b->table->fn(b, 0) && (b->flags & 0x1e0000) != 0x20000;
}
}   // namespace f4m_140c84270

// @f4 0x140c843c0
namespace f4m_140c843c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c843c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c843c0

// @f4 0x140c84440
namespace f4m_140c84440 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c84440(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c84440

// @f4 0x140c844d0
namespace f4m_140c844d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c844d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c844d0

// @f4 0x140c84520
namespace f4m_140c84520 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c84520(ManagedObject* const& object)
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
}   // namespace f4m_140c84520

// @f4 0x140c845a0
namespace f4m_140c845a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c845a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c845a0

// @f4 0x140c845c0
namespace f4m_140c845c0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c845c0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c845c0

// @f4 0x140c845f0
namespace f4m_140c845f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class StaggerEffect;

void FUN_140c4e550(StaggerEffect* object);  // StaggerEffect's destructor

// src: RTTI (slot 0 of StaggerEffect's vtable, .?AVStaggerEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StaggerEffect* object, unsigned int flags)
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
}   // namespace f4m_140c845f0

// @f4 0x140c846c0
namespace f4m_140c846c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c846c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c846c0

// @f4 0x140c84710
namespace f4m_140c84710 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c84710 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c84710 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c84710* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c84710* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c84710(void* context, Entry140c84710** item)
{
    EntryManager140c84710* manager = DAT_1458cd0a0;
    Entry140c84710* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c84710

// @f4 0x140c84780
namespace f4m_140c84780 {
void FUN_140c8b180(void* a, void* b, float value, void* extra);

struct Capture_140c84780
{
    void* first;       // 0x00
    void** second;     // 0x08
    float* value;       // 0x10
};

int FUN_140c84780(Capture_140c84780* self, void* extra)
{
    FUN_140c8b180(self->first, *self->second, *self->value, extra);
    return 1;
}
}   // namespace f4m_140c84780

// @f4 0x140c847c0
namespace f4m_140c847c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c847c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c847c0

// @f4 0x140c84840
namespace f4m_140c84840 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c84840(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c84840

// @f4 0x140c848d0
namespace f4m_140c848d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c848d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c848d0

// @f4 0x140c848f0
namespace f4m_140c848f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c848f0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c848f0

// @f4 0x140c84940
namespace f4m_140c84940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c84940(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c84940

// @f4 0x140c84990
namespace f4m_140c84990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c84990(ManagedObject* const& object)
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
}   // namespace f4m_140c84990

// @f4 0x140c84a10
namespace f4m_140c84a10 {
uint64_t FUN_140c8b180(uint64_t, uint64_t, float, uint64_t);

uint32_t FUN_140c84a10(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
        if (!(value2 == 10)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x170);
            if (!(value3 != value2)) {
                const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
                if (!((static_cast<uint8_t>((value4 >> 1)) & 1) != 0)) {
                    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x8);
                    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
                    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
                    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value6);
                    const float value10 = *reinterpret_cast<const float*>(value7);
                    const uint64_t callResult1 = FUN_140c8b180(value8, value9, value10, arg2);
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
        if (!((static_cast<uint8_t>((value3 >> 1)) & 1) != 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
            const float value9 = *reinterpret_cast<const float*>(value6);
            const uint64_t callResult1 = FUN_140c8b180(value7, value8, value9, arg2);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c84a10

// @f4 0x140c84a70
namespace f4m_140c84a70 {
// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

template <class T>
struct PointerArray {
    T** data;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<T*> begin() { return ArrayIterator<T*>(!size ? 0 : data); }
    ArrayIterator<T*> end() { return ArrayIterator<T*>(!size ? 0 : data + size); }
};

struct CombatGroup {
    uint8_t unk00[0x16c];
    uint32_t groupFlags;
    int32_t type;

    bool IsInactive() const { return ((groupFlags >> 1) & 1) != 0; }
};

struct GroupSource {
    uint8_t unk00[0x438];
    PointerArray<CombatGroup> groups;
};

struct GroupManager {
    uint8_t unk00[0x998];
    PointerArray<CombatGroup> groups;
};

extern GroupManager* DAT_1458cf080;
GroupSource* FUN_14006b1f0();
void FUN_140c8b180(void* target, void* source, float strength, CombatGroup* group);

// The arguments every visited group is updated with.
struct GroupUpdate {
    void* target;
    void** source;
    float* strength;
};

// Updates the groups of the given type (5: the source's own groups; 10: all active groups).
void FUN_140c84a70(GroupUpdate* update, int32_t type) {
    if (type == 5) {
        PointerArray<CombatGroup>& groups = FUN_14006b1f0()->groups;
        for (ArrayIterator<CombatGroup*> it = groups.begin(), end = groups.end(); it != end; ++it) {
            if (*it) {
                FUN_140c8b180(update->target, *update->source, *update->strength, *it);
            }
        }
    } else {
        PointerArray<CombatGroup>& groups = DAT_1458cf080->groups;
        for (ArrayIterator<CombatGroup*> it = groups.begin(), end = groups.end(); it != end; ++it) {
            CombatGroup* group = *it;
            if (group && (type == 10 || group->type == type) && !group->IsInactive()) {
                FUN_140c8b180(update->target, *update->source, *update->strength, group);
            }
        }
    }
}
}   // namespace f4m_140c84a70

// @f4 0x140c84b70
namespace f4m_140c84b70 {
// TESDataHandler::ForEachFormOfType<<lambda_f958ac1b9a50e8ca60b992ac0668e1d6> >
// src: PC_PDB_2019 0x140c84b70
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
enum ENUM_FORM_ID { kNONE = 0 };

class Actor;
class ActorValueInfo
{
public:
    char pad[0x16c];
    unsigned int uiFlags;   // +0x16c
    int iType;              // +0x170
    bool IsFlag1() const { return (uiFlags >> 1) & 1; }
};
class TESForm;

class ValueModifierEffect
{
public:
    virtual ~ValueModifierEffect();
protected:
    virtual void ModifyActorValue(Actor* apTarget, float afValue, const ActorValueInfo* apInfo);
    friend struct Lambda_140c84b70;
};

// outer lambda captures [this, &pTarget, &fValue]
struct OuterLambda_140c84b70
{
    ValueModifierEffect* pThis;
    Actor*& rpTarget;
    float& rfValue;
};

// inner lambda captures [&iType, &outer]
struct Lambda_140c84b70
{
    const int& riType;
    const OuterLambda_140c84b70& rOuter;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        ActorValueInfo* pInfo = (ActorValueInfo*)apForm;
        if (pInfo)
        {
            int iType = riType;
            if ((iType == 10 || pInfo->iType == iType) && !pInfo->IsFlag1())
                rOuter.pThis->ValueModifierEffect::ModifyActorValue(rOuter.rpTarget, rOuter.rfValue, pInfo);
        }
        return BSContainer::kContinue;
    }
};

struct FormArray_140c84b70
{
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    TESForm** begin() { return uiSize == 0 ? NULL : pData; }
    TESForm** end() { return uiSize == 0 ? NULL : pData + uiSize; }
};

class TESDataHandler
{
public:
    char pad[0x68];
    FormArray_140c84b70 formArrays[200]; // +0x68

    void FUN_140c84b70(ENUM_FORM_ID aeType, const Lambda_140c84b70& arFunc);
};

void TESDataHandler::FUN_140c84b70(ENUM_FORM_ID aeType, const Lambda_140c84b70& arFunc)
{
    FormArray_140c84b70& kArray = formArrays[aeType];
    for (TESForm** it = kArray.begin(), **last = kArray.end(); it != last; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}
}   // namespace f4m_140c84b70

// @f4 0x140c84c10
namespace f4m_140c84c10 {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 u98;
	char pada0[0x18];
	unsigned char ub8;
};

struct Result1
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

extern void* DAT_142d328a8[];
void FUN_140c5ca40();
Result1* FUN_14006b1f0();

Object* FUN_140c84c10(Object* apThis)
{
	FUN_140c5ca40();
	apThis->pVtable = DAT_142d328a8;
	apThis->ub8 = 0;
	Result1* r1 = FUN_14006b1f0();
	apThis->u98 = r1->ud8;
	return apThis;
}
}   // namespace f4m_140c84c10

// @f4 0x140c84c60
namespace f4m_140c84c60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class StimpakEffect;

void FUN_140c4e550(StimpakEffect* object);  // StimpakEffect's destructor

// src: RTTI (slot 0 of StimpakEffect's vtable, .?AVStimpakEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StimpakEffect* object, unsigned int flags)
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
}   // namespace f4m_140c84c60

// @f4 0x140c84cc0
namespace f4m_140c84cc0 {
// Reasoned: runs the update only while the flag at 0xb8 is clear.
struct FUN_140c84cc0_Object
{
    void FUN_140c8b0d0();
    void FUN_140c84cc0();

    uint8_t unk00[0xb8];
    bool    disabled; // 0xb8
};

void FUN_140c84cc0_Object::FUN_140c84cc0()
{
    if (!disabled)
        FUN_140c8b0d0();
}
}   // namespace f4m_140c84cc0

// @f4 0x140c84cd0
namespace f4m_140c84cd0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotD8() {
    return FUN_14006b1f0()[27];
}
}   // namespace f4m_140c84cd0

// @f4 0x140c84cf0
namespace f4m_140c84cf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_140c84cf0
{
    explicit ScopedMemoryContext_140c84cf0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140c84cf0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Globals_140c84cf0
{
    char pad[0xd8];
    void* value;        // 0xd8
};

Globals_140c84cf0* FUN_14006b1f0() throw();

class ActiveEffect_FUN_140c5ca40
{
public:
    ActiveEffect_FUN_140c5ca40(void* a, void* b, void* c) throw();
    virtual ~ActiveEffect_FUN_140c5ca40();
    char pad[0x98 - 8];
    void* value;        // 0x98
    char pad2[0x18];
    bool flag;          // 0xb8
    char pad3[7];
};

class StimpakEffect : public ActiveEffect_FUN_140c5ca40
{
public:
    StimpakEffect(void* a, void* b, void* c) throw() : ActiveEffect_FUN_140c5ca40(a, b, c)
    {
        flag = false;
        value = FUN_14006b1f0()->value;
    }
    virtual ~StimpakEffect();
};

StimpakEffect* FUN_140c84cf0(void* a, void* b, void* c)
{
    ScopedMemoryContext_140c84cf0 memoryContext(0x5c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0xc0, 0, false);
    StimpakEffect* effect = memory ? new (memory) StimpakEffect(a, b, c) : 0;
    return effect;
}
}   // namespace f4m_140c84cf0

// @f4 0x140c84dd0
namespace f4m_140c84dd0 {
void FUN_140c5cc00();
void FUN_140d06e20(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c84dd0(char* arg0, char* arg1)
{
    FUN_140c5cc00();
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(arg1))[1](arg1);
    if (result3 >= 0x1D) {
        FUN_140d06e20(arg1, (arg0 + 0xB8), 1, 1);
    }
}
}   // namespace f4m_140c84dd0

// @f4 0x140c84e20
namespace f4m_140c84e20 {
// addr: 0x140c84e20
// src: PC_PDB_2019 0x140c84e20
// src: public symbol name, PC_PDB_2019 0x140c84e20

class Actor;
class ActorValueInfo;

struct ActorValueInfoArray_140c84e20
{
    const ActorValueInfo** data;     // 0x00
    uint32_t capacity;                         // 0x08
    uint32_t pad0c;
    uint32_t size;                             // 0x10

    const ActorValueInfo** begin() { return size == 0 ? 0 : data; }
    const ActorValueInfo** end() { return size == 0 ? 0 : data + size; }
};

struct SingletonTag_140c84e20
{
};

template <class T>
class BSTSingletonImplicit : public SingletonTag_140c84e20
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char pad000[0xd8];
    const ActorValueInfo* pHealth;            // 0xd8
    char pad0e0[0x438 - 0xe0];
    ActorValueInfoArray_140c84e20 SecondaryValues;      // 0x438
};

class ActiveEffect_140c84e20
{
public:
    virtual ~ActiveEffect_140c84e20();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual float GetSecondaryMagnitude();      // slot 35

    char pad08[0x90];
    const ActorValueInfo* pWhichActorValue;   // 0x98
    char pad0a0[0xb8 - 0xa0];
};

class ValueModifierEffect : public ActiveEffect_140c84e20
{
protected:
    virtual void ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);   // slot 33
};

class DualValueModifierEffect : public ValueModifierEffect
{
protected:
    virtual void ModifyActorValue(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);
};

class StimpakEffect_140c84e20 : public DualValueModifierEffect
{
public:
    bool EssentialTeammate;                     // 0xb8
    friend struct ApplySecondary_140c84e20;
    void FUN_140c84e20(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue);
};

// Applies the secondary magnitude to one value through the base effect.
struct ApplySecondary_140c84e20
{
    StimpakEffect_140c84e20* pEffect;
    Actor*& rActor;
    float& rMagnitude;
    ApplySecondary_140c84e20(StimpakEffect_140c84e20* e, Actor*& a, float& m) : pEffect(e), rActor(a), rMagnitude(m) {}
    void operator()(const ActorValueInfo* av) const { pEffect->ValueModifierEffect::ModifyActorValue(rActor, rMagnitude, av); }
};

template <class F>
inline void ForEachValue_140c84e20(ActorValueInfoArray_140c84e20& values, F f)
{
    const ActorValueInfo** it = values.begin();
    const ActorValueInfo** last = values.end();
    for (; it != last; ++it)
    {
        if (*it)
            f(*it);
    }
}

// StimpakEffect::ModifyActorValue
void StimpakEffect_140c84e20::FUN_140c84e20(Actor* apActor, float afModifier, const ActorValueInfo* apOverrideActorValue)
{
    if (!apActor)
        return;
    if (EssentialTeammate)
        return;
    if (pWhichActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pHealth)
    {
        ValueModifierEffect::ModifyActorValue(apActor, afModifier, 0);
        float fsecondaryMagnitude = GetSecondaryMagnitude() * afModifier;
        ForEachValue_140c84e20(BSTSingletonImplicit<ActorValue>::QInstance().SecondaryValues, ApplySecondary_140c84e20(this, apActor, fsecondaryMagnitude));
    }
    else
    {
        DualValueModifierEffect::ModifyActorValue(apActor, afModifier, 0);
    }
}
}   // namespace f4m_140c84e20

// @f4 0x140c84f10
namespace f4m_140c84f10 {
extern "C" void FUN_140c5cba0(void* self);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_140c84f10 {
    uint8_t unk00[0xb8];
    uint8_t b0b8;
};

struct Vec_140c84f10 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_140c84f10(Cls_140c84f10* self, Vec_140c84f10* vec)
{
    FUN_140c5cba0(self);
    uint8_t value = self->b0b8;
    uint32_t newSize = vec->size + 1;
    if (newSize > vec->capacity) {
        FUN_140d0a110(vec, newSize);
    }
    vec->data[vec->size] = value;
    vec->size = newSize;
}
}   // namespace f4m_140c84f10
