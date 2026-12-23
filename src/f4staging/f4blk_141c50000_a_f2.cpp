// src/f4staging/f4blk_141c50000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141c5abf0
namespace f4m_141c5abf0 {
struct __declspec(align(16)) Point {
  float x, y, z;
  __m128 vector() const { return _mm_load_ps(&x); }
  Point &operator+=(__m128 p) {
    set(_mm_add_ps(p, vector()));
    return *this;
  }
  void set(__m128 p) { _mm_store_ps(&x, p); }
};
struct Vector {
  __m128 v;
  Vector(__m128 value) : v(value) {}
  operator __m128() const { return v; }
  Vector operator+(const Vector &other) const { return _mm_add_ps(v, other.v); }
  Vector operator*(const Vector &other) const { return _mm_mul_ps(v, other.v); }
  Vector w() const { return _mm_shuffle_ps(v, v, 0xff); }
  Vector rotate(const __m128 *rows) const {
    Vector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
    Vector y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
    Vector z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
    return x + y + z;
  }
};
struct __declspec(align(16)) TranslationScale {
  float x, y, z, scale;
  __m128 vector() const { return _mm_load_ps(&x); }
};
struct Transform {
  Transform FUN_1401a0d00(const Transform &) const;
  __m128 basis[3];
  TranslationScale translateScale;
  Vector apply(Vector p) const {
    Vector translation = translateScale.vector();
    Vector rotated = p.rotate(basis);
    Vector scale = translation.w();
    return rotated * scale + translation;
  }
};

struct BindPose {
  char bound[0x10];
  Transform transform;
};
struct BindData {
  char header[16];
  BindPose *bones;
};
struct Skin {
  char state[0x28];
  Transform **boneTransforms;
  char options[0x10];
  BindData *bind;
};
struct GeometryData {
  char header[0x18];
  unsigned short *vectors;
  unsigned char *weights;
};
extern void *DAT_145c0a080;
struct Point3 {
  float x, y, z;
};
extern const Point3 DAT_145c08da0;
extern float FUN_140261cc0(unsigned short);
static inline void readPoint(Point &point, const unsigned short *stream) {

  point.x = FUN_140261cc0(stream[0]);
  point.y = FUN_140261cc0(stream[1]);
  point.z = FUN_140261cc0(stream[2]);
}
struct Geometry {
  char header[0x140];
  Skin *skin;
  char meshData[0x1c];
  unsigned short vertexCount;
  GeometryData *FUN_141b97a10(void **);
  void FUN_141c5abf0(unsigned, Point &, Point &);
};

void Geometry::FUN_141c5abf0(unsigned vertex, Point &position, Point &normal) {
  Skin *instance = skin;
  GeometryData *data = FUN_141b97a10(&DAT_145c0a080);
  if (data && instance) {
    unsigned short *positions = data->vectors;
    unsigned short *normals = positions + 3u * vertexCount;
    unsigned offset = vertex * 3;
    readPoint(position, positions + offset);
    readPoint(normal, normals + offset);
    float weights[4];
    unsigned char indices[4];
    unsigned char *stream = data->weights;
    unsigned base = vertex * 12;
    weights[0] = FUN_140261cc0(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12)));
    weights[1] = FUN_140261cc0(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12 + 2)));
    weights[2] = FUN_140261cc0(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12 + 4)));

    indices[0] = stream[base + 8];
    indices[1] = stream[base + 9];
    indices[2] = stream[base + 10];
    indices[3] = stream[base + 11];
    weights[3] = 1.0f - (weights[0] + weights[1] + weights[2]);
    Point result = {DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z};

    for (unsigned i = 0; i < 4; ++i) {
      float weight = weights[i];
      if (weight == 0)
        break;
      unsigned index = indices[i];
      Transform *bone = instance->boneTransforms[index];
      if (bone) {
        Transform transform =
            bone->FUN_1401a0d00(instance->bind->bones[index].transform);
        __m128 weighted =
            _mm_mul_ps(transform.apply(position.vector()), _mm_set1_ps(weight));
        result += weighted;
      }
    }
    position.set(result.vector());
  }
}
}   // namespace f4m_141c5abf0
