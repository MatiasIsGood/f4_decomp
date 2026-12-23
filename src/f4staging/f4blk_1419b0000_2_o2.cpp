// src/f4staging/f4blk_1419b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x1419b2180
namespace f4m_1419b2180 {
class hkVector4f_1419b2180 { public: __m128 m_quad; };
class hkbParametricMotionGenerator_1419b2180 {
public:
    void FUN_1419b2180(const hkVector4f_1419b2180& in, hkVector4f_1419b2180& out) const;
    uint8_t pad[0xb0];
    hkVector4f_1419b2180 m_min;
    hkVector4f_1419b2180 m_max;
};

// addr: 0x1419b2180
// src: reasoned from instruction sequence matching
void hkbParametricMotionGenerator_1419b2180::FUN_1419b2180(const hkVector4f_1419b2180& in, hkVector4f_1419b2180& out) const {
    out.m_quad = in.m_quad;
    __m128 m1 = _mm_cmplt_ps(m_max.m_quad, out.m_quad);
    __m128 r = _mm_or_ps(_mm_andnot_ps(m1, out.m_quad), _mm_and_ps(m_max.m_quad, m1));
    out.m_quad = r;
    r = _mm_cmplt_ps(r, m_min.m_quad);
    out.m_quad = _mm_or_ps(_mm_andnot_ps(r, out.m_quad), _mm_and_ps(m_min.m_quad, r));
}
}   // namespace f4m_1419b2180

// @f4 0x1419b21d0
namespace f4m_1419b21d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbGenerator;

struct hkbParametricMotionGenerator_Array
{
    hkbGenerator** data;
    int32_t count;
    int32_t capacity;
};

struct hkbProceduralBlenderGenerator
{
    uint8_t unknown000[0x90];
};

struct hkbParametricMotionGenerator : hkbProceduralBlenderGenerator
{
    uint8_t unknown090[0x8];
    hkbParametricMotionGenerator_Array m_generators;

    bool FUN_1419b21d0(int generatorIndex) const;
};

bool hkbParametricMotionGenerator::FUN_1419b21d0(int generatorIndex) const
{
    if (generatorIndex >= 0 && generatorIndex < m_generators.count)
    {
        int64_t index = generatorIndex;
        if (m_generators.data[index] != nullptr)
            return true;
    }
    return false;
}
}   // namespace f4m_1419b21d0

// @f4 0x1419b2200
namespace f4m_1419b2200 {
extern __m128 DAT_142de4780;
extern __m128 DAT_142c66b00;

// Layouts of the Havok classes this generator works with.  // src: PDB 1.10.155

class hkGeometry
{
public:
	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	char m_reserved[0x10];
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_localMemory;
	int m_initialCapacity;
};

class hkbParametricMotionGenerator
{
public:
	char m_reserved[0xd0];
	hkGeometry* m_animationSpace;
	hkArray<hkSimdFloat32, hkContainerHeapAllocator> m_clipDurations;

	void sampleWeights(const hkVector4f& inParam, hkLocalArray<int>& activeGeneratorIndices, hkVector4f& activeGeneratorWeights) const;
};

// hkbParametricMotionTriangulator::findTriangleIndex  // src: PC_PDB_2019
int FUN_141a68510(const hkVector4f* inParam, const hkSimdFloat32* clipDurations, const hkGeometry* animationSpace, hkVector4f* weights);

// hkbParametricMotionGenerator::isValid  // src: PC_PDB_2019
bool FUN_1419b21d0(const hkbParametricMotionGenerator* self, int generatorIndex);

// src: PC_PDB_2019 0x1419b2200
void hkbParametricMotionGenerator::sampleWeights(const hkVector4f& inParam, hkLocalArray<int>& activeGeneratorIndices, hkVector4f& activeGeneratorWeights) const
{
	hkVector4f weights;
	const int triangleIndex = FUN_141a68510(&inParam, m_clipDurations.begin(), m_animationSpace, &weights);
	if (triangleIndex < 0)
		return;

	const hkGeometry* animationSpace = m_animationSpace;
	const hkGeometry::Triangle* triangle = animationSpace->m_triangles.begin() + triangleIndex;
	const hkVector4f* vertices = animationSpace->m_vertices.begin();

	// The vertex number of each corner is packed in the 24 low bits of its w lane.
	hkVector4f indices;
	indices.set((hkReal)vertices[triangle->m_a].getInt24W(),
		(hkReal)vertices[triangle->m_b].getInt24W(),
		(hkReal)vertices[triangle->m_c].getInt24W(),
		hkReal(0));

	// A corner whose packed number does not fit a float is unused: drop its weight and
	// mark its index with -1.
	const __m128 mask = _mm_cmplt_ps(indices.m_quad, DAT_142de4780);
	hkVector4f zero;
	zero.setZero();
	indices.m_quad = _mm_or_ps(_mm_and_ps(mask, indices.m_quad), _mm_andnot_ps(mask, DAT_142c66b00));
	weights.m_quad = _mm_or_ps(_mm_and_ps(mask, weights.m_quad), _mm_andnot_ps(mask, zero.m_quad));

	hkReal* outWeights = &activeGeneratorWeights(0);
	for (int i = 0; i < 3; ++i)
	{
		const hkUint32 index = (hkUint32)(hkInt32)indices(i);
		if (index <= 0xFFFFFEu)
		{
			*outWeights = weights(i);
			activeGeneratorIndices.pushBack((int)index);
			++outWeights;
		}
	}

	// Drop everything if one of the sampled generators is not in the blend any more.
	const int numActive = activeGeneratorIndices.getSize();
	int count = 0;
	if (numActive > 0)
	{
		const int* index = activeGeneratorIndices.begin();
		do
		{
			if (!FUN_1419b21d0(this, *index))
			{
				activeGeneratorIndices.setSize(0);
				break;
			}
			++count;
			++index;
		} while (count < numActive);
	}
}
}   // namespace f4m_1419b2200

// @f4 0x1419b23d0
namespace f4m_1419b23d0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbGenerator : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }

private:
    T* m_pntr;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1419b23d0
template <>
void hkArrayUtil::constructWithArray<hkRefPtr<hkbGenerator>>(
    hkRefPtr<hkbGenerator>* t, int n,
    const hkRefPtr<hkbGenerator>* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkRefPtr<hkbGenerator>(tcopy[i]);
}
}   // namespace f4m_1419b23d0

// @f4 0x1419b2460
namespace f4m_1419b2460 {
// FUN_1419b2460: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_1419b2460(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_1419b2460<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_1419b2460

// @f4 0x1419b2560
namespace f4m_1419b2560 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
    void bufFree(void* p, int numBytes) { get().bufFree(p, numBytes); }
};

// The base of Havok's reference-counted objects.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        mutable uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkbGenerator : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

template <class T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray()
    {
        T* items = this->m_data;
        for (int i = this->m_size - 1; i >= 0; i--)
            items[i].~T();
        this->clear();
        if ((this->m_capacityAndFlags & this->DONT_DEALLOCATE_FLAG) == 0)
            Allocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = this->DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1419b2560
template hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1419b2560

// @f4 0x1419b2640
namespace f4m_1419b2640 {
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

void FUN_1419b2640(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419b2640

// @f4 0x1419b2680
namespace f4m_1419b2680 {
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

void FUN_1419b2680(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b2680

// @f4 0x1419b26d0
namespace f4m_1419b26d0 {
class hkMemoryAllocator;
extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkResult {
    enum Result {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };
    Result m_enum;
    hkResult() {}
    hkResult(Result r) : m_enum(r) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElems, int sizeElem);

    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy) {
        for (int i = 0; i < n; ++i) {
            ::new (static_cast<void*>(t + i)) T(tcopy[i]);
        }
    }

    template <typename T>
    static __forceinline void destruct(T* t, int n) {
        for (int i = n - 1; i >= 0; --i) {
            static_cast<T*>(t)[i].~T();
        }
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const { return 0; }
    virtual void calcContentStatistics() const {}
    virtual void deleteThisReferencedObject() const {}

    union {
        struct {
            mutable uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile uint32_t m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
    }

    void removeReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
        if ((newVal & 0xffff) == 0) {
            deleteThisReferencedObject();
        }
    }
};

class hkbGenerator : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(T* ptr) : m_pntr(ptr) {
        if (m_pntr) m_pntr->addReference();
    }
    __forceinline hkRefPtr(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }
    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline hkRefPtr& operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
        return *this;
    }

    T* get() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    T& operator*() const { return *m_pntr; }
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int newCapacity = 2 * capacity;
            int newSize = n < newCapacity ? newCapacity : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    static __forceinline void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& src) {
        const int oldSize = m_size;
        const int newSize = src.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;

        _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, src.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, src.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419b26d0
template <>
hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::operator=(
    const hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>& a)
{
    this->copyFromArray(DAT_14382a4d0, a);
    return *this;
}
}   // namespace f4m_1419b26d0

// @f4 0x1419b28e0
namespace f4m_1419b28e0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

struct hkSimdFloat32
{
    __m128 m_quad;

    hkSimdFloat32& operator=(const hkSimdFloat32& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419b28e0
template <>
hkArray<hkSimdFloat32, hkContainerHeapAllocator>&
hkArray<hkSimdFloat32, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkSimdFloat32)));
    }

    const hkSimdFloat32* source = a.m_data;
    hkSimdFloat32* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkSimdFloat32* source2 = a.m_data + minSize;
    hkSimdFloat32* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkSimdFloat32* p = dest2 + i;
        if (p)
            new (p) hkSimdFloat32(source2[i]);
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_1419b28e0

// @f4 0x1419b29c0
namespace f4m_1419b29c0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1419b29c0)

struct hkRefObj_1419b29c0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1419b29c0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1419b29c0 {
    const hkRefObj_1419b29c0* m_pntr;

    void FUN_1419b29c0(const hkRefPtr_1419b29c0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1419b29c0(hkRefPtr_1419b29c0* a, const hkRefPtr_1419b29c0& b) {
    a->FUN_1419b29c0(b);
}
}   // namespace f4m_1419b29c0

// @f4 0x1419b2ac0
namespace f4m_1419b2ac0 {
// src: PC_PDB_2019 0x1419b2ac0

struct hkRefObj_1419b2ac0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_1419b2ac0 {
    hkRefObj_1419b2ac0* m_pntr;
};

hkRefPtr_1419b2ac0* target_1419b2ac0(hkRefPtr_1419b2ac0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_1419b2ac0

// @f4 0x1419b2b30
namespace f4m_1419b2b30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419b11b0(void* self);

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

hkObj* target_1419b2b30(hkObj* self, uint32_t flags) {
    FUN_1419b11b0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b2b30

// @f4 0x1419b2b90
namespace f4m_1419b2b90 {
struct hkReferencedObject_1419b2b90 {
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

struct hkRefPtr_1419b2b90 {
    const hkReferencedObject_1419b2b90* m_pntr;
    ~hkRefPtr_1419b2b90() {
        const hkReferencedObject_1419b2b90* p = m_pntr;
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

struct hkMemoryAllocator_1419b2b90 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_1419b2b90 {
    hkRefPtr_1419b2b90* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419b2b90& alloc);
};

// src: PC_PDB_2019 0x1419b2b90
void hkArrayBase_1419b2b90::_clearAndDeallocate(hkMemoryAllocator_1419b2b90& alloc) {
    hkRefPtr_1419b2b90* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_1419b2b90();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_1419b2b90));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_1419b2b90

// @f4 0x1419b2c60
namespace f4m_1419b2c60 {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x1419b2c60
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkSimdFloat32
{
public:
    uint64_t unk00;
    uint64_t unk08;
};

template hkSimdFloat32* hkArrayBase<hkSimdFloat32>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1419b2c60

// @f4 0x1419b2cd0
namespace f4m_1419b2cd0 {
struct HashSlot_1419b2cd0
{
    uint32_t value;
};

struct HashTable_1419b2cd0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1419b2cd0* slot, void* key, HashTable_1419b2cd0* table, int capacity, int mode);

HashSlot_1419b2cd0* FUN_1419b2cd0(HashTable_1419b2cd0* table, HashSlot_1419b2cd0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419b2cd0

// @f4 0x1419b2d30
namespace f4m_1419b2d30 {
struct hkReferencedObject_1419b2d30 {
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

struct hkRefPtr_1419b2d30 {
    const hkReferencedObject_1419b2d30* m_pntr;
    ~hkRefPtr_1419b2d30() {
        const hkReferencedObject_1419b2d30* p = m_pntr;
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

struct hkArrayBase_1419b2d30 {
    hkRefPtr_1419b2d30* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1419b2d30
void hkArrayBase_1419b2d30::clear() {
    hkRefPtr_1419b2d30* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_1419b2d30();
    }
    m_size = 0;
}
}   // namespace f4m_1419b2d30

// @f4 0x1419b2de0
namespace f4m_1419b2de0 {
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

class hkbGenerator : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1419b2de0
template <>
void hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbGenerator>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1419b2de0

// @f4 0x1419b2ed0
namespace f4m_1419b2ed0 {
// src: PC_PDB_2019 0x1419b2ed0

struct hkRefObj_1419b2ed0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkRefObj_1419b2ed0*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_1419b2ed0 {
    const hkRefObj_1419b2ed0* m_pntr;
    void operator=(const hkRefPtr_1419b2ed0& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target_1419b2ed0(hkRefPtr_1419b2ed0* dst, const hkRefPtr_1419b2ed0* src, int32_t num) {
    for (int32_t i = 0; i < num; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace f4m_1419b2ed0

// @f4 0x1419b2fc0
namespace f4m_1419b2fc0 {
struct hkResult_1419b2fc0 {
    int32_t m_enum;
};

struct hkReferencedObject_1419b2fc0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_1419b2fc0 {
    const hkReferencedObject_1419b2fc0* m_pntr;

    __forceinline hkRefPtr_1419b2fc0(const hkRefPtr_1419b2fc0& rp) {
        const hkReferencedObject_1419b2fc0* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr_1419b2fc0() {
        const hkReferencedObject_1419b2fc0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr_1419b2fc0& rp) {
        const hkReferencedObject_1419b2fc0* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject_1419b2fc0* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator_1419b2fc0 {
    void* vtbl;
};

extern "C" void FUN_1414d7140(hkResult_1419b2fc0* outRes, hkMemoryAllocator_1419b2fc0& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase_1419b2fc0 {
    hkRefPtr_1419b2fc0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase_1419b2fc0& copyFromArray(hkMemoryAllocator_1419b2fc0& alloc, const hkArrayBase_1419b2fc0& other);
};

// src: PC_PDB_2019 0x1419b2fc0
hkArrayBase_1419b2fc0& hkArrayBase_1419b2fc0::copyFromArray(hkMemoryAllocator_1419b2fc0& alloc, const hkArrayBase_1419b2fc0& other) {
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult_1419b2fc0 res;
        FUN_1414d7140(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr_1419b2fc0));
    }
    hkRefPtr_1419b2fc0* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr_1419b2fc0();
    }
    const hkRefPtr_1419b2fc0* srcAssign = other.m_data;
    hkRefPtr_1419b2fc0* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr_1419b2fc0* src = other.m_data + minSize;
    hkRefPtr_1419b2fc0* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr_1419b2fc0(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1419b2fc0
