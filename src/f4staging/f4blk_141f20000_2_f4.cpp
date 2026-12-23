// src/f4staging/f4blk_141f20000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <new>

// @f4 0x141f22770
namespace f4m_141f22770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

struct hkMemoryRouter {
    char pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkCriticalSection {
public:
    char pad[0x28];
    hkCriticalSection(int spinCount = 0);
    static void* operator new(size_t nbytes) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->m_heap->blockAlloc(static_cast<int>(nbytes));
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};

struct hkArrayBaseStub {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkArrayBaseStub() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    __m128 m_offsetAndScale;
    hkArrayBaseStub m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;

    hkcdPlanarGeometryPlanesCollection();
protected:
    void createBoundaryPlanes();
};

// src: PC_PDB_2019 0x141f22770
hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection()
    : m_cache(0)
{
    m_criticalAccess = new hkCriticalSection(0);
    m_offsetAndScale = _mm_setzero_ps();
    createBoundaryPlanes();
}
}   // namespace f4m_141f22770

// @f4 0x141f22800
namespace f4m_141f22800 {
class hkCriticalSection {
public:
    CRITICAL_SECTION m_section;
    hkCriticalSection(int spinCount);
    static void* operator new(hk_size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(size)); }
    static void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCriticalSection)); }
};
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;
    hkcdPlanarGeometryPlanesCollection(const hkAabb& origMaxAabb, int initialPlaneCapacity);
    virtual ~hkcdPlanarGeometryPlanesCollection();
    protected: void createBoundaryPlanes();
};
// src: PC_PDB_2019 0x141f22800
hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(const hkAabb& origMaxAabb, int initialPlaneCapacity)
    : m_cache(0), m_criticalAccess(new hkCriticalSection(0)) {
    hkVector4f minimum, maximum, extent;
    minimum.setSub(origMaxAabb.m_min, hkVector4f::getConstant<HK_QUADREAL_1>());
    maximum.setAdd(origMaxAabb.m_max, hkVector4f::getConstant<HK_QUADREAL_1>());
    extent.setSub(maximum, minimum);
    hkSimdFloat32 extentMax = extent.horizontalMax<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    int roundedExtent;
    extentMax.storeSaturateInt32(&roundedExtent);
    int value = hkMath::max2(1, roundedExtent + 1);
    int exponent = hkMath::countLeadingZeros(hkUint32(value)) - 9;
    hkSimdFloat32 scale; scale.setFromInt32(1 << exponent);
    m_offsetAndScale = minimum;
    m_offsetAndScale.setW(scale);
    if (initialPlaneCapacity) m_planes.reserve(initialPlaneCapacity + 6);
    createBoundaryPlanes();
}

}   // namespace f4m_141f22800

// @f4 0x141f229d0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141f229d0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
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
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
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
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    void clear() { m_size = 0; }
    // src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    HK_FORCE_INLINE ~hkArray() { releaseMemory(); }
    HK_FORCE_INLINE void releaseMemory()
    {
        this->clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &this->m_data, sizeof(T));
        new (this->m_data + this->m_size) T(t);
        this->m_size++;
    }
    // Resizes the array: destroys the elements past n, default-constructs the new ones.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(this->m_data + n, this->m_size - n);
        construct(this->m_data + this->m_size, n - this->m_size);
        this->m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void construct(T* p, int n)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T();
    }
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    __m128 m_quad;
};
// A lock.  src: modding community (Buffout 4 PDB)
class hkCriticalSection {
public:
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    // src: PC_PDB_2019 (bound name)
    hkCriticalSection(int spinCount);
    uint8_t pad00[0x28];
};
// Plane types of the planar geometry code.  src: PC_PDB_2019 (class name)
struct hkcdPlanarGeometryPrimitives {
    // One plane in integer coordinates.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct Plane {
        uint8_t pad00[0x30];
    };
};

// Predicates of the planar geometry code.  src: PC_PDB_2019 (class name)
struct hkcdPlanarGeometryPredicates {
    // A cache of orientation results.  src: PC_PDB_2019 (struct name)
    template <int N>
    struct OrientationCacheBase;
};

// The planes shared by planar geometry objects.  src: PC_PDB_2019 (class name, field names and types of 0x141f229d0)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141f229d0
    hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);

    hkVector4f m_offsetAndScale;                                                     // +10
    hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes;  // +20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;                 // +30
    hkCriticalSection* m_criticalAccess;                                             // +38
};

// src: PC_PDB_2019 0x141f229d0
hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other) :
    hkReferencedObject(other), m_offsetAndScale(other.m_offsetAndScale), m_cache(0)
{
    m_criticalAccess = new hkCriticalSection(0);
    m_planes.append(other.m_planes.m_data, other.m_planes.getSize());
}
}   // namespace f4m_141f229d0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f22f10
namespace f4m_141f22f10 {
// Provenance-backed name from the 2019-10-20 PC development build symbols.
// src: PC_PDB_2019 0x141f22f10

extern "C" {
    __declspec(dllimport) void DeleteCriticalSection(void* criticalSection);
    __declspec(dllimport) void* TlsGetValue(unsigned long index);
    extern unsigned long DAT_145b02960;
}

// The thread memory allocator reached through the game's TLS slot.
struct ThreadAllocatorVtable {
    void* unused[2];
    void (*deallocate)(void* allocator, void* block, unsigned int bytes);
};
struct ThreadAllocator {
    ThreadAllocatorVtable* vtable;
};
struct ThreadMemory {
    unsigned char reserved[0x58];
    ThreadAllocator* allocator;
};

// Free a block through the thread's allocator.
static inline void hkThreadFree(void* block, unsigned int bytes)
{
    ThreadMemory* memory = (ThreadMemory*)TlsGetValue(DAT_145b02960);
    ThreadAllocator* allocator = memory->allocator;
    allocator->vtable->deallocate(allocator, block, bytes);
}

struct HeapAllocatorVtable {
    void* unused[4];
    void (*deallocateBlock)(void* allocator, void* block, unsigned int bytes);
};
struct HeapAllocator {
    HeapAllocatorVtable* vtable;
};
extern "C" HeapAllocator DAT_14382a4d0;

// Havok's array: data pointer, element count, allocated capacity.
template <class T, unsigned int BytesPerItem>
struct hkArray {
    T* data;
    unsigned int count;
    unsigned int capacity;

    ~hkArray()
    {
        unsigned int cap = capacity;
        count = 0;
        if ((int)cap >= 0) {
            DAT_14382a4d0.vtable->deallocateBlock(&DAT_14382a4d0, data,
                                                   (cap & 0x3fffffffu) * BytesPerItem);
        }
        data = 0;
        capacity = 0x80000000u;
    }
};

struct Plane {
    unsigned char reserved[64];
};

struct OrientationCache {
    hkArray<unsigned char, 16> entries;
    unsigned char reserved[32];
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned int referenceCount;
};

struct hkVector4f {
    float x, y, z, w;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();

    hkVector4f offsetAndScale;
    hkArray<Plane, 64> planes;
    OrientationCache* cache;
    void* criticalAccess;
};

// src: PC_PDB_2019 0x141f22f10
hkcdPlanarGeometryPlanesCollection::~hkcdPlanarGeometryPlanesCollection()
{
    void* section = criticalAccess;
    if (section) {
        DeleteCriticalSection(section);
        hkThreadFree(section, 0x28);
    }

    OrientationCache* orientationCache = cache;
    if (orientationCache) {
        orientationCache->~OrientationCache();
        hkThreadFree(orientationCache, 0x30);
        cache = 0;
    }
}
}   // namespace f4m_141f22f10
