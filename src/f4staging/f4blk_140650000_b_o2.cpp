// src/f4staging/f4blk_140650000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14065b9d0
namespace f4m_14065b9d0 {
struct TypeNode_14065b9d0 {
    uint64_t unk00;                             
    TypeNode_14065b9d0* next;                   
};

extern TypeNode_14065b9d0 DAT_146732b18;

struct FixedString_14065b9d0 {
    uint64_t unk00;
};

extern FixedString_14065b9d0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint64_t DAT_142b57d10;

void FUN_141b41d40(FixedString_14065b9d0* destination, const char* text);
void FUN_142936bcc(void* target);
void FUN_141b41ed0(void* destination, const FixedString_14065b9d0* string);

struct RefObject_14065b9d0 {
    virtual void unk00_14065b9d0() = 0;
    virtual void release_14065b9d0() = 0;
    long refCount;                              

    __forceinline void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            release_14065b9d0();
    }
};

struct Holder_14065b9d0 {
    virtual void unk00_14065b9d0() = 0;
    virtual void unk08_14065b9d0() = 0;
    virtual TypeNode_14065b9d0* unk10_14065b9d0() = 0;
    uint8_t unk08Data[0x78];                    
    RefObject_14065b9d0* ref;                   
    uint8_t unk88[0x10];                        
    uint64_t unk98;                             
};

struct Intermediate_14065b9d0 {
    uint8_t unk00[0x138];
    Holder_14065b9d0* target;
};

struct Object_14065b9d0 {
    uint8_t unk00[0x20];
    Intermediate_14065b9d0* primary;
    uint8_t pad28[0x8];
    Intermediate_14065b9d0* secondary;
};

static __forceinline bool IsMatchingType_14065b9d0(Holder_14065b9d0* holder)
{
    TypeNode_14065b9d0* node = holder->unk10_14065b9d0();
    while (node != 0) {
        if (node == &DAT_146732b18)
            return true;
        node = node->next;
    }
    return false;
}

static __forceinline void EnsureMarkerString_14065b9d0()
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
}

static __forceinline void ProcessHolder_14065b9d0(Holder_14065b9d0* holder)
{
    if (holder != 0) {
        Holder_14065b9d0* selected = IsMatchingType_14065b9d0(holder) ? holder : 0;
        if (selected != 0) {
            RefObject_14065b9d0* ref = selected->ref;
            if (ref != 0) {
                selected->ref = 0;
                ref->DecRef();
            }
            EnsureMarkerString_14065b9d0();
            FUN_141b41ed0((FixedString_14065b9d0*)&selected->unk98, &DAT_1458d4170);
        }
    }
}

void FUN_14065b9d0(Object_14065b9d0* object)
{
    ProcessHolder_14065b9d0(object->primary->target);
    ProcessHolder_14065b9d0(object->secondary->target);
}
}   // namespace f4m_14065b9d0

// @f4 0x14065bb70
namespace f4m_14065bb70 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x50.  src: reasoned name
struct Holder {
    char unknown000[0x50];
    RefObject* object;

    void FUN_14065bb70(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_14065bb70(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_14065bb70

// @f4 0x14065bbb0
namespace f4m_14065bbb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14065bbb0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14065bbb0

// @f4 0x14065bbc0
namespace f4m_14065bbc0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14065bbc0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14065bbc0

// @f4 0x14065bc40
namespace f4m_14065bc40 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14065bc40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14065bc40

// @f4 0x14065bcd0
namespace f4m_14065bcd0 {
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

bool FUN_14065bcd0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14065bcd0

// @f4 0x14065bd20
namespace f4m_14065bd20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14065bd20(ManagedObject* const& object)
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
}   // namespace f4m_14065bd20

// @f4 0x14065bda0
namespace f4m_14065bda0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14065bda0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14065bda0

// @f4 0x14065bdc0
namespace f4m_14065bdc0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14065bdc0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14065bdc0

// @f4 0x14065bea0
namespace f4m_14065bea0 {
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
RefCell42a* FUN_14065bea0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_14065bea0

// @f4 0x14065bef0
namespace f4m_14065bef0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140659ad0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14065bef0(void* object, uint32_t flags)
{
    FUN_140659ad0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14065bef0
