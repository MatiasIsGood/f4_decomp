// src/f4staging/f4blk_1407d0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1407ddf30
namespace f4m_1407ddf30 {
struct WaterPosition {
  float x, y, z;
  WaterPosition(float x, float y, float z) : x(x), y(y), z(z) {}
  WaterPosition(const WaterPosition &p) : x(p.x), y(p.y), z(p.z) {}
  WaterPosition &operator=(const WaterPosition &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct PlayerWaterReference {
  char referenceData[0xd0];
  WaterPosition position;
};
extern PlayerWaterReference *DAT_145aa4388;
extern WaterPosition DAT_145a57ad8;
struct WaterUV {
  float u, v;
  WaterUV() {}
  WaterUV(float a, float b) : u(a), v(b) {}
  WaterUV &operator=(const WaterUV &rhs) {
    u = rhs.u;
    v = rhs.v;
    return *this;
  }
};
extern WaterUV DAT_146732d88;
extern float DAT_14374a7d0;

struct WaterUpdateData {
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  WaterUpdateData()
      : time(0), camera(0), flags(0x200), renderObjects(0), fadeNodeDepth(0) {}
};
struct WaterSurfaceNode;
struct WaterSurfaceMethods {
  void *sceneMethods[45];
  void (*SetAppCulled)(WaterSurfaceNode *, bool);
};
struct WaterSurfaceNode {
  WaterSurfaceMethods *methods;
  char sceneData[0x60 - 8];
  WaterPosition translation;
};
extern void FUN_141ba3be0(WaterSurfaceNode *, WaterUpdateData &);
struct WaterSurface {
  char surfaceData[0x20];
  float elevation;
  unsigned material;
  unsigned char flags;
  WaterSurfaceNode *node;
};
struct WaterSystem {
  char waterState[0x60];
  WaterSurface **surfaces;
  unsigned capacity;
  unsigned allocatorState;
  unsigned count;
  char reflectionState[0xcc - 0x74];
  float distance;
};

// src: Reasoned from the player position, water surface height and shader
// texture offset.
void FUN_1407ddf30(WaterSystem *water) {
  bool moved = false;
  WaterPosition current = DAT_145aa4388->position;
  WaterPosition previous = DAT_145a57ad8;
  WaterUV delta(current.x - previous.x, current.y - previous.y);
  if (fabsf(delta.u) > 4.0f || fabsf(delta.v) > 4.0f) {
    moved = true;
    current.x = floorf(current.x * 0.25f) * 4.0f;
    current.y = floorf(current.y * 0.25f) * 4.0f;
    DAT_145a57ad8 = current;
  }
  for (unsigned i = 0; i < water->count; ++i) {
    WaterSurface *surface = water->surfaces[i];
    if (water->distance < 10.0f && (surface->flags & 1)) {
      surface->node->methods->SetAppCulled(surface->node, false);
      surface->flags &= 0xfe;
    }
    if (moved) {
      surface->node->translation =
          WaterPosition(current.x, current.y, surface->elevation);
      WaterUpdateData update;
      FUN_141ba3be0(surface->node, update);
      float halfWidth = DAT_14374a7d0 * 0.5f;
      float minimum = -halfWidth;
      float inverseWidth = 1.0f / (halfWidth - minimum);
      WaterUV uv;
      // Texture V increases in the opposite direction from world Y.
      float normalizedV = ((current.y - previous.y) - minimum) * inverseWidth;
      normalizedV *= -1.0f;
      normalizedV += 0.5f;
      uv.v = normalizedV;
      float normalizedU = ((current.x - previous.x) - minimum) * inverseWidth;
      uv.u = normalizedU - 0.5f;
      DAT_146732d88 = uv;
    } else {
      DAT_146732d88.u = DAT_146732d88.v = 0;
    }
  }
}
}   // namespace f4m_1407ddf30
