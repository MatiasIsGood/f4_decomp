// src/f4staging/f4blk_141a80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89060
namespace f4m_141a89060 {
struct hkReferencedObject_141a89060 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a89060 {
    const hkReferencedObject_141a89060* m_pntr;
    ~hkRefPtr_141a89060() {
        const hkReferencedObject_141a89060* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141a89060 {
    hkRefPtr_141a89060* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141a89060
void hkArrayBase_141a89060::clear() {
    hkRefPtr_141a89060* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a89060();
    }
    m_size = 0;
}
}   // namespace f4m_141a89060

// @f4 0x141a89110
namespace f4m_141a89110 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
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

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxMesh
{
public:
    class UserChannelInfo;
};

class hkxMesh::UserChannelInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a89110
template <>
void hkArray<hkRefPtr<hkxMesh::UserChannelInfo>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkxMesh::UserChannelInfo>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a89110

// @f4 0x141a891e0
namespace f4m_141a891e0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

static inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return DAT_14382a4d0; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkxMeshSection : public hkReferencedObject
{
};

struct hkRefPtr_hkxMeshSection
{
    hkxMeshSection* m_pntr;
    ~hkRefPtr_hkxMeshSection() throw()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
};

struct hkArray_141a891e0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_141a891e0();

    hkRefPtr_hkxMeshSection* m_data;    // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void hkArray_141a891e0::FUN_141a891e0()
{
    hkRefPtr_hkxMeshSection* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr_hkxMeshSection();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * 8);
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a891e0

// @f4 0x141a89350
namespace f4m_141a89350 {
// src: PC_PDB_2019 0x141a89350

// The heap allocator singleton the array helpers are handed.
extern char DAT_14382a4d0;

void FUN_141a88d60(void* array, void* allocator, int i, const void* elements, int numElems);

void FUN_141a89350(void* array, int i, const void* elements, int numElems)
{
    FUN_141a88d60(array, &DAT_14382a4d0, i, elements, numElems);
}
}   // namespace f4m_141a89350

// @f4 0x141a89370
namespace f4m_141a89370 {
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator DAT_14382a4d0;
void FUN_141a88d80(void* a_array, hkContainerHeapAllocator* a_allocator, int a_index, void* a_elements, int a_count);

class hkVector4f {
  __m128 m_quad;
};

// src: PC_PDB_2019 0x141a89370
struct hkArray_141a89370 {
  void insertAt(int i, hkVector4f const* a, int numElems);
};

void hkArray_141a89370::insertAt(int i, hkVector4f const* a, int numElems)
{
  FUN_141a88d80(this, &DAT_14382a4d0, i, (void*)a, numElems);
}
}   // namespace f4m_141a89370

// @f4 0x141a89390
namespace f4m_141a89390 {
// FUN_141a89390: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141a89390(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141a89390(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141a89390(const uint64_t& t);
}   // namespace f4m_141a89390

// @f4 0x141a894c0
namespace f4m_141a894c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dff228;

void FUN_141a894c0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dff228;
    }
}
}   // namespace f4m_141a894c0

// @f4 0x141a894e0
namespace f4m_141a894e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141a894e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a894e0

// @f4 0x141a894f0
namespace f4m_141a894f0 {
extern unsigned char DAT_142dff228[];

void* FUN_141a894f0()
{
    return DAT_142dff228;
}
}   // namespace f4m_141a894f0

// @f4 0x141a89500
namespace f4m_141a89500 {
// src: PC_PDB_2019 0x141a89500  static void* hkxAttributeHolder::operator new(unsigned __int64, void* p)
void* FUN_141a89500(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a89500

// @f4 0x141a89510
namespace f4m_141a89510 {
extern unsigned char DAT_145b0ba80[];

void* FUN_141a89510()
{
    return DAT_145b0ba80;
}
}   // namespace f4m_141a89510

// @f4 0x141a89520
namespace f4m_141a89520 {
void FUN_141a89520()
{
}
}   // namespace f4m_141a89520

// @f4 0x141a89530
namespace f4m_141a89530 {
extern unsigned char DAT_145b0bad0[];

void* FUN_141a89530()
{
    return DAT_145b0bad0;
}
}   // namespace f4m_141a89530

// @f4 0x141a89540
namespace f4m_141a89540 {
extern unsigned char DAT_145b0bb20[];

void* FUN_141a89540()
{
    return DAT_145b0bb20;
}
}   // namespace f4m_141a89540

// @f4 0x141a89550
namespace f4m_141a89550 {
// The reflection cleanup callback frees a loaded hknpConstraint object.
// The scalar deleting destructor is reached as a tail call with flag 0
// (deallocate only), matching the original's last-millisecond jump.

extern "C" void* FUN_1414cf4a0(void* p, unsigned int flags);

// src: PC_PDB_2019 0x141a89550
void* cleanupLoadedObjecthknpConstraint(void* p)
{
    return FUN_1414cf4a0(p, 0);
}
}   // namespace f4m_141a89550

// @f4 0x141a89560
namespace f4m_141a89560 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141a89560(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141a89560

// @f4 0x141a89580
namespace f4m_141a89580 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141a89580(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141a89580

// @f4 0x141a89790
namespace f4m_141a89790 {
// src: PC_PDB_2019 0x141a89790
// hkbPosePredictionUtils::predictWorldFromModel

extern "C" unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Per-thread entry of the Havok memory system.
class hkMemoryRouter
{
public:
    static hkMemoryRouter* GetInstance()
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    void* m_stack[10];          // 0x00, 0x50 bytes
    void* m_temp;               // 0x50
    void* m_heap;               // 0x58
};

struct __declspec(align(16)) hkVector4f
{
    float x, y, z, w;
};

struct __declspec(align(16)) hkQuaternionf
{
    float x, y, z, w;
};

class __declspec(align(16)) hkQsTransformf
{
    hkVector4f m_translation;       // 0x00
    hkQuaternionf m_rotation;       // 0x10
    hkVector4f m_scale;             // 0x20
};

class hkbBehaviorGraph;

class hkbCharacter
{
public:
    unsigned char m_state[0x80];            // 0x00, the character's setup
    hkbBehaviorGraph* m_behaviorGraph;      // 0x80
};

class hkbContext
{
public:
    unsigned char m_state[0x60];
};

struct hkbGeneratorOutput
{
    void* m_buffer;             // 0x00
    bool m_allocated;           // 0x08
};

// Header of the buffer a generator output points at: the transform of the
// current frame sits at a byte offset stamped into the header.
struct hkbGeneratorOutputBuffer
{
    unsigned char m_data[0x14];
    short m_transformOffset;    // 0x14
};

extern "C" void FUN_141720530(hkbContext* context, hkbCharacter* character, void* physics, void* attachments);
extern "C" void FUN_14187d7e0(hkbGeneratorOutput* output);
extern "C" void FUN_14173c880(hkbBehaviorGraph* graph, const hkbContext& context, hkbGeneratorOutput& output, bool a, float timeOffset, bool b);
extern "C" void FUN_1417205b0(hkbContext* context);
extern "C" void FUN_1414aea50(void* allocator, void* p);

class hkbPosePredictionUtils
{
public:
    static void predictWorldFromModel(const hkbCharacter& character, float timeOffset, hkQsTransformf& predictedWorldFromModel);
};

void hkbPosePredictionUtils::predictWorldFromModel(const hkbCharacter& character, float timeOffset,
                                                   hkQsTransformf& predictedWorldFromModel)
{
    hkbContext tmpContext;
    hkbGeneratorOutput output;

    FUN_141720530(&tmpContext, const_cast<hkbCharacter*>(&character), 0, 0);
    FUN_14187d7e0(&output);

    FUN_14173c880(character.m_behaviorGraph, tmpContext, output, false, timeOffset, false);

    const hkbGeneratorOutputBuffer* buffer = static_cast<const hkbGeneratorOutputBuffer*>(output.m_buffer);
    const unsigned char* base = reinterpret_cast<const unsigned char*>(buffer);
    predictedWorldFromModel = *reinterpret_cast<const hkQsTransformf*>(base + buffer->m_transformOffset);

    if (output.m_allocated)
        FUN_1414aea50(hkMemoryRouter::GetInstance()->m_heap, const_cast<hkbGeneratorOutputBuffer*>(buffer));

    FUN_1417205b0(&tmpContext);
}
}   // namespace f4m_141a89790

// @f4 0x141a89860
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141a89860 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

class hkbCharacter;

class hkbPosePredictionUtils {
public:
  static void predictWorldFromModel(const hkbCharacter &character, hkReal timeOffset,
                                    hkQsTransformf &predictedWorldFromModel);
  static void predictWorldFromModelError(const hkbCharacter &character, hkReal timeOffset,
                                         const hkQsTransformf &desiredTransform,
                                         const hkQsTransformf &modelSpaceOffset,
                                         hkQsTransformf &predictedError,
                                         hkQsTransformf *predictedWorldFromModelOut);
};

// src: PC_PDB_2019 0x141a89860
void hkbPosePredictionUtils::predictWorldFromModelError(const hkbCharacter &character, hkReal timeOffset,
                                                        const hkQsTransformf &desiredTransform,
                                                        const hkQsTransformf &modelSpaceOffset,
                                                        hkQsTransformf &predictedError,
                                                        hkQsTransformf *predictedWorldFromModelOut) {
  if (!predictedWorldFromModelOut) {
    predictWorldFromModel(character, timeOffset, predictedError);
    predictedError.setMulInverseMul(predictedError, desiredTransform);
    predictedError.setMulMulInverse(predictedError, modelSpaceOffset);
  } else {
    predictWorldFromModel(character, timeOffset, *predictedWorldFromModelOut);
    predictedError.setMulInverseMul(*predictedWorldFromModelOut, desiredTransform);
    predictedError.setMulMulInverse(predictedError, modelSpaceOffset);
  }
}
}   // namespace f4m_141a89860
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141a89e00
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141a89e00 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern "C" const hkFloat32 DAT_142c48d60; // 1.0f

class hkbCharacter;

class hkbPosePredictionUtils
{
public:
    static void predictWorldFromModelError(const hkbCharacter& character, float time,
                                          const hkQsTransformf& worldFromModel,
                                          const hkQsTransformf& targetWorldFromModel, hkQsTransformf& errorOut,
                                          hkQsTransformf* predictedWorldFromModel);
    static void predictWorldFromModelIncrementalError(const hkbCharacter& character, float time, float fraction,
                                                     const hkQsTransformf& worldFromModel,
                                                     const hkQsTransformf& targetWorldFromModel, hkQsTransformf& errorOut,
                                                     hkQsTransformf* predictedWorldFromModel);
};

// src: PC_PDB_2019 0x141a89e00
void hkbPosePredictionUtils::predictWorldFromModelIncrementalError(
    const hkbCharacter& character, float time, float fraction, const hkQsTransformf& worldFromModel,
    const hkQsTransformf& targetWorldFromModel, hkQsTransformf& errorOut, hkQsTransformf* predictedWorldFromModel)
{
    errorOut.setIdentity();
    if (fraction > 0.0f)
    {
        predictWorldFromModelError(character, time, worldFromModel, targetWorldFromModel, errorOut,
                                   predictedWorldFromModel);
        if (!(fraction >= DAT_142c48d60))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            const hkSimdFloat32 identityWeight =
                hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32::fromFloat(fraction);
            const hkSimdFloat32 weight = hkSimdFloat32::convert(_mm_set1_ps(fraction));
            hkVector4f scaleIdentity, rotationIdentity, scale;
            scaleIdentity.set(identityWeight, identityWeight, identityWeight, zero);
            hkQuadFloat32 translationWeight = _mm_set1_ps(fraction);
            scale.m_quad = _mm_mul_ps(weight.m_real, errorOut.m_scale.m_quad);
            translationWeight = _mm_mul_ps(translationWeight, errorOut.m_translation.m_quad);
            scale.m_quad = _mm_add_ps(scale.m_quad, scaleIdentity.m_quad);
            errorOut.m_scale = scale;
            errorOut.m_translation.m_quad = translationWeight;
            rotationIdentity.set(zero, zero, zero, identityWeight);
            const float signedFraction = errorOut.m_rotation.m_vec(3) < 0.0f ? -fraction : fraction;
            const hkSimdFloat32 rotationWeight = hkSimdFloat32::convert(_mm_set1_ps(signedFraction));
            errorOut.m_rotation.m_vec.setAddMul(rotationIdentity, errorOut.m_rotation.m_vec, rotationWeight);
            errorOut.m_rotation.normalize();
        }
    }
    else
    {
        errorOut.setIdentity();
    }
}
}   // namespace f4m_141a89e00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141a89f80
namespace f4m_141a89f80 {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t DAT_142dd02f8[];

void FUN_141a89f80(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd02f8);
  }
  return;
}
}   // namespace f4m_141a89f80

// @f4 0x141a89fb0
namespace f4m_141a89fb0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141a89fb0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a89fb0

// @f4 0x141a89fc0
namespace f4m_141a89fc0 {
extern unsigned char DAT_142dd02f8[];

void* FUN_141a89fc0()
{
    return DAT_142dd02f8;
}
}   // namespace f4m_141a89fc0

// @f4 0x141a89fd0
namespace f4m_141a89fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142dd02f8[];

Object* FUN_141a89fd0(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142dd02f8;
    return apArg1;
}
}   // namespace f4m_141a89fd0

// @f4 0x141a89ff0
namespace f4m_141a89ff0 {
// src: PC_PDB_2019 0x141a89ff0  static void* hkbBoneWeightArray::operator new(unsigned __int64, void* p)
void* FUN_141a89ff0(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a89ff0
