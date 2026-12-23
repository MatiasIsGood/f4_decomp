// src/f4staging/f4blk_140c20000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <math.h>
#include <float.h>

// @f4 0x140c20420
namespace f4m_140c20420 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Global8D0898 {
    uint64_t pad00[0x1e0 / 8];
    uint32_t m1e0;
};

struct GlobalAA4388 {
    void** vtbl;
};

struct GlobalEB28 {
    void** vtbl;
};

struct MsgC20420 {
    float f00;
    uint32_t pad04;
    uint64_t pad08;
    uint64_t m10;
    uint32_t m18;
    uint32_t pad1c;
};

struct Target0C20420 {
    uint64_t pad00[5];
    uint32_t pad28;
    float m2c;           // +0x2c
    float m30;           // +0x30
    uint32_t pad34;
    uint32_t pad38[(0x1ac - 0x38) / 4];
    uint8_t m1ac[0x18];  // +0x1ac
    uint8_t m1c4;        // +0x1c4
    uint8_t pad1c5;
    uint16_t pad1c6;
    uint64_t pad1c8;
    uint8_t m1d0;        // +0x1d0
    uint8_t pad1d1;
    uint16_t pad1d2;
    BSSpinLock lock1d4;  // +0x1d4
    uint32_t pad1dc;
    uint8_t pad1e0;
    uint8_t m1e1;        // +0x1e1
    uint8_t m1e2;        // +0x1e2
};

extern "C" {
    void FUN_140c21580(Target0C20420* self);
    void FUN_140c20fb0(Target0C20420* self);
    void* FUN_14204bc10();
    bool FUN_142042160(Global8D0898* g, void* p);
    void FUN_141ba3be0(void* p, MsgC20420* msg);
    void FUN_140cf1220(void* p, uint32_t v);
    void* FUN_14204bd30();
    void FUN_14204fb60(void* p, uint32_t a, uint8_t b);
    void FUN_140c3f4b0(void* p);
    extern float DAT_143845a70;
    extern float DAT_143845a74;
    extern Global8D0898* DAT_1458d0898;
    extern GlobalAA4388* DAT_145aa4388;
    extern float DAT_145b5b6d4;
    extern float DAT_1458d08b4;
    extern GlobalEB28* DAT_1458ceb28;
    extern void* DAT_145a735c8;
    extern uint64_t DAT_145b5b6d8;
    extern uint64_t DAT_145a69550;
}

void match_140c20420(Target0C20420* self) {
    uint8_t flag;
    {
        LockGuard guard(&self->lock1d4);
        flag = self->m1d0;
    }
    if (flag) {
        if (!self->m1c4 || sqrtf(self->m2c * self->m2c + self->m30 * self->m30) == 0.0f) {
            if (!self->m1c4) {
                self->m2c = DAT_143845a70;
                self->m30 = DAT_143845a74;
            }
            FUN_140c21580(self);
            FUN_140c20fb0(self);
        }
        Global8D0898* g = DAT_1458d0898;
        if (g->m1e0 > 0 && !FUN_142042160(g, FUN_14204bc10())) {
            typedef void (*VFn4F8)(GlobalAA4388*, float);
            ((VFn4F8)DAT_145aa4388->vtbl[0x4f8 / 8])(DAT_145aa4388, DAT_145b5b6d4);
            MsgC20420 msg;
            msg.pad08 = 0;
            msg.m10 = 1;
            msg.m18 = 0;
            msg.f00 = DAT_1458d08b4;
            typedef void* (*VFn458)(GlobalAA4388*, uint8_t);
            void* p = ((VFn458)DAT_145aa4388->vtbl[0x458 / 8])(DAT_145aa4388, 1);
            if (p) {
                FUN_141ba3be0(p, &msg);
            }
            typedef void (*VFn18)(GlobalEB28*);
            ((VFn18)DAT_1458ceb28->vtbl[0x18 / 8])(DAT_1458ceb28);
        }
    } else {
        if (self->m1e1) {
            FUN_140cf1220(DAT_145a735c8, 1);
            DAT_145a69550 = DAT_145b5b6d8;
            self->m1e1 = 0;
        }
    }
    if (self->m1e2) {
        FUN_14204fb60(FUN_14204bd30(), 3, 1);
        self->m1e2 = 0;
    }
    FUN_140c3f4b0(self->m1ac);
}
}   // namespace f4m_140c20420

// @f4 0x140c20fb0
namespace f4m_140c20fb0 {
struct StickPoint {
  float x, y;

  StickPoint(float horizontal, float vertical) : x(horizontal), y(vertical) {}
  StickPoint(const StickPoint &p) : x(p.x), y(p.y) {}
  StickPoint &operator*=(float factor) {
    x *= factor;
    y *= factor;
    return *this;
  }
  static float length(const float &horizontal, const float &vertical) {
    return sqrtf(horizontal * horizontal + vertical * vertical);
  }
  float length() const { return length(x, y); }
  static float magnitude(float x, float y) { return sqrtf(x * x + y * y); }
};

inline StickPoint unitDirection(const StickPoint &p) {
  const float &horizontal = p.x;
  const float &vertical = p.y;
  StickPoint d(horizontal, vertical);
  float scale = 1.0f / StickPoint::magnitude(horizontal, vertical);
  d *= scale;
  return d;
}

struct StickInput {
  char inputState[0x24];
  StickPoint axis;
};

struct AnimationGraphHolder {};
struct PlayerReference {
  char referenceState[0x48];
  AnimationGraphHolder graph;
};
struct ParameterName {
  const char *value;
};
extern PlayerReference *DAT_145aa4388;
extern ParameterName DAT_145a695a8, DAT_145a695b0, DAT_145a695b8, DAT_145a695c0,
    DAT_145a695c8, DAT_145a695d0;
extern float DAT_143730fe8;
void FUN_14081d410(AnimationGraphHolder *, const ParameterName &, float);

// Publishes the Pip-Boy input axes and heading to the player animation graph.
void FUN_140c20fb0(StickInput *input) {
  StickPoint &axis = input->axis;
  if (StickPoint::magnitude(axis.x, axis.y) < 0.01 || _isnan(axis.x) ||
      _isnan(axis.y)) {
    axis.x = axis.y = 0.0f;
  } else {
    float length = axis.length();
    if (length > 1.0f) {
      float scale = 1.0f / length;
      axis.x *= scale;
      axis.y *= scale;
    }
  }

  FUN_14081d410(&DAT_145aa4388->graph, DAT_145a695a8, axis.length());
  FUN_14081d410(&DAT_145aa4388->graph, DAT_145a695b0, (axis.x - -1.0f) * 0.5f);
  FUN_14081d410(&DAT_145aa4388->graph, DAT_145a695b8, (axis.y - -1.0f) * 0.5f);
  FUN_14081d410(&DAT_145aa4388->graph, DAT_145a695c0, DAT_143730fe8 * axis.x);
  FUN_14081d410(&DAT_145aa4388->graph, DAT_145a695c8, DAT_143730fe8 * axis.y);

  float angle;
  if (StickPoint(axis.x, axis.y).length() == 0.0f) {
    FUN_14081d410(&DAT_145aa4388->graph, DAT_145a695d0, 0.0f);
  } else {
    StickPoint direction = unitDirection(axis);
    angle =
        (atan2f(direction.x, direction.y) - -3.14159274f) * 0.159154937f + 0.5f;
    if (angle > 1.0f)
      angle = fmodf(angle, 1.0f);
    else if (angle < 0.0f)
      angle = fmodf(angle, 1.0f) + 1.0f;
    FUN_14081d410(&DAT_145aa4388->graph, DAT_145a695d0, angle);
  }
}
}   // namespace f4m_140c20fb0
