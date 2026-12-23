// src/f4staging/f4blk_141f80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141f81050
namespace f4m_141f81050 {
class Shared_141f81050
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

class Allocator_141f81050
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

struct Array_141f81050
{
    Shared_141f81050** data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c

    void FUN_141f81050(Allocator_141f81050* allocator);
};

void Array_141f81050::FUN_141f81050(Allocator_141f81050* allocator)
{
    Shared_141f81050** base = data;
    int n = size;
    for (int i = n - 1; i >= 0; --i)
    {
        Shared_141f81050** pp = &base[i];
        Shared_141f81050* p = *pp;
        if (p)
            p->Release();
        *pp = 0;
    }
    size = 0;
    if (capacityAndFlags >= 0)
        allocator->BufFree(data, (capacityAndFlags & 0x3fffffff) * 8);
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f81050

// @f4 0x141f81120
namespace f4m_141f81120 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hclClothData : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hclClothData>>::clear()
{
    hkRefPtr<hclClothData>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hclClothData>();
    }
    m_size = 0;
}
}   // namespace f4m_141f81120

// @f4 0x141f811d0
namespace f4m_141f811d0 {
// The same machine code as hkArrayBase<hkRefPtr<hknpAction>>::clear(void) (0x1414d6ba0); the declarations below are named after that copy's types.

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hknpAction : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_141f811d0();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::FUN_141f811d0()
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
}
}   // namespace f4m_141f811d0

// @f4 0x141f81280
namespace f4m_141f81280 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1414d61b0_141f81280 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1414d61b0_141f81280 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1414d61b0_141f81280 DAT_14382a4d0;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1414d61b0_141f81280 {
    RefCountedObject_1414d61b0_141f81280** data;
    int32_t size;
    int32_t capacity;
};

void FUN_141f81280(PointerArray_1414d61b0_141f81280* array)
{
    RefCountedObject_1414d61b0_141f81280** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1414d61b0_141f81280*& slot = items[i];
        RefCountedObject_1414d61b0_141f81280* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        Allocator_1414d61b0_141f81280* allocator = &DAT_14382a4d0;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace f4m_141f81280

// @f4 0x141f81350
namespace f4m_141f81350 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1414d61b0_141f81350 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1414d61b0_141f81350 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1414d61b0_141f81350 DAT_14382a4d0;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1414d61b0_141f81350 {
    RefCountedObject_1414d61b0_141f81350** data;
    int32_t size;
    int32_t capacity;
};

void FUN_141f81350(PointerArray_1414d61b0_141f81350* array)
{
    RefCountedObject_1414d61b0_141f81350** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1414d61b0_141f81350*& slot = items[i];
        RefCountedObject_1414d61b0_141f81350* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        Allocator_1414d61b0_141f81350* allocator = &DAT_14382a4d0;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace f4m_141f81350

// @f4 0x141f81470
namespace f4m_141f81470 {
// The class vtable.  src: RTTI (??_7hclCompressibleLinkConstraintSet@@6B@)
extern "C" void* DAT_142e87628[];

// The base constraint-set constructor.  src: traced callee
extern "C" void FUN_141f78270(void* self, uint32_t uSize);

// The compressible link constraint set.  src: RTTI (hclCompressibleLinkConstraintSet)
struct hclCompressibleLinkConstraintSet {
    void* m_pVTable;              // +0x00
    uint8_t m_pad08[0x18];
    void* m_pField20;             // +0x20
    uint32_t m_uField28;          // +0x28
    volatile uint32_t m_uField2c; // +0x2c
};

// Initialises the constraint set.  src: RTTI (hclCompressibleLinkConstraintSet)
hclCompressibleLinkConstraintSet* FUN_141f81470(hclCompressibleLinkConstraintSet* self)
{
    FUN_141f78270(self, 0x14);
    self->m_pVTable = DAT_142e87628;
    self->m_uField2c = 0x80000000;
    self->m_pField20 = 0;
    self->m_uField28 = 0;
    return self;
}
}   // namespace f4m_141f81470

// @f4 0x141f814b0
namespace f4m_141f814b0 {
unsigned char* FUN_141f814b0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f814b0

// @f4 0x141f814c0
namespace f4m_141f814c0 {
class hclCompressibleLinkConstraintSet;

unsigned int FUN_141f814c0(const hclCompressibleLinkConstraintSet*)
{
    return 0x1u;
}
}   // namespace f4m_141f814c0

// @f4 0x141f815c0
namespace f4m_141f815c0 {
class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

// Link member names: the class reflection strings in the executable.
class hclCompressibleLinkConstraintSet
{
public:
    struct Link
    {
        hkUint16 particleA;
        hkUint16 particleB;
        hkReal restLength;
        hkReal compressionLength;
        hkReal stiffness;
    };
};

// src: PC_PDB_2019 0x141f815c0
void solveCompressibleLinkBatch(int batchSize, hkVector4f* positions,
    const hclSimClothData::ParticleData* datas, const void* linkData,
    const hkSimdFloat32& constraintStiffness)
{
    if (batchSize <= 0)
        return;

    const hclCompressibleLinkConstraintSet::Link* link =
        static_cast<const hclCompressibleLinkConstraintSet::Link*>(linkData);
    const __m128 zero = _mm_setzero_ps();
    __int64 remaining = batchSize;  // Q14: Match the 64-bit countdown.
    do
    {
        unsigned int particleA = link->particleA;
        unsigned int particleB = link->particleB;
        __m128 positionB = positions[particleB].m_quad;
        __m128 massB = _mm_load_ss(&datas[particleB].m_invMass);  // Q14: Load B before its broadcast.
        __m128 positionA = positions[particleA].m_quad;
        __m128 invMassA = _mm_set1_ps(datas[particleA].m_invMass);
        __m128 invMassB = _mm_shuffle_ps(massB, massB, 0);  // Q14: Broadcast B after A to match register allocation.
        __m128 stiffness = _mm_set1_ps(link->stiffness);

        __m128 direction = _mm_sub_ps(positionB, positionA);
        __m128 squared = _mm_mul_ps(direction, direction);
        __m128 lengthSquared = _mm_add_ps(
            _mm_add_ps(_mm_shuffle_ps(squared, squared, 0x55), _mm_shuffle_ps(squared, squared, 0)),
            _mm_shuffle_ps(squared, squared, 0xaa));
        __m128 inverseLength =
            _mm_andnot_ps(_mm_cmple_ps(lengthSquared, zero), _mm_rsqrt_ps(lengthSquared));
        direction = _mm_mul_ps(direction, inverseLength);
        __m128 length = _mm_mul_ps(inverseLength, lengthSquared);

        __m128 compressionLength = _mm_set1_ps(link->compressionLength);
        __m128 restLength = _mm_set1_ps(link->restLength);
        bool tooShort = _mm_ucomilt_ss(length, compressionLength) != 0;
        if (_mm_ucomigt_ss(length, restLength) != 0 || tooShort)
        {
            __m128 targetLength;
            if (!tooShort)  // Q14: Keep the original branch order.
                targetLength = restLength;
            else
                targetLength = compressionLength;

            __m128 impulse = _mm_mul_ps(_mm_sub_ps(length, targetLength), stiffness);
            impulse = _mm_mul_ps(impulse, constraintStiffness.m_real);
            impulse = _mm_mul_ps(impulse, direction);
            __m128 impulseA = _mm_mul_ps(impulse, invMassA);
            __m128 impulseB = _mm_mul_ps(impulse, invMassB);
            positions[particleA].m_quad = _mm_add_ps(positionA, impulseA);
            positions[particleB].m_quad = _mm_sub_ps(positions[particleB].m_quad, impulseB);
        }
        ++link;
    } while (--remaining != 0);
}
}   // namespace f4m_141f815c0

// @f4 0x141f81780
namespace f4m_141f81780 {
extern void* DAT_142e879c8[]; // the class vtable (hcl link constraint set)

void FUN_141f78270(void* object, int type); // base constructor

// A Havok hkArray header: data, size, capacity with the 'not owned' bit.
struct hkArray_141f81780
{
    void*    data;     // 0x00
    int32_t  size;     // 0x08
    uint32_t capacity; // 0x0c

    void InitCapacityFirst()
    {
        capacity = 0x80000000;
        data = NULL;
        size = 0;
    }

    void Init()
    {
        data = NULL;
        size = 0;
        capacity = 0x80000000;
    }
};

// src: RTTI (Havok cloth link constraint set)
struct ConstraintSet_141f81780
{
    ConstraintSet_141f81780* FUN_141f81780(); // constructor

    void**       vtable; // 0x00
    uint8_t      unk08[0x18];
    hkArray_141f81780   links;  // 0x20
    hkArray_141f81780   extra;  // 0x30
};

ConstraintSet_141f81780* ConstraintSet_141f81780::FUN_141f81780()
{
    FUN_141f78270(this, 0x15);
    vtable = DAT_142e879c8;
    links.InitCapacityFirst();
    extra.Init();
    return this;
}
}   // namespace f4m_141f81780

// @f4 0x141f817d0
namespace f4m_141f817d0 {
unsigned char* FUN_141f817d0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f817d0

// @f4 0x141f817e0
namespace f4m_141f817e0 {
class hclCompressibleLinkConstraintSetMx;

unsigned int FUN_141f817e0(const hclCompressibleLinkConstraintSetMx*)
{
    return 1u;
}
}   // namespace f4m_141f817e0

// @f4 0x141f817f0
namespace f4m_141f817f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    static hkSimdFloat32 fromFloat(float x) {
        hkSimdFloat32 r;
        r.m_real = _mm_set1_ps(x);
        return r;
    }
};

struct hkMonitorStream {
    struct TimerCommand {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }
};

template <class T>
struct hclMxBatchReaderCpu {};

class hclClothInstance;

class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositionsData;
};

class hclCompressibleLinkConstraintSetMx {
public:
    struct Batch {};

    virtual ~hclCompressibleLinkConstraintSetMx();
    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class BatchReader>
    void _solveBatches(hkVector4f* particlePositions, const hkSimdFloat32& stiffness) const;
    void _solveSingles(hkVector4f* particlePositions, const hkSimdFloat32& stiffness) const;
};

// src: PC_PDB_2019 0x141f817f0
void hclCompressibleLinkConstraintSetMx::apply(
    hclSimClothInstance* simClothInstance,
    hclClothInstance const* clothInstance,
    int index,
    float constraintStiffness,
    bool preserveVelocity) const
{
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositionsData;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* cmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            cmd->m_commandAndMonitor = "TtCompressible Links MX";
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(cmd + 1);
        }

        _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, hkSimdFloat32::fromFloat(constraintStiffness));
        _solveSingles(positions, hkSimdFloat32::fromFloat(constraintStiffness));

        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* cmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            cmd->m_commandAndMonitor = DAT_142c630d0;
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }
}
}   // namespace f4m_141f817f0
