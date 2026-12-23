// src/f4staging/f4blk_141d60000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141d63b90
namespace f4m_141d63b90 {
extern "C" const float DAT_142e3b558[4];
extern "C" const float DAT_142e3b568[4];
extern "C" const float DAT_142e3b578[4];
extern "C" const float DAT_142e3b588[4];

namespace DirectX {

class HDRColorA {
public:
    float r, g, b, a;

    HDRColorA() {}
    HDRColorA(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}

    HDRColorA operator+(const HDRColorA& c) const {
        return HDRColorA(r + c.r, g + c.g, b + c.b, a + c.a);
    }
    HDRColorA operator-(const HDRColorA& c) const {
        return HDRColorA(r - c.r, g - c.g, b - c.b, a - c.a);
    }
    HDRColorA operator*(float f) const {
        return HDRColorA(r * f, g * f, b * f, a * f);
    }
    float operator*(const HDRColorA& c) const {
        return r * c.r + g * c.g + b * c.b + a * c.a;
    }
    HDRColorA& operator+=(const HDRColorA& c) {
        r += c.r;
        g += c.g;
        b += c.b;
        a += c.a;
        return *this;
    }
    HDRColorA& operator*=(float f) {
        r *= f;
        g *= f;
        b *= f;
        a *= f;
        return *this;
    }
};

// src: PC_PDB_2019 0x141d63b90
float OptimizeRGBA(
    const HDRColorA* const pPoints,
    HDRColorA* pX,
    HDRColorA* pY,
    size_t cSteps,
    size_t cPixels,
    const size_t* pIndex)
{
    const float* pC = (3 == cSteps) ? DAT_142e3b558 : DAT_142e3b578;
    const float* pD = (3 == cSteps) ? DAT_142e3b568 : DAT_142e3b588;

    HDRColorA X(1.0f, 1.0f, 1.0f, 1.0f);
    HDRColorA Y(0.0f, 0.0f, 0.0f, 0.0f);

    for (size_t iPoint = 0; iPoint < cPixels; iPoint++)
    {
        if (pPoints[pIndex[iPoint]].r < X.r) X.r = pPoints[pIndex[iPoint]].r;
        if (pPoints[pIndex[iPoint]].g < X.g) X.g = pPoints[pIndex[iPoint]].g;
        if (pPoints[pIndex[iPoint]].b < X.b) X.b = pPoints[pIndex[iPoint]].b;
        if (pPoints[pIndex[iPoint]].a < X.a) X.a = pPoints[pIndex[iPoint]].a;

        if (pPoints[pIndex[iPoint]].r > Y.r) Y.r = pPoints[pIndex[iPoint]].r;
        if (pPoints[pIndex[iPoint]].g > Y.g) Y.g = pPoints[pIndex[iPoint]].g;
        if (pPoints[pIndex[iPoint]].b > Y.b) Y.b = pPoints[pIndex[iPoint]].b;
        if (pPoints[pIndex[iPoint]].a > Y.a) Y.a = pPoints[pIndex[iPoint]].a;
    }

    HDRColorA Dir = Y - X;
    float fAB = Dir * Dir;

    if (fAB < FLT_MIN)
    {
        *pX = X;
        *pY = Y;
        return 0.0f;
    }

    float fABInv = 1.0f / fAB;
    Dir *= fABInv;
    HDRColorA Mid = (X + Y) * 0.5f;

    float fDir[8];
    fDir[0] = fDir[1] = fDir[2] = fDir[3] = fDir[4] = fDir[5] = fDir[6] = fDir[7] = 0.0f;

    for (size_t iPoint = 0; iPoint < cPixels; iPoint++)
    {
        HDRColorA Pt;
        Pt.r = (pPoints[pIndex[iPoint]].r - Mid.r) * Dir.r;
        Pt.g = (pPoints[pIndex[iPoint]].g - Mid.g) * Dir.g;
        Pt.b = (pPoints[pIndex[iPoint]].b - Mid.b) * Dir.b;
        Pt.a = (pPoints[pIndex[iPoint]].a - Mid.a) * Dir.a;

        float f;
        f = Pt.r + Pt.g + Pt.b + Pt.a; fDir[0] += f * f;
        f = Pt.r + Pt.g + Pt.b - Pt.a; fDir[1] += f * f;
        f = Pt.r + Pt.g - Pt.b + Pt.a; fDir[2] += f * f;
        f = Pt.r + Pt.g - Pt.b - Pt.a; fDir[3] += f * f;
        f = Pt.r - Pt.g + Pt.b + Pt.a; fDir[4] += f * f;
        f = Pt.r - Pt.g + Pt.b - Pt.a; fDir[5] += f * f;
        f = Pt.r - Pt.g - Pt.b + Pt.a; fDir[6] += f * f;
        f = Pt.r - Pt.g - Pt.b - Pt.a; fDir[7] += f * f;
    }

    float fDirMax = fDir[0];
    size_t iDirMax = 0;

    for (size_t iDir = 1; iDir < 8; iDir++)
    {
        if (fDir[iDir] > fDirMax)
        {
            fDirMax = fDir[iDir];
            iDirMax = iDir;
        }
    }

    if (iDirMax & 4) { float f = X.g; X.g = Y.g; Y.g = f; }
    if (iDirMax & 2) { float f = X.b; X.b = Y.b; Y.b = f; }
    if (iDirMax & 1) { float f = X.a; X.a = Y.a; Y.a = f; }

    if (fAB < 1.0f / 4096.0f)
    {
        *pX = X;
        *pY = Y;
        return 0.0f;
    }

    float fSteps = static_cast<float>(cSteps - 1);

    for (size_t iIteration = 0; iIteration < 8; iIteration++)
    {
        HDRColorA pSteps[16];

        for (size_t iStep = 0; iStep < cSteps; iStep++)
        {
            pSteps[iStep] = X * pC[iStep] + Y * pD[iStep];
        }

        Dir = Y - X;
        float fLen = Dir * Dir;

        if (fLen < (1.0f / 4096.0f))
            break;

        float fScale = fSteps / fLen;
        Dir *= fScale;

        float d2X = 0.0f;
        float d2Y = 0.0f;
        HDRColorA dX(0.0f, 0.0f, 0.0f, 0.0f);
        HDRColorA dY(0.0f, 0.0f, 0.0f, 0.0f);

        for (size_t iPoint = 0; iPoint < cPixels; iPoint++)
        {
            float fDot = (pPoints[pIndex[iPoint]] - X) * Dir;
            
            size_t iStep;
            if (fDot >= fSteps)
                iStep = cSteps - 1;
            else
                iStep = static_cast<size_t>(fDot + 0.5f);


            HDRColorA Diff = pSteps[iStep] - pPoints[pIndex[iPoint]];
            float fC = pC[iStep] * (1.0f / 8.0f);
            float fD = pD[iStep] * (1.0f / 8.0f);

            d2X += fC * pC[iStep];
            dX += Diff * fC;

            d2Y += fD * pD[iStep];
            dY += Diff * fD;
        }

        if (d2X > 0.0f)
        {
            float f = -1.0f / d2X;
            X += dX * f;
        }

        if (d2Y > 0.0f)
        {
            float f = -1.0f / d2Y;
            Y += dY * f;
        }

        float fEpsilon = (0.25f / 64.0f) * (0.25f / 64.0f);
        if ((dX * dX < fEpsilon) && (dY * dY < fEpsilon))
        {
            break;
        }
    }

    *pX = X;
        *pY = Y;
    return FLT_MAX;
}

} // namespace DirectX
}   // namespace f4m_141d63b90
