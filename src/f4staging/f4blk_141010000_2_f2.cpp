// src/f4staging/f4blk_141010000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <intrin.h>

// @f4 0x141012220
namespace f4m_141012220 {
struct Shape
{
    uint8_t unknown000[0x18];
    float innerRadius;
    float outerRadius;
    uint8_t unknown020[0x2c];
    float centerX;
    float centerY;
    float centerZ;
};

struct Object
{
    uint8_t unknown000[0x8];
    Shape* shape;
};

struct Point
{
    uint8_t unknown000[0x10];
    float x;
    float y;
    float z;
};

float FUN_141012220(Object* object, const Point& point)
{
    Shape* shape = object->shape;
    float dx = point.x - shape->centerX;
    float dy = point.y - shape->centerY;
    float dz = point.z - shape->centerZ;
    float distanceSquared = dx * dx + dy * dy + dz * dz;
    float innerRadius = shape->innerRadius;
    if (distanceSquared < innerRadius * innerRadius)
        return innerRadius - sqrtf(distanceSquared);
    float outerRadius = shape->outerRadius;
    if (distanceSquared > outerRadius * outerRadius)
        return sqrtf(distanceSquared) - outerRadius;
    return 0.0f;
}
}   // namespace f4m_141012220

// @f4 0x141012930
namespace f4m_141012930 {
typedef int64_t code_t(...);

extern float DAT_142c4b1f4;

uint64_t FUN_140023740(uint64_t, uint64_t);
uint32_t FUN_140ffa0d0(int64_t a1, int32_t a2, uint32_t a3);
void FUN_141010fa0(int64_t);

void FUN_141012930(int64_t a1,int64_t a2)
{
  uint32_t i2;
  uint32_t h10;
  int64_t l3;
  int64_t s18[2];
  float animValue;

  h10 = *(uint32_t *)(a2 + 0x10);
  s18[0] = 0;
  FUN_140023740((uint64_t)&h10, (uint64_t)s18);
  l3 = s18[0];
  if (s18[0] != 0) {
    if (DAT_142c4b1f4 == *(float *)(a1 + 0x30)) {
      FUN_141010fa0(l3);
    }
    else if (DAT_142c4b1f4 == *(float *)(a1 + 0x38)) {
      animValue = 0.0f;
      FUN_140ffa0d0(l3, 0x18, *(uint32_t *)&animValue);
    }
    int64_t *sub90 = (int64_t *)(l3 + 0x20);
    i2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
    if ((i2 - 1U & 0x3ff) != 0) {
      return;
    }
    (**(code_t **)(*sub90 + 8))(sub90);
  }
}
}   // namespace f4m_141012930
