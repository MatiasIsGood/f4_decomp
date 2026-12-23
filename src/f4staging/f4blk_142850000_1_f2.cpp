// src/f4staging/f4blk_142850000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x1428518b0
namespace f4m_1428518b0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator-=(const NiPoint3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &other) const {
    NiPoint3 result = {x - other.x, y - other.y, z - other.z};
    return result;
  }
  float squaredLength() const { return x * x + y * y + z * z; }
  void normalize() {
    float length = sqrtf(squaredLength());
    if (length > 0.000001f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
  }
};
struct NiAVObject;
struct BSGeometry;
struct ObjectQueries {
  void (*queries[6])();
  NiAVObject *(*asNode)(NiAVObject *);
  void (*nextQuery)();
  BSGeometry *(*asGeometry)(NiAVObject *);
};
struct NiAVObject {
  const ObjectQueries *methods;
  char objectData[0x58];
  NiAVObject *parent;
  char transforms[0x38];
  NiPoint3 position;
  float scale;
};
struct LightList;
struct LightNode : NiAVObject {
  char nodeData[0x90];
  void *lights[1];
};
struct LightProperty {
  char propertyData[0x48];
  LightNode *node;
};
struct BSGeometry : NiAVObject {
  char geometryData[0x88];
  LightProperty *property;
};
struct NiLight : NiAVObject {
  char effects[0x58];
  unsigned char flags;
  char lightData[0x2f];
  float radius;
  char directionData[0x34];
  NiPoint3 direction;
};
struct BSLight;
struct LightQueries {
  void (*queries[3])();
  bool (*isPointLight)(BSLight *);
};
struct BSLight {
  const LightQueries *methods;
  char lightData[0xb0];
  NiLight *light;
};
struct LightManager {
  char listData[0x180];
  unsigned short count;
  char sceneData[0x86];
  BSLight *sun;
};
extern LightManager *DAT_1467231b0;
extern const NiPoint3 DAT_145c08da0;
extern bool DAT_146721bc4;
extern LightNode *DAT_146721a28;
extern BSLight *FUN_142811800(LightManager *, unsigned);
extern unsigned FUN_1428b9cf0(void *, BSLight **, unsigned, LightManager *,
                              bool);

NiPoint3 FUN_1428518b0(NiAVObject *object) {
  NiPoint3 result;

  result = DAT_145c08da0;
  if (!DAT_146721bc4) {
    result = DAT_1467231b0->sun->light->direction;
  } else {
    BSLight *lights[8];
    unsigned count = 0;
    NiPoint3 position = object->position;
    if (object->parent) {
      LightNode *node;
      BSGeometry *geometry =
          object->parent->methods->asGeometry(object->parent);
      if (geometry) {
        node = geometry->property->node;
        if (node == DAT_146721a28)
          node = 0;
      } else {
        node = static_cast<LightNode *>(
            object->parent->methods->asNode(object->parent));
      }
      if (node)
        count = FUN_1428b9cf0(node->lights, lights, 8, DAT_1467231b0, false);
      position = object->parent->position;
    } else {
      for (unsigned i = 0; i < DAT_1467231b0->count && count < 8; ++i) {
        BSLight *light = FUN_142811800(DAT_1467231b0, i);
        if (!(light->light->flags & 1))
          lights[count++] = light;
      }
    }
    float closest = FLT_MAX;
    for (unsigned i = 0; i < count; ++i) {
      BSLight *light = lights[i];
      if (light->methods->isPointLight(light)) {
        NiLight *source = light->light;
        NiPoint3 delta;
        delta = position;
        delta -= source->position;
        const float distance = delta.squaredLength();
        float radius = source->radius * source->scale;
        if (distance < closest && distance < radius * radius) {
          closest = distance;
          result = delta;
          result.normalize();
        }
      }
    }
  }
  return result;
}
}   // namespace f4m_1428518b0
