// src/f4staging/f4blk_140410000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <intrin.h>
#include <math.h>

// @f4 0x140410b80
namespace f4m_140410b80 {
extern float DAT_142c4b1f4;
class TESObjectCELL;
extern float FUN_1403b4d40(TESObjectCELL* cell);
struct LoadedWaterData { unsigned __int64 prefix[3]; float waterHeight; };
class TESObjectREFR { public:
 unsigned __int64 prefix[23]; TESObjectCELL* pParentCell;
 unsigned __int64 fieldsC0[6]; LoadedWaterData* pLoadedData;
 float GetRelevantWaterHeight() const;
};
// src: PC_PDB_2019 0x140410b80
float TESObjectREFR::GetRelevantWaterHeight() const {
 float result;
 LoadedWaterData* data = pLoadedData;
 if(data) {
  result = data->waterHeight;
  if(result != DAT_142c4b1f4) return result;
 } else {
  result = DAT_142c4b1f4;
 }
 TESObjectCELL* cell = pParentCell;
 if(cell) return FUN_1403b4d40(cell);
 return result;
}
}   // namespace f4m_140410b80

// @f4 0x140410fc0
namespace f4m_140410fc0 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};

struct __declspec(align(16)) NiRow {
  float x, y, z, w;
  NiRow &operator=(const NiRow &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
};

class NiMatrix3 {
public:
  NiRow row[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      const NiRow &source = other.row[i];
      row[i] = source;
    }
    return *this;
  }
};

struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

struct NiBound {
  NiPoint3 center;
  float radius;
};

struct NiRTTI {
  const char *name;
  const NiRTTI *base;
};
extern const NiRTTI DAT_14609a070;
extern const NiPoint3 DAT_145c08da0;
class NiNode;
class NiAVObject {
public:
  struct Methods {
    void *lifetime[2];
    const NiRTTI *(*getRTTI)(NiAVObject *);
    void *constNode;
    NiNode *(*isNode)(NiAVObject *);
    void *objectMethods[46];
    void (*updateWorldBound)(NiAVObject *);
  } *methods;
  char objectState[0x68];
  NiTransform world;
  NiBound worldBound;
  bool isMultiBoundNode() {
    for (const NiRTTI *type = methods->getRTTI(this); type; type = type->base)
      if (type == &DAT_14609a070)
        return true;
    return false;
  }
};
class NiNode : public NiAVObject {
public:
  char nodeState[0x128 - sizeof(NiAVObject)];
  NiAVObject **children;
  unsigned short capacity, freeIndex, numObjs;
  NiAVObject *GetAt(unsigned i) const { return children[i]; }
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
};
class BSMultiBoundShape : public NiRefObject {
public:
  char shapeState[0x10];
  void setCenter(const NiPoint3 &center) {
    typedef void (*Setter)(BSMultiBoundShape *, const NiPoint3 &);
    (*reinterpret_cast<Setter **>(this))[48](this, center);
  }
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
  NiRow center;
  NiPoint3 halfExtents;
};
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool) throw();
class BSMultiBoundOBB : public BSMultiBoundAABB {
public:
  NiMatrix3 rotation;
  BSMultiBoundOBB() throw();
  static __forceinline void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
  }
  static void operator delete(void *) throw();
};
struct BSMultiBound : NiRefObject {
  char boundState[8];
  BSMultiBoundShape *shape;
  void setShape(BSMultiBoundShape *value) {
    if (shape != value) {
      BSMultiBoundShape *old = shape;
      if (value)
        _InterlockedIncrement(&value->refCount);
      shape = value;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->DeleteThis();
    }
  }
};
class BSMultiBoundNode : public NiNode {
public:
  BSMultiBound *multiBound;
};
extern void FUN_141b90350(const NiMatrix3 *, float &, float &, float &,
                          float &) throw();
class TESObjectREFR {
public:
  bool UpdateMultiboundShapeTransformsRecursive(NiAVObject *apObject);
};
// src: PC_PDB_2019 0x140410fc0
bool TESObjectREFR::UpdateMultiboundShapeTransformsRecursive(
    NiAVObject *apObject) {
  bool updated = false;
  if (!apObject)
    return false;
  if (apObject->isMultiBoundNode()) {
    BSMultiBoundNode *node = static_cast<BSMultiBoundNode *>(apObject);
    float ang, x, y, z;
    FUN_141b90350(&node->world.rotate, ang, x, y, z);
    bool rotated = fabsf(ang) > 0.00001;
    BSMultiBound *bound = node->multiBound;
    BSMultiBoundShape *shape = bound->shape;
    BSMultiBoundAABB *aabb = dynamic_cast<BSMultiBoundAABB *>(shape);
    BSMultiBoundOBB *obb = dynamic_cast<BSMultiBoundOBB *>(shape);
    NiPoint3 extents = aabb  ? aabb->halfExtents
                       : obb ? obb->halfExtents
                             : DAT_145c08da0;
    if (rotated) {
      if (ang < 0.0f)
        ang += 6.28318548f;
      if (fabsf(ang - 1.57079637f) < 0.00001 ||
          fabsf(ang - 4.71238899f) < 0.00001f) {
        std::swap(extents.x, extents.y);
        rotated = false;
      }
      if (fabsf(ang - 6.28318548f) < 0.0001)
        rotated = false;
      if (rotated) {
        aabb = 0;
        obb = new BSMultiBoundOBB;
        obb->rotation = node->world.rotate;
        bound->setShape(obb);
        shape = obb;
      }
    }
    NiPoint3 center = node->world.translate;
    if (node->numObjs == 1) {
      NiAVObject *child = node->GetAt(0);
      if (child)
        center = child->worldBound.center;
    }
    shape->setCenter(center);
    extents.x *= node->world.scale;
    extents.y *= node->world.scale;
    extents.z *= node->world.scale;
    if (aabb)
      aabb->halfExtents = extents;
    if (obb)
      obb->halfExtents = extents;
    node->methods->updateWorldBound(node);
    updated = true;
  }
  NiNode *node = apObject->methods->isNode(apObject);
  if (node)
    for (unsigned i = 0; i < node->freeIndex; ++i)
      if (UpdateMultiboundShapeTransformsRecursive(node->GetAt(i)))
        return true;
  return updated;
}
}   // namespace f4m_140410fc0
