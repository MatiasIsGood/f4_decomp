// src/f4staging/f4blk_141ab0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141ab4370
namespace f4m_141ab4370 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class __declspec(align(32)) hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
    void getRows(hkVector4d& r0, hkVector4d& r1, hkVector4d& r2) const;

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

// The rows are the transposed columns; their w components are zero.
// src: PC_PDB_2019 0x141ab4370
void hkMatrix3d::getRows(hkVector4d& r0, hkVector4d& r1, hkVector4d& r2) const
{
    hkVector4d c0 = m_col0;
    hkVector4d c1 = m_col1;
    hkVector4d c2 = m_col2;
    const __m128d zero = _mm_setzero_pd();
    hkVector4d t0;
    hkVector4d t1;
    hkVector4d t2;
    t1.m_quad.xy = _mm_unpackhi_pd(c0.m_quad.xy, c1.m_quad.xy);
    t0.m_quad.xy = _mm_unpacklo_pd(c0.m_quad.xy, c1.m_quad.xy);
    t2.m_quad.xy = _mm_unpacklo_pd(c0.m_quad.zw, c1.m_quad.zw);
    t0.m_quad.zw = _mm_unpacklo_pd(c2.m_quad.xy, zero);
    t1.m_quad.zw = _mm_unpackhi_pd(c2.m_quad.xy, zero);
    t2.m_quad.zw = _mm_unpacklo_pd(c2.m_quad.zw, zero);
    r0 = t0;
    r1 = t1;
    r2 = t2;
}
}   // namespace f4m_141ab4370

// @f4 0x141ab4520
namespace f4m_141ab4520 {
struct __declspec(align(32)) hkVector4d {
    __m128d xy;
    __m128d zw;
};

struct hkMatrix3d {
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

template <typename T>
struct hkVector4UtilImpl {
    static void rotatePoints(const hkMatrix3d& matrix, const hkVector4d* vectorsIn, int numVectors, hkVector4d* vectorsOut);
};

// src: PC_PDB_2019 0x141ab4520
template <>
void hkVector4UtilImpl<double>::rotatePoints(const hkMatrix3d& matrix, const hkVector4d* vectorsIn, int numVectors, hkVector4d* vectorsOut) {
    hkVector4d c0 = matrix.m_col0;
    hkVector4d c1 = matrix.m_col1;
    hkVector4d c2 = matrix.m_col2;
    int i = numVectors - 1;
    do {
        const hkVector4d& v = vectorsIn[i];
        __m128d vx = _mm_unpacklo_pd(v.xy, v.xy);
        __m128d vy = _mm_unpackhi_pd(v.xy, v.xy);
        __m128d vz = _mm_unpacklo_pd(v.zw, v.zw);
        vectorsOut[i].xy = _mm_add_pd(_mm_add_pd(_mm_mul_pd(c1.xy, vy), _mm_mul_pd(c0.xy, vx)), _mm_mul_pd(c2.xy, vz));
        vectorsOut[i].zw = _mm_add_pd(_mm_add_pd(_mm_mul_pd(c1.zw, vy), _mm_mul_pd(c0.zw, vx)), _mm_mul_pd(c2.zw, vz));
    } while (--i >= 0);
}
}   // namespace f4m_141ab4520

// @f4 0x141ab49f0
namespace f4m_141ab49f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141ab49f0() {
}
}   // namespace f4m_141ab49f0

// @f4 0x141ab4a00
namespace f4m_141ab4a00 {
extern unsigned char DAT_145b0c920[];

void* FUN_141ab4a00()
{
    return DAT_145b0c920;
}
}   // namespace f4m_141ab4a00

// @f4 0x141ab4a10
namespace f4m_141ab4a10 {
extern unsigned char DAT_145b0c8d0[];

void* FUN_141ab4a10()
{
    return DAT_145b0c8d0;
}
}   // namespace f4m_141ab4a10

// @f4 0x141ab4a20
namespace f4m_141ab4a20 {
void FUN_1414b01b0(void* ptr);

void FUN_141ab4a20(void* object)
{
    if (object != 0)
        FUN_1414b01b0((uint8_t*)object + 0x10);
}
}   // namespace f4m_141ab4a20

// @f4 0x141ab4a40
namespace f4m_141ab4a40 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1414b01c0(void*);

void FUN_141ab4a40(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
}
}   // namespace f4m_141ab4a40

// @f4 0x141ab4a50
namespace f4m_141ab4a50 {
void FUN_141ac3260(void* object);

void FUN_141ab4a50(void* object)
{
    if (object != 0)
        FUN_141ac3260(object);
}
}   // namespace f4m_141ab4a50

// @f4 0x141ab4a70
namespace f4m_141ab4a70 {
void FUN_141a98ca0();

void FUN_141ab4a70(void)
{
    FUN_141a98ca0();
    return;
}
}   // namespace f4m_141ab4a70

// @f4 0x141ab4a80
namespace f4m_141ab4a80 {
// src: PC_PDB_2019 0x141ab4a80  hkEnum<hkxVertexDescription::DataUsage,unsigned short>::hkEnum<hkxVertexDescription::DataUsage,unsigned short>()
struct FUN_141ab4a80
{
    FUN_141ab4a80();
};

FUN_141ab4a80::FUN_141ab4a80()
{
}
}   // namespace f4m_141ab4a80

// @f4 0x141ab4a90
namespace f4m_141ab4a90 {
// src: PC_PDB_2019 0x141ab4a90  hkEnum<hkxVertexDescription::DataUsage,unsigned short>::hkEnum<hkxVertexDescription::DataUsage,unsigned short>()
struct FUN_141ab4a90
{
    FUN_141ab4a90();
};

FUN_141ab4a90::FUN_141ab4a90()
{
}
}   // namespace f4m_141ab4a90

// @f4 0x141ab4aa0
namespace f4m_141ab4aa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1414b01b0(void*);

void* FUN_141ab4aa0(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141ab4aa0

// @f4 0x141ab4ae0
namespace f4m_141ab4ae0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141ab4ae0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141ab4ae0

// @f4 0x141ab4b20
namespace f4m_141ab4b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a98ca0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141ab4b20(void* self, uint32_t flags) {
    FUN_141a98ca0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141ab4b20

// @f4 0x141ab4b70
namespace f4m_141ab4b70 {
extern void* DAT_142e071c8;

void FUN_141ac3260(void* self);

void* FUN_141ab4b70(void* self)
{
    *(void**)self = &DAT_142e071c8;
    FUN_141ac3260((char*)self + 0x78);
    return self;
}
}   // namespace f4m_141ab4b70

// @f4 0x141ab4f60
namespace f4m_141ab4f60 {
void FUN_141ab4f70();

void FUN_141ab4f60(void)
{
    FUN_141ab4f70();
    return;
}
}   // namespace f4m_141ab4f60

// @f4 0x141ab4f70
namespace f4m_141ab4f70 {
// src: PC_PDB_2019 0x141ab4f70

template <typename ENUM, typename STORAGE>
struct hkEnum {
    STORAGE m_storage;
    inline operator ENUM() const { return static_cast<ENUM>(m_storage); }
};

struct hkStringPtr {
    const char* m_stringAndFlags;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    unsigned __int64 m_memSizeAndFlags;
};

class hkxVertexDescription {
public:
    enum DataType {
        HKX_DT_NONE = 0,
        HKX_DT_UINT8 = 1,
        HKX_DT_INT16 = 2,
        HKX_DT_UINT32 = 3,
        HKX_DT_FLOAT = 4
    };

    enum DataUsage {
        HKX_DU_NONE = 0,
        HKX_DU_POSITION = 1
    };

    struct ElementDecl {
        unsigned int m_byteOffset;
        hkEnum<DataType, unsigned short> m_type;
        hkEnum<DataUsage, unsigned short> m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        hkStringPtr m_channelID;
    };
};

class hkxVertexBuffer : public hkReferencedObject {
public:
    struct VertexData {
        hkArray<float> m_vectorData;
        hkArray<float> m_floatData;
        hkArray<unsigned int> m_uint32Data;
        hkArray<unsigned short> m_uint16Data;
        hkArray<unsigned char> m_uint8Data;
        int m_numVerts;
        int m_vectorStride;
        int m_floatStride;
        int m_uint32Stride;
        int m_uint16Stride;
        int m_uint8Stride;
    };

    VertexData m_data;
    char m_desc[16];

    void* getVertexDataPtr(hkxVertexDescription::ElementDecl const& elem);
};

void* hkxVertexBuffer::getVertexDataPtr(hkxVertexDescription::ElementDecl const& elem) {
    char* p;
    switch (elem.m_type) {
    case hkxVertexDescription::HKX_DT_UINT8:
        p = (char*)m_data.m_uint8Data.m_data;
        break;
    case hkxVertexDescription::HKX_DT_INT16:
        p = (char*)m_data.m_uint16Data.m_data;
        break;
    case hkxVertexDescription::HKX_DT_UINT32:
        p = (char*)m_data.m_uint32Data.m_data;
        break;
    case hkxVertexDescription::HKX_DT_FLOAT:
        if (elem.m_numElements == 3 || elem.m_numElements == 4)
            p = (char*)m_data.m_vectorData.m_data;
        else if (elem.m_numElements < 3)
            p = (char*)m_data.m_floatData.m_data;
        else
            return 0;
        break;
    default:
        return 0;
    }
    return p + elem.m_byteOffset;
}
}   // namespace f4m_141ab4f70

// @f4 0x141ab4fe0
namespace f4m_141ab4fe0 {
class hkxVertexBuffer;
class hkxVertexDescription;
class hkxVertexBuffer {
public:
    void setNumVertices(int, hkxVertexDescription const &);
    void copy(hkxVertexBuffer const & other, bool resize);
    void copyVertex(hkxVertexBuffer const &, int, int);
};

void FUN_1416550a0(uint8_t *, uint8_t *, int);

bool FUN_141ac3270(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141ab4fe0
void hkxVertexBuffer::copy(hkxVertexBuffer const & other, bool resize)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&other;
    bool v1;
    uint32_t v2;

    v1 = FUN_141ac3270((uint8_t *)(self + 0x78),(uint8_t *)(a1 + 0x78)) ;
    if (resize) {
        ((hkxVertexBuffer *)(self))->setNumVertices(*(int *)(a1 + 0x60), *(hkxVertexDescription const *)((uint8_t *)(self + 0x78)));
    }
    if (v1) {
        v2 = *(uint32_t *)(self + 0x60);
        if (*(uint32_t *)(a1 + 0x60) < *(uint32_t *)(self + 0x60)) {
            v2 = *(uint32_t *)(a1 + 0x60);
        }
        if (*(int *)(self + 0x74) != 0) {
            FUN_1416550a0(*(uint8_t **)(self + 0x50),*(uint8_t **)(a1 + 0x50), *(int *)(self + 0x74) * v2);
        }
        if (*(int *)(self + 0x70) != 0) {
            FUN_1416550a0(*(uint8_t **)(self + 0x40),*(uint8_t **)(a1 + 0x40), *(int *)(self + 0x70) * v2);
        }
        if (*(int *)(self + 0x6c) != 0) {
            FUN_1416550a0(*(uint8_t **)(self + 0x30),*(uint8_t **)(a1 + 0x30), *(int *)(self + 0x6c) * v2);
        }
        if (*(int *)(self + 0x68) != 0) {
            FUN_1416550a0(*(uint8_t **)(self + 0x20),*(uint8_t **)(a1 + 0x20), *(int *)(self + 0x68) * v2);
        }
        if (*(int *)(self + 100) != 0) {
            FUN_1416550a0(*(uint8_t **)(self + 0x10),*(uint8_t **)(a1 + 0x10), *(int *)(self + 100) * v2);
        }
    }
    else {
        for (v2 = 0; v2 < *(uint32_t *)(a1 + 0x60); v2 = v2 + 1) {
            ((hkxVertexBuffer *)(self))->copyVertex(*(hkxVertexBuffer const *)(a1), v2, v2);
        }
    }
    return;
}
}   // namespace f4m_141ab4fe0
