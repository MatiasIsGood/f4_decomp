// src/f4staging/f4blk_1403a0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403a63a0
namespace f4m_1403a63a0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiPoint2 {
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct TexCoord {
  float x, y, z, w;
  TexCoord(const TexCoord &t) : x(t.x), y(t.y), z(t.z), w(t.w) {}
};
struct NiTexture {
  virtual ~NiTexture();
  virtual void DeleteThis();
  volatile long references;
  unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
  unsigned long DecRefCount() {
    unsigned long count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
    return count;
  }
};
struct TextureRef {
  NiTexture *ptr;
  void operator=(NiTexture *texture) {
    NiTexture *previous = ptr;
    if (previous != texture) {
      if (texture)
        texture->IncRefCount();
      ptr = texture;
      if (previous)
        previous->DecRefCount();
    }
  }
};
struct TerrainMaterial {
  char shaderParameters[0x158];
  TextureRef diffuse, normal, noise;
  TexCoord uv;
};
struct ShaderProperty {
  char propertyState[0x58];
  TerrainMaterial *material;
};
struct BSGeometry {
  char geometryState[0x138];
  ShaderProperty *shader;
};
struct SceneObject;
struct ObjectMethods {
  void *objectQueries[8];
  BSGeometry *(*asGeometry)(SceneObject *);
};
struct SceneObject {
  ObjectMethods *methods;
};
struct TerrainNode {
  char nodeState[0x128];
  SceneObject **children;
  unsigned short capacity, extent;
  SceneObject *childAt(unsigned short index) const {
    if (extent <= index)
      return 0;
    return children[index];
  }
};
struct LandData {
  TerrainNode *quadrants[4];
  char surfaceData[0x6540];
  int cellX, cellY;
};
struct TESObjectLAND {
  char formState[0x40];
  LandData *data;
};
struct TerrainBlock {
  char blockState[0x40];
  unsigned flags;
  unsigned levelState;
  short x, y;
};
struct TerrainTile {
  TerrainBlock *block;
};
struct TES;
struct WorldSpace;
struct TerrainManager;
extern NiPoint3 DAT_145c08da0;
extern NiPoint2 DAT_145c08fd8;
extern TexCoord DAT_143848cb0;
extern TES *DAT_145aa4288;
extern NiTexture *DAT_146541ff8;
extern WorldSpace *FUN_1400f7a80(TES *);
extern TerrainManager *FUN_140493070(WorldSpace *, bool);
extern TerrainTile *FUN_1407c21c0(TerrainManager *, const NiPoint3 &, unsigned);
extern NiTexture *FUN_1407b98a0(TerrainTile *, unsigned);
extern NiTexture *FUN_1407b9e30();
extern NiTexture *FUN_1407b9ef0();

void FUN_1403a63a0(TESObjectLAND *land) {
  NiPoint3 center = DAT_145c08da0;
  center.x = (land->data->cellX + 0.5f) * 4096.0f;
  center.y = (land->data->cellY + 0.5f) * 4096.0f;
  TerrainManager *manager =
      FUN_1400f7a80(DAT_145aa4288)
          ? FUN_140493070(FUN_1400f7a80(DAT_145aa4288), false)
          : 0;
  TerrainTile *tile = manager ? FUN_1407c21c0(manager, center, 0) : 0;
  NiTexture *diffuse = tile ? FUN_1407b98a0(tile, 0) : 0;
  NiTexture *normal = FUN_1407b9e30();
  NiTexture *noise = FUN_1407b9ef0();
  NiPoint2 offset = DAT_145c08fd8;
  for (int i = 0; i < 4; ++i) {
    TerrainNode *node = land->data->quadrants[i];
    if (!node || !manager)
      continue;
    SceneObject *child = node->childAt(0);
    ShaderProperty *shader = child->methods->asGeometry(child)->shader;
    if (!shader)
      continue;
    TerrainMaterial *material = shader->material;
    if (material->diffuse.ptr && material->diffuse.ptr != DAT_146541ff8)
      continue;
    material->diffuse = diffuse;
    if (normal)
      material->normal = normal;
    else
      material->normal = DAT_146541ff8;
    if (noise)
      material->noise = noise;
    else
      material->noise = DAT_146541ff8;
    TexCoord uv = DAT_143848cb0;
    switch (i) {
    case 0:
      offset = NiPoint2(0, 0);
      break;
    case 1:
      offset = NiPoint2(0.5f, 0);
      break;
    case 2:
      offset = NiPoint2(0, 0.5f);
      break;
    case 3:
      offset = NiPoint2(0.5f, 0.5f);
      break;
    }
    if (tile) {
      LandData *data = land->data;
      TerrainBlock *block = tile->block;
      float cx = static_cast<float>(data->cellX),
            cy = static_cast<float>(data->cellY);
      float scale = 1.0f / ((block->flags >> 21) & 0x3fcu);
      uv.x = (cx - block->x + offset.x) * scale;
      uv.y = (cy - block->y + offset.y) * scale;
      while (uv.x > 1)
        uv.x -= 1;
      while (uv.x < 0)
        uv.x += 1;
      while (uv.y > 1)
        uv.y -= 1;
      while (uv.y < 0)
        uv.y += 1;
      material->uv = uv;
    }
  }
}
}   // namespace f4m_1403a63a0
