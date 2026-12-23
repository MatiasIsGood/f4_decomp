// src/f4staging/f4blk_1428f0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1428fcfd0
namespace f4m_1428fcfd0 {
extern void UmbraMatrix4x4SetIdentity(float *);

namespace Umbra {
template <class T> const T &componentMin(const T &a, const T &b) { return a <= b ? a : b; }
template <class T> const T &componentMax(const T &a, const T &b) { return a >= b ? a : b; }

class Vector3 {
  public:
    float x, y, z;
    static Vector3 min(const Vector3 &a, const Vector3 &b) {
        return Vector3(componentMin(a.x, b.x), componentMin(a.y, b.y), componentMin(a.z, b.z));
    }
    static Vector3 max(const Vector3 &a, const Vector3 &b) {
        return Vector3(componentMax(a.x, b.x), componentMax(a.y, b.y), componentMax(a.z, b.z));
    }

    Vector3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};
struct Bounds {
    Vector3 low, high;
    Bounds() : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    void grow(const Vector3 &point) {
        low = Vector3::min(low, point);
        high = Vector3::max(high, point);
    }
};
class Vector4 {
  public:
    float v[4];
    Vector4() {}
    Vector4(float x, float y, float z, float w) {
        v[0] = x;
        v[1] = y;
        v[2] = z;
        v[3] = w;
    }
    Vector4 operator+(const Vector4 &b) const {
        return Vector4(v[0] + b.v[0], v[1] + b.v[1], v[2] + b.v[2], v[3] + b.v[3]);
    }
    Vector4 operator-(const Vector4 &b) const {
        return Vector4(v[0] - b.v[0], v[1] - b.v[1], v[2] - b.v[2], v[3] - b.v[3]);
    }
};
struct __declspec(align(16)) HomogeneousPoint {
    float x, y, z, w;
    HomogeneousPoint(const Vector3 &v) : x(v.x), y(v.y), z(v.z), w(1.0f) {}
    __m128 load() const { return _mm_load_ps(&x); }
};
class Vector4i {
  public:
    int xMin, yMin, xMax, yMax;
};
class Matrix4x4 {
  public:
    Vector4 m[4];
    Matrix4x4() {}
    Matrix4x4(const Matrix4x4 &rhs) {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                m[i].v[j] = rhs.m[i].v[j];
    }
    const Vector4 &getRow(int i) const { return m[i]; }
};
extern Matrix4x4 FUN_1428f77a0(const Matrix4x4 &, const Matrix4x4 &);
static inline __m128 selectVector(__m128 mask, __m128 on, __m128 off) {
    return _mm_or_ps(_mm_and_ps(on, mask), _mm_andnot_ps(mask, off));
}
class Transformer {
  public:
    Matrix4x4 matrices[2];
    Vector4 planes[22];
    __m128 packed[22];
    __m128 positive[22];
    int clipState[3];
    int count;
    unsigned char clipping[0x20];
    bool unbounded;
    int order[22];
    __m128 minimum, maximum;
    unsigned char projection[0x10];
    bool hasFarPlane;
    Vector3 FUN_1428fc590(int corner) const;
    unsigned char projectionState[15];
    Vector4i scissor;

    void applyMargin(__m128 mask, __m128 margin) {
        minimum = _mm_sub_ps(minimum, _mm_or_ps(_mm_and_ps(margin, mask),
                                                _mm_andnot_ps(mask, _mm_setzero_ps())));
        maximum = _mm_add_ps(maximum, selectVector(positive[1], _mm_setzero_ps(), margin));
    }
    void setBounds(const Bounds &bounds) {
        minimum = HomogeneousPoint(bounds.low).load();
        maximum = HomogeneousPoint(bounds.high).load();
        applyMargin(positive[1], _mm_mul_ps(_mm_sub_ps(maximum, minimum), _mm_set1_ps(0.0001f)));
    }
    void setScissor(const Vector4i &rect);
};

// src: PDB 1.10.155
void Transformer::setScissor(const Vector4i &rect) {
    scissor.xMin = rect.xMin;
    scissor.yMin = rect.yMin;
    scissor.xMax = rect.xMax;
    scissor.yMax = rect.yMax;
    const float scaleX = 64.0f / (rect.xMax - rect.xMin);
    const float scaleY = 64.0f / (rect.yMax - rect.yMin);
    const float offsetX = rect.xMin * (1.0f / 64.0f);
    const float offsetY = rect.yMin * (1.0f / 64.0f);
    Matrix4x4 clip;
    UmbraMatrix4x4SetIdentity(clip.m[0].v);
    clip.m[0].v[0] = scaleX;
    clip.m[1].v[1] = scaleY;
    clip.m[0].v[3] = (scaleX - 1.0f) - (2.0f * offsetX) * scaleX;
    clip.m[1].v[3] = (scaleY - 1.0f) - (2.0f * offsetY) * scaleY;
    const Matrix4x4 transform = FUN_1428f77a0(matrices[0], clip);
    const Vector4 a = transform.getRow(3);
    planes[2] = a - transform.getRow(0);
    planes[3] = a + transform.getRow(0);
    planes[4] = a - transform.getRow(1);
    planes[5] = a + transform.getRow(1);
    for (int i = 0; i < count; ++i) {
        order[i] = i;
        __m128 p = _mm_loadu_ps(planes[i].v);
        packed[i] = p;
        positive[i] = _mm_cmpgt_ps(p, _mm_setzero_ps());
    }
    if (!unbounded && hasFarPlane) {
        Bounds bounds;
        for (int i = 0; i < 8; ++i) {
            bounds.grow(FUN_1428fc590(i));
        }
        setBounds(bounds);
    } else {
        minimum = _mm_set1_ps(-FLT_MAX);
        maximum = _mm_set1_ps(FLT_MAX);
    }
}

}
}   // namespace f4m_1428fcfd0
