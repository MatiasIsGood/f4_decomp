// src/f4staging/f4blk_141810000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141819230
namespace f4m_141819230 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14182ab70(void*);

void FUN_141819230(Object* apArg1)
{
    FUN_14182ab70(apArg1->m10);
}
}   // namespace f4m_141819230

// @f4 0x141819240
namespace f4m_141819240 {
struct hkVector4f {
  __m128 m_quad;
};

struct hkTransformf {
  hkVector4f m_rotation[3];
  hkVector4f m_translation;
};

struct hkgpConvexHullImpl;
void FUN_14182adb0(hkgpConvexHullImpl* a_impl, hkVector4f* a_result, hkVector4f const* a_projection, hkVector4f* a_halfExtents, hkTransformf* a_transform);

// src: PC_PDB_2019 0x141819240
struct hkgpConvexHull {
  void* unk00;
  void* unk08;
  hkgpConvexHullImpl* m_data;  // 10

  void getOrientedRectangle(hkVector4f const& projectionPlane, hkVector4f& halfExtents, hkTransformf& worldTransform) const;
};

void hkgpConvexHull::getOrientedRectangle(hkVector4f const& projectionPlane, hkVector4f& halfExtents, hkTransformf& worldTransform) const
{
  hkVector4f result[1];
  FUN_14182adb0(m_data, result, &projectionPlane, &halfExtents, &worldTransform);
}
}   // namespace f4m_141819240

// @f4 0x141819290
namespace f4m_141819290 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};


void* FUN_141819290(Object* apArg1)
{
    return &apArg1->m10->m100;
}
}   // namespace f4m_141819290

// @f4 0x1418192b0
namespace f4m_1418192b0 {
extern "C" {
    extern const char DAT_142dcb1b0[];
    extern const char DAT_142dcb200[];
}

struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x70];
    int m70;
    uint8_t pad74[0x174];
    int m1e8;
    uint8_t pad1ec[0x2];
    uint8_t m1ee;
};

class hkErrStream
{
public:
    virtual ~hkErrStream();
};

void FUN_1416de070(void* stream, void* buffer, int size);
int FUN_1416de030(int id, void* buffer, const char* file, int line);
void* FUN_14174d030(void* stream, const char* text);
void* FUN_14174d150(void* stream, unsigned int value);
void FUN_1416de130(void* stream);

int FUN_1418192b0(Object* apArg1)
{
    uint8_t buffer[0x200];
    uint8_t streamStorage[0x20];

    if (apArg1->m10->m1ee == 0)
    {
        Object2* value = apArg1->m10;
        FUN_1416de070(streamStorage, buffer, 0x200);
        void* stream = FUN_14174d030(streamStorage, "No index available (");
        stream = FUN_14174d150(stream, value->m1e8);
        FUN_14174d030(stream, DAT_142dcb1b0);
        int result = FUN_1416de030(0x79f9d886, buffer, DAT_142dcb200, 0x166);
        if (result != 0)
            __debugbreak();
        FUN_1416de130(streamStorage);
    }

    return apArg1->m10->m70;
}
}   // namespace f4m_1418192b0

// @f4 0x141819380
namespace f4m_141819380 {
struct Element_141819380
{
    uint64_t unk00;                  
    uint64_t unk08;                  
};

struct Inner_141819380
{
    uint8_t unk000[0x68];            
    Element_141819380* data;         
    uint8_t unk070[0x178];           
    uint32_t indexValue;             
    uint8_t unk1ec[2];               
    uint8_t flag;                    
};

struct Outer_141819380
{
    uint8_t unk000[0x10];            
    Inner_141819380* inner;          
};

struct StringBuilder_141819380
{
    uint8_t unk000[0x20];            
};

extern const char DAT_142dcb1b0[];
extern char DAT_142dcb200;
void FUN_1416de070(void*, void*, uint32_t);
void* FUN_14174d030(void*, const char*);
void* FUN_14174d150(void*, uint32_t);
uint32_t FUN_1416de030(uint32_t, void*, const void*, uint32_t);
void FUN_1416de130(void*);

Element_141819380* FUN_141819380(Outer_141819380* outer, int index)
{
    Inner_141819380* inner = outer->inner;
    if (!inner->flag)
    {
        StringBuilder_141819380 builder;
        char buffer[0x200];
        FUN_1416de070(&builder, buffer, 0x200);
        StringBuilder_141819380* result = reinterpret_cast<StringBuilder_141819380*>(FUN_14174d030(&builder, "No index available ("));
        result = reinterpret_cast<StringBuilder_141819380*>(FUN_14174d150(result, inner->indexValue));
        result = reinterpret_cast<StringBuilder_141819380*>(FUN_14174d030(result, DAT_142dcb1b0));
        if (FUN_1416de030(0x79f9d886, buffer, reinterpret_cast<const char*>(&DAT_142dcb200), 0x166) != 0)
            __debugbreak();
        FUN_1416de130(&builder);
    }
    return &outer->inner->data[index];
}
}   // namespace f4m_141819380

// @f4 0x141819440
namespace f4m_141819440 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};


int FUN_141819440(Object* apArg1)
{
    return apArg1->m10->m38;
}
}   // namespace f4m_141819440

// @f4 0x141819450
namespace f4m_141819450 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* FUN_141819450(Object* apArg1)
{
    return apArg1->m10->m30;
}
}   // namespace f4m_141819450

// @f4 0x141819460
namespace f4m_141819460 {
extern char DAT_142dcb198[];
extern char DAT_142dcb1b0[];
extern char DAT_142dcb200[];

struct hkErrStream_141819460 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct hkgpConvexHullImpl_141819460 {
    uint64_t unk000[0x1e8 / 8];
    int32_t index;
    uint8_t pad1ec[2];
    uint8_t hasIndex;
};

struct hkgpConvexHullResult_141819460 {
    uint64_t unk00[6];
    uint32_t unk30;
    int32_t result;
};

class hkReferencedObject {};

class hkgpConvexHull_819460 {
public:
    struct Vertex {};

private:
    hkReferencedObject base00;
    uint64_t pad08[1];
    hkgpConvexHullImpl_141819460* m_data;
    void* m_userData;
    void* m_userObject;

public:
    int getIndex(Vertex const* vertex) const;
};

extern "C" void FUN_1416de070(hkErrStream_141819460* stream, void* buffer, int size);
extern "C" hkErrStream_141819460* FUN_14174d030(hkErrStream_141819460* stream, const char* text);
extern "C" hkErrStream_141819460* FUN_14174d150(hkErrStream_141819460* stream, uint32_t value);
extern "C" int FUN_1416de030(uint32_t id, const char* message, const char* source, int line);
extern "C" void FUN_1416de130(hkErrStream_141819460* stream);

// src: PC_PDB_2019 0x141819460
int hkgpConvexHull_819460::getIndex(Vertex const* vertex) const
{
    hkgpConvexHullImpl_141819460* data = m_data;
    hkgpConvexHullResult_141819460* result = (hkgpConvexHullResult_141819460*)vertex;
    if (data->hasIndex == 0) {
        hkErrStream_141819460 stream;
        char buffer[0x200];
        FUN_1416de070(&stream, buffer, 0x200);
        hkErrStream_141819460* out = FUN_14174d030(&stream, DAT_142dcb198);
        out = FUN_14174d150(out, (uint32_t)data->index);
        FUN_14174d030(out, DAT_142dcb1b0);
        if (FUN_1416de030(0x79f9d886, buffer, DAT_142dcb200, 0x166))
            __debugbreak();
        FUN_1416de130(&stream);
        return result->result;
    }
    return result->result;
}
}   // namespace f4m_141819460

// @f4 0x141819520
namespace f4m_141819520 {
// src: PC_PDB_2019 0x141819520  hkgpConvexHull::getNext
void* FUN_141819520(void* self, void* vertex)
{
    return *(void**)vertex;
}
}   // namespace f4m_141819520

// @f4 0x141819530
namespace f4m_141819530 {
class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct Vertex;
    class IUserObject;

    hkVector4f getPosition(const Vertex* vertex) const;

private:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PC_PDB_2019 0x141819530
hkVector4f hkgpConvexHull::getPosition(const Vertex* vertex) const
{
    const unsigned char* impl = reinterpret_cast<const unsigned char*>(m_data);
    const hkVector4f& offset = *reinterpret_cast<const hkVector4f*>(impl + 0x110);
    const hkVector4f& scale = *reinterpret_cast<const hkVector4f*>(impl + 0x130);
    const unsigned char* storage = reinterpret_cast<const unsigned char*>(vertex);
    const int* quantized = reinterpret_cast<const int*>(storage + 0x20);
    hkIntVector coordinates;
    coordinates.set(quantized[0], quantized[1], quantized[2], 0);
    hkVector4f position;
    coordinates.convertS32ToF32(position);
    hkVector4f xyz;
    xyz.setXYZ_0(position);
    position.setAddMul(offset, xyz, scale);
    return position;
}
}   // namespace f4m_141819530

// @f4 0x141819590
namespace f4m_141819590 {
struct V_141819590 { char pad[16]; float v[4]; };
struct Obj_141819590 { const float* FUN_141819590(const V_141819590* v) const; };
const float* Obj_141819590::FUN_141819590(const V_141819590* v) const { return v->v; }
}   // namespace f4m_141819590

// @f4 0x1418195a0
namespace f4m_1418195a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    int m50; // +0x50
};


int FUN_1418195a0(Object* apArg1)
{
    return apArg1->m10->m50;
}
}   // namespace f4m_1418195a0

// @f4 0x1418195b0
namespace f4m_1418195b0 {
class hkgpConvexHullImpl;

// Havok convex hull builder; only the members this file touches are named.
class hkgpConvexHull
{
public:
    struct Triangle;

    Triangle* getFirstTriangle() const;

    void* m_vtable;              // hkReferencedObject base
    unsigned int m_memSizeAndRefCount;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

// Implementation data: the triangle list head sits at +0x48.
class hkgpConvexHullImpl
{
public:
    char m_pad[0x48];
    hkgpConvexHull::Triangle* m_firstTriangle;
};

// src: PC_PDB_2019 0x1418195b0
// Returns the first triangle of the hull's triangle list.
hkgpConvexHull::Triangle* hkgpConvexHull::getFirstTriangle() const
{
    return m_data->m_firstTriangle;
}
}   // namespace f4m_1418195b0

// @f4 0x1418195c0
namespace f4m_1418195c0 {
struct hkgpConvexHullImpl {
    uint8_t data[0x1e8];
    uint32_t index;
    uint16_t field1ec;
    uint8_t hasError;
};

struct hkgpConvexHull_8195c0 {
    uint8_t base[0x10];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

    struct Triangle {
        uint8_t data;
    };

    int getIndex(const Triangle* triangle) const;
};

struct hkErrStream {
    uint8_t data[0x20];
};

extern char DAT_142dcb1b0[];
extern char DAT_142dcb200[];

void FUN_1416de070(hkErrStream* stream, void* buffer, int size);
void FUN_1416de130(hkErrStream* stream);
hkErrStream& FUN_14174d030(hkErrStream& stream, const char* text);
hkErrStream& FUN_14174d150(hkErrStream& stream, uint32_t value);
int FUN_1416de030(uint32_t code, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x1418195c0
int hkgpConvexHull_8195c0::getIndex(const Triangle* triangle) const
{
    hkgpConvexHullImpl* impl = m_data;
    if (impl->hasError == 0) {
        hkErrStream stream;
        char buffer[0x200];
        FUN_1416de070(&stream, buffer, 0x200);
        hkErrStream& out = FUN_14174d030(stream, "No index available (");
        hkErrStream& out2 = FUN_14174d150(out, impl->index);
        FUN_14174d030(out2, DAT_142dcb1b0);
        if (FUN_1416de030(0x79f9d886, buffer, DAT_142dcb200, 0x166) != 0)
            __debugbreak();
        FUN_1416de130(&stream);
    }
    return *(const int*)((const uint8_t*)triangle + 0x64);
}
}   // namespace f4m_1418195c0

// @f4 0x141819680
namespace f4m_141819680 {
// src: PC_PDB_2019 0x141819680  hkgpConvexHull::getNext
void* FUN_141819680(void* self, void* triangle)
{
    return *(void**)triangle;
}
}   // namespace f4m_141819680

// @f4 0x141819690
namespace f4m_141819690 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x1e8];
    int m1e8;
    uint8_t pad1ec[0x2];
    uint8_t m1ee;
};

struct Object3
{
    uint8_t pad0[0x58];
    int m58;
};

extern "C" char DAT_142dcb1b0[];
extern "C" char DAT_142dcb200[];
extern "C" int FUN_1416de030(int, void*, const char*, int);
extern "C" void FUN_1416de070(void*, void*, int);
extern "C" void FUN_1416de130(void*);
extern "C" void* FUN_14174d030(void*, const char*);
extern "C" void* FUN_14174d150(void*, int);

int FUN_141819690(Object* apArg1, Object3* apArg2)
{
    unsigned char tmp[512];
    unsigned char tmp2[32];

    if (apArg1->m10->m1ee == 0)
    {
        Object2* value = apArg1->m10;
        FUN_1416de070(tmp2, tmp, 0x200);
        void* result2 = FUN_14174d030(tmp2, "No index available (");
        void* result3 = FUN_14174d150(result2, value->m1e8);
        FUN_14174d030(result3, DAT_142dcb1b0);
        int result5 = FUN_1416de030(0x79f9d886, tmp, DAT_142dcb200, 0x166);
        if (result5 != 0)
            __debugbreak();
        FUN_1416de130(tmp2);
    }

    return apArg2->m58;
}
}   // namespace f4m_141819690

// @f4 0x141819750
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141819750 {
// Use the Havok constants referenced by this translation unit.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkgpConvexHull
{
public:
    struct Vertex;
    struct Triangle;

    Vertex* getVertex(const Triangle* triangle, int corner) const;
    const hkVector4f& getSourcePosition(const Vertex* vertex) const;
    hkVector4f getPlaneEquation(const Triangle* triangle) const;
};

// src: PC_PDB_2019 0x141819750
hkVector4f hkgpConvexHull::getPlaneEquation(const Triangle* triangle) const
{
    hkVector4f origin = getSourcePosition(getVertex(triangle, 0));
    hkVector4f edgeA;
    edgeA.setSub(getSourcePosition(getVertex(triangle, 1)), origin);
    hkVector4f edgeB;
    edgeB.setSub(getSourcePosition(getVertex(triangle, 2)), origin);

    const int yzxw = _MM_SHUFFLE(3, 0, 2, 1);
    const __m128 a = edgeA.m_quad;
    const __m128 b = edgeB.m_quad;
    const __m128 forward = _mm_mul_ps(_mm_shuffle_ps(b, b, yzxw), a);
    const __m128 reverse = _mm_mul_ps(_mm_shuffle_ps(a, a, yzxw), b);
    const __m128 cross = _mm_sub_ps(forward, reverse);
    hkVector4f plane;
    plane.m_quad = _mm_shuffle_ps(cross, cross, yzxw);
    plane.normalize<3>();

    origin.mul(plane);
    const hkSimdFloat32 offset = -origin.horizontalAdd<3>();
    plane.setXYZ_W(plane, offset);
    return plane;
}
}   // namespace f4m_141819750
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418198a0
namespace f4m_1418198a0 {
class hkgpConvexHull
{
public:
    struct Triangle;
    struct Vertex;

    Vertex* getVertex(const Triangle* triangle, int index) const;
};

// The implementation's triangle behind the public handle: list links, then its three corner vertices.
struct hkgpConvexHullTriangle
{
    hkgpConvexHullTriangle* m_prev;
    hkgpConvexHullTriangle* m_next;
    hkgpConvexHull::Vertex* m_vertices[3];
};

// src: PC_PDB_2019 0x1418198a0
// Corner `index` (0-2) of a hull triangle.
hkgpConvexHull::Vertex* hkgpConvexHull::getVertex(const Triangle* triangle, int index) const
{
    return reinterpret_cast<const hkgpConvexHullTriangle*>(triangle)->m_vertices[index];
}
}   // namespace f4m_1418198a0

// @f4 0x1418198b0
namespace f4m_1418198b0 {
struct UnkObject_1418198b0 {
    uint8_t unk00[0x28];
    uint64_t entries[1];
};

uint64_t FUN_1418198b0(UnkObject_1418198b0* unused, UnkObject_1418198b0* obj, int index)
{
    return obj->entries[index] & 0xfffffffffffffffcULL;
}
}   // namespace f4m_1418198b0

// @f4 0x1418198d0
namespace f4m_1418198d0 {
class hkVector4f
{
public:
    template <int I> void zeroComponent();
    __m128 m_quad;
};

template <>
inline void hkVector4f::zeroComponent<3>()
{
    m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
}

class hkSimdFloat32
{
public:
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& other) : m_real(other.m_real) {}
    hkSimdFloat32 operator-(const hkSimdFloat32& r) const
    {
        hkSimdFloat32 out;
        out.m_real = _mm_sub_ps(m_real, r.m_real);
        return out;
    }
    __m128 m_real;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    int m_a;
    int m_b;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkSimdFloat32 getMinimumDistanceFromPlane(const hkVector4f& plane) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f& plane) const;
    hkSimdFloat32 getWidth(const hkVector4f& direction) const;
};

// src: PC_PDB_2019 0x1418198d0
hkSimdFloat32 hkgpConvexHull::getWidth(const hkVector4f& direction) const
{
    hkVector4f plane = direction;
    plane.zeroComponent<3>();
    return getMaximumDistanceFromPlane(plane) - getMinimumDistanceFromPlane(plane);
}
}   // namespace f4m_1418198d0

// @f4 0x141819940
namespace f4m_141819940 {
// src: PC_PDB_2019 0x141819940

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    void getWidthBounds(hkSimdFloat32& minWidth, hkSimdFloat32& maxWidth) const;
    hkSimdFloat32 getMaxWidth() const;
};

hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
    hkSimdFloat32 widths[2];
    getWidthBounds(widths[0], widths[1]);
    return widths[0];
}
}   // namespace f4m_141819940

// @f4 0x141819970
namespace f4m_141819970 {
// src: PC_PDB_2019 0x141819970
struct hkSimdFloat32
{
    __m128 v;
};

class hkgpConvexHull
{
public:
    hkSimdFloat32 getMaxWidth() const;

private:
    void* f00;
    void* f08;
    void* m_data;
    void* m_userData;
    void* m_userObject;
};

extern "C" void FUN_1418199a0(const hkgpConvexHull* self, hkSimdFloat32* out1, hkSimdFloat32* out2);

hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
    struct Both { hkSimdFloat32 a; hkSimdFloat32 b; } cells;
    FUN_1418199a0(this, &cells.a, &cells.b);
    hkSimdFloat32 result;
    __m128 f = _mm_load_ps((const float*)&cells.b.v);
    _mm_store_si128((__m128i*)&result.v, _mm_castps_si128(f));
    return result;
}
}   // namespace f4m_141819970

// @f4 0x1418199a0
namespace f4m_1418199a0 {
struct Obj_1418199a0;

void FUN_141819230(Obj_1418199a0* obj, __m128* out, __m128* scratch);
int FUN_141818f60(Obj_1418199a0* obj);

extern float DAT_142dcb040[];

static inline __m128 ReduceFirst_1418199a0(__m128 value, __m128 mask)
{
    __m128 masked = _mm_and_ps(value, mask);
    return _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
}

static inline __m128 ReduceTail_1418199a0(__m128 value)
{
    return _mm_or_ps(_mm_shuffle_ps(value, value, 0xb1), value);
}

void FUN_1418199a0(Obj_1418199a0* obj, __m128* minOut, __m128* maxOut)
{
    __m128 local = _mm_setzero_ps();
    __m128 scratch[4];
    FUN_141819230(obj, &local, scratch);
    __m128 mask = local;

    __m128 initial = _mm_shuffle_ps(mask, mask, 0);
    *minOut = initial;
    *maxOut = initial;

    for (int i = 1; i < FUN_141818f60(obj); ++i)
    {
        int index = (1 << i) * 4;

        __m128 t = ReduceFirst_1418199a0(_mm_load_ps(&DAT_142dcb040[index]), mask);
        __m128 currentMin = *minOut;
        __m128 h = ReduceTail_1418199a0(t);
        *minOut = _mm_min_ps(currentMin, h);

        __m128 t2 = ReduceFirst_1418199a0(_mm_load_ps(&DAT_142dcb040[index]), mask);
        __m128 h2 = ReduceTail_1418199a0(t2);
        __m128 currentMax = *maxOut;
        *maxOut = _mm_max_ps(currentMax, h2);
    }
}
}   // namespace f4m_1418199a0

// @f4 0x141819ab0
namespace f4m_141819ab0 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkReferencedObject
{
public:
    int m_pad[4];
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;

    void getSupportingVertex(hkVector4f const& direction, hkVector4f& vertexOut) const;
    hkSimdFloat32 getMinimumDistanceFromPlane(hkVector4f const& plane) const;
};

// src: PC_PDB_2019 0x141819ab0
hkSimdFloat32 hkgpConvexHull::getMinimumDistanceFromPlane(hkVector4f const& plane) const
{
    hkVector4f sv;
    sv.m_quad = _mm_setzero_ps();

    hkVector4f dir;
    dir.m_quad = _mm_xor_ps(plane.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));

    getSupportingVertex(dir, sv);

    __m128 prod = _mm_mul_ps(sv.m_quad, plane.m_quad);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55),
                                                  _mm_shuffle_ps(prod, prod, 0x00)),
                                       _mm_shuffle_ps(prod, prod, 0xaa)),
                            _mm_shuffle_ps(plane.m_quad, plane.m_quad, 0xff));

    hkSimdFloat32 distance;
    distance.m_real = sum;
    return distance;
}
}   // namespace f4m_141819ab0

// @f4 0x141819b40
namespace f4m_141819b40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkVector4f
{
public:
    __m128 unknown000;
};

class hkSimdFloat32
{
public:
    __m128 unknown000;
};

class hkgpConvexHull
{
public:
    void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertex) const;
    hkSimdFloat32 FUN_141819b40(const hkVector4f& plane) const;
};

hkSimdFloat32 hkgpConvexHull::FUN_141819b40(const hkVector4f& plane) const
{
    hkVector4f vertex;
    vertex.unknown000 = _mm_setzero_ps();
    getSupportingVertex(plane, vertex);
    __m128 product = _mm_mul_ps(plane.unknown000, vertex.unknown000);
    __m128 y = _mm_shuffle_ps(product, product, 0x55);
    __m128 x = _mm_shuffle_ps(product, product, 0x00);
    __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    __m128 w = _mm_shuffle_ps(plane.unknown000, plane.unknown000, 0xff);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
    hkSimdFloat32 result;
    result.unknown000 = sum;
    return result;
}
}   // namespace f4m_141819b40

// @f4 0x141819f20
namespace f4m_141819f20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1418213f0(void*);

void FUN_141819f20(Object* apArg1)
{
    FUN_1418213f0(apArg1->m10);
}
}   // namespace f4m_141819f20

// @f4 0x141819f30
namespace f4m_141819f30 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14182a7b0(void*, void*);

void* FUN_141819f30(Object* apArg1, void* apArg2)
{
    FUN_14182a7b0(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_141819f30

// @f4 0x141819f60
namespace f4m_141819f60 {
// src: PC_PDB_2019 0x141819f60
extern float DAT_142dcb480;
extern float DAT_142dcb484;

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    hkSimdFloat32 getVolume() const;
    hkSimdFloat32 getSurfaceArea() const;
    hkSimdFloat32 FUN_141819f60() const;
};

__forceinline __m128 splat(float value)
{
    __m128 v = _mm_load_ss(&value);
    return _mm_shuffle_ps(v, v, 0);
}

hkSimdFloat32 hkgpConvexHull::FUN_141819f60() const
{
    float power = powf(getVolume().m_real.m128_f32[0], DAT_142dcb480);
    hkSimdFloat32 result;
    result.m_real = _mm_mul_ps(splat(DAT_142dcb484), splat(power));
    result.m_real = _mm_div_ps(result.m_real, getSurfaceArea().m_real);
    return result;
}
}   // namespace f4m_141819f60

// @f4 0x141819ff0
namespace f4m_141819ff0 {
extern "C" const char DAT_142dcb270[];
extern char DAT_142dcb290;
extern char DAT_142dcb200;
void FUN_1416de070(void*, void*, uint32_t);
void* FUN_14174d030(void*, const char*);
void* FUN_14174d150(void*, uint32_t);
uint32_t FUN_1416de030(uint32_t, void*, const void*, uint32_t);
void FUN_1416de130(void* builder);

struct MassState_141819ff0
{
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
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    uint64_t unke0; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    float mass[4]; 
    uint64_t unk1d0; 
    uint64_t unk1d8; 
    uint64_t unk1e0; 
    uint32_t unk1e8; 
    bool valid; 
};

struct SourceObject_141819ff0
{
    uint64_t unk00; 
    uint64_t unk08; 
    MassState_141819ff0* state; 
};

struct Vector4_141819ff0
{
    __m128i value; 
};

struct LogLocals_141819ff0
{
    char builder[0x20]; 
    char message[0x200]; 
};

Vector4_141819ff0* FUN_141819ff0(SourceObject_141819ff0* object, Vector4_141819ff0* out)
{
    MassState_141819ff0* state = object->state;
    if (!state->valid)
    {
        LogLocals_141819ff0 locals;
        FUN_1416de070(locals.builder, locals.message, 0x200);
        char* text = reinterpret_cast<char*>(FUN_14174d030(locals.builder, DAT_142dcb270));
        text = reinterpret_cast<char*>(FUN_14174d150(text, state->unk1e8));
        reinterpret_cast<char*>(FUN_14174d030(text, reinterpret_cast<const char*>(&DAT_142dcb290)));
        if (FUN_1416de030(0x79f9d887, locals.message, reinterpret_cast<const char*>(&DAT_142dcb200), 0x16e) != 0)
            __debugbreak();
        FUN_1416de130(locals.builder);
    }
    out->value = _mm_castps_si128(_mm_load_ps(object->state->mass));
    return out;
}
}   // namespace f4m_141819ff0
