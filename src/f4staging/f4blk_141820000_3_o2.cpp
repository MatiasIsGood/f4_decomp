// src/f4staging/f4blk_141820000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1418232f0
namespace f4m_1418232f0 {
// src: PC_PDB_2019 0x1418232f0

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    const hkVector4f& getPlane(int planeIndex) const;
};

struct VertexInfo
{
    int m_vertex;                // 0x00
    int m_planeIndex[3];         // 0x04
    __m128 m_value;              // 0x10
    __m128 m_determinant;        // 0x20
};

void FUN_1418232f0(VertexInfo* self, const hkgpConvexHull* hull, int planeIndex)
{
    VertexInfo variantInfo = *self;

    const int index0 = variantInfo.m_planeIndex[0];
    const int index2 = variantInfo.m_planeIndex[2];

    const hkVector4f& planeNew = hull->getPlane(planeIndex);
    const hkVector4f& planeA = hull->getPlane(index0);

    const __m128 cross = _mm_sub_ps(
        _mm_mul_ps(_mm_shuffle_ps(planeNew.m_quad, planeNew.m_quad, _MM_SHUFFLE(3, 0, 2, 1)), planeA.m_quad),
        _mm_mul_ps(planeNew.m_quad, _mm_shuffle_ps(planeA.m_quad, planeA.m_quad, _MM_SHUFFLE(3, 0, 2, 1))));

    const hkVector4f& planeB = hull->getPlane(index2);

    const __m128 product = _mm_mul_ps(
        _mm_shuffle_ps(cross, cross, _MM_SHUFFLE(3, 0, 2, 1)), planeB.m_quad);
    const __m128 sum = _mm_add_ps(
        _mm_add_ps(_mm_shuffle_ps(product, product, _MM_SHUFFLE(0, 0, 0, 0)),
                   _mm_shuffle_ps(product, product, _MM_SHUFFLE(1, 1, 1, 1))),
        _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2)));
    const __m128 absSum = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(sum), 1), 1));

    if (_mm_ucomigt_ss(absSum, self->m_determinant))
    {
        self->m_vertex = variantInfo.m_vertex;
        self->m_planeIndex[0] = variantInfo.m_planeIndex[0];
        self->m_planeIndex[1] = planeIndex;
        self->m_planeIndex[2] = variantInfo.m_planeIndex[2];
        self->m_value = sum;
        self->m_determinant = absSum;
    }
}
}   // namespace f4m_1418232f0

// @f4 0x141823400
namespace f4m_141823400 {
__declspec(align(16)) struct Vector4_141823400
{
    float components[4];              
};

struct VertexInfo_141823400
{
    uint32_t planes[4];               
    __m128 determinant;               
    __m128 best;                      
};

extern const Vector4_141823400* FUN_141819380(void* hull, int planeIndex);



// src: PC_PDB_2019 0x141823400
void FUN_141823400(VertexInfo_141823400* info, void* hull, int planeIndex)
{
    VertexInfo_141823400 variantInfo = *info;

    __m128i planeBits = _mm_castps_si128(_mm_load_ps(reinterpret_cast<const float*>(variantInfo.planes)));
    __m128i shifted = _mm_srli_si128(planeBits, 8);
    int secondPlane = _mm_cvtsi128_si32(shifted);
    const Vector4_141823400* planeA = FUN_141819380(hull, secondPlane);

    planeBits = _mm_srli_si128(planeBits, 4);
    int firstPlane = _mm_cvtsi128_si32(planeBits);
    const Vector4_141823400* planeB = FUN_141819380(hull, firstPlane);

    __m128 a = _mm_load_ps(planeA->components);
    __m128 first = a;
    __m128 b = _mm_load_ps(planeB->components);
    first = _mm_shuffle_ps(first, a, 0xc9);
    first = _mm_mul_ps(first, b);
    b = _mm_shuffle_ps(b, b, 0xc9);
    b = _mm_mul_ps(b, a);
    __m128 cross = _mm_sub_ps(first, b);

    const Vector4_141823400* planeC = FUN_141819380(hull, planeIndex);
    cross = _mm_shuffle_ps(cross, cross, 0xc9);
    cross = _mm_mul_ps(cross, _mm_load_ps(planeC->components));

    __m128 lane0 = _mm_shuffle_ps(cross, cross, 0x00);
    __m128 lane1 = _mm_shuffle_ps(cross, cross, 0x55);
    __m128 lane2 = _mm_shuffle_ps(cross, cross, 0xaa);
    __m128 determinant = _mm_add_ps(_mm_add_ps(lane1, lane0), lane2);

    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(determinant), 1), 1));

    if (_mm_ucomigt_ss(absolute, info->best)) {
        ((uint32_t*)info)[0] = variantInfo.planes[0];
        (&info->planes[0])[1] = (uint32_t)firstPlane;
        (&info->planes[0])[2] = (uint32_t)secondPlane;
        (&info->planes[0])[3] = (uint32_t)planeIndex;
        _mm_store_ps((float *)(&info->determinant), determinant);
        _mm_store_ps((float *)(&info->best), absolute);
    }
}
}   // namespace f4m_141823400

// @f4 0x141823500
namespace f4m_141823500 {
struct VertexInfo_141823500
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    __m128 accumulated;
    __m128 checked;
};

extern "C" __m128* FUN_141819380(void* hull, int planeIndex);

// src: PC_PDB_2019 0x141823500
void FUN_141823500(VertexInfo_141823500* self, void* hull, int planeIndex)
{
    VertexInfo_141823500 variantInfo = *self;
    __m128 initial = _mm_load_ps((const float*)&variantInfo);
    uint32_t third = variantInfo.third;
    __m128* firstPlane = FUN_141819380(hull, (int)third);
    __m128* secondPlane = FUN_141819380(hull, planeIndex);
    hkVector4f cross;
    cross.setCross(*(const hkVector4f*)secondPlane, *(const hkVector4f*)firstPlane);
    uint32_t fourth = (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(_mm_castps_si128(initial), 12));
    __m128* thirdPlane = FUN_141819380(hull, (int)fourth);
    __m128 summed = cross.dot<3>(*(const hkVector4f*)thirdPlane).m_real;
    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(summed), 1), 1));
    if (_mm_ucomigt_ss(absolute, self->checked))
    {
        (&self->first)[0] = variantInfo.first;
        self->second = (uint32_t)planeIndex;
        self->third = third;
        (&self->fourth)[0] = fourth;
        self->accumulated = summed;
        self->checked = absolute;
    }
}
}   // namespace f4m_141823500

// @f4 0x141823730
namespace f4m_141823730 {
// The heap every buffer's block comes from.
class Allocator;

extern void* DAT_14382a4c8;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141823730 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141823730 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141823730& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141823730* FUN_141823730(ItemArray_141823730* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141823730::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141823730::Allocate(*reinterpret_cast<BufferHeap_141823730*>(reinterpret_cast<Allocator*>(&DAT_14382a4c8)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141823730::kNotOwned);
    return array;
}
}   // namespace f4m_141823730

// @f4 0x1418238e0
namespace f4m_1418238e0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4c8;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_1418238e0()
{
    return DAT_14382a4c8;
}

struct Element_1418238e0 {
    char bytes[0x20];
};

struct Array_1418238e0 {
    Element_1418238e0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1418238e0 (hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>::hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_1418238e0* FUN_1418238e0(Array_1418238e0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_1418238e0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_1418238e0);
        data = (Element_1418238e0*)getAllocator_1418238e0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_1418238e0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_1418238e0

// @f4 0x141823a20
namespace f4m_141823a20 {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator DAT_14382a4d0;
};

class hkVector4f
{
public:
    __m128 m_quad;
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

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy);
    }

    static __forceinline void constructWithCopyPod(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    // Array of n default-constructed elements.
    // src: PC_PDB_2019 0x141823a20
    explicit hkArray(int n)
    {
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::construct(p, size);
    }
};

template hkArray<hkArray<hkVector4f, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int n);
}   // namespace f4m_141823a20

// @f4 0x141823ad0
namespace f4m_141823ad0 {
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class T> T* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(T);
		int n = reqNumInOut * SIZE_ELEM;
		void* p = bufAlloc(n);
		reqNumInOut = n / SIZE_ELEM;
		return static_cast<T*>(p);
	}
};

extern hkMemoryAllocator DAT_14382a4c8;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

struct hkArrayUtil
{
	template <class T> static void construct(T* t, int n, const T& tcopy)
	{
		for (int i = 0; i < n; ++i)
			::new (t + i) T(tcopy);
	}
};

template <class T, class Allocator> class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
	hkArray(int n, const T& t);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141823ad0
template <>
hkArray<hkAabb, hkContainerTempAllocator>::hkArray(int n, const hkAabb& t)
{
	m_data = 0;
	m_size = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	const int size = n;
	hkAabb* p = 0;
	if (n)
		p = hkContainerTempAllocator::get()._bufAlloc<hkAabb>(n);
	m_data = p;
	m_size = size;
	m_capacityAndFlags = n ? n : DONT_DEALLOCATE_FLAG;
	hkArrayUtil::construct(m_data, size, t);
}
}   // namespace f4m_141823ad0

// @f4 0x141823ba0
namespace f4m_141823ba0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4c8;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_141823ba0()
{
    return DAT_14382a4c8;
}

struct Element_141823ba0 {
    char bytes[0x10];
};

struct Array_141823ba0 {
    Element_141823ba0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141823ba0 (hkArray<hkSphere,hkContainerTempAllocator>::hkArray<hkSphere,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_141823ba0* FUN_141823ba0(Array_141823ba0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_141823ba0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_141823ba0);
        data = (Element_141823ba0*)getAllocator_141823ba0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_141823ba0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_141823ba0

// @f4 0x141823e10
namespace f4m_141823e10 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator_14156f700
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* FUN_141506f20(hkLifoAllocator_14156f700* allocator, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkLocalArray_14156f700
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
    void* localMemory;          // 0x10
    int initialCapacity;        // 0x18

    hkLocalArray_14156f700* FUN_141823e10(int n);
};

hkLocalArray_14156f700* hkLocalArray_14156f700::FUN_141823e10(int n)
{
    capacityAndFlags = DONT_DEALLOCATE_FLAG;
    initialCapacity = n;
    data = 0;
    size = 0;
    void* mem = 0;
    if (n != 0)
    {
        hkLifoAllocator_14156f700* a = (hkLifoAllocator_14156f700*)TlsGetValue(DAT_145b02960);
        int bytes = (n * 48 + 127) & ~127;
        char* p = a->cur;
        char* next = p + bytes;
        if (bytes > a->slabSize || next > a->end)
            p = (char*)FUN_141506f20(a, bytes);
        else
            a->cur = next;
        mem = p;
    }
    data = mem;
    localMemory = mem;
    capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return this;
}
}   // namespace f4m_141823e10

// @f4 0x141823e90
namespace f4m_141823e90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

template <int M>
class hkMxVector {
    __m128 m_vec[M];
};

class hkLifoAllocator {
public:
    void* blockAlloc(int numBytes) {
        char* current = m_cur;
        const int alignedSize = (numBytes + 127) & ~127;
        char* next = current + alignedSize;
        if (alignedSize > m_slabSize || next > m_end) {
            return allocateFromNewSlab(alignedSize);
        }
        m_cur = next;
        return current;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char allocatorPrefix[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
};

template <class T>
class hkFixedArray {
protected:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x141823e90
template <>
hkLocalBuffer<hkMxVector<4> >::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    m_data = static_cast<hkMxVector<4>*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMxVector<4>))));
    m_size = capacity;
}
}   // namespace f4m_141823e90
