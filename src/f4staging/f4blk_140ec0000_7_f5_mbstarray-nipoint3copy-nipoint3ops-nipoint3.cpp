// src/f4staging/f4blk_140ec0000_7_f5_mbstarray-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "Setting.h"
#include "BSTArray.h"
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140ec7e60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ec7e60 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern const NiPoint3 DAT_1438487a0;
extern const __m128 DAT_142c5af30, DAT_142c5aed0;

class BGSEquipIndex {
public:
    unsigned index;
};
class NiNode : public NiRefObject {
public:
    char pad[0x70 - 0x10];
    NiTransform m_world;
};
template <class T> class NiPointer {
public:
    T *ptr;
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};
class TESCamera;
class BSBezierCurve;
class BGSProjectile {
public:
    bool Flag17() const { return (flags >> 17) & 1; }
    char pad[0xc0];
    unsigned flags;
    float gravity, speed;
    char pad2[0x18];
    float range;
};
// The primary table dispatches these calls. The last slot returns a point
// through the buffer passed immediately after the actor.
struct ActorViewSlots {
    void *beforeVisibility[0x8e];
    bool (*Is3rdPersonVisible)(const Actor *);
    void *beforeHeading[0xc7 - 0x8f];
    float (*GetHeading)(const Actor *);
    void *beforeLocation[0x113 - 0xc8];
    NiPoint3 *(*CalculateLOSLocation)(const Actor *, NiPoint3 *, int);
};

static inline const ActorViewSlots *ViewSlots(const Actor *actor) {
    return *reinterpret_cast<const ActorViewSlots *const *>(actor);
}
extern Actor *DAT_145aa4388;
extern TESCamera *DAT_1458ceb28;
extern BGSProjectile *DAT_145ac7bb8;
extern BGSEquipIndex DAT_145ac7c38;
extern float DAT_145ac7c3c, DAT_145ad87c0;
extern SettingT<GameSettingCollection> DAT_143729268, DAT_143729280, DAT_143729298, DAT_1437292b0, DAT_1437292e0,
    DAT_1437292f8, DAT_143729208, DAT_1437292c8;

enum SPLINE_TYPE { Hermite = 1 };
class BSSpline {
public:
    explicit BSSpline(SPLINE_TYPE type);
    template <class T> void Interpolate(const T &, const T &, const T &, const T &, float, T &, T &) const;
    struct PointArray : BSTArrayHeapAllocator, BSTArrayBase {
        ~PointArray() {
            if (data) {
                Deallocate();
                size = 0;
            }
        }
    } ControlPoints;
    unsigned eSplineType;
    float fBasisMatrix[16];
};

extern float FUN_140d98240(Actor const *self);
extern NiPoint3 &FUN_1410b7880(float afHeadingAngle, float afLookingAngle, NiPoint3 &arHeadingVector);
extern bool FUN_140e044d0(Actor const *self, BGSEquipIndex aEquipIndex, NiPoint3 &arFireLocation);
extern bool FUN_14082e7c0(TESCamera *self, NiPointer<NiNode> &aspRoot);
extern bool FUN_1410b0dc0(Actor *apActor, BGSProjectile *apProjectile, float afProjectileSpeed,
                          NiPoint3 const &arStartLocation, NiPoint3 const &arTargetedPoint, NiPoint3 *apHitLocation,
                          TESObjectREFR **apRefHit, float *apDistanceFraction);
extern void FUN_141c94530(NiPoint3 &arVector, float afAngle, unsigned auiAxis);
extern void FUN_1410b8990(NiPoint3 const &arVector, float &arfHorizontalAngle, float &arfVerticalAngle);
extern void FUN_14018a1b0(float *pSin, float *pCos, float Value);

struct Sample {
    NiPoint3 position;
    float parameter;
};
class BSBezierCurve {
public:
    void AddSamplePoint(const NiPoint3 &arPoint);
    char pad[0x18];
    struct SampleArray : BSTArrayHeapAllocator, BSTArrayBase {} samples;
    float LastParameter() const {
        return static_cast<const Sample *>(samples.data)[samples.size - 1].parameter;
    }
};

namespace PerkUtilities {
// src: PC_PDB_2019 0x140ec7e60
bool CalculateGrenadeTrajectory(NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, NiMatrix3 &arOrientation,
                                BSBezierCurve &arTrajectory) {
    bool result = false;
    if (DAT_145ac7bb8) {
        NiPoint3 aimVec;
        Actor *player = DAT_145aa4388;
        float pitch = FUN_140d98240(player);
        FUN_1410b7880(ViewSlots(player)->GetHeading(player), pitch, aimVec);
        NiPoint3 fireLocation;
        if (!FUN_140e044d0(DAT_145aa4388, DAT_145ac7c38, fireLocation)) {
            NiPoint3 location;
            fireLocation = *ViewSlots(DAT_145aa4388)->CalculateLOSLocation(DAT_145aa4388, &location, 2);
        }
        NiPointer<NiNode> spcameraRoot;
        spcameraRoot.ptr = 0;
        if (!ViewSlots(DAT_145aa4388)->Is3rdPersonVisible(DAT_145aa4388) &&
            FUN_14082e7c0(DAT_1458ceb28, spcameraRoot)) {
            NiPoint3 cameraOffset(spcameraRoot.ptr->m_world.m_Translate.x - DAT_145aa4388->data.Location.x,
                                  spcameraRoot.ptr->m_world.m_Translate.y - DAT_145aa4388->data.Location.y, 0.0f);
            fireLocation += cameraOffset;
        }
        BGSProjectile *projectile = DAT_145ac7bb8;
        float speed = projectile->speed;
        float speedSq = speed * speed;
        float gravity = projectile->Flag17() ? 1.0f : projectile->gravity;
        gravity *= DAT_145ad87c0;
        if (!FUN_1410b0dc0(DAT_145aa4388, projectile, speed, fireLocation,
                           aimVec * DAT_143729268.Float() + fireLocation, &arEndLocation, 0, 0)) {
            float dx = arEndLocation.x - fireLocation.x;
            float dy = arEndLocation.y - fireLocation.y;
            float dz = arEndLocation.z - fireLocation.z;
            float distance = sqrtf(dy * dy + dx * dx);
            if (distance > 0.0f) {
                if (!ViewSlots(DAT_145aa4388)->Is3rdPersonVisible(DAT_145aa4388)) {
                    float looking = -FUN_140d98240(DAT_145aa4388);
                    BSSpline spline(Hermite);
                    NiPoint3 aimVec2DStart = DAT_1438487a0;
                    NiPoint3 aimVec2DEnd = DAT_1438487a0;
                    NiPoint3 startOffset(DAT_143729280.Float(), DAT_143729298.Float(), DAT_1437292b0.Float());
                    FUN_141c94530(aimVec2DStart, DAT_145ac7c3c + looking, 1);
                    FUN_141c94530(aimVec2DEnd, looking, 1);
                    FUN_141c94530(startOffset, looking, 1);
                    for (unsigned i = 0; i < DAT_1437292c8.uValue.u; ++i) {

                        NiPoint3 point, tangent;
                        spline.Interpolate(startOffset, NiPoint3::ZERO, aimVec2DStart * DAT_1437292e0.Float(),
                                           aimVec2DEnd * DAT_1437292f8.Float(),
                                           float(i) / float(DAT_1437292c8.uValue.u), point, tangent);
                        arTrajectory.AddSamplePoint(point);
                    }
                }
                arStartLocation = fireLocation;
                arTrajectory.AddSamplePoint(NiPoint3::ZERO);
                NiPoint3 trajectoryAngle = NiPoint3::ZERO;
                NiPoint3 scaled = aimVec * distance;
                float scale = 1.0f / sqrtf(aimVec.y * aimVec.y + aimVec.x * aimVec.x);
                NiPoint3 trajectoryAimVec = scaled * scale;
                FUN_1410b8990(trajectoryAimVec, trajectoryAngle.z, trajectoryAngle.x);
                float cosine = cosf(-trajectoryAngle.x);
                float tangent = sinf(-trajectoryAngle.x) / cosine;
                float limit = speed * DAT_145ac7bb8->range;
                float n = distance / DAT_143729208.Float();
                int whole = (int)n;
                float f = (float)whole;
                if (f - n < 0.0f)
                    f += 1.0f;
                unsigned count = (int)f;
                float step = distance / float(count);
                float firstParameter = arTrajectory.LastParameter();
                float traveled = 0.0f;
                for (unsigned i = 1; i <= count && traveled < limit; ++i) {
                    float x = float(i) * step;
                    float z =
                        i == count ? dz : x * tangent - (x * gravity * x) / (cosine * speedSq * cosine * 2.0f);
                    arTrajectory.AddSamplePoint(NiPoint3(x, 0.0f, z));
                    traveled = arTrajectory.LastParameter() - firstParameter;
                }
                float sine, cosine2;
                FUN_14018a1b0(&sine, &cosine2, -(trajectoryAngle.z - DAT_145ac7c3c));
                __m128 right = _mm_unpacklo_ps(_mm_set_ss(cosine2), _mm_set_ss(sine));
                __m128 rot[4];
                rot[0] = right;
                rot[1] = _mm_mul_ps(_mm_shuffle_ps(right, right, 0xe1), DAT_142c5af30);
                rot[2] = DAT_142c5aed0;
                _mm_store_ps(arOrientation.m_pEntry[0].m_pt, rot[0]);
                _mm_store_ps(arOrientation.m_pEntry[1].m_pt, rot[1]);
                _mm_store_ps(arOrientation.m_pEntry[2].m_pt, rot[2]);
                result = true;
            }
        }
    }
    return result;
}
} // namespace PerkUtilities
}   // namespace f4m_140ec7e60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
