// src/f4staging/f4blk_142850000_a_f2_mnipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "NiRefObject.h"

// @f4 0x14285acb0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14285acb0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

struct NiBound {
    NiPoint3 center;
    float radius;
};
// Both point operands need 16-byte alignment for packed loads.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint() {}
    AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}
};
static inline AlignedPoint TransformPoint(const NiTransform &world, const NiPoint3 &p) {
    AlignedPoint origin(world.m_Translate);
    AlignedPoint rotated;
    const NiPoint4 *rows = world.m_Rotate.m_pEntry;
    rotated.x = rows[0].v.x * p.x + rows[1].v.x * p.y + rows[2].v.x * p.z;
    rotated.y = rows[0].v.y * p.x + rows[1].v.y * p.y + rows[2].v.y * p.z;
    rotated.z = rows[0].v.z * p.x + rows[1].v.z * p.y + rows[2].v.z * p.z;
    origin += _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_set1_ps(world.m_fScale));
    return origin;
}
class BSFadeNode;
struct NiAVObject : NiRefObject {
    virtual const void *GetRTTI() const;
    virtual const NiAVObject *IsNode() const;
    virtual NiAVObject *IsNode();
    virtual NiAVObject *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    char namedObject[0x28 - 0x10];
    NiAVObject *parent;
    char localTransform[0x70 - 0x30];
    NiTransform world;
    NiBound bound;
    char previousWorld[0x108 - 0xc0];
    unsigned __int64 flags;
    bool hasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class BSFadeNode : public NiAVObject {
  public:
    struct FadeUpdateData;
    void OnVisibleFrameOnly();
    bool UpdateFadeAmount(float afMaxAlpha, const FadeUpdateData &arData);
    char fadeState[0x118 - 0x110];
    float maxAlpha;
    char geometryData[0x1a0 - 0x11c];
    float currentFade;
};
struct NiLight : NiAVObject {
    char lightData[0x12c - 0x110];
    NiPoint3 color;
    float radius;
};
struct NiCamera : NiAVObject {
    char projection[0x194 - 0x110];
    float lodAdjust;
};
struct NiPlane {
    NiPoint3 normal;
    float constant;
    float distance(const NiPoint3 &p) const {
        NiPoint3 n = normal;
        return n.Dot(p) - constant;
    }
};
class NiCullingProcess {
  public:
    char cullingState[0x18];
    NiCamera *camera;
    char frustum[0x3c - 0x20];
    NiPlane planes[6];
    unsigned activePlanes;
};
struct BSGeometry : NiAVObject {
    char objectState[0x120 - 0x110];
    NiBound localBound;
};
struct ShapeRef {
    BSGeometry *object;
    ShapeRef(BSGeometry *p) : object(p) {
        if (object)
            object->IncRefCount();
    }
    ~ShapeRef() {
        if (object)
            object->DecRefCount();
    }
    operator BSGeometry *() const { return object; }
};
class BSLight : public NiRefObject {
  public:
    unsigned TestFrustumCull(NiCullingProcess &arCuller);
    void CreateConeGeometry();
    float fLODDimmer;
    float fLuminance;
    unsigned usFrustumCull;
    char lightingData[0xb8 - 0x1c];
    NiLight *spLight;
    char projectionData[0x148 - 0xc0];
    BSGeometry *spGeometry;
    char shadowData[0x171 - 0x150];
    bool bAmbientLight;
    char cachedState[0x17c - 0x172];
    bool bOccluded;
    enum eShape { Cone = 6 };
    eShape kShape;
};
extern NiPoint3 DAT_145c0a048;
struct BSFadeNode::FadeUpdateData {
    NiPoint3 position;
    float distanceScale;
};

// src: PC_PDB_2019 0x14285acb0
unsigned BSLight::TestFrustumCull(NiCullingProcess &arCuller) {
    unsigned short culled = 0;
    bool missing;
    {
        ShapeRef shape(spGeometry);
        missing = !shape;
    }
    if (missing && kShape == Cone)
        CreateConeGeometry();
    NiBound bound;
    if (kShape == Cone) {
        bound = spGeometry->localBound;
        bound.center = TransformPoint(spLight->world, bound.center);
    } else {
        bound.center = spLight->world.m_Translate;
        bound.radius = spLight->radius;
    }
    spLight->bound = bound;
    NiLight *light = spLight;
    if ((spLight->flags & 1) || bOccluded || (spLight->color == DAT_145c0a048 && !bAmbientLight))
        culled = 255;
    for (unsigned i = 0; i < 6 && culled != 255; ++i) {
        const NiPlane &p = arCuller.planes[i];
        if ((arCuller.activePlanes & (1u << i)) && p.distance(bound.center) <= -bound.radius)
            culled = 255;
    }
    float fade = fLODDimmer;
    if (culled != 255)
        fade = 1.0f;
    if (light && light->parent && light->parent->hasFlag(14)) {
        BSFadeNode *node = light->parent->IsFadeNode();
        if (node) {
            if (culled != 255)
                node->OnVisibleFrameOnly();
            BSFadeNode::FadeUpdateData udData = {arCuller.camera->world.m_Translate,
                                                 arCuller.camera->lodAdjust};
            node->UpdateFadeAmount(node->maxAlpha, udData);
            fade = node->currentFade;
        }
    }
    fLODDimmer = fade;
    usFrustumCull = culled;
    return usFrustumCull;
}
}   // namespace f4m_14285acb0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
