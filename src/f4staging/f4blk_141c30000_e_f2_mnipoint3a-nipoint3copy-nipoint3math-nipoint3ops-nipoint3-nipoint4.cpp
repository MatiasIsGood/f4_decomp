// src/f4staging/f4blk_141c30000_e_f2_mnipoint3a-nipoint3copy-nipoint3math-nipoint3ops-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiRefObject.h"

// @f4 0x141c3e760
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_141c3e760 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiObjectNET;
class NiAVObject;

static inline void SetRow(NiPoint4 &row, const NiPoint3 &axis) {
    row.Set(axis.x, axis.y, axis.z, 0.0f);
}

static inline NiPoint3 TransformPoint(const NiMatrix3 &kRot, const NiTransform &kXform, const NiPoint3 &kPt) {
    // The scale multiply loads all three components together from an aligned point.
    __declspec(align(16)) NiPoint3A kRotated;
    kRotated.x = kRot.m_pEntry[0].v.x * kPt.x + kRot.m_pEntry[1].v.x * kPt.y + kRot.m_pEntry[2].v.x * kPt.z;
    kRotated.y = kRot.m_pEntry[0].v.y * kPt.x + kRot.m_pEntry[1].v.y * kPt.y + kRot.m_pEntry[2].v.y * kPt.z;
    kRotated.z = kRot.m_pEntry[0].v.z * kPt.x + kRot.m_pEntry[1].v.z * kPt.y + kRot.m_pEntry[2].v.z * kPt.z;
    __m128 kScaled = _mm_mul_ps(_mm_set1_ps(kXform.m_fScale), static_cast<__m128>(kRotated));
    NiPoint3 kResult;
    kResult.x = kScaled.m128_f32[0] + kXform.m_Translate.x;
    kResult.y = kScaled.m128_f32[1] + kXform.m_Translate.y;
    kResult.z = kScaled.m128_f32[2] + kXform.m_Translate.z;
    return kResult;
}

static inline __m128 TransformRow(const __m128 &kRow, const __m128 &kA, const __m128 &kB, const __m128 &kC) {
    __m128 kX = _mm_shuffle_ps(kRow, kRow, 0);
    __m128 kY = _mm_shuffle_ps(kRow, kRow, 0x55);
    __m128 kZ = _mm_shuffle_ps(kRow, kRow, 0xaa);
    kX = _mm_mul_ps(kX, kA);
    kY = _mm_mul_ps(kY, kB);
    kZ = _mm_mul_ps(kZ, kC);
    return _mm_add_ps(_mm_add_ps(kX, kY), kZ);
}

class NiQuaternion {
public:
    float w, x, y, z;
    void FromRotation(const NiMatrix3 &kRot);
};

class NiQuatTransform {
public:
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;

    void MakeInvalid() {
        translation.x = -3.402823466e+38F;
        rotation.x = -3.402823466e+38F;
        scale = -3.402823466e+38F;
    }
    bool IsInvalid() const {
        return scale == -3.402823466e+38F && rotation.x == -3.402823466e+38F &&
               translation.x == -3.402823466e+38F;
    }
    NiQuatTransform &operator=(const NiQuatTransform &kRhs) {
        translation.x = kRhs.translation.x;
        translation.y = kRhs.translation.y;
        translation.z = kRhs.translation.z;
        rotation.w = kRhs.rotation.w;
        rotation.x = kRhs.rotation.x;
        rotation.y = kRhs.rotation.y;
        rotation.z = kRhs.rotation.z;
        scale = kRhs.scale;
        return *this;
    }
};

namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}

extern const __m128 DAT_142c5af30; // (-1, 1, 1, 1)
extern const __m128 DAT_142c5aed0; // (0, 0, 1, 0)

class NiInterpolator : public NiRefObject {
public:
    // The translation and scalar calls use slots 42 and 44.
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual bool UpdateTranslation(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue);
    virtual bool UpdateRotation(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue);
    virtual bool UpdateFloat(float fTime, NiObjectNET *pkInterpTarget, float &fValue);
    float m_fLastTime;
};

class NiObjectNET : public NiRefObject {
public:
    virtual ~NiObjectNET();
    char objectNetState[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    NiAVObject *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

extern const NiMatrix3 DAT_143848810; // NiMatrix3::IDENTITY
extern const NiPoint3 DAT_1438487b0;  // NiPoint3::UNIT_Y

template <class T, class Owner> struct NiTFlags {
    T m_uiFlags;
    bool GetBit(T uiMask) const { return (m_uiFlags & uiMask) != 0; }
    T GetField(T uiMask, T uiPos) const { return (m_uiFlags & uiMask) >> uiPos; }
};

class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);

    NiTFlags<unsigned short, NiLookAtInterpolator> m_uFlags;
    NiAVObject *m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
};

// src: PC_PDB_2019 0x141c3e760
bool NiLookAtInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
    if (!m_pkLookAt) {
        kValue.MakeInvalid();
        m_kTransformValue.MakeInvalid();
        return false;
    }
    NiAVObject *pkTarget = static_cast<NiAVObject *>(pkInterpTarget);

    NiAVObject *pkParent = pkTarget->m_pkParent;
    NiPoint3 kLookAtTranslate = m_pkLookAt->m_kWorld.m_Translate;
    NiPoint3 kLocalTranslate;
    if (m_aspInterpolators[0]) {
        if (!m_aspInterpolators[0]->UpdateTranslation(fTime, pkInterpTarget, kLocalTranslate)) {
            m_kTransformValue.MakeInvalid();
            return false;
        }
        m_kTransformValue.translation = kLocalTranslate;
    } else {
        kLocalTranslate = pkTarget->m_kLocal.m_Translate;
    }

    NiMatrix3 kParentWorldRot;
    NiPoint3 kWorldTranslate;
    if (pkParent) {
        kParentWorldRot = pkParent->m_kWorld.m_Rotate;
        kWorldTranslate = TransformPoint(kParentWorldRot, pkParent->m_kWorld, kLocalTranslate);
    } else {
        kParentWorldRot = DAT_143848810;
        kWorldTranslate = kLocalTranslate;
    }

    NiMatrix3 kRot;
    NiPoint3 kForward = kLookAtTranslate - kWorldTranslate;
    if (kForward.Dot(kForward) < 0.001f) {
        kRot.m_pEntry[0].Set(1.0f, 0.0f, 0.0f, 0.0f);
        kRot.m_pEntry[1].Set(0.0f, 1.0f, 0.0f, 0.0f);
        kRot.m_pEntry[2].Set(0.0f, 0.0f, 1.0f, 0.0f);
    } else {
        kForward.Unitize();

        float fDot;
        NiPoint3 kUp;
        if ((kForward.z < 1.001f && kForward.z > 0.999f) || (kForward.z > -1.001f && kForward.z < -0.999f)) {
            kUp = DAT_1438487b0;
            fDot = kForward.y;
        } else {
            kUp = NiPoint3::UNIT_Z;
            fDot = kForward.z;
        }
        kUp -= kForward * fDot;
        kUp.Unitize();
        if (!m_uFlags.GetBit(1)) {
            kForward = -kForward;
        }
        NiPoint3 kSide = kUp.Cross(kForward);
        switch (m_uFlags.GetField(6, 1)) {
        case X:
            SetRow(kRot.m_pEntry[0], kForward);
            SetRow(kRot.m_pEntry[1], kUp);
            SetRow(kRot.m_pEntry[2], -kSide);
            break;
        case Y:
            SetRow(kRot.m_pEntry[0], kSide);
            SetRow(kRot.m_pEntry[1], kForward);
            SetRow(kRot.m_pEntry[2], -kUp);
            break;
        case Z:
            SetRow(kRot.m_pEntry[0], kSide);
            SetRow(kRot.m_pEntry[1], kUp);
            SetRow(kRot.m_pEntry[2], kForward);
            break;
        }
        kRot = kParentWorldRot.TransposeTimes(kRot);
        if (m_aspInterpolators[1]) {
            float fRoll;
            if (!m_aspInterpolators[1]->UpdateFloat(fTime, pkInterpTarget, fRoll)) {
                m_kTransformValue.MakeInvalid();
                return false;
            }

            // The roll is negated twice. The cosine reuses its storage.
            float fAngle = -fRoll;
            float fSin;
            DirectX::XMScalarSinCos(&fSin, &fRoll, -fAngle);
            __m128 kRow0 = _mm_unpacklo_ps(_mm_set_ss(fRoll), _mm_set_ss(fSin));
            __m128 kRow1 = _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0xe1), DAT_142c5af30);
            __m128 kRow2 = DAT_142c5aed0;
            __m128 kA = _mm_load_ps(kRot.m_pEntry[0].m_pt);
            __m128 kB = _mm_load_ps(kRot.m_pEntry[1].m_pt);
            __m128 kC = _mm_load_ps(kRot.m_pEntry[2].m_pt);

            // Q14: The first row keeps its X product in an aligned point before adding Y.
            __declspec(align(16)) NiPoint3A kXTerm;
            kXTerm = _mm_shuffle_ps(kRow0, kRow0, 0);
            kXTerm = _mm_mul_ps(kXTerm, kA);
            __m128 kY = _mm_shuffle_ps(kRow0, kRow0, 0x55);
            kY = _mm_mul_ps(kY, kB);
            __m128 kZ = _mm_shuffle_ps(kRow0, kRow0, 0xaa);
            kZ = _mm_mul_ps(kZ, kC);
            __m128 kOut0 = _mm_add_ps(_mm_add_ps(kXTerm, kY), kZ);

            __m128 kOut1 = TransformRow(kRow1, kA, kB, kC);
            __m128 kOut2 = TransformRow(kRow2, kA, kB, kC);
            kRot.m_pEntry[0].Set(kOut0.m128_f32[0], kOut0.m128_f32[1], kOut0.m128_f32[2], kOut0.m128_f32[3]);
            kRot.m_pEntry[1].Set(kOut1.m128_f32[0], kOut1.m128_f32[1], kOut1.m128_f32[2], kOut1.m128_f32[3]);
            kRot.m_pEntry[2].Set(kOut2.m128_f32[0], kOut2.m128_f32[1], kOut2.m128_f32[2], kOut2.m128_f32[3]);
        }
    }

    NiQuaternion kQuatValue;
    kQuatValue.FromRotation(kRot);
    m_kTransformValue.rotation = kQuatValue;
    if (m_aspInterpolators[2]) {
        float fScale;
        if (!m_aspInterpolators[2]->UpdateFloat(fTime, pkInterpTarget, fScale)) {
            m_kTransformValue.MakeInvalid();
            return false;
        }
        m_kTransformValue.scale = fScale;
    }
    if (m_kTransformValue.IsInvalid()) {
        kValue.MakeInvalid();
        return false;
    }
    kValue = m_kTransformValue;
    m_fLastTime = fTime;
    return true;
}
}   // namespace f4m_141c3e760
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
