// src/f4staging/f4blk_140ca0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <math.h>

// @f4 0x140cacea0
namespace f4m_140cacea0 {
struct TrianglePoint {
    float x, y;
    TrianglePoint(float x, float y) : x(x), y(y) {}
    TrianglePoint operator-(const TrianglePoint &p) const {
        return TrianglePoint(x - p.x, y - p.y);
    }
    float dot(const TrianglePoint &p) const {
        return y * p.y + x * p.x;
    }
};

struct BarycentricWeights {
    float a, b, c;
};

extern unsigned DAT_145a6bc74;  // initialized
extern float DAT_145a6bc70;  // triangle height
extern TrianglePoint DAT_145a6bc78;  // apex point
extern TrianglePoint DAT_145a6bc80;  // left point
extern TrianglePoint DAT_145a6bc88;  // right point
extern TrianglePoint DAT_145a6bc90;  // across edge
extern TrianglePoint DAT_145a6bc98;  // up edge
extern float DAT_145a6bca0;  // across squared
extern float DAT_145a6bca4;  // mixed product
extern float DAT_145a6bca8;  // up squared
extern float DAT_145a6bcac;  // inverse determinant

// src: reasoned from the three barycentric weights and the fixed triangle vertices
bool ComputeEquilateralTriangleWeights(BarycentricWeights &weights, const TrianglePoint &point) {
    // The first call initializes the vertices, edge vectors, and their dot products.
    if (!(DAT_145a6bc74 & (1u << 0))) {
        DAT_145a6bc74 |= 1u << 0;
        DAT_145a6bc70 = 3.0f / (2.0f * sqrtf(3.0f));
    }
    const float height = DAT_145a6bc70;
    if (!(DAT_145a6bc74 & (1u << 1))) {
        new (&DAT_145a6bc78) TrianglePoint(0.5f, 0.0f);
        DAT_145a6bc74 |= 1u << 1;
    }
    const TrianglePoint &apex = DAT_145a6bc78;
    if (!(DAT_145a6bc74 & (1u << 2))) {
        new (&DAT_145a6bc80) TrianglePoint(0.0f, height);
        DAT_145a6bc74 |= 1u << 2;
    }
    const TrianglePoint &left = DAT_145a6bc80;
    if (!(DAT_145a6bc74 & (1u << 3))) {
        new (&DAT_145a6bc88) TrianglePoint(1.0f, height);
        DAT_145a6bc74 |= 1u << 3;
    }
    const TrianglePoint &right = DAT_145a6bc88;
    if (!(DAT_145a6bc74 & (1u << 4))) {
        DAT_145a6bc74 |= 1u << 4;
        new (&DAT_145a6bc90) TrianglePoint(left - right);
    }
    if (!(DAT_145a6bc74 & (1u << 5))) {
        DAT_145a6bc74 |= 1u << 5;
        new (&DAT_145a6bc98) TrianglePoint(apex - right);
    }
    const TrianglePoint relative = point - right;
    if (!(DAT_145a6bc74 & (1u << 6))) {
        DAT_145a6bc74 |= 1u << 6;
        DAT_145a6bca0 = DAT_145a6bc90.dot(DAT_145a6bc90);
    }
    if (!(DAT_145a6bc74 & (1u << 7))) {
        DAT_145a6bc74 |= 1u << 7;
        DAT_145a6bca4 = DAT_145a6bc90.dot(DAT_145a6bc98);
    }
    const float alongAcross = DAT_145a6bc90.dot(relative);
    if (!(DAT_145a6bc74 & (1u << 8))) {
        DAT_145a6bc74 |= 1u << 8;
        DAT_145a6bca8 = DAT_145a6bc98.dot(DAT_145a6bc98);
    }
    const float alongUp = DAT_145a6bc98.dot(relative);
    if (!(DAT_145a6bc74 & (1u << 9))) {
        DAT_145a6bc74 |= 1u << 9;
        DAT_145a6bcac = 1.0f / (DAT_145a6bca0 * DAT_145a6bca8 - DAT_145a6bca4 * DAT_145a6bca4);
    }
    const float first = (DAT_145a6bca8 * alongAcross - DAT_145a6bca4 * alongUp) * DAT_145a6bcac;
    const float second = (DAT_145a6bca0 * alongUp - DAT_145a6bca4 * alongAcross) * DAT_145a6bcac;
    weights.a = first;
    weights.b = second;
    weights.c = 1.0f - first - second;
    return weights.a >= -0.0001f && weights.a <= 1.0001f &&
           weights.b >= -0.0001f && weights.b <= 1.0001f &&
           weights.c >= -0.0001f && weights.c <= 1.0001f;
}
}   // namespace f4m_140cacea0
