// src/f4staging/f4blk_140200000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140200590
namespace f4m_140200590 {
struct MarkerPoint {
  float x, y, z;
  MarkerPoint() {}
  MarkerPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  MarkerPoint &operator=(const MarkerPoint &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct __declspec(align(16)) MarkerVector : MarkerPoint {
  MarkerVector(float a, float b, float c) : MarkerPoint(a, b, c) {}
  MarkerVector(const MarkerPoint &p) : MarkerPoint(p.x, p.y, p.z) {}
  MarkerVector(__m128 v) { _mm_store_ps(&x, v); }
  MarkerVector operator+(const MarkerVector &p) const {
    return _mm_add_ps(packed(), p.packed());
  }
  MarkerVector operator*(float a) const {
    return _mm_mul_ps(packed(), _mm_set1_ps(a));
  }
  __m128 packed() const { return _mm_load_ps(&x); }
};
struct __declspec(align(16)) MarkerMatrix {
  float rotation[3][4];
  MarkerVector operator*(const MarkerPoint &v) const {
    return MarkerVector(
        v.x * rotation[0][0] + v.y * rotation[1][0] + v.z * rotation[2][0],
        v.x * rotation[0][1] + v.y * rotation[1][1] + v.z * rotation[2][1],
        v.x * rotation[0][2] + v.y * rotation[1][2] + v.z * rotation[2][2]);
  }
};
struct MarkerTransform {
  MarkerMatrix rotation;
  MarkerPoint translation;
  float scale;
  MarkerPoint apply(const MarkerPoint &v) const {
    return (rotation * v) * scale + MarkerVector(translation);
  }
  MarkerVector FUN_14000a540(const MarkerPoint &) const;
};
struct MarkerNode {
  char sceneState[0x70];
  MarkerTransform world;
};
struct SceneOwner;
struct SceneOwnerMethods {
  void *baseMethods[4];
  MarkerNode *(*getNode)(SceneOwner *);
};
struct SceneOwner {
  SceneOwnerMethods *methods;
};
struct MarkerForm {
  char formState[0x1a];
  unsigned char type;
};
struct MarkerActor : MarkerForm {
  enum { FormType = 65 };
};
struct Marker {
  void *methods;
  void *parentName;
  void *type;
  float orientation[4];
  MarkerPoint position;
};
struct MarkerSearch {
  bool *present;
  SceneOwner **owner;
  MarkerForm **reference;
  MarkerTransform *transform;
  MarkerPoint *point;
  float *closestSquared;
  unsigned *exclude;
  bool *found;
  unsigned *closestType;
};
extern void *DAT_1458d5478;
extern void *DAT_1458d5480;
extern void *DAT_1458d5470;
void *FUN_141b41fe0(void **);
MarkerNode *FUN_141d670b0(Marker *, MarkerNode *, void *, MarkerNode *);
unsigned FUN_140200590(MarkerSearch *search, Marker *const &marker) {
  unsigned kind = marker->type == DAT_1458d5478   ? 1
                  : marker->type == DAT_1458d5480 ? 2
                                                  : 0;
  if (kind || marker->type == DAT_1458d5470) {
    *search->present = true;
    MarkerNode *root = (*search->owner)->methods->getNode(*search->owner);
    MarkerForm *form = *search->reference;
    MarkerActor *actor = form->type == MarkerActor::FormType
                             ? static_cast<MarkerActor *>(form)
                             : 0;
    MarkerPoint world;
    if (actor && root) {
      MarkerNode *parent =
          FUN_141d670b0(marker, root, FUN_141b41fe0(&marker->parentName), 0);
      if (parent)
        world = parent->world.FUN_14000a540(marker->position);
    } else
      world = search->transform->apply(marker->position);
    const MarkerPoint &point = *search->point;
    float dx = point.x - world.x;
    float dy = point.y - world.y;
    float dz = point.z - world.z;
    float distance = dx * dx + dy * dy + dz * dz;
    if (distance < *search->closestSquared &&
        (!kind || kind != *search->exclude)) {
      *search->found = true;
      *search->closestType = kind;
      *search->closestSquared = distance;
    }
  }
  return 1;
}
}   // namespace f4m_140200590

// @f4 0x140200b50
namespace f4m_140200b50 {
// Three-component vector.
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Point3 operator+(const Point3& other) const { return Point3(x + other.x, y + other.y, z + other.z); }
    Point3 operator-(const Point3& other) const { return Point3(x - other.x, y - other.y, z - other.z); }
    Point3 operator*(float scale) const { return Point3(x * scale, y * scale, z * scale); }
    float SquaredLength() const { return x * x + y * y + z * z; }
};

struct Path;
struct SceneNode;
struct ProcessManager;
struct Linker;

// Reference placed between two path points.
class SpanReference
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void SetFlags(uint32_t flags);

    char unk08[0xf8];
    SceneNode* node;
};

extern float DAT_1436dbd20; // longest span
extern float DAT_1436dbd38; // scale of a zero-length span
extern float DAT_1436dbd50; // scale of the longest span
extern ProcessManager* DAT_145ac64f0;

void FUN_140200080(Path* path, uint32_t index, Point3* point);
void FUN_14040c060(SpanReference* reference, const Point3* position);
void FUN_14009a800(SceneNode* node, void* unused, float* scale, Point3* extent, void* data);
void FUN_140d5f120(ProcessManager* manager, SpanReference* reference, bool update, void* data);
bool FUN_1401fb870(Linker* linker, SpanReference* reference, Path* first, Path* second);
bool FUN_1401fbf00(SpanReference* reference);

// Centres the reference between the two path points, scales it by the span length and links it.
bool FUN_140200b50(Linker* linker, SpanReference* reference, Path* first, uint32_t firstIndex, Path* second,
                   uint32_t secondIndex)
{
    Point3 start;
    FUN_140200080(first, firstIndex, &start);
    Point3 end;
    FUN_140200080(second, secondIndex, &end);
    Point3 center = (start + end) * 0.5f;
    FUN_14040c060(reference, &center);
    Point3 delta = end - start;
    Point3 extent = delta * 0.5f;
    float squaredLength = delta.SquaredLength();
    float squaredLimit = DAT_1436dbd20 * DAT_1436dbd20;
    if (squaredLength >= squaredLimit)
        squaredLength = squaredLimit;
    float ratio = 1.0f;
    if (squaredLimit != 0.0f)
        ratio = 1.0f - (squaredLimit - squaredLength) / squaredLimit;
    float scale = (DAT_1436dbd50 - DAT_1436dbd38) * ratio + DAT_1436dbd38;
    FUN_14009a800(reference->node, 0, &scale, &extent, 0);
    FUN_140d5f120(DAT_145ac64f0, reference, true, 0);
    reference->SetFlags(0x80000000);
    return !(linker && FUN_1401fb870(linker, reference, first, second)) && FUN_1401fbf00(reference);
}
}   // namespace f4m_140200b50
