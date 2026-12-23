// src/f4staging/f4blk_1418e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1418e90a0
namespace f4m_1418e90a0 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void FUN_141871230(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDisplayGeometry;

template<typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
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
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e90a0
void hkDebugDisplay::displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayGeometry(geometries, transform, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e90a0

// @f4 0x1418e9160
namespace f4m_1418e9160 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void FUN_141871230(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDisplayGeometry;

template<typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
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
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e9160
void hkDebugDisplay::displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayGeometry(geometries, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e9160

// @f4 0x1418e9200
namespace f4m_1418e9200 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline const float& operator()(int i) const { return m_quad.m128_f32[i]; }
    __forceinline void set(float a, float b, float c, float d = 0.0f) { m_quad = _mm_setr_ps(a, b, c, d); }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void FUN_141871230(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDisplayGeometry;

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

template<typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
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
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayAabb(const hkAabb& aabb, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// The twelve edges of the box.
// src: PC_PDB_2019 0x1418e9200
void hkDebugDisplay::displayAabb(const hkAabb& aabb, hkColor::Argb color, int id, int tag)
{
    hkVector4f lines[24];
    lines[0].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2));
    lines[1].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2));
    lines[2].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2));
    lines[3].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2));
    lines[4].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2));
    lines[5].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2));
    lines[6].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2));
    lines[7].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2));
    lines[8].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2));
    lines[9].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2));
    lines[10].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2));
    lines[11].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2));
    lines[12].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2));
    lines[13].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2));
    lines[14].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2));
    lines[15].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2));
    lines[16].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2));
    lines[17].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2));
    lines[18].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2));
    lines[19].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2));
    lines[20].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2));
    lines[21].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2));
    lines[22].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2));
    lines[23].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2));

    for (int i = 0; i < 24; i += 2)
        displayLine(lines[i], lines[i + 1], color, id, tag);
}
}   // namespace f4m_1418e9200

// @f4 0x1418e9420
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418e9420 {
#define g_vectorfConstants DAT_143828450

class hkDebugDisplay {
public:
    void displayAabb(const hkTransformf&, const hkAabb&, unsigned, int, int);
    void displayLine(const hkVector4f&, const hkVector4f&, unsigned, int, int);
};

// src: PC_PDB_2019 0x1418e9420
void hkDebugDisplay::displayAabb(const hkTransformf& transform, const hkAabb& aabb,
                                unsigned color, int id, int tag) {
    hkVector4f vertices[8];
    for (int i = 0; i < 8; ++i) {
        hkVector4f v;
        v.set((i & 1) ? aabb.m_max.getComponent<0>() : aabb.m_min.getComponent<0>(),
              (i & 2) ? aabb.m_max.getComponent<1>() : aabb.m_min.getComponent<1>(),
              (i & 4) ? aabb.m_max.getComponent<2>() : aabb.m_min.getComponent<2>(),
              hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        vertices[i]._setTransformedPos(transform, v);
    }
    displayLine(vertices[0], vertices[1], color, id, tag);
    displayLine(vertices[1], vertices[3], color, id, tag);
    displayLine(vertices[3], vertices[2], color, id, tag);
    displayLine(vertices[2], vertices[0], color, id, tag);
    displayLine(vertices[4], vertices[5], color, id, tag);
    displayLine(vertices[5], vertices[7], color, id, tag);
    displayLine(vertices[7], vertices[6], color, id, tag);
    displayLine(vertices[6], vertices[4], color, id, tag);
    displayLine(vertices[0], vertices[4], color, id, tag);
    displayLine(vertices[1], vertices[5], color, id, tag);
    displayLine(vertices[2], vertices[6], color, id, tag);
    displayLine(vertices[3], vertices[7], color, id, tag);
}
}   // namespace f4m_1418e9420
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418e99e0
namespace f4m_1418e99e0 {
extern DWORD DAT_145b02960;

struct Object_1418e99e0 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct ThreadState_1418e99e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object_1418e99e0* allocator;
};

void FUN_1418e7380(void* arg);

void FUN_1418e99e0()
{
    void* tls = TlsGetValue(DAT_145b02960);
    ThreadState_1418e99e0* state = (ThreadState_1418e99e0*)((char*)tls + 0x58);
    void* result = (*(Object_1418e99e0**)state)->unk08(0x28);
    if (result != 0)
        FUN_1418e7380(result);
}
}   // namespace f4m_1418e99e0

// @f4 0x1418e9ab0
namespace f4m_1418e9ab0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e9ab0)

struct hkMemoryAllocator_1418e9ab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418e9ab0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418e9ab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e9ab0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e9ab0<Elem_1418e9ab0>;
}   // namespace f4m_1418e9ab0

// @f4 0x1418e9b20
namespace f4m_1418e9b20 {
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

void FUN_1418e9b20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418e9b20

// @f4 0x1418e9b50
namespace f4m_1418e9b50 {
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

void FUN_1418e9b50(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e9b50

// @f4 0x1418e9bb0
namespace f4m_1418e9bb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418e7410(void* self);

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

hkObj* target_1418e9bb0(hkObj* self, uint32_t flags) {
    FUN_1418e7410(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418e9bb0

// @f4 0x1418e9c10
namespace f4m_1418e9c10 {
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

void FUN_1418e9c10(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1418e9c10

// @f4 0x1418e9c70
namespace f4m_1418e9c70 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkDebugDisplayHandler;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418e9c70
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkDebugDisplayHandler*>::_pushBack(hkMemoryAllocator& alloc, hkDebugDisplayHandler* const& t);
}   // namespace f4m_1418e9c70

// @f4 0x1418e9cd0
namespace f4m_1418e9cd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e9cd0)

struct hkMemoryAllocator_1418e9cd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418e9cd0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418e9cd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e9cd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e9cd0<Elem_1418e9cd0>;
}   // namespace f4m_1418e9cd0

// @f4 0x1418e9e10
namespace f4m_1418e9e10 {
// FUN_1418e9e10: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1418e9e10(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1418e9e10(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1418e9e10(const uint64_t& t);
}   // namespace f4m_1418e9e10

// @f4 0x1418e9ea0
namespace f4m_1418e9ea0 {
extern int DAT_145b07bd0;
extern void* DAT_145b07bc8;

extern void* DAT_142dd4090;
extern void* DAT_142dd40b8;
extern void* DAT_142dd4108;

void FUN_1418e9fd0();
void FUN_1418e74b0(void* list, void* item);

struct Object_1418e9ea0
{
    void* vtable0;              
    uint32_t unk08;             
    uint32_t unk0c;
    void* vtable10;             
    uint8_t unk18;              
    uint8_t unk19[0x27];
    void* vtable40;             
};

Object_1418e9ea0* FUN_1418e9ea0(Object_1418e9ea0* object)
{
    object->unk08 = 0xffff0001;
    object->unk18 = 1;
    object->vtable0 = &DAT_142dd4090;
    object->vtable10 = &DAT_142dd40b8;
    object->vtable40 = &DAT_142dd4108;

    if (DAT_145b07bd0 == 0)
        FUN_1418e9fd0();

    FUN_1418e74b0(DAT_145b07bc8, &object->vtable40);
    return object;
}
}   // namespace f4m_1418e9ea0

// @f4 0x1418e9f10
namespace f4m_1418e9f10 {
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142dd3f18[];
extern uint8_t DAT_142dd4048[];
extern uint8_t DAT_142dd4090[];
extern uint8_t DAT_142dd40b8[];
extern uint8_t DAT_142dd4108[];
extern uint64_t DAT_145b07bc8;
extern void FUN_1418e7530(uint64_t, uint64_t);

void FUN_1418e9f10(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dd4090);
  argument1[2] = reinterpret_cast<uint64_t>(DAT_142dd40b8);
  argument1[8] = reinterpret_cast<uint64_t>(DAT_142dd4108);
  FUN_1418e7530((uint64_t)(DAT_145b07bc8), (uint64_t)(argument1 + 8));
  argument1[8] = reinterpret_cast<uint64_t>(DAT_142dd3f18);
  argument1[2] = reinterpret_cast<uint64_t>(DAT_142dd4048);
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_1418e9f10

// @f4 0x1418e9f80
namespace f4m_1418e9f80 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t FUN_1418e9ea0(uint64_t);

int64_t FUN_1418e9f80(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 != 0) {
    value1 = FUN_1418e9ea0((uint64_t)(value1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_1418e9f80

// @f4 0x1418e9fd0
namespace f4m_1418e9fd0 {
extern int DAT_145b07bd0;
extern void* DAT_145b0a1a0;
void FUN_1418e9f80();
int FUN_1419d0ef0(void*, const char*, void (*)());

void FUN_1418e9fd0()
{
    DAT_145b07bd0 = FUN_1419d0ef0(DAT_145b0a1a0, "Debug Display", FUN_1418e9f80);
}
}   // namespace f4m_1418e9fd0
