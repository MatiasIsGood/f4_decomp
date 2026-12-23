// src/f4staging/f4blk_1400d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1400df9f0
namespace f4m_1400df9f0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400df9f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400df9f0

// @f4 0x1400dfa70
namespace f4m_1400dfa70 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400dfa70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400dfa70

// @f4 0x1400dfb00
namespace f4m_1400dfb00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400dfb00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400dfb00

// @f4 0x1400dfb50
namespace f4m_1400dfb50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400dfb50(ManagedObject* const& object)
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
}   // namespace f4m_1400dfb50

// @f4 0x1400dfbd0
namespace f4m_1400dfbd0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400dfbd0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400dfbd0

// @f4 0x1400dfbf0
namespace f4m_1400dfbf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400dfbf0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400dfbf0

// @f4 0x1400dfc20
namespace f4m_1400dfc20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_1400dfc20(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1400dfc20

// @f4 0x1400dfc70
namespace f4m_1400dfc70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1400dfc70(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400dfc70

// @f4 0x1400dfdc0
namespace f4m_1400dfdc0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefHolder140 {
    NiRefObject*& GetObject() { return *reinterpret_cast<NiRefObject**>(reinterpret_cast<uint8_t*>(this) + 0x140); }

    void FUN_1400dfdc0(NiRefObject* object);
};

// Replaces the held object pointer, adjusting both reference counts.
void RefHolder140::FUN_1400dfdc0(NiRefObject* object)
{
    NiRefObject*& slot = GetObject();
    NiRefObject* old = slot;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        slot = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1400dfdc0

// @f4 0x1400dfe00
namespace f4m_1400dfe00 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Holder
{
    uint8_t unknown000[0x18];
    RefCounted* current;
};

void FUN_1400dfe00(Holder* holder, RefCounted* object)
{
    RefCounted* previous = holder->current;
    if (previous != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        holder->current = object;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
}
}   // namespace f4m_1400dfe00

// @f4 0x1400dfe30
namespace f4m_1400dfe30 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1400dfe30(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1400dfe30

// @f4 0x1400dfe50
namespace f4m_1400dfe50 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1400dfe50(void **item);
};

bool HolderStub::FUN_1400dfe50(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1400dfe50

// @f4 0x1400dfe90
namespace f4m_1400dfe90 {
extern uint32_t DAT_1438cce04;

struct BoundPoint
{
    float x;
    float y;
    float z;

    void Reset(float coordinate)
    {
        x = coordinate;
        y = coordinate;
        z = coordinate;
    }
};

struct BoundingBox
{
    BoundPoint minimum;
    BoundPoint maximum;
    bool initialized;

    void Reset()
    {
        const float unsetCoordinate = 3.4028135e38f;
        initialized = false;
        minimum.Reset(unsetCoordinate);
        maximum.Reset(unsetCoordinate);
    }
};

struct BoundsState
{
    void* owner;
    uint32_t allocationContext;
    BoundingBox box;
};

// Resets the bounds to the unset state: no owner, the current allocation context, both corners at the largest value.
BoundsState* FUN_1400dfe90(BoundsState* bounds)
{
    bounds->owner = 0;
    bounds->allocationContext = DAT_1438cce04;
    bounds->box.Reset();
    return bounds;
}
}   // namespace f4m_1400dfe90

// @f4 0x1400dfee0
namespace f4m_1400dfee0 {
// Does nothing (an empty override or callback).
void FUN_1400dfee0()
{
}
}   // namespace f4m_1400dfee0

// @f4 0x1400dfef0
namespace f4m_1400dfef0 {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;

    void Acquire()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ReferenceCounter handle;
};

struct ReferencePtr
{
    ObjectReference* reference;

    void CopyFrom(const ReferencePtr& other)
    {
        ObjectReference* previous = reference;
        if (previous != other.reference)
        {
            if (other.reference)
                other.reference->handle.Acquire();
            reference = other.reference;
            if (previous)
                previous->handle.Release();
        }
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceHandle
{
    uint32_t value;
};

struct HandleRecord
{
    void* vtable;
    ReferenceHandle handle;
};

bool FUN_14000ac90(const ReferenceHandle* handle, ReferencePtr* reference);

void FUN_1400dfef0(const HandleRecord* record, ReferencePtr* result)
{
    ReferenceHandle handle = record->handle;
    ReferencePtr reference = { 0 };
    FUN_14000ac90(&handle, &reference);
    result->CopyFrom(reference);
    reference.Release();
}
}   // namespace f4m_1400dfef0

// @f4 0x1400dff90
namespace f4m_1400dff90 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* FUN_1400dff90(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace f4m_1400dff90

// @f4 0x1400dffa0
namespace f4m_1400dffa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1400dffa0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1400dffa0

// @f4 0x1400dffb0
namespace f4m_1400dffb0 {
extern "C" void FUN_14000ac90(void* self, void** out);

struct Cls_1400dffb0 {
    uint8_t unk00[8];
    uint32_t unk08;
};

struct RefCounted_1400dffb0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* FUN_1400dffb0(Cls_1400dffb0* self)
{
    uint32_t key = self->unk08;
    void* result = nullptr;
    FUN_14000ac90(&key, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted_1400dffb0* rc = reinterpret_cast<RefCounted_1400dffb0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace f4m_1400dffb0
