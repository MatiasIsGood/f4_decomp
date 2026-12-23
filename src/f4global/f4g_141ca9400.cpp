#include "f4_common.h"
// Use the local vector constants recorded for this routine.
#define g_XMInfinity DAT_142c4a520
#define g_XMQNaN DAT_142c5af20
#define NDEBUG
#include <DirectXMath.h>
#undef NDEBUG
#undef g_XMInfinity
#undef g_XMQNaN

extern "C" {
extern const DirectX::XMVECTORI32 DAT_142e2e700 = {0, 0, 0, 0};  // ZeroC
extern const DirectX::XMVECTORI32 DAT_142e2e710 = {-1, -1, 0, 0};  // x1y1z0w0C
extern const DirectX::XMVECTORI32 DAT_142e2e740 = {0, 0, -1, 0};  // x0y0z1w0C
}

namespace BSCurrent
{
class Point
{
public:
    __m128 Position;
};

class Velocities
{
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities
{
    __m128 ParamA[1];  // variable-length parameter block; capsule end follows in the action buffer

    bool CapsuleVsPoint(const Point& arPoint, __m128& arResult) const;
};
}

// src: PC_PDB_2019 0x141ca9400
bool BSCurrent::Action::CapsuleVsPoint(const Point& arPoint, __m128& arResult) const
{
    using namespace DirectX;

    const __m128 start = ParamA[0];  // Q14: Keep the start vector in one register.
    const XMVECTOR axis = XMVectorAndInt(XMVectorSubtract(ParamA[1], start), DAT_142e2e710);
    const XMVECTOR pointProjection = XMVector2Dot(arPoint.Position, axis);
    const XMVECTOR startProjection = XMVector2Dot(axis, start);
    const XMVECTOR projection = XMVectorSubtract(pointProjection, startProjection);
    const XMVECTOR axisLengthSquared = XMVector2LengthSq(axis);

    const XMVECTOR fraction = XMVectorSelect(
        XMVectorMultiply(XMVectorReciprocal(axisLengthSquared), projection),
        DAT_142e2e700, XMVectorEqual(DAT_142e2e700, axisLengthSquared));
    XMVECTOR closest = XMVectorMultiplyAdd(fraction, axis, start);
    closest = XMVectorSelect(closest, start, XMVectorLess(projection, DAT_142e2e700));
    closest = XMVectorSelect(closest, ParamA[1], XMVectorLess(axisLengthSquared, projection));

    const XMVECTOR delta = XMVectorSubtract(arPoint.Position, XMVectorAndInt(closest, DAT_142e2e710));
    const XMVECTOR normal = XMVector2Normalize(delta);
    const XMVECTOR inverseRadius = XMVectorReciprocal(start);  // Q14: This placement preserves the reciprocal load order.
    const XMVECTOR reach = XMVectorSplatZ(XMVectorSubtract(start, XMVector2Length(delta)));

    uint32_t comparison;
    const XMVECTOR inside = XMVectorGreaterOrEqualR(&comparison, reach, DAT_142e2e700);
    const XMVECTOR strength = XMVectorSelect(DAT_142e2e700, XMVectorMultiply(reach, inverseRadius), inside);
    const XMVECTOR result = XMVectorPermute(normal, inside, 0, 1, 2, 6);
    arResult = XMVectorSelect(result, strength, DAT_142e2e740);
    return XMComparisonAllTrue(comparison);
}
