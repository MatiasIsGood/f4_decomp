// src/f4staging/f4blk_141bf0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141bf5010
namespace f4m_141bf5010 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

class NiTriIntersect {
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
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

protected:
    bool TestE0xF0();
};

// src: PC_PDB_2019 0x141bf5010
bool NiTriIntersect::TestE0xF0()
{
    m_kE0xF0 = m_kE0.Cross(m_kF0);
    m_fE0xF0dD = m_kE0xF0 * m_kD;
    m_fE0xF0dW = m_kE0xF0 * m_kW;

    float fMin1, fMax1;
    float fR = -m_fNdF0;
    if (fR >= 0.0f) {
        fMin1 = 0.0f;
        fMax1 = fR;
    } else {
        fMin1 = fR;
        fMax1 = 0.0f;
    }

    float fMin0, fMax0;
    float fQ0 = m_fE0xF0dD;
    float fQ1 = m_fE0xF0dD;
    float fQ2 = m_fE0xF0dD + m_fMdE0;
    if (fQ2 >= fQ0) {
        if (fQ0 >= fQ1) { fMin0 = fQ1; fMax0 = fQ2; }
        else { fMin0 = fQ0; fMax0 = (fQ2 >= fQ1) ? fQ2 : fQ1; }
    } else {
        if (fQ2 >= fQ1) { fMin0 = fQ1; fMax0 = fQ0; }
        else { fMin0 = fQ2; fMax0 = (fQ1 >= fQ0) ? fQ1 : fQ0; }
    }

    if (fMin0 > fMax1) {
        if (m_fE0xF0dW * m_fTime + fMin0 > fMax1)
            return false;
    } else if (fMax0 < fMin1) {
        if (m_fE0xF0dW * m_fTime + fMax0 < fMin1)
            return false;
    }
    return true;
}
}   // namespace f4m_141bf5010

// @f4 0x141bf5190
namespace f4m_141bf5190 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

class NiTriIntersect {
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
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

protected:
    bool TestE0xF1();
};

// src: PC_PDB_2019 0x141bf5190
bool NiTriIntersect::TestE0xF1()
{
    m_kE0xF1 = m_kE0.Cross(m_kF1);
    m_fE0xF1dD = m_kE0xF1 * m_kD;
    m_fE0xF1dW = m_kE0xF1 * m_kW;

    float fMin1, fMax1;
    float fR = -m_fNdF1;
    if (fR >= 0.0f) {
        fMin1 = 0.0f;
        fMax1 = fR;
    } else {
        fMin1 = fR;
        fMax1 = 0.0f;
    }

    float fMin0, fMax0;
    float fA = m_fE0xF1dD - m_fMdE0;
    if (fA >= m_fE0xF1dD) {
        fMin0 = m_fE0xF1dD;
        fMax0 = fA;
    } else {
        fMin0 = fA;
        fMax0 = m_fE0xF1dD;
    }

    if (fMin0 > fMax1) {
        if (m_fE0xF1dW * m_fTime + fMin0 > fMax1)
            return false;
    } else if (fMax0 < fMin1) {
        if (m_fE0xF1dW * m_fTime + fMax0 < fMin1)
            return false;
    }
    return true;
}
}   // namespace f4m_141bf5190

// @f4 0x141bf5310
namespace f4m_141bf5310 {
// src: PC_PDB_2019 0x141bf5310
// NiTriIntersect::TestE0xF2 -- separating-axis interval test for edge E0 vs F2

typedef struct {
public:
    char   pad0[0x98];
    float  m_fE0xF0dD; float m_fE0xF1dD; float m_fE0xF2dD;
    char   pad1[0xBC - 0xA4];
    float  m_fE0xF0dW; float m_fE0xF1dW; float m_fE0xF2dW;
    char   pad2[0x12C - 0xC8];
    float  m_fNdF0; float m_fNdF1; float m_fNdF2;
    char   pad3[0x1C8 - 0x138];
    float  m_fMdE0;
    char   pad4[0x24C - 0x1CC];
    float  m_fTime;

    inline void Sort(float fR0, float fR1, float& rfMin, float& rfMax);
    inline bool TestIntervals(float fPMin, float fPMax, float fQMin, float fQMax, float fW);
protected:
    bool TestE0xF2();
} NiTriIntersect;

extern "C" { extern const __m128 DAT_142c49190; }

inline void NiTriIntersect::Sort(float fR0, float fR1, float& rfMin, float& rfMax)
{
    if (fR1 >= fR0) { rfMin = fR0; rfMax = fR1; }
    else            { rfMin = fR1; rfMax = fR0; }
}

inline bool NiTriIntersect::TestIntervals(float fPMin, float fPMax, float fQMin, float fQMax, float fW)
{
    if (fQMin > fPMax)
    {
        if (fQMin + m_fTime*fW > fPMax) return false;
    }
    else if (fQMax < fPMin)
    {
        if (fQMax + m_fTime*fW < fPMin) return false;
    }
    return true;
}

bool NiTriIntersect::TestE0xF2()
{
    m_fE0xF2dD = m_fE0xF1dD - m_fE0xF0dD;
    m_fE0xF2dW = m_fE0xF1dW - m_fE0xF0dW;
    m_fNdF2 = m_fNdF1 - m_fNdF0;

    float fPMin, fPMax, fQMin, fQMax;
    Sort(0.0f, -m_fNdF2, fPMin, fPMax);
    Sort(m_fE0xF2dD, m_fE0xF2dD - m_fMdE0, fQMin, fQMax);

    return TestIntervals(fPMin, fPMax, fQMin, fQMax, m_fE0xF2dW);
}
}   // namespace f4m_141bf5310

// @f4 0x141bf53d0
namespace f4m_141bf53d0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

class NiTriIntersect {
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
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

protected:
    bool TestE1xF0();
};

// src: PC_PDB_2019 0x141bf53d0
bool NiTriIntersect::TestE1xF0()
{
    m_kE1xF0 = m_kE1.Cross(m_kF0);
    m_fE1xF0dD = m_kE1xF0 * m_kD;
    m_fE1xF0dW = m_kE1xF0 * m_kW;

    float fMin0, fMax0;
    if (m_fNdF0 >= 0.0f) {
        fMin0 = 0.0f;
        fMax0 = m_fNdF0;
    } else {
        fMin0 = m_fNdF0;
        fMax0 = 0.0f;
    }

    float fA = m_fE1xF0dD;
    float fB = m_fMdE1 + m_fE0xF0dD;
    float fMin1, fMax1;
    if (fB >= fA) {
        fMin1 = fA;
        fMax1 = fB;
    } else {
        fMin1 = fB;
        fMax1 = fA;
    }

    if (fMin1 > fMax0) {
        if (m_fE1xF0dW * m_fTime + fMin1 > fMax0)
            return false;
    } else if (fMax1 < fMin0) {
        if (m_fE1xF0dW * m_fTime + fMax1 < fMin0)
            return false;
    }
    return true;
}
}   // namespace f4m_141bf53d0

// @f4 0x141bf56e0
namespace f4m_141bf56e0 {
struct Cls_141bf56e0 {
    uint8_t unk00[0xa4];
    float f0a4;
    float f0a8;
    float f0ac;
    uint8_t unk0b0[0x18];
    float f0c8;
    float f0cc;
    float f0d0;
    uint8_t unk0d4[0x60];
    float f134;
    uint8_t unk138[0x94];
    float f1cc;
    uint8_t unk1d0[0x7c];
    float f24c;
};

extern "C" bool FUN_141bf56e0(Cls_141bf56e0* self)
{
    float xmm2 = self->f0a8;
    float xmm0 = self->f0cc;
    float xmm3 = self->f134;
    float xmm1 = 0.0f;
    xmm2 = xmm2 - self->f0a4;
    xmm0 = xmm0 - self->f0c8;
    self->f0ac = xmm2;
    self->f0d0 = xmm0;
    float xmm4;
    if (xmm3 >= xmm1) {
        xmm4 = xmm1;
    } else {
        xmm4 = xmm3;
        xmm3 = xmm1;
    }
    xmm1 = xmm2 - self->f1cc;
    float xmm5;
    if (xmm1 >= xmm2) {
        xmm5 = xmm2;
    } else {
        xmm5 = xmm1;
        xmm1 = xmm2;
    }
    if (xmm5 > xmm3) {
        xmm0 = xmm0 * self->f24c;
        xmm0 = xmm0 + xmm5;
        if (xmm0 > xmm3) {
            return false;
        }
    } else {
        if (xmm1 >= xmm4) {
            return true;
        }
        xmm0 = xmm0 * self->f24c;
        xmm0 = xmm0 + xmm1;
        if (xmm0 < xmm4) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141bf56e0

// @f4 0x141bf5780
namespace f4m_141bf5780 {
struct MotionState_141bf5780
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    uint64_t unk40;    
    uint64_t unk48;    
    uint64_t unk50;    
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    float unk98;       
    uint32_t unk9c;    
    uint32_t unka0;    
    float unkA4;       
    uint64_t unka8;    
    float unkB0;       
    uint32_t unkb4;    
    uint32_t unkb8;    
    float unkBC;       
    uint64_t unkc0;    
    float unkC8;       
    uint32_t unkcc;    
    uint32_t unkd0;    
    float unkD4;       
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    uint32_t unk128;   
    float unk12C;      
    uint64_t unk130;   
    uint64_t unk138;   
    uint64_t unk140;   
    uint64_t unk148;   
    uint64_t unk150;   
    uint64_t unk158;   
    uint64_t unk160;   
    uint64_t unk168;   
    uint64_t unk170;   
    uint64_t unk178;   
    uint64_t unk180;   
    uint64_t unk188;   
    uint64_t unk190;   
    uint64_t unk198;   
    uint64_t unk1a0;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint64_t unk1b8;   
    uint64_t unk1c0;   
    float unk1C8;      
    float unk1CC;      
    float unk1D0;      
    uint32_t unk1d4;   
    uint64_t unk1d8;   
    uint64_t unk1e0;   
    uint64_t unk1e8;   
    uint64_t unk1f0;   
    uint64_t unk1f8;   
    uint64_t unk200;   
    uint64_t unk208;   
    uint64_t unk210;   
    uint64_t unk218;   
    uint64_t unk220;   
    uint64_t unk228;   
    uint64_t unk230;   
    uint64_t unk238;   
    uint64_t unk240;   
    uint32_t unk248;   
    float unk24C;      
};

bool FUN_141bf5780(MotionState_141bf5780* object)
{
    float v0 = object->unkA4 - object->unk98;
    float v1 = object->unkC8 - object->unkBC;
    float v2 = object->unk1CC - object->unk1C8;
    float limit = object->unk12C;

    object->unkB0 = v0;
    object->unkD4 = v1;
    object->unk1D0 = v2;

    float upper = limit;
    float lower;
    if (limit >= 0.0f) {
        lower = 0.0f;
    } else {
        lower = limit;
        upper = 0.0f;
    }

    float sum = v2 + v0;
    float mx = sum;
    float mn;
    if (sum >= v0) {
        mn = v0;
    } else {
        mn = sum;
        mx = v0;
    }

    if (mn > upper) {
        if (v1 * object->unk24C + mn > upper)
            return false;
    } else if (mx < lower) {
        if (v1 * object->unk24C + mx < lower)
            return false;
    }
    return true;
}
}   // namespace f4m_141bf5780

// @f4 0x141bf58d0
namespace f4m_141bf58d0 {
class NiTriIntersect {
protected:
    bool TestE2xF2();
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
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
};

// src: PC_PDB_2019 0x141bf58d0
bool NiTriIntersect::TestE2xF2()
{
    m_fE2xF2dD = m_fE2xF1dD - m_fE2xF0dD;
    m_fE2xF2dW = m_fE2xF1dW - m_fE2xF0dW;

    float fMin0, fMax0;
    if (m_fNdF2 >= 0.0f) {
        fMin0 = 0.0f;
        fMax0 = m_fNdF2;
    } else {
        fMin0 = m_fNdF2;
        fMax0 = 0.0f;
    }

    float fMin1, fMax1;
    float fDiff = m_fE2xF2dD - m_fMdE2;
    if (fDiff >= m_fE2xF2dD) {
        fMin1 = m_fE2xF2dD;
        fMax1 = fDiff;
    } else {
        fMin1 = fDiff;
        fMax1 = m_fE2xF2dD;
    }

    if (fMin1 > fMax0) {
        if (m_fE2xF2dW * m_fTime + fMin1 > fMax0)
            return false;
    } else if (fMax1 < fMin0) {
        if (m_fE2xF2dW * m_fTime + fMax1 < fMin0)
            return false;
    }
    return true;
}
}   // namespace f4m_141bf58d0

// @f4 0x141bf5dd0
namespace f4m_141bf5dd0 {
// src: PC_PDB_2019 layout (size 0x260); Gamebryo 2.6 NiTriIntersect.h
class NiTriIntersect
{
protected:
    bool TestMxF2();
    // src: Gamebryo 2.6 NiTriIntersect.cpp (Sort, TestIntervals)
    static void Sort(float fR0, float fR1, float fR2, float& rfMin, float& rfMax)
    {
        if (fR2 >= fR1)
        {
            if (fR1 >= fR0)
            {
                rfMin = fR0;
                rfMax = fR2;
            }
            else if (fR2 >= fR0)
            {
                rfMin = fR1;
                rfMax = fR2;
            }
            else
            {
                rfMin = fR1;
                rfMax = fR0;
            }
        }
        else
        {
            if (fR2 >= fR0)
            {
                rfMin = fR0;
                rfMax = fR1;
            }
            else if (fR1 >= fR0)
            {
                rfMin = fR2;
                rfMax = fR1;
            }
            else
            {
                rfMin = fR2;
                rfMax = fR0;
            }
        }
    }
    bool TestIntervals(float fPMin, float fPMax, float fQMin, float fQMax, float fW)
    {
        if (fQMin > fPMax)
        {
            if (fQMin + m_fTime * fW > fPMax)
                return false;
        }
        else if (fQMax < fPMin)
        {
            if (fQMax + m_fTime * fW < fPMin)
                return false;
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

// src: Gamebryo 2.6 NiTriIntersect.cpp TestMxF2; PC_PDB_2019 0x141bf5dd0
bool NiTriIntersect::TestMxF2()
{
    m_fMxF2dE0 = m_fMxF1dE0 - m_fMxF0dE0;
    m_fMxF2dE1 = m_fMxF1dE1 - m_fMxF0dE1;
    m_fMxF2dD = m_fMxF1dD - m_fMxF0dD;
    m_fMxF2dW = m_fMxF1dW - m_fMxF0dW;

    float fPMin, fPMax;
    Sort(0.0f, m_fMxF2dE0, m_fMxF2dE1, fPMin, fPMax);

    return TestIntervals(fPMin, fPMax, m_fMxF2dD - m_fMdM, m_fMxF2dD, m_fMxF2dW);
}
}   // namespace f4m_141bf5dd0
