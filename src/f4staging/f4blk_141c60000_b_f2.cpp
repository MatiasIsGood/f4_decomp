// src/f4staging/f4blk_141c60000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c6be50
namespace f4m_141c6be50 {
struct NiPoint3 {
  float x, y, z;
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

  void FUN_141bc67a0(const NiBound &other);
};
struct ParticleMesh {
  char sceneData[0xb0];
  NiBound worldBound;
};
struct ParticleNode : ParticleMesh {
  char nodeData[0x128 - 0xc0];
  ParticleMesh **children;
};
struct MeshParticleData {
  char objectFields[0x12];
  unsigned short capacity, active;
  char particleFields[0x48 - 0x16];
  float *radii, *sizes;
  char meshFields[0xb0 - 0x58];
  ParticleNode *node;
};
struct NiPSysBoundUpdateModifier {
  char modifierData[0x30];
  short updateSkip;
  unsigned short updateIndex;
  NiBound *bounds;
  void FUN_141c6c740(short);
  void FUN_141c6be50(float, const MeshParticleData &data);
};
void NiPSysBoundUpdateModifier::FUN_141c6be50(float,
                                              const MeshParticleData &data) {
  unsigned short active = data.active;
  ParticleNode *node = data.node;
  if (updateSkip == -1)
    FUN_141c6c740(static_cast<short>(data.capacity / 20 + 1));
  int requested = active / 20 + 1;
  int capped = updateSkip < requested ? updateSkip : requested;
  int stride = capped > 1 ? capped : 1;
  NiBound bound = node->children[0]->worldBound;
  for (unsigned short index = updateIndex; index < active;
       index += static_cast<unsigned short>(stride)) {
    bound.FUN_141bc67a0(node->children[index]->worldBound);
  }
  bounds[updateIndex].center = bound.center;
  bounds[updateIndex].radius = bound.radius;
  for (int index = stride; index < updateSkip; ++index) {
    bounds[index].center = DAT_145c08da0;
    bounds[index].radius = 0;
  }
  for (int index = 1; index < stride; ++index) {
    if (bounds[index].radius != 0.0f)
      bound.FUN_141bc67a0(bounds[index]);
  }
  float radius = bound.radius;
  if (radius == 0.0f)
    radius = data.radii[0] * data.sizes[0];
  node->worldBound.center = bound.center;
  node->worldBound.radius = radius;
  if (++updateIndex >= stride)
    updateIndex = 0;
}
}   // namespace f4m_141c6be50
