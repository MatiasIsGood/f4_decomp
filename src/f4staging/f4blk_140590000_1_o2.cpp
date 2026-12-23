// src/f4staging/f4blk_140590000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1405910c0
namespace f4m_1405910c0 {
class DispatchInterface1405910c0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1405910c0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t FUN_1405910c0(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1405910c0_1b*>(arg2)->Invoke();
    if (static_cast<uint32_t>(callResult1) != 4) {
        return 1;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x14);
    if ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) & 1) != 0) {
        return 1;
    }
    if ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) & 2) != 0) {
        return 1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value4 >> 12)) & 1) == 0) {
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface1405910c0_42*>(arg2)->Invoke(value6);
    return 1;
}
}   // namespace f4m_1405910c0

// @f4 0x140591120
namespace f4m_140591120 {
struct Result_140591120
{
    uint32_t value;
};

struct Source_140591120
{
    char pad00[0xa8];
    void* source;           // 0xa8
};

class Item_140591120
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int GetKind();      // 0x40

    uint32_t id;                // 0x08
    char pad0c[8];
    uint8_t flags;              // 0x14
    char pad15[0x40 - 0x15];
    uint64_t position;          // 0x40
    char pad48[4];
    uint32_t extra;             // 0x4c
};

struct Closure_140591120
{
    void* key;                  // 0x00
    Source_140591120* owner;    // 0x08
    uint64_t position;          // 0x10
    uint32_t extra;             // 0x18

    int FUN_140591120(Item_140591120* item);
};

Result_140591120* FUN_140411410(void* key, Result_140591120* tmp);
Result_140591120* FUN_1405dcf60(void* source, Result_140591120* out, int index);

int Closure_140591120::FUN_140591120(Item_140591120* item)
{
    if (item && item->GetKind() == 6 && (item->flags & 1) && !(item->flags & 2))
    {
        Result_140591120 tmp1;
        Result_140591120 tmp2;
        int id = item->id;
        void* source = owner->source;
        Result_140591120* a = FUN_140411410(key, &tmp1);
        Result_140591120* b = FUN_1405dcf60(source, &tmp2, id);
        if (b->value == a->value)
        {
            item->position = position;
            item->extra = extra;
        }
    }
    return 1;
}
}   // namespace f4m_140591120

// @f4 0x1405913e0
namespace f4m_1405913e0 {
class DispatchInterface1405913e0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_1405913e0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(arg2 == value1)) {
            const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface1405913e0_21*>(arg2)->Invoke();
            if (!(static_cast<uint8_t>(callResult1) != 0)) {
                const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x14);
                if (!((value4 & 2) != 0)) {
                    const uint16_t value5 = *reinterpret_cast<const uint16_t*>(arg2 + 0xe);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(value6 + 0xe);
                    if (!(value7 != static_cast<uint16_t>(static_cast<uint32_t>(value5)))) {
                        *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 0;
                        return 1;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1405913e0

// @f4 0x1405914a0
namespace f4m_1405914a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1405914a0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405914a0

// @f4 0x1405914d0
namespace f4m_1405914d0 {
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
int FUN_1405914d0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405914d0

// @f4 0x140591510
namespace f4m_140591510 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140591510(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140591510

// @f4 0x140591540
namespace f4m_140591540 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140591540(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140591540

// @f4 0x140591560
namespace f4m_140591560 {
struct ObjectReference;
struct ReferenceRegistry;
struct ReferenceEntry;

struct ReferenceEntryDispatch
{
    void* baseMethods[8];
    uint32_t (*GetKind)(ReferenceEntry* entry);
};

struct ReferenceEntry
{
    const ReferenceEntryDispatch* dispatch;
    uint32_t formId;
    uint32_t state;
    uint32_t generation;
    uint32_t flags;
};

struct ReferenceOwner
{
    uint8_t ownerState[0xa8];
    ReferenceRegistry* registry;
};

void FUN_1405dcf60(ReferenceRegistry* registry, uint32_t* handle, uint32_t formId);
const uint32_t* FUN_140411410(ObjectReference* reference, uint32_t* handle);
void FUN_14059c370(ReferenceEntry* entry, ReferenceOwner* owner, ObjectReference* reference);

struct ReferenceVisitor
{
    ReferenceOwner* owner;
    ObjectReference* reference;

    uint32_t FUN_140591560(ReferenceEntry* entry);
};

uint32_t ReferenceVisitor::FUN_140591560(ReferenceEntry* entry)
{
    if (entry && (entry->flags & 1))
    {
        uint32_t entryHandle;
        FUN_1405dcf60(owner->registry, &entryHandle, entry->formId);

        uint32_t referenceHandle;
        if (entryHandle == *FUN_140411410(reference, &referenceHandle) &&
            entry->dispatch->GetKind(entry) == 1)
        {
            FUN_14059c370(entry, owner, reference);
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140591560

// @f4 0x1405917f0
namespace f4m_1405917f0 {
extern "C" void* FUN_140597410(uint32_t id);
extern "C" void FUN_14058ae90(void* a, void* b);

struct Cls_1405917f0 {
    uint32_t* unk00;
    void* unk08;
    uint16_t* unk10;
};

struct Sub_1405917f0 {
    void** vtbl;
    uint8_t unk08[4];
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" int FUN_1405917f0(Cls_1405917f0* self, Sub_1405917f0* obj)
{
    uint32_t id = *self->unk00;
    if (obj->unk0c > id) {
        return 1;
    }
    if (id > obj->unk0e) {
        return 1;
    }
    void** vtbl = *reinterpret_cast<void***>(obj);
    uint32_t v = reinterpret_cast<uint32_t(*)(void*)>(vtbl[8])(obj);
    void* res = FUN_140597410(v);
    void** vtbl2 = *reinterpret_cast<void***>(res);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[5])(res, obj);
    FUN_14058ae90(self->unk08, res);
    uint16_t* p = self->unk10;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(res) + 0xc) = *p;
    uint16_t* p2 = self->unk10;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(res) + 0xe) = *p2;
    return 1;
}
}   // namespace f4m_1405917f0

// @f4 0x1405918a0
namespace f4m_1405918a0 {
// Applies the change to the object.  src: reasoned name
extern "C" void FUN_14058ae00(void* aObject, void* aValue);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;     // 0x00
    void** m_pp8;   // 0x08
};

// The object being changed.  src: reasoned name
struct Object
{
    char pad000[0xb0];
    void* m_pB0;  // 0xB0
};

// Applies the owner's value when the object belongs to the owner.
// src: reasoned name
int FUN_1405918a0(Self* self, Object* obj)
{
    if (obj->m_pB0 == self->m_p0)
        FUN_14058ae00(obj, *self->m_pp8);

    return 1;
}
}   // namespace f4m_1405918a0

// @f4 0x1405918e0
namespace f4m_1405918e0 {
struct TargetStruct
{
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" bool FUN_1405918e0(TargetStruct* self, uint32_t val)
{
    if (self != nullptr)
    {
        if ((self->unk18 & 0x3FFFFFFF) == val)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1405918e0

// @f4 0x140591bd0
namespace f4m_140591bd0 {
// The player reference skipped by the distance pass.  src: PDB 1.10.155
extern "C" void* DAT_1459d6fd0;

// The player reference used as the distance target.  src: PDB 1.10.155
extern "C" void* DAT_145aa4388;

struct SmartPointer
{
    void* m_pObject;
};

struct RefVtable
{
    void* m_pSlots[0x2E0 / 8];
    void* (*m_pGetCurrentScene)(void* self);  // src: PDB 1.10.155
    void* m_pBetween[0x178 / 8];
    void* (*m_pGet3D)(void* self);  // src: PDB 1.10.155
};

struct RefBlock;

struct RefBlockVtable
{
    void* m_pUnused;
    void (*m_pDeleteThis)(RefBlock* self);  // src: PDB 1.10.155
};

struct RefBlock
{
    RefBlockVtable* m_pVtable;
    volatile long m_iRefCount;
};

unsigned int* FUN_1405dcf60(void* quest, unsigned int* handle, unsigned int aliasId);
bool FUN_14000ac90(const unsigned int* handle, SmartPointer* out);
float FUN_14040f6f0(void* self, void* other, bool checkScene, bool checkActor, bool check3D);

struct ClosestActorFunctor
{
    void* m_pScene;
    float* m_pMinDistanceSq;
};

int FUN_140591bd0(ClosestActorFunctor* self, unsigned int aliasId)
{
    if (aliasId != 0xFFFFFFFFu)
    {
        void* quest = *(void**)((char*)self->m_pScene + 0xA8);
        unsigned int aliasedHandle;
        unsigned int* aliasedRef = FUN_1405dcf60(quest, &aliasedHandle, aliasId);
        SmartPointer spref = { nullptr };
        FUN_14000ac90(aliasedRef, &spref);
        void* target = spref.m_pObject;
        if (target != nullptr)
        {
            if (target != DAT_1459d6fd0)
            {
                if ((*(RefVtable**)target)->m_pGetCurrentScene(target) == self->m_pScene)
                {
                    if ((*(RefVtable**)target)->m_pGet3D(target) != nullptr)
                    {
                        float limit = *self->m_pMinDistanceSq;
                        float distance = FUN_14040f6f0(target, DAT_145aa4388, false, false, true);
                        if (distance >= limit)
                            distance = limit;
                        *self->m_pMinDistanceSq = distance;
                    }
                }
            }
            RefBlock* ref = reinterpret_cast<RefBlock*>(reinterpret_cast<char*>(target) + 0x20);
            if ((_InterlockedDecrement(&ref->m_iRefCount) & 0x3FF) == 0)
                ref->m_pVtable->m_pDeleteThis(ref);
        }
    }
    return 1;
}
}   // namespace f4m_140591bd0

// @f4 0x140591ce0
namespace f4m_140591ce0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140591ce0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140591ce0

// @f4 0x140591d60
namespace f4m_140591d60 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140591d60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140591d60

// @f4 0x140591df0
namespace f4m_140591df0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140591df0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140591df0

// @f4 0x140591e40
namespace f4m_140591e40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140591e40(ManagedObject* const& object)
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
}   // namespace f4m_140591e40

// @f4 0x140591ec0
namespace f4m_140591ec0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140591ec0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140591ec0

// @f4 0x140591ee0
namespace f4m_140591ee0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140591ee0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140591ee0

// @f4 0x140591f90
namespace f4m_140591f90 {
class TESForm;
class FormEntryArray;

struct FormEntry140591f90 {
    TESForm* form;
};

struct FormTypeCollector140591f90 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140591f90* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140591f90(FormTypeCollector140591f90* collector, const FormEntry140591f90& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140591f90

// @f4 0x140591fd0
namespace f4m_140591fd0 {
void FUN_1400115b0(void* apArg1);

int FUN_140591fd0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140591fd0
