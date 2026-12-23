// src/f4staging/f4blk_141c60000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>

// @f4 0x141c6c0e0
namespace f4m_141c6c0e0 {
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
namespace BSStringPool
{
struct Entry;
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

// src: PC_PDB_2019 NiPoint3
class NiPoint3
{
  public:
    NiPoint3()
    {
    }
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3 &operator+=(const NiPoint3 &other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3 &operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float x, y, z;
};
extern const NiPoint3 DAT_145c08da0;
// src: PC_PDB_2019 NiBound
// Alignment inferred from bound placement in containing objects.
class __declspec(align(16)) NiBound
{
  public:
    NiBound() : m_kCenter(DAT_145c08da0), m_iRadiusAsInt(0)
    {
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
    NiBound m_kBound;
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
// src: PC_PDB_2019 BSStripPSysData
class BSStripPSysData : public NiPSysData
{
  public:
    struct PointData
    {
        NiPoint3 kPoint;
        NiPoint3 kVertex[4];
        NiPoint3 kStartVertex[4];
        NiPoint3 kDir;
        NiPoint3 kNormal[2];
        NiPoint3 kVelocity;
        NiColorA kColor;
        float fSize, fRadii, fBirthTime;
    };
    struct StripData
    {
        PointData *pPointList;
        int usPointCount, usHighestPointCount, usMaxPointCount, iFirstIndex, iLastIndex;
        float fLastTime, fTimeOfLastNewSegment;
    };
    const NiPoint3 *FUN_141c7e060(unsigned short, unsigned short) const;
    float FUN_141c7e030(unsigned short, unsigned short) const;
    float FUN_141c7e000(unsigned short, unsigned short) const;
    unsigned short GetPointCount(unsigned short) const;
    StripData *pStripList;
    float fStartCapSize, fEndCapSize, fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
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
    void UpdateStripBounds(float, BSStripPSysData *, NiPoint3 *);
};
inline float MinFloat(float a, float b)
{
    return a < b ? a : b;
}
inline float MaxFloat(float a, float b)
{
    return a > b ? a : b;
}
static_assert(sizeof(NiPoint3) == 12, "point");
static_assert(sizeof(NiBound) == 16, "bound");
static_assert(__alignof(NiBound) == 16, "bound alignment");
static_assert(sizeof(NiParticlesData) == 144, "particle data");
static_assert(offsetof(NiParticlesData, m_kBound) == 32, "particle bound");
static_assert(offsetof(NiParticlesData, m_usActive) == 20, "active count");
static_assert(sizeof(NiPSysData) == 176, "system data");
static_assert(sizeof(BSStripPSysData) == 208, "strip data");
static_assert(offsetof(BSStripPSysData, pStripList) == 176, "strip list");
static_assert(sizeof(BSStripPSysData::StripData) == 40, "strip record");
static_assert(offsetof(BSStripPSysData::StripData, usPointCount) == 8, "point count");
static_assert(offsetof(BSStripPSysData::StripData, usMaxPointCount) == 16, "capacity");
static_assert(offsetof(BSStripPSysData::StripData, iFirstIndex) == 20, "first point");
static_assert(sizeof(BSStripPSysData::PointData) == 184, "point record");
static_assert(offsetof(BSStripPSysData::PointData, kVertex) == 12, "vertex");
static_assert(offsetof(BSStripPSysData::PointData, fSize) == 172, "size");
static_assert(offsetof(BSStripPSysData::PointData, fRadii) == 176, "radii");
static_assert(sizeof(NiPSysModifier) == 48, "modifier");
static_assert(sizeof(NiPSysBoundUpdateModifier) == 64, "bounds modifier");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_sUpdateSkip) == 48, "skip");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_usUpdateCount) == 50, "history index");
static_assert(offsetof(NiPSysBoundUpdateModifier, m_pkSkipBounds) == 56, "history bounds");
// src: PC_PDB_2019 0x141c6c0e0
void NiPSysBoundUpdateModifier::UpdateStripBounds(float, BSStripPSysData *pkStripData, NiPoint3 *)
{
    unsigned short active = pkStripData->m_usActive;
    if (m_sUpdateSkip == -1)
        SetUpdateSkip(static_cast<short>(pkStripData->m_usVertices / 10 + 1));
    unsigned short skip = static_cast<unsigned short>(m_sUpdateSkip);
    unsigned short step = static_cast<unsigned short>(active / 10 + 1);
    if (step > 1)
        step = 1;
    else if (step < skip)
        step = skip;
    float minX = FLT_MAX, minY = FLT_MAX, minZ = FLT_MAX;
    float maxX = -FLT_MAX, maxY = -FLT_MAX, maxZ = -FLT_MAX;
    for (unsigned short strip = m_usUpdateCount; strip < active; strip += step)
    {
        unsigned int count = pkStripData->GetPointCount(strip);
        if (count >= 2)
        {
            unsigned short point = static_cast<unsigned short>(pkStripData->pStripList[strip].iFirstIndex);
            for (unsigned short visited = 0; visited < count; ++visited)
            {
                const NiPoint3 *position = pkStripData->FUN_141c7e060(strip, point);
                float radius = pkStripData->FUN_141c7e030(strip, point) * pkStripData->FUN_141c7e000(strip, point);
                minX = MinFloat(minX, position->x - radius);
                maxX = MaxFloat(maxX, position->x + radius);
                minY = MinFloat(minY, position->y - radius);
                maxY = MaxFloat(maxY, position->y + radius);
                minZ = MinFloat(minZ, position->z - radius);
                maxZ = MaxFloat(maxZ, position->z + radius);
                int capacity = pkStripData->pStripList[strip].usMaxPointCount;
                int next = (point + 1) % capacity;
                if (next < 0)
                    next += capacity;
                point = static_cast<unsigned short>(next);
            }
        }
    }
    if (minX != FLT_MAX)
    {
        NiPoint3 center(minX, minY, minZ);
        center += NiPoint3(maxX, maxY, maxZ);
        center *= 0.5f;
        m_pkSkipBounds[m_usUpdateCount].SetCenter(center);
        NiPoint3 extent(maxX - minX, maxY - minY, maxZ - minZ);
        m_pkSkipBounds[m_usUpdateCount].SetRadius(
            sqrtf(extent.x * extent.x + extent.y * extent.y + extent.z * extent.z) * 0.5f);
        for (unsigned int clearIndex = step; clearIndex < static_cast<unsigned int>(m_sUpdateSkip); ++clearIndex)
        {
            m_pkSkipBounds[clearIndex].SetCenter(DAT_145c08da0);
            m_pkSkipBounds[clearIndex].SetRadius(0.0f);
        }
        NiBound total;
        total.SetCenter(m_pkSkipBounds[m_usUpdateCount].m_kCenter);
        total.SetRadius(m_pkSkipBounds[m_usUpdateCount].m_fRadius);
        for (unsigned int mergeIndex = 1; mergeIndex < step; ++mergeIndex)
            if (m_pkSkipBounds[mergeIndex].m_fRadius != 0.0f)
                total.Merge(&m_pkSkipBounds[mergeIndex]);
        pkStripData->m_kBound.SetCenter(total.m_kCenter);
        pkStripData->m_kBound.SetRadius(total.m_fRadius);
        if (pkStripData->m_kBound.m_fRadius == 0.0f)
            pkStripData->m_kBound.m_fRadius = 1.0f;
    }
    else
    {
        pkStripData->m_kBound.SetCenter(DAT_145c08da0);
        pkStripData->m_kBound.SetRadius(0.0f);
    }
    ++m_usUpdateCount;
    if (m_usUpdateCount >= step)
        m_usUpdateCount = 0;
}
}   // namespace f4m_141c6c0e0

// @f4 0x141c6cc00
namespace f4m_141c6cc00 {
// NiPSysBoxEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysBoxEmitter fields are the same.

struct NiPSysBoxEmitter
{
	char pad00[0x78];
	float field78;  // +0x78
	float field7C;  // +0x7C
	float field80;  // +0x80
};

bool FUN_141c7f6d0(NiPSysBoxEmitter* self, NiPSysBoxEmitter* other);

bool FUN_141c6cc00(NiPSysBoxEmitter* self, NiPSysBoxEmitter* other)
{
	return FUN_141c7f6d0(self, other) && self->field78 == other->field78 && self->field7C == other->field7C && self->field80 == other->field80;
}
}   // namespace f4m_141c6cc00
