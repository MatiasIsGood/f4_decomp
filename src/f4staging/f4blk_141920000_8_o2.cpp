// src/f4staging/f4blk_141920000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141928010
namespace f4m_141928010 {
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

void FUN_141928010(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141928010

// @f4 0x141928060
namespace f4m_141928060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141927fd0(void* self);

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

hkObj* target_141928060(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141928060

// @f4 0x1419280f0
namespace f4m_1419280f0 {
struct Pair16_1419280f0
{
    uint64_t low;                   
    uint64_t high;                  
};

struct Shape_1419280f0
{
    __m128 field00;                 
    __m128 field10;                 
    __m128 field20;                 
    __m128 field30;                 
    uint32_t field40;               
    uint32_t unk44;                 
    uint64_t unk48;                 
    Pair16_1419280f0 field50;       
    uint32_t field60;               
    uint32_t unk64;                 
};

struct Object_1419280f0
{
    void** vtable;                  
    uint32_t field08;               
    uint32_t unk0c;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    Shape_1419280f0 shape;          
};

extern "C" {
extern void* DAT_142dd50d8[];
extern void* DAT_142dd5110[];
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern uint8_t DAT_143828650;
void FUN_1416a3850(Shape_1419280f0* shape, uint8_t* data);
}

Object_1419280f0* FUN_1419280f0(Object_1419280f0* object, const __m128* vec, uint32_t value)
{
    object->field08 = 0xffff0001;
    object->unk10 = 0;
    object->shape.field40 = 1;
    object->vtable = DAT_142dd50d8;

    void** sphereVtable = DAT_142dd5110;
    Shape_1419280f0* shape = &object->shape;

    shape->field00 = DAT_143828620;
    shape->field10 = DAT_143828630;
    shape->field20 = DAT_143828640;
    shape->field30 = _mm_setzero_ps();

    object->vtable = sphereVtable;

    __m128 incoming = *vec;
    shape->field60 = value;
    memcpy(&shape->field50, &incoming, 16);

    FUN_1416a3850(shape, &DAT_143828650);

    shape->field30 = *vec;
    return object;
}
}   // namespace f4m_1419280f0

// @f4 0x1419281a0
namespace f4m_1419281a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

template <class T> struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    hkReferencedObject() throw() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;      // 0x08
};

// src: RTTI.
struct hkGeometry : public hkReferencedObject
{
    hkGeometry() throw() {}
    virtual ~hkGeometry();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
    }

    hkArray<int> m_vertices;                // 0x10
    hkArray<int> m_triangles;               // 0x20
};

class hkSimdFloat32
{
public:
    float toFloat() const { return _mm_cvtss_f32(m_real); }
    __m128 m_real;
};

class hkSphere
{
public:
    __m128 m_pos;
    hkSimdFloat32 getRadiusSimd() const
    {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(m_pos, m_pos, 0xff);
        return r;
    }
};

class hkDisplayGeometry
{
public:
    virtual ~hkDisplayGeometry();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void buildGeometry() = 0;

    char pad08[8];
    hkGeometry* m_geometry;                 // 0x10
    char pad18[0x58];
};

void FUN_1419289b0(hkGeometry* geometry, int triangleIndex, float radius, int subdivisions);   // _subdivideRecursive

class hkDisplaySphere : public hkDisplayGeometry
{
public:
    static void buildIcosahedron(hkGeometry& geometry, const hkSimdFloat32& radius);
    virtual void buildGeometry();

    hkSphere m_sphere;                      // 0x70
    int m_subdivisions;                     // 0x80
};

// src: PC_PDB_2019 0x1419281a0
void hkDisplaySphere::buildGeometry()
{
    m_geometry = new hkGeometry();
    hkSimdFloat32 r = m_sphere.getRadiusSimd();
    float radius = r.toFloat();
    buildIcosahedron(*m_geometry, r);
    int numTriangles = m_geometry->m_triangles.m_size;
    for (int i = 0; i < numTriangles; i++)
        FUN_1419289b0(m_geometry, i, radius, m_subdivisions);
}
}   // namespace f4m_1419281a0

// @f4 0x1419289b0
namespace f4m_1419289b0 {
struct hkGeometry : public hkReferencedObject {
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};

// src: PC_PDB_2019 0x1419289b0
void _subdivideRecursive(hkGeometry *geometry, int triIndex, float radius,
                         int recursionsLeft) {
  if (recursionsLeft == 0)
    return;
  for (int i = 0; i != recursionsLeft; ++i) {
    int firstVertex = geometry->m_vertices.getSize();
    int firstTriangle = geometry->m_triangles.getSize();
    geometry->m_vertices.expandBy(3);
    geometry->m_triangles.expandBy(3);

    hkGeometry::Triangle &t = geometry->m_triangles[triIndex];
    hkSimdFloat32 r = hkSimdFloat32::fromFloat(radius);
    const hkVector4f &a = geometry->m_vertices[t.m_a];
    const hkVector4f &b = geometry->m_vertices[t.m_b];
    const hkVector4f &c = geometry->m_vertices[t.m_c];

    hkVector4f &ab = geometry->m_vertices[firstVertex];
    hkVector4f &bc = geometry->m_vertices[firstVertex + 1];
    hkVector4f &ca = geometry->m_vertices[firstVertex + 2];

    ab.setAdd(b, a);
    ab.normalize<3>();
    ab.mul(r);
    bc.setAdd(c, b);
    bc.normalize<3>();
    bc.mul(r);
    ca.setAdd(c, a);
    ca.normalize<3>();
    ca.mul(r);

    hkGeometry::Triangle &t0 = geometry->m_triangles[firstTriangle];
    hkGeometry::Triangle &t1 = geometry->m_triangles[firstTriangle + 1];
    hkGeometry::Triangle &t2 = geometry->m_triangles[firstTriangle + 2];

    t0.m_a = t.m_a;
    t0.m_b = firstVertex;
    t0.m_c = firstVertex + 2;
    t1.m_a = firstVertex;
    t1.m_b = t.m_b;
    t1.m_c = firstVertex + 1;
    t2.m_a = firstVertex + 2;
    t2.m_b = firstVertex + 1;
    t2.m_c = t.m_c;

    t.m_a = firstVertex;
    t.m_b = firstVertex + 1;
    t.m_c = firstVertex + 2;

    int childDepth = recursionsLeft - 1 - i;
    _subdivideRecursive(geometry, firstTriangle, radius, childDepth);
    _subdivideRecursive(geometry, firstTriangle + 1, radius, childDepth);
    _subdivideRecursive(geometry, firstTriangle + 2, radius, childDepth);
  }
}
}   // namespace f4m_1419289b0

// @f4 0x141928db0
namespace f4m_141928db0 {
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

void FUN_141928db0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141928db0

// @f4 0x141928e00
namespace f4m_141928e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141927fd0(void* self);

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

hkObj* target_141928e00(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141928e00

// @f4 0x141928e60
namespace f4m_141928e60 {
struct hkDisplayCapsule;
struct Object2;
struct Object3;

struct hkDisplayCapsule
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    int m60; // +0x60
    uint8_t pad64[0xc];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    float m_radius; // +0x90
    int m_numSides; // +0x94
    int m_numHeightSegments; // +0x98
};

struct Object2
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};


extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern unsigned char DAT_142dd50d8[];
extern unsigned char DAT_142dd5258[];

hkDisplayCapsule* FUN_141928e60(hkDisplayCapsule* apThis, Object2* top, Object3* bottom, float radius, int numSides, int numHeightSegments)
{
    apThis->m8 = 0xffff0001;
    apThis->m10 = 0;
    apThis->m60 = 8;
    (&apThis->m0)[0] = DAT_142dd50d8;
    apThis->m20 = DAT_143828620;
    apThis->m30 = DAT_143828630;
    apThis->m40 = DAT_143828640;
    apThis->m50 = _mm_setzero_ps();
    (&apThis->m0)[0] = DAT_142dd5258;
    apThis->m_numSides = numSides;
    apThis->m_numHeightSegments = numHeightSegments;
    apThis->m70 = (&top->m0)[0];
    __m128 value2 = (&bottom->m0)[0];
    apThis->m_radius = radius;
    apThis->m80 = value2;
    return apThis;
}
}   // namespace f4m_141928e60

// @f4 0x141928ef0
namespace f4m_141928ef0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* __restrict m58;
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* __restrict m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    int m18;
    unsigned int m1c;
    void* __restrict m20;
    int m28;
    int m2c;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x58];
    uint8_t m70;
    uint8_t pad71[0xf];
    uint8_t m80;
    uint8_t pad81[0xf];
    float m90;
    int m98;
    int m94;
};

extern int DAT_145b02960;
extern unsigned char DAT_142c68178[];
extern unsigned char DAT_143828620[];
void FUN_1418319c0(void*, void*, float, int, int, void*, Object3*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_141928ef0(Object4* apArg1)
{
    Object3* __restrict value3;
    Object3* __restrict result2 = (Object3*)((Object*)TlsGetValue(DAT_145b02960))->m58->vf1(0x30);
    if (0 != result2) {
        result2->m8 = 0xffff0001;
        result2->m0 = DAT_142c68178;
        (&result2->m1c)[0] = 0x80000000;
        (&result2->m10)[0] = 0;
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        (&result2->m2c)[0] = 0x80000000;
        value3 = result2;
    } else {
        value3 = 0;
    }
    int value4 = apArg1->m98;
    float value5 = apArg1->m90;
    apArg1->m10 = value3;
    FUN_1418319c0(&apArg1->m70, &apArg1->m80, value5, (apArg1->m94), value4, (DAT_143828620), value3);
}
}   // namespace f4m_141928ef0
