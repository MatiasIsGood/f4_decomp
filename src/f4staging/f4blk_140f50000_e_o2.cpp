// src/f4staging/f4blk_140f50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140f5e030
namespace f4m_140f5e030 {
extern uint32_t DAT_145ad48e8;
extern long DAT_145ad48ec;
extern uint64_t* DAT_145ad48f0;
extern uint32_t DAT_145ad48f8;
extern uint32_t DAT_145ad4900;
extern void* DAT_142c4a948;

extern void FUN_1400244d0(void* a1, const char* a2);
extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);

struct BSTArrayAllocatorFunctor_140f5e030 {
    void* vftable;
    void* m_allocator;
};

void FUN_140f5e030(uint64_t a1) {
    FUN_1400244d0(&DAT_145ad48e8, 0);
    uint32_t size = DAT_145ad4900;
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    if (size != 0) {
        uint64_t* data = DAT_145ad48f0;
        do {
            if (found != 0xFFFFFFFF) {
                break;
            }
            if (*data == a1) {
                found = i;
            }
            ++i;
            ++data;
        } while (i < size);
        if (found != 0xFFFFFFFF) {
            goto unlock;
        }
    }
    {
        BSTArrayAllocatorFunctor_140f5e030 functor;
        functor.vftable = &DAT_142c4a948;
        functor.m_allocator = &DAT_145ad48f0;
        uint32_t idx = FUN_141b10d80(&DAT_145ad4900, &functor, DAT_145ad48f8, 8);
        if (idx != 0xFFFFFFFF) {
            uint64_t* dst = DAT_145ad48f0 + idx;
            if (dst) {
                *dst = a1;
                if (a1) {
                    _InterlockedIncrement((long*)((char*)a1 + 8));
                }
            }
        }
    }
unlock:
    long lockCount = DAT_145ad48ec;
    if (lockCount - 1 == 0) {
        DAT_145ad48e8 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145ad48ec, 0, lockCount);
    } else {
        _InterlockedDecrement(&DAT_145ad48ec);
    }
}
}   // namespace f4m_140f5e030

// @f4 0x140f5e140
namespace f4m_140f5e140 {
struct Cls_140f5e140 {
    void* unk00;
    uint8_t* unk08;
    void* unk10;
    int* unk18;
};

extern "C" int FUN_140f5e140(Cls_140f5e140* self, void** a2, uint8_t* a3)
{
    void* rcx = *a2;
    void* rax = self->unk00;
    void** r9 = *reinterpret_cast<void***>(rcx);
    void* rdx = *reinterpret_cast<void**>(rax);
    int eax = reinterpret_cast<int(*)(void*, void*)>(r9[2])(rcx, rdx);
    if (eax != 0 && *self->unk08 == 0) {
        int* rcx2 = self->unk18;
        if (eax > *rcx2) {
            *rcx2 = eax;
        }
    } else {
        void* rcx3 = *a2;
        void* rdx3 = self->unk10;
        void** rax3 = *reinterpret_cast<void***>(rcx3);
        reinterpret_cast<void(*)(void*, void*)>(rax3[4])(rcx3, rdx3);
        *a3 = 1;
    }
    return 1;
}
}   // namespace f4m_140f5e140

// @f4 0x140f5e1c0
namespace f4m_140f5e1c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f5e1c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5e1c0

// @f4 0x140f5e240
namespace f4m_140f5e240 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f5e240(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5e240

// @f4 0x140f5e2d0
namespace f4m_140f5e2d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f5e2d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f5e2d0

// @f4 0x140f5e2f0
namespace f4m_140f5e2f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f5e2f0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f5e2f0

// @f4 0x140f5e340
namespace f4m_140f5e340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f5e340(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f5e340

// @f4 0x140f5e390
namespace f4m_140f5e390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f5e390(ManagedObject* const& object)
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
}   // namespace f4m_140f5e390

// @f4 0x140f5e430
namespace f4m_140f5e430 {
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
int FUN_140f5e430(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f5e430

// @f4 0x140f5e470
namespace f4m_140f5e470 {
void FUN_1400115b0(void* apArg1);

int FUN_140f5e470(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f5e470

// @f4 0x140f5e4b0
namespace f4m_140f5e4b0 {
struct Form_140f5e4b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f5e4b0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f5e4b0** form);

struct Functor_140f5e4b0
{
    const uint8_t* formType;
    Collector_140f5e4b0** collector;

    uint32_t operator()(Form_140f5e4b0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f5e4b0(Functor_140f5e4b0* self, Form_140f5e4b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f5e4b0

// @f4 0x140f5e4e0
namespace f4m_140f5e4e0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140f5e4e0(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140f5e4e0

// @f4 0x140f5e550
namespace f4m_140f5e550 {
struct DetectionListener { // src: PDB 1.10.155
    char pad[8];
    volatile long refCount; // +8 m_uiRefCount
};

// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct DetectionListenerArray {
    DetectionListener** buffer; // +0x00 pBuffer
    unsigned int allocSize;     // +0x08 iAllocSize
    unsigned int pad;           // +0x0c
    char base;                  // +0x10 BSTArrayBase
};

// The allocator functor passed to BSTArrayBase::AddUninitialized. // src: PDB 1.10.155
struct DetectionListenerAllocatorFunctor {
    const void* vftable;
    DetectionListenerArray* owner;
};

extern const unsigned char DAT_142c4a948[]; // allocator functor vftable

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern unsigned int FUN_141b10d80(void* base, void* functor, unsigned int allocSize, unsigned int elemSize);

// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::Add<DetectionListener *>  // src: PDB 1.10.155
unsigned int FUN_140f5e550(DetectionListenerArray* array, DetectionListener* value)
{
    DetectionListenerAllocatorFunctor functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = array;
    unsigned int index = FUN_141b10d80(&array->base, &functor, array->allocSize, 8u);
    if (index != 0xFFFFFFFFu) {
        DetectionListener** slot = &array->buffer[index];
        if (slot != nullptr) {
            *slot = value;
            if (value != nullptr)
                _InterlockedIncrement(&value->refCount);
        }
    }
    return index;
}
}   // namespace f4m_140f5e550

// @f4 0x140f5e7b0
namespace f4m_140f5e7b0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140f5e7b0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f5e7b0

// @f4 0x140f5e800
namespace f4m_140f5e800 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140f5e800(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f5e800

// @f4 0x140f5e850
namespace f4m_140f5e850 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140f5e850(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f5e850

// @f4 0x140f5e8a0
namespace f4m_140f5e8a0 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    bool FUN_140f5e8a0(void* const& value) const;
};

bool PointerArray::FUN_140f5e8a0(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace f4m_140f5e8a0

// @f4 0x140f5e900
namespace f4m_140f5e900 {
// Private type for FUN_140f5e900 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140f5e900(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140f5e900

// @f4 0x140f5e960
namespace f4m_140f5e960 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140f5e960(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f5e960

// @f4 0x140f5e9c0
namespace f4m_140f5e9c0 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140f5e9c0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f5e9c0

// @f4 0x140f5ea20
namespace f4m_140f5ea20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f5ea20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f5ea20

// @f4 0x140f5ea40
namespace f4m_140f5ea40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f5ea40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f5ea40

// @f4 0x140f5ead0
namespace f4m_140f5ead0 {
struct RefBase_140f5ead0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140f5ead0 { RefBase_140f5ead0* obj; };

struct ScrapArr_140f5ead0 {
    Elem_140f5ead0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140f5ead0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140f5ead0::FUN_140f5ead0() {
    Elem_140f5ead0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140f5ead0

// @f4 0x140f5eb40
namespace f4m_140f5eb40 {
struct RefBase_140f5eb40 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140f5eb40 { RefBase_140f5eb40* obj; };

struct ScrapArr_140f5eb40 {
    Elem_140f5eb40* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140f5eb40();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140f5eb40::FUN_140f5eb40() {
    Elem_140f5eb40* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140f5eb40

// @f4 0x140f5ebf0
namespace f4m_140f5ebf0 {
extern "C" void FUN_140f5eb40(void* self);
extern "C" void* DAT_142c4cc38;
extern "C" volatile long DAT_145c08e70;

struct NiRefObject_140f5ebf0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140f5ebf0 {
    void* vtable;
    uint8_t unk08[0x20];
    NiRefObject_140f5ebf0* refObj;
    uint8_t unk30[0x30];
};

extern "C" void FUN_140f5ebf0(Cls_140f5ebf0* self)
{
    FUN_140f5eb40(reinterpret_cast<uint8_t*>(self) + 0x30);
    NiRefObject_140f5ebf0* ref = self->refObj;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vt[1])(ref);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_140f5ebf0

// @f4 0x140f5ec40
namespace f4m_140f5ec40 {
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
RefCell42a* FUN_140f5ec40(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140f5ec40

// @f4 0x140f5ed30
namespace f4m_140f5ed30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140f5ed30(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f5ed30

// @f4 0x140f5eda0
namespace f4m_140f5eda0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140f5eda0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f5eda0

// @f4 0x140f5ee10
namespace f4m_140f5ee10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    unsigned char m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* FUN_140f5eb40(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140f5ee10(Object* apArg1, int apArg2)
{
    FUN_140f5eb40(&apArg1->m30, apArg2);
    if (apArg1->m28 != 0)
    {
        Object2* value2 = apArg1->m28;
        if (_InterlockedDecrement((long*)&apArg1->m28->m8) == 0)
        {
            value2->vf1();
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140f5ee10

// @f4 0x140f5eea0
namespace f4m_140f5eea0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140f5eea0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140f5eea0

// @f4 0x140f5eee0
namespace f4m_140f5eee0 {
struct NiPointerDetectionListener;  // NiPointer<DetectionListener>

// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerDetectionListenerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<DetectionListener>) */);
}
}   // namespace f4m_140f5eee0

// @f4 0x140f5ef20
namespace f4m_140f5ef20 {
struct RefBase_140f5ef20 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140f5ef20 {
    RefBase_140f5ef20* obj;
};
struct Elem16_140f5ef20 {
    RefBase_140f5ef20* obj;
    uint64_t unk08;
};

struct ScrapArr_140f5ef20 {
    Elem8_140f5ef20* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140f5ef20(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140f5ef20::FUN_140f5ef20(bool freeMem) {
    Elem8_140f5ef20* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_140f5ef20

// @f4 0x140f5efa0
namespace f4m_140f5efa0 {
struct RefBase_140f5efa0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140f5efa0 {
    RefBase_140f5efa0* obj;
};
struct Elem16_140f5efa0 {
    RefBase_140f5efa0* obj;
    uint64_t unk08;
};

struct ScrapArr_140f5efa0 {
    Elem8_140f5efa0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140f5efa0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140f5efa0::FUN_140f5efa0(bool freeMem) {
    Elem8_140f5efa0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_140f5efa0
