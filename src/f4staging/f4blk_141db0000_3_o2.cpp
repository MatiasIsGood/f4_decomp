// src/f4staging/f4blk_141db0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <stddef.h>
#include <emmintrin.h>

// @f4 0x141db3000
namespace f4m_141db3000 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141db3000
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<NiAVObject> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_141db3000

// @f4 0x141db3150
namespace f4m_141db3150 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

struct hkpEntry;
void FUN_141db2150(hkpEntry* entry);

struct hkpEntry {
    uint8_t unk00[0x48];
};

struct hkEntryArray {
    void FUN_141db3150(hkMemoryAllocator* allocator);

    hkpEntry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

// Destroys the entries in reverse and frees the storage.
void hkEntryArray::FUN_141db3150(hkMemoryAllocator* allocator) {
    hkpEntry* data = m_data;
    for (int32_t i = m_size - 1; i >= 0; --i) {
        FUN_141db2150(&data[i]);
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hkpEntry));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141db3150

// @f4 0x141db31e0
namespace f4m_141db31e0 {
class hclBuffer;

int FUN_141db31e0(const hclBuffer*)
{
    return 0;
}
}   // namespace f4m_141db31e0

// @f4 0x141db31f0
namespace f4m_141db31f0 {
// Returns its second argument unchanged.
void* FUN_141db31f0(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141db31f0

// @f4 0x141db3200
namespace f4m_141db3200 {
// src: modding community (Havok hkResult)
struct hkResult_141db3200
{
    hkResult_141db3200(int32_t value) : result(value) {}

    int32_t result; // 0 for success
};

struct Allocator_141db3200;

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
struct Array_141db3200
{
    hkResult_141db3200 FUN_141db3200(Allocator_141db3200* allocator, int32_t count);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Reallocates the array's storage to the capacity, keeping its items.
hkResult_141db3200 FUN_1414d7140(Allocator_141db3200* allocator, Array_141db3200* array, int32_t capacity, int32_t itemSize);

// Makes room for count 0x48-byte items, at least doubling the capacity when it grows.
hkResult_141db3200 Array_141db3200::FUN_141db3200(Allocator_141db3200* allocator, int32_t count)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < count)
    {
        int32_t doubled = capacity * 2;
        return FUN_1414d7140(allocator, this, count < doubled ? doubled : count, 0x48);
    }
    return hkResult_141db3200(0);
}
}   // namespace f4m_141db3200

// @f4 0x141db3250
namespace f4m_141db3250 {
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
    // src: PC_PDB_2019 0x141db3250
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

class hkBitField
{
public:
    hkBitField() : m_numBits(0) {}

    hkArray<unsigned int, hkContainerHeapAllocator> m_words;
    int                                             m_numBits;
};

class hclTransformSetUsage
{
public:
    struct TransformTracker
    {
        ~TransformTracker();

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

template void hkArrayBase<hclTransformSetUsage::TransformTracker>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141db3250

// @f4 0x141db3350
namespace f4m_141db3350 {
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141db3350
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrix4f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template void hkArrayBase<hkMatrix4f>::_setSize(hkMemoryAllocator& alloc, int n, hkMatrix4f const& fill);
}   // namespace f4m_141db3350

// @f4 0x141db33f0
namespace f4m_141db33f0 {
// hkArrayBase<hkQsTransformf>::_setSize: grows the storage (doubling) when needed and fills new slots with a copy.
// src: symbol map (?_setSize@?$hkArrayBase@VhkQsTransformf@@@@QEAAXAEAVhkMemoryAllocator@@HAEBVhkQsTransformf@@@Z)

class hkMemoryAllocator;

struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
};

class hkQsTransformf
{
public:
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;

    hkQsTransformf& operator=(const hkQsTransformf& o)
    {
        m_translation = o.m_translation;
        m_rotation = o.m_rotation;
        m_scale = o.m_scale;
        return *this;
    }
};

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator& alloc, int n, const hkQsTransformf& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, sizeof(hkQsTransformf));
    }
    hkArrayUtil::constructWithCopy<hkQsTransformf>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_141db33f0

// @f4 0x141db3510
namespace f4m_141db3510 {
// Transform tracker stored in the transform set usage array.  // src: PDB 1.10.155
struct TransformTracker
{
    char data[72];
};

// Havok array base holding transform trackers.  // src: PDB 1.10.155
struct TransformTrackerArray
{
    TransformTracker* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// TransformTracker destructor.
extern "C" void FUN_141db2150(TransformTracker* element);

// hkArrayBase<TransformTracker>::clear  // src: PDB 1.10.155
void FUN_141db3510(TransformTrackerArray* array)
{
    TransformTracker* data = array->m_data;
    for (int index = array->m_size - 1; index >= 0; --index)
    {
        FUN_141db2150(&data[index]);
    }
    array->m_size = 0;
}
}   // namespace f4m_141db3510

// @f4 0x141db3560
namespace f4m_141db3560 {
// Counter array: pointer and length.
struct CounterArray
{
    int* values;
    int count;  // 0x08
    uint32_t pad0c;
    uint64_t pad10;

    void Clear()
    {
        int* value = values;
        for (int i = count - 1; i >= 0; --i)
            *value++ = 0;
    }
};

// Statistics for one slot: three counter arrays.
struct SlotStatistics
{
    CounterArray first;   // 0x00
    CounterArray second;  // 0x18
    CounterArray third;   // 0x30
};

// Statistics table with two header flags.
struct StatisticsTable
{
    bool dirty;
    bool active;  // 0x01
    uint8_t pad02[6];
    SlotStatistics* slots;  // 0x08
    int slotCount;          // 0x10

    void FUN_141db3560();
};

// Clears both flags and every counter of every slot.
void StatisticsTable::FUN_141db3560()
{
    dirty = false;
    active = false;
    for (int i = 0; i < slotCount; ++i)
    {
        slots[i].first.Clear();
        slots[i].third.Clear();
        slots[i].second.Clear();
    }
}
}   // namespace f4m_141db3560

// @f4 0x141db35e0
namespace f4m_141db35e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void FUN_141db35e0(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &DAT_14382a4c8;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141db35e0

// @f4 0x141db3640
namespace f4m_141db3640 {
// src: PC_PDB_2019 0x141db3640 (hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>::clearAndDeallocate,
// BSHavok/BSClothUtils.cpp); body follows the Havok hkArrayBase/hkArrayUtil templates.

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);   // slot 4

	template <class T>
	void _bufFree(T* p, int numElem) { bufFree(p, numElem * (int)sizeof(T)); }
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

// src: Havok (hclTransformSetUsage::TransformTracker, 0x48 bytes)
class hclTransformSetUsage
{
public:
	struct TransformTracker
	{
		~TransformTracker();

		char m_data[0x48];
	};
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
	template <class T>
	static void destruct(T* t, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
			t[i].~T();
	}
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clear()
	{
		hkArrayUtil::destruct(m_data, m_size);
		m_size = 0;
	}

	void _clearAndDeallocate(hkMemoryAllocator& alloc)
	{
		clear();
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			alloc._bufFree<T>(m_data, getCapacity());
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;                 // 00
	int m_size;                // 08
	int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
	void clearAndDeallocate();
};

template <class T, class Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
	this->_clearAndDeallocate(Allocator::get(this));
}

template void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141db3640

// @f4 0x141db36c0
namespace f4m_141db36c0 {
// Copies one sub-object pair.  src: reasoned name
extern "C" void FUN_141db2640(void* aDestination, const void* aSource);

// One 0x18-byte sub-object.
// src: reasoned name
struct SubObject
{
    char pad0[0x18];
};

// A 0x48-byte element made of three sub-objects.
// src: reasoned name
struct Element
{
    SubObject m_first;   // +0x00
    SubObject m_second;  // +0x18
    SubObject m_third;   // +0x30
};

// Copies the three sub-objects of each element pair.
// src: reasoned name
void FUN_141db36c0(Element* aDestination, const Element* aSource, int aCount)
{
    for (int i = 0; i < aCount; ++i)
    {
        FUN_141db2640(&aDestination[i].m_first, &aSource[i].m_first);
        FUN_141db2640(&aDestination[i].m_second, &aSource[i].m_second);
        FUN_141db2640(&aDestination[i].m_third, &aSource[i].m_third);
    }
}
}   // namespace f4m_141db36c0

// @f4 0x141db3910
namespace f4m_141db3910 {
class BSTriShape {
public:
  char geometry[0x150];
  unsigned __int64 uiVertexDesc;
  unsigned char ucType;
  char geometryFlags[7];
  unsigned TriangleCount;
  unsigned short VertexCount;
};
class BSDynamicTriShape : public BSTriShape {};
struct hclBuffer {
  char bufferDescription[0x40];
  unsigned numNormals;
  char normalLayout[0x14];
  unsigned numTangents;
  char tangentLayout[0x14];
  unsigned numBiNormals;
  char remainingLayout[0x9c];
};
namespace BSClothUtils {
class BSTriShapeBuffer : public hclBuffer {
  BSTriShape *spTriShape;
  __m128 *pPositionBuffer, *pNormalBuffer, *pBiNormalBuffer, *pTangentBuffer;

protected:
  void fillInitialBuffers();
};
} // namespace BSClothUtils

extern const void *FUN_141bc3460(BSDynamicTriShape *);
extern void FUN_141bc3490(BSDynamicTriShape *);
extern float *FUN_1406945c0(float *, size_t, const unsigned short *, size_t,
                            size_t);
extern void FUN_141d27f50(float *, unsigned, const unsigned char *, unsigned,
                          unsigned, float, float, unsigned short *);
extern const __m128 DAT_142c4a520, DAT_142c5af20;

namespace DirectX {
typedef __m128 XMVECTOR;
inline XMVECTOR XMVector3Normalize(const XMVECTOR &V) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));

  XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);

  XMVECTOR vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vResult, vZeroMask);
  vLengthSq = _mm_cmpneq_ps(DAT_142c4a520, vLengthSq);
  vResult = _mm_div_ps(V, vResult);
  vResult = _mm_and_ps(vResult, vZeroMask);

  XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DAT_142c5af20);
  XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
  vResult = _mm_or_ps(vTemp2, vTemp1);
  return vResult;
}

} // namespace DirectX

// src: PC_PDB_2019 0x141db3910
void BSClothUtils::BSTriShapeBuffer::fillInitialBuffers() {
  BSDynamicTriShape *shape = spTriShape->ucType == 4
                                 ? static_cast<BSDynamicTriShape *>(spTriShape)
                                 : 0;
  unsigned vertexCount = spTriShape->VertexCount;
  if (!shape)
    return;
  const unsigned char *data =
      static_cast<const unsigned char *>(FUN_141bc3460(shape));
  unsigned stride = static_cast<unsigned>((spTriShape->uiVertexDesc >> 2) & 60);
  if (pPositionBuffer) {
    const unsigned short *positions =
        reinterpret_cast<const unsigned short *>(data);
    FUN_1406945c0(&pPositionBuffer->m128_f32[0], 16, positions, stride,
                  vertexCount);
    FUN_1406945c0(&pPositionBuffer->m128_f32[1], 16, positions + 1, stride,
                  vertexCount);
    FUN_1406945c0(&pPositionBuffer->m128_f32[2], 16, positions + 2, stride,
                  vertexCount);
    if (pTangentBuffer)
      FUN_1406945c0(&pTangentBuffer->m128_f32[0], 16, positions + 3, stride,
                    vertexCount);
  }
  if (pNormalBuffer) {
    const unsigned char *source =
        data + (static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u);
    FUN_141d27f50(&pNormalBuffer->m128_f32[0], 4, source, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    FUN_141d27f50(&pNormalBuffer->m128_f32[1], 4, source + 1, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    FUN_141d27f50(&pNormalBuffer->m128_f32[2], 4, source + 2, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    if (pTangentBuffer)
      FUN_141d27f50(&pTangentBuffer->m128_f32[1], 4, source + 3, stride,
                    vertexCount, -1.0f, 1.0f, 0);
  }
  if (pBiNormalBuffer) {
    unsigned offset =
        (static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u);
    FUN_141d27f50(&pBiNormalBuffer->m128_f32[0], 4, data + offset, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    FUN_141d27f50(&pBiNormalBuffer->m128_f32[1], 4, data + offset + 1, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    FUN_141d27f50(&pBiNormalBuffer->m128_f32[2], 4, data + offset + 2, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    if (pTangentBuffer)
      FUN_141d27f50(&pTangentBuffer->m128_f32[2], 4, data + offset + 3,
                    stride, vertexCount, -1.0f, 1.0f, 0);
  }
  if (pNormalBuffer) {
    for (unsigned i = 0; i < numNormals; ++i)
      pNormalBuffer[i] = DirectX::XMVector3Normalize(pNormalBuffer[i]);
  }
  if (pBiNormalBuffer) {
    for (unsigned i = 0; i < numBiNormals; ++i)
      pBiNormalBuffer[i] = DirectX::XMVector3Normalize(pBiNormalBuffer[i]);
  }
  if (pTangentBuffer) {
    for (unsigned i = 0; i < numTangents; ++i)
      pTangentBuffer[i] = DirectX::XMVector3Normalize(pTangentBuffer[i]);
  }
  FUN_141bc3490(shape);
}
}   // namespace f4m_141db3910

// @f4 0x141db3d90
namespace f4m_141db3d90 {
class hclTransformSet;

extern const __m128 DAT_143828650;  // a constant vector
extern const __m128 DAT_143828480;  // a constant vector

// src: RTTI (slot 6 of hclTransformSet's vtable); the function's name is not known. Writes the identity entry (a zero
// vector, then the constants DAT_143828650 and DAT_143828480) into the output.
void FUN_141db3d90(hclTransformSet* object, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = DAT_143828650;
    out[2] = DAT_143828480;
}
}   // namespace f4m_141db3d90

// @f4 0x141db3db0
namespace f4m_141db3db0 {
extern char DAT_143828620;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141db3db0() const;
};

const void* BGSProcedureRangeExecState::FUN_141db3db0() const
{
    return &DAT_143828620;
}
}   // namespace f4m_141db3db0

// @f4 0x141db3dc0
namespace f4m_141db3dc0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141db3dc0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3dc0

// @f4 0x141db3dd0
namespace f4m_141db3dd0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141db3dd0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3dd0

// @f4 0x141db3de0
namespace f4m_141db3de0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141db3de0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3de0

// @f4 0x141db3df0
namespace f4m_141db3df0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141db3df0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3df0

// @f4 0x141db3e00
namespace f4m_141db3e00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141db3e00(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141db3e00

// @f4 0x141db3e10
namespace f4m_141db3e10 {
// Returns a null pointer.
void *FUN_141db3e10()
{
    return 0;
}
}   // namespace f4m_141db3e10

// @f4 0x141db3e20
namespace f4m_141db3e20 {
void FUN_1419ed410(void* apThis);

void* FUN_141db3e20(void* apThis)
{
	FUN_1419ed410(apThis);
	return apThis;
}
}   // namespace f4m_141db3e20

// @f4 0x141db3e50
namespace f4m_141db3e50 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



Arg1* FUN_141db3e50(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace f4m_141db3e50

// @f4 0x141db3e60
namespace f4m_141db3e60 {
extern const __m128 DAT_143828680;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

struct hclBufferUsage
{
    unsigned char m_perComponentFlags[4];
    bool m_trianglesRead;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkQsTransformf { public: __m128 q[3]; };
class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
class hkMatrix4f
{
public:
    hkVector4f col[4];
    void set(const hkQsTransformf& t);
};
class NiTransform { public: float data[13]; };

hkQsTransformf& NI2HKNS(hkQsTransformf& out, const NiTransform& in);
namespace __hkMatrix4UtilAlgo { hkResult invert(hkMatrix4f& m, const hkSimdFloat32& tol); }

namespace BSClothUtils {

class NiTriShapeLike
{
public:
    uint8_t pad[0x70];
    NiTransform world;
};

class hclBuffer
{
public:
    virtual void v0();
    uint8_t pad08[8];
    __m128* ptr10;           // 0x10
    uint8_t pad18[0x20];
    __m128* ptr38;           // 0x38
    uint8_t pad40[0x10];
    __m128* ptr50;           // 0x50
    uint8_t pad58[0x10];
    __m128* ptr68;           // 0x68
    uint8_t pad70[0x10];
    hkMatrix4f m80;          // 0x80
    hkMatrix4f mC0;          // 0xc0
    uint8_t padOO[0x110 - 0x100];
};

class BSTriShapeBuffer : public hclBuffer
{
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual hkResult notifyBeginAccess(const hclBufferUsage&);

    NiTriShapeLike* spTriShape;   // 0x110
    __m128* pPositionBuffer;      // 0x118
    __m128* pNormalBuffer;        // 0x120
    __m128* pBiNormalBuffer;      // 0x128
    __m128* pTangentBuffer;       // 0x130
};

// src: PC_PDB_2019 0x141db3e60
hkResult BSTriShapeBuffer::notifyBeginAccess(const hclBufferUsage&)
{
    ptr10 = pPositionBuffer;
    ptr38 = pNormalBuffer;
    ptr68 = pBiNormalBuffer;
    ptr50 = pTangentBuffer;
    hkQsTransformf trishapeTransfWS;
    NI2HKNS(trishapeTransfWS, spTriShape->world);
    m80.set(trishapeTransfWS);
    mC0 = m80;
    hkSimdFloat32 tol;
    tol.m_real = DAT_143828680;
    __hkMatrix4UtilAlgo::invert(mC0, tol);
    return HK_SUCCESS;
}

}
}   // namespace f4m_141db3e60
