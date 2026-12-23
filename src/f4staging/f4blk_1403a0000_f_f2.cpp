// src/f4staging/f4blk_1403a0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x1403afb80
namespace f4m_1403afb80 {
struct CellBounds {
  NiPoint3 lo, hi;
  bool intersects(const CellBounds &b) const {
    if (lo.x > b.hi.x || hi.x < b.lo.x)
      return false;
    if (lo.y > b.hi.y || hi.y < b.lo.y)
      return false;
    return !(lo.z > b.hi.z || hi.z < b.lo.z);
  }
};
struct TESObjectCELL {
  char formState[0x40];
  unsigned char flags;
  char cellState[3];
  unsigned char state;
};
struct TESWorldSpace;
struct CellList;
struct TES;
extern TES *DAT_145aa4288;
extern TESObjectCELL *FUN_1400f5320(TES *);
extern TESObjectCELL **FUN_1403dd2e0(CellList *);
extern TESWorldSpace *FUN_140008880(TESObjectCELL *);
extern TESObjectCELL *FUN_140066950(TESWorldSpace *, unsigned);
extern const float DAT_142c48d60;
extern const float DAT_142c5bf78;
static int cellCoordinate(float world) {
  float base = static_cast<float>(static_cast<int>(world));
  if (world - base < 0)
    base -= DAT_142c48d60;
  return static_cast<int>(base) >> 12;
}
static void append(CellList *output, TESObjectCELL *cell) {
  TESObjectCELL **slot = FUN_1403dd2e0(output);
  if (slot)
    *slot = cell;
}
static void cellBounds(CellBounds &result, int x, int y) {
  float left = static_cast<float>(x * 4096),
        bottom = static_cast<float>(y * 4096);
  CellBounds cell = {{left, bottom, -FLT_MAX},
                     {left + DAT_142c5bf78, bottom + DAT_142c5bf78, FLT_MAX}};
  result = cell;
}
void FUN_1403afb80(const NiPoint3 &minimum, const NiPoint3 &maximum,
                   CellList *output) {
  TESObjectCELL *current = FUN_1400f5320(DAT_145aa4288);
  if (!current)
    return;
  CellBounds query = {minimum, maximum};
  const NiPoint3 &lo = query.lo, &hi = query.hi;
  if (current->flags & 1) {
    append(output, current);
  } else {
    float mx = (hi.x + lo.x) * 0.5f, my = (hi.y + lo.y) * 0.5f;
    short cx = static_cast<short>(cellCoordinate(mx));
    short cy = static_cast<short>(cellCoordinate(my));
    float dx = hi.x - lo.x, dy = hi.y - lo.y;
    short radius = static_cast<short>(
        static_cast<int>(ceilf(sqrtf(dy * dy + dx * dx) / 4096.f)));
    for (short x = cx - radius; x <= cx + radius; ++x) {
      for (short y = cy - radius; y <= cy + radius; ++y) {
        TESWorldSpace *world = FUN_140008880(current);
        TESObjectCELL *cell =
            FUN_140066950(world, (static_cast<unsigned>(x) << 16) |
                                     static_cast<unsigned short>(y));
        if (cell && cell->state == 8) {
          CellBounds bounds = {{0, 0, 0}, {0, 0, 0}};
          cellBounds(bounds, x, y);
          if (query.intersects(bounds))
            append(output, cell);
        }
      }
    }
  }
}
}   // namespace f4m_1403afb80
