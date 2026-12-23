// src/f4staging/f4blk_1407a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407a5650
namespace f4m_1407a5650 {
class PathingRequestLOS;
class PathBuilderLOS
{
public:
    class PathBuilderLOSPath;
};

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestLOS, PathBuilderLOS::PathBuilderLOSPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestLOS, PathBuilderLOS::PathBuilderLOSPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1407a5650

// @f4 0x1407a5710
namespace f4m_1407a5710 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" bool FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" uint8_t DAT_142c4a948[];

struct Cls_1407a5710 {
    uint8_t unk00[0x10];
    uint32_t size;
};

extern "C" Cls_1407a5710* FUN_1407a5710(Cls_1407a5710* self, uint32_t count, uint32_t newSize)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->size);
    self->size = 0;
    void* functor[2];
    functor[0] = DAT_142c4a948;
    functor[1] = self;
    uint32_t required = count > newSize ? count : newSize;
    bool ok = FUN_141b10d50(&self->size, functor, required, 0x18);
    if (ok && newSize != 0) {
        self->size = newSize;
    }
    return self;
}
}   // namespace f4m_1407a5710

// @f4 0x1407a57a0
namespace f4m_1407a57a0 {
// The functor handed to BSTArrayBase::InitialReserve: the allocator functor's vtable pointer and
// the allocator whose heap block gets reserved.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>: the allocator's block first, the
// element count at 0x10.  // src: PDB 1.10.155
struct BSTArrayTriLocation {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern const unsigned char DAT_142c4a948[];

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize,
// unsigned int aiInitialSize)  // src: PDB 1.10.155
BSTArrayTriLocation* FUN_1407a57a0(BSTArrayTriLocation* array, unsigned int aiReserveSize,
                                   unsigned int aiInitialSize)
{
    AllocatorFunctor functor;

    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    functor.vftable = DAT_142c4a948;
    array->base.size = 0;
    functor.allocator = &array->allocator;

    unsigned int reserveSize = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        reserveSize = aiReserveSize;

    if (FUN_141b10d50(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, reserveSize, 0x20) &&
        aiInitialSize != 0)
    {
        array->base.size = aiInitialSize;
    }
    return array;
}
}   // namespace f4m_1407a57a0

// @f4 0x1407a58b0
namespace f4m_1407a58b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407a58b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407a58b0

// @f4 0x1407a5900
namespace f4m_1407a5900 {
struct ProcedureFragment {
    long count;
};
void FUN_14249c4f0(ProcedureFragment*) throw();

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct StoredHeapFragment {
    ProcedureFragment* value;
    ~StoredHeapFragment() throw()
    {
        ProcedureFragment* v = value;
        if (v && _InterlockedDecrement(&v->count) == 0) {
            FUN_14249c4f0(v);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(v, false);
        }
    }
};

class PathTarget_1407a5900 {
public:
    virtual void* Delete(uint32_t) throw();
    virtual int GetType() throw();
    long count;
};

struct PathTargetRef_1407a5900 {
    PathTarget_1407a5900* value;
    PathTargetRef_1407a5900(const PathTargetRef_1407a5900& o) throw() : value(o.value)
    {
        if (value)
            _InterlockedIncrement(&value->count);
    }
    ~PathTargetRef_1407a5900() throw()
    {
        PathTarget_1407a5900* v = value;
        if (v && _InterlockedDecrement(&v->count) == 0)
            v->Delete(1);
    }
};

int FUN_140796ef0() throw();
bool FUN_1407a4f60(PathTargetRef_1407a5900*, StoredHeapFragment*) throw();

bool FUN_1407a5900(void* self, PathTargetRef_1407a5900* target, StoredHeapFragment* path) throw()
{
    bool result;
    if (target->value && target->value->GetType() == FUN_140796ef0()) {
        PathTargetRef_1407a5900 copy(*target);
        result = FUN_1407a4f60(&copy, path);
    } else {
        result = false;
    }
    path->~StoredHeapFragment();
    return result;
}
}   // namespace f4m_1407a5900

// @f4 0x1407a5a70
namespace f4m_1407a5a70 {
struct Cls_1407a5a70 {
    uint8_t unk00[8];
    uint32_t flags;
    uint32_t unk0c;
    void* data;
};

extern "C" void* FUN_1407a5a70(Cls_1407a5a70* self, uint32_t index)
{
    void* base;
    if (self->flags & 0x80000000U) {
        base = &self->data;
    } else {
        base = self->data;
    }
    return reinterpret_cast<uint8_t*>(base) + static_cast<uint64_t>(index) * 0x38;
}
}   // namespace f4m_1407a5a70

// @f4 0x1407a5aa0
namespace f4m_1407a5aa0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    unsigned int unk80;
};

unsigned int FUN_1407a5aa0(C* self)
{
    return self->unk80;
}
}   // namespace f4m_1407a5aa0

// @f4 0x1407a5ab0
namespace f4m_1407a5ab0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1407a5ab0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1407a5ab0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_1407a5ab0

// @f4 0x1407a5af0
namespace f4m_1407a5af0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1407a5af0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1407a5af0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 32);
}
}   // namespace f4m_1407a5af0

// @f4 0x1407a5b30
namespace f4m_1407a5b30 {
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize); // allocates the block

// src: modding community (BSTArray of 24-byte elements)
class BSTArray_1407a5b30 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void FUN_1407a5b30(uint32_t capacity, uint32_t count);
};

// Empties the array, allocates room for max(capacity, count) elements and, on success, sets the size to count.
void BSTArray_1407a5b30::FUN_1407a5b30(uint32_t capacity, uint32_t count)
{
    size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (FUN_141b10d50(this, functor, capacity > count ? capacity : count, 0x18) && count)
    {
        size = count;
    }
}
}   // namespace f4m_1407a5b30

// @f4 0x1407a5b90
namespace f4m_1407a5b90 {
extern const void* const DAT_142c4a948[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor20ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {DAT_142c4a948, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x20) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_1407a5b90
