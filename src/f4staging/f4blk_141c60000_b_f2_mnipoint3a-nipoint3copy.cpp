// src/f4staging/f4blk_141c60000_b_f2_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x141c6b950
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c6b950 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class NiParticlesData;
class NiPSysData;
class NiPSysModifier;
class NiLight;
class BSLines;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiControllerManager;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiProperty;
class NiQuaternion;
class NiParticleInfo;
namespace BSSkin
{
class Instance;
}

// src: PC_PDB_2019 NiRTTI
struct NiRTTI
{
    const char *m_pcName;
    const NiRTTI *m_pkBaseRTTI;
};

// src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject
{
  public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual BSGeometry *IsGeometry();
    virtual NiTriStrips *IsTriStrips();
    virtual BSTriShape *IsTriShape();
    virtual BSDynamicTriShape *IsDynamicTriShape();
    virtual BSSegmentedTriShape *IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape();
    virtual NiGeometry *IsNiGeometry();
    virtual NiTriBasedGeom *IsNiTriBasedGeom();
    virtual NiTriShape *IsNiTriShape();
    virtual NiParticles *IsParticlesGeom();
    virtual NiParticleSystem *IsParticleSystem();
    virtual BSLines *IsLinesGeom();
    virtual NiLight *IsLight();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual bhkRigidBody *IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void PostLinkObject(NiStream &);
    virtual bool StreamCanSkip();
    virtual const NiRTTI *GetStreamableRTTI();
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup *GetGroup() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiControllerManager *IsNiControllerManager();
    bool IsKindOf(const NiRTTI *type) const
    {
        for (const NiRTTI *current = GetRTTI(); current; current = current->m_pkBaseRTTI)
            if (current == type)
                return true;
        return false;
    }
};

// src: PC_PDB_2019 NiPointer<NiNode>
template <class T> class NiPointer
{
  public:
    T *m_pObject;
};
// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject
{
  public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
};

extern const __m128 DAT_142c4a520;

// src: PC_PDB_2019 NiBound
class NiBound
{
  public:
    NiBound() : m_kCenter(NiPoint3::ZERO), m_fRadius(0.0f)
    {
    }
    void SetCenterAndRadius(const NiPoint3 &center, float radius)
    {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound *);
    void SetCenter(const NiPoint3 &center)
    {
        m_kCenter = center;
    }
    void SetRadius(float radius)
    {
        m_fRadius = radius;
    }
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
// src: PC_PDB_2019 NiTFlags<unsigned __int64,NiAVObject>
template <class T, class Owner> class NiTFlags
{
  public:
    T Flags;
};
// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET
{
  public:
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};
// src: PC_PDB_2019 BSGeometry
class BSGeometry : public NiAVObject
{
  public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void *pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};
// src: PC_PDB_2019 NiParticles
class NiParticles : public BSGeometry
{
  public:
    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin, sFarFadeEnd, sNearFadeBegin, sNearFadeEnd;
};
// src: PC_PDB_2019 NiParticleSystem
// Only inherited state is needed through the particle-system pointer.
class NiParticleSystem : public NiParticles
{
};
// src: PC_PDB_2019 NiColorA
class NiColorA
{
  public:
    float r, g, b, a;
};
// src: PC_PDB_2019 NiParticlesData
class NiParticlesData : public NiObject
{
  public:
    bool m_bIsOldRotatingParticlesObject;
    unsigned short m_usVertices, m_usActive;
    __declspec(align(16)) NiBound m_kBound;
    NiQuaternion *m_pkRotations;
    NiPoint3 *pPositions;
    NiColorA *pColors;
    float *m_pfRadii;
    float *m_pfSizes;
    float *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    NiColorA *m_pkSubTextureOffsets;
    unsigned char *m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio, fSpeedToAspectAspect2, fSpeedToAspectSpeed1, fSpeedToAspectSpeed2;
    unsigned short usFlags;
};
// src: PC_PDB_2019 NiPSysData
class NiPSysData : public NiParticlesData
{
  public:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};
// src: PC_PDB_2019 NiMeshPSysData
class NiMeshPSysData : public NiPSysData
{
};
// src: PC_PDB_2019 BSStripPSysData
class BSStripPSysData : public NiPSysData
{
};

// src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *) = 0;
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
};
// src: PC_PDB_2019 NiPSysBoundUpdateModifier
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetUpdateSkip(short);
    short m_sUpdateSkip;
    unsigned short m_usUpdateCount;
    NiBound *m_pkSkipBounds;

  protected:
    void UpdateMeshBounds(float, NiMeshPSysData *);
    void UpdateStripBounds(float, BSStripPSysData *, NiPoint3 *);
};
extern const NiRTTI DAT_145c0bf40, DAT_145c0c350;

inline float MinFloat(float a, float b)
{
    return a >= b ? b : a;
}
inline float MaxFloat(float a, float b)
{
    return a > b ? a : b;
}
// Length of the x, y, z lanes, splatted to all four lanes (the SSE2 form of the vector library's 3-vector length).
inline __m128 Vector3Length(__m128 v)
{
    __m128 lengthSq = _mm_mul_ps(v, v);
    __m128 temp = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(1, 2, 1, 2));
    lengthSq = _mm_add_ss(lengthSq, temp);
    temp = _mm_shuffle_ps(temp, temp, _MM_SHUFFLE(1, 1, 1, 1));
    lengthSq = _mm_add_ss(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    return _mm_sqrt_ps(lengthSq);
}

inline void StorePoint(NiPoint3 &destination, __m128 point)
{
    __m128 y = _mm_shuffle_ps(point, point, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(point, point, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&destination.x, point);
    destination.y = y.m128_f32[0];
    destination.z = _mm_cvtss_f32(z);
}
inline float PointLength(__m128 point)
{
    // Infinite lengths are discarded before the bound radius is stored.
    __m128 length = Vector3Length(point);
    length = _mm_and_ps(length, _mm_cmpneq_ps(length, DAT_142c4a520));
    return _mm_cvtss_f32(length);
}

static_assert(sizeof(NiObject) == 16, "NiObject");
static_assert(sizeof(NiObjectNET) == 40, "NiObjectNET");
static_assert(sizeof(NiPoint3) == 12, "NiPoint3");
static_assert(sizeof(NiPoint3A) == 16, "NiPoint3A");
static_assert(sizeof(NiBound) == 16, "NiBound");
static_assert(sizeof(NiAVObject) == 288, "NiAVObject");
static_assert(sizeof(BSGeometry) == 352, "BSGeometry");
static_assert(sizeof(NiParticles) == 368, "NiParticles");
static_assert(offsetof(BSGeometry, kModelBound) == 288, "model bound");
static_assert(sizeof(NiParticlesData) == 144, "NiParticlesData");
static_assert(sizeof(NiPSysData) == 176, "NiPSysData");
static_assert(offsetof(NiParticlesData, m_kBound) == 32, "particle bound");
static_assert(offsetof(NiParticlesData, m_pfRadii) == 72, "radii");
static_assert(offsetof(NiParticlesData, m_pfSizes) == 80, "sizes");
static_assert(sizeof(NiPSysModifier) == 48, "NiPSysModifier");
static_assert(sizeof(NiPSysBoundUpdateModifier) == 64, "NiPSysBoundUpdateModifier");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_sUpdateSkip) == 48, "skip");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_usUpdateCount) == 50, "count");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_pkSkipBounds) == 56, "saved bounds");

// src: PC_PDB_2019 0x141c6b950
bool NiPSysBoundUpdateModifier::Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *, NiColorA *)
{
    unsigned short active = pkData->m_usActive;
    if (!active)
    {
        pkData->m_kBound.SetCenter(NiPoint3::ZERO);
        pkData->m_kBound.SetRadius(0.0f);
        m_usUpdateCount = 0;
    }
    else if (pkData->IsKindOf(&DAT_145c0bf40))
        UpdateMeshBounds(fTime, static_cast<NiMeshPSysData *>(pkData));
    else if (pkData->IsKindOf(&DAT_145c0c350))
        UpdateStripBounds(fTime, static_cast<BSStripPSysData *>(pkData), apVerts);
    else
    {
        if (m_sUpdateSkip == -1)
            SetUpdateSkip(static_cast<short>(pkData->m_usVertices / 50 + 1));
        const float *radii = pkData->m_pfRadii;
        const float *sizes = pkData->m_pfSizes;
        int step = active / 50 + 1;
        if (m_sUpdateSkip < step)
            step = m_sUpdateSkip;
        step = step > 1 ? step : 1;
        NiPoint3 kMin = apVerts[0];
        NiPoint3 kMax = kMin;
        for (int i = m_usUpdateCount; i < active; i += step)
        {
            float radius = sizes[i] * radii[i];
            kMin.x = MinFloat(kMin.x, apVerts[i].x - radius);
            kMax.x = MaxFloat(kMax.x, apVerts[i].x + radius);
            kMin.y = MinFloat(kMin.y, apVerts[i].y - radius);
            kMax.y = MaxFloat(kMax.y, apVerts[i].y + radius);
            kMin.z = MinFloat(kMin.z, apVerts[i].z - radius);
            kMax.z = MaxFloat(kMax.z, apVerts[i].z + radius);
        }
        __declspec(align(16)) NiPoint3A minimumCopy(kMin);
        __declspec(align(16)) NiPoint3A maximumCopy(kMax);
        const __m128 &minimum = *reinterpret_cast<const __m128 *>(&minimumCopy);
        const __m128 &maximum = *reinterpret_cast<const __m128 *>(&maximumCopy);
        __m128 center = _mm_mul_ps(_mm_add_ps(minimum, maximum), _mm_set1_ps(0.5f));
        __m128 extent = _mm_sub_ps(maximum, minimum);
        StorePoint(m_pkSkipBounds[m_usUpdateCount].m_kCenter, center);
        m_pkSkipBounds[m_usUpdateCount].m_fRadius = PointLength(extent) * 0.5f;
        for (int i = step; i < m_sUpdateSkip; ++i)
        {
            m_pkSkipBounds[i].SetCenter(NiPoint3::ZERO);
            m_pkSkipBounds[i].SetRadius(0.0f);
        }
        NiBound kTotal;
        kTotal.SetCenter(m_pkSkipBounds[m_usUpdateCount].m_kCenter);
        kTotal.SetRadius(m_pkSkipBounds[m_usUpdateCount].m_fRadius);
        for (int i = 1; i < step; ++i)
            if (m_pkSkipBounds[i].m_fRadius != 0.0f && m_pkSkipBounds[i].m_fRadius == m_pkSkipBounds[i].m_fRadius)
                kTotal.Merge(&m_pkSkipBounds[i]);
        pkData->m_kBound.SetCenter(kTotal.m_kCenter);
        pkData->m_kBound.SetRadius(kTotal.m_fRadius);
        if (pkData->m_kBound.m_fRadius == 0.0f || pkData->m_kBound.m_fRadius != pkData->m_kBound.m_fRadius)
            pkData->m_kBound.m_fRadius = pkData->m_pfRadii[0] * pkData->m_pfSizes[0];
        ++m_usUpdateCount;
        if (m_usUpdateCount >= step)
            m_usUpdateCount = 0;
    }
    m_pkTarget->kModelBound.SetCenterAndRadius(pkData->m_kBound.m_kCenter, pkData->m_kBound.m_fRadius);
    return true;
}
}   // namespace f4m_141c6b950
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
