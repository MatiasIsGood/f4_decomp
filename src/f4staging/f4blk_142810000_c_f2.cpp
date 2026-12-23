// src/f4staging/f4blk_142810000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x14281cea0
namespace f4m_14281cea0 {
extern const __m128 DAT_142c4a520;
extern const __m128 DAT_142c5af20;
extern const __m128 DAT_142c49380;
extern __declspec(align(16)) const float DAT_142c48f50[4];

struct Direction3 {
    float x, y, z;
};

struct AlignedDirection {
    union {
        __declspec(align(16)) float xyz[3];
        float lanes[4];
    };
    static AlignedDirection fromXYZ(float x, float y, float z) {
        AlignedDirection v;
        v.xyz[0] = x;
        v.xyz[1] = y;
        v.xyz[2] = z;
        return v;
    }
    __m128 load() const { return _mm_load_ps(lanes); }
    void store(__m128 v) { _mm_store_ps(lanes, v); }
};

struct BasisMatrix {
    __m128 rows[4];
};

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

static inline __m128 lengthSquared(__m128 v) {
    PackedFloat4 squares = _mm_mul_ps(v, v);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    return permute<0>(sum);
}

static inline __m128 normalize3(const __m128& zero, PackedFloat4 v) {
    PackedFloat4 square = lengthSquared(v);
    __m128 length = _mm_sqrt_ps(square);
    __m128 unit = _mm_div_ps(v, length);
    __m128 nonzero = _mm_cmpneq_ps(length, zero);
    __m128 finite = _mm_cmpneq_ps(square, DAT_142c4a520);
    unit = _mm_and_ps(unit, nonzero);
    return _mm_or_ps(_mm_and_ps(unit, finite), _mm_andnot_ps(finite, DAT_142c5af20));
}

static inline __m128 cross3(const __m128& b, const __m128& a) {
    __m128 byzx = _mm_shuffle_ps(b, b, 0xc9);
    __m128 azxy = _mm_shuffle_ps(a, a, 0xd2);
    __m128 positive = _mm_mul_ps(byzx, azxy);
    __m128 negative = _mm_mul_ps(_mm_shuffle_ps(byzx, byzx, 0xc9), _mm_shuffle_ps(azxy, azxy, 0xd2));
    return _mm_and_ps(_mm_sub_ps(positive, negative), DAT_142c49380);
}

static inline __m128 transformRow(const __m128& row, __m128 x, __m128 y, __m128 z, __m128 w) {
    __m128 ww = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xff), w);
    __m128 xw = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), x);
    __m128 zw = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), z);
    __m128 yw = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), y);
    return _mm_add_ps(_mm_add_ps(ww, yw), _mm_add_ps(zw, xw));
}

static inline __m128 unitDirection(const __m128& zero, PackedFloat4 direction) {
    PackedFloat4 length = _mm_sqrt_ps(lengthSquared(direction));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
    __m128 nonzero = _mm_cmpneq_ps(length, zero);
    return _mm_and_ps(finite, _mm_and_ps(nonzero, unit));
}

BasisMatrix FUN_14281cea0(const Direction3& forward, const BasisMatrix& input) {
    const __m128 zero = _mm_setzero_ps();
    AlignedDirection seed = AlignedDirection::fromXYZ(forward.x, forward.y, forward.z);
    PackedFloat4 n = unitDirection(zero, seed.load());
    float x = _mm_cvtss_f32(n);
    float y = _mm_cvtss_f32(_mm_shuffle_ps(n, n, 0x55));
    float z = _mm_cvtss_f32(_mm_shuffle_ps(n, n, 0xaa));
    float ax = fabsf(x), ay = fabsf(y), az = fabsf(z);
    if (!(ax > ay) && !(ax > az)) {
        AlignedDirection perpendicular = AlignedDirection::fromXYZ(0, -z, y);
        seed.store(perpendicular.load());
    } else if (!(ay > ax) && !(ay > az)) {
        AlignedDirection perpendicular = AlignedDirection::fromXYZ(-z, 0, x);
        seed.store(perpendicular.load());
    } else {
        AlignedDirection perpendicular = AlignedDirection::fromXYZ(-y, x, 0);
        seed.store(perpendicular.load());
    }
    PackedFloat4 w = _mm_load_ps(DAT_142c48f50);
    __m128 direction = _mm_load_ps(n.value.m128_f32);
    __m128 xyzMask = _mm_load_ps(DAT_142c49380.m128_f32);
    PackedFloat4 axis = _mm_and_ps(direction, xyzMask);
    axis = normalize3(zero, axis);
    __m128 side = normalize3(zero, cross3(axis, n));
    __m128 up = normalize3(zero, cross3(side, n));
    BasisMatrix result;
    result.rows[0] = transformRow(input.rows[0], up, side, n, w);
    result.rows[1] = transformRow(input.rows[1], up, side, n, w);
    result.rows[2] = transformRow(input.rows[2], up, side, n, w);
    result.rows[3] = transformRow(input.rows[3], up, side, n, w);
    return result;
}
}   // namespace f4m_14281cea0
