// src/f4staging/f4blk_1428f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428fc280
namespace f4m_1428fc280 {
struct PlaneList {
  int count, indices[22];
};
struct ClipPlanes {
  __m128 transformData[30];
  __m128 planes[22], signMasks[22];
  float camera[3];
  int count;
  unsigned char cameraState[0x24];
  int indices[22];

  static __m128 select(const __m128 &mask, const __m128 &low,
                       const __m128 &high) {
    return _mm_or_ps(_mm_and_ps(mask, low), _mm_andnot_ps(mask, high));
  }
  __m128 distance(int index, const __m128 &low, const __m128 &high) const {
    const __m128 &plane = planes[index];
    const __m128 &mask = signMasks[index];
    __m128 point = select(mask, low, high);
    __m128 products = _mm_mul_ps(point, plane);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(products, products, 0),
                            _mm_shuffle_ps(products, products, 0x55));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(products, products, 0xaa));
    return _mm_add_ps(sum, _mm_shuffle_ps(products, products, 0xff));
  }
};

// src: reasoned from the frustum plane tests on the box support vertices
bool BoxIntersectsClipPlanes(const ClipPlanes &clip, const PlaneList *active,
                             const __m128 &low, const __m128 &high) {
  __m128 minimum = _mm_set1_ps(1.0f);
  int count = clip.count;
  const int *index = clip.indices;
  if (active) {
    count = active->count;
    index = active->indices;
  }
  while (count >= 4) {
    int ia = *index++;
    int ib = *index++;
    int ic = *index++;
    int id = *index++;
    __m128 a = clip.distance(ia, low, high);
    __m128 b = clip.distance(ib, low, high);
    __m128 c = clip.distance(ic, low, high);
    __m128 d = clip.distance(id, low, high);
    minimum =
        _mm_min_ps(minimum, _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));

    count -= 4;
  }
  switch (count) {
  case 3: {
    int i = *index++;
    __m128 value = clip.distance(i, low, high);
    minimum = _mm_min_ps(minimum, value);
  }
  case 2: {
    int i = *index++;
    __m128 value = clip.distance(i, low, high);
    minimum = _mm_min_ps(minimum, value);
  }
  case 1: {
    int i = *index++;
    __m128 value = clip.distance(i, low, high);
    minimum = _mm_min_ps(minimum, value);
  }
  }
  return _mm_movemask_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps())) == 0;
}
}   // namespace f4m_1428fc280

// @f4 0x1428fc590
namespace f4m_1428fc590 {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
    FrustumPoint cross(const FrustumPoint& rhs) const {
        return FrustumPoint(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }
    float dot(const FrustumPoint& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    FrustumPoint operator*(float scale) const {
        return FrustumPoint(x * scale, y * scale, z * scale);
    }
    FrustumPoint operator+(const FrustumPoint& rhs) const {
        return FrustumPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    FrustumPoint operator/(float divisor) const {
        return *this * (1.0f / divisor);
    }
    FrustumPoint operator-() const {
        return FrustumPoint(-x, -y, -z);
    }
};

struct FrustumPlane {
    float x, y, z, constant;
    FrustumPlane(const FrustumPlane& v) : x(v.x), y(v.y), z(v.z), constant(v.constant) {}
    FrustumPoint normal() const {
        return FrustumPoint(x, y, z);
    }
};

struct ViewFrustum {
    float matrices[2][4][4];
    FrustumPlane planes[6];
    FrustumPoint FUN_1428fc590(int corner) const;
};

FrustumPoint ViewFrustum::FUN_1428fc590(int corner) const {
    const FrustumPlane a = planes[corner >> 2];
    const FrustumPlane b = planes[2 + ((corner >> 1) & 1)];
    const FrustumPlane c = planes[4 + (corner & 1)];
    const FrustumPoint bc = b.normal().cross(c.normal());
    const FrustumPoint ca = c.normal().cross(a.normal());
    const FrustumPoint ab = a.normal().cross(b.normal());
    // The three plane equations give the corner in homogeneous form.
    const FrustumPoint weightedNormal = bc * a.constant + ca * b.constant + ab * c.constant;
    return -weightedNormal / a.normal().dot(bc);
}
}   // namespace f4m_1428fc590

// @f4 0x1428fc7f0
namespace f4m_1428fc7f0 {
struct Pair
{
    uint32_t first;
    uint32_t second;
};

Pair* FUN_1428fc7f0(Pair* result, int value)
{
    result->first = 1;
    result->second = 1;
    Pair* current = result;
    int square = value * value;
    for (int outer = 1; outer <= 4; ++outer)
    {
        int inner = 2;
        int other = outer - 2;
        int candidate = other * outer - value;
        for (; inner >= 0; --inner)
        {
            if (candidate >= 0 && candidate < square)
            {
                Pair values;
                values.first = outer;
                values.second = other;
                *current = values;
                square = candidate;
                if (candidate == 0)
                    return current;
            }
            ++other;
            candidate += outer;
        }
    }
    return current;
}
}   // namespace f4m_1428fc7f0

// @f4 0x1428fc860
namespace f4m_1428fc860 {
uint64_t FUN_1428fc590(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_1428fc860(uint64_t argument1,uint64_t *argument2)



{

  uint32_t *value1;

  uint8_t value2 [16];

  

  *argument2 = 0;

  argument2[1] = 0;

  argument2[2] = 0;

  argument2[3] = 0;

  argument2[4] = 0;

  argument2[5] = 0;

  value1 = (uint32_t *)FUN_1428fc590((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(0));

  *(uint32_t *)argument2 = *value1;

  *(uint32_t *)((int64_t)argument2 + 4) = value1[1];

  *(uint32_t *)(argument2 + 1) = value1[2];

  value1 = (uint32_t *)FUN_1428fc590((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(1));

  *(uint32_t *)((int64_t)argument2 + 0xc) = *value1;

  *(uint32_t *)(argument2 + 2) = value1[1];

  *(uint32_t *)((int64_t)argument2 + 0x14) = value1[2];

  value1 = (uint32_t *)FUN_1428fc590((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(3));

  *(uint32_t *)(argument2 + 3) = *value1;

  *(uint32_t *)((int64_t)argument2 + 0x1c) = value1[1];

  *(uint32_t *)(argument2 + 4) = value1[2];

  value1 = (uint32_t *)FUN_1428fc590((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(2));

  *(uint32_t *)((int64_t)argument2 + 0x24) = *value1;

  *(uint32_t *)(argument2 + 5) = value1[1];

  *(uint32_t *)((int64_t)argument2 + 0x2c) = value1[2];

  return argument2;

}
}   // namespace f4m_1428fc860

// @f4 0x1428fc930
namespace f4m_1428fc930 {
namespace Umbra {
template <class T> static const T &lesser(const T &a, const T &b) {
    return a <= b ? a : b;
}

class Vector3 {
public:
    float x, y, z;
    float dot(const Vector3 &o) const { return x * o.x + y * o.y + z * o.z; }
    float norm() const {
        float square = y * y;
        square += x * x;
        square += z * z;
        return sqrtf(square);
    }
};

struct Vector4 {
    Vector3 v;
    float w;
    Vector4() {}
    Vector4(float a, float b, float c, float d) {
        v.x = a;
        v.y = b;
        v.z = c;
        w = d;
    }
    Vector4 operator-(const Vector4 &p) const {
        return Vector4(v.x - p.v.x, v.y - p.v.y, v.z - p.v.z, w - p.w);
    }
    Vector3 normal() const {
        Vector3 result = {v.x, v.y, v.z};
        return result;
    }

    float norm() const { return v.norm(); }
    void normalize() {
        float factor = 1.f / norm();
        v.x *= factor;
        v.y *= factor;
        v.z *= factor;
        w *= factor;
    }
};

struct Matrix4x4 {
    union {
        float row[4][4];
        float elements[16];
    };
    float FUN_1428f8ae0() const;  // det
    void FUN_1428fbb50();  // transpose
    void copyFrom(const Matrix4x4 &rhs) {
        float *dest = elements;
        for (int i = 0; i < 16; ++i)
            dest[i] = rhs.elements[i];
    }
    Vector4 plane(int i) const {
        Vector4 r(row[i][0], row[i][1], row[i][2], row[i][3]);
        return r;
    }
};

class ImpCameraTransform {
public:
    Matrix4x4 transform;
    Vector4 userPlanes[16];
    Vector3 position;
    int numUserPlanes;
    int projectionType;
    char cameraParameters[0x60];
    bool dirty;
    void FUN_1429017a0() const;  // update
};

class Vector4i {
public:
    int left, top, right, bottom;
};

struct Vector2i {
    int components[2];
    Vector2i(int x, int y) { components[0] = x; components[1] = y; }
    Vector2i() {}
    int &operator[](int i) { return components[i]; }
};

static inline void pickAutomaticGrid(int count, Vector2i &out) {
    Vector2i optimal(1, 1);
    int best = count * count;
    for (int x = 1; x <= 4; ++x) {
        for (int difference = 2; difference >= 0; --difference) {
            int y = x - difference;
            int excess = x * y - count;
            if (excess >= 0 && excess < best) {
                optimal = Vector2i(x, y);
                best = excess;
                if (excess == 0) {
                    out = optimal;
                    return;
                }
            }
        }
    }
    out = optimal;
}

class Transformer {
public:
    Matrix4x4 clip, transpose;
    Vector4 planes[22];
    char cachedPlanes[0x2c0];
    Vector3 camera;
    int numPlanes, projectionType;
    bool reflected;
    __m128 prediction;
    bool usePrediction;
    char planeCache[0x7f];
    __m128 cameraPlane;
    bool finiteFar, orthographic;
    char clipState[0x1e];
    int threadIndex, threadCount, requestedColumns;
    void init(const ImpCameraTransform &, Vector3, int, int, int);
    void FUN_1428fcfd0(const Vector4i &);  // setScissor
};

// src: PC_PDB_2019 0x1428fc930
void Transformer::init(const ImpCameraTransform &camera, Vector3 prediction,
                       int index, int count, int columns) {
    threadIndex = index;
    threadCount = count;
    requestedColumns = columns;
    if (camera.dirty)
        camera.FUN_1429017a0();
    usePrediction = prediction.dot(prediction) > 0;
    __m128 vector = {prediction.x, prediction.y, prediction.z, 0};
    this->prediction = vector;
    projectionType = camera.projectionType;
    this->camera = camera.position;

    const Matrix4x4 &transform = camera.transform;
    clip.copyFrom(transform);
    reflected = clip.FUN_1428f8ae0() < 0.f;
    numPlanes = 6 + camera.numUserPlanes;
    transpose.copyFrom(transform);
    transpose.FUN_1428fbb50();

    planes[0] = clip.plane(2);
    planes[1] = clip.plane(3) - clip.plane(2);
    planes[0].normalize();
    finiteFar = planes[1].normal().norm() > 0.f &&
                planes[0].normal().dot(planes[1].normal()) < 0.f;

    Vector3 projection = clip.plane(3).v;
    orthographic = projection.x == 0 && projection.y == 0 && projection.z == 0;
    const Vector4 &nearPlane = planes[0];
    Vector3 normal = nearPlane.v;
    float plane[4] = {normal.x, normal.y, normal.z, -normal.dot(this->camera)};
    cameraPlane = _mm_loadu_ps(plane);
    for (int i = 0; i < camera.numUserPlanes; ++i)
        planes[6 + i] = camera.userPlanes[i];

    Vector2i dimensions;
    int width;
    if (columns) {
        width = lesser(columns, count);
        dimensions[0] = width;
        dimensions[1] = (count - 1 + width) / width;
    } else {
        pickAutomaticGrid(count, dimensions);
        width = dimensions[0];
    }
    int height = dimensions[1];
    int tilesX = 4 / width, extraX = 4 % width;
    int tilesY = 4 / height, extraY = 4 % height;
    int x = index / height, y = index % height;
    int right = x + 1, bottom = y + 1;
    if (index + height < width * height && index + height >= count)
        ++right;
    {
        Vector4i rect = {(x * tilesX + lesser(extraX, x)) * 16,
                         (y * tilesY + lesser(extraY, y)) * 16,
                         (right * tilesX + lesser(extraX, right)) * 16,
                         (bottom * tilesY + lesser(extraY, bottom)) * 16};
        FUN_1428fcfd0(rect);
    }
}
}
}   // namespace f4m_1428fc930

// @f4 0x1428fcee0
namespace f4m_1428fcee0 {
// Umbra::Vector4 - the plane vector the transformer works on (src: PDB 1.10.155).
struct Vector4
{
    float x, y, z, w;
};

// Umbra::Transformer, only the state init() touches is named
// (src: PDB 1.10.155; member names src: reasoned).
struct Transformer
{
    char    m_Unknown00[0x80];
    Vector4 m_Vertices[22];      // 0x80  input planes, component copy
    __m128  m_PlaneCopy[22];     // 0x1e0 the same planes as full vectors
    __m128  m_SignMask[22];      // 0x340 per-component "component > 0" mask
    char    m_Unknown4a0[0x0c];
    int     m_VertexCount;       // 0x4ac
    char    m_Unknown4b0[0x10];
    __m128  m_Zero;              // 0x4c0
    unsigned char m_Dirty;       // 0x4d0
    char    m_Pad4d1[3];
    int     m_Order[22];         // 0x4d4
    __m128  m_LimitNeg;          // 0x530
    __m128  m_LimitPos;          // 0x540
    char    m_Unknown550[0x30];
    int     m_State580;          // 0x580
    int     m_State584;          // 0x584

    void init(Vector4* vertices, int count);
};

// Umbra::Transformer::init (src: PDB 1.10.155)
void Transformer::init(Vector4* vertices, int count)
{
    m_State584 = 1;
    m_State580 = 0;
    m_Zero = _mm_setzero_ps();
    m_Dirty = 0;
    m_VertexCount = count;

    for (int i = 0; i < count; ++i)
    {
        m_Vertices[i] = vertices[i];
        m_Order[i] = i;

        __m128 v = _mm_loadu_ps(&m_Vertices[i].x);
        m_PlaneCopy[i] = v;
        m_SignMask[i] = _mm_cmplt_ps(_mm_setzero_ps(), v);
    }

    m_LimitNeg = _mm_set_ps(-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
    m_LimitPos = _mm_set_ps(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
}
}   // namespace f4m_1428fcee0
