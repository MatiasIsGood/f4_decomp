// src/f4staging/f4blk_140db0000_0_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <DirectXMath.h>

// @f4 0x140db07b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140db07b0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DAT_142c5aed0; // Unit Z (0, 0, 1, 0)
extern const __m128 DAT_142c5af30; // Negate X (-1, 1, 1, 1)

struct NiPoint4
{
    DirectX::XMVECTOR value;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    void MakeZRotation(float fAngle)
    {
        float sine, cosine;
        DirectX::XMScalarSinCos(&sine, &cosine, -fAngle);
        const __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
        const __m128 y = _mm_mul_ps(_mm_shuffle_ps(x, x, _MM_SHUFFLE(3, 2, 0, 1)), DAT_142c5af30);
        const NiMatrix3 result = { x, y, DAT_142c5aed0 };
        *this = result;
    }

    NiPoint3 operator*(const NiPoint3& arPt) const
    {
        NiPoint3 r;
        r.y = arPt.x * m_pEntry[1].value.m128_f32[0] + arPt.y * m_pEntry[1].value.m128_f32[1] + arPt.z * m_pEntry[1].value.m128_f32[2];
        r.z = arPt.x * m_pEntry[2].value.m128_f32[0] + arPt.y * m_pEntry[2].value.m128_f32[1] + arPt.z * m_pEntry[2].value.m128_f32[2];
        r.x = arPt.x * m_pEntry[0].value.m128_f32[0] + arPt.y * m_pEntry[0].value.m128_f32[1] + arPt.z * m_pEntry[0].value.m128_f32[2];
        return r;
    }
};

class bhkCharacterController
{
public:
    unsigned char pad00[0x300];
    unsigned int uiFlags; // +0x300
};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

class Actor
{
public:
    bool GetWantKnockedDownMovementDelta();
    bool GetKnockedDownMovementDelta(NiPoint3& arDelta);

    unsigned char pad00[0xc8];
    float fAngleZ;                // +0xc8
    unsigned char padCC[0x234];
    AIProcess* pCurrentProcess;   // +0x300
};

// src: PC_PDB_2019 0x140db07b0
bool Actor::GetKnockedDownMovementDelta(NiPoint3& arDelta)
{
    if (GetWantKnockedDownMovementDelta())
    {
        if (pCurrentProcess)
        {
            bhkCharacterController* pCtrl = pCurrentProcess->GetCharController();
            if (pCtrl)
            {
                pCtrl->uiFlags |= 0x1000;
            }
        }

        NiMatrix3 kRot;
        kRot.MakeZRotation(fAngleZ);
        arDelta = kRot * arDelta;
        return true;
    }
    return false;
}
}   // namespace f4m_140db07b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
