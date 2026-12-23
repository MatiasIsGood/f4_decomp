// src/f4staging/f4blk_141d20000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141d216f0
namespace f4m_141d216f0 {
class NiFrustum {
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    union {
        __m128 r[4];
        float m[4][4];
    };
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixMultiply(const XMMATRIX &M1, const XMMATRIX &M2);
}

namespace BSGraphics {
class State {
public:
    void CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat,
                                 DirectX::XMMATRIX &aViewProjMat, const NiPoint3 &kWorldDir,
                                 const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                                 const NiFrustum &kFrustum) const;
};

// src: PC_PDB_2019 0x141d216f0
void State::CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat,
                                    DirectX::XMMATRIX &aViewProjMat, const NiPoint3 &kWorldDir,
                                    const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                                    const NiFrustum &kFrustum) const {
    aViewMat.m[0][0] = kWorldRight.x;
    aViewMat.m[0][1] = kWorldUp.x;
    aViewMat.m[0][2] = kWorldDir.x;
    aViewMat.m[0][3] = 0.0f;
    aViewMat.m[1][0] = kWorldRight.y;
    aViewMat.m[1][1] = kWorldUp.y;
    aViewMat.m[1][2] = kWorldDir.y;
    aViewMat.m[1][3] = 0.0f;
    aViewMat.m[2][0] = kWorldRight.z;
    aViewMat.m[2][1] = kWorldUp.z;
    aViewMat.m[2][2] = kWorldDir.z;
    aViewMat.m[2][3] = 0.0f;
    aViewMat.m[3][0] = 0.0f;
    aViewMat.m[3][1] = 0.0f;
    aViewMat.m[3][2] = 0.0f;
    aViewMat.m[3][3] = 1.0f;

    float fRmL = kFrustum.m_fRight - kFrustum.m_fLeft;
    float fRpL = kFrustum.m_fRight + kFrustum.m_fLeft;
    float fTmB = kFrustum.m_fTop - kFrustum.m_fBottom;
    float fTpB = kFrustum.m_fTop + kFrustum.m_fBottom;
    float fInvFmN = 1.0f / (kFrustum.m_fFar - kFrustum.m_fNear);

    if (kFrustum.m_bOrtho) {
        aProjMat.m[0][0] = 2.0f / fRmL;
        aProjMat.m[1][0] = 0.0f;
        aProjMat.m[2][0] = 0.0f;
        aProjMat.m[3][0] = -fRpL / fRmL;
        aProjMat.m[0][1] = 0.0f;
        aProjMat.m[1][1] = 2.0f / fTmB;
        aProjMat.m[2][1] = 0.0f;
        aProjMat.m[3][1] = -fTpB / fTmB;
        aProjMat.m[0][2] = 0.0f;
        aProjMat.m[1][2] = 0.0f;
        aProjMat.m[2][2] = fInvFmN;
        aProjMat.m[3][2] = -(kFrustum.m_fNear * fInvFmN);
        aProjMat.m[0][3] = 0.0f;
        aProjMat.m[1][3] = 0.0f;
        aProjMat.m[2][3] = 0.0f;
        aProjMat.m[3][3] = 1.0f;
    } else {
        aProjMat.m[0][0] = 2.0f / fRmL;
        aProjMat.m[1][0] = 0.0f;
        aProjMat.m[2][0] = -fRpL / fRmL;
        aProjMat.m[3][0] = 0.0f;
        aProjMat.m[0][1] = 0.0f;
        aProjMat.m[1][1] = 2.0f / fTmB;
        aProjMat.m[2][1] = -fTpB / fTmB;
        aProjMat.m[3][1] = 0.0f;
        aProjMat.m[0][2] = 0.0f;
        aProjMat.m[1][2] = 0.0f;
        aProjMat.m[2][2] = kFrustum.m_fFar * fInvFmN;
        aProjMat.m[3][2] = -(kFrustum.m_fNear * kFrustum.m_fFar * fInvFmN);
        aProjMat.m[0][3] = 0.0f;
        aProjMat.m[1][3] = 0.0f;
        aProjMat.m[2][3] = 1.0f;
        aProjMat.m[3][3] = 0.0f;
    }

    aViewProjMat = DirectX::XMMatrixMultiply(aViewMat, aProjMat);
}
}
}   // namespace f4m_141d216f0
