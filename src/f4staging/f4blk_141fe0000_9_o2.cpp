// src/f4staging/f4blk_141fe0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141fe9010
namespace f4m_141fe9010 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
};

template <typename T, T N, typename D>
struct hkHandle
{
    T m_value;
};

namespace hkcdVertexGeometry
{
    struct VPolygonCollectionBase
    {
        struct VPolygonIdDiscriminant;
    };
}

template <typename T, typename Allocator>
struct hkArray
{
    void pushBack(const T& t);
    void pushBackUnchecked(const T& t)
    {
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;

// src: PC_PDB_2019 0x141fe9010
template <>
void hkArray<VPolygonId, hkContainerHeapAllocator>::pushBack(const VPolygonId& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(VPolygonId));
    pushBackUnchecked(e);
}
}   // namespace f4m_141fe9010

// @f4 0x141fe9060
namespace f4m_141fe9060 {
// src: PC_PDB_2019 0x141fe9060
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdVertexGeometry { public: struct EdgeIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator DAT_14382a4d0;

template<>
void hkArray<hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_141fe9060

// @f4 0x141fe90b0
namespace f4m_141fe90b0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14175a880 (the real name: void hkArray<class hknpCollisionCacheRange,struct hkContainerHeapAllocator>::FUN_141fe90b0(class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void FUN_141fe90b0(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x14175a880); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::FUN_141fe90b0(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::FUN_141fe90b0(const hknpCollisionCacheRange& e);
}   // namespace f4m_141fe90b0

// @f4 0x141fe9110
namespace f4m_141fe9110 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14175a880 (the real name: void hkArray<class hknpCollisionCacheRange,struct hkContainerHeapAllocator>::FUN_141fe9110(class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void FUN_141fe9110(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x14175a880); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::FUN_141fe9110(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::FUN_141fe9110(const hknpCollisionCacheRange& e);
}   // namespace f4m_141fe9110

// @f4 0x141fe9170
namespace f4m_141fe9170 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
    void pushBackImpl(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new (static_cast<void*>(this->m_data + this->m_size)) T(e);
        this->m_size++;
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkIntVector { public: __m128 m_quad; };
struct hkcdIntAabb { hkIntVector m_min; hkIntVector m_max; };

// src: PC_PDB_2019 0x141fe9170
template <>
void hkArray<hkcdIntAabb, hkContainerHeapAllocator>::pushBack(const hkcdIntAabb& e) {
    pushBackImpl(e);
}
}   // namespace f4m_141fe9170

// @f4 0x141fe9220
namespace f4m_141fe9220 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141fe9220 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141fe9220 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141fe9220
template <>
hkResult hkArray<Elem_141fe9220, Alloc_141fe9220>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141fe9220::get(), this, newCap, static_cast<int>(sizeof(Elem_141fe9220)));
    }
    return hkResult(0);
}
}   // namespace f4m_141fe9220

// @f4 0x141fe94b0
namespace f4m_141fe94b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141fe94b0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141fe94b0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe94b0
template <>
void hkArray<Elem_141fe94b0, Alloc_141fe94b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe94b0::get(), this, newCap, static_cast<int>(sizeof(Elem_141fe94b0)));
    }
    m_size = n;
}
}   // namespace f4m_141fe94b0

// @f4 0x141fe9510
namespace f4m_141fe9510 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141fe9510 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141fe9510 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe9510
template <>
void hkArray<Elem_141fe9510, Alloc_141fe9510>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe9510::get(), this, newCap, static_cast<int>(sizeof(Elem_141fe9510)));
    }
    m_size = n;
}
}   // namespace f4m_141fe9510

// @f4 0x141fe9570
namespace f4m_141fe9570 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141fe9570 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141fe9570 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe9570
template <>
void hkArray<Elem_141fe9570, Alloc_141fe9570>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe9570::get(), this, newCap, static_cast<int>(sizeof(Elem_141fe9570)));
    }
    m_size = n;
}
}   // namespace f4m_141fe9570

// @f4 0x141fe95d0
namespace f4m_141fe95d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141fe95d0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141fe95d0 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe95d0
template <>
void hkArray<Elem_141fe95d0, Alloc_141fe95d0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe95d0::get(), this, newCap, static_cast<int>(sizeof(Elem_141fe95d0)));
    }
    m_size = n;
}
}   // namespace f4m_141fe95d0

// @f4 0x141fe9630
namespace f4m_141fe9630 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141fe9630 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141fe9630 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe9630
template <>
void hkArray<Elem_141fe9630, Alloc_141fe9630>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe9630::get(), this, newCap, static_cast<int>(sizeof(Elem_141fe9630)));
    }
    m_size = n;
}
}   // namespace f4m_141fe9630

// @f4 0x141fe96b0
namespace f4m_141fe96b0 {
void FUN_141fe96b0(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141fe96b0

// @f4 0x141fe96e0
namespace f4m_141fe96e0 {
void FUN_141fe96e0(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141fe96e0

// @f4 0x141fe9710
namespace f4m_141fe9710 {
void FUN_141fe9710(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141fe9710

// @f4 0x141fe9740
namespace f4m_141fe9740 {
struct Obj_141fe9740
{
    void* f;
    void* FUN_141fe9740();
};

void* Obj_141fe9740::FUN_141fe9740()
{
    return f;
}
}   // namespace f4m_141fe9740

// @f4 0x141fe9750
namespace f4m_141fe9750 {
// FUN_141fe9750: reads a 32-bit value at the object's first field and
// returns it.
int FUN_141fe9750(int* self)
{
    return *self;
}
}   // namespace f4m_141fe9750

// @f4 0x141fe9760
namespace f4m_141fe9760 {
// FUN_141fe9760: reads a 32-bit value at the object's first field and
// returns it.
int FUN_141fe9760(int* self)
{
    return *self;
}
}   // namespace f4m_141fe9760

// @f4 0x141fe9770
namespace f4m_141fe9770 {
// FUN_141fe9770: reads a 32-bit value at the object's first field and
// returns it.
int FUN_141fe9770(int* self)
{
    return *self;
}
}   // namespace f4m_141fe9770

// @f4 0x141fe9780
namespace f4m_141fe9780 {
// FUN_141fe9780: reads a 32-bit value at the object's first field and
// returns it.
int FUN_141fe9780(int* self)
{
    return *self;
}
}   // namespace f4m_141fe9780

// @f4 0x141fe9790
namespace f4m_141fe9790 {
// FUN_141fe9790: reads a 32-bit value at the object's first field and
// returns it.
int FUN_141fe9790(int* self)
{
    return *self;
}
}   // namespace f4m_141fe9790

// @f4 0x141fe97a0
namespace f4m_141fe97a0 {
// FUN_141fe97a0: reads a 32-bit value at the object's first field and
// returns it.
int FUN_141fe97a0(int* self)
{
    return *self;
}
}   // namespace f4m_141fe97a0

// @f4 0x141fe97b0
namespace f4m_141fe97b0 {
extern "C" const volatile __m128i DAT_142dbc0f0;
extern "C" const volatile __m128i DAT_142dbc100;
extern "C" const volatile __m128i DAT_142dbc110;

int FUN_141fe97b0(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&DAT_142dbc110);
    __m128i m33 = _mm_load_si128((const __m128i*)&DAT_142dbc100);
    __m128i m0f = _mm_load_si128((const __m128i*)&DAT_142dbc0f0);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}
}   // namespace f4m_141fe97b0

// @f4 0x141fe98e0
namespace f4m_141fe98e0 {
// src: PC_PDB_2019 0x141fe98e0

class hkcdConvexCellsTree3D
{
};

class hkcdPlanarCsgOperand
{
};

class hkcdPlanarGeometryBooleanUtil
{
public:
    enum Operation
    {
        OPERATION_NONE = 0
    };

    struct BooleanState;

    static void mergeInPlace(BooleanState* bState, hkcdPlanarCsgOperand const* operandToMergeWith,
                             Operation op, bool collapse);
};

// The boolean implementation: the tree-typed merge runs on the state object itself.
class hkcdBspBooleanImpl
{
protected:
    friend class hkcdPlanarGeometryBooleanUtil;

    template <class T>
    void mergeInPlace(T* pCellsTree, hkcdPlanarCsgOperand const* operand,
                      hkcdPlanarGeometryBooleanUtil::Operation op, bool collapse);
};

struct hkcdPlanarGeometryBooleanUtil::BooleanState : public hkcdBspBooleanImpl
{
    uint8_t m_reserved[8];
    hkcdConvexCellsTree3D* m_pCellsTree;
};

// src: PC_PDB_2019 0x141fe98e0
void hkcdPlanarGeometryBooleanUtil::mergeInPlace(BooleanState* bState,
                                                hkcdPlanarCsgOperand const* operandToMergeWith,
                                                Operation op, bool collapse)
{
    bState->mergeInPlace<hkcdConvexCellsTree3D>(bState->m_pCellsTree, operandToMergeWith, op, collapse);
}
}   // namespace f4m_141fe98e0

// @f4 0x141fe9910
namespace f4m_141fe9910 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141feb810(void);
extern void FUN_141fed690(uint64_t);

void FUN_141fe9910(int64_t argument1)
{
  int64_t value1;

  FUN_141feb810();
  if (argument1 == 0) {
    return;
  }
  FUN_141fed690((uint64_t)(argument1));
  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  return;
}
}   // namespace f4m_141fe9910
