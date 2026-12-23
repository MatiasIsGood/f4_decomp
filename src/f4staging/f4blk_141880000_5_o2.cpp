// src/f4staging/f4blk_141880000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141885030
namespace f4m_141885030 {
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

void FUN_141885030(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141885030

// @f4 0x141885120
namespace f4m_141885120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141884f10(void* self);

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

hkObj* target_141885120(hkObj* self, uint32_t flags) {
    FUN_141884f10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141885120

// @f4 0x141885180
namespace f4m_141885180 {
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
    // src: PC_PDB_2019 0x141885180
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


template float* hkArrayBase<float>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141885180

// @f4 0x1418851f0
namespace f4m_1418851f0 {
// src: placeholder name FUN_1418851f0 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub_1418851f0 { char bytes[4]; };
struct hkArrayStub_1418851f0 {
    hkElemStub_1418851f0 *data; int size; int capacityAndFlags;
    hkElemStub_1418851f0 *FUN_1418851f0(int n);
};
hkElemStub_1418851f0 *hkArrayStub_1418851f0::FUN_1418851f0(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub_1418851f0 *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_1418851f0

// @f4 0x141885260
namespace f4m_141885260 {
// Havok physics action types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x141885260

struct hknpBodyId
{
    unsigned int m_value; // 0x00
};

template <typename T>
class hkArray
{
public:
    T* m_data;             // 0x00
    int m_size;            // 0x08
    int m_capacityAndFlags; // 0x0c
};

class hknpAction
{
public:
    virtual ~hknpAction();

private:
    void* m_reserved[2]; // 0x08
};

class hknpArrayAction : public hknpAction
{
public:
    virtual void getBodies(const hknpBodyId*& bodiesOut, int& numBodiesOut) const;

private:
    hkArray<hknpBodyId> m_bodyIds; // 0x18
};

void hknpArrayAction::getBodies(const hknpBodyId*& bodiesOut, int& numBodiesOut) const
{
    bodiesOut = (const hknpBodyId*)m_bodyIds.m_data;
    numBodiesOut = m_bodyIds.m_size;
}
}   // namespace f4m_141885260

// @f4 0x141885270
namespace f4m_141885270 {
struct hknpBodyId
{
	unsigned int unk00;
};

struct BodyIdArray_hy73
{
	hknpBodyId* m_data;
	int m_size;

	int indexOf(hknpBodyId id) const
	{
		for (int i = 0; i < m_size; ++i)
		{
			if (m_data[i].unk00 == id.unk00)
				return i;
		}
		return -1;
	}
};

struct hknpArrayAction
{
	void* unk00;
	void* unk08;
	void* unk10;
	BodyIdArray_hy73 m_bodyIds;

	void removeBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x141885270
void hknpArrayAction::removeBody(hknpBodyId bodyId)
{
	for (;;)
	{
		int i = m_bodyIds.indexOf(bodyId);
		if (i == -1)
			return;
		m_bodyIds.m_data[i].unk00 = 0x7fffffff;
	}
}
}   // namespace f4m_141885270

// @f4 0x1418852c0
namespace f4m_1418852c0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_1418852c0(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1418852c0

// @f4 0x1418852e0
namespace f4m_1418852e0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_1418852e0(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1418852e0

// @f4 0x141885310
namespace f4m_141885310 {
extern "C" const volatile __m128i DAT_142dbc0f0;
extern "C" const volatile __m128i DAT_142dbc100;
extern "C" const volatile __m128i DAT_142dbc110;

int FUN_141885310(unsigned int value) {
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
}   // namespace f4m_141885310

// @f4 0x141885380
namespace f4m_141885380 {
bool FUN_141885380(int value, int low, int high)
{
    return (low <= value) & (value < high);
}
}   // namespace f4m_141885380

// @f4 0x1418853a0
namespace f4m_1418853a0 {
extern uint8_t DAT_1438314c0[];
extern void FUN_141885920(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1418853a0(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_141885920((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(DAT_1438314c0), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_1418853a0

// @f4 0x141885550
namespace f4m_141885550 {
extern uint8_t DAT_1438314c0[];
extern void FUN_141885aa0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141885550(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_141885aa0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(DAT_1438314c0), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141885550
