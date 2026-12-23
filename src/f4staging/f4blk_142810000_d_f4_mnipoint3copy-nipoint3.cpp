// src/f4staging/f4blk_142810000_d_f4_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <math.h>

// @f4 0x14281df50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14281df50 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class NiColorA;

class BSTriShape;
struct NiProperty;
struct NiPropertyMethods
{
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET
{
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET
{
};
class BSShaderProperty : public NiProperty
{
  public:
    void SetFlag(unsigned int aiFlag, bool abSetFlag);
};
class BSEffectShaderProperty : public BSShaderProperty
{
};
template <class T, class Owner> struct NiTFlags
{
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs)
    {
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty
{
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods DAT_142c5e0f8;
extern void FUN_141b97f10(NiProperty*);
extern BSEffectShaderProperty* FUN_1427caac0(void*);

struct BSTriShapeMethods
{
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
class BSGeometry
{
};
class BSTriShape : public BSGeometry
{
  public:
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* properties[2];
};
namespace BSGraphics
{
namespace Utility
{
BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices,
                           unsigned int auiNumVertices, class NiPoint3* apPositions,
                           class NiPoint2* apTexCoords0, class NiColorA* apTexCoords1,
                           class NiPoint3* apNormals, class NiPoint3* apBinormals, class NiPoint3* apTangents,
                           class NiColorA* apColors, class NiColorA* apSkinBoneWeights,
                           unsigned char* apSkinBoneIndices, class NiColorA* apLandscapeData1,
                           class NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData);
}
}

class BSShaderUtil
{
  public:
    static BSGeometry* GenerateEllipsoid(const NiPoint3& aRadius);
};

static const int ellipsoidSegments = 15;

static inline NiPoint3 ringPoint(int longitude, float ringSin, float ringCos, const NiPoint3& radius)
{
    float angle = longitude * (6.28318530718f / ellipsoidSegments);
    return NiPoint3(cosf(angle) * ringSin * radius.x, sinf(angle) * ringSin * radius.y, ringCos * radius.z);
}

// src: PC_PDB_2019 0x14281df50
BSGeometry* BSShaderUtil::GenerateEllipsoid(const NiPoint3& aRadius)
{
    MemoryManager::AutoScrapBuffer tribuff(
        ellipsoidSegments * (ellipsoidSegments + 1) * 3 * 3 * sizeof(unsigned short), 8);
    unsigned short* indices = static_cast<unsigned short*>(tribuff.pPtr);
    MemoryManager::AutoScrapBuffer vertbuff(
        ellipsoidSegments * (ellipsoidSegments - 1) * 6 * sizeof(NiPoint3), 8);
    NiPoint3* points = static_cast<NiPoint3*>(vertbuff.pPtr);

    const float step = 3.14159265359f / ellipsoidSegments;
    float ringCos = cosf(step);
    float previousCos = ringCos;
    float ringSin = sinf(step);
    float previousSin = ringSin;
    float scale = 1.0f / ringCos;
    NiPoint3 radius(aRadius.x * scale, aRadius.y * scale, aRadius.z * scale);

    int triangles = 0;
    for (int i = ellipsoidSegments; i > 0; --i)
    {
        NiPoint3* face = points + triangles * 3;
        face[0] = NiPoint3(0, 0, radius.z);
        face[2] = ringPoint(i, previousSin, previousCos, radius);
        face[1] = ringPoint(i - 1, previousSin, previousCos, radius);
        ++triangles;
    }

    for (int ring = 1; ring < ellipsoidSegments - 1; ++ring)
    {
        previousCos = ringCos;
        ringCos = cosf((ring + 1) * step);
        previousSin = ringSin;
        ringSin = sinf((ring + 1) * step);
        const float lowerZ = ringCos * radius.z;
        const float upperZ = previousCos * radius.z;
        for (int i = 0; i < ellipsoidSegments; ++i)
        {
            const float angle = i * (6.28318530718f / ellipsoidSegments);
            const float cosine = cosf(angle);
            NiPoint3 lower;
            lower.x = cosine * ringSin * radius.x;
            const float sine = sinf(angle);
            lower.y = sine * ringSin * radius.y;
            lower.z = lowerZ;
            const NiPoint3 upper(cosine * previousSin * radius.x, sine * previousSin * radius.y, upperZ);
            points[triangles * 3] = lower;
            points[triangles * 3 + 2] = upper;

            const float nextAngle = (i + 1) * (6.28318530718f / ellipsoidSegments);
            const float nextCosine = cosf(nextAngle);
            NiPoint3 nextLower;
            nextLower.x = nextCosine * ringSin * radius.x;
            const float nextSine = sinf(nextAngle);
            nextLower.y = nextSine * ringSin * radius.y;
            nextLower.z = lowerZ;
            const NiPoint3 nextUpper(nextCosine * previousSin * radius.x, nextSine * previousSin * radius.y,
                                     upperZ);
            points[triangles * 3 + 1] = nextLower;
            ++triangles;
            points[triangles * 3] = nextUpper;
            points[triangles * 3 + 2] = nextLower;
            points[triangles * 3 + 1] = upper;
            ++triangles;
        }
    }

    const ptrdiff_t firstBottomTriangle = triangles;
    for (int i = 0; i < ellipsoidSegments; ++i)
    {
        NiPoint3* face = points + (firstBottomTriangle + i) * 3;
        face[0] = NiPoint3(0, 0, -radius.z);
        face[2] = ringPoint(i - 1, ringSin, ringCos, radius);
        face[1] = ringPoint(i, ringSin, ringCos, radius);
        ++triangles;
    }

    const int vertices = triangles * 3;
    for (int i = 0; i < vertices; ++i)
        indices[i] = static_cast<unsigned short>(i);
    BSTriShape* mesh = BSGraphics::Utility::CreateTriShape(triangles, indices, vertices, points, 0, 0, 0, 0,
                                                           0, 0, 0, 0, 0, 0, 0, false);
    NiAlphaProperty* alpha =
        static_cast<NiAlphaProperty*>(MemoryManager::Instance().Allocate(sizeof(NiAlphaProperty), 0, false));
    if (alpha)
    {
        FUN_141b97f10(alpha);
        alpha->methods = &DAT_142c5e0f8;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    }
    else
        alpha = 0;
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    mesh->methods->attach(mesh, alpha);
    void* storage = MemoryManager::Instance().Allocate(0x88, 0, false);
    BSEffectShaderProperty* property = storage ? FUN_1427caac0(storage) : 0;
    property->SetFlag(3, true);
    property->SetFlag(31, true);
    property->SetFlag(32, false);
    if (property)
        property->methods->attach(property, mesh);
    NiProperty* old = mesh->properties[1];
    if (old != property)
    {
        if (property)
            _InterlockedIncrement(&property->refCount);
        mesh->properties[1] = property;
        if (old)
        {
            long remaining = _InterlockedDecrement(&old->refCount);
            if (!remaining)
                old->methods->deleteThis(old);
        }
    }
    return mesh;
}
}   // namespace f4m_14281df50
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
