// src/f4staging/f4blk_1428a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x1428a3030
namespace f4m_1428a3030 {
extern const void* const DAT_14309b3c0[];
extern const void* const DAT_14309b3e8[];
extern const void* const DAT_14309b400[];

namespace Umbra
{
class Allocator;
Allocator* FUN_1428e39d0();

class AllocatorBase
{
 public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
 public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(DAT_14309b3e8), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
 public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(DAT_14309b400), m_buffer(buffer), m_size(size)
    {
    }

    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
 public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            FUN_1428e7690(this, false);
        }

        static void FUN_1428e7690(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
 public:
    ImpTomeCollection(Allocator* allocator)
        : m_allocator(allocator), m_bufferAllocator(0, 0), m_initialized(false), m_ownsResult(false)
    {
    }

 private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

class TomeCollection
{
 public:
    TomeCollection(Allocator* allocator);

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a3030 (Umbra::TomeCollection::TomeCollection(Allocator*))
TomeCollection::TomeCollection(Allocator* allocator)
{
    if (!allocator)
        allocator = FUN_1428e39d0();
    void* mem = !this ? 0 : (void*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    new (mem) ImpTomeCollection(allocator);
}
}
}   // namespace f4m_1428a3030

// @f4 0x1428a3110
namespace f4m_1428a3110 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14309b3c0[];
}

void FUN_1428a3110(void* self)
{
    *(void**)self = DAT_14309b3c0;
}
}   // namespace f4m_1428a3110

// @f4 0x1428a3120
namespace f4m_1428a3120 {
extern const void* const DAT_14309b3c0[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            FUN_1428e7690(this, false);
        }

        static void FUN_1428e7690(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// src: PDB 1.10.155 0x1428a3120 (Umbra::ImpTomeCollection::~ImpTomeCollection)
ImpTomeCollection::~ImpTomeCollection()
{
    RuntimeTomeGenerator::Result::FUN_1428e7690(&m_result, m_ownsResult);
    m_ownsResult = false;
}
}
}   // namespace f4m_1428a3120

// @f4 0x1428a3190
namespace f4m_1428a3190 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14309b3d8[];
}

void FUN_1428a3190(void* self)
{
    *(void**)self = DAT_14309b3d8;
}
}   // namespace f4m_1428a3190

// @f4 0x1428a31a0
namespace f4m_1428a31a0 {
void FUN_1428e7690(void*, int);

void FUN_1428a31a0(void* first)
{
    FUN_1428e7690(first, 0);
}
}   // namespace f4m_1428a31a0

// @f4 0x1428a31b0
namespace f4m_1428a31b0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14309b3c0[];
}

void FUN_1428a31b0(void* self)
{
    *(void**)self = DAT_14309b3c0;
}
}   // namespace f4m_1428a31b0

// @f4 0x1428a31c0
namespace f4m_1428a31c0 {
extern const void* const DAT_14309b3c0[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            FUN_1428e7690(this, false);
        }

        static void FUN_1428e7690(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

inline ImpTomeCollection::~ImpTomeCollection()
{
    RuntimeTomeGenerator::Result::FUN_1428e7690(&m_result, m_ownsResult);
    m_ownsResult = false;
}

class TomeCollection
{
public:
    ~TomeCollection();

private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a31c0 (Umbra::TomeCollection::~TomeCollection)
TomeCollection::~TomeCollection()
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    imp->~ImpTomeCollection();
}
}
}   // namespace f4m_1428a31c0

// @f4 0x1428a3220
namespace f4m_1428a3220 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14309b3c0[];
}

void FUN_1428a3220(void* self)
{
    *(void**)self = DAT_14309b3c0;
}
}   // namespace f4m_1428a3220

// @f4 0x1428a3230
namespace f4m_1428a3230 {
void* FUN_1428a3230(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1428a3230

// @f4 0x1428a3240
namespace f4m_1428a3240 {
struct Object_1428a3240
{
    bool FUN_1428a3240() const;

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Compares the field with zero.
bool Object_1428a3240::FUN_1428a3240() const
{
    return value == 0;
}
}   // namespace f4m_1428a3240

// @f4 0x1428a3250
namespace f4m_1428a3250 {
struct Obj {
    int m_value;
};

bool FUN_1428a3250(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1428a3250

// @f4 0x1428a3260
namespace f4m_1428a3260 {
struct Object_1428a3260
{
    uint32_t* FUN_1428a3260(int32_t index);

    uint32_t values[1]; // 0x00
};

// The address of the value at the index.
uint32_t* Object_1428a3260::FUN_1428a3260(int32_t index)
{
    return &values[index];
}
}   // namespace f4m_1428a3260

// @f4 0x1428a3270
namespace f4m_1428a3270 {
struct Object_1428a3270
{
    uint32_t* FUN_1428a3270(int32_t index);

    uint32_t values[1]; // 0x00
};

// The address of the value at the index.
uint32_t* Object_1428a3270::FUN_1428a3270(int32_t index)
{
    return &values[index];
}
}   // namespace f4m_1428a3270

// @f4 0x1428a3280
namespace f4m_1428a3280 {
struct Holder
{
    void* unk00;
};

// Returns the pointer stored at the start of the object.
void* FUN_1428a3280(Holder* self)
{
    return self->unk00;
}
}   // namespace f4m_1428a3280

// @f4 0x1428a3290
namespace f4m_1428a3290 {
struct UnkObject {
    void* unk00;
};

void* FUN_1428a3290(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428a3290

// @f4 0x1428a32a0
namespace f4m_1428a32a0 {
void FUN_140003110(void *object);

extern void *DAT_14309b3c0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1428a32a0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_14309b3c0;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1428a32a0

// @f4 0x1428a32d0
namespace f4m_1428a32d0 {
extern "C" void FUN_1428e7690(void* arg, unsigned char value);
extern "C" void FUN_140003110(void* ptr);
extern const void* const DAT_14309b3c0[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            FUN_1428e7690(this, false);
        }

        static void FUN_1428e7690(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// Umbra::ImpTomeCollection::~ImpTomeCollection
inline ImpTomeCollection::~ImpTomeCollection()
{
    f4m_1428a32d0::FUN_1428e7690(&m_result, m_ownsResult);
    m_ownsResult = false;
}

}

// src: PC_PDB_2019 0x1428a32d0
Umbra::ImpTomeCollection* FUN_1428a32d0(Umbra::ImpTomeCollection* obj, int flags)
{
    obj->~ImpTomeCollection();
    if (flags & 1)
        FUN_140003110(obj);
    return obj;
}
}   // namespace f4m_1428a32d0

// @f4 0x1428a3340
namespace f4m_1428a3340 {
extern void* DAT_14309b3d8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1428a3340(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_14309b3d8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1428a3340

// @f4 0x1428a3370
namespace f4m_1428a3370 {
extern void* DAT_14309b3d8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1428a3370(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_14309b3d8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1428a3370

// @f4 0x1428a33a0
namespace f4m_1428a33a0 {
extern void* DAT_14309b3c0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1428a33a0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_14309b3c0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1428a33a0

// @f4 0x1428a33d0
namespace f4m_1428a33d0 {
extern void* DAT_14309b3c0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1428a33d0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_14309b3c0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1428a33d0

// @f4 0x1428a3430
namespace f4m_1428a3430 {
struct Allocator;
struct AllocatorVTable {
    void* (*reserved)(Allocator*);
    void* (*allocate)(Allocator*, size_t, unsigned int);
};
struct Allocator {
    AllocatorVTable* vtable;
};

// Allocates size bytes plus a header, returns a 16-byte aligned pointer whose
// preceding word records the adjustment.
void* FUN_1428a3430(size_t size, Allocator* alloc)
{
    size_t total = size + 0x14;
    void* base;
    if (alloc)
        base = alloc->vtable->allocate(alloc, total, 0);
    else
        base = malloc(total);
    if (!base)
        return base;
    char* aligned = (char*)(((uintptr_t)base + 0x14) & ~(uintptr_t)0xF);
    *(unsigned int*)(aligned - 4) = (unsigned int)(aligned - (char*)base);
    return aligned;
}
}   // namespace f4m_1428a3430

// @f4 0x1428a3480
namespace f4m_1428a3480 {
struct Pool_1428a3480 {
    char pad00[8];
    void* block;   // 08
    size_t size;   // 10
    bool taken;    // 18
};

// Hands out the single block once, when it is large enough.
void* FUN_1428a3480(Pool_1428a3480* pool, size_t size)
{
    if (pool->taken) {
        return 0;
    }
    if (size > pool->size) {
        return 0;
    }
    pool->taken = true;
    return pool->block;
}
}   // namespace f4m_1428a3480

// @f4 0x1428a34a0
namespace f4m_1428a34a0 {
// FUN_1428a34a0: calls virtual function 1 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_1428a34a0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_1428a34a0 {
    uint64_t unk00;  // 00
    Inner_1428a34a0* inner;  // 08

    void FUN_1428a34a0();
};

void Object_1428a34a0::FUN_1428a34a0()
{
    inner->Unk01();
}
}   // namespace f4m_1428a34a0

// @f4 0x1428a34b0
namespace f4m_1428a34b0 {
// Always false (a trivial override).
bool FUN_1428a34b0()
{
    return false;
}
}   // namespace f4m_1428a34b0

// @f4 0x1428a34c0
namespace f4m_1428a34c0 {
struct SearchArray
{
    int* data;
    unsigned int offset;
};

// src: reasoned 0x1428a34c0
unsigned int FUN_1428a34c0(SearchArray* array, int key, int first, int last)
{
    int lo = first;
    int hi = last;
    int remaining = hi - lo;
    while (remaining > 0)
    {
        int mid = (lo + 1 + hi) / 2;
        if (key >= *(const int*)((uint8_t*)array->data + 4 * mid + array->offset))
            lo = mid;
        else
            hi = mid - 1;
        remaining = hi - lo;
    }
    return (unsigned int)lo;
}
}   // namespace f4m_1428a34c0

// @f4 0x1428a3520
namespace f4m_1428a3520 {
// A 3-component float vector.  src: reasoned name
struct Vector3 {
    float x;
    float y;
    float z;
};

int FUN_1428f6200(uint64_t a, void* b, void* c, float* values, void* d, uint64_t e);

// Compares two boxes and forwards the segment test with the aligned sizes.  src: reasoned name
int FUN_1428a3520(uint64_t size, void* arg2, void* arg3, const Vector3* upper, const Vector3* lower,
                  void* arg6, uint64_t otherSize)
{
    if (size == 0)
        size = 0;
    else
        size = (size + 7) & ~(uint64_t)7;

    if (otherSize == 0)
        otherSize = 0;
    else
        otherSize = (otherSize + 7) & ~(uint64_t)7;

    float values[6];
    values[0] = upper->x;
    values[1] = upper->y;
    values[2] = upper->z;
    values[3] = lower->x;
    values[4] = lower->y;
    values[5] = lower->z;

    if (!(lower->x >= upper->x) || !(lower->y >= upper->y) || !(lower->z >= upper->z))
        return 2;

    return FUN_1428f6200(size, arg2, arg3, values, arg6, otherSize);
}
}   // namespace f4m_1428a3520

// @f4 0x1428a35e0
namespace f4m_1428a35e0 {
struct Bounds_1428a35e0 {
    float minX, minY, minZ;
    float maxX, maxY, maxZ;
};

void FUN_1428f6200(void* a, void* b, void* c, Bounds_1428a35e0* bounds, void* d, void* e);

static void* Al(void* p) { if (!p) return 0; return (void*)(((uintptr_t)p + 7) & ~(uintptr_t)7); }
void FUN_1428a35e0(void* a, void* b, void* c, void* d, void* e)
{
    void* pa = Al(a);
    void* pe = Al(e);
    Bounds_1428a35e0 bounds;
    bounds.minX = 3.402823466e+38f;
    bounds.minY = 3.402823466e+38f;
    bounds.minZ = 3.402823466e+38f;
    bounds.maxX = -3.402823466e+38f;
    bounds.maxY = -3.402823466e+38f;
    bounds.maxZ = -3.402823466e+38f;
    FUN_1428f6200(pa, b, c, &bounds, d, pe);
}
}   // namespace f4m_1428a35e0

// @f4 0x1428a3670
namespace f4m_1428a3670 {
uint32_t FUN_1428e3bd0();

int FUN_1428a3670(const uint32_t* header, uint8_t checkHash)
{
    if (header == 0)
        return 1;

    uint32_t word = *header;
    if ((word & 0xFFFF0000) != 0xD6000000) {
        uint32_t swapped = ((word >> 8) & 0xFF) | ((word & 0xFF) << 8);
        return swapped == 0xD600 ? 5 : 2;
    }

    uint32_t low = word & 0xFFFF;
    if (low > 0x12)
        return 4;
    if (low < 0x12)
        return 3;
    if (((uintptr_t)header & 0xF) != 0)
        return 6;

    if (checkHash) {
        uint32_t stored = header[1];
        if (stored != 0xD15AB1ED) {
            if (FUN_1428e3bd0() != stored)
                return 2;
        }
    }
    return 0;
}
}   // namespace f4m_1428a3670

// @f4 0x1428a3780
namespace f4m_1428a3780 {
struct FUN_1428a3780_List
{
    uint8_t data[8];
};

void FUN_1428e7690(FUN_1428a3780_List* list, uint8_t value);

// Reasoned: flushes the pending value (0x30) into the list (0x38) and clears it.
struct FUN_1428a3780_Object
{
    void FUN_1428a3780();

    uint8_t            unk00[0x30];
    uint8_t            pending; // 0x30
    uint8_t            unk31[7];
    FUN_1428a3780_List list;    // 0x38
};

void FUN_1428a3780_Object::FUN_1428a3780()
{
    FUN_1428e7690(&list, pending);
    pending = 0;
}
}   // namespace f4m_1428a3780

// @f4 0x1428a37c0
namespace f4m_1428a37c0 {
// FUN_1428a37c0: clears a byte flag at offset 0x18.
// src: reasoned â€” immediate byte-zero store is a bool set to false.
struct Self1428a37c0 {
    void* f00; void* f08; void* f10;
    bool flag18;
};

void FUN_1428a37c0(Self1428a37c0* self) {
    self->flag18 = false;
}
}   // namespace f4m_1428a37c0

// @f4 0x1428a37d0
namespace f4m_1428a37d0 {
// FUN_1428a37d0: calls virtual function 2 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_1428a37d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_1428a37d0 {
    uint64_t unk00;  // 00
    Inner_1428a37d0* inner;  // 08

    void FUN_1428a37d0();
};

void Object_1428a37d0::FUN_1428a37d0()
{
    inner->Unk02();
}
}   // namespace f4m_1428a37d0

// @f4 0x1428a37e0
namespace f4m_1428a37e0 {
extern "C" {
    extern void FUN_1428f64d0(void* rcx);
}

extern "C" void FUN_1428a37e0(void* rcx)
{
    if (rcx == nullptr)
    {
        FUN_1428f64d0(rcx);
        return;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(rcx) + 7;
    addr &= ~0x7ULL;
    FUN_1428f64d0(reinterpret_cast<void*>(addr));
}
}   // namespace f4m_1428a37e0

// @f4 0x1428a3800
namespace f4m_1428a3800 {
// src: reasoned names for the collection's packed index ranges.
namespace Umbra
{
    struct TomeIndexData
    {
        // Unmodeled fields before the range table descriptor.
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        int tomeCount;
        struct RangeStartTable
        {
            uint32_t offset;

            int operator()(const TomeIndexData* owner, int index) const
            {
                const char* data = reinterpret_cast<const char*>(owner);
                return reinterpret_cast<const int*>(data + offset)[index];
            }
        };

        RangeStartTable rangeStarts;
    };

    struct AlignedTomeCollection
    {
        // Unmodeled fields before the index data pointer.
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        const TomeIndexData* indexData;
    };
}

// src: reasoned as a lookup from a collection-wide index to a tome and local index.
void FUN_1428a3800(const void* collectionStorage, int globalIndex, int* tomeIndex, int* localIndex)
{
    const uintptr_t alignmentMask = __alignof(void*) - 1;
    const Umbra::AlignedTomeCollection* collection = !collectionStorage
        ? nullptr
        : reinterpret_cast<const Umbra::AlignedTomeCollection*>(
              (reinterpret_cast<uintptr_t>(collectionStorage) + alignmentMask) & ~alignmentMask);
    const Umbra::TomeIndexData* data = collection->indexData;
    if (!data)
    {
        *tomeIndex = -1;
        *localIndex = -1;
        return;
    }

    const Umbra::TomeIndexData::RangeStartTable rangeStarts = data->rangeStarts;
    if (!rangeStarts.offset)
    {
        *tomeIndex = 0;
        *localIndex = globalIndex;
        return;
    }

    int first = 0;
    int last = data->tomeCount - 1;
    while (last - first > 0)
    {
        const int middle = (first + 1 + last) / 2;
        if (globalIndex >= rangeStarts(data, middle))
            first = middle;
        else
            last = middle - 1;
    }

    *tomeIndex = first;
    const int start = rangeStarts(data, first);
    const int end = rangeStarts(data, first + 1);
    *localIndex = globalIndex - start;
    if (*localIndex < 0 || *localIndex >= end - start)
    {
        *localIndex = -1;
        *tomeIndex = -1;
    }
}
}   // namespace f4m_1428a3800

// @f4 0x1428a3980
namespace f4m_1428a3980 {
// Offset from the start of the owning block to an array; zero means no array.
template <class T>
struct BlockOffset
{
    uint32_t offset;

    const T* Get(const void* block) const
    {
        return offset == 0 ? 0 : reinterpret_cast<const T*>(static_cast<const uint8_t*>(block) + offset);
    }
};

// Finds which group holds a value. Groups and values are stored as offsets from the start of
// the block; without a group table every value is its own group.
struct GroupedValueBlock
{
    uint8_t unk00[0x40];
    int32_t count;
    uint8_t unk44[0x8];
    BlockOffset<int32_t> groupStarts;
    BlockOffset<int32_t> values;

    int FindValue(int value) const
    {
        int valueCount = count;
        const int32_t* value0 = values.Get(this);
        for (int i = 0; i < valueCount; ++i)
        {
            if (*value0 == value)
                return i;
            ++value0;
        }
        return -1;
    }

    int FUN_1428a3980(int value) const;
};

int GroupedValueBlock::FUN_1428a3980(int value) const
{
    if (groupStarts.Get(this))
    {
        int groupCount = count;
        for (int group = 0; group < groupCount; ++group)
        {
            const int32_t* groupValues = values.Get(this) + groupStarts.Get(this)[group];
            int groupSize = groupStarts.Get(this)[group + 1] - groupStarts.Get(this)[group];
            for (int i = 0; i < groupSize; ++i)
            {
                if (groupValues[i] == value)
                    return group;
            }
        }
        return -1;
    }
    return FindValue(value);
}
}   // namespace f4m_1428a3980

// @f4 0x1428a3a90
namespace f4m_1428a3a90 {
// src: reasoned names for the collection's packed index ranges.
namespace Umbra
{
    struct TomeIndexData
    {
        // Unmodeled fields before the range table descriptor.
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        int tomeCount;
        struct RangeStartTable
        {
            uint32_t offset;

            int operator()(const TomeIndexData* owner, int index) const
            {
                const char* data = reinterpret_cast<const char*>(owner);
                return reinterpret_cast<const int*>(data + offset)[index];
            }
        };

        RangeStartTable clusterRangeStarts;
        RangeStartTable portalRangeStarts;
    };

    struct AlignedTomeCollection
    {
        // Unmodeled fields before the index data pointer.
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        const TomeIndexData* indexData;
    };
}

// src: reasoned as a lookup from a collection-wide portal index to a tome and local index.
void FUN_1428a3a90(const void* collectionStorage, int portalIndex, int* tomeIndex, int* localIndex)
{
    const uintptr_t alignmentMask = __alignof(void*) - 1;
    const Umbra::AlignedTomeCollection* collection = !collectionStorage
        ? nullptr
        : reinterpret_cast<const Umbra::AlignedTomeCollection*>(
              (reinterpret_cast<uintptr_t>(collectionStorage) + alignmentMask) & ~alignmentMask);
    const Umbra::TomeIndexData* data = collection->indexData;
    if (!data)
    {
        *tomeIndex = -1;
        *localIndex = -1;
        return;
    }

    const Umbra::TomeIndexData::RangeStartTable rangeStarts = data->portalRangeStarts;
    if (!rangeStarts.offset)
    {
        *tomeIndex = 0;
        *localIndex = portalIndex;
        return;
    }

    int first = 0;
    int last = data->tomeCount - 1;
    while (last - first > 0)
    {
        const int middle = (first + 1 + last) / 2;
        if (portalIndex >= rangeStarts(data, middle))
            first = middle;
        else
            last = middle - 1;
    }

    *tomeIndex = first;
    const int start = rangeStarts(data, first);
    const int end = rangeStarts(data, first + 1);
    *localIndex = portalIndex - start;
    if (*localIndex < 0 || *localIndex >= end - start)
    {
        *localIndex = -1;
        *tomeIndex = -1;
    }
}
}   // namespace f4m_1428a3a90

// @f4 0x1428a3b80
namespace f4m_1428a3b80 {
namespace Umbra
{
static inline uint32_t* upgradeLegacyTome(uint32_t* buffer)
{
    if (buffer)
    {
        uint32_t header = buffer[0];
        if ((header & 0xFFFF0000u) == 0xD6000000u)
        {
            uint32_t version = header & 0xFFFFu;
            if (version < 0x12u)
            {
                // Q14: legacy version dispatch branches keep the unsigned version compare un-narrowed (matches out-of-line copy at 0x1428a56f0)
                if (version == 0x11u)
                    return 0;
                if (version == 0x10u)
                    return 0;
                return 0;
            }
        }
    }
    return buffer;
}

// src: reasoned (Umbra TomeLoader endian-swap, size check and legacy upgrade helper called by loadFromStream at 0x1428a5140, ordered before freeTome at 0x1428a3c60)
uint32_t* fixupTome(uint32_t* buffer, size_t size, void* allocator)
{
    (void)allocator;

    if (buffer)
    {
        uint32_t header = buffer[0];
        if ((header & 0xFFFF0000u) != 0xD6000000u &&
            (((header & 0xFFu) << 8) | ((header >> 8) & 0xFFu)) == 0xD600u)
        {
            uint32_t* words = buffer;
            for (size_t count = size >> 2; count != 0; --count)
            {
                uint32_t highBytes = (words[0] >> 16) | (words[0] & 0xFF0000u);
                uint32_t lowBytes = (words[0] << 16) | (words[0] & 0xFF00u);
                *words++ = (highBytes >> 8) | (lowBytes << 8);
            }
        }
    }

    uint32_t header = buffer[0];
    if (header != 0xBAADC0DEu && static_cast<int>(header & 0xFFFFu) > 1 && buffer[2] > size)
        return 0;

    uint32_t* upgraded = upgradeLegacyTome(buffer);
    return upgraded ? upgraded : buffer;
}
}
}   // namespace f4m_1428a3b80

// @f4 0x1428a3c60
namespace f4m_1428a3c60 {
extern "C" void* DAT_142c17af8;

extern "C" void FUN_1428a3c60(void* self, void* allocator)
{
    if (self == nullptr) {
        return;
    }
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) - 4);
    void* base = reinterpret_cast<uint8_t*>(self) - offset;
    if (allocator != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(allocator);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[2])(allocator, base);
        return;
    }
    reinterpret_cast<void(*)(void*)>(DAT_142c17af8)(base);
}
}   // namespace f4m_1428a3c60

// @f4 0x1428a3c90
namespace f4m_1428a3c90 {
// Returns base + the offset at the start of the record, or null when the offset is 0.
char* FUN_1428a3c90(const uint32_t* record, char* base)
{
    uint32_t offset = *record;
    if (!offset) {
        return 0;
    }
    return base + offset;
}
}   // namespace f4m_1428a3c90

// @f4 0x1428a3ca0
namespace f4m_1428a3ca0 {
// Returns base + the offset at the start of the record, or null when the offset is 0.
char* FUN_1428a3ca0(const uint32_t* record, char* base)
{
    uint32_t offset = *record;
    if (!offset) {
        return 0;
    }
    return base + offset;
}
}   // namespace f4m_1428a3ca0

// @f4 0x1428a3cb0
namespace f4m_1428a3cb0 {
struct Self1428a3cb0 {
    
    unsigned int value;
};

// src: reasoned - widens the dword field and adds the argument
unsigned long long FUN_1428a3cb0(Self1428a3cb0* self, unsigned long long other)
{
    return self->value + other;
}
}   // namespace f4m_1428a3cb0

// @f4 0x1428a3cc0
namespace f4m_1428a3cc0 {
void* FUN_1428a3cc0(void* self) {
    return self;
}
}   // namespace f4m_1428a3cc0

// @f4 0x1428a3cd0
namespace f4m_1428a3cd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1428a3cd0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1428a3cd0

// @f4 0x1428a3ce0
namespace f4m_1428a3ce0 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void FUN_1428a3ce0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->u14;
	apArg1->u4 = apThis->u18;
	apArg1->u8 = apThis->u1c;
	apArg2->u0 = apThis->u20;
	apArg2->u4 = apThis->u24;
	unsigned int v0 = apThis->u28;
	apArg2->u8 = v0;
}
}   // namespace f4m_1428a3ce0

// @f4 0x1428a3d10
namespace f4m_1428a3d10 {
namespace Umbra
{
class Vector3
{
 public:
    float x;
    float y;
    float z;
};

class ImpTome
{
 public:
    const Vector3& getTreeMin() const
    {
        return m_treeMin;
    }

    const Vector3& getTreeMax() const
    {
        return m_treeMax;
    }

 private:
    unsigned char m_header[0x14];
    Vector3 m_treeMin;
    Vector3 m_treeMax;
};

class ImpTomeCollection
{
 public:
    const ImpTome* getTome() const
    {
        return m_tome;
    }

 private:
    unsigned char m_header[0x40];
    const ImpTome* m_tome;
};

class TomeCollection
{
 public:
    void getBounds(Vector3& mn, Vector3& mx) const;

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a3d10 (Umbra::TomeCollection::getBounds)
void TomeCollection::getBounds(Vector3& mn, Vector3& mx) const
{
    const ImpTomeCollection* imp = this ? (const ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7) : 0;
    if (imp->getTome())
    {
        mn = imp->getTome()->getTreeMin();
        mx = imp->getTome()->getTreeMax();
    }
}
}
}   // namespace f4m_1428a3d10

// @f4 0x1428a3d60
namespace f4m_1428a3d60 {
struct Object
{
    uint32_t unk00;
    uint32_t unk04;
};

uint32_t FUN_1428a3d60(Object* self)
{
    return self->unk04;
}
}   // namespace f4m_1428a3d60

// @f4 0x1428a3d70
namespace f4m_1428a3d70 {
struct OffsetTable_1428a3d70 {
    uint64_t unk00[17];
    uint32_t tableOffset;
    uint32_t unk8c;
    int32_t index;
};

struct TableOffset_1428a3d70 {
    uint32_t value;
};

int FUN_1428a3d70(OffsetTable_1428a3d70* t)
{
    TableOffset_1428a3d70 offset = { t->tableOffset };
    return offset.value == 0 ? offset.value : ((int*)((char*)t + offset.value))[t->index];
}
}   // namespace f4m_1428a3d70

// @f4 0x1428a3d90
namespace f4m_1428a3d90 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x88];
	unsigned int u88;
	char pad8c[0x4];
	unsigned int u90;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};



Arg1* FUN_1428a3d90(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u88;
	apArg1->p0 = apThis;
	apArg1->uc = 4;
	apArg1->u8 = v0;
	apArg1->u10 = apThis->u90 + 1;
	return apArg1;
}
}   // namespace f4m_1428a3d90

// @f4 0x1428a3dc0
namespace f4m_1428a3dc0 {
namespace Umbra
{
    class Vector3
    {
    public:
        Vector3()
        {
            v[0] = v[1] = v[2] = 0.0f;
        }

        float v[3];
    };

    class AABB
    {
    public:
        AABB(const Vector3& mn, const Vector3& mx)
        {
            m_mn = mn;
            m_mx = mx;
        }

        Vector3 m_mn;
        Vector3 m_mx;
    };

    class PackedAABB
    {
    public:
        uint16_t m_min[3];
        uint16_t m_max[3];

        void FUN_1428a55a0(const AABB& aabb, Vector3& outMin, Vector3& outMax) const;
    };

    class Cluster
    {
    public:
        uint32_t m_unk00;
        uint32_t m_unk04;
        PackedAABB m_bounds;
    };

    class ImpTome
    {
    public:
        uint32_t m_magic;
        uint32_t m_unk04;
        uint32_t m_size;
        uint32_t m_unk0c;
        uint32_t m_flags;
        Vector3 m_boundsMin;
        Vector3 m_boundsMax;
        uint32_t m_unk2c;
        uint32_t m_unk30;
        uint32_t m_unk34;
        uint32_t m_unk38;
        uint32_t m_unk3c;
        uint32_t m_objectCount;
        uint32_t m_objectBoundsOffset;
        uint32_t m_objectsOffset;
        uint32_t m_unk4c;
        uint32_t m_objectUserIDsOffset;
        uint32_t m_packedBits;
        uint32_t m_unk58;
        uint32_t m_unk5c;
        uint32_t m_unk60;
        uint32_t m_unk64;
        uint32_t m_gateCount;
        uint32_t m_gateUserIDsOffset;
        uint32_t m_unk70;
        uint32_t m_unk74;
        uint32_t m_unk78;
        uint32_t m_clusterCount;
        uint32_t m_clustersOffset;

        // src: reasoned (Umbra::ImpTome::getClusterBounds; sits in alphabetical order between TomeCollection::getBounds 0x1428a3d10 and Tome::getClusterCount 0x1428a3e80, wrapped by Tome::getClusterBounds at 0x1428a3e60)
        void getClusterBounds(Vector3& outMin, Vector3& outMax, int index) const;
    };

    void ImpTome::getClusterBounds(Vector3& outMin, Vector3& outMax, int index) const
    {
        const Cluster* clusters =
            reinterpret_cast<const Cluster*>(reinterpret_cast<const uint8_t*>(this) + m_clustersOffset);
        Cluster cluster = clusters[index];
        cluster.m_bounds.FUN_1428a55a0(AABB(m_boundsMin, m_boundsMax), outMin, outMax);
    }
}
}   // namespace f4m_1428a3dc0

// @f4 0x1428a3fd0
namespace f4m_1428a3fd0 {
struct Object_1428a3fd0;
uint32_t FUN_1428a4310(Object_1428a3fd0* object);

// A description of the object's elements.
struct Desc_1428a3fd0
{
    Object_1428a3fd0* owner;  // 0x00
    uint32_t          count;  // 0x08
    uint32_t          stride; // 0x0c
    uint32_t          size;   // 0x10
};

struct Object_1428a3fd0
{
    Desc_1428a3fd0 FUN_1428a3fd0();

    uint8_t  unk00[0x84];
    uint32_t count; // 0x84
};

Desc_1428a3fd0 Object_1428a3fd0::FUN_1428a3fd0()
{
    uint32_t size = FUN_1428a4310(this);
    Desc_1428a3fd0 desc = { this, count, 0x10, size };
    return desc;
}
}   // namespace f4m_1428a3fd0
