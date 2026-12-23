// src/f4staging/f4blk_141c70000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <math.h>

// @f4 0x141c78380
namespace f4m_141c78380 {
// NiPSysRotationModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the rotation speeds, angles, flags and axis are the same.

struct NiPSysRotationModifier
{
	char pad00[0x30];
	float field30;  // +0x30
	float field34;  // +0x34
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	bool field4C;  // +0x4C
	bool field4D;  // +0x4D
};

bool FUN_141c64ff0(NiPSysRotationModifier* self, NiPSysRotationModifier* other);

bool FUN_141c78380(NiPSysRotationModifier* self, NiPSysRotationModifier* other)
{
	return FUN_141c64ff0(self, other) && other->field30 == self->field30
		&& other->field34 == self->field34
		&& other->field4D == self->field4D
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field4C == self->field4C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48;
}
}   // namespace f4m_141c78380

// @f4 0x141c785b0
namespace f4m_141c785b0 {
struct Tag {};

extern unsigned char DAT_142e2c530[];
extern unsigned char DAT_14384c824[];
extern unsigned char DAT_145c0c2c8[];
extern unsigned char DAT_145c0c2cc[];

bool FUN_141c785b0(__int64 a0, float fTime, __int64 pkData, Tag a3)
{
    float* pfRotationAngles = *(float**)((uint8_t*)pkData + 0x58);
    if (pfRotationAngles != 0)
    {
        float* pfRotationSpeeds = *(float**)((uint8_t*)pkData + 0x98);
        unsigned int zero = 0;
        unsigned short us = (unsigned short)zero;
        if (us < *(unsigned short*)((uint8_t*)pkData + 0x14))
        {
            float twoPi = *(float*)DAT_14384c824;
            float maxSpeedInit = *(float*)DAT_142e2c530;
            unsigned int guard = *(unsigned int*)DAT_145c0c2cc;
            float zeroF = 0.0f;
            float maxSpeed = *(float*)DAT_145c0c2c8;
            do
            {
                __int64 pkInfo = *(__int64*)((uint8_t*)pkData + 0x90);
                unsigned __int64 idx = (unsigned __int64)us;
                float age = fTime;
                __int64 floatOff = (__int64)(idx << 2);
                __int64 infoOff = (__int64)(idx << 5);
                age = age - *(float*)((uint8_t*)infoOff + pkInfo + 0x14);
                if (!(age >= zeroF))
                {
                    age = zeroF;
                }
                float spd = age * *(float*)((uint8_t*)pfRotationSpeeds + floatOff);
                float newVal = spd + *(float*)((uint8_t*)pfRotationAngles + floatOff);
                *(float*)((uint8_t*)pfRotationAngles + floatOff) = newVal;
                unsigned char bit = (unsigned char)((unsigned char)guard & (unsigned char)1);
                if (bit == 0)
                {
                    guard = (unsigned int)(guard | (unsigned int)1);
                    maxSpeed = maxSpeedInit;
                }
                if (!(newVal <= maxSpeed))
                {
                    *(int*)((uint8_t*)pfRotationAngles + floatOff) = (int)zero;
                    goto Lnext;
                }
                if (!(newVal <= twoPi))
                {
                    do
                    {
                        newVal = newVal - twoPi;
                    } while (newVal > twoPi);
                    *(float*)((uint8_t*)pfRotationAngles + floatOff) = newVal;
                }
            Lnext:
                us = (unsigned short)(us + 1);
            } while (us < *(unsigned short*)((uint8_t*)pkData + 0x14));
            *(float*)DAT_145c0c2c8 = maxSpeed;
            *(int*)DAT_145c0c2cc = (int)guard;
        }
    }
    return true;
}
}   // namespace f4m_141c785b0

// @f4 0x141c786b0
namespace f4m_141c786b0 {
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
};

class NiColorA;
class IRendererResourceManager;
namespace BSRandom
{
float Float(float aMin, float aMax);
float Float0To1();
} // namespace BSRandom
extern float DAT_145c09030[512];
extern float DAT_145c09830[512];
extern const float DAT_14384c824;
extern const float DAT_14384c81c;
extern IRendererResourceManager *DAT_145c08f08;

inline float NiSqrt(float value)
{
    return sqrtf(value);
}
inline float NiCosQ(float angle)
{
    int index = static_cast<int>((512.0f / DAT_14384c824) * angle) & 511;
    return DAT_145c09830[index];
}

// src: PC_PDB_2019 0x140323310
inline void NiSinCosQ(float angle, float &sine, float &cosine)
{
    int index = static_cast<int>((512.0f / DAT_14384c824) * angle) & 511;
    sine = DAT_145c09030[index];
    cosine = DAT_145c09830[index];
}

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
    NiPoint3 operator+(const NiPoint3 &other) const
    {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }
    NiPoint3 operator-(const NiPoint3 &other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    float Dot(const NiPoint3 &other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
    NiPoint3 Cross(const NiPoint3 &other) const
    {
        return NiPoint3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }
    float Length() const
    {
        return NiSqrt(Dot(*this));
    }
    void Unitize()
    {
        float length = Length();
        if (length > 1e-6f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
    float x, y, z;
};
// src: PC_PDB_2019 NiBound
class NiBound
{
  public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
// src: PC_PDB_2019 NiParticleInfo
class NiParticleInfo
{
  public:
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan, m_fLastUpdate;
    unsigned short m_usGeneration, m_usCode;
    short sSubTexFrame;
    unsigned short sSubTexFrameCount;
};
// src: PC_PDB_2019 NiParticlesData
class NiParticlesData : public NiObject
{
  public:
    unsigned char GetFlag(unsigned int bit) const
    {
        return static_cast<unsigned char>(usFlags >> bit) & 1;
    }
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
// src: PC_PDB_2019 NiPSysModifier
class NiPSysModifier : public NiObject
{
  public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *) = 0;
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *) = 0;
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
};
// src: PC_PDB_2019 NiPSysRotationModifier
class NiPSysRotationModifier : public NiPSysModifier
{
  public:
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    float m_fInitialRotSpeed, m_fInitialRotSpeedVar, m_fInitialRotAngle, m_fInitialRotAngleVar;
    NiPoint3 m_kInitialAxis;
    bool m_bRandomInitialAxis, m_bRandomRotSpeedSign;
};

inline void ReadCameraVectors(IRendererResourceManager *manager, NiPoint3 &up, NiPoint3 &right, NiPoint3 &direction)
{
    // The shared headers do not yet declare this renderer interface's virtual entries.
    typedef void (*CameraVectors)(IRendererResourceManager *, NiPoint3 &, NiPoint3 &, NiPoint3 &);
    CameraVectors *table = *reinterpret_cast<CameraVectors **>(manager);
    table[51](manager, up, right, direction);
}

static_assert(sizeof(NiObject) == 16, "NiObject");
static_assert(sizeof(NiPoint3) == 12, "NiPoint3");
static_assert(sizeof(BSFixedString) == 8, "BSFixedString");
static_assert(sizeof(NiBound) == 16, "NiBound");
static_assert(sizeof(NiParticleInfo) == 32, "particle info");
static_assert(offsetof(NiParticleInfo, m_kVelocity) == 0, "velocity");
static_assert(sizeof(NiParticlesData) == 144, "NiParticlesData");
static_assert(sizeof(NiPSysData) == 176, "NiPSysData");
static_assert(offsetof(NiParticlesData, m_pfRotationAngles) == 88, "angles");
static_assert(offsetof(NiParticlesData, m_pkRotationAxes) == 96, "axes");
static_assert(offsetof(NiParticlesData, usFlags) == 140, "flags");
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 144, "particle records");
static_assert(offsetof(NiPSysData, m_pfRotationSpeeds) == 152, "speeds");
static_assert(sizeof(NiPSysModifier) == 48, "NiPSysModifier");
static_assert(sizeof(NiPSysRotationModifier) == 80, "rotation modifier");
static_assert(offsetof(NiPSysRotationModifier, m_fInitialRotSpeed) == 48, "initial speed");
static_assert(offsetof(NiPSysRotationModifier, m_fInitialRotAngle) == 56, "initial angle");
static_assert(offsetof(NiPSysRotationModifier, m_kInitialAxis) == 64, "initial axis");
static_assert(offsetof(NiPSysRotationModifier, m_bRandomInitialAxis) == 76, "random axis");
static_assert(offsetof(NiPSysRotationModifier, m_bRandomRotSpeedSign) == 77, "random speed sign");

// src: PC_PDB_2019 0x141c786b0
void NiPSysRotationModifier::Initialize(NiPSysData *pkData, unsigned short usNewParticle, NiPoint3 *)
{
    NiPoint3 *axes = pkData->m_pkRotationAxes;
    if (axes)
    {
        NiPoint3 &axis = axes[usNewParticle];
        if (m_bRandomInitialAxis)
        {
            float z = NiCosQ(BSRandom::Float0To1() * 3.1415927f);
            float radius = NiSqrt(1.0f - z * z);
            float random = BSRandom::Float0To1();
            float twoPi = DAT_14384c824;
            float azimuth = random * twoPi;
            float sine, cosine;
            NiSinCosQ(azimuth, sine, cosine);
            // Convert the planar cosine/sine basis to the particle axis basis.
            NiPoint3 planar(cosine, sine, 0.0f);
            planar.y *= radius;
            planar.x *= radius;
            axis.z = z;
            axis.x = planar.y;
            axis.y = planar.x;
        }
        else
            axis = m_kInitialAxis;
    }
    if (pkData->m_pfRotationAngles)
    {
        if (pkData->m_pkParticleInfo && pkData->GetFlag(1))
        {
            NiPoint3 kcamup, kcamright, kcamdir;
            ReadCameraVectors(DAT_145c08f08, kcamup, kcamright, kcamdir);
            NiPoint3 velocity = pkData->m_pkParticleInfo[usNewParticle].m_kVelocity;
            velocity.Unitize();
            NiPoint3 projected = kcamup * velocity.Dot(kcamup) + kcamright * velocity.Dot(kcamright);
            projected.Unitize();
            NiPoint3 crossed = projected.Cross(kcamup);
            crossed.Unitize();
            m_fInitialRotAngle = acosf(projected.Dot(kcamup));
            if ((crossed - kcamdir).Length() < 0.5f)
                m_fInitialRotAngle = DAT_14384c81c - m_fInitialRotAngle;
        }
        float angle = BSRandom::Float(-1.0f, 1.0f) * m_fInitialRotAngleVar + m_fInitialRotAngle;
        pkData->m_pfRotationAngles[usNewParticle] = angle;
        float speed = BSRandom::Float(-1.0f, 1.0f) * m_fInitialRotSpeedVar + m_fInitialRotSpeed;
        if (m_bRandomRotSpeedSign && BSRandom::Float0To1() <= 0.5f)
            speed = -speed;
        pkData->m_pfRotationSpeeds[usNewParticle] = speed;
    }
}
}   // namespace f4m_141c786b0
