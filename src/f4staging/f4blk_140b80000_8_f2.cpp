// src/f4staging/f4blk_140b80000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b88720
namespace f4m_140b88720 {
struct Point3 {
  float x, y, z;
  Point3() {}
  Point3(float a, float b, float c) : x(a), y(b), z(c) {}
  Point3(const Point3 &b) : x(b.x), y(b.y), z(b.z) {}
  Point3 &operator=(const Point3 &b) {
    x = b.x;
    y = b.y;
    z = b.z;
    return *this;
  }
  Point3 operator+(const Point3 &b) const {
    return Point3(x + b.x, y + b.y, z + b.z);
  }
  Point3 operator*(float s) const { return Point3(x * s, y * s, z * s); }
  bool operator==(const Point3 &b) const {
    return x == b.x && y == b.y && z == b.z;
  }
};
struct Frustum {
  float left, right, top, bottom, nearPlane, farPlane;
  bool orthographic;
};
struct Camera {
  char cameraState[0x80];
  __declspec(align(16)) Point3 up, right, position;
  char projectionState[0xb4];
  Frustum frustum;
};
struct CameraNode {
  virtual ~CameraNode();
  virtual void destroy();
  long references;
  void release() {
    if (!_InterlockedDecrement(&references))
      destroy();
  }
  char transformState[0x54];
  Point3 translation;
};
struct CameraController {
  virtual ~CameraController();
  virtual void update();
  virtual void reset();
  virtual void initialize();
  char controllerState[0x50];
};
struct Viewport {
  char viewState[0x1a0];
  CameraController controller;
  Camera *camera;
};
extern Viewport *DAT_145a67eb0;
extern BSSpinLock DAT_145a67ee8;
extern const Point3 DAT_145c08da0;
extern void FUN_1400244d0(BSSpinLock *, const char *);
extern bool FUN_14082e7c0(CameraController *, CameraNode **);

void FUN_140b88720(Point3 &topLeft, Point3 &topRight, Point3 &bottomLeft) {
  if (DAT_145a67eb0) {
    FUN_1400244d0(&DAT_145a67ee8, 0);
    CameraNode *node = 0;
    if (FUN_14082e7c0(&DAT_145a67eb0->controller, &node)) {
      if (DAT_145c08da0 == node->translation)
        DAT_145a67eb0->controller.initialize();
      Camera *camera = DAT_145a67eb0->camera;
      Frustum f = camera->frustum;
      Point3 right = camera->right;
      Point3 pos = camera->position;
      Point3 up = camera->up;
      topLeft = pos + right * f.left + up * f.top;
      topRight = pos + right * f.right + up * f.top;
      bottomLeft = pos + right * f.left + up * f.bottom;
    }
    if (node)
      node->release();
    long count = DAT_145a67ee8.lockCount;
    long *counter = (long*)&DAT_145a67ee8.lockCount;
    if (count - 1 == 0) {
      DAT_145a67ee8.owningThread = 0;
      _mm_mfence();
      _InterlockedCompareExchange(counter, 0, count);
    } else {
      _InterlockedDecrement(counter);
    }
  }
}
}   // namespace f4m_140b88720
