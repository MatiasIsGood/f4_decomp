// src/f4staging/f4blk_141d50000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141d598e0
namespace f4m_141d598e0 {
extern const float DAT_142e3b440[6];
extern const float DAT_142e3b458[6];

namespace DirectX {

static const size_t NUM_PIXELS_PER_BLOCK = 16;

template <bool bRange>
void OptimizeAlpha(float *pX, float *pY, const float *pPoints, size_t cSteps);

template <bool bRange>
__forceinline void OptimizeAlpha6(float *pX, float *pY, const float *theTexelsU, size_t cSteps) {
  const float MIN_NORM = 0.0f;
  const float MAX_NORM = 1.0f;
  const float *pC = DAT_142e3b440;
  const float *pD = DAT_142e3b458;

  static const float cL[6] = {5.0f / 5.0f, 4.0f / 5.0f, 3.0f / 5.0f, 2.0f / 5.0f, 1.0f / 5.0f, 0.0f / 5.0f};
  static const float dL[6] = {0.0f / 5.0f, 1.0f / 5.0f, 2.0f / 5.0f, 3.0f / 5.0f, 4.0f / 5.0f, 5.0f / 5.0f};
  float fX = MAX_NORM;
  float fY = MIN_NORM;
  for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
    if (theTexelsU[iPoint] < fX && theTexelsU[iPoint] > MIN_NORM)
      fX = theTexelsU[iPoint];
    if (theTexelsU[iPoint] > fY && theTexelsU[iPoint] < MAX_NORM)
      fY = theTexelsU[iPoint];
  }
  if (fX == fY)
    fY = MAX_NORM;

  const float fSteps = static_cast<float>(cSteps - 1);

  for (size_t iIteration = 0; iIteration < 8; iIteration++) {
    if ((fY - fX) < (1.0f / 256.0f))
      break;

    float fScale = fSteps / (fY - fX);

    float pSteps[8];
    for (size_t iStep = 0; iStep < cSteps; iStep++)
      pSteps[iStep] = cL[iStep] * fX + dL[iStep] * fY;
    pSteps[6] = MIN_NORM;
    pSteps[7] = MAX_NORM;

    float dX = 0.0f;
    float dY = 0.0f;
    float d2X = 0.0f;
    float d2Y = 0.0f;

    for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
      float fDot = (theTexelsU[iPoint] - fX) * fScale;

      size_t iStep;
      if (fDot <= 0.0f)
        iStep = ((6 == cSteps) && (theTexelsU[iPoint] <= fX * 0.5f)) ? 6 : 0;
      else if (fDot >= fSteps)
        iStep = ((6 == cSteps) && (theTexelsU[iPoint] >= (fY + MAX_NORM) * 0.5f)) ? 7u : (cSteps - 1);
      else
        iStep = static_cast<int>(fDot + 0.5f);

      if (static_cast<size_t>(iStep) < cSteps) {
        float fDiff = pSteps[iStep] - theTexelsU[iPoint];

        dX += pC[iStep] * fDiff;
        d2X += pC[iStep] * pC[iStep];

        dY += pD[iStep] * fDiff;
        d2Y += pD[iStep] * pD[iStep];
      }
    }

    if (d2X > 0.0f)
      fX -= dX / d2X;

    if (d2Y > 0.0f)
      fY -= dY / d2Y;

    if (fX > fY) {
      float f = fX;
      fX = fY;
      fY = f;
    }

    if ((dX * dX < (1.0f / 64.0f)) && (dY * dY < (1.0f / 64.0f)))
      break;
  }

  *pX = (fX < MIN_NORM) ? MIN_NORM : (fX > MAX_NORM) ? MAX_NORM : fX;
  *pY = (fY < MIN_NORM) ? MIN_NORM : (fY > MAX_NORM) ? MAX_NORM : fY;
}

// src: PC_PDB_2019 0x141d598e0
void FindEndPointsBC4U(const float theTexelsU[], uint8_t &endpointU_0, uint8_t &endpointU_1) {
  const float MIN_NORM = 0.0f;
  const float MAX_NORM = 1.0f;

  float fBlockMax = theTexelsU[0];
  float fBlockMin = theTexelsU[0];
  for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i) {
    if (theTexelsU[i] < fBlockMin)
      fBlockMin = theTexelsU[i];
    else if (theTexelsU[i] > fBlockMax)
      fBlockMax = theTexelsU[i];
  }

  if (fBlockMin != MIN_NORM && fBlockMax != MAX_NORM) {
    float fStart, fEnd;
    OptimizeAlpha<false>(&fStart, &fEnd, theTexelsU, 8);
    uint8_t iStart = static_cast<uint8_t>(fStart * 255.0f);
    uint8_t iEnd = static_cast<uint8_t>(fEnd * 255.0f);
    endpointU_0 = iEnd;
    endpointU_1 = iStart;
  } else {
    float fStart, fEnd;
    OptimizeAlpha6<false>(&fStart, &fEnd, theTexelsU, 6);
    uint8_t iEnd = static_cast<uint8_t>(fEnd * 255.0f);
    uint8_t iStart = static_cast<uint8_t>(fStart * 255.0f);
    endpointU_1 = iEnd; endpointU_0 = iStart;
  }
}

} // namespace DirectX
}   // namespace f4m_141d598e0

// @f4 0x141d59fa0
namespace f4m_141d59fa0 {
extern const float DAT_142e3b4e0[6];
extern const float DAT_142e3b4f8[6];

namespace DirectX {

static const size_t NUM_PIXELS_PER_BLOCK = 16;

template <bool bRange>
void OptimizeAlpha(float *pX, float *pY, const float *pPoints, size_t cSteps);

__forceinline int8_t FloatToSNorm(float fVal) {
  if (_isnan(fVal))
    fVal = 0.0f;
  else
    fVal = (fVal > 1.0f) ? 1.0f : (fVal < -1.0f) ? -1.0f : fVal;
  fVal = fVal * 127.0f;
  if (fVal >= 0)
    fVal += 0.5f;
  else
    fVal -= 0.5f;
  return static_cast<int8_t>(fVal);
}

template <bool bRange>
__forceinline void OptimizeAlpha6(float *pX, float *pY, const float *theTexelsU, size_t cSteps) {
  const float MIN_NORM = -1.0f;
  const float MAX_NORM = 1.0f;
  const float *pC = DAT_142e3b4e0;
  const float *pD = DAT_142e3b4f8;

  static const float cL[6] = {5.0f / 5.0f, 4.0f / 5.0f, 3.0f / 5.0f, 2.0f / 5.0f, 1.0f / 5.0f, 0.0f / 5.0f};
  static const float dL[6] = {0.0f / 5.0f, 1.0f / 5.0f, 2.0f / 5.0f, 3.0f / 5.0f, 4.0f / 5.0f, 5.0f / 5.0f};
  float fX = MAX_NORM;
  float fY = MIN_NORM;
  for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
    if (theTexelsU[iPoint] < fX && theTexelsU[iPoint] > MIN_NORM)
      fX = theTexelsU[iPoint];
    if (theTexelsU[iPoint] > fY && theTexelsU[iPoint] < MAX_NORM)
      fY = theTexelsU[iPoint];
  }
  if (fX == fY)
    fY = MAX_NORM;

  const float fSteps = static_cast<float>(cSteps - 1);

  for (size_t iIteration = 0; iIteration < 8; iIteration++) {
    if ((fY - fX) < (1.0f / 256.0f))
      break;

    float fScale = fSteps / (fY - fX);

    float pSteps[8];
    for (size_t iStep = 0; iStep < cSteps; iStep++)
      pSteps[iStep] = cL[iStep] * fX + dL[iStep] * fY;
    pSteps[6] = MIN_NORM;
    pSteps[7] = MAX_NORM;

    float dX = 0.0f;
    float dY = 0.0f;
    float d2X = 0.0f;
    float d2Y = 0.0f;

    for (size_t iPoint = 0; iPoint < NUM_PIXELS_PER_BLOCK; iPoint++) {
      float fDot = (theTexelsU[iPoint] - fX) * fScale;

      size_t iStep;
      if (fDot <= 0.0f)
        iStep = ((6 == cSteps) && (theTexelsU[iPoint] <= fX * 0.5f)) ? 6 : 0;
      else if (fDot >= fSteps)
        iStep = ((6 == cSteps) && (theTexelsU[iPoint] >= (fY + MAX_NORM) * 0.5f)) ? 7u : (cSteps - 1);
      else
        iStep = static_cast<int>(fDot + 0.5f);

      if (static_cast<size_t>(iStep) < cSteps) {
        float fDiff = pSteps[iStep] - theTexelsU[iPoint];

        dX += pC[iStep] * fDiff;
        d2X += pC[iStep] * pC[iStep];

        dY += pD[iStep] * fDiff;
        d2Y += pD[iStep] * pD[iStep];
      }
    }

    if (d2X > 0.0f)
      fX -= dX / d2X;

    if (d2Y > 0.0f)
      fY -= dY / d2Y;

    if (fX > fY) {
      float f = fX;
      fX = fY;
      fY = f;
    }

    if ((dX * dX < (1.0f / 64.0f)) && (dY * dY < (1.0f / 64.0f)))
      break;
  }

  *pX = (fX < MIN_NORM) ? MIN_NORM : (fX > MAX_NORM) ? MAX_NORM : fX;
  *pY = (fY < MIN_NORM) ? MIN_NORM : (fY > MAX_NORM) ? MAX_NORM : fY;
}

// src: PC_PDB_2019 0x141d59fa0
void FindEndPointsBC4S(const float theTexelsU[], int8_t &endpointU_0, int8_t &endpointU_1) {
  const float MIN_NORM = -1.0f;
  const float MAX_NORM = 1.0f;

  float fBlockMax = theTexelsU[0];
  float fBlockMin = theTexelsU[0];
  for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i) {
    if (theTexelsU[i] < fBlockMin)
      fBlockMin = theTexelsU[i];
    else if (theTexelsU[i] > fBlockMax)
      fBlockMax = theTexelsU[i];
  }

  if (fBlockMin != MIN_NORM && fBlockMax != MAX_NORM) {
    float fStart, fEnd;
    OptimizeAlpha<true>(&fStart, &fEnd, theTexelsU, 8);
    int8_t iStart = FloatToSNorm(fStart);
    int8_t iEnd = FloatToSNorm(fEnd);
    endpointU_0 = iEnd;
    endpointU_1 = iStart;
  } else {
    float fStart, fEnd;
    OptimizeAlpha6<true>(&fStart, &fEnd, theTexelsU, 6);
    int8_t iStart = FloatToSNorm(fStart);
    int8_t iEnd = FloatToSNorm(fEnd);
    endpointU_1 = iEnd;
    endpointU_0 = iStart;
  }
}

} // namespace DirectX
}   // namespace f4m_141d59fa0
