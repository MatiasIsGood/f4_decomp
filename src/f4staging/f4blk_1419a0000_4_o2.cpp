// src/f4staging/f4blk_1419a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x1419a4050
namespace f4m_1419a4050 {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

// src: PC_PDB_2019 0x1419a4050
hkArray<hkbStateMachine::ActiveTransitionInfo> &
copyActiveTransitionInfos(hkArray<hkbStateMachine::ActiveTransitionInfo> &dst,
                          const hkArray<hkbStateMachine::ActiveTransitionInfo> &src) {
  dst = src;
  return dst;
}
}   // namespace f4m_1419a4050

// @f4 0x1419a41c0
#pragma push_macro("s_alloc")
namespace f4m_1419a41c0 {
extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0

namespace hkbStateMachine { struct DelayedTransitionInfo { unsigned int m_data[6]; }; }

typedef hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> Arr;

// src: PC_PDB_2019 0x1419a41c0
Arr& FUN_1419a41c0(Arr* self, Arr const& a)
{
	*self = a;
	return *self;
}
}   // namespace f4m_1419a41c0
#pragma pop_macro("s_alloc")

// @f4 0x1419a42e0
namespace f4m_1419a42e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419a3df0(void* self);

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

hkObj* target_1419a42e0(hkObj* self, uint32_t flags) {
    FUN_1419a3df0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419a42e0

// @f4 0x1419a4410
namespace f4m_1419a4410 {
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

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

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
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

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

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1419a4410
template <>
hkArrayBase<unsigned char>& hkArrayBase<unsigned char>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<unsigned char>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<unsigned char>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<unsigned char>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_1419a4410

// @f4 0x1419a44b0
namespace f4m_1419a44b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkbStateMachine {
public:
    struct ActiveTransitionInfo {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        ~ActiveTransitionInfo();
    };
};

// src: PC_PDB_2019 0x1419a44b0
template <>
hkArrayBase<hkbStateMachine::ActiveTransitionInfo>&
hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbStateMachine::ActiveTransitionInfo>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbStateMachine::ActiveTransitionInfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1419a44b0

// @f4 0x1419a4610
namespace f4m_1419a4610 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkbStateMachine {
public:
    struct DelayedTransitionInfo {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0c;
        uint32_t unk10;
        uint32_t unk14;
    };
};

// src: PC_PDB_2019 0x1419a4610
template <>
hkArrayBase<hkbStateMachine::DelayedTransitionInfo>&
hkArrayBase<hkbStateMachine::DelayedTransitionInfo>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbStateMachine::DelayedTransitionInfo>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbStateMachine::DelayedTransitionInfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1419a4610

// @f4 0x1419a47e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419a47e0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

struct hkaSkeletonMapperData { enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING }; };
struct hkaSkeletonMapperUtils {
    struct ExtractedMotionParams {
        enum ExtractedMotionMode { SKELETON_BOUNDS, MOTION_BONE, MANUAL };
        hkEnum<ExtractedMotionMode,int> m_mode;
        int m_extractedMotionBoneA, m_extractedMotionBoneB;
        float m_extractedMotionFactorA, m_extractedMotionFactorB;
        static void getPoseMinMax(const hkQsTransformf*, int, hkVector4f&, hkVector4f&);
        void computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType, const hkQsTransformf*, int,
            const hkQsTransformf*, int, hkQsTransformf&, hkQsTransformf&);
    };
};

// src: PC_PDB_2019 0x1419a47e0
void hkaSkeletonMapperUtils::ExtractedMotionParams::computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType type,
    const hkQsTransformf* poseAMS, int numBonesA, const hkQsTransformf* poseBMS, int numBonesB,
    hkQsTransformf& aMotionOut, hkQsTransformf& bMotionOut) {
    aMotionOut.setIdentity();
    bMotionOut.setIdentity();
    hkSimdFloat32 scaleAB = hkSimdFloat32::fromFloat(m_extractedMotionFactorB / m_extractedMotionFactorA);
    hkSimdFloat32 scaleBA = hkSimdFloat32::fromFloat(m_extractedMotionFactorA / m_extractedMotionFactorB);
    if (m_mode == SKELETON_BOUNDS) {
        hkVector4f aMin, aMax, bMin, bMax;
        getPoseMinMax(poseAMS, numBonesA, aMin, aMax);
        getPoseMinMax(poseBMS, numBonesB, bMin, bMax);
        aMax.sub(aMin);
        bMax.sub(bMin);
        hkSimdFloat32 lengthA = aMax.length<3>();
        hkSimdFloat32 lengthB = bMax.length<3>();
        hkVector4f av, bv, ab;
        hkSimdFloat32 ratioBA;
        av.setAll(lengthA);
        bv.setAll(lengthB);
        ab.setDiv(bv, av);
        ab.mul(scaleAB);
        ratioBA.setDiv(lengthA, lengthB);
        aMotionOut.m_scale = ab;
        ratioBA.mul(scaleBA);
        bMotionOut.m_scale.setAll(ratioBA);
    } else if (m_mode == MOTION_BONE) {
        hkSimdFloat32 lengthA = poseAMS[m_extractedMotionBoneA].m_translation.length<3>();
        hkSimdFloat32 lengthB = poseBMS[m_extractedMotionBoneB].m_translation.length<3>();
        hkVector4f av, bv, ab;
        hkSimdFloat32 ratioBA;
        av.setAll(lengthA);
        bv.setAll(lengthB);
        ab.setDiv(bv, av);
        ab.mul(scaleAB);
        ratioBA.setDiv(lengthA, lengthB);
        aMotionOut.m_scale = ab;
        ratioBA.mul(scaleBA);
        bMotionOut.m_scale.setAll(ratioBA);
    } else {
        aMotionOut.m_scale.setAll(scaleAB);
        bMotionOut.m_scale.setAll(scaleBA);
    }
}
}   // namespace f4m_1419a47e0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419a4ad0
namespace f4m_1419a4ad0 {
// static void hkaSkeletonMapperUtils::ExtractedMotionParams::getPoseMinMax(hkQsTransformf const* poseModelSpace, int numBones, hkVector4f& minOut, hkVector4f& maxOut)
// src: PC_PDB_2019 0x1419a4ad0
extern const __m128 DAT_143828660; // hkVector4f constant: HK_QUADREAL_MAX
extern const __m128 DAT_1438286b0; // hkVector4f constant: HK_QUADREAL_MINUS_MAX

struct hkQsTransformf_1419a4ad0
{
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

void FUN_1419a4ad0(const hkQsTransformf_1419a4ad0* poseModelSpace, int numBones, __m128& minOut, __m128& maxOut)
{
    minOut = DAT_143828660;
    maxOut = DAT_1438286b0;
    for (int i = 0; i < numBones; i++)
    {
        minOut = _mm_min_ps(minOut, poseModelSpace[i].m_translation);
        maxOut = _mm_max_ps(maxOut, poseModelSpace[i].m_translation);
    }
}
}   // namespace f4m_1419a4ad0
