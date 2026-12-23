// src/f4staging/f4blk_1414e0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414e20b0
namespace f4m_1414e20b0 {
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

class hknpMaterial {
public:
    hkStringPtr m_name;
    uint8_t unk08[0x48];
    hknpMaterial(const hknpMaterial& other);
    hknpMaterial& operator=(const hknpMaterial& other);
};

// src: PC_PDB_2019 0x1414e20b0
template <>
hkArrayBase<hknpMaterial>&
hkArrayBase<hknpMaterial>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hknpMaterial>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hknpMaterial));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1414e20b0

// @f4 0x1414e23d0
namespace f4m_1414e23d0 {
// hknpWorld::getBodyCinfo  // src: PDB 1.10.155 0x1414e23d0

struct hknpBodyCinfo;

struct hknpBodyId
{
    uint32_t m_value;
};

class hknpBodyManager
{
public:
    void getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    void getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const;

private:
    uint8_t m_unknown000[0x10];
    hknpBodyManager m_bodyManager;
    uint8_t m_unknown011[0x67F];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck* check) : m_check(check)
    {
        m_check->acquireReadAccess();
    }

    ~hknpScopedReadAccess()
    {
        m_check->releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck* m_check;
};

void hknpWorld::getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const
{
    hknpScopedReadAccess readAccess(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
    m_bodyManager.getBodyCinfo(bodyId, cinfoOut);
}
}   // namespace f4m_1414e23d0

// @f4 0x1414e2460
namespace f4m_1414e2460 {
// src: PC_PDB_2019 0x1414e2460

struct hknpConstraintIdDiscriminant;

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hknpConstraint
{
public:
    unsigned char m_pad[0x38];
};

class hknpConstraintManager
{
public:
    unsigned char m_pad0[0x08];
    const hknpConstraint* m_constraints;
    unsigned char m_pad1[0x30 - 0x10];

    const hknpConstraint& getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) const
    {
        return m_constraints[id.m_value];
    }
};

class hknpThreadSafetyCheck
{
public:
    unsigned char m_pad[0x40];
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;
    hknpReadAccessGuard(const hknpThreadSafetyCheck& check)
        : m_check(const_cast<hknpThreadSafetyCheck&>(check))
    {
        m_check.acquireReadAccess();
    }
    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_pad0[0x120];
    hknpConstraintManager m_constraintManager;
    unsigned char m_pad1[0x690 - 0x120 - sizeof(hknpConstraintManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    const hknpConstraintManager& getConstraintManager() const
    {
        hknpReadAccessGuard guard(m_threadSafetyCheck);
        return m_constraintManager;
    }

    const hknpConstraint& getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const;
};

const hknpConstraint& hknpWorld::getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const
{
    hknpReadAccessGuard guard(m_threadSafetyCheck);
    return getConstraintManager().getConstraint(constraintId);
}
}   // namespace f4m_1414e2460

// @f4 0x1414e28c0
namespace f4m_1414e28c0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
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

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414e28c0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hknpShape;
class hkLocalFrame : public hkReferencedObject
{
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpBodyQualityId
{
    unsigned char m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpBodyCinfo
{
    const hknpShape*       m_shape;
    hknpBodyId             m_reservedBodyId;
    hknpMotionId           m_motionId;
    hknpBodyQualityId      m_qualityId;
    hknpMaterialId         m_materialId;
    unsigned int           m_collisionFilterInfo;
    int                    m_flags;
    float                  m_collisionLookAheadDistance;
    hkStringPtr            m_name;
    unsigned __int64       m_userData;
    hkVector4f             m_position;
    hkQuaternionf          m_orientation;
    unsigned char          m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

template void hkArrayBase<hknpBodyCinfo>::removeAt(int index);
}   // namespace f4m_1414e28c0

// @f4 0x1414e2da0
namespace f4m_1414e2da0 {
class hknpShape : public hkReferencedObject
{
protected:
    __declspec(align(16)) hkUint16 usUnknown10;
    hkUint8 shapeKeyBitCount;
    hkUint8 ucUnknown13;
    hkReal fUnknown14;
    hkUint64 uiUnknown18;
    void* pUnknown20;
};

namespace hknpSparseCompactMapUtil
{
    struct Entry
    {
        hkUint32 key;
        hkUint32 value;
    };
}

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 uiUnknown00;
    hkUint32 uiUnknown04;
    hkArray<hkUint16> unknownArray08;
    hkArray<T> unknownArray18;

    void buildMap(int, int, int, hknpSparseCompactMapUtil::Entry*, int);
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
public:
    struct EdgeWeld
    {
        hkUint32 m_shapeKey;
        hkUint8 m_edges;
    };

    void buildEdgeWeldingMap(const EdgeWeld* entries, int numEntries);
};

// src: PC_PDB_2019 0x1414e2da0
void hknpCompositeShape::buildEdgeWeldingMap(const EdgeWeld* entries, int numEntries)
{
    if (numEntries == 0)
        return;

    hkArray<hknpSparseCompactMapUtil::Entry> remapedEntries;
    remapedEntries.reserve(numEntries);
    for (int i = 0; i < numEntries; ++i)
    {
        hknpSparseCompactMapUtil::Entry& entry = remapedEntries.expandOne();
        entry.key = entries[i].m_shapeKey >> (sizeof(entries[i].m_shapeKey) * 8 - shapeKeyBitCount);
        entry.value = entries[i].m_edges;
    }

    int secondaryKeyBits = hkMath::max2(shapeKeyBitCount - 5, 2);
    m_edgeWeldingMap.buildMap(shapeKeyBitCount, secondaryKeyBits, 4, remapedEntries.begin(), numEntries);
}
}   // namespace f4m_1414e2da0
