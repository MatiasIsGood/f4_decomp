// src/f4staging/f4blk_142850000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14285d690
namespace f4m_14285d690 {
struct NiPoint3 {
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
extern const NiPoint3 DAT_145c08da0;
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : center(DAT_145c08da0), radiusBits(0) {}
};
struct MultiBoundVolume;
struct VolumeMethods {
  void *baseMethods[43];
  int (*test)(MultiBoundVolume *, const NiBound &);
};
struct MultiBoundVolume {
  VolumeMethods *methods;
  int test(const NiBound &sphere) { return methods->test(this, sphere); }
};
struct MultiBound {
  char boundState[0x18];
  MultiBoundVolume *volume;
};
struct SceneObject {
  virtual ~SceneObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const SceneObject *AsConstNode() const;
  virtual SceneObject *AsNode();
  virtual SceneObject *AsSwitchNode();
  virtual SceneObject *AsFadeNode();
  virtual SceneObject *AsMultiBoundNode();
  char namedObject[0x20];
  SceneObject *parent;
  char transforms[0xd8];
  unsigned __int64 flags;
  char nodeState[0x18];
  SceneObject **children;
  unsigned short capacity, extent;
  char childState[0xc];
  MultiBound *multiBound;
  bool flag(unsigned n) const { return (flags >> n) & 1; }
  bool visible() const { return flag(42) || flag(11); }
};
struct Observer {
  char sceneState[0xa0];
  NiPoint3 position;
  char frustumState[0x8c];
  float radius;
};
extern const char DAT_146722300;
struct Traversal {
  char state[0xb8];
  Observer *observer;
  void FUN_14285d4f0(SceneObject *, void *, bool);
};

void FUN_14285d690(Traversal *traversal, SceneObject *object, void *context,
                   bool filter) {
  if (!object)
    return;
  SceneObject *root = object->AsNode();
  if (!root || (filter && !root->visible()))
    return;
  if (root->parent && root->parent->GetRTTI() == &DAT_146722300) {
    NiBound sphere;
    sphere.center = NiPoint3(traversal->observer->position);
    sphere.radius = traversal->observer->radius;
    for (unsigned i = 0; i < root->extent; ++i) {
      SceneObject *item = root->children[i];
      SceneObject *node = item ? item->AsNode() : 0;
      if (!node)
        continue;
      if (!node->flag(11)) {
        SceneObject *boundNode = node->AsMultiBoundNode();
        if (boundNode && (!filter || boundNode->visible()) &&
            !boundNode->multiBound->volume->test(sphere))
          continue;
      }
      for (unsigned j = 0; j < node->extent; ++j) {
        SceneObject *child = node->children[j];
        if (child && (!filter || child->visible()))
          traversal->FUN_14285d4f0(child, context, filter);
      }
    }
  } else {
    traversal->FUN_14285d4f0(root, context, filter);
  }
}
}   // namespace f4m_14285d690
