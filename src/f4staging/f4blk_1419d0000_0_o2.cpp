// src/f4staging/f4blk_1419d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>
#include <Windows.h>

// @f4 0x1419d07b0
namespace f4m_1419d07b0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;

struct hkResult
{
    int m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkReferencedObject;
class hkDisplayGeometryBuilder;

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
    hkVector4f& operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
        return *this;
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        mask = _mm_shuffle_epi32(mask, 0);
        m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
    }

    __m128 m_quad;
};

class hkTransformf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_translation;
};

// hkVector4f constant HK_QUADREAL_MAX and hkTransformf::getIdentity()
extern const hkVector4f DAT_143828660;
extern const hkTransformf DAT_143828620;

class hkAabb
{
public:
    void setEmpty()
    {
        m_min = DAT_143828660;
        m_max.setNeg4(DAT_143828660);
    }

    hkVector4f m_min;
    hkVector4f m_max;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    // Slot 35: adds geometry built on demand by the builder, keyed by hash, with its bounds, color and transform.
    virtual hkResult addGeometryHashWithBounds(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash,
                                               const hkAabb& aabb, hkColor::Argb color, const hkTransformf& transform, hkUlong id, int tag);

    hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash, hkUlong id, int tag);
};

// Adds hashed lazily-built geometry with empty bounds, no color and the identity transform.
// src: PC_PDB_2019 0x1419d07b0
hkResult hkDebugDisplayHandler::addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash, hkUlong id, int tag)
{
    hkAabb dummy;
    dummy.setEmpty();
    return addGeometryHashWithBounds(source, builder, hash, dummy, 0, DAT_143828620, id, tag);
}
}   // namespace f4m_1419d07b0

// @f4 0x1419d0850
namespace f4m_1419d0850 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1419d0850 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_1419d0850(int count)
{
    hkLifoAllocator_1419d0850* stack = (hkLifoAllocator_1419d0850*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 64);
}
}   // namespace f4m_1419d0850

// @f4 0x1419d08a0
namespace f4m_1419d08a0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void blockFree(void* p, int rounded)
    {
        int size = (rounded + 15) & 0xfffffff0;
        if (rounded > m_slabSize || (char*)p + size != (char*)m_cur || m_firstNonLifoEnd == p)
            slowBlockFree(p, size);
        else
            m_cur = p;
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

struct hkMatrix4f
{
    float m[16];
};

template<typename T>
void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x1419d08a0
template<>
void hkDeallocateStack<hkMatrix4f>(hkMatrix4f* ptr, int n)
{
    int rounded = (n * (int)sizeof(hkMatrix4f) + 127) & 0xffffff80;
    static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960))->blockFree(ptr, rounded);
}
}   // namespace f4m_1419d08a0

// @f4 0x1419d09b0
namespace f4m_1419d09b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class hkMatrix4f {
    float elements[16];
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

// src: PC_PDB_2019 0x1419d09b0
template <>
hkLocalBuffer<hkMatrix4f>::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    m_data = static_cast<hkMatrix4f*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMatrix4f))));
    m_size = capacity;
}
}   // namespace f4m_1419d09b0

// @f4 0x1419d0a20
namespace f4m_1419d0a20 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0a20)

struct hkMemoryAllocator_1419d0a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419d0a20 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0a20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0a20<Elem_1419d0a20>;
}   // namespace f4m_1419d0a20

// @f4 0x1419d0a90
namespace f4m_1419d0a90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0a90)

struct hkMemoryAllocator_1419d0a90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419d0a90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0a90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0a90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0a90<Elem_1419d0a90>;
}   // namespace f4m_1419d0a90

// @f4 0x1419d0af0
namespace f4m_1419d0af0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0af0)

struct hkMemoryAllocator_1419d0af0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419d0af0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0af0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0af0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0af0<Elem_1419d0af0>;
}   // namespace f4m_1419d0af0

// @f4 0x1419d0b50
namespace f4m_1419d0b50 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

class hkMatrix4f {
    float elements[16];
};

// src: PC_PDB_2019 0x1419d0b50
template <>
hkLocalBuffer<hkMatrix4f>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMatrix4f)) + 127) & ~127;
    hkMatrix4f* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_1419d0b50

// @f4 0x1419d0c00
namespace f4m_1419d0c00 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419d0c00(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419d0c00

// @f4 0x1419d0c90
namespace f4m_1419d0c90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0c90)

struct hkMemoryAllocator_1419d0c90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419d0c90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419d0c90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419d0c90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419d0c90<Elem_1419d0c90>;
}   // namespace f4m_1419d0c90
