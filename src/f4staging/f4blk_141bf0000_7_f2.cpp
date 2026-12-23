// src/f4staging/f4blk_141bf0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"

// @f4 0x141bf7140
namespace f4m_141bf7140 {

// src: PC_PDB_2019 layout (size 0x260); Gamebryo 2.6 NiTriIntersect.h
class NiTriIntersect
{
public:
    // src: Gamebryo 2.6 NiTriIntersect.h (separating-axis flags)
    enum { AXIS_E0xF2 = 0x00000010 };

protected:
    bool FindE0xF2();
    // src: Gamebryo 2.6 NiTriIntersect.cpp (Sort with indices, FindIntervals)
    static void Sort(float fR0, float fR1, float fR2, float afSort[3], int aiIndex[3])
    {
        if (fR2 >= fR1)
        {
            if (fR1 >= fR0)
            {
                afSort[0] = fR0; afSort[1] = fR1; afSort[2] = fR2;
                aiIndex[0] = 0; aiIndex[1] = 1; aiIndex[2] = 2;
            }
            else if (fR2 >= fR0)
            {
                afSort[0] = fR1; afSort[1] = fR0; afSort[2] = fR2;
                aiIndex[0] = 1; aiIndex[1] = 0; aiIndex[2] = 2;
            }
            else
            {
                afSort[0] = fR1; afSort[1] = fR2; afSort[2] = fR0;
                aiIndex[0] = 1; aiIndex[1] = 2; aiIndex[2] = 0;
            }
        }
        else
        {
            if (fR2 >= fR0)
            {
                afSort[0] = fR0; afSort[1] = fR2; afSort[2] = fR1;
                aiIndex[0] = 0; aiIndex[1] = 2; aiIndex[2] = 1;
            }
            else if (fR1 >= fR0)
            {
                afSort[0] = fR2; afSort[1] = fR0; afSort[2] = fR1;
                aiIndex[0] = 2; aiIndex[1] = 0; aiIndex[2] = 1;
            }
            else
            {
                afSort[0] = fR2; afSort[1] = fR1; afSort[2] = fR0;
                aiIndex[0] = 2; aiIndex[1] = 1; aiIndex[2] = 0;
            }
        }
    }
    bool FindIntervals(unsigned int uiAxis, float afPSort[3], int aiPIndex[3],
        float afQSort[3], int aiQIndex[3], float fW)
    {
        float fTmp;
        unsigned int uiDestSize3Floats = 3 * sizeof(float);
        unsigned int uiDestSize3Ints = 3 * sizeof(int);
        if (afQSort[0] > afPSort[2])
        {
            if (afQSort[0] + m_fTime * fW > afPSort[2])
                return false;
            fTmp = (afPSort[2] - afQSort[0]) / fW;
            if (fTmp > m_fIntrTime)
            {
                m_fIntrTime = fTmp;
                m_uiAxis = uiAxis;
                memcpy_s(m_afPSort, uiDestSize3Floats, afPSort, uiDestSize3Floats);
                memcpy_s(m_aiPIndex, uiDestSize3Ints, aiPIndex, uiDestSize3Ints);
                memcpy_s(m_afQSort, uiDestSize3Floats, afQSort, uiDestSize3Floats);
                memcpy_s(m_aiQIndex, uiDestSize3Ints, aiQIndex, uiDestSize3Ints);
            }
        }
        else if (afQSort[2] < afPSort[0])
        {
            if (afQSort[2] + m_fTime * fW < afPSort[0])
                return false;
            fTmp = (afPSort[0] - afQSort[2]) / fW;
            if (fTmp > m_fIntrTime)
            {
                m_fIntrTime = fTmp;
                m_uiAxis = uiAxis;
                memcpy_s(m_afPSort, uiDestSize3Floats, afPSort, uiDestSize3Floats);
                memcpy_s(m_aiPIndex, uiDestSize3Ints, aiPIndex, uiDestSize3Ints);
                memcpy_s(m_afQSort, uiDestSize3Floats, afQSort, uiDestSize3Floats);
                memcpy_s(m_aiQIndex, uiDestSize3Ints, aiQIndex, uiDestSize3Ints);
            }
        }
        return true;
    }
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

// src: Gamebryo 2.6 NiTriIntersect.cpp:844 FindE0xF2; PC_PDB_2019 0x141bf7140
bool NiTriIntersect::FindE0xF2()
{
    m_fE0xF2dD = m_fE0xF1dD - m_fE0xF0dD;
    m_fE0xF2dW = m_fE0xF1dW - m_fE0xF0dW;
    m_fNdF2 = m_fNdF1 - m_fNdF0;

    float afPSort[3], afQSort[3];
    int aiPIndex[3], aiQIndex[3];
    Sort(0.0f, 0.0f, -m_fNdF2, afPSort, aiPIndex);
    float fQ1 = m_fE0xF2dD - m_fMdE0;
    Sort(m_fE0xF2dD, fQ1, fQ1, afQSort, aiQIndex);

    return FindIntervals(AXIS_E0xF2, afPSort, aiPIndex, afQSort, aiQIndex, m_fE0xF2dW);
}
}   // namespace f4m_141bf7140

// @f4 0x141bf79a0
namespace f4m_141bf79a0 {
// src: PC_PDB_2019 0x141bf79a0
// The triangle/triangle intersection state of Gamebryo's collision library: the points P and Q, the
// plane normals N and M and the edge/face distances are all precomputed by NiTriIntersect::Find.
class NiTriIntersect {
protected:
    enum {
        AXIS_NONE = 0x0,
        AXIS_N = 0x1,
        AXIS_M = 0x2,
        AXIS_E0xF0 = 0x4,
        AXIS_E0xF1 = 0x8,
        AXIS_E0xF2 = 0x10,
        AXIS_E1xF0 = 0x20,
        AXIS_E1xF1 = 0x40,
        AXIS_E1xF2 = 0x80,
        AXIS_E2xF0 = 0x100,
        AXIS_E2xF1 = 0x200,
        AXIS_E2xF2 = 0x400,
        AXIS_NxE0 = 0x800,
        AXIS_NxE1 = 0x1000,
        AXIS_NxE2 = 0x2000,
        AXIS_MxF0 = 0x4000,
        AXIS_MxF1 = 0x8000,
        AXIS_MxF2 = 0x10000
    };

    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    unsigned int m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int m_aiPIndex[3];
    int m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;

    bool FindE1xF2();
};

// Intersection of edge E1 of the reference triangle with face F2 of the other triangle. The distances
// of the edge end points and of the face plane are sorted per axis, the overlap is clipped against the
// face at the current time step, and the first hit that beats the remembered time is kept.
bool NiTriIntersect::FindE1xF2()
{
    // The sorted values and, for each, which of the three input values it came from.
    float afPSort[4];
    int aiPIndex[4];
    struct {
        float afQSort[4];
        int aiQIndex[4];
    } kQSort;

    m_fE1xF2dD = m_fE1xF1dD - m_fE1xF0dD;
    m_fE1xF2dW = m_fE1xF1dW - m_fE1xF0dW;

    // The three P distances are (0, m_fNdF2, 0), so the middle one is always zero.
    if (!(m_fNdF2 > 0.0f))
    {
        afPSort[2] = 0.0f;
        aiPIndex[2] = 2;
        if (m_fNdF2 >= 0.0f)
        {
            afPSort[0] = 0.0f;
            afPSort[1] = m_fNdF2;
            aiPIndex[0] = 0;
            aiPIndex[1] = 1;
        }
        else
        {
            afPSort[0] = m_fNdF2;
            afPSort[1] = 0.0f;
            aiPIndex[0] = 1;
            aiPIndex[1] = 0;
        }
    }
    else
    {
        afPSort[0] = 0.0f;
        afPSort[1] = 0.0f;
        afPSort[2] = m_fNdF2;
        aiPIndex[0] = 0;
        aiPIndex[1] = 2;
        aiPIndex[2] = 1;
    }

    // Of the Q distances the middle one is always E1xF2dD - MdE1.
    kQSort.afQSort[1] = m_fE1xF2dD - m_fMdE1;
    if (kQSort.afQSort[1] >= m_fE1xF2dD)
    {
        kQSort.afQSort[0] = m_fE1xF2dD;
        kQSort.afQSort[2] = kQSort.afQSort[1];
        kQSort.aiQIndex[0] = 0;
        kQSort.aiQIndex[1] = 1;
        kQSort.aiQIndex[2] = 2;
    }
    else
    {
        kQSort.afQSort[0] = kQSort.afQSort[1];
        kQSort.afQSort[2] = m_fE1xF2dD;
        kQSort.aiQIndex[0] = 1;
        kQSort.aiQIndex[1] = 2;
        kQSort.aiQIndex[2] = 0;
    }

    // Clip the Q interval against the P interval; a miss on either side is a rejection.
    if (kQSort.afQSort[0] > afPSort[2])
    {
        if (m_fE1xF2dW * m_fTime + kQSort.afQSort[0] > afPSort[2])
            return false;
        float fIntrTime = (afPSort[2] - kQSort.afQSort[0]) / m_fE1xF2dW;
        if (fIntrTime > m_fIntrTime)
        {
            m_fIntrTime = fIntrTime;
            m_uiAxis = AXIS_E1xF2;
            memcpy_s(m_afPSort, sizeof(m_afPSort), afPSort, sizeof(m_afPSort));
            memcpy_s(m_aiPIndex, sizeof(m_aiPIndex), aiPIndex, sizeof(m_aiPIndex));
            memcpy_s(m_afQSort, sizeof(m_afQSort), kQSort.afQSort, sizeof(m_afQSort));
            memcpy_s(m_aiQIndex, sizeof(m_aiQIndex), kQSort.aiQIndex, sizeof(m_aiQIndex));
        }
    }
    else if (kQSort.afQSort[2] < afPSort[0])
    {
        if (m_fE1xF2dW * m_fTime + kQSort.afQSort[2] < afPSort[0])
            return false;
        float fIntrTime = (afPSort[0] - kQSort.afQSort[2]) / m_fE1xF2dW;
        if (fIntrTime > m_fIntrTime)
        {
            m_fIntrTime = fIntrTime;
            m_uiAxis = AXIS_E1xF2;
            memcpy_s(m_afPSort, sizeof(m_afPSort), afPSort, sizeof(m_afPSort));
            memcpy_s(m_aiPIndex, sizeof(m_aiPIndex), aiPIndex, sizeof(m_aiPIndex));
            memcpy_s(m_afQSort, sizeof(m_afQSort), kQSort.afQSort, sizeof(m_afQSort));
            memcpy_s(m_aiQIndex, sizeof(m_aiQIndex), kQSort.aiQIndex, sizeof(m_aiQIndex));
        }
    }
    return true;
}
}   // namespace f4m_141bf79a0
