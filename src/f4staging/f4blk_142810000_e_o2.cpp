// src/f4staging/f4blk_142810000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x14281e610
namespace f4m_14281e610 {
extern float FUN_142936c7a(float angle); // cosine
extern float FUN_142936c80(float angle); // sine

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& p) { 
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0), g(0), b(0), a(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);
inline MemoryManager* meshHeap() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET {
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs) { 
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty {
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods DAT_142c5e0f8;
extern void FUN_141b97f10(NiProperty*);
extern BSEffectShaderProperty* FUN_1427caac0(void*);
extern void FUN_1427bc3e0(BSEffectShaderProperty*, unsigned, bool);

struct BSTriShapeMethods {
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
struct BSTriShape {
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* properties[2];
};
extern BSTriShape* FUN_141d26960(unsigned, const unsigned short*, unsigned, const NiPoint3*,
                               void*, void*, void*, void*, void*, const NiColorA*,
                               void*, void*, void*, void*, void*, bool);

BSTriShape* FUN_14281e610(float radius, const NiColorA& color) {
    const int slices = 18;
    const int vertexCapacity = 1080;
    const int faceCount = 324;
    const int vertexCount = 3 * faceCount;
    const float latitudeStep = 0.174532935f;
    const float longitudeStep = 0.34906587f;
    unsigned short* indices = static_cast<unsigned short*>(FUN_141b0efd0(meshHeap(), 1782 * sizeof(unsigned short), 0, false));
    NiPoint3* vertices = new (FUN_141b0efd0(meshHeap(), vertexCapacity * sizeof(NiPoint3), 0, false)) NiPoint3[vertexCapacity];
    NiColorA* colors = new (FUN_141b0efd0(meshHeap(), vertexCapacity * sizeof(NiColorA), 0, false)) NiColorA[vertexCapacity];

    float ringX = FUN_142936c7a(latitudeStep);
    float ringRadius = FUN_142936c80(latitudeStep);
    radius *= 1.0f / FUN_142936c7a(latitudeStep);
    int triangle = 0;
    // Fan from the pole to the first ring.
    for (int j = slices; j > 0; --j, ++triangle) {
        NiPoint3* v = vertices + triangle * 3;
        v[0] = NiPoint3(radius, 0, 0);
        float y2 = FUN_142936c7a(j * longitudeStep) * ringRadius * radius;
        float z2 = FUN_142936c80(j * longitudeStep) * ringRadius * radius;
        v[2] = NiPoint3(ringX * radius, y2, z2);
        float y1 = FUN_142936c7a((j - 1) * longitudeStep) * ringRadius * radius;
        float z1 = FUN_142936c80((j - 1) * longitudeStep) * ringRadius * radius;
        v[1] = NiPoint3(ringX * radius, y1, z1);
        NiColorA* c = colors + triangle * 3;
        c[2] = color;
        c[1] = color;
        c[0] = color;
    }

    // Two triangles connect each pair of adjacent meridians.
    for (int ring = 1; ring < 9; ++ring) {
        float oldX = ringX;
        ringX = FUN_142936c7a((ring + 1) * latitudeStep);
        float oldRadius = ringRadius;
        ringRadius = FUN_142936c80((ring + 1) * latitudeStep);
        float previousHeight = oldX * radius;
        for (int j = 0; j < slices; ++j) {
            NiPoint3* v = vertices + triangle * 3;
            float angle = j * longitudeStep;
            float angleCos = FUN_142936c7a(angle);
            NiPoint3 lowerLeft;
            lowerLeft.x = ringX * radius;
            lowerLeft.y = angleCos * ringRadius * radius;
            float angleSin = FUN_142936c80(angle);
            lowerLeft.z = angleSin * ringRadius * radius;
            v[0] = lowerLeft;
            NiPoint3 upperLeft;
            upperLeft.x = previousHeight;
            upperLeft.y = angleCos * oldRadius * radius;
            upperLeft.z = angleSin * oldRadius * radius;
            v[2] = upperLeft;
            float nextAngle = (j + 1) * longitudeStep;
            float nextAngleCos = FUN_142936c7a(nextAngle);
            NiPoint3 lowerRight;
            lowerRight.x = ringX * radius;
            lowerRight.y = nextAngleCos * ringRadius * radius;
            float nextAngleSin = FUN_142936c80(nextAngle);
            lowerRight.z = nextAngleSin * ringRadius * radius;
            v[1] = lowerRight;
            NiColorA* c = colors + triangle * 3;
            c[2] = color;
            c[1] = color;
            c[0] = color;
            NiPoint3 upperRight;
            upperRight.x = previousHeight;
            upperRight.y = nextAngleCos * oldRadius * radius;
            upperRight.z = nextAngleSin * oldRadius * radius;
            ++triangle;
            v = vertices + triangle * 3;
            c = colors + triangle * 3;
            v[0] = upperRight;
            v[2] = lowerRight;
            v[1] = upperLeft;
            c[2] = color;
            c[1] = color;
            c[0] = color;
            ++triangle;
        }
    }

    // Close the equator with a fan about the origin.
    for (int j = 0; j < slices; ++j, ++triangle) {
        NiPoint3* v = vertices + triangle * 3;
        v[0] = NiPoint3(0, 0, 0);
        float y2 = FUN_142936c7a((j - 1) * longitudeStep) * ringRadius * radius;
        float z2 = FUN_142936c80((j - 1) * longitudeStep) * ringRadius * radius;
        v[2] = NiPoint3(ringX * radius, y2, z2);
        float y1 = FUN_142936c7a(j * longitudeStep) * ringRadius * radius;
        float z1 = FUN_142936c80(j * longitudeStep) * ringRadius * radius;
        v[1] = NiPoint3(ringX * radius, y1, z1);
        NiColorA* c = colors + triangle * 3;
        c[2] = color;
        c[1] = color;
        c[0] = color;
    }
    for (int i = 0; i < vertexCount; ++i) indices[i] = static_cast<unsigned short>(i);
    BSTriShape* mesh = FUN_141d26960(faceCount, indices, vertexCount, vertices, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
    FUN_141b0f2e0(meshHeap(), vertices, false);
    FUN_141b0f2e0(meshHeap(), colors, false);
    FUN_141b0f2e0(meshHeap(), indices, false);
    NiAlphaProperty* alpha = static_cast<NiAlphaProperty*>(FUN_141b0efd0(meshHeap(), sizeof(NiAlphaProperty), 0, false));
    if (alpha) {
        FUN_141b97f10(alpha);
        alpha->methods = &DAT_142c5e0f8;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    } else {
        alpha = 0;
    }
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    mesh->methods->attach(mesh, alpha);
    void* storage = FUN_141b0efd0(meshHeap(), 0x88, 0, false);
    BSEffectShaderProperty* property = storage ? FUN_1427caac0(storage) : 0;
    FUN_1427bc3e0(property, 3, true);
    FUN_1427bc3e0(property, 31, true);
    FUN_1427bc3e0(property, 32, false);
    if (property) property->methods->attach(property, mesh);
    NiProperty* old = mesh->properties[1];
    if (old != property) {
        if (property) _InterlockedIncrement(&property->refCount);
        mesh->properties[1] = property;
        if (old && _InterlockedDecrement(&old->refCount) == 0) old->methods->deleteThis(old);
    }
    return mesh;
}
}   // namespace f4m_14281e610
