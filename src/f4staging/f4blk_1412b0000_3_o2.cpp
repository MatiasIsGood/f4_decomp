// src/f4staging/f4blk_1412b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1412b33e0
namespace f4m_1412b33e0 {
// The growable array of entries kept by the registry.  src: reasoned name
struct EntryArray {
    void* data;         // +0x00
    char pad08[8];
    uint32_t count;     // +0x10
    char pad14[4];
};

// The registry guarded by the global lock.  src: reasoned name
struct Registry {
    char pad00[8];
    EntryArray array;   // +0x08
    uint32_t id;        // +0x20
    char pad24[4];
    void* field28;      // +0x28
};

// A stored copy of the registry id token.  src: reasoned name
struct IdSnapshot {
    uint32_t value;
};

extern "C" char DAT_145adc4b8[];
extern "C" uint32_t DAT_1438cce04;

extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_1412b3750(Registry* self);
extern "C" void FUN_1412b4430(EntryArray* array, Registry* self);
extern "C" bool FUN_1412b3530(Registry* self);
extern "C" void FUN_1412b4740(void* field);

// Drops stale entries from the registry, then refreshes its current id.
// src: reasoned name
void FUN_1412b33e0(Registry* self)
{
    FUN_141b109b0(DAT_145adc4b8);

    if (self->array.count != 0) {
        IdSnapshot saved;
        saved.value = self->id;

        FUN_1412b3750(self);
        FUN_1412b4430(&self->array, self);

        if (!FUN_1412b3530(self)) {
            uint32_t current = DAT_1438cce04;
            if (saved.value != current || self->id != current)
                FUN_1412b4740(&self->field28);
        }
    }

    FUN_141b10c00(DAT_145adc4b8);
}
}   // namespace f4m_1412b33e0

// @f4 0x1412b3460
namespace f4m_1412b3460 {
extern uint8_t DAT_143809e28;

uint32_t FUN_1412b3460()
{
    return DAT_143809e28;
}
}   // namespace f4m_1412b3460

// @f4 0x1412b3470
namespace f4m_1412b3470 {
extern uint8_t DAT_143809e40;

uint32_t FUN_1412b3470()
{
    return DAT_143809e40;
}
}   // namespace f4m_1412b3470

// @f4 0x1412b3480
namespace f4m_1412b3480 {
extern char DAT_143809e20;
extern uint8_t DAT_143809e28;
void FUN_141c91e10(void *object);

void FUN_1412b3480(void *, uint8_t value) {
  void *global = &DAT_143809e20;
  DAT_143809e28 = value;
  FUN_141c91e10(global);
}
}   // namespace f4m_1412b3480

// @f4 0x1412b34a0
namespace f4m_1412b34a0 {
void FUN_141c91e10(char*);
extern char DAT_143809e38[];
extern uint8_t DAT_143809e40;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1412b34a0(void* p0, uint8_t p1)
{
    DAT_143809e40 = p1;
    FUN_141c91e10(DAT_143809e38);
}
}   // namespace f4m_1412b34a0

// @f4 0x1412b3900
namespace f4m_1412b3900 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1412b3900(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1412b3900

// @f4 0x1412b3930
namespace f4m_1412b3930 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1412b3930(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1412b3930

// @f4 0x1412b3950
namespace f4m_1412b3950 {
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
int FUN_1412b3950(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412b3950

// @f4 0x1412b3980
namespace f4m_1412b3980 {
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
int FUN_1412b3980(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412b3980

// @f4 0x1412b39d0
namespace f4m_1412b39d0 {
extern "C" {
void* FUN_1405dcf60(void* object, void* result, unsigned int arg);
}

// The leading value of the record produced by the lookup.
struct LookupResult {
    int code;
};

// Holds the object the lookup runs against.
struct LookupHolder {
    void* object;
};

// Caches the last comparison alongside the inputs that produced it.
struct LookupContext {
    bool* matched;
    LookupHolder* holder;
    int* expected;
};

bool FUN_1412b39d0(LookupContext* self, unsigned int arg)
{
    LookupResult result;
    int* expected = self->expected;
    int* found = (int*)FUN_1405dcf60(self->holder->object, &result, arg);
    *self->matched = (*found == *expected);
    return *self->matched == false;
}
}   // namespace f4m_1412b39d0

// @f4 0x1412b3a80
namespace f4m_1412b3a80 {
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

void FUN_14000ac90(const uint32_t& handle, NiPointer<TESObjectREFR>& ref) throw();  // look up a reference by its handle

// Visits stored reference handles: a handle counts as found when it is the wanted one,
// or when it no longer resolves to a live reference.  src: reasoned name
struct StaleOrMatchingHandleFunctor
{
    const uint32_t* wanted;

    uint32_t operator()(const uint32_t& handle, bool& found) const;
};

uint32_t StaleOrMatchingHandleFunctor::operator()(const uint32_t& handle, bool& found) const
{
    found = handle == *wanted;
    if (!found)
    {
        NiPointer<TESObjectREFR> ref;
        FUN_14000ac90(handle, ref);
        found = ref == 0;
    }
    return 1;
}
}   // namespace f4m_1412b3a80

// @f4 0x1412b3b00
namespace f4m_1412b3b00 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b3b00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b3b00

// @f4 0x1412b3b80
namespace f4m_1412b3b80 {
struct BSResource_Entry;

struct BSResource_RHandleType
{
    uint32_t pEntry; // src: PDB 1.10.155
};

extern void *DAT_1438ccfd8;

void FUN_140006840(void *streamer, BSResource_Entry *entry, uint32_t pEntry);

bool FUN_1412b3b80(BSResource_RHandleType *aHandle, BSResource_Entry **a2)
{
    BSResource_Entry *v2 = *a2;
    if (v2 != nullptr) {
        FUN_140006840((char *)DAT_1438ccfd8 + 0x200, v2, aHandle->pEntry);
    }
    return false;
}
}   // namespace f4m_1412b3b80

// @f4 0x1412b3c10
namespace f4m_1412b3c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412b3c10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412b3c10

// @f4 0x1412b3c60
namespace f4m_1412b3c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412b3c60(ManagedObject* const& object)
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
}   // namespace f4m_1412b3c60

// @f4 0x1412b3ce0
namespace f4m_1412b3ce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412b3ce0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412b3ce0

// @f4 0x1412b3d00
namespace f4m_1412b3d00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412b3d00(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412b3d00

// @f4 0x1412b3d70
namespace f4m_1412b3d70 {
struct EntryFilter1412b3d70 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1412b3d70(const EntryFilter1412b3d70* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412b3d70

// @f4 0x1412b3db0
namespace f4m_1412b3db0 {
void FUN_1400115b0(void* apArg1);

int FUN_1412b3db0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1412b3db0

// @f4 0x1412b3df0
namespace f4m_1412b3df0 {
struct Form_1412b3df0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1412b3df0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1412b3df0** form);

struct Functor_1412b3df0
{
    const uint8_t* formType;
    Collector_1412b3df0** collector;

    uint32_t operator()(Form_1412b3df0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1412b3df0(Functor_1412b3df0* self, Form_1412b3df0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1412b3df0

// @f4 0x1412b3f90
namespace f4m_1412b3f90 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1412b3e20(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1412b3f90(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1412b3e20(range, items, low, high);
        if (split != 0) {
            FUN_1412b3f90(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1412b3f90
