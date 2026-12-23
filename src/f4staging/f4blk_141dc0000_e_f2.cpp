// src/f4staging/f4blk_141dc0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141dce550
namespace f4m_141dce550 {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

extern const NiTransform DAT_145c08db0;

struct NiNode;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
};
struct NiNode : NiAVObject {
  char worldAndBounds[0x128 - 0x70];
  NiAVObject **children;
};

struct PistonDispatch;
extern const PistonDispatch DAT_142e44978;
struct NiCollisionObject {
  const PistonDispatch *dispatch;
  unsigned refCount;
  NiAVObject *attachedObject;
  void FUN_142971d90(NiAVObject *object);
};
struct PistonTarget;
struct PistonContext;

// src: RTTI for BSPistonController and the NiCollisionObject constructor
struct BSPistonController : NiCollisionObject {
  PistonTarget *target;
  PistonContext *context;
  float firstLength, secondLength;
  bool hasLengths;

  BSPistonController(NiAVObject *object, PistonTarget *target,
                     PistonContext *context);
};

BSPistonController::BSPistonController(NiAVObject *object, PistonTarget *target,
                                       PistonContext *context) {
  FUN_142971d90(object);
  dispatch = &DAT_142e44978;
  this->target = target;
  this->context = context;
  firstLength = secondLength = 0.0f;
  hasLengths = false;
  if (!object)
    return;
  NiNode *node = object->IsNode();
  if (!node)
    return;
  if (NiNode *parent = object->parent) {
    parent->local.rotate = object->local.rotate;
    parent->local.translate = object->local.translate;
    parent->local.scale = object->local.scale;
    object->local = DAT_145c08db0;
  }
  NiAVObject *first = node->children[0];
  if (!first)
    return;
  NiNode *firstNode = first->IsNode();
  if (!firstNode)
    return;
  NiAVObject *second = firstNode->children[0];
  if (second) {
    secondLength = fabsf(second->local.translate.x);
    firstLength = fabsf(first->local.translate.x);
    hasLengths = true;
  }
}
}   // namespace f4m_141dce550
