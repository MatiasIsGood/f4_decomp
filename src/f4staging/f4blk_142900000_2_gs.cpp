// src/f4staging/f4blk_142900000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142902da0
namespace f4m_142902da0 {
// Private stand-in (no shared Umbra header): 12-byte vec3, zero-initialized (the listing zeroes the corner array).
struct UmbraVec3 {
  float x, y, z;
  UmbraVec3() : x(0.0f), y(0.0f), z(0.0f) {}
  UmbraVec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
struct UmbraAABB {
  UmbraVec3 mn;
  UmbraVec3 mx;
};
extern void UmbraAABBGetFaceCorners(const UmbraAABB *aabb, int face, UmbraVec3 *corners);

class Vector4;
class DebugRenderer {
public:
  virtual ~DebugRenderer();
  virtual void addLine(const UmbraVec3 &, const UmbraVec3 &, const Vector4 &) = 0;
  virtual void method2();
  virtual void method3();
};
struct QueryState {
  char queryState[0x40];
  DebugRenderer *renderer; // 0x40
};
struct QueryContext {
  QueryState *state;
};

// Loop step and limit are file-scope constants in the image (hoisted into xmm10/xmm11 in the listing).
extern const float DAT_142c5442c; // 0.01f step
extern const float DAT_142c48d60; // 1.0f limit

static inline UmbraVec3 operator-(const UmbraVec3 &a, const UmbraVec3 &b) { return UmbraVec3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline UmbraVec3 operator*(const UmbraVec3 &a, float t) { return UmbraVec3(a.x * t, a.y * t, a.z * t); }
static inline UmbraVec3 operator+(const UmbraVec3 &a, const UmbraVec3 &b) { return UmbraVec3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline UmbraVec3 Lerp(const UmbraVec3 &a, const UmbraVec3 &b, float t) { return (b - a) * t + a; }

// No PDB entry: Umbra debug wireframe box. Signature from the listing: rcx=context (state->renderer at +0x40),
// rdx/r8 = min/max vec3, r9 = color passed through to addLine, stack bool = wireframe flag (else renderer slot 3).
void FUN_142902da0(QueryContext *self, const UmbraVec3 &mn, const UmbraVec3 &mx, const Vector4 &color, bool wireframe) {
  DebugRenderer *renderer = self->state->renderer;
  if (renderer) {
    if (wireframe) {
      UmbraAABB box;
      box.mn = mn;
      box.mx = mx;
      UmbraVec3 c[4];
      // Step and limit are read once before the face loop (xmm10/xmm11 in the listing).
      const float step = DAT_142c5442c;
      const float limit = DAT_142c48d60;
      for (int face = 0; face < 6; ++face) {
        UmbraAABBGetFaceCorners(&box, face, c);
        renderer->addLine(c[0], c[1], color);
        renderer->addLine(c[1], c[2], color);
        renderer->addLine(c[2], c[3], color);
        renderer->addLine(c[3], c[0], color);
        // do-while: the listing enters the loop without testing t <= limit first.
        float t = 0.0f;
        do {
          UmbraVec3 from = Lerp(c[0], c[1], t);
          UmbraVec3 to = Lerp(c[0], c[3], t);
          renderer->addLine(from, to, color);
          t += step;
        } while (t <= limit);
        t = 0.0f;
        do {
          UmbraVec3 from = Lerp(c[1], c[2], t);
          UmbraVec3 to = Lerp(c[3], c[2], t);
          renderer->addLine(from, to, color);
          t += step;
        } while (t <= limit);
      }
    } else {
      renderer->method3();
    }
  }
}
}   // namespace f4m_142902da0
