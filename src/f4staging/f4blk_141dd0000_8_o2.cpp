// src/f4staging/f4blk_141dd0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "havok_base.h"
#include <new>

// @f4 0x141dd8240
namespace f4m_141dd8240 {
extern void FUN_14174cba0(uint64_t, uint64_t);
extern void FUN_14174ceb0(uint64_t);
extern void FUN_141dd8290(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141dd8240(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t buffer28 [24];

  FUN_14174cba0((uint64_t)(buffer28), (uint64_t)(argument3));
  FUN_141dd8290((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)&buffer28[16]), (uint64_t)(0));
  FUN_14174ceb0((uint64_t)(buffer28));
  return argument2;
}
}   // namespace f4m_141dd8240

// @f4 0x141dd8290
namespace f4m_141dd8290 {
// src: PC_PDB_2019 0x141dd8290 (hknpWorldSnapshot::save)

class hkStreamWriter;
class hkClass;
class hkVtableClassRegistry;

// src: Havok (hkBuiltinTypeRegistry; getVtableClassRegistry is virtual slot 6)
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual void* getTypeInfoRegistry() = 0;
    virtual void* getClassNameRegistry() = 0;
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

extern hkBuiltinTypeRegistry* DAT_145b02b90;   // hkSingleton<hkBuiltinTypeRegistry>::s_instance
extern const hkClass DAT_146576230;            // hknpWorldSnapshotClass

namespace hkSerializeUtil
{
    struct SaveOptions : public hkFlags<int, int>
    {
    };
}

// src: Havok (hkPackfileWriter::AddObjectListener)
class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    };
};

namespace hkSerializeUtil
{
    hkResult __cdecl saveTagfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
                                 hkPackfileWriter::AddObjectListener* listener, SaveOptions options);
}

// src: Havok (hkArray storage: data, size, capacity and flags)
struct ConverterArray
{
    ConverterArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    void* m_data;               // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

extern const void* const DAT_142e45830[];   // `anonymous namespace'::ObjectConverter::`vftable'
void FUN_141dd8ac0(void* converter);          // `anonymous namespace'::ObjectConverter::~ObjectConverter

// src: PC_PDB_2019 (`anonymous namespace'::ObjectConverter in hknpWorldSnapshot.cpp; its vtable and
// destructor live in an anonymous namespace, so they are reached through their addresses)
struct ObjectConverter
{
    ObjectConverter(hkVtableClassRegistry* registry)
        : m_vftable(DAT_142e45830), m_memSizeAndRefCount(0xFFFF0001), m_registry(registry)
    {
    }
    ~ObjectConverter() { FUN_141dd8ac0(this); }

    hkPackfileWriter::AddObjectListener* asListener() { return reinterpret_cast<hkPackfileWriter::AddObjectListener*>(this); }

    const void* const* m_vftable;            // 00
    hkUint32 m_memSizeAndRefCount;           // 08
    ConverterArray m_objects;                // 10
    ConverterArray m_classes;                // 20
    hkVtableClassRegistry* m_registry;       // 30
};

class hknpWorldSnapshot : public hkReferencedObject
{
public:
    hkResult save(hkStreamWriter* writer, hkSerializeUtil::SaveOptions options) const throw();
};

hkResult hknpWorldSnapshot::save(hkStreamWriter* writer, hkSerializeUtil::SaveOptions options) const throw()
{
    ObjectConverter converter(DAT_145b02b90->getVtableClassRegistry());
    return hkSerializeUtil::saveTagfile(this, DAT_146576230, writer, converter.asListener(), options);
}
}   // namespace f4m_141dd8290

// @f4 0x141dd86e0
namespace f4m_141dd86e0 {
// Set when Havok reference counting is active; the game's addReference/removeReference test it first.
extern bool DAT_14382a1de;

// src: PC_PDB_2019 (hknpShape)
class hknpShape : public hkReferencedObject
{
public:
    virtual void Unk04();
    virtual int calcSize() const;   // slot 5

    // The game's hkReferencedObject::addReference/removeReference, which also test the global switch above
    // (the shared header has the SDK form without it). The reference count is the low half of the word at +8.
    static __forceinline long changeCount(volatile long* countAndSize, long delta)
    {
        long oldValue;
        long newValue;
        do
        {
            oldValue = *countAndSize;
            newValue = ((oldValue + delta) ^ oldValue) & 0xffff ^ oldValue;
        } while (_InterlockedCompareExchange(countAndSize, newValue, oldValue) != oldValue);
        return newValue;
    }

    __forceinline long* countWord() const
    {
        return reinterpret_cast<long*>(reinterpret_cast<char*>(const_cast<hknpShape*>(this)) + 8);
    }

    __forceinline void addShapeReference() const
    {
        if (DAT_14382a1de && getMemorySizeAndFlags() != 0)
            changeCount(countWord(), 1);
    }

    __forceinline void removeShapeReference() const
    {
        if (DAT_14382a1de && getMemorySizeAndFlags() != 0)
        {
            if ((short)changeCount(countWord(), -1) == 0)
                deleteThisReferencedObject();
        }
    }

    unsigned short m_flags;         // 10
};

// src: PC_PDB_2019 (hknpBody, the fields used here)
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
        FORCE_NARROW_PHASE_PPU = 1
    };

    hkTransformf m_transform;               // 00
    unsigned int m_flags;                   // 40
    unsigned int m_collisionFilterInfo;     // 44
    const hknpShape* m_shape;               // 48
    __m128i m_aabb;                         // 50 hkAabb16
    unsigned int m_id;                      // 60
    unsigned int m_nextAttachedBodyId;      // 64
    unsigned int m_motionId;                // 68
    unsigned int m_broadPhaseId;            // 6c
    unsigned short m_materialId;            // 70
    unsigned char m_qualityId;              // 72
    unsigned char m_timAngle;               // 73
    unsigned short m_maxTimDistance;        // 74
    unsigned short m_maxContactDistance;    // 76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 78
    hkHalf m_radiusOfComCenteredBoundingSphere;                // 7c
    unsigned char m_spuFlags;               // 7e
    unsigned char m_shapeSizeDiv16;         // 7f
    unsigned long long m_motionToBodyRotation;   // 80 hkPackedUnitVector<4>
    unsigned long long m_userData;          // 88
};

namespace
{
    // src: PC_PDB_2019 0x141dd86e0 (Havok/Physics/Physics/Extensions/WorldSnapshot/hknpWorldSnapshot.cpp)
    // Copies the state of a snapshot body onto a live body.
    void synchronizeBody(const hknpBody& sourceBody, hknpBody& destBody)
    {
        destBody.m_flags |= sourceBody.m_flags & 0xfffffff0;
        destBody.m_transform = sourceBody.m_transform;
        _mm_store_si128(&destBody.m_aabb, _mm_castps_si128(_mm_load_ps((const float*)&sourceBody.m_aabb)));
        destBody.m_collisionFilterInfo = sourceBody.m_collisionFilterInfo;
        destBody.m_qualityId = sourceBody.m_qualityId;
        destBody.m_radiusOfComCenteredBoundingSphere = sourceBody.m_radiusOfComCenteredBoundingSphere;
        destBody.m_maxTimDistance = sourceBody.m_maxTimDistance;
        destBody.m_timAngle = sourceBody.m_timAngle;
        destBody.m_maxContactDistance = sourceBody.m_maxContactDistance;
        destBody.m_motionToBodyRotation = sourceBody.m_motionToBodyRotation;
        destBody.m_userData = sourceBody.m_userData;
        const hknpShape* oldShape = destBody.m_shape;
        const hknpShape* shape = sourceBody.m_shape;
        destBody.m_shape = shape;
        if (shape)
        {
            shape->addShapeReference();
            int shapeSize = shape->calcSize();
            destBody.m_shapeSizeDiv16 = (unsigned char)(shapeSize >> 4);
            if (shapeSize > 0x800 || (shape->m_flags & 0x400))
                destBody.m_spuFlags |= hknpBody::FORCE_NARROW_PHASE_PPU;
        }
        else
        {
            destBody.m_shapeSizeDiv16 = 0;
        }
        if (oldShape)
            oldShape->removeShapeReference();
        destBody.m_materialId = sourceBody.m_materialId;
    }
}
}   // namespace f4m_141dd86e0

// @f4 0x141dd8890
namespace f4m_141dd8890 {
void FUN_141dd8890(uint64_t *argument1,int argument2,uint64_t *argument3)
{
  int64_t value1;

  value1 = (int64_t)argument2;
  if (0 < argument2) {
    do {
      *argument1 = *argument3;
      argument1[1] = argument3[1];
      value1 = value1 + -1;
      argument1 = argument1 + 2;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_141dd8890

// @f4 0x141dd88c0
namespace f4m_141dd88c0 {
struct VectorBlock
{
    __m128 vectors[9];
};

void FUN_141dd88c0(VectorBlock* destination, int count, const VectorBlock* source)
{
    for (int i = 0; i < count; ++i)
        hkString::memCpy16<sizeof(VectorBlock)>(&destination[i], source);
}
}   // namespace f4m_141dd88c0

// @f4 0x141dd8900
namespace f4m_141dd8900 {
void FUN_141dd8900(__m128* dst, int n, const __m128* src)
{
    for (int i = 0; i < n; ++i) {
        int m = 8;
        const __m128* s = src;
        __m128* d = dst + i * 8;
        do { --m; *d++ = *s++; } while (m > 0);
    }
}
}   // namespace f4m_141dd8900

// @f4 0x141dd8940
namespace f4m_141dd8940 {
// Empty stub: returns immediately without touching any state.
void FUN_141dd8940() {
}
}   // namespace f4m_141dd8940

// @f4 0x141dd8950
namespace f4m_141dd8950 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141dd8950(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141dd8950

// @f4 0x141dd8970
namespace f4m_141dd8970 {
// src: PC_PDB_2019 0x141dd8970  hkArray<hknpBody,hkContainerHeapAllocator>::hkArray<hknpBody,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct FUN_141dd8970
{
    FUN_141dd8970();
};

FUN_141dd8970::FUN_141dd8970()
{
}
}   // namespace f4m_141dd8970

// @f4 0x141dd8980
namespace f4m_141dd8980 {
// src: PC_PDB_2019 0x141dd8980  hkArrayBase<hknpBody>::hkArrayBase<hknpBody>(hkFinishLoadedObjectFlag f)
struct FUN_141dd8980
{
    FUN_141dd8980();
};

FUN_141dd8980::FUN_141dd8980()
{
}
}   // namespace f4m_141dd8980

// @f4 0x141dd8990
namespace f4m_141dd8990 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141dd8990(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141dd8990

// @f4 0x141dd89b0
namespace f4m_141dd89b0 {
// src: PC_PDB_2019 0x141dd89b0  hkArrayBase<hknpMotion>::hkArrayBase<hknpMotion>(hkFinishLoadedObjectFlag f)
struct FUN_141dd89b0
{
    FUN_141dd89b0();
};

FUN_141dd89b0::FUN_141dd89b0()
{
}
}   // namespace f4m_141dd89b0

// @f4 0x141dd89c0
namespace f4m_141dd89c0 {
// src: PC_PDB_2019 0x141dd89c0  hkArrayBase<hknpMotion>::hkArrayBase<hknpMotion>(hkFinishLoadedObjectFlag f)
struct FUN_141dd89c0
{
    FUN_141dd89c0();
};

FUN_141dd89c0::FUN_141dd89c0()
{
}
}   // namespace f4m_141dd89c0

// @f4 0x141dd89d0
namespace f4m_141dd89d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e457d8[];

Object* FUN_141dd89d0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e457d8;
    return apArg1;
}
}   // namespace f4m_141dd89d0

// @f4 0x141dd89f0
namespace f4m_141dd89f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
};

extern unsigned char DAT_142e45830[];

Object* FUN_141dd89f0(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e45830;
    (&apArg1->m1c)[0] = 0x80000000;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m30 = apArg2;
    return apArg1;
}
}   // namespace f4m_141dd89f0

// @f4 0x141dd8a30
namespace f4m_141dd8a30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_141dd8a30(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_141dd8a30

// @f4 0x141dd8a40
namespace f4m_141dd8a40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141dd8a40)

struct hkMemoryAllocator_141dd8a40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141dd8a40 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141dd8a40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141dd8a40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141dd8a40<Elem_141dd8a40>;
}   // namespace f4m_141dd8a40

// @f4 0x141dd8ac0
namespace f4m_141dd8ac0 {
extern unsigned char DAT_142e45830[];
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_14382a4d0[];
void FUN_1414ba040(void*, int, int);

struct Object
{
    void* vfptr;
    uint8_t pad8[0x8];
    hkReferencedObject** m10;
    int m18;
    int m1c;
    void* m20;
    int m28;
    int m2c;
};

void FUN_141dd8ac0(Object* apArg1)
{
    int i = 0;
    int count = 0;
    hkReferencedObject* ref;

    apArg1->vfptr = DAT_142e45830;
    FUN_1414ba040(apArg1->m20, apArg1->m28, 8);

    count = 0;
    if (apArg1->m18 > count)
    {
        int index = 0;
        while (true)
        {
            ref = *(hkReferencedObject**)((uint8_t*)apArg1->m10 + (uint64_t)index * 0x10 + 8);
            ref->removeReference();
            index = index + 1;
            count = count + 1;
            if (count >= apArg1->m18)
                break;
        }
    }

    int count2 = apArg1->m2c;
    (&apArg1->m28)[0] = 0;
    if (count2 >= 0)
    {
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)DAT_14382a4d0;
        allocator->bufFree(apArg1->m20, (count2 & 0x3fffffff) * 8);
    }
    (&apArg1->m20)[0] = 0;
    (&apArg1->m2c)[0] = 0x80000000;

    count2 = apArg1->m1c;
    (&apArg1->m18)[0] = 0;
    if (count2 >= 0)
    {
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)DAT_14382a4d0;
        allocator->bufFree(apArg1->m10, (count2 & 0x3fffffff) * 16);
    }
    (&apArg1->m10)[0] = 0;
    (&apArg1->m1c)[0] = 0x80000000;

    apArg1->vfptr = DAT_142c4a7c0;
}
}   // namespace f4m_141dd8ac0

// @f4 0x141dd8be0
namespace f4m_141dd8be0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141dd8be0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141dd8be0

// @f4 0x141dd8c10
namespace f4m_141dd8c10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141dd8c10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141dd8c10

// @f4 0x141dd8c40
namespace f4m_141dd8c40 {
// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// The listener's refcount header carries the recorded allocation size.
struct ListenerStorage
{
    unsigned char padding[0x0a];
    unsigned short m_memSizeAndExternalCount;
};

struct hkPackfileWriter
{
    struct AddObjectListener
    {
        static void operator delete(void* p, unsigned __int64 nbytes); // src: PC_PDB_2019 0x141dd8c40
    };
};

extern unsigned DAT_145b02960; // hkMemoryRouter::s_memoryRouter.m_slotID
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

void hkPackfileWriter::AddObjectListener::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned __int64 size = nbytes;
    unsigned short storedSize = ((ListenerStorage*)p)->m_memSizeAndExternalCount;
    if (storedSize != (unsigned short)0xffff)
        size = storedSize;

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    router->m_heap->blockFree(p, (unsigned int)size);
}
}   // namespace f4m_141dd8c40

// @f4 0x141dd8c90
namespace f4m_141dd8c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141dd8c90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dd8c90

// @f4 0x141dd8ce0
namespace f4m_141dd8ce0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141dd8ce0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dd8ce0

// @f4 0x141dd8da0
namespace f4m_141dd8da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141dd8da0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dd8da0

// @f4 0x141dd8e00
namespace f4m_141dd8e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;

// Per-thread block allocator interface.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* memory, uint32_t size);
};

// Per-thread state; the allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    BlockAllocator* allocator;  // 0x58
};

// Converter object whose allocation size is recorded at 0x0a (0xffff means the default 0x38 bytes).
struct ObjectConverter
{
    void* vtable;
    uint16_t unknown08;
    uint16_t allocSize;  // 0x0a

    ObjectConverter* FUN_141dd8e00(uint32_t flags);
};

void FUN_141dd8ac0(ObjectConverter* converter);

// Deleting destructor: destroys the converter and returns it to the thread's allocator.
ObjectConverter* ObjectConverter::FUN_141dd8e00(uint32_t flags)
{
    FUN_141dd8ac0(this);
    if (flags & 1)
    {
        uint32_t size = allocSize == 0xFFFF ? 0x38 : allocSize;
        ThreadState* state = static_cast<ThreadState*>(TlsGetValue(DAT_145b02960));
        state->allocator->Free(this, size);
    }
    return this;
}
}   // namespace f4m_141dd8e00

// @f4 0x141dd8e60
namespace f4m_141dd8e60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141dd7e40(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141dd8e60(hkObj* self, uint32_t flags) {
    FUN_141dd7e40(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x150 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dd8e60

// @f4 0x141dd8ec0
namespace f4m_141dd8ec0 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141dd8ec0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141dd8ec0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141dd8ec0

// @f4 0x141dd8f20
namespace f4m_141dd8f20 {
// src: Havok (hkArrayBase<T>::_pushBack(alloc, t): grows the array when full (hkArrayUtil::_reserveMore, FUN_1414d7200)
// and copies t to the end.

class hkMemoryAllocator;

// src: Havok (hkArrayUtil::_reserveMore)
void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element141dd8f20
{
    Element141dd8f20& operator=(const Element141dd8f20& other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }

    void* first;    // 00
    void* second;   // 08
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141dd8f20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
            FUN_1414d7200(alloc, this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class hkArrayBase141dd8f20<Element141dd8f20>;
}   // namespace f4m_141dd8f20

// @f4 0x141dd8f80
namespace f4m_141dd8f80 {
struct Elem_141dd8f80 {
    __m128 q[9];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct hkArray_141dd8f80 {
    Elem_141dd8f80* data;
    int size;
    int capacityAndFlags;

    void FUN_141dd8f80(void* allocator, const Elem_141dd8f80* value);
};

void FUN_1414d7200(void* allocator, void* array, int elemSize);

void hkArray_141dd8f80::FUN_141dd8f80(void* allocator, const Elem_141dd8f80* value) {
    if (size == (capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, this, 0x90);
    char* dst = (char*)data + (int64_t)size * sizeof(Elem_141dd8f80);
    const __m128* src = value->q;
    int n = 9;
    do {
        *(__m128*)(dst + ((char*)src - (char*)value)) = *src;
        ++src;
        --n;
    } while (n > 0);
    ++size;
}
}   // namespace f4m_141dd8f80
