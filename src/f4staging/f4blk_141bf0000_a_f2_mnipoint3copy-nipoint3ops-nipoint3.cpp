// src/f4staging/f4blk_141bf0000_a_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141bfa690
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("ms_fEpsilon")
namespace f4m_141bfa690 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: Gamebryo 2.6 CoreLibs/NiMain/Win32/NiMath.inl (NiAbs)
inline float NiAbs(float fValue)
{
    return float(fabs(fValue));
}

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiTriIntersect.cpp:20 (ms_fEpsilon = 1e-05f, at 0x14384a150 .rdata)
extern const float DAT_14384a150;
#define ms_fEpsilon DAT_14384a150

// src: PC_PDB_2019 layout (size 0x260); Gamebryo 2.6 NiTriIntersect.h
class NiTriIntersect
{
protected:
    void PFaceQFaceIntersect();

public:
    const NiPoint3* m_apkP[3];   // 0x0
    const NiPoint3& m_rkV0;   // 0x18
    const NiPoint3* m_apkQ[3];   // 0x20
    const NiPoint3& m_rkV1;   // 0x38
    NiPoint3 m_kD;   // 0x40
    NiPoint3 m_kW;   // 0x4c
    NiPoint3 m_kNxM;   // 0x58
    float m_fNxMdNxM;   // 0x64
    NiPoint3 m_kE0xF0;   // 0x68
    NiPoint3 m_kE0xF1;   // 0x74
    NiPoint3 m_kE1xF0;   // 0x80
    NiPoint3 m_kE1xF1;   // 0x8c
    float m_fE0xF0dD;   // 0x98
    float m_fE0xF1dD;   // 0x9c
    float m_fE0xF2dD;   // 0xa0
    float m_fE1xF0dD;   // 0xa4
    float m_fE1xF1dD;   // 0xa8
    float m_fE1xF2dD;   // 0xac
    float m_fE2xF0dD;   // 0xb0
    float m_fE2xF1dD;   // 0xb4
    float m_fE2xF2dD;   // 0xb8
    float m_fE0xF0dW;   // 0xbc
    float m_fE0xF1dW;   // 0xc0
    float m_fE0xF2dW;   // 0xc4
    float m_fE1xF0dW;   // 0xc8
    float m_fE1xF1dW;   // 0xcc
    float m_fE1xF2dW;   // 0xd0
    float m_fE2xF0dW;   // 0xd4
    float m_fE2xF1dW;   // 0xd8
    float m_fE2xF2dW;   // 0xdc
    NiPoint3 m_kE0;   // 0xe0
    NiPoint3 m_kE1;   // 0xec
    NiPoint3 m_kN;   // 0xf8
    NiPoint3 m_kNxE0;   // 0x104
    NiPoint3 m_kNxE1;   // 0x110
    NiPoint3 m_kNxE2;   // 0x11c
    float m_fNdN;   // 0x128
    float m_fNdF0;   // 0x12c
    float m_fNdF1;   // 0x130
    float m_fNdF2;   // 0x134
    float m_fNdD;   // 0x138
    float m_fNdW;   // 0x13c
    float m_fNxE0dD;   // 0x140
    float m_fNxE1dD;   // 0x144
    float m_fNxE2dD;   // 0x148
    float m_fNxE0dW;   // 0x14c
    float m_fNxE1dW;   // 0x150
    float m_fNxE2dW;   // 0x154
    float m_fNxE0dF0;   // 0x158
    float m_fNxE0dF1;   // 0x15c
    float m_fNxE0dF2;   // 0x160
    float m_fNxE1dF0;   // 0x164
    float m_fNxE1dF1;   // 0x168
    float m_fNxE1dF2;   // 0x16c
    float m_fNxE2dF0;   // 0x170
    float m_fNxE2dF1;   // 0x174
    float m_fNxE2dF2;   // 0x178
    NiPoint3 m_kF0;   // 0x17c
    NiPoint3 m_kF1;   // 0x188
    NiPoint3 m_kM;   // 0x194
    NiPoint3 m_kMxF0;   // 0x1a0
    NiPoint3 m_kMxF1;   // 0x1ac
    NiPoint3 m_kMxF2;   // 0x1b8
    float m_fMdM;   // 0x1c4
    float m_fMdE0;   // 0x1c8
    float m_fMdE1;   // 0x1cc
    float m_fMdE2;   // 0x1d0
    float m_fMdD;   // 0x1d4
    float m_fMdW;   // 0x1d8
    float m_fMxF0dD;   // 0x1dc
    float m_fMxF1dD;   // 0x1e0
    float m_fMxF2dD;   // 0x1e4
    float m_fMxF0dW;   // 0x1e8
    float m_fMxF1dW;   // 0x1ec
    float m_fMxF2dW;   // 0x1f0
    float m_fMxF0dE0;   // 0x1f4
    float m_fMxF0dE1;   // 0x1f8
    float m_fMxF0dE2;   // 0x1fc
    float m_fMxF1dE0;   // 0x200
    float m_fMxF1dE1;   // 0x204
    float m_fMxF1dE2;   // 0x208
    float m_fMxF2dE0;   // 0x20c
    float m_fMxF2dE1;   // 0x210
    float m_fMxF2dE2;   // 0x214
    unsigned int m_uiAxis;   // 0x218
    float m_afPSort[3];   // 0x21c
    float m_afQSort[3];   // 0x228
    int m_aiPIndex[3];   // 0x234
    int m_aiQIndex[3];   // 0x240
    float m_fTime;   // 0x24c
    float m_fIntrTime;   // 0x250
    NiPoint3 m_kIntrPt;   // 0x254
};

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiTriIntersect.cpp:1435 PFaceQFaceIntersect; PC_PDB_2019 0x141bfa690
void NiTriIntersect::PFaceQFaceIntersect()
{
    // Q+T*W = Q0+T*W+u*F0+v*F1 = P0+r*E0+s*E1
    // |N|^2 r = -([N,E1,D]+T*[N,E1,W]+u*[N,E1,F0]+v*[N,E1,F1])
    //         = a0 + b00*u + b01*v
    // |N|^2 s = +([N,E0,D]+T*[N,E0,W]+u*[N,E0,F0]+v*[N,E0,F1])
    //         = a1 + b10*u + b11*v

    float fR, fS;

    // test (u,v) = (0,0);  Q0 inside P-triangle
    float fA0 = -(m_fNxE1dD + m_fIntrTime*m_fNxE1dW);
    float fA1 = m_fNxE0dD + m_fIntrTime*m_fNxE0dW;
    fR = fA0;
    fS = fA1;
    if ( fR >= 0.0f )
    {
        fS = fA1;
        if ( fS >= 0.0f && fR + fS <= m_fNdN )
        {
            // Q14: vector * scalar operand order uses NiPoint3::operator*(float) which constructs NiPoint3(x,y,z) as Gamebryo 2.6 NiPoint3.inl does.
            m_kIntrPt = (*m_apkQ[0]) + m_rkV1*m_fIntrTime;
            return;
        }
    }

    // test (u,v) = (1,0); Q1 inside P-triangle
    float fB00 = -m_fNxE1dF0;
    float fB10 = +m_fNxE0dF0;
    fR = fA0 + fB00;
    if ( fR >= 0.0f )
    {
        fS = fA1 + fB10;
        if ( fS >= 0.0f && fR + fS <= m_fNdN )
        {
            m_kIntrPt = (*m_apkQ[1]) + m_rkV1*m_fIntrTime;
            return;
        }
    }

    // test (u,v) = (0,1); Q2 inside P-triangle
    float fB01 = -m_fNxE1dF1;
    float fB11 = +m_fNxE0dF1;
    fR = fA0 + fB01;
    if ( fR >= 0.0f )
    {
        fS = fA1 + fB11;
        if ( fS >= 0.0f && fR + fS <= m_fNdN )
        {
            m_kIntrPt = (*m_apkQ[2]) + m_rkV1*m_fIntrTime;
            return;
        }
    }

    float fDet, fBound;

    // test v=0, s=0; <Q0,Q1> against <P0,P1>
    if ( fB10 > 0.0f )
    {
        fDet = fB10*fA0 - fB00*fA1;
        if ( fDet >= 0.0f )
        {
            fBound = fB10*m_fNdN;
            if ( fDet <= fBound )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB10 < 0.0f )
    {
        fDet = fB10*fA0 - fB00*fA1;
        if ( fDet <= 0.0f )
        {
            fBound = fB10*m_fNdN;
            if ( fBound <= fDet )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA1) <= ms_fEpsilon )
    {
        if ( fB00 > 0.0f )
        {
            fR = ( fA0 >= 0.0f ? fA0 : fA0 + fB00 );
        }
        else if ( fB00 < 0.0f )
        {
            fR = ( fA0 <= m_fNdN ? fA0: fA0 + fB00 );
        }
        else
        {
            fR = fA0;
        }

        fR /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
        return;
    }

    // test v=0, r=0; <Q0,Q1> against <P0,P2>
    if ( fB00 > 0.0f )
    {
        fDet = fB00*fA1 - fB10*fA0;
        if ( fDet >= 0.0f )
        {
            fBound = fB00*m_fNdN;
            if ( fDet <= fBound )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB00 < 0.0f )
    {
        fDet = fB00*fA1 - fB10*fA0;
        if ( fDet <= 0.0f )
        {
            fBound = fB00*m_fNdN;
            if ( fBound <= fDet )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA0) <= ms_fEpsilon )
    {
        if ( fB10 > 0.0f )
        {
            fS = ( fA1 >= 0.0f ? fA1 : fA1 + fB10 );
        }
        else if ( fB10 < 0.0f )
        {
            fS = ( fA1 <= m_fNdN ? fA1 : fA1 + fB10 );
        }
        else
        {
            fS = fA1;
        }

        fS /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fS + m_rkV0*m_fIntrTime;
        return;
    }

    // test u=0, s=0; <Q0,Q2> against <P0,P1>
    if ( fB11 > 0.0f )
    {
        fDet = fB11*fA0 - fB01*fA1;
        if ( fDet >= 0.0f )
        {
            fBound = fB11*m_fNdN;
            if ( fDet <= fBound )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB11 < 0.0f )
    {
        fDet = fB11*fA0 - fB01*fA1;
        if ( fDet <= 0.0f )
        {
            fBound = fB11*m_fNdN;
            if ( fBound <= fDet )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA1) <= ms_fEpsilon )
    {
        if ( fB01 > 0.0f )
        {
            fR = ( fA0 >= 0.0f ? fA0 : fA0 + fB01 );
        }
        else if ( fB01 < 0.0f )
        {
            fR = ( fA0 <= m_fNdN ? fA0 : fA0 + fB01 );
        }
        else
        {
            fR = fA0;
        }

        fR /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
        return;
    }

    // test u=0, r=0; <Q0,Q2> against <P0,P2>
    if ( fB01 > 0.0f )
    {
        fDet = fB01*fA1 - fB11*fA0;
        if ( fDet >= 0.0f )
        {
            fBound = fB01*m_fNdN;
            if ( fDet <= fBound )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB01 < 0.0f )
    {
        fDet = fB01*fA1 - fB11*fA0;
        if ( fDet <= 0.0f )
        {
            fBound = fB01*m_fNdN;
            if ( fBound <= fDet )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA0) <= ms_fEpsilon )
    {
        if ( fB11 > 0.0f )
        {
            fS = ( fA1 >= 0.0f ? fA1 : fA1 + fB11 );
        }
        else if ( fB11 < 0.0f )
        {
            fS = ( fA1 <= m_fNdN ? fA1 : fA1 + fB11 );
        }
        else
        {
            fS = fA1;
        }

        fS /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fS + m_rkV0*m_fIntrTime;
        return;
    }

    float fB00mB01 = fB00 - fB01;
    float fB10mB11 = fB10 - fB11;
    float fA0pB01 = fA0 + fB01;
    float fA1pB11 = fA1 + fB11;

    // test u+v=1, s=0; <Q1,Q2> against <P0,P1>
    if ( fB10mB11 > 0.0f )
    {
        fDet = fB10mB11*fA0pB01 - fB00mB01*fA1pB11;
        if ( fDet >= 0.0f )
        {
            fBound = fB10mB11*m_fNdN;
            if ( fDet <= fBound )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB10mB11 < 0.0f )
    {
        fDet = fB10mB11*fA0pB01 - fB00mB01*fA1pB11;
        if ( fDet <= 0.0f )
        {
            fBound = fB10mB11*m_fNdN;
            if ( fBound <= fDet )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA1pB11) <= ms_fEpsilon )
    {
        if ( fB00mB01 > 0.0f )
        {
            fR = ( fA0pB01 >= 0.0f ? fA0pB01 : fA0pB01 + fB00mB01 );
        }
        else if ( fB00mB01 < 0.0f )
        {
            fR = ( fA0pB01 <= m_fNdN ? fA0pB01 : fA0pB01 + fB00mB01 );
        }
        else
        {
            fR = fA0pB01;
        }

        fR /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
    }

    // test u+v=1, r=0; <Q1,Q2> against <P0,P2>
    if ( fB00mB01 > 0.0f )
    {
        fDet = fB00mB01*fA1pB11 - fB10mB11*fA0pB01;
        if ( fDet >= 0.0f )
        {
            fBound = fB00mB01*m_fNdN;
            if ( fDet <= fBound )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB00mB01 < 0.0f )
    {
        fDet = fB00mB01*fA1pB11 - fB10mB11*fA0pB01;
        if ( fDet <= 0.0f )
        {
            fBound = fB00mB01*m_fNdN;
            if ( fBound <= fDet )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA0pB01) <= ms_fEpsilon )
    {
        if ( fB10mB11 > 0.0f )
        {
            fS = ( fA1pB11 >= 0.0f ? fA1pB11 : fA1pB11 + fB10mB11 );
        }
        else if ( fB10mB11 < 0.0f )
        {
            fS = ( fA1pB11 <= m_fNdN ? fA1pB11 : fA1pB11 + fB10mB11 );
        }
        else
        {
            fS = fA1pB11;
        }

        fS /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fS + m_rkV0*m_fIntrTime;
        return;
    }

    // p-triangle contained in q-triangle
    m_kIntrPt = (*m_apkP[0]) + m_rkV0*m_fIntrTime;
}
}   // namespace f4m_141bfa690
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("ms_fEpsilon")
