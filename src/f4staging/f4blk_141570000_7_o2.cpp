// src/f4staging/f4blk_141570000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141577660
namespace f4m_141577660 {
// FUN_141577660: runs the request against the target; reports success (1) when it produced a
// result, otherwise, when option bit 1 is set, resets the state, and reports failure (0).

struct RequestResult
{
    unsigned int value;
};

struct RequestRunner
{
    RequestResult FUN_141577660(unsigned int a_options, unsigned int a_arg1, unsigned int a_arg2);
    void FUN_1415753c0(RequestResult* a_out, void* a_target, bool a_flag, unsigned int a_arg1,
                       unsigned int a_arg2);
    void FUN_141572720();

    unsigned char pad00[0x20];
    void* target;
};

RequestResult RequestRunner::FUN_141577660(unsigned int a_options, unsigned int a_arg1, unsigned int a_arg2)
{
    RequestResult inner;
    FUN_1415753c0(&inner, target, static_cast<unsigned char>(a_options) & 1, a_arg1, a_arg2);
    RequestResult result;
    if (inner.value != 0) {
        result.value = 1;
        return result;
    }
    if (a_options & 2) {
        FUN_141572720();
    }
    result.value = 0;
    return result;
}
}   // namespace f4m_141577660

// @f4 0x1415776f0
namespace f4m_1415776f0 {
class ScrapAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Deallocate(void* memory, uint32_t size);
};

extern uint8_t DAT_14382a4d0;

struct ScrapArray {
    void FUN_1415776f0();

    void* data;
    uint32_t size;
    int32_t capacity;
    void* unk10;
};

// Empties the array and returns its 64-byte elements to the scrap allocator.
void ScrapArray::FUN_1415776f0() {
    size = 0;
    int32_t current = capacity;
    if (current >= 0) {
        uint32_t count = current & 0x3fffffff;
        reinterpret_cast<ScrapAllocator*>(&DAT_14382a4d0)->Deallocate(data, count * 64);
    }
    data = 0;
    capacity = 0x80000000;
    unk10 = 0;
}
}   // namespace f4m_1415776f0

// @f4 0x1415777c0
namespace f4m_1415777c0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1415777c0(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415777c0

// @f4 0x141577820
namespace f4m_141577820 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141577820(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141577820

// @f4 0x141577880
namespace f4m_141577880 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141577880(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141577880

// @f4 0x1415778e0
namespace f4m_1415778e0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_1415778e0(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        FUN_1414d7140(res, DAT_14382a4d0, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415778e0

// @f4 0x141577930
namespace f4m_141577930 {
void FUN_141577950(void* object, void* result, int count);

// src: reasoned; FUN_141577950 with the count doubled, returning the result pointer. Name unknown.
void* FUN_141577930(void* object, void* result, int count)
{
    FUN_141577950(object, result, count * 2);
    return result;
}
}   // namespace f4m_141577930

// @f4 0x141577950
namespace f4m_141577950 {
void FUN_1416550c0(void* destination, int value, int byteCount); // src: reasoned hkMemUtil::memSet

namespace hkcdDynamicTree
{
    struct AnisotropicMetric;

    struct __declspec(align(16)) CodecRawUlong
    {
        typedef hkUlong Index;
        union {
            Index m_nextFreeNode;
            float m_min[4];
        };
        float m_max[4];
        Index m_parent;
        Index m_children[2];
    };

    template <class Codec>
    class NodeArray : public hkArray<Codec, hkContainerHeapAllocator>
    {
    public:
        __forceinline void expandAndClear(int count)
        {
            const int oldSize = this->m_size;
            const int requestedSize = this->m_size + count;
            const int capacity = this->getCapacity();
            if (capacity < requestedSize) {
                const int doubledCapacity = capacity * 2;
                const int newCapacity = requestedSize < doubledCapacity ? doubledCapacity : requestedSize;
                hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, this, newCapacity, sizeof(Codec));
            }
            this->m_size += count;
            FUN_1416550c0(this->m_data + oldSize, 0, (this->m_size - oldSize) * sizeof(Codec));
        }
    };

    template <int Mode, class Metric, class Codec>
    class DynamicStorage
    {
    public:
        hkResult reserveNodes(int additionalNodes);

    private:
        NodeArray<Codec> m_nodes;
        typename Codec::Index m_firstFreeNode;
    };

    // src: PC_PDB_2019
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, CodecRawUlong>::reserveNodes(int additionalNodes)
    {
        if (additionalNodes) {
            const int firstNewNode = hkMath::max2(1, m_nodes.getSize());
            if (m_nodes.reserve(additionalNodes + 1 + m_nodes.getSize()) != HK_SUCCESS) {
                return HK_FAILURE;
            }

            m_nodes.expandAndClear(m_nodes.getCapacity() - m_nodes.getSize());

            const hkLong lastNewNode = static_cast<hkLong>(m_nodes.getSize() - 1);
            const hkLong firstNode = firstNewNode;
            hkLong node = firstNode;
            if (node <= lastNewNode) {
                int nextNode = firstNewNode + 1;
                do {
                    m_nodes.begin()[node].m_nextFreeNode =
                        node < lastNewNode ? static_cast<hkLong>(nextNode) : m_firstFreeNode;
                    ++node;
                    ++nextNode;
                } while (node <= lastNewNode);
            }
            m_firstFreeNode = firstNode;
        }
        return HK_SUCCESS;
    }
}
}   // namespace f4m_141577950

// @f4 0x141577a90
namespace f4m_141577a90 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141577a90 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141577a90 {
    uint8_t unk00[6];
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

// src: PC_PDB_2019 0x141577a90
template <>
void hkArray<Elem_141577a90, Alloc_141577a90>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141577a90::get(), this, newCap, static_cast<int>(sizeof(Elem_141577a90)));
    }
    m_size = n;
}
}   // namespace f4m_141577a90

// @f4 0x141577b20
namespace f4m_141577b20 {
// FUN_141577b20: calls virtual function 2 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141577b20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_141577b20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141577b20* inner;  // 48

    void FUN_141577b20();
};

void Object_141577b20::FUN_141577b20()
{
    inner->Unk02();
}
}   // namespace f4m_141577b20

// @f4 0x141577b30
namespace f4m_141577b30 {
void FUN_141577b30(uint32_t* bits, int index, uint32_t value)
{
    int wordIndex = index / 32;
    int bitIndex = index % 32;
    uint32_t mask = 1u << bitIndex;
    bits[wordIndex] = (bits[wordIndex] & ~mask) | (value << bitIndex);
}
}   // namespace f4m_141577b30

// @f4 0x141577b70
namespace f4m_141577b70 {
void FUN_141577b70(__m128 *destination, const __m128 *source) {
  __m128 first = source[0];
  destination[0] = first;
  __m128 second = source[1];
  destination[1] = second;
}
}   // namespace f4m_141577b70

// @f4 0x141577b80
namespace f4m_141577b80 {
// src: reasoned; bitwise AND of two 128-bit values into *result. Name unknown.
void FUN_141577b80(__m128i* result, const __m128i* a, const __m128i* b)
{
    *result = _mm_and_si128(*a, *b);
}
}   // namespace f4m_141577b80

// @f4 0x141577b90
namespace f4m_141577b90 {
// src: reasoned - assigns an indexed 64-bit slot after five leading slots.
void SetIndexedSlot(unsigned __int64* values, int index, unsigned __int64 value)
{
    values[static_cast<__int64>(index) + 5] = value;
}
}   // namespace f4m_141577b90

// @f4 0x141577ba0
namespace f4m_141577ba0 {
// Reasoned: interleaves the low bytes of two 128-bit values.
struct FUN_141577ba0_Vector
{
    void FUN_141577ba0(const FUN_141577ba0_Vector& a, const FUN_141577ba0_Vector& b);
    __m128i value;
};

void FUN_141577ba0_Vector::FUN_141577ba0(const FUN_141577ba0_Vector& a, const FUN_141577ba0_Vector& b)
{
    value = _mm_unpacklo_epi8(b.value, a.value);
}
}   // namespace f4m_141577ba0

// @f4 0x141577bb0
namespace f4m_141577bb0 {
// The array descriptor holds a fixed 32-byte header, an element count and a
// pointer to the element storage.
struct ArrayView {
    __m128 header0;
    __m128 header1;
    int32_t count;
    uint32_t field24;
    uint64_t field28;
    unsigned char* elements;
};

struct ArrayOwner {
    unsigned char* storage;
};

// Copies a source descriptor into a destination and points the destination at
// the corresponding run of six-byte elements in the owner's storage.
void FUN_141577bb0(ArrayOwner* owner, const ArrayView* src, ArrayView* dst)
{
    dst->count = src->count;
    int64_t offset = src->count;
    dst->elements = owner->storage + offset * 6;
    dst->header0 = src->header0;
    dst->header1 = src->header1;
}
}   // namespace f4m_141577bb0

// @f4 0x141577be0
namespace f4m_141577be0 {
// Two fields of a block, both filled from one signed value. The byte field holds seven bits taken
// from above the sixteenth bit of the value; the word field holds the low sixteen bits.
struct Fields
{
    uint8_t head[3];
    unsigned char seven;
    uint16_t low;
};

// FUN_141577be0  // src: unknown
//
// Splits a packed value between the two fields: the seven bits above the sixteenth go to the byte
// field, which leaves its own top bit clear, and the low sixteen bits go to the word field. The
// upper part is taken with a signed shift, so a negative value reaches the byte field as its own
// bits rather than as a wrapped-around magnitude.
void FUN_141577be0(Fields* fields, int packed)
{
    fields->seven = (unsigned char)((packed >> 16) & 0x7f);
    fields->low = (unsigned short)packed;
}
}   // namespace f4m_141577be0

// @f4 0x141577bf0
namespace f4m_141577bf0 {
// Two fields of a block, both filled from one signed value. The byte field sits at +3 and the word
// field at +4, so three bytes of the block precede them.
struct Fields
{
    uint8_t head[3];
    unsigned char tag;
    uint16_t low;
};

// FUN_141577bf0  // src: unknown
//
// Takes one signed value, drops its lowest bit, and splits what is left between the two fields: the
// low sixteen bits go to the word field, and the eight bits above the sixteenth go to the byte field
// with its top bit written as one. The routine at 0x141577be0 fills the same two fields from a value
// it does not shift, and writes that top bit as zero. The upper part here is taken with a signed
// shift, so a negative value reaches the byte field as its own bits rather than as a wrapped-around
// magnitude.
void FUN_141577bf0(Fields* fields, int packed)
{
    int shifted = packed >> 1;
    fields->tag = (unsigned char)((shifted >> 16) | 0x80);
    fields->low = (unsigned short)shifted;
}
}   // namespace f4m_141577bf0

// @f4 0x141577c10
namespace f4m_141577c10 {
struct hkIntVector
{
	__m128i m_quad;
	void setMergeHead8(const hkIntVector *a, const hkIntVector *b); // src: PDB 1.10.155
};

void hkIntVector::setMergeHead8(const hkIntVector *a, const hkIntVector *b)
{
	this->m_quad = _mm_unpacklo_epi8(a->m_quad, b->m_quad);
}
}   // namespace f4m_141577c10

// @f4 0x141577c20
namespace f4m_141577c20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_141577c20(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_141577c20

// @f4 0x141577c30
namespace f4m_141577c30 {
struct hknpCompoundShapeInstance
{
    char pad0[0x3c];
    int id;
    char pad1[0x80 - 0x40];
};

struct hknpCompoundShape
{
    char pad0[0x12];
    unsigned char bitsPerKey;
    char pad1[0x60 - 0x13];
    hkArray<hknpCompoundShapeInstance> instances;
};

struct hknpShapeKeyMask
{
    virtual void v0();
    virtual void v1();
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
};

struct hknpCompoundShapeKeyMask
{
    virtual void v0();
    virtual void v1();
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
};

struct hknpCompoundShapeInternalsKeyMask : hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_instanceMasks;
    hkArray<unsigned int> m_filter;
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
};

// src: PC_PDB_2019 0x141577c30
void hknpCompoundShapeInternalsKeyMask::setShapeKeyEnabled(unsigned int key, bool isEnabled)
{
    unsigned int bits = m_shape->bitsPerKey;
    short idx = (short)(key >> (32 - bits));
    hknpShapeKeyMask* instanceMask = m_instanceMasks[idx];
    if (instanceMask)
    {
        instanceMask->setShapeKeyEnabled(key << bits, isEnabled);
        return;
    }
    unsigned int* filter = m_filter.begin();
    int id = m_shape->instances[idx].id & 0xc0ffffff;
    int w = id / 32;
    int bit = id % 32;
    unsigned int mask = ~(1u << bit);
    unsigned int value = (unsigned int)isEnabled << bit;
    filter[w] = (filter[w] & mask) | value;
}
}   // namespace f4m_141577c30

// @f4 0x141577cd0
namespace f4m_141577cd0 {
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
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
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
    // src: PC_PDB_2019 0x141577cd0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<unsigned int, hkContainerHeapAllocator>::setSize(int n, unsigned int const& fill);
}   // namespace f4m_141577cd0

// @f4 0x141577d70
namespace f4m_141577d70 {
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
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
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

struct hknpShapeKeyMask;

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
    // src: PC_PDB_2019 0x141577d70
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator>::setSize(int n, hknpShapeKeyMask* const& fill);
}   // namespace f4m_141577d70

// @f4 0x141577e10
namespace f4m_141577e10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141577e10 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141577e10 {
    uint8_t unk00[6];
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

// src: PC_PDB_2019 0x141577e10
template <>
void hkArray<Elem_141577e10, Alloc_141577e10>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141577e10::get(), this, newCap, static_cast<int>(sizeof(Elem_141577e10)));
    }
    m_size = n;
}
}   // namespace f4m_141577e10

// @f4 0x141577e70
namespace f4m_141577e70 {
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
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void setSize(int size, const T& fill);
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
typedef unsigned __int64 CState;

// src: PC_PDB_2019 0x141577e70
template <>
void hkArray<CState, hkContainerHeapAllocator>::setSize(int size, const CState& fill) {
    reserve(size);
    const int numToFill = size - m_size;
    CState* dst = m_data + m_size;
    for (int i = 0; i < numToFill; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace f4m_141577e70

// @f4 0x141577f50
namespace f4m_141577f50 {
// src: PC_PDB_2019 0x141577f50
// Base layout of the container: data pointer, size, capacity (16 bytes).
struct ArrBase
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
};

void FUN_141577f50(ArrBase* this_, ArrBase* a)
{
    unsigned __int64 d = this_->unk00;
    this_->unk00 = a->unk00;
    a->unk00 = d;

    unsigned int c = this_->unk08;
    this_->unk08 = a->unk08;
    a->unk08 = c;

    unsigned int s = this_->unk0c;
    this_->unk0c = a->unk0c;
    a->unk0c = s;
}
}   // namespace f4m_141577f50

// @f4 0x141577f80
namespace f4m_141577f80 {
void FUN_141577f80(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace f4m_141577f80

// @f4 0x141577fb0
namespace f4m_141577fb0 {
extern uint64_t FUN_141577950(uint64_t, uint64_t, uint64_t);

int64_t FUN_141577fb0(int64_t *argument1,int *argument2)
{
  int value1;
  int64_t value2;
  int *value3;
  uint8_t buffer8 [8];

  if (argument1[2] == 0) {
    value3 = (int *)FUN_141577950((uint64_t)(argument1), (uint64_t)(buffer8), (uint64_t)(1));
    value1 = *value3;
    *argument2 = value1;
    if (value1 != 0) {
      return 0;
    }
  }
  else {
    *argument2 = 0;
  }
  value2 = argument1[2];
  argument1[2] = *(int64_t *)((int64_t)(int)value2 * 0x40 + *argument1);
  return value2;
}
}   // namespace f4m_141577fb0
