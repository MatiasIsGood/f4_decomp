// src/f4staging/f4blk_141cc0000_8_f2_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x141cc8a50
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cc8a50 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x141cc8a50 (Mathisto edec9b8); WithinFrustum geometry, PC 1.10.163.
class NiNode;
class NiObjectGroup;
class NiStream;
class NiControllerManager;
class NiCollisionObject;
class NiTimeController;
class NiExtraDataContainer;
class BSMultiBound;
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
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
// src: CommonLibF4 NiObject family; PC OBB and sphere tables independently place GetPointWithin at slot 0x2F.
struct NiRTTI; struct NiCloningProcess;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_pkControllers;
    NiExtraDataContainer* m_pkExtraData;
};
class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};
template<class T, class Owner> class NiTFlags { public: T m_uFlags; };
template<class T> class NiRect { public: T m_left,m_right,m_top,m_bottom; };
// src: NiAVObject, PC PDB; fields after m_kWorld also determine the camera-frustum offset.
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64,NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};
static_assert(sizeof(NiBound)==0x10 && sizeof(NiAVObject)==0x120,"PC base scene layout");
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};
class NiCamera : public NiAVObject {
public:
    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist, m_fMaxFarNearRatio;
    NiRect<float> m_kPort;
    float m_fLODAdjust;
};
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    int WhichSide(const NiPoint3& kPt) const {
        float fDistance = m_kNormal.Dot(kPt) - m_fConstant;
        if (fDistance < 0.0f) return 2;
        return fDistance > 0.0f ? 1 : 0;
    }
};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
};
// src: PC PDB: the geometric Checks receive const references; the const receiver is significant.
class BSMultiBoundShape : public NiObject {
public:
    enum BSMBShapeType { kInvalid, kAABB, kOBB, kSphere, kCapsule };
    enum BSMBIntersectResult { kNone, kPartial, kContainsTarget };
    enum BSMBCullResult { kUntested, kVisible, kCulled, kOccluded };
    // Names of unused neighboring slots follow CommonLibF4; this function calls only GetPointWithin.
    virtual BSMBShapeType QType();
    virtual float QMultiBoundRadius();
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
    virtual BSMBIntersectResult CheckBound(const BSMultiBound&) const;
    virtual bool WithinFrustum(const NiFrustumPlanes&) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes&) const;
    virtual bool GetNiBound(NiBound*);
    virtual bool GetPointWithin(const NiPoint3&) const;
    virtual void SetCenter(const NiPoint3&);
    virtual bool MoveToWorld(const NiTransform&);
    BSMBCullResult kCullResult;
};
static_assert(sizeof(BSMultiBoundShape)==0x18, "PC bound shape");
class BSOcclusionShape : public NiObject {
public:
    NiPoint3A kCenter;
    NiMatrix3 kRotation;
    int kCullResult;
    bool bDirtyVertices;
};
class BSOcclusionBox : public BSOcclusionShape {
public:
    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape* pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6];
    unsigned uiHullIndex[8];
    unsigned uiHullLength;
    void UpdateVertices();
    bool WithinFrustum(const NiCamera& aCamera, const NiFrustumPlanes& aPlanes);
};
static_assert(sizeof(BSOcclusionBox) == 544 && sizeof(NiCamera) == 416, "PDB layouts");
static inline __m128 Axis(const NiPoint4& row) {
    return _mm_load_ps(row.m_pt);
}
// src: PC_PDB_2019 0x140187530 NiMatrix3::GetCol, full padded column
static __forceinline void GetCol(const NiMatrix3& matrix, unsigned i, NiPoint3A& col) {
    _mm_store_ps(&col.x, _mm_load_ps(matrix.m_pEntry[i].m_pt));
}
static __forceinline __m128 AlignedPoint(const NiPoint3& p) {
    __declspec(align(16)) NiPoint3A result(p);
    return _mm_load_ps(&result.x);
}
static inline float Project(const NiPoint3A& point, const NiPoint4& row) {
    __m128 p = _mm_mul_ps(_mm_load_ps(&point.x), Axis(row));
    // src: PC_PDB_2019 0x140022d50 NiPoint3A::Dot
    __m128 yz = _mm_shuffle_ps(p, p, 0x99);
    p = _mm_add_ss(p, yz);
    p = _mm_add_ss(p, _mm_shuffle_ps(yz, yz, 0x55));
    return _mm_cvtss_f32(p);
}

// Keep the vector operations in single precision throughout corner construction.
static __forceinline NiPoint3A mul(const NiPoint3A& a, const NiPoint3A& b) {
    NiPoint3A r;
    r = _mm_mul_ps(a, b);
    return r;
}

static __forceinline NiPoint3A add(const NiPoint3A& a, const NiPoint3A& b) {
    NiPoint3A r;
    r = _mm_add_ps(a, b);
    return r;
}

static __forceinline NiPoint3A sub(const NiPoint3A& a, const NiPoint3A& b) {
    NiPoint3A r;
    r = _mm_sub_ps(a, b);
    return r;
}

static __forceinline NiPoint3A scaled(const NiPoint3A& axis, float length) {
    return NiPoint3A(_mm_mul_ps(axis, _mm_set1_ps(length)));
}
static __forceinline NiPoint3A scaled(float length, const NiPoint3A& axis) {
    return NiPoint3A(_mm_mul_ps(_mm_set1_ps(length), axis));
}
static __forceinline NiPoint3A translate(const NiPoint3A& a, const NiPoint3A& b) {
    __declspec(align(16)) NiPoint3A r;
    _mm_store_ps(&r.x, _mm_add_ps(a, b));
    return r;
}

static __forceinline NiPoint3A leftSlope(const NiPoint3A& axis, float right) {
    return sub(_mm_setzero_ps(), scaled(axis, right));
}

bool BSOcclusionBox::WithinFrustum(const NiCamera& aCamera, const NiFrustumPlanes& aPlanes)
{
    bool visible = true;
    UpdateVertices();
    // A volume containing the camera cannot act as an occluder.
    if (pMBShape->GetPointWithin(aCamera.m_kWorld.m_Translate))
        return false;

    // An active plane rejects the box only if all eight vertices are outside it.
    unsigned mask = 1;
    for (unsigned i = 0; i < 6 && visible; ++i, mask <<= 1) {
        if (aPlanes.m_uiActivePlanes & mask) {
            bool outside = true;
            for (unsigned j = 0; j < 8 && outside; ++j)
                outside = aPlanes.m_akCullingPlanes[i].WhichSide(kCachedVertices[j]) == 2;
            visible = !outside;
        }
    }

    if (visible) {
        const NiTransform& cameraWorld = aCamera.m_kWorld;
        NiPoint3 P = NiPoint3A(_mm_sub_ps(AlignedPoint(cameraWorld.m_Translate), kCenter));
        __declspec(align(16)) NiPoint3A V(NiPoint3::ZERO);
        __declspec(align(16)) NiPoint3A U(NiPoint3::ZERO);
        __declspec(align(16)) NiPoint3A R(NiPoint3::ZERO);
        GetCol(aCamera.m_kWorld.m_Rotate, 0, V);
        GetCol(aCamera.m_kWorld.m_Rotate, 1, U);
        GetCol(cameraWorld.m_Rotate, 2, R);

        // V points forward, U up and R right. Each corner is relative to the box center.
        // The game uses symmetric perspective slopes even for an orthographic camera.
        const NiFrustum kfrustum = aCamera.m_kViewFrustum;
        __declspec(align(16)) NiPoint3A pfrustumpt[8];
        __declspec(align(16)) NiPoint3A kproj;
        const __m128 offsetU = scaled(aCamera.m_kViewFrustum.m_fTop, U);
        const __m128 offsetR = scaled(aCamera.m_kViewFrustum.m_fRight, R);

        // Far plane, in upper-right, upper-left, lower-right, lower-left order.
        {
            pfrustumpt[0] = mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fFar));
            pfrustumpt[0] += add(scaled(kfrustum.m_fFar, offsetR), scaled(kfrustum.m_fFar, offsetU));
            pfrustumpt[0] = translate(AlignedPoint(P), pfrustumpt[0]);
        }
        {
            __declspec(align(16)) NiPoint3A center(P);
            pfrustumpt[1] = scaled(kfrustum.m_fFar, offsetU);
            pfrustumpt[1] += scaled(leftSlope(R, aCamera.m_kViewFrustum.m_fRight), kfrustum.m_fFar);
            pfrustumpt[1] = add(mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fFar)), pfrustumpt[1]);
            center += pfrustumpt[1];
            pfrustumpt[1] = _mm_load_ps(&center.x);
        }
        {
            const NiPoint3A lowerRight = sub(scaled(kfrustum.m_fFar, offsetR),
                                            scaled(kfrustum.m_fFar, offsetU));
            pfrustumpt[2] = AlignedPoint(P);
            pfrustumpt[2] += add(mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fFar)), lowerRight);
        }
        {
            NiPoint3A corner;
            corner = add(
                mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fFar)),
                sub(scaled(leftSlope(R, aCamera.m_kViewFrustum.m_fRight), kfrustum.m_fFar),
                    scaled(kfrustum.m_fFar, offsetU)));
            pfrustumpt[3] = add(AlignedPoint(P), corner);
        }

        // Near plane, in the same order.
        {
            pfrustumpt[4] = mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fNear));
            pfrustumpt[4] += add(
                mul(_mm_set1_ps(kfrustum.m_fNear), offsetU),
                scaled(kfrustum.m_fNear, scaled(R, aCamera.m_kViewFrustum.m_fRight)));
            pfrustumpt[4] = translate(AlignedPoint(P), pfrustumpt[4]);
        }
        {
            __declspec(align(16)) NiPoint3A center(P);
            pfrustumpt[5] = mul(_mm_set1_ps(kfrustum.m_fNear), offsetU);
            pfrustumpt[5] += mul(leftSlope(R, aCamera.m_kViewFrustum.m_fRight), _mm_set1_ps(kfrustum.m_fNear));
            pfrustumpt[5] = add(mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fNear)), pfrustumpt[5]);
            center += pfrustumpt[5];
            pfrustumpt[5] = _mm_load_ps(&center.x);
        }
        {
            pfrustumpt[6] = AlignedPoint(P);
            pfrustumpt[6] += add(
                mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fNear)),
                sub(scaled(kfrustum.m_fNear, scaled(R, aCamera.m_kViewFrustum.m_fRight)),
                    mul(_mm_set1_ps(kfrustum.m_fNear), offsetU)));
        }
        {
            NiPoint3A corner;
            corner = add(
                mul(_mm_load_ps(&V.x), _mm_set1_ps(kfrustum.m_fNear)),
                sub(mul(leftSlope(R, aCamera.m_kViewFrustum.m_fRight), _mm_set1_ps(kfrustum.m_fNear)),
                    mul(_mm_set1_ps(kfrustum.m_fNear), offsetU)));
            pfrustumpt[7] = add(AlignedPoint(P), corner);
        }

        // Project onto the three box axes. An interval touching a face still intersects.
        __declspec(align(16)) NiPoint3A kmin = NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX);
        __declspec(align(16)) NiPoint3A kmax = NiPoint3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        const NiMatrix3 kRot = kRotation;
        for (unsigned j = 0; j < 8; ++j) {
            kproj = NiPoint3(Project(pfrustumpt[j], kRot.m_pEntry[0]),
                             Project(pfrustumpt[j], kRot.m_pEntry[1]),
                             Project(pfrustumpt[j], kRot.m_pEntry[2]));
            kmin = _mm_min_ps(kmin, kproj);
            kmax = _mm_max_ps(kmax, kproj);
        }
        if (kmin.x > kHalfExtents.x || kmax.x < -kHalfExtents.x ||
            kmin.y > kHalfExtents.y || kmax.y < -kHalfExtents.y ||
            kmin.z > kHalfExtents.z || kmax.z < -kHalfExtents.z)
            return false;
    }
    return visible;
}
}   // namespace f4m_141cc8a50
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
