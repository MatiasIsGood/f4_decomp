// src/f4staging/f4blk_141980000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141988090
namespace f4m_141988090 {
// src: PC_PDB_2019 0x141988090

// A mirrored skeleton: the parent index of every bone is one table lookup.
class hkaMirroredSkeleton
{
public:
    uint8_t m_reserved[0x28];

private:
    const short* m_parentIndices;

    int getBoneParent(int bone) const;
};

// src: PC_PDB_2019 0x141988090
int hkaMirroredSkeleton::getBoneParent(int bone) const
{
    return m_parentIndices[bone];
}
}   // namespace f4m_141988090

// @f4 0x1419880b0
namespace f4m_1419880b0 {
// Havok's g_vectorfConstants[HK_QUADREAL_1] (the table itself is not in the shared symbol map).
extern const hkQuadFloat32 DAT_143828480;

// src: PC_PDB_2019 (class name and member)
class hkaMirroredSkeleton : public hkReferencedObject {
private:
    void canonicalize(hkQuaternionf& qInOut, float tolerance, const hkQuaternionf* const cardinals, int n);
};

// src: PC_PDB_2019 0x1419880b0
void hkaMirroredSkeleton::canonicalize(hkQuaternionf& qInOut, float tolerance, const hkQuaternionf* const cardinals, int n)
{
    hkSimdFloat32 tol;
    tol.setFromFloat(tolerance);
    for (int i = 0; i < n; i++) {
        hkSimdFloat32 dot;
        dot.setAbs(cardinals[i].m_vec.dot<4>(qInOut.m_vec));
        if (dot.isGreaterEqual(hkSimdFloat32::convert(DAT_143828480) - tol)) {
            qInOut = cardinals[i];
            return;
        }
    }
}
}   // namespace f4m_1419880b0

// @f4 0x141988130
namespace f4m_141988130 {
struct hkQsTransformf_141988130
{
    __m128 m10;
    __m128 m0;
    __m128 m20;
    hkQsTransformf_141988130& operator=(const hkQsTransformf_141988130& rhs_) { m10 = rhs_.m10; m0 = rhs_.m0; m20 = rhs_.m20; return *this; }
};

void FUN_141988130(hkQsTransformf_141988130* qInOut, const short* bonePairMap, int numBones)
{
    if (numBones > 0)
    {
        int i = 0;
        do
        {
            int j = bonePairMap[i];
            if (j >= 0 && j < i)
            {
                hkQsTransformf_141988130 tmp = qInOut[i];
                qInOut[i] = qInOut[j];
                qInOut[j] = tmp;
            }
            ++i;
        } while (i < numBones);
    }
}
}   // namespace f4m_141988130

// @f4 0x1419881d0
namespace f4m_1419881d0 {
// src: PC_PDB_2019 0x1419881d0  
struct FUN_1419881d0
{
    uint8_t pad0[0x30];   // 0x00
    int value;                // 0x30
    int get() const;
};

int FUN_1419881d0::get() const
{
    return value;
}
}   // namespace f4m_1419881d0

// @f4 0x1419881e0
namespace f4m_1419881e0 {
// src: PC_PDB_2019 0x1419881e0  hkaMirroredSkeleton const* hkaAnimation::DataChunk::getPtr<hkaMirroredSkeleton>() const
struct FUN_1419881e0
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_1419881e0::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1419881e0

// @f4 0x1419881f0
namespace f4m_1419881f0 {
extern DWORD DAT_145b02960;

void FUN_1414ae960(void* target, int index, int value);

void FUN_1419881f0(int value, int index)
{
    void* tls = TlsGetValue(DAT_145b02960);
    FUN_1414ae960(*(void**)((char*)tls + 0x58), index * 2, value);
}
}   // namespace f4m_1419881f0

// @f4 0x141988230
namespace f4m_141988230 {
// FUN_141988230: hkAlignedAllocate<hkQuaternionf> — allocate storage for an array of quaternions.
extern "C"
{
    extern int DAT_145b02960;
    void* FUN_1414ae960(void* router, int size, int alignment);
}
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int index);

void* FUN_141988230(int alignment, int numberOfObjects, int cl)
{
    int index = DAT_145b02960;
    void* tls = TlsGetValue(index);
    void* router = *((void**)tls + 11);
    int size = numberOfObjects * 16;
    return FUN_1414ae960(router, size, alignment);
}
}   // namespace f4m_141988230

// @f4 0x141988270
namespace f4m_141988270 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_141988270(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141988270

// @f4 0x1419882a0
namespace f4m_1419882a0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_1419882a0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1419882a0

// @f4 0x141988340
namespace f4m_141988340 {
// src: PC_PDB_2019 0x141988340
// hkStringMap<char const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<char const*, hkContainerHeapAllocator>;
}   // namespace f4m_141988340

// @f4 0x141988360
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141988360 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Grows the buffer to exactly n elements if it is smaller.  src: reasoned
    HK_FORCE_INLINE void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
        }
    }
    // Grows the buffer to at least n elements, doubling when it can.  src: reasoned
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }
    // Resizes the array and sets the new elements to fill.  src: reasoned
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        reserve(n);
        const int numNew = n - m_size;
        T* p = m_data + m_size;
        for (int i = 0; i < numNew; i++) {
            p[i] = fill;
        }
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};
// A transform stored as translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    long m_memSizeAndRefCount;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    const char* m_stringAndFlag;
};
class hkaBone;

// The bones and float slots of a character.  src: PC_PDB_2019 (class name, field names and types of 0x141988360)
class hkaSkeleton : public hkReferencedObject {
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;                                  // +10
    hkArray<short> m_parentIndices;                      // +18
    hkArray<hkaBone> m_bones;                            // +28
    hkArray<hkQsTransformf> m_referencePose;             // +38
    hkArray<float> m_referenceFloats;                    // +48
    hkArray<hkStringPtr> m_floatSlots;                   // +58
    hkArray<LocalFrameOnBone> m_localFrames;             // +68
    hkArray<Partition> m_partitions;                     // +78
};

// A pose of a skeleton, in local and model space.  src: PC_PDB_2019 (class name, field names and types of 0x141988360)
class hkaPose {
public:
    hkaPose(const hkaSkeleton* skeleton);

    const hkaSkeleton* m_skeleton;                 // +00
    hkArray<hkQsTransformf> m_localPose;           // +08
    hkArray<hkQsTransformf> m_modelPose;           // +18
    hkArray<unsigned int> m_boneFlags;             // +28
    hkBool m_modelInSync;                          // +38
    hkBool m_localInSync;                          // +39
    hkArray<float> m_floatSlotValues;              // +40
};

// Makes room for every bone and float slot of the skeleton; the float values start at zero.
// src: PC_PDB_2019 0x141988360
hkaPose::hkaPose(const hkaSkeleton* skeleton) : m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false)
{
    const int numBones = m_skeleton->m_bones.getSize();
    const int numBonesRoundedUp = (numBones + 3) & ~3;
    m_modelPose.reserveExactly(numBonesRoundedUp);
    m_localPose.reserveExactly(numBonesRoundedUp);
    m_boneFlags.reserveExactly(numBonesRoundedUp);
    m_modelPose.setSize(numBones);
    m_localPose.setSize(numBones);
    m_boneFlags.setSize(numBones);

    const int numFloatSlots = m_skeleton->m_floatSlots.getSize();
    m_floatSlotValues.reserveExactly((numFloatSlots + 3) & ~3);
    m_floatSlotValues.setSize(numFloatSlots, 0.0f);
}
}   // namespace f4m_141988360
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1419885c0
namespace f4m_1419885c0 {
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

void FUN_1419885c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419885c0

// @f4 0x141988610
namespace f4m_141988610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141986d50(void* self);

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

hkObj* target_141988610(hkObj* self, uint32_t flags) {
    FUN_141986d50(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141988610

// @f4 0x141988670
namespace f4m_141988670 {
// src: placeholder name FUN_141988670 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141988670 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141988670(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141988670::FUN_141988670(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 4);
    return hkResult(0);
}
}   // namespace f4m_141988670

// @f4 0x1419886c0
namespace f4m_1419886c0 {
struct HashSlot_1419886c0
{
    uint32_t value;
};

struct HashTable_1419886c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1419886c0* slot, void* key, HashTable_1419886c0* table, int capacity, int mode);

HashSlot_1419886c0* FUN_1419886c0(HashTable_1419886c0* table, HashSlot_1419886c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        FUN_1414d7140(slot, key, table, capacity, 0x30);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419886c0

// @f4 0x141988730
namespace f4m_141988730 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

struct hkStringMapOperations
{
};

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    hkResult get(hkUlong key, hkUlong* out) const;

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

template<typename V, typename Allocator>
class hkStringMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141988730
    hkResult get(const char* key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

typedef const char* ConstCharPtr;

template hkResult hkStringMap<ConstCharPtr, hkContainerHeapAllocator>::get(const char* key, ConstCharPtr* out) const;
}   // namespace f4m_141988730

// @f4 0x1419887a0
namespace f4m_1419887a0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};



// src: PC_PDB_2019 0x1419887a0
template <>
hkResult hkArray<unsigned int, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(unsigned int));
    return HK_SUCCESS;
}
}   // namespace f4m_1419887a0

// @f4 0x1419887f0
namespace f4m_1419887f0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf { public: hkVector4f m_vec; };
class hkQsTransformf { public: hkVector4f m_translation; hkQuaternionf m_rotation; hkVector4f m_scale; };
// src: PC_PDB_2019 0x1419887f0
template <>
hkResult hkArray<hkQsTransformf, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(hkQsTransformf));
    return HK_SUCCESS;
}
}   // namespace f4m_1419887f0

// @f4 0x141988850
namespace f4m_141988850 {
// src: PC_PDB_2019 0x141988850
extern const __m128 DAT_143828650, DAT_143828480;
template<class T> struct hkRefPtr { T* ptr; hkRefPtr() : ptr(0) {} };
template<class T> struct hkArray { T* data; int size,capacity; hkArray() : data(0),size(0),capacity(0x80000000) {} };
struct hkQsTransformf {
    __m128 translation,rotation,scale;
    void setIdentity() { translation=_mm_setzero_ps(); rotation=DAT_143828650; scale=DAT_143828480; }
};
class hkaSkeleton;
class hkaSkeletonMapperData {
public:
    struct PartitionMappingRange;
    struct SimpleMapping;
    struct ChainMapping;
    hkRefPtr<const hkaSkeleton> skeletonA,skeletonB;
    hkArray<short> partitionMap;
    hkArray<PartitionMappingRange> simpleMappingPartitionRanges,chainMappingPartitionRanges;
    hkArray<SimpleMapping> simpleMappings;
    hkArray<ChainMapping> chainMappings;
    hkArray<short> unmappedBones;
    hkQsTransformf extractedMotionMapping;
    bool keepUnmappedLocal;
    int mappingType;
    hkaSkeletonMapperData();
};
hkaSkeletonMapperData::hkaSkeletonMapperData() : keepUnmappedLocal(true) {
    extractedMotionMapping.setIdentity();
}
}   // namespace f4m_141988850

// @f4 0x1419888f0
namespace f4m_1419888f0 {
// src: PC_PDB_2019 0x1419888f0  hkaSkeletonMapperData::hkaSkeletonMapperData(hkFinishLoadedObjectFlag f)
struct FUN_1419888f0
{
    FUN_1419888f0();
};

FUN_1419888f0::FUN_1419888f0()
{
}
}   // namespace f4m_1419888f0

// @f4 0x141988c50
namespace f4m_141988c50 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 DAT_14382a4d0;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void FUN_141988c50(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141988c50

// @f4 0x141988cb0
namespace f4m_141988cb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141988cb0)

struct hkMemoryAllocator_141988cb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141988cb0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141988cb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141988cb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141988cb0<Elem_141988cb0>;
}   // namespace f4m_141988cb0

// @f4 0x141988d10
namespace f4m_141988d10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141988d10)

struct hkMemoryAllocator_141988d10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141988d10 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141988d10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141988d10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141988d10<Elem_141988d10>;
}   // namespace f4m_141988d10

// @f4 0x141988da0
namespace f4m_141988da0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        void* unk48;
        void* unk50;
        void* unk58;
        void* unk60;
        void* unk68;
    };
};

// src: PC_PDB_2019 0x141988da0
template <>
void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkaSkeletonMapperData::ChainMapping>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141988da0

// @f4 0x141988e00
namespace f4m_141988e00 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141988e00(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141988e00

// @f4 0x141988e60
namespace f4m_141988e60 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141988e60)

struct hkMemoryAllocator_141988e60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141988e60 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_141988e60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141988e60& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141988e60<Elem_141988e60>;
}   // namespace f4m_141988e60

// @f4 0x141988ef0
namespace f4m_141988ef0 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 DAT_14382a4d0;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void FUN_141988ef0(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141988ef0

// @f4 0x141988f50
namespace f4m_141988f50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141988f50)

struct hkMemoryAllocator_141988f50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141988f50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141988f50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141988f50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141988f50<Elem_141988f50>;
}   // namespace f4m_141988f50

// @f4 0x141988fb0
namespace f4m_141988fb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141988fb0)

struct hkMemoryAllocator_141988fb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141988fb0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141988fb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141988fb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141988fb0<Elem_141988fb0>;
}   // namespace f4m_141988fb0
