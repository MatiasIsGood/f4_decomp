// src/f4staging/f4blk_141810000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x14181a0b0
namespace f4m_14181a0b0 {
extern "C" char DAT_142dcb270;
extern "C" char DAT_142dcb290;
extern "C" char DAT_142dcb200;

struct MessageBuilder_14181a0b0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
};

extern "C" void FUN_1416de070(MessageBuilder_14181a0b0* builder, char* buffer, uint32_t size);
extern "C" MessageBuilder_14181a0b0* FUN_14174d030(MessageBuilder_14181a0b0* builder, const char* text);
extern "C" MessageBuilder_14181a0b0* FUN_14174d150(MessageBuilder_14181a0b0* builder, uint32_t value);
extern "C" int FUN_1416de030(uint32_t code, char* buffer, const char* source, uint32_t line);
extern "C" void FUN_1416de130(MessageBuilder_14181a0b0* builder);

struct Vector_14181a0b0
{
    __m128i data; 
};

struct Inner_14181a0b0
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
    uint64_t unk1c0; 
    uint64_t unk1c8; 
    __m128 velocity; 
    uint64_t unk1e0; 
    uint32_t massValue; 
    uint8_t hasMass; 
};

struct Outer_14181a0b0
{
    uint64_t unk00; 
    uint64_t unk08; 
    Inner_14181a0b0* inner; 
};

Vector_14181a0b0* FUN_14181a0b0(Outer_14181a0b0* object, Vector_14181a0b0* out)
{
    Inner_14181a0b0* inner = object->inner;
    if (!inner->hasMass)
    {
        char buffer[0x200];
        MessageBuilder_14181a0b0 builder;
        FUN_1416de070(&builder, buffer, 0x200);
        MessageBuilder_14181a0b0* part = FUN_14174d030(&builder, &DAT_142dcb270);
        part = FUN_14174d150(part, inner->massValue);
        FUN_14174d030(part, &DAT_142dcb290);
        if (FUN_1416de030(0x79f9d887, buffer, &DAT_142dcb200, 0x16e) != 0)
            __debugbreak();
        FUN_1416de130(&builder);
    }
    __m128 loaded = _mm_load_ps(reinterpret_cast<const float*>(&object->inner->velocity));
    out->data = _mm_castps_si128(loaded);
    return out;
}
}   // namespace f4m_14181a0b0

// @f4 0x14181a270
namespace f4m_14181a270 {
extern char DAT_142dcb290;
extern char DAT_142dcb200;

void FUN_1416de070(void* builder, void* buffer, uint32_t size);
void* FUN_14174d030(void* builder, const char* text);
void* FUN_14174d150(void* builder, uint32_t value);
uint32_t FUN_1416de030(uint32_t id, void* buffer, const void* data, uint32_t length);
void FUN_1416de130(void* builder);

struct MassData_14181a270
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
    uint64_t unkA0;    
    uint64_t unkA8;    
    uint64_t unkB0;    
    uint64_t unkB8;    
    uint64_t unkC0;    
    uint64_t unkC8;    
    uint64_t unkD0;    
    uint64_t unkD8;    
    uint64_t unkE0;    
    uint64_t unkE8;    
    uint64_t unkF0;    
    uint64_t unkF8;    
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
    uint64_t unk1c0;   
    uint64_t unk1c8;   
    uint64_t unk1d0;   
    uint64_t unk1d8;   
    uint64_t unk1e0;   
    uint32_t unk1e8;   
    uint8_t unk1ec;    
};

struct Object_14181a270
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    MassData_14181a270* massData;    
};

struct MessageBuilder_14181a270
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
};

struct MessageFrame_14181a270
{
    MessageBuilder_14181a270 builder;  
    uint8_t buffer[0x200];             
};

void* FUN_14181a270(Object_14181a270* object)
{
    MassData_14181a270* massData = object->massData;
    if (massData->unk1ec == 0)
    {
        MessageFrame_14181a270 frame;
        FUN_1416de070(&frame.builder, &frame.buffer, 0x200);
        void* result = FUN_14174d030(&frame.builder, "No mass properties available (");
        result = FUN_14174d150(result, massData->unk1e8);
        FUN_14174d030(result, &DAT_142dcb290);
        if (FUN_1416de030(0x79f9d887, &frame.buffer, &DAT_142dcb200, 0x16e))
            __debugbreak();
        FUN_1416de130(&frame.builder);
    }
    return &object->massData->unk190;
}
}   // namespace f4m_14181a270

// @f4 0x14181a320
namespace f4m_14181a320 {
struct PhysicsObject_14181a320
{
    uint64_t unk000; 
    uint64_t unk008; 
    uint64_t unk010; 
    uint64_t unk018; 
    uint64_t unk020; 
    uint64_t unk028; 
    uint64_t unk030; 
    uint64_t unk038; 
    uint64_t unk040; 
    uint64_t unk048; 
    uint64_t unk050; 
    uint64_t unk058; 
    uint64_t unk060; 
    uint64_t unk068; 
    uint64_t unk070; 
    uint64_t unk078; 
    uint64_t unk080; 
    uint64_t unk088; 
    uint64_t unk090; 
    uint64_t unk098; 
    uint64_t unk0A0; 
    uint64_t unk0A8; 
    uint64_t unk0B0; 
    uint64_t unk0B8; 
    uint64_t unk0C0; 
    uint64_t unk0C8; 
    uint64_t unk0D0; 
    uint64_t unk0D8; 
    uint64_t unk0E0; 
    uint64_t unk0E8; 
    uint64_t unk0F0; 
    uint64_t unk0F8; 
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
    uint64_t result; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1A0; 
    uint64_t unk1A8; 
    uint64_t unk1B0; 
    uint64_t unk1B8; 
    uint64_t unk1C0; 
    uint64_t unk1C8; 
    uint64_t unk1D0; 
    uint64_t unk1D8; 
    uint64_t unk1E0; 
    int unk1E8;      
    uint8_t flag1EC; 
};

struct MainObject_14181a320
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    PhysicsObject_14181a320* physics;     
};

struct MessageBuilder_14181a320
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
};

struct Locals_14181a320
{
    MessageBuilder_14181a320 builder; 
    char buffer[512];                 
};

extern char DAT_142dcb290;
extern char DAT_142dcb200;
void FUN_1416de070(void*, void*, uint32_t);
void* FUN_14174d030(void*, const char*);
void* FUN_14174d150(void*, uint32_t);
uint32_t FUN_1416de030(uint32_t, void*, const void*, uint32_t);
void FUN_1416de130(void* builder);

void* FUN_14181a320(MainObject_14181a320* mainObj)
{
    PhysicsObject_14181a320* physics = mainObj->physics;
    if (!physics->flag1EC)
    {
        Locals_14181a320 locals;
        FUN_1416de070(&locals.builder, locals.buffer, 0x200);
        MessageBuilder_14181a320* builder = reinterpret_cast<MessageBuilder_14181a320*>(FUN_14174d030(&locals.builder, "No mass properties available ("));
        builder = reinterpret_cast<MessageBuilder_14181a320*>(FUN_14174d150(builder, physics->unk1E8));
        reinterpret_cast<MessageBuilder_14181a320*>(FUN_14174d030(builder, reinterpret_cast<const char*>(&DAT_142dcb290)));
        if (FUN_1416de030(0x79f9d887, locals.buffer, reinterpret_cast<const char*>(&DAT_142dcb200), 0x16E) != 0)
            __debugbreak();
        FUN_1416de130(&locals.builder);
    }
    return &mainObj->physics->result;
}
}   // namespace f4m_14181a320

// @f4 0x14181a7a0
namespace f4m_14181a7a0 {
extern unsigned char DAT_140000000[];
extern const __m128 DAT_142dcb0b0;
extern const __m128 DAT_142db9ea0;
extern const __m128 DAT_142db9eb0;

// hkgpConvexHullImpl: layout from PC_PDB_2019 (fields used by this function only)
struct hkgpConvexHullImpl_14181a7a0
{
    unsigned char reserved[0xf0];
    __m128i m_projectionAxis;
    hkQuadFloat32 m_projectionPlane;
    unsigned char reserved2[0xd0];
    unsigned int m_dimensions;
};

// src: PC_PDB_2019 0x14181a7a0
class hkgpConvexHull
{
public:
    unsigned char reserved[0x10];
    hkgpConvexHullImpl_14181a7a0* m_data;

    hkVector4f getBestProjectionPlane() const;
};

void FUN_141819230(const hkgpConvexHull* hull, hkVector4f* extents, hkTransformf* transform);

hkVector4f hkgpConvexHull::getBestProjectionPlane() const
{
    const hkgpConvexHull* hull = this;
    hkVector4f ret;
    __m128i* result = reinterpret_cast<__m128i*>(&ret);
    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(reinterpret_cast<float*>(result), zero);

    hkgpConvexHullImpl_14181a7a0* data = hull->m_data;
    unsigned int mode = data->m_dimensions;

    switch (mode)
    {
    case 1:
    {
        __m128i v = data->m_projectionAxis;
        __m128 squared = _mm_castsi128_ps(v);
        __m128 x = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(v, 4), 4));
        squared = _mm_mul_ps(squared, squared);
        __m128 sqA = _mm_shuffle_ps(squared, squared, 0x55);
        __m128 sqB = _mm_shuffle_ps(squared, squared, 0x00);
        __m128 sumA = _mm_add_ps(sqA, sqB);

        __m128 other = _mm_shuffle_ps(x, x, 0xce);
        __m128 signVec = _mm_shuffle_ps(x, x, 0xf1);

        __m128 otherSq = _mm_mul_ps(other, other);
        __m128 t1 = _mm_shuffle_ps(otherSq, otherSq, 0x4e);
        __m128 t2 = _mm_add_ps(t1, otherSq);
        __m128 t3 = _mm_shuffle_ps(t2, t2, 0xb1);
        __m128 sumB = _mm_add_ps(t3, t2);

        __m128 cmp = _mm_cmplt_ps(sumA, sumB);
        __m128 signBit = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
        __m128 selected = _mm_or_ps(
            _mm_andnot_ps(cmp, _mm_xor_ps(signVec, signBit)),
            _mm_and_ps(_mm_xor_ps(signBit, other), cmp));

        __m128 selSq = _mm_mul_ps(selected, selected);
        __m128 s0 = _mm_shuffle_ps(selSq, selSq, 0x00);
        __m128 s1 = _mm_shuffle_ps(selSq, selSq, 0x55);
        __m128 s2 = _mm_shuffle_ps(selSq, selSq, 0xaa);
        __m128 lenSq = _mm_add_ps(_mm_add_ps(s1, s0), s2);

        __m128 negative = _mm_sub_ps(zero, lenSq);
        __m128 inv = _mm_rsqrt_ps(lenSq);
        __m128 nonPositive = _mm_cmple_ps(lenSq, zero);
        __m128 positive = _mm_cmplt_ps(negative, zero);

        __m128 prod = _mm_mul_ps(_mm_mul_ps(inv, lenSq), inv);
        __m128 halfInv = _mm_mul_ps(inv, DAT_142db9eb0);
        __m128 refined = _mm_mul_ps(_mm_sub_ps(DAT_142db9ea0, prod), halfInv);

        __m128 normalized = _mm_andnot_ps(nonPositive, refined);
        normalized = _mm_mul_ps(normalized, selected);
        normalized = _mm_and_ps(normalized, positive);
        __m128 unchanged = _mm_andnot_ps(positive, selected);
        _mm_store_ps(reinterpret_cast<float*>(result), _mm_or_ps(normalized, unchanged));
    }
        break;
    case 2:
    {
        _mm_store_ps(reinterpret_cast<float*>(result), data->m_projectionPlane);
        break;
    }
    case 3:
    {
        hkVector4f extents;
        hkTransformf transform;
        extents.m_quad = zero;
        FUN_141819230(hull, &extents, &transform);

        __m128 e = extents.m_quad;
        __m128 e1 = _mm_shuffle_ps(e, e, 0x55);
        __m128 e0 = _mm_shuffle_ps(e, e, 0x00);
        __m128 e2 = _mm_shuffle_ps(e, e, 0xaa);
        __m128 minA = _mm_min_ps(e1, e0);
        __m128 minB = _mm_min_ps(e2, minA);
        __m128 cmpe = _mm_and_ps(_mm_cmple_ps(e, minB), DAT_142dcb0b0);
        int planeIndex = _mm_movemask_ps(cmpe);
        planeIndex = DAT_140000000[0x2dcab80 + planeIndex];
        planeIndex += planeIndex;
        __m128 planeVec = *reinterpret_cast<const __m128*>(DAT_140000000 + 0x3828620 + planeIndex * 8);

        __m128 p1 = _mm_shuffle_ps(planeVec, planeVec, 0x55);
        __m128 p0 = _mm_shuffle_ps(planeVec, planeVec, 0x00);
        __m128 p2 = _mm_shuffle_ps(planeVec, planeVec, 0xaa);
        __m128 projected = _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(p1, transform.getRotation().getColumn(1).m_quad),
                       _mm_mul_ps(p0, transform.getRotation().getColumn(0).m_quad)),
            _mm_mul_ps(p2, transform.getRotation().getColumn(2).m_quad));
        _mm_store_ps(reinterpret_cast<float*>(result), projected);
        break;
    }
    }

    __m128i out = _mm_load_si128(result);
    out = _mm_srli_si128(_mm_slli_si128(out, 4), 4);
    _mm_store_ps(reinterpret_cast<float*>(result), _mm_castsi128_ps(out));
    return ret;
}
}   // namespace f4m_14181a7a0

// @f4 0x14181a990
namespace f4m_14181a990 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkRotationf {
public:
    hkVector4f m_col[3];
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkgpConvexHullImpl {
public:
    char m_pad0[0x140];
    hkTransformf m_localTransform;
    char m_pad1[0x1e8 - 0x180];
    unsigned int m_massPropertyCount;
    char m_hasMassProperties;
};

class hkgpConvexHull {
public:
    void FUN_14181a990(hkTransformf& localTransform) const;

    char m_pad0[0x10];
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    void* m_userObject;
};

void FUN_1416de070(void* self, void* buffer, int size);
void* FUN_14174d030(void* self, char const* text);
void* FUN_14174d150(void* self, unsigned int value);
int FUN_1416de030(int id, char const* message, char const* file, int line);
void FUN_1416de130(void* self);

extern char DAT_142dcb290;
extern char DAT_142dcb200;

// src: PC_PDB_2019 0x14181a990
void hkgpConvexHull::FUN_14181a990(hkTransformf& localTransform) const
{
    hkgpConvexHullImpl* data = m_data;
    if (data->m_hasMassProperties == 0) {
        char buffer[0x200];
        char stream[0x20];
        FUN_1416de070(stream, buffer, 0x200);
        void* os = FUN_14174d030(stream, "No mass properties available (");
        os = FUN_14174d150(os, data->m_massPropertyCount);
        os = FUN_14174d030(os, &DAT_142dcb290);
        if (FUN_1416de030(0x79f9d887, buffer, &DAT_142dcb200, 0x16e))
            __debugbreak();
        FUN_1416de130(stream);
    }
    localTransform = m_data->m_localTransform;
}
}   // namespace f4m_14181a990

// @f4 0x14181ad80
namespace f4m_14181ad80 {
class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
    enum Side { COPLANAR, POSITIVE, NEGATIVE, CROSSING };
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    class IUserObject* m_userObject;
    Side classify(const hkVector4f& plane, float thickness, float* boundsR) const;
};
class hkgpConvexHullImpl {
public:
    struct HullVertex {
        HullVertex* m_next;
        HullVertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct List { void* m_allocator; HullVertex* m_first; int m_size; };
    struct Mesh : hkReferencedObject { List m_vertices, m_triangles; };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
};
// src: PC_PDB_2019 0x14181ad80
hkgpConvexHull::Side hkgpConvexHull::classify(const hkVector4f& plane, float thickness, float* boundsR) const {
    Side side;
    int negative = 0, positive = 0;
    hkSimdFloat32 tolerance; tolerance.setFromFloat(thickness);
    hkSimdFloat32 minimum, maximum;
    minimum.setZero(); maximum.setZero();
hkgpConvexHullImpl::HullVertex* vertex = m_data->m_mesh.m_vertices.m_first;
    if (vertex) {
        do {
            hkSimdFloat32 distance = plane.dot4xyz1(vertex->m_source);
            if (!vertex->m_prev) { minimum = distance; maximum = distance; }
            else { minimum.setMin(distance, minimum); maximum.setMax(distance, maximum); }
            hkSimdFloat32 magnitude; magnitude.setAbs(distance);
            if (magnitude.isLess(tolerance)) vertex->m_scratch = 0;
            else {
                vertex->m_scratch = distance.getReal();
                if (distance.isGreaterZero()) ++positive; else ++negative;
            }
            vertex = vertex->m_next;
        } while (vertex);
    }
    if (positive && negative) side = CROSSING;
    else if (negative > positive) side = NEGATIVE;
    else if (positive) side = POSITIVE;
    else side = COPLANAR;
    minimum.store<1>(boundsR); maximum.store<1>(boundsR + 1);
    return side;
}
}   // namespace f4m_14181ad80

// @f4 0x14181ae80
namespace f4m_14181ae80 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141822730(void*);

void FUN_14181ae80(Object* apArg1)
{
    FUN_141822730(apArg1->m10);
}
}   // namespace f4m_14181ae80

// @f4 0x14181ae90
namespace f4m_14181ae90 {
class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    class IUserObject;

    enum Side
    {
        CROSSING = 3
    };

    virtual ~hkgpConvexHull();
    hkgpConvexHull* clone() const;
    hkResult buildMassProperties();
    hkVector4f getMajorPlane() const;
    Side splitByPlane(const hkVector4f& plane, hkgpConvexHull** front, hkgpConvexHull** back, float thickness) const;
    void subdivide(int recursions, hkArray<hkgpConvexHull*, hkContainerHeapAllocator>& output, float thickness) const;

private:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PC_PDB_2019 0x14181ae90
void hkgpConvexHull::subdivide(int recursions, hkArray<hkgpConvexHull*, hkContainerHeapAllocator>& output,
                              float thickness) const
{
    output.clear();
    output.pushBack(clone());
    for (int pass = 0; pass < recursions; ++pass) {
        const int count = output.getSize();
        for (int i = 0; i < count; ++i) {
            hkgpConvexHull* hull = output[i];
            hkgpConvexHull* pieces[2];
            hull->buildMassProperties();
            if (hull->splitByPlane(hull->getMajorPlane(), &pieces[0], &pieces[1], thickness) == CROSSING) {
                hkgpConvexHull* front = pieces[0];
                hkgpConvexHull* back = pieces[1];
                if (front && back) {
                    output.pushBack(front);
                    output.pushBack(back);
                    output.removeAt(i);
                    delete hull;
                } else {
                    delete front;
                    delete back;
                }
            }
        }
    }
}
}   // namespace f4m_14181ae90
