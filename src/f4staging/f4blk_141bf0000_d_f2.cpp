// src/f4staging/f4blk_141bf0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bfd160
namespace f4m_141bfd160 {
static inline float &Coordinate(NiPoint3 &point, int axis) { return reinterpret_cast<float *>(&point)[axis]; }

static inline float Coordinate(const NiPoint3 &point, int axis) { return (&point.x)[axis]; }

struct NiBox {
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PC_PDB_2019 0x141bfd160
void Face(const NiBox &kBox, int i0, int i1, int i2, NiPoint3 &rkPnt, const NiPoint3 &rkDir,
          const NiPoint3 &rkPmE, float &fLParam, float &rfSqrDistance) {
    NiPoint3 kPpE;
    float fLSqr, fInv, fTmp, fParam, fT, fDelta;

    Coordinate(kPpE, i1) = Coordinate(rkPnt, i1) + kBox.m_afExtent[i1];
    Coordinate(kPpE, i2) = Coordinate(rkPnt, i2) + kBox.m_afExtent[i2];
    const float cross1 = Coordinate(rkDir, i1) * Coordinate(rkPmE, i0);
    const float face1 = Coordinate(rkDir, i0) * Coordinate(kPpE, i1);
    if (face1 >= cross1) {
        if (Coordinate(rkDir, i0) * Coordinate(kPpE, i2) >= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0)) {
            Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
            fInv = 1.0f / Coordinate(rkDir, i0);
            Coordinate(rkPnt, i1) -= Coordinate(rkDir, i1) * Coordinate(rkPmE, i0) * fInv;
            Coordinate(rkPnt, i2) -= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0) * fInv;
            fLParam = -Coordinate(rkPmE, i0) * fInv;
        } else {
            fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
            fTmp = fLSqr * Coordinate(kPpE, i1) -
                   Coordinate(rkDir, i1) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                            Coordinate(rkDir, i2) * Coordinate(kPpE, i2));
            if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i1]) {
                fT = fTmp / fLSqr;
                fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
                fTmp = Coordinate(kPpE, i1) - fT;
                fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * fTmp +
                         Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) + fTmp * fTmp +
                                 Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = fT - kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
            } else {
                fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
                fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(rkDir, i1) * Coordinate(rkPmE, i1) +
                         Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                 Coordinate(rkPmE, i1) * Coordinate(rkPmE, i1) +
                                 Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
            }
        }
    } else {
        if (Coordinate(rkDir, i0) * Coordinate(kPpE, i2) >= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0)) {
            fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
            fTmp = fLSqr * Coordinate(kPpE, i2) -
                   Coordinate(rkDir, i2) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                            Coordinate(rkDir, i1) * Coordinate(kPpE, i1));
            if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i2]) {
                fT = fTmp / fLSqr;
                fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                fTmp = Coordinate(kPpE, i2) - fT;
                fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(rkDir, i1) * Coordinate(kPpE, i1) + Coordinate(rkDir, i2) * fTmp;
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                 Coordinate(kPpE, i1) * Coordinate(kPpE, i1) + fTmp * fTmp + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = fT - kBox.m_afExtent[i2];
            } else {
                fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(rkDir, i1) * Coordinate(kPpE, i1) +
                         Coordinate(rkDir, i2) * Coordinate(rkPmE, i2);
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                 Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                                 Coordinate(rkPmE, i2) * Coordinate(rkPmE, i2) + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = kBox.m_afExtent[i2];
            }
        } else {
            fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
            fTmp = fLSqr * Coordinate(kPpE, i1) -
                   Coordinate(rkDir, i1) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                            Coordinate(rkDir, i2) * Coordinate(kPpE, i2));
            if (fTmp >= 0.0f) {
                if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i1]) {
                    fT = fTmp / fLSqr;
                    fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
                    fTmp = Coordinate(kPpE, i1) - fT;
                    fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * fTmp +
                             Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                    fParam = -fDelta / fLSqr;
                    rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) + fTmp * fTmp +
                                     Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                    fLParam = fParam;
                    Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                    Coordinate(rkPnt, i1) = fT - kBox.m_afExtent[i1];
                    Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
                } else {
                    fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
                    fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                             Coordinate(rkDir, i1) * Coordinate(rkPmE, i1) +
                             Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                    fParam = -fDelta / fLSqr;
                    rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                     Coordinate(rkPmE, i1) * Coordinate(rkPmE, i1) +
                                     Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                    fLParam = fParam;
                    Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                    Coordinate(rkPnt, i1) = kBox.m_afExtent[i1];
                    Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
                }
                return;
            }
            fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
            const float &direction2 = Coordinate(rkDir, i2);
            const float projection =
                Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * Coordinate(kPpE, i1);
            fTmp = fLSqr * Coordinate(kPpE, i2) - direction2 * projection;
            if (fTmp >= 0.0f) {
                if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i2]) {
                    fT = fTmp / fLSqr;
                    fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                    fTmp = Coordinate(kPpE, i2) - fT;
                    fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                             Coordinate(rkDir, i1) * Coordinate(kPpE, i1) + Coordinate(rkDir, i2) * fTmp;
                    fParam = -fDelta / fLSqr;
                    rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                     Coordinate(kPpE, i1) * Coordinate(kPpE, i1) + fTmp * fTmp + fDelta * fParam;
                    fLParam = fParam;
                    Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                    Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                    Coordinate(rkPnt, i2) = fT - kBox.m_afExtent[i2];
                } else {
                    fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                    fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                             Coordinate(rkDir, i1) * Coordinate(kPpE, i1) +
                             Coordinate(rkDir, i2) * Coordinate(rkPmE, i2);
                    fParam = -fDelta / fLSqr;
                    rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                     Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                                     Coordinate(rkPmE, i2) * Coordinate(rkPmE, i2) + fDelta * fParam;
                    fLParam = fParam;
                    Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                    Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                    Coordinate(rkPnt, i2) = kBox.m_afExtent[i2];
                }
            } else {
                fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                fDelta = projection + Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                 Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                                 Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
            }
        }
    }
}
}   // namespace f4m_141bfd160

// @f4 0x141bfd9e0
namespace f4m_141bfd9e0 {
struct BoxAxes {
    float center[3];
    float axis[3][3];
    float extent[3];
};

void FUN_141bfd9e0(const BoxAxes &box, int i, int j, int k, float point[3], const float direction[3],
                   float &parameter, float &distanceSquared) {
    float deltaI = point[i] - box.extent[i];
    float deltaJ = point[j] - box.extent[j];
    float crossI = direction[j] * deltaI;
    float crossJ = direction[i] * deltaJ;

    if (crossI >= crossJ) {
        point[i] = box.extent[i];
        float opposite = point[j] + box.extent[j];
        float residual = crossI - direction[i] * opposite;
        if (residual >= 0.0f) {
            float lengthSquared = direction[i] * direction[i];
            lengthSquared += direction[j] * direction[j];
            float inverse = 1.0f / lengthSquared;
            distanceSquared += residual * residual * inverse;
            point[j] = -box.extent[j];
            parameter = -(direction[i] * deltaI + direction[j] * opposite) * inverse;
        } else {
            float inverse = 1.0f / direction[i];
            point[j] -= crossI * inverse;
            parameter = -deltaI * inverse;
        }
    } else {
        point[j] = box.extent[j];
        float opposite = point[i] + box.extent[i];
        float residual = crossJ - direction[j] * opposite;
        if (residual >= 0.0f) {
            float lengthSquared = direction[i] * direction[i];
            lengthSquared += direction[j] * direction[j];
            float inverse = 1.0f / lengthSquared;
            distanceSquared += residual * residual * inverse;
            point[i] = -box.extent[i];
            parameter = -(direction[j] * deltaJ + direction[i] * opposite) * inverse;
        } else {
            float inverse = 1.0f / direction[j];
            point[i] -= crossJ * inverse;
            parameter = -deltaJ * inverse;
        }
    }
    if (point[k] < -box.extent[k]) {
        float delta = point[k] + box.extent[k];
        distanceSquared += delta * delta;
        point[k] = -box.extent[k];
    } else if (point[k] > box.extent[k]) {
        float delta = point[k] - box.extent[k];
        distanceSquared += delta * delta;
        point[k] = box.extent[k];
    }
}
}   // namespace f4m_141bfd9e0

// @f4 0x141bfdc60
namespace f4m_141bfdc60 {
// FUN_141bfdc60: projects a point onto face `axis` of an axis-aligned box (half extents at +0x30), returning the ray
// parameter for that axis, then clamps the two other axes into the box and adds the squared clamp distance.

struct BoxShape {
    uint8_t pad00[0x30];
    float halfExtents[3];

    void FUN_141bfdc60(int axis, int axisB, int axisC, float* point, const float* direction, float* t,
                       float* distSq);
};

// Clamps one coordinate into [-extent, extent], accumulating the squared distance moved.
static inline void ClampAxis(const BoxShape* box, int axis, float* point, float* distSq)
{
    float extent = box->halfExtents[axis];
    float value = point[axis];
    if (value < -extent) {
        float d = value + extent;
        *distSq += d * d;
        point[axis] = -box->halfExtents[axis];
    } else if (value > extent) {
        float d = value - extent;
        *distSq += d * d;
        point[axis] = box->halfExtents[axis];
    }
}

void BoxShape::FUN_141bfdc60(int axis, int axisB, int axisC, float* point, const float* direction, float* t,
                             float* distSq)
{
    *t = (halfExtents[axis] - point[axis]) / direction[axis];
    point[axis] = halfExtents[axis];
    ClampAxis(this, axisB, point, distSq);
    ClampAxis(this, axisC, point, distSq);
}
}   // namespace f4m_141bfdc60
