// src/f4staging/f4blk_141800000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1418023f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418023f0 {
// hkFourTransposedPointsf::setTransformedInverseDir  // src: PC_PDB_2019 0x1418023f0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Vector/hkFourTransposedPointsf.h and .inl).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.h (the members this file uses); a private
// stand-in until include/ has the class
class hkFourTransposedPointsf
{
public:
    void setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);
    __forceinline void _setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);
    __forceinline void dot3(hkVector4fParameter a, hkVector4f& dotOut) const;

    hkVector4f m_vertices[3];
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.inl
// The dot3 of each of the four points with a.
inline void hkFourTransposedPointsf::dot3(hkVector4fParameter a, hkVector4f& dotOut) const
{
    hkVector4f ax; ax.setBroadcast<0>(a);
    hkVector4f ay; ay.setBroadcast<1>(a);
    hkVector4f az; az.setBroadcast<2>(a);

    ax.mul(m_vertices[0]);
    ay.mul(m_vertices[1]);
    az.mul(m_vertices[2]);

    dotOut.setAdd(ax, ay);
    dotOut.add(az);
}

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.inl
// Sets this = Transpose(m) * v.
inline void hkFourTransposedPointsf::_setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    hkVector4f vDots0; v.dot3(m.getColumn<0>(), vDots0);
    hkVector4f vDots1; v.dot3(m.getColumn<1>(), vDots1);
    hkVector4f vDots2; v.dot3(m.getColumn<2>(), vDots2);

    m_vertices[0] = vDots0;
    m_vertices[1] = vDots1;
    m_vertices[2] = vDots2;
}

void hkFourTransposedPointsf::setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    _setTransformedInverseDir(m, v);
}
}   // namespace f4m_1418023f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418024d0
namespace f4m_1418024d0 {
void FUN_1418023f0(void* object, void* origin, void* offset);

struct Vec_1418024d0
{
    __declspec(align(16)) float components[4];
};

struct Object_1418024d0
{
    uint8_t unk000[0x30];
    __declspec(align(16)) float position[4];
};

void FUN_1418024d0(void* object, Object_1418024d0* actor, Vec_1418024d0* target)
{
    __m128 origin = *(__m128*)actor->position;
    __m128 a = _mm_shuffle_ps(origin, origin, 0);
    __m128 b = _mm_shuffle_ps(origin, origin, 0x55);
    __m128 c = _mm_shuffle_ps(origin, origin, 0xaa);

    __declspec(align(16)) float result[3][4];
    *(__m128*)result[0] = _mm_sub_ps(*(__m128*)target->components, a);
    *(__m128*)result[1] = _mm_sub_ps(*(__m128*)&target->components[4], b);
    *(__m128*)result[2] = _mm_sub_ps(*(__m128*)&target->components[8], c);

    FUN_1418023f0(object, actor, result);
}
}   // namespace f4m_1418024d0

// @f4 0x1418028e0
namespace f4m_1418028e0 {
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
    // src: PC_PDB_2019 0x1418028e0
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

class hkFourTransposedPointsf
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template hkFourTransposedPointsf* hkArrayBase<hkFourTransposedPointsf>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1418028e0

// @f4 0x141802950
namespace f4m_141802950 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141802950 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141802950
template <>
hkResult hkArrayBase<Elem_141802950>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141802950)));
    }
    return hkResult(0);
}
}   // namespace f4m_141802950

// @f4 0x141802a60
namespace f4m_141802a60 {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3]; // Three coordinate vectors holding four points.
    void _setTransformedInverseDir(hkMatrix3f const&, hkFourTransposedPointsf const&);
};

// src: PC_PDB_2019 0x141802a60
void hkFourTransposedPointsf::_setTransformedInverseDir(hkMatrix3f const& m, hkFourTransposedPointsf const& v)
{
    hkVector4f xX, xY, xZ;
    xX.setMul(v.m_vertices[0], m.getColumn<0>().getComponent<0>());
    xY.setMul(v.m_vertices[1], m.getColumn<0>().getComponent<1>());
    xZ.setMul(v.m_vertices[2], m.getColumn<0>().getComponent<2>());

    hkVector4f yX, yY, yZ;
    yX.setMul(v.m_vertices[0], m.getColumn<1>().getComponent<0>());
    yY.setMul(v.m_vertices[1], m.getColumn<1>().getComponent<1>());
    yZ.setMul(v.m_vertices[2], m.getColumn<1>().getComponent<2>());

    hkVector4f zX, zY, zZ;
    zX.setMul(v.m_vertices[0], m.getColumn<2>().getComponent<0>());
    zY.setMul(v.m_vertices[1], m.getColumn<2>().getComponent<1>());
    zZ.setMul(v.m_vertices[2], m.getColumn<2>().getComponent<2>());

    xX.add(xY);
    m_vertices[0].setAdd(xX, xZ);
    yX.add(yY);
    m_vertices[1].setAdd(yX, yZ);
    zX.add(zY);
    m_vertices[2].setAdd(zX, zZ);
}
}   // namespace f4m_141802a60

// @f4 0x141802b30
namespace f4m_141802b30 {
void FUN_1418023f0(void* object, void* origin, void* offset);

struct Vec_141802b30
{
    __declspec(align(16)) float components[4];
};

struct Actor_141802b30
{
    uint8_t unk000[0x30];
    __declspec(align(16)) float position[4];
};

void FUN_141802b30(void* object, Actor_141802b30* actor, Vec_141802b30* target)
{
    __m128 origin = *(__m128*)actor->position;
    __m128 a = _mm_shuffle_ps(origin, origin, 0);
    __m128 b = _mm_shuffle_ps(origin, origin, 0x55);
    __m128 c = _mm_shuffle_ps(origin, origin, 0xaa);

    __declspec(align(16)) float result[3][4];
    *(__m128*)result[0] = _mm_sub_ps(*(__m128*)target->components, a);
    *(__m128*)result[1] = _mm_sub_ps(*(__m128*)&target->components[4], b);
    *(__m128*)result[2] = _mm_sub_ps(*(__m128*)&target->components[8], c);

    FUN_1418023f0(object, actor, result);
}
}   // namespace f4m_141802b30

// @f4 0x141802b80
namespace f4m_141802b80 {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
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

class hkFourTransposedPointsf
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    // src: PC_PDB_2019 0x141802b80
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkFourTransposedPointsf* hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_141802b80

// @f4 0x141802e10
namespace f4m_141802e10 {
extern unsigned long DAT_145b02960;

void* FUN_141802ce0(void* object);

struct ThreadContext2e10_141802e10 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

struct Allocator2e10_141802e10 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

void* FUN_141802e10()
{
    void* tls = TlsGetValue(DAT_145b02960);
    ThreadContext2e10_141802e10* context = (ThreadContext2e10_141802e10*)tls;
    Allocator2e10_141802e10* allocator = (Allocator2e10_141802e10*)context->unk58;
    void* result = allocator->unk08(0x110);
    if (result != 0)
        return FUN_141802ce0(result);
    return 0;
}
}   // namespace f4m_141802e10

// @f4 0x141802e60
namespace f4m_141802e60 {
class Allocator_141802e60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0[];
extern void* DAT_142c4a7c0;

struct PairBuffer_141802e60 {
    const void* const* vtable;
    uint8_t unk08[0xf8];
    void* data;
    uint32_t unk108;
    int32_t count;
};

void FUN_141802e60(PairBuffer_141802e60* buffer)
{
    int32_t count = buffer->count;
    buffer->unk108 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator_141802e60* allocator = reinterpret_cast<Allocator_141802e60*>(DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141802e60

// @f4 0x141802ed0
namespace f4m_141802ed0 {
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

void FUN_141802ed0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141802ed0

// @f4 0x141802f00
namespace f4m_141802f00 {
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

void FUN_141802f00(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141802f00

// @f4 0x141802f50
namespace f4m_141802f50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141802e60(void* self);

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

hkObj* target_141802f50(hkObj* self, uint32_t flags) {
    FUN_141802e60(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x110 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141802f50
