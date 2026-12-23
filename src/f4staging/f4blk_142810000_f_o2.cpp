// src/f4staging/f4blk_142810000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x14281f670
namespace f4m_14281f670 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& p) { 
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0), g(0), b(0), a(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);
inline MemoryManager* meshHeap() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*deleteThis)(NiProperty*);
    void* inherited[40];
    void (*attach)(NiProperty*, BSTriShape*);
};
struct NiObjectNET {
    const NiPropertyMethods* methods;
    long refCount;
    const char* name;
    struct NiTimeController* controllers;
    struct NiExtraDataContainer* extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
    NiTFlags& operator=(const NiTFlags& rhs) { 
        flags = rhs.flags;
        return *this;
    }
};
struct NiAlphaProperty : NiProperty {
    NiTFlags<unsigned short, NiProperty> flags;
    signed char threshold;
};
extern const NiPropertyMethods DAT_142c5e0f8;
extern void FUN_141b97f10(NiProperty*);
extern BSEffectShaderProperty* FUN_1427caac0(void*);
extern void FUN_1427bc3e0(BSEffectShaderProperty*, unsigned, bool);

struct BSTriShapeMethods {
    void* inherited[42];
    void (*attach)(BSTriShape*, NiProperty*);
};
struct BSTriShape {
    const BSTriShapeMethods* methods;
    char geometryData[0x128];
    NiProperty* properties[2];
};
extern BSTriShape* FUN_141d26960(unsigned, const unsigned short*, unsigned, const NiPoint3*,
                               void*, void*, void*, void*, void*, const NiColorA*,
                               void*, void*, void*, void*, void*, bool);

BSTriShape* FUN_14281f670(float width, float height, float depth, const NiColorA& color, bool flag) {
    width *= 0.5f;
    height *= 0.5f;
    depth *= 0.5f;
    NiPoint3 vertices[] = {
        NiPoint3(-width, height, depth),
        NiPoint3(width, height, depth),
        NiPoint3(width, -height, depth),
        NiPoint3(-width, -height, depth),
        NiPoint3(-width, height, -depth),
        NiPoint3(width, height, -depth),
        NiPoint3(width, -height, -depth),
        NiPoint3(-width, -height, -depth)
    };
    unsigned short indices[] = {
        0, 2, 1, 0, 3, 2,
        0, 7, 3, 0, 4, 7,
        1, 4, 0, 1, 5, 4,
        2, 5, 1, 2, 6, 5,
        3, 6, 2, 3, 7, 6,
        4, 6, 7, 4, 5, 6
    };
    NiColorA colors[] = {color, color, color, color, color, color, color, color};
    BSTriShape* mesh = FUN_141d26960(12, indices, 8, vertices, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
    NiAlphaProperty* alpha = static_cast<NiAlphaProperty*>(FUN_141b0efd0(meshHeap(), sizeof(NiAlphaProperty), 0, false));
    if (alpha) {
        FUN_141b97f10(alpha);
        alpha->methods = &DAT_142c5e0f8;
        alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
        alpha->threshold = 0;
    } else {
        alpha = 0;
    }
    alpha->flags.flags |= 1;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
    alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
    mesh->methods->attach(mesh, alpha);
    void* storage = FUN_141b0efd0(meshHeap(), 0x88, 0, false);
    BSEffectShaderProperty* property = storage ? FUN_1427caac0(storage) : 0;
    FUN_1427bc3e0(property, 3, true);
    FUN_1427bc3e0(property, 31, true);
    FUN_1427bc3e0(property, 32, false);
    if (flag) FUN_1427bc3e0(property, 48, true);
    if (property) property->methods->attach(property, mesh);
    NiProperty* old = mesh->properties[1];
    if (old != property) {
        if (property) _InterlockedIncrement(&property->refCount);
        mesh->properties[1] = property;
        if (old && _InterlockedDecrement(&old->refCount) == 0) old->methods->deleteThis(old);
    }
    return mesh;
}
}   // namespace f4m_14281f670

// @f4 0x14281f9c0
namespace f4m_14281f9c0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};

struct NiColorA {
  float r, g, b, a;
  NiColorA() : r(0), g(0), b(0), a(0) {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
inline MemoryManager *meshHeap() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return &DAT_1438cc980;
}

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
  void *destructor;
  void (*deleteThis)(NiProperty *);
  void *inherited[40];
  void (*attach)(NiProperty *, BSTriShape *);
};
struct NiObjectNET {
  const NiPropertyMethods *methods;
  long refCount;
  const char *name;
  struct NiTimeController *controllers;
  struct NiExtraDataContainer *extra;
};
struct NiProperty : NiObjectNET {};
struct BSEffectShaderProperty : NiProperty {};
template <class T, class Owner> struct NiTFlags {
  T flags;
  explicit NiTFlags(T value) : flags(value) {}
  NiTFlags &operator=(const NiTFlags &rhs) {
    flags = rhs.flags;
    return *this;
  }
};
struct NiAlphaProperty : NiProperty {
  NiTFlags<unsigned short, NiProperty> flags;
  signed char threshold;
};
extern const NiPropertyMethods DAT_142c5e0f8;
extern void FUN_141b97f10(NiProperty *);
extern BSEffectShaderProperty *FUN_1427caac0(void *);
extern void FUN_1427bc3e0(BSEffectShaderProperty *, unsigned, bool);

struct BSTriShapeMethods {
  void *inherited[42];
  void (*attach)(BSTriShape *, NiProperty *);
};
class BSGeometry {};
struct BSTriShape : BSGeometry {
  const BSTriShapeMethods *methods;
  char geometryData[0x128];
  NiProperty *properties[2];
};
extern BSTriShape *FUN_141d26960(unsigned, const unsigned short *, unsigned,
                                 const NiPoint3 *, void *, void *, void *,
                                 void *, void *, const NiColorA *, void *,
                                 void *, void *, void *, void *, bool);

class BSShaderUtil {
public:
  static BSGeometry *GenerateUnscaledBox();
};
// src: PC_PDB_2019 0x14281f9c0
BSGeometry *BSShaderUtil::GenerateUnscaledBox() {
  NiPoint3 kpoints[] = {
      NiPoint3(1, 1, 1),   NiPoint3(1, 1, -1),   NiPoint3(1, -1, 1),
      NiPoint3(1, -1, -1), NiPoint3(-1, 1, 1),   NiPoint3(-1, 1, -1),
      NiPoint3(-1, -1, 1), NiPoint3(-1, -1, -1),
  };
  unsigned short ktriconn[] = {
      2, 3, 1, 2, 1, 0, 5, 7, 6, 5, 6, 4, 7, 2, 6, 7, 3, 2,
      4, 0, 5, 5, 0, 1, 6, 0, 4, 6, 2, 0, 3, 7, 1, 7, 5, 1,
  };
  BSTriShape *mesh = FUN_141d26960(12, ktriconn, 8, kpoints, 0, 0, 0, 0, 0, 0,
                                   0, 0, 0, 0, 0, false);
  NiAlphaProperty *alpha = static_cast<NiAlphaProperty *>(
      FUN_141b0efd0(meshHeap(), sizeof(NiAlphaProperty), 0, false));
  if (alpha) {
    FUN_141b97f10(alpha);
    alpha->methods = &DAT_142c5e0f8;
    alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
    alpha->threshold = 0;
  } else {
    alpha = 0;
  }
  alpha->flags.flags |= 1;
  alpha->flags.flags = (alpha->flags.flags & ~0x1e) | 12;
  alpha->flags.flags = (alpha->flags.flags & ~0x1e0) | 0xe0;
  mesh->methods->attach(mesh, alpha);
  void *storage = FUN_141b0efd0(meshHeap(), 0x88, 0, false);
  BSEffectShaderProperty *property = storage ? FUN_1427caac0(storage) : 0;
  FUN_1427bc3e0(property, 3, true);
  FUN_1427bc3e0(property, 31, true);
  FUN_1427bc3e0(property, 32, false);
  if (property)
    property->methods->attach(property, mesh);
  NiProperty *old = mesh->properties[1];
  if (old != property) {
    if (property)
      _InterlockedIncrement(&property->refCount);
    mesh->properties[1] = property;
    if (old) {
      long remaining = _InterlockedDecrement(&old->refCount);
      if (!remaining)
        old->methods->deleteThis(old);
    }
  }
  return mesh;
}
}   // namespace f4m_14281f9c0

// @f4 0x14281fc50
namespace f4m_14281fc50 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}

    NiPoint3A& operator*=(__m128 scalar)
    {
        Vector() = _mm_mul_ps(Vector(), scalar);
        return *this;
    }

    NiPoint3A& operator+=(const NiPoint3A& other)
    {
        Vector() = _mm_add_ps(Vector(), other.Vector());
        return *this;
    }

private:
    // Only the first three lanes carry point coordinates.
    __m128& Vector() { return *reinterpret_cast<__m128*>(this); }
    const __m128& Vector() const { return *reinterpret_cast<const __m128*>(this); }
};

class NiMatrix3
{
public:
    float entry[3][4];

    NiPoint3A RotatePoint(const NiPoint3& point) const
    {
        NiPoint3A rotated;
        rotated.x = entry[0][0] * point.x + entry[1][0] * point.y + entry[2][0] * point.z;
        rotated.y = entry[0][1] * point.x + entry[1][1] * point.y + entry[2][1] * point.z;
        rotated.z = entry[0][2] * point.x + entry[1][2] * point.y + entry[2][2] * point.z;
        return rotated;
    }
};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiPoint3A operator*(const NiPoint3& point) const
    {
        NiPoint3A translation(translate);
        NiPoint3A rotated = rotate.RotatePoint(point);
        rotated *= _mm_set1_ps(scale);
        translation += rotated;
        return translation;
    }
};

class NiPlane
{
public:
    NiPlane(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third);

    NiPlane& operator=(const NiPlane& other)
    {
        normal.x = other.normal.x;
        normal.y = other.normal.y;
        normal.z = other.normal.z;
        constant = other.constant;
        return *this;
    }

    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes
{
public:
    void SetPlane(unsigned index, const NiPlane& plane) { planes[index] = plane; }
    void EnableAllPlanes() { activePlanes = (1u << 6) - 1; }

private:
    NiPlane planes[6];
    unsigned activePlanes;
};

class BSShaderUtil
{
public:
    static void MakePlanesForMinMaxBox(NiFrustumPlanes& planes, NiPoint3 minimum, NiPoint3 maximum,
                                      NiTransform& transform);
};

// src: shared symbol map
void BSShaderUtil::MakePlanesForMinMaxBox(NiFrustumPlanes& planes, NiPoint3 minimum, NiPoint3 maximum,
                                         NiTransform& transform)
{
    const NiPoint3 worldMin = transform * minimum;
    const NiPoint3 worldMax = transform * maximum;

    planes.SetPlane(0, NiPlane(worldMin, NiPoint3(worldMax.x, worldMax.y, worldMin.z),
                               NiPoint3(worldMax.x, worldMin.y, worldMin.z)));
    planes.SetPlane(1, NiPlane(worldMax, NiPoint3(worldMin.x, worldMin.y, worldMax.z),
                               NiPoint3(worldMax.x, worldMin.y, worldMax.z)));
    planes.SetPlane(2, NiPlane(worldMin, NiPoint3(worldMin.x, worldMax.y, worldMax.z),
                               NiPoint3(worldMin.x, worldMax.y, worldMin.z)));
    planes.SetPlane(3, NiPlane(worldMax, NiPoint3(worldMax.x, worldMin.y, worldMin.z),
                               NiPoint3(worldMax.x, worldMax.y, worldMin.z)));
    planes.SetPlane(4, NiPlane(worldMax, NiPoint3(worldMin.x, worldMax.y, worldMin.z),
                               NiPoint3(worldMin.x, worldMax.y, worldMax.z)));
    // For the minimum-Y plane, the second point takes its Z from the maximum X.
    planes.SetPlane(5, NiPlane(worldMin, NiPoint3(worldMax.x, worldMin.y, worldMax.x),
                               NiPoint3(worldMin.x, worldMin.y, worldMax.z)));
    planes.EnableAllPlanes();
}
}   // namespace f4m_14281fc50
