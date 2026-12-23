// src/f4staging/f4blk_142800000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x142807200
namespace f4m_142807200 {
struct ShaderVector {
  float x, y, z, w;
};
struct ShaderMatrix {
  __m128 rows[4];
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), rows[3]);
    return _mm_add_ps(_mm_add_ps(w, z), _mm_add_ps(y, x));
  }
};
struct ScatterLight {
  char scene[0x90];
  __m128 position;
  char settings[0x160];
  float rangeEnd, rangeStart;
};
struct BSRenderPass;
struct BSImagespaceShaderVLSSliceCoord {
  // src: RTTI and the geometry setup slot of the slice-coordinate shader.
  void SetupGeometry(BSRenderPass *pass);
  char shaderState[0x240];
  ScatterLight *light;
};
struct ScatterShaderLayout {
  char header[0x58];
  unsigned char offsets[16];
};
struct ConstantGroup {
  void *buffer;
  float *data;
};
union CameraPosition {
  __m128 simd;
  ShaderVector values;
};
struct DrawState {
  char previousBindings[0x648];
  void *pixelConstants;
  char cameraState[0x6b0 - 0x650];
  CameraPosition eye;
  char cameraMatrices[0x720 - 0x6c0];
  ShaderMatrix view, projection;
};
struct ScatterRenderContext {
  char renderer[0x1b70];
  DrawState state;
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct GraphicsContext;
struct GraphicsMethods {
  void *baseMethods[14];
  long (*Map)(GraphicsContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(GraphicsContext *, void *, unsigned);
  void (*PSSetConstantBuffers)(GraphicsContext *, unsigned, unsigned,
                               void *const *);
};
struct GraphicsContext {
  const GraphicsMethods *methods;
};
extern __declspec(thread) GraphicsContext *DAT_146a8cb18;
extern __declspec(thread) ScatterRenderContext *DAT_146a8cb20;
extern ScatterRenderContext *DAT_1461ddc68;
extern ScatterShaderLayout *DAT_146732e28;
extern void FUN_141d1ebb0();
extern ConstantGroup *FUN_141d09a70(ScatterRenderContext *,
                                    ScatterShaderLayout *, int);
static inline DrawState &drawState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static inline void setConstant(ConstantGroup &group, unsigned slot,
                               const ShaderVector &value) {
  unsigned char at = DAT_146732e28->offsets[slot];
  if (at != 0xff) {
    ShaderVector *out = reinterpret_cast<ShaderVector *>(group.data + at);
    out->x = value.x;
    out->y = value.y;
    out->z = value.z;
    out->w = value.w;
  }
}

extern ShaderMatrix *FUN_140189d30(ShaderMatrix *, const ShaderMatrix *,
                                   const ShaderMatrix *);
void BSImagespaceShaderVLSSliceCoord::SetupGeometry(BSRenderPass *pass) {
  ScatterShaderLayout *layout = DAT_146732e28;
  FUN_141d1ebb0();
  ConstantGroup &group = *FUN_141d09a70(DAT_146a8cb20, layout, 2);
  if (group.buffer) {
    MappedResource mapped;
    DAT_146a8cb18->methods->Map(DAT_146a8cb18, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }

  DrawState &camera = drawState();
  ScatterLight *light = this->light;
  __m128 position = _mm_sub_ps(light->position, camera.eye.simd);
  position.m128_f32[3] = 1.0f;
  ShaderMatrix transform;
  FUN_140189d30(&transform, &drawState().view, &drawState().projection);
  position = transform.transform(position);
  float inverseW = 1.0f / position.m128_f32[3];
  ShaderVector &coords = reinterpret_cast<ShaderVector &>(position);
  coords.x *= inverseW;
  coords.y *= inverseW;
  float x = coords.x, y = coords.y;
  unsigned char rangeSlot = DAT_146732e28->offsets[0];
  if (rangeSlot != 0xff) {
    float *out = group.data + rangeSlot;
    float end = light->rangeEnd, start = light->rangeStart;
    out[0] = (fabsf(x) > 1.0f || fabsf(y) > 1.0f) ? 0.0f : 1.0f;
    out[1] = end;
    out[2] = start;
    out[3] = 0.0f;
  }
  ShaderVector location = {x, y, 512.0f, 128.0f};
  setConstant(group, 1, location);
  FUN_141d1ebb0();
  if (group.buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group.buffer, 0);
  FUN_141d1ebb0();
  DrawState &state = drawState();
  if (group.buffer != state.pixelConstants) {
    DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &group.buffer);
    state.pixelConstants = group.buffer;
  }
}
}   // namespace f4m_142807200

// @f4 0x1428074a0
namespace f4m_1428074a0 {
struct ShaderVector {
  float x, y, z, w;
};
struct ShaderMatrix {
  __m128 rows[4];
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), rows[3]);
    return _mm_add_ps(_mm_add_ps(w, z), _mm_add_ps(y, x));
  }
};
struct ScatterLight {
  char scene[0x90];
  __m128 position;
  char settings[0x160];
  float rangeEnd, rangeStart;
};
struct BSRenderPass;
struct BSImagespaceShaderVLSSliceInterp {
  // src: RTTI and the geometry setup slot of the slice-interpolation shader.
  void SetupGeometry(BSRenderPass *pass);
  char shaderState[0x240];
  ScatterLight *light;
};
struct ScatterShaderLayout {
  char header[0x58];
  unsigned char offsets[16];
};
struct ConstantGroup {
  void *buffer;
  float *data;
};
union CameraPosition {
  __m128 simd;
  ShaderVector values;
};
struct DrawState {
  char previousBindings[0x648];
  void *pixelConstants;
  char cameraState[0x6b0 - 0x650];
  CameraPosition eye;
  char cameraMatrices[0x720 - 0x6c0];
  ShaderMatrix view, projection;
};
struct ScatterRenderContext {
  char renderer[0x1b70];
  DrawState state;
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct GraphicsContext;
struct GraphicsMethods {
  void *baseMethods[14];
  long (*Map)(GraphicsContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(GraphicsContext *, void *, unsigned);
  void (*PSSetConstantBuffers)(GraphicsContext *, unsigned, unsigned,
                               void *const *);
};
struct GraphicsContext {
  const GraphicsMethods *methods;
};
extern __declspec(thread) GraphicsContext *DAT_146a8cb18;
extern __declspec(thread) ScatterRenderContext *DAT_146a8cb20;
extern ScatterRenderContext *DAT_1461ddc68;
extern ScatterShaderLayout *DAT_146732e28;
extern void FUN_141d1ebb0();
extern ConstantGroup *FUN_141d09a70(ScatterRenderContext *,
                                    ScatterShaderLayout *, int);
static inline DrawState &drawState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static inline void setConstant(ConstantGroup &group, unsigned slot,
                               const ShaderVector &value) {
  unsigned char at = DAT_146732e28->offsets[slot];
  if (at != 0xff) {
    ShaderVector *out = reinterpret_cast<ShaderVector *>(group.data + at);
    out->x = value.x;
    out->y = value.y;
    out->z = value.z;
    out->w = value.w;
  }
}

extern ShaderMatrix *FUN_140189d30(ShaderMatrix *, const ShaderMatrix *,
                                   const ShaderMatrix *);
void BSImagespaceShaderVLSSliceInterp::SetupGeometry(BSRenderPass *pass) {
  ScatterShaderLayout *layout = DAT_146732e28;
  FUN_141d1ebb0();
  ConstantGroup &group = *FUN_141d09a70(DAT_146a8cb20, layout, 2);
  if (group.buffer) {
    MappedResource mapped;
    DAT_146a8cb18->methods->Map(DAT_146a8cb18, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }

  DrawState &camera = drawState();
  ScatterLight *light = this->light;
  __m128 position = _mm_sub_ps(light->position, camera.eye.simd);
  position.m128_f32[3] = 1.0f;
  ShaderMatrix transform;
  FUN_140189d30(&transform, &drawState().view, &drawState().projection);
  position = transform.transform(position);
  float inverseW = 1.0f / position.m128_f32[3];
  ShaderVector &coords = reinterpret_cast<ShaderVector &>(position);
  coords.x *= inverseW;
  coords.y *= inverseW;
  float x = coords.x, y = coords.y;
  unsigned char rangeSlot = DAT_146732e28->offsets[0];
  if (rangeSlot != 0xff) {
    float *out = group.data + rangeSlot;
    float end = light->rangeEnd, start = light->rangeStart;
    out[0] = (fabsf(x) > 1.0f || fabsf(y) > 1.0f) ? 0.0f : 1.0f;
    out[1] = start;
    out[2] = end;
  }
  ShaderVector location = {x, y, 512.0f, 128.0f};
  setConstant(group, 1, location);
  FUN_141d1ebb0();
  if (group.buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group.buffer, 0);
  FUN_141d1ebb0();
  DrawState &state = drawState();
  if (group.buffer != state.pixelConstants) {
    DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &group.buffer);
    state.pixelConstants = group.buffer;
  }
}
}   // namespace f4m_1428074a0
