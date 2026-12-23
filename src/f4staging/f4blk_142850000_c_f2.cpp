// src/f4staging/f4blk_142850000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "NiRefObject.h"

// @f4 0x14285c300
namespace f4m_14285c300 {
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

struct NiLight {
    char pad0[0xa0];
    NiPoint3 kWorldTranslate;
    char pad1[0x138 - 0xa0 - sizeof(NiPoint3)];
    float fRange;
};

class BSLight {
public:
    char pad0[0x14];
    float fLuminance;
    char pad1[0xb8 - 0x18];
    NiLight* spLight;

    // src: PC_PDB_2019 0x14285c300
    float GetLuminanceToBound(NiBound* apBound);
};

// src: PC_PDB_2019 0x14285c300
float BSLight::GetLuminanceToBound(NiBound* apBound)
{
    float dx = spLight->kWorldTranslate.x - apBound->m_kCenter.x;
    float dy = spLight->kWorldTranslate.y - apBound->m_kCenter.y;
    float dz = spLight->kWorldTranslate.z - apBound->m_kCenter.z;
    float distSq = dx * dx;
    distSq = distSq + dy * dy;
    distSq = distSq + dz * dz;
    float dist = sqrtf(distSq);
    fLuminance = (dist - apBound->m_fRadius) / spLight->fRange;
    return fLuminance;
}
}   // namespace f4m_14285c300

// @f4 0x14285c360
namespace f4m_14285c360 {
// src: PC_PDB_2019 0x14285c360

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    float Length() const { return sqrtf(x * x + y * y + z * z); }

    NiPoint3& operator-=(NiPoint3 const& rhs)
    {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }
};

class NiBound
{
public:
    NiPoint3 m_kCenter;   // 0x00
    float m_fRadius;      // 0x0c
};

class NiLight
{
public:
    char m_unknown00[0xa0];
    NiPoint3 m_kTranslate;   // 0xa0
    char m_unknown0ac[0x8c];
    float m_fLuminance;      // 0x138
};

class BSLight
{
public:
    char m_unknown00[0xb8];
    NiLight* spLight;   // 0xb8

    float CalculateLuminanceToBound(NiBound const* apBound) const;
};

float BSLight::CalculateLuminanceToBound(NiBound const* apBound) const
{
    NiPoint3 kDelta = spLight->m_kTranslate;
    kDelta -= apBound->m_kCenter;

    float fDist = kDelta.Length();

    return (fDist - apBound->m_fRadius) / spLight->m_fLuminance;
}
}   // namespace f4m_14285c360

// @f4 0x14285c570
namespace f4m_14285c570 {
// src: PC_PDB_2019 0x14285c570 (function name, parameter names, the local)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual
// slots of the stand-in types; untouched ranges are gaps named by their offset; the stand-ins' virtual lists are
// partial: only the slots this function and its helpers reach are declared)

class BSFadeNode;
class BSGeometry;
class BSMultiBoundRoom;
class NiCamera;
class NiLight;
class NiNode;
class NiRTTI;
class NiSwitchNode;

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the conversion and the
// dereference, Acquire and Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject) apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject) apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (members, the size, 0xc)
class NiColor
{
public:
    float r;
    float g;
    float b;
};

// src: PDB 1.10.155 (members, the size, 0x10)
class NiBound
{
public:
    const NiBound& operator=(const NiBound& aRhs)
    {
        m_kCenter = aRhs.m_kCenter;
        m_fRadius = aRhs.m_fRadius;
        return *this;
    }

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PDB 1.10.155 (virtual slots 0 and 2 to 6, the overload pair in descending slot order, the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

// src: PDB 1.10.155 (base, virtual slots 0 and 2 to 6, members at their offsets, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (the flags template: its member and GetBit, and its parameter)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, virtual slots 0 and 2 to 6, members at their offsets, the mask members the code
// uses, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 APP_CULLED_MASK = 0x1;
    static const unsigned __int64 ALWAYS_DRAW = 0x800;
    static const unsigned __int64 TOP_FADENODE = 0x4000;
    static const unsigned __int64 ACCUMULATED = 0x40000000000ULL;

    uint8_t unknown028[0x88];
    NiBound m_kWorldBound;
    uint8_t unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x170)
class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    uint8_t unknown148[0x8];
    NiBound ModelBound;
    uint8_t unknown160[0x10];
};

// src: PDB 1.10.155 (base, member at its offset, the size, 0x160)
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    uint8_t unknown130[0x30];
};

// src: PDB 1.10.155 (members, the constructors, the size, 0x1c)
class NiFrustum
{
public:
    NiFrustum(float afLeft, float afRight, float afTop, float afBottom, float afNear, float afFar, bool abOrtho);
    NiFrustum(bool abOrtho);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: PC_PDB_2019 0x141bac520 (the method and its parameter); src: PDB 1.10.155 (base, member at its offset, the size, 0x1a0)
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& arFrustum);

    uint8_t unknown120[0x40];
    NiFrustum m_kViewFrustum;
    uint8_t unknown17c[0x24];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x190)
class BSLight : public NiRefObject
{
public:
    uint8_t unknown010[0x90];
    union
    {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    uint8_t unknown0c0[0x88];
    NiPointer<BSGeometry> spGeometry;
    uint8_t unknown150[0x20];
    uint8_t unknown170[0x3];
    bool bPortalStrict;
    uint8_t unknown174[0x1c];

    void SetFrustumFOV(float afXFOV, float afYFOV, NiCamera* apCamera, float afNearClip, float afFarClip);
};

// src: PDB 1.10.155 (DEG_TO_RAD)
extern const float DAT_1438c9510;

// src: PC_PDB_2019 0x14285c570
void BSLight::SetFrustumFOV(float afXFOV, float afYFOV, NiCamera* apCamera, float afNearClip, float afFarClip)
{
    float fHalfXFOV = afXFOV * 0.5f;
    float fMaxAngle = DAT_1438c9510 * 160.0f;
    float fMinAngle = DAT_1438c9510;
    float fMinXFOV = fMaxAngle < fHalfXFOV ? fMaxAngle : fHalfXFOV;
    fHalfXFOV = fMinAngle > fMinXFOV ? fMinAngle : fMinXFOV;
    float fTanX = tanf(fHalfXFOV);
    float fTanY = fTanX;
    if (afYFOV > 0.0f || fabsf(afXFOV - afYFOV) > 0.001f)
    {
        float fHalfYFOV = afYFOV * 0.5f;
        fMaxAngle = fMaxAngle < fHalfYFOV ? fMaxAngle : fHalfYFOV;
        float fClampedYFOV = fMinAngle > fMaxAngle ? fMinAngle : fMaxAngle;
        fTanY = tanf(fClampedYFOV);
    }

    NiFrustum kfrustum(false);
    kfrustum = apCamera->m_kViewFrustum;
    kfrustum.m_fLeft = -fTanX;
    kfrustum.m_fBottom = -fTanY;
    kfrustum.m_fRight = fTanX;
    kfrustum.m_fTop = fTanY;
    kfrustum.m_fNear = afNearClip;
    kfrustum.m_fFar = spLight ? spLight->m_kSpec.r : afFarClip;
    apCamera->SetViewFrustum(kfrustum);
}
}   // namespace f4m_14285c570
