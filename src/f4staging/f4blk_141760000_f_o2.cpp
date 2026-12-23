// src/f4staging/f4blk_141760000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x14176f070
namespace f4m_14176f070 {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f070)

struct hkMemoryAllocator_14176f070 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14176f070 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14176f070 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14176f070*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14176f070<Elem_14176f070>;
}   // namespace f4m_14176f070

// @f4 0x14176f0e0
namespace f4m_14176f0e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f0e0)

struct hkMemoryAllocator_14176f0e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14176f0e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14176f0e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14176f0e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14176f0e0<Elem_14176f0e0>;
}   // namespace f4m_14176f0e0

// @f4 0x14176f160
namespace f4m_14176f160 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14176f160)

struct hkMemoryAllocator_14176f160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14176f160 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14176f160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14176f160& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14176f160<Elem_14176f160>;
}   // namespace f4m_14176f160

// @f4 0x14176f1c0
namespace f4m_14176f1c0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14176f1c0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14176f1c0
template <>
hkResult hkArrayBase<Elem_14176f1c0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14176f1c0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14176f1c0

// @f4 0x14176f210
namespace f4m_14176f210 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x14176f210
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

template void hkArrayBase<hkBlockStreamBase::Range>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14176f210

// @f4 0x14176f2a0
namespace f4m_14176f2a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f2a0)

struct hkMemoryAllocator_14176f2a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14176f2a0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14176f2a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14176f2a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14176f2a0<Elem_14176f2a0>;
}   // namespace f4m_14176f2a0

// @f4 0x14176f310
namespace f4m_14176f310 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14176f310
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

template void hkArray<hkBlockStreamBase::Range, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_14176f310

// @f4 0x14176f390
namespace f4m_14176f390 {
struct Elem16 {
    void* m_ptr;
    int m_8;
    int m_c;
    Elem16() : m_c(0) {}
};

void FUN_14176f390(hkArray<Elem16>* arr, int n) {
    arr->setSize(n);
    for (int i = 0; i < arr->getSize(); ++i) {
        Elem16& e = (*arr)[i];
        e.m_ptr = 0;
        e.m_c = 0;
    }
}
}   // namespace f4m_14176f390

// @f4 0x14176f440
namespace f4m_14176f440 {
// src: PC_PDB_2019 0x14176f440 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_05
{
    hkBool_05() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_06
{
    hkBool_06() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

class hknpBodyQualityLibraryCinfo
{
public:
    hknpBodyQualityLibraryCinfo();

    float m_unitScale;   // 00
    hkBool m_enableWeldingForDefaultObjects;   // 04 hkBool
    hkBool_05 m_enableWeldingForCriticalObjects;   // 05 hkBool
    hkBool_06 m_enableContactCaching;   // 06 hkBool
};

hknpBodyQualityLibraryCinfo::hknpBodyQualityLibraryCinfo()
    : m_unitScale(1.0f), m_enableWeldingForDefaultObjects(), m_enableWeldingForCriticalObjects(), m_enableContactCaching()
{
}
}   // namespace f4m_14176f440

// @f4 0x14176f460
namespace f4m_14176f460 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142dc49f8[];
void FUN_1418eed00(void*);

Object* FUN_14176f460(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142dc49f8;
    apArg1->m10 = 0;
    void* cur = &apArg1->m20;
    int cur2 = 0x1f;
    do
    {
        FUN_1418eed00(cur);
        cur = (uint8_t*)cur + 0x10;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    return apArg1;
}
}   // namespace f4m_14176f460

// @f4 0x14176f520
namespace f4m_14176f520 {
class hknpBodyQuality
{
public:
    enum FlagsEnum
    {
        FORCE_GSK_EXECUTION = 0x2,
        ALLOW_INTERIOR_TRIANGLE_COLLISIONS = 0x8,
        ENABLE_SILHOUETTE_MANIFOLDS = 0x10,
        USE_HIGHER_QUALITY_CONTACT_SOLVING = 0x40,
        ENABLE_NEIGHBOR_WELDING = 0x80,
        ENABLE_MOTION_WELDING = 0x100,
        ENABLE_TRIANGLE_WELDING = 0x200,
        ENABLE_CONTACT_CACHING = 0x400,
        REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x800,
        FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x1000,
        CLIP_ANGULAR_VELOCITY = 0x10000,
        USE_DISCRETE_AABB_EXPANSION = 0x20000,
        MERGE_FRICTION_JACOBIANS = 0x40000
    };
    void initialize(float unitScale);
    int m_priority;
    hkFlags<FlagsEnum, hkUint32> m_supportedFlags;
    hkFlags<FlagsEnum, hkUint32> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

struct hknpBodyQualityLibraryCinfo;

class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
    void initialize(const hknpBodyQualityLibraryCinfo& cinfo);
    hknpBodyQuality& getQuality(int idx) { return m_qualities[idx]; }

    struct QualityModifiedSignal
    {
        hkUlong slotAndFlags;
    };
    QualityModifiedSignal m_qualityModifiedSignal;
    __declspec(align(16)) hknpBodyQuality m_qualities[32];
};

struct hknpBodyQualityLibraryCinfo
{
    float m_unitScale;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    hkBool m_enableContactCaching;
};


// src: PC_PDB_2019 0x14176f520
// Fills the 32 body quality presets: every quality gets the unit scale, its priority (index * 10) and the
// contact-caching bit of the cinfo, then the individual presets get their requested/supported flags and their
// contact caching thresholds.
void hknpBodyQualityLibrary::initialize(const hknpBodyQualityLibraryCinfo& cinfo)
{
    typedef hknpBodyQuality Q;
    const hkUint32 caching = cinfo.m_enableContactCaching ? Q::ENABLE_CONTACT_CACHING : 0u;
    for (int i = 0; i < 32; ++i)
    {
        hknpBodyQuality& quality = m_qualities[i];
        quality.initialize(cinfo.m_unitScale);
        quality.m_priority = i * 10;
        quality.m_supportedFlags.setWithMask(caching, Q::ENABLE_CONTACT_CACHING);
    }

    {
        Q& q = m_qualities[0];
        q.m_supportedFlags.clear(Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD);
    }
    const unsigned int linearFlags = Q::ALLOW_INTERIOR_TRIANGLE_COLLISIONS | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION | Q::MERGE_FRICTION_JACOBIANS;
    // Q14: presets 1 and 2 address the quality directly (no reference local): with a local the compiler seats
    // `this` in rbx and the loop pointer in rdi; the game has them the other way round.
    m_qualities[1].m_supportedFlags.clear(Q::ENABLE_SILHOUETTE_MANIFOLDS | Q::USE_HIGHER_QUALITY_CONTACT_SOLVING | Q::CLIP_ANGULAR_VELOCITY);
    m_qualities[1].m_requestedFlags.orWith(caching | linearFlags);
    m_qualities[1].m_contactCachingRelativeMovementThreshold = 0.2f;
    m_qualities[2].m_supportedFlags.clear(Q::ENABLE_SILHOUETTE_MANIFOLDS | Q::USE_HIGHER_QUALITY_CONTACT_SOLVING | Q::CLIP_ANGULAR_VELOCITY);
    m_qualities[2].m_requestedFlags.orWith(caching | linearFlags | Q::ENABLE_TRIANGLE_WELDING);
    m_qualities[2].m_contactCachingRelativeMovementThreshold = 0.2f;
    {
        Q& q = m_qualities[3];
        q.m_requestedFlags.orWith(caching | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION);
        if (cinfo.m_enableWeldingForDefaultObjects)
            q.m_requestedFlags.orWith(Q::ENABLE_NEIGHBOR_WELDING);
        else
            q.m_requestedFlags.orWith(Q::ALLOW_INTERIOR_TRIANGLE_COLLISIONS | Q::USE_DISCRETE_AABB_EXPANSION);
    }
    {
        Q& q = m_qualities[4];
        q.m_requestedFlags.orWith(caching | Q::ENABLE_NEIGHBOR_WELDING | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION);
    }
    {
        Q& q = m_qualities[6];
        q.m_requestedFlags.orWith(caching | Q::ALLOW_INTERIOR_TRIANGLE_COLLISIONS | Q::ENABLE_TRIANGLE_WELDING | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION);
    }
    {
        Q& q = m_qualities[5];
        q.m_requestedFlags.orWith(Q::FORCE_GSK_EXECUTION | Q::ENABLE_MOTION_WELDING | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION);
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
    }
    {
        Q& q = m_qualities[7];
        q.m_requestedFlags.orWith(caching | Q::USE_HIGHER_QUALITY_CONTACT_SOLVING | Q::CLIP_ANGULAR_VELOCITY);
        q.m_contactCachingRelativeMovementThreshold = 0.01f;
        if (cinfo.m_enableWeldingForCriticalObjects)
            q.m_requestedFlags.orWith(Q::FORCE_GSK_EXECUTION | Q::ENABLE_NEIGHBOR_WELDING);
    }
    {
        Q& q = m_qualities[8];
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_requestedFlags.orWith(Q::ENABLE_MOTION_WELDING);
    }
    {
        Q& q = m_qualities[9];
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_requestedFlags.orWith(Q::ENABLE_NEIGHBOR_WELDING);
    }
    {
        Q& q = m_qualities[10];
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_requestedFlags.orWith(Q::ENABLE_NEIGHBOR_WELDING | Q::ENABLE_MOTION_WELDING | Q::CLIP_ANGULAR_VELOCITY);
    }
    {
        Q& q = m_qualities[11];
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_requestedFlags.orWith(Q::FORCE_GSK_EXECUTION | Q::ENABLE_MOTION_WELDING | Q::CLIP_ANGULAR_VELOCITY);
    }
}
}   // namespace f4m_14176f520

// @f4 0x14176f710
namespace f4m_14176f710 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1416a5580(void*);

void* FUN_14176f710(Object* apArg1)
{
    FUN_1416a5580(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14176f710

// @f4 0x14176f740
namespace f4m_14176f740 {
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

void FUN_14176f740(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14176f740

// @f4 0x14176f790
namespace f4m_14176f790 {
void FUN_1416a5580(void* self);

extern char DAT_142c4a7c0;
extern DWORD DAT_145b02960;

struct Allocator_14176f790
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_14176f790
{
    char pad00[0x58];
    Allocator_14176f790* allocator;
};

struct Object_14176f790
{
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

Object_14176f790* FUN_14176f790(Object_14176f790* self, int flags)
{
    FUN_1416a5580((char*)self + 0x10);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x220;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock_14176f790* tls = (TlsBlock_14176f790*)TlsGetValue(DAT_145b02960);
        tls->allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_14176f790

// @f4 0x14176fd80
namespace f4m_14176fd80 {
struct Command
{
    uint32_t header; // +0x0
    uint16_t type; // +0x4
    uint32_t id; // +0x8
};

struct MotionCommand : Command
{
    uint32_t motionId; // +0xc
};

struct AddCommand : Command
{
    int additionMode; // +0xc
    char additionFlags; // +0x10
    hkBool lastAdded; // +0x11
};

struct DetachCommand : Command
{
    int updateMode; // +0xc
};

struct TransformCommand : Command
{
    int activation; // +0xc
    hkTransformf transform; // +0x10
};

struct OrientationCommand : Command
{
    int pivot; // +0xc
    int orientationActivation; // +0x10
    hkQuaternionf orientation; // +0x20
};

struct VectorCommand : Command
{
    hkVector4f vector; // +0x10
    hkVector4f secondVector; // +0x20
};

struct ReintegrationCommand : Command
{
    float fraction; // +0xc
};

struct MassCommand : Command
{
    float massOrNegativeDensity; // +0xc
};

struct LookAheadCommand : Command
{
    float distance; // +0xc
};

struct AttachCommand : Command
{
    int compoundId; // +0xc
    int inertia; // +0x10
};

struct ShapeCommand : Command
{
    uint32_t reservedc; // +0xc
    int shape; // +0x10
};

struct PropertiesCommand : Command
{
    uint16_t propertiesId; // +0xc
};

struct MaterialCommand : Command
{
    uint16_t materialId; // +0xc
    char materialCacheBehavior; // +0xe
};

struct QualityCommand : Command
{
    char qualityId; // +0xc
    char qualityCacheBehavior; // +0xd
};

struct ToggleCommand : Command
{
    hkBool enabled; // +0xc
};

struct FilterCommand : Command
{
    uint32_t filterInfo; // +0xc
};

struct FlagsCommand : Command
{
    uint8_t enableFlags; // +0xc
    uint32_t flags; // +0x10
};

struct MaterialValueCommand : Command
{
    uint16_t targetMaterial; // +0xc
    hkHalf halfValue; // +0xe
};

hkOstream* FUN_14174d150(hkOstream*, uint32_t);
hkOstream* FUN_14174d100(hkOstream*, int);
hkOstream* FUN_14174cfc0(hkOstream*, hkBool);
hkOstream* FUN_14174d000(hkOstream*, char);
hkOstream* FUN_14174d0b0(hkOstream*, uint16_t);
hkOstream* FUN_14174d1a0(hkOstream*, float);
hkOstream* FUN_14174d260(hkOstream*, const hkVector4f&);
hkOstream* FUN_14174d3a0(hkOstream*, const hkTransformf&);
hkOstream* FUN_14174d2c0(hkOstream*, const hkQuaternionf&);
hkOstream* FUN_14174d030(hkOstream*, const char*);

class hknpApiCommandProcessor
{
public:
    void FUN_14176fd80(const Command& command, hkOstream& stream) const;
};

void hknpApiCommandProcessor::FUN_14176fd80(const Command& command, hkOstream& stream) const
{
    switch (command.type)
    {
    case 0:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        FUN_14174d150(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "createBody Id="), bodyId), " motionId="), motion);
        break;
    }
    case 1:
    {
        char flags = reinterpret_cast<const AddCommand&>(command).additionFlags;
        uint32_t bodyId = command.id;
        FUN_14174cfc0(FUN_14174d030(FUN_14174d000(FUN_14174d030(FUN_14174d100(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "addBody Id="), bodyId), " additionMode="), reinterpret_cast<const AddCommand&>(command).additionMode), " additionFlags="), flags), " isLastInBatch="), reinterpret_cast<const AddCommand&>(command).lastAdded);
        break;
    }
    case 2:
    {
        uint32_t bodyId = command.id;
        FUN_14174d150(FUN_14174d030(&stream, "destroyBody Id="), bodyId);
        break;
    }
    case 3:
    {
        uint32_t bodyId = command.id;
        FUN_14174cfc0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "removeBody Id="), bodyId), " isLastInBatch="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 4:
    {
        uint32_t compound = reinterpret_cast<const AttachCommand&>(command).compoundId;
        uint32_t bodyId = command.id;
        FUN_14174d100(FUN_14174d030(FUN_14174d150(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "atachBody Id="), bodyId), " to "), compound), " updateInertia="), reinterpret_cast<const AttachCommand&>(command).inertia);
        break;
    }
    case 5:
    {
        uint32_t bodyId = command.id;
        FUN_14174d100(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "detachBody Id="), bodyId), " updateInertia="), reinterpret_cast<const DetachCommand&>(command).updateMode);
        break;
    }
    case 6:
    {
        uint32_t bodyId = command.id;
        FUN_14174d100(FUN_14174d030(FUN_14174d3a0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyTransform Id="), bodyId), " transform="), reinterpret_cast<const TransformCommand&>(command).transform), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 7:
    {
        uint32_t bodyId = command.id;
        FUN_14174d100(FUN_14174d030(FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyPosition Id="), bodyId), " position="), reinterpret_cast<const VectorCommand&>(command).vector), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 8:
    {
        uint32_t bodyId = command.id;
        FUN_14174d100(FUN_14174d030(FUN_14174d100(FUN_14174d030(FUN_14174d2c0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyOrientation Id="), bodyId), " orientation="), reinterpret_cast<const OrientationCommand&>(command).orientation), " pivot="), reinterpret_cast<const OrientationCommand&>(command).pivot), " activationBehavior="), reinterpret_cast<const OrientationCommand&>(command).orientationActivation);
        break;
    }
    case 9:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 10:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyLinearVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 11:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyAngularVelocity Id="), bodyId), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 12:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "applyLinearImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 13:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "applyAngularImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 14:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "applyPointImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 15:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setPointVelocity Id="), bodyId), " velocity="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 16:
    {
        uint32_t bodyId = command.id;
        FUN_14174d1a0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "reintegrateBody Id="), bodyId), " t="), reinterpret_cast<const ReintegrationCommand&>(command).fraction);
        break;
    }
    case 17:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        FUN_14174d150(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyMotion Id="), bodyId), " motionId="), motion);
        break;
    }
    case 18:
    {
        uint32_t bodyId = command.id;
        FUN_14174d1a0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyMass Id="), bodyId), " massOrNegativeDensity="), reinterpret_cast<const MassCommand&>(command).massOrNegativeDensity);
        break;
    }
    case 19:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyCenterOfMass Id="), bodyId), " com="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 20:
    {
        uint32_t bodyId = command.id;
        FUN_14174d100(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyShape Id="), bodyId), " shape="), reinterpret_cast<const ShapeCommand&>(command).shape);
        break;
    }
    case 21:
    {
        uint16_t properties = reinterpret_cast<const PropertiesCommand&>(command).propertiesId;
        uint32_t bodyId = command.id;
        FUN_14174d0b0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyMotionProperties Id="), bodyId), " propertiesId="), properties);
        break;
    }
    case 22:
    {
        uint16_t material = reinterpret_cast<const MaterialCommand&>(command).materialId;
        uint32_t bodyId = command.id;
        char behavior = reinterpret_cast<const MaterialCommand&>(command).materialCacheBehavior;
        FUN_14174d000(FUN_14174d030(FUN_14174d0b0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyMaterial Id="), bodyId), " materialId="), material), " cacheBehavior="), behavior);
        break;
    }
    case 23:
    {
        char quality = reinterpret_cast<const QualityCommand&>(command).qualityId;
        uint32_t bodyId = command.id;
        hkOstream* out = FUN_14174d000(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyQuality Id="), bodyId), " qualityId="), quality);
        char behavior = reinterpret_cast<const QualityCommand&>(command).qualityCacheBehavior;
        FUN_14174d000(FUN_14174d030(out, " cacheBehavior="), behavior);
        break;
    }
    case 24:
    {
        uint32_t bodyId = command.id;
        if (static_cast<bool>(reinterpret_cast<const ToggleCommand&>(command).enabled))
            FUN_14174d150(FUN_14174d030(&stream, "activateBody Id="), bodyId);
        else
            FUN_14174d150(FUN_14174d030(&stream, "deactivateBody Id="), bodyId);
        break;
    }
    case 25:
    {
        uint32_t bodyId = command.id;
        FUN_14174d150(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyCollisionFilterInfo Id="), bodyId), " filterInfo="), reinterpret_cast<const FilterCommand&>(command).filterInfo);
        break;
    }
    case 26:
    {
        bool enable = reinterpret_cast<const FlagsCommand&>(command).enableFlags != 0;
        uint32_t bodyId = command.id;
        const char* action = enable ? "enable" : "disable";
        FUN_14174d150(FUN_14174d030(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "updateBodyFlagsCommand Id="), bodyId), action), " flags="), reinterpret_cast<const FlagsCommand&>(command).flags);
        break;
    }
    case 27:
    {
        uint32_t bodyId = command.id;
        FUN_14174d150(FUN_14174d030(&stream, "rebuildBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 28:
    {
        uint32_t bodyId = command.id;
        FUN_14174d150(FUN_14174d030(&stream, "updateBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 29:
    {
        uint32_t bodyId = command.id;
        FUN_14174cfc0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "enableBodyDeactivationCommand Id="), bodyId), "value="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 30:
    {
        uint32_t bodyId = command.id;
        FUN_14174d260(FUN_14174d030(FUN_14174d1a0(FUN_14174d030(FUN_14174d150(FUN_14174d030(&stream, "setBodyCollisionLookAheadDistance Id="), bodyId), " distance="), reinterpret_cast<const LookAheadCommand&>(command).distance), " tempExpansionVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    {
        uint32_t bodyId = command.id;
        FUN_14174d150(FUN_14174d030(&stream, "Reserved "), bodyId);
        break;
    }
    case 40:
        FUN_14174d260(FUN_14174d030(&stream, "setGravity "), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    case 41:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        FUN_14174d1a0(FUN_14174d030(FUN_14174d0b0(FUN_14174d030(&stream, "setMaterialFriction Id="), material), " dynamicFriction="), value);
        break;
    }
    case 42:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        FUN_14174d1a0(FUN_14174d030(FUN_14174d0b0(FUN_14174d030(&stream, "setMaterialRestitution Id="), material), " restitution="), value);
        break;
    }
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
        break;
    default:
        return;
    }
}
}   // namespace f4m_14176fd80
