// src/f4staging/f4blk_141920000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141929210
namespace f4m_141929210 {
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

void FUN_141929210(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141929210

// @f4 0x141929260
namespace f4m_141929260 {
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

hkObj* target_141929260(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141929260

// @f4 0x1419292c0
namespace f4m_1419292c0 {
// addr: 0x1419292c0
// src: reasoned constructor sequence

extern void* DAT_142dd50d8[];
extern void* DAT_142dd5290[];
extern "C" const __m128 DAT_143828620;
extern "C" const __m128 DAT_143828630;
extern "C" const __m128 DAT_143828640;

struct DisplayConvex_1419292c0
{
    void* vtbl;
    int32_t f08;
    void* f10;
    char pad18[8];
    __m128 f20;
    __m128 f30;
    __m128 f40;
    __m128 f50;
    int32_t f60;
};

DisplayConvex_1419292c0* FUN_1419292c0(DisplayConvex_1419292c0* self, void* geom)
{
    self->f10 = 0;
    self->f08 = 0xffff0001;
    self->f60 = 6;
    self->vtbl = DAT_142dd50d8;
    __m128* p = &self->f20;
    p[0] = DAT_143828620;
    p[1] = DAT_143828630;
    p[2] = DAT_143828640;
    p[3] = _mm_setzero_ps();
    self->vtbl = DAT_142dd5290;
    self->f10 = geom;
    return self;
}
}   // namespace f4m_1419292c0

// @f4 0x141929320
namespace f4m_141929320 {
// src: PC_PDB_2019 (hkDisplayConvex), 112 bytes
class hkDisplayConvex {
public:
    virtual void buildGeometry();
};

// The base display object draws no geometry.
// src: PC_PDB_2019 0x141929320
void hkDisplayConvex::buildGeometry()
{
}
}   // namespace f4m_141929320

// @f4 0x141929330
namespace f4m_141929330 {
class hkGeometry : public hkReferencedObject {
public:
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
class hkDisplayGeometry : public hkReferencedObject {
protected:
  hkGeometry *m_geometry;
  hkTransformf m_transform;
  int m_type;
};
class hkDisplayConvex : public hkDisplayGeometry {
public:
  virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &lines,
                                    hkMemoryAllocator &a);
};
// src: PC_PDB_2019 0x141929330
void hkDisplayConvex::getWireframeGeometry(hkArrayBase<hkVector4f> &lines,
                                           hkMemoryAllocator &a) {
  if (!m_geometry)
    return;
  for (int i = m_geometry->m_triangles.getSize() - 1; i >= 0; --i) {

    int va = m_geometry->m_triangles[i].m_a;
    int vb = m_geometry->m_triangles[i].m_b;
    int vc = m_geometry->m_triangles[i].m_c;
    lines._pushBack(a, m_geometry->m_vertices[va]);
    lines._pushBack(a, m_geometry->m_vertices[vb]);
    lines._pushBack(a, m_geometry->m_vertices[va]);
    lines._pushBack(a, m_geometry->m_vertices[vc]);
    lines._pushBack(a, m_geometry->m_vertices[vb]);
    lines._pushBack(a, m_geometry->m_vertices[vc]);
  }
}
}   // namespace f4m_141929330

// @f4 0x141929550
namespace f4m_141929550 {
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

void FUN_141929550(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141929550

// @f4 0x1419295a0
namespace f4m_1419295a0 {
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

hkObj* target_1419295a0(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419295a0

// @f4 0x141929670
namespace f4m_141929670 {
// addr: 0x141929670
// src: reasoned constructor sequence (display geometry base, then AABB extents)

extern void* DAT_142dd50d8[];
extern void* DAT_142dd52c8[];
extern "C" const __m128 DAT_143828620;
extern "C" const __m128 DAT_143828630;
extern "C" const __m128 DAT_143828640;

struct Vector4_141929670
{
    __m128 m_quad;
};

struct DisplayGeometry_141929670
{
    DisplayGeometry_141929670(int32_t type) : f08(0xffff0001), f10(0), f60(type)
    {
        vtbl = DAT_142dd50d8;
        __m128* p = &f20;
        p[0] = DAT_143828620;
        p[1] = DAT_143828630;
        p[2] = DAT_143828640;
        p[3] = _mm_setzero_ps();
    }

    void* vtbl;
    int32_t f08;
    void* f10;
    char pad18[8];
    __m128 f20;
    __m128 f30;
    __m128 f40;
    __m128 f50;
    int32_t f60;
};

struct DisplayAABBBase_141929670 : public DisplayGeometry_141929670
{
    DisplayAABBBase_141929670() : DisplayGeometry_141929670(3)
    {
        vtbl = DAT_142dd52c8;
    }
};

struct DisplayAABB_141929670 : public DisplayAABBBase_141929670
{
    DisplayAABB_141929670(const Vector4_141929670& min, const Vector4_141929670& max);

    Vector4_141929670 m_minExtent;
    Vector4_141929670 m_maxExtent;
};

DisplayAABB_141929670::DisplayAABB_141929670(const Vector4_141929670& min, const Vector4_141929670& max)
    : m_minExtent(min), m_maxExtent(max)
{
}
}   // namespace f4m_141929670

// @f4 0x1419296e0
#pragma push_macro("_reserve")
namespace f4m_1419296e0 {
#define _reserve FUN_1414d7140
#undef _reserve
extern unsigned char DAT_142c68178[], DAT_14382a4d0[];
extern int DAT_145b02960;
struct Triangle { int a,b,c,material; };
struct Geometry {
    Geometry() : reference(0xffff0001), vtable(DAT_142c68178) {}
    void* vtable; // +0x00
    unsigned reference; // +0x08
    hkArray<hkVector4f> vertices; // +0x10
    hkArray<Triangle> triangles; // +0x20
};
struct Router {
    void* m_stack[11]; // +0x00
    hkMemoryAllocator* heap; // +0x58
};
struct hkDisplayAABB {
    void* vtable; // +0x00
    uint64_t reference; // +0x08
    Geometry* m_geometry; // +0x10
    void* m_parent; // +0x18
    hkTransformf m_transform; // +0x20
    void* m_displayType; // +0x60
    void* m_userData; // +0x68
    hkVector4f m_minExtent; // +0x70
    hkVector4f m_maxExtent; // +0x80
    void FUN_1419296e0();
};
struct Object;
void FUN_1414d7140(void*,void*,Object*,int,int);
template<class T> static __forceinline T& append(hkArray<T>& a) { return *a._expandBy(*reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0),1); }
void hkDisplayAABB::FUN_1419296e0() {
    Router* router=static_cast<Router*>(TlsGetValue(static_cast<unsigned long>(DAT_145b02960)));
    Geometry* geometry=new (router->heap->blockAlloc(sizeof(Geometry))) Geometry;
    m_geometry=geometry;
    append(geometry->vertices).set(m_minExtent(0),m_minExtent(1),m_minExtent(2),0.0f);
    append(m_geometry->vertices).set(m_minExtent(0),m_minExtent(1),m_maxExtent(2),0.0f);
    append(m_geometry->vertices).set(m_maxExtent(0),m_minExtent(1),m_maxExtent(2),0.0f);
    append(m_geometry->vertices).set(m_maxExtent(0),m_minExtent(1),m_minExtent(2),0.0f);
    append(m_geometry->vertices).set(m_minExtent(0),m_maxExtent(1),m_minExtent(2),0.0f);
    append(m_geometry->vertices).set(m_minExtent(0),m_maxExtent(1),m_maxExtent(2),0.0f);
    append(m_geometry->vertices).set(m_maxExtent(0),m_maxExtent(1),m_maxExtent(2),0.0f);
    append(m_geometry->vertices).set(m_maxExtent(0),m_maxExtent(1),m_minExtent(2),0.0f);
    Triangle& face0=append(m_geometry->triangles);
    face0.a=0;
    face0.b=3;
    face0.c=1;
    face0.material=-1;
    Triangle& face1=append(m_geometry->triangles);
    face1.a=1;
    face1.b=3;
    face1.c=2;
    face1.material=-1;
    Triangle& face2=append(m_geometry->triangles);
    face2.a=2;
    face2.b=6;
    face2.c=5;
    face2.material=-1;
    Triangle& face3=append(m_geometry->triangles);
    face3.a=5;
    face3.b=1;
    face3.c=2;
    face3.material=-1;
    Triangle& face4=append(m_geometry->triangles);
    face4.a=5;
    face4.b=6;
    face4.c=4;
    face4.material=-1;
    Triangle& face5=append(m_geometry->triangles);
    face5.a=4;
    face5.b=6;
    face5.c=7;
    face5.material=-1;
    Triangle& face6=append(m_geometry->triangles);
    face6.a=7;
    face6.b=3;
    face6.c=0;
    face6.material=-1;
    Triangle& face7=append(m_geometry->triangles);
    face7.a=0;
    face7.b=4;
    face7.c=7;
    face7.material=-1;
    Triangle& face8=append(m_geometry->triangles);
    face8.a=0;
    face8.b=1;
    face8.c=4;
    face8.material=-1;
    Triangle& face9=append(m_geometry->triangles);
    face9.a=4;
    face9.b=1;
    face9.c=5;
    face9.material=-1;
    Triangle& face10=append(m_geometry->triangles);
    face10.a=2;
    face10.b=3;
    face10.c=6;
    face10.material=-1;
    Triangle& face11=append(m_geometry->triangles);
    face11.a=6;
    face11.b=3;
    face11.c=7;
    face11.material=-1;
}
}   // namespace f4m_1419296e0
#pragma pop_macro("_reserve")

// @f4 0x141929fc0
namespace f4m_141929fc0 {
class hkGeometry;
class hkDisplayGeometry : public hkReferencedObject {
protected:
    hkGeometry *m_geometry;
    hkTransformf m_transform;
    int m_type;
};
class hkDisplayAABB : public hkDisplayGeometry {
    hkVector4f m_minExtent, m_maxExtent;
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
};

// src: PC_PDB_2019 0x141929fc0
void hkDisplayAABB::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a)
{
    lines._setSize(a, 24);

    lines[0].set(m_minExtent(0), m_minExtent(1), m_minExtent(2));
    lines[1].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2));

    lines[2].set(m_minExtent(0), m_minExtent(1), m_minExtent(2));
    lines[3].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2));

    lines[4].set(m_minExtent(0), m_minExtent(1), m_minExtent(2));
    lines[5].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2));

    lines[6].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2));
    lines[7].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2));

    lines[8].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2));
    lines[9].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2));

    lines[10].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2));
    lines[11].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2));

    lines[12].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2));
    lines[13].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2));

    lines[14].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2));
    lines[15].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2));

    lines[16].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2));
    lines[17].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2));

    lines[18].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2));
    lines[19].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2));

    lines[20].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2));
    lines[21].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2));

    lines[22].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2));
    lines[23].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2));
}
}   // namespace f4m_141929fc0
