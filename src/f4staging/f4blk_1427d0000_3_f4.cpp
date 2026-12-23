// src/f4staging/f4blk_1427d0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1427d3340
namespace f4m_1427d3340 {
class NiAVObject;
class NiNode;
class BSGeometry;
class BSMultiIndexTriShape;
class NiSwitchNode;
class BSFadeNode;
class BSShaderProperty;
struct ObjectMethods {
  void *destroy;
  void (*deleteThis)(NiAVObject *);
  const void *(*getRTTI)(NiAVObject *);
  void *typeTest;
  NiNode *(*asNode)(NiAVObject *);
  NiSwitchNode *(*asSwitch)(NiAVObject *);
  BSFadeNode *(*asFade)(NiAVObject *);
  void *moreTypeTests;
  BSGeometry *(*asGeometry)(NiAVObject *);
  void *geometryOperations[55];
  BSMultiIndexTriShape *(*asMultiIndex)(NiAVObject *);
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
};
class NiAVObject {
public:
  ObjectMethods *methods;
  long refs;
  char transform[164];
  NiBound WorldBound;
  char controllers[72];
  unsigned __int64 flags;
};
class NiNode : public NiAVObject {
public:
  char nodeState[24];
  NiAVObject **children;
  unsigned short capacity, end;
};
class BSFadeNode : public NiNode {
public:
  struct FlattenedGeometryData;
};
class BSShaderProperty {
public:
  char propertyData[72];
  BSFadeNode *fadeNode;
};
class BSGeometry : public NiAVObject {
public:
  char geometryData[32];
  BSShaderProperty *spProperties[2];
};
extern void FUN_1427bc4c0(BSShaderProperty *);
extern void FUN_1428be330(BSMultiIndexTriShape *, BSFadeNode *);
extern NiAVObject *FUN_140163e80(const NiSwitchNode *);
extern char DAT_1467331e0;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <class T> struct NiPointer {
  T *ptr;
  explicit NiPointer(T *g) : ptr(g) {
    if (g)
      _InterlockedIncrement(&g->refs);
  }
  void attach(T *g) {
    if (g)
      _InterlockedIncrement(&g->refs);
    ptr = g;
  }
  NiPointer(const NiPointer &other) : ptr(other.ptr) { attach(other.ptr); }
  ~NiPointer() {
    if (ptr && !_InterlockedDecrement(&ptr->refs))
      ptr->methods->deleteThis(ptr);
  }
};
struct BSFadeNode::FlattenedGeometryData {
  NiBound bound;
  NiPointer<BSGeometry> geometry;
  unsigned flags;
  explicit FlattenedGeometryData(BSGeometry *g) : geometry(g), flags(0) {
    bound.m_kCenter = g->WorldBound.m_kCenter;
    bound.m_fRadius = g->WorldBound.m_fRadius;
  }
  void set(unsigned mask, bool value) {
    if (value)
      flags |= mask;
    else
      flags &= ~mask;
  }
};
typedef BSFadeNode::FlattenedGeometryData FlattenedGeometryData;
struct GeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
  void append(const FlattenedGeometryData &value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned i = AddUninitialized(allocator, capacity, sizeof(value));
    if (i != ~0u)
      new (static_cast<FlattenedGeometryData *>(data) + i)
          FlattenedGeometryData(value);
  }
};
class DoBuildGeomArray {
  BSFadeNode *pTopFadeNode;
  GeometryArray *pGeomArray;
  unsigned uiSize;
  bool bOpenGroupedAlpha, bFirstGroupedAlpha, bNoSortGrouped;

public:
  void Recurse(NiAVObject *, unsigned);
};
// src: PC_PDB_2019 0x1427d3340
void DoBuildGeomArray::Recurse(NiAVObject *apAVObject, unsigned aStates) {

  MemoryContext context(24);
  if (BSGeometry *geom = apAVObject->methods->asGeometry(apAVObject)) {
    geom->flags &= ~(1ull << 29);
    BSShaderProperty *prop = geom->spProperties[1];
    if (prop && prop->fadeNode != pTopFadeNode) {
      prop->fadeNode = pTopFadeNode;
      FUN_1427bc4c0(prop);
    }
    if (BSMultiIndexTriShape *multi = geom->methods->asMultiIndex(geom))
      FUN_1428be330(multi, pTopFadeNode);
    FlattenedGeometryData kgd(geom);
    kgd.set(2, (geom->flags >> 11) & 1);
    kgd.set(1, ((aStates >> 1) | geom->flags) & 1);
    kgd.set(4, bFirstGroupedAlpha);
    bFirstGroupedAlpha = false;
    kgd.set(8, bOpenGroupedAlpha && !(aStates & 1));
    if (static_cast<unsigned char>(kgd.flags >> 3) & 1)
      bOpenGroupedAlpha = false;
    kgd.set(16, bNoSortGrouped);
    pGeomArray->append(kgd);
    ++uiSize;
  } else if (NiNode *node = apAVObject->methods->asNode(apAVObject)) {
    unsigned states = aStates;
    if (static_cast<unsigned char>(node->flags) & 1)
      states |= 2;
    if (node != pTopFadeNode) {
      node->flags &= ~(1ull << 29);
      if (BSFadeNode *fade = node->methods->asFade(node))
        fade->flags &= ~(1ull << 14);
    }
    if (NiSwitchNode *sw = apAVObject->methods->asSwitch(apAVObject))
      Recurse(FUN_140163e80(sw), states);
    else {
      if (apAVObject->methods->getRTTI(apAVObject) == &DAT_1467331e0) {
        states |= 1;
        bOpenGroupedAlpha = true;
        bFirstGroupedAlpha = true;
        bNoSortGrouped = true;
      }
      for (unsigned i = 0; i < node->end; ++i)
        if (NiAVObject *child = node->children[i])
          Recurse(child, states);
    }
  }
}
}   // namespace f4m_1427d3340
