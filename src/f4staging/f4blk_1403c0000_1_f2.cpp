// src/f4staging/f4blk_1403c0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <string.h>

// @f4 0x1403c10f0
namespace f4m_1403c10f0 {
struct Point2 {
  float x, y;
  Point2(float a, float b) : x(a), y(b) {}
};
struct TESWorldSpace;
struct TESObjectCELL {
  char formAndCellState[0x40];
  unsigned short cellFlags;
  char cellData[0x86];
  TESWorldSpace *worldSpace;
};
extern unsigned DAT_1459d6de4;
extern NiPoint3 DAT_1459d6dd8;
extern float DAT_1436e9b28;
extern void FUN_140d56e80(NiPoint3 &position);
extern void FUN_1403c13f0(TESObjectCELL *cell, const NiPoint3 &position);
extern TESObjectCELL *FUN_140066950(TESWorldSpace *world, unsigned key);

extern const float DAT_142c48d60;
static int cellCoordinate(float position) {
  float base = static_cast<float>(static_cast<int>(position));
  if (position - base < 0.0f)
    base -= DAT_142c48d60;
  return static_cast<int>(base) >> 12;
}

static unsigned cellKey(int x, unsigned short y) { return (x << 16) | y; }
void FUN_1403c10f0(const NiPoint3 &position, TESObjectCELL *cell) {
  if (!(DAT_1459d6de4 & 1)) {
    DAT_1459d6de4 |= 1;
    DAT_1459d6dd8.x = FLT_MAX;
    DAT_1459d6dd8.y = FLT_MAX;
    DAT_1459d6dd8.z = FLT_MAX;
  }
  NiPoint3 point = position;
  FUN_140d56e80(point);
  if (point.x == DAT_1459d6dd8.x && point.y == DAT_1459d6dd8.y &&
      point.z == DAT_1459d6dd8.z)
    return;
  DAT_1459d6dd8 = point;
  if (!cell)
    return;
  if (!(cell->cellFlags & 1)) {
    TESObjectCELL *cells[4];
    memset(cells, 0, sizeof(cells));
    cells[0] = cell;
    TESWorldSpace *world = cell->worldSpace;
    if (world) {
      const int column = cellCoordinate(point.x);
      const int row = cellCoordinate(point.y);
      const int x = static_cast<short>(column);
      const int y = static_cast<short>(row);
      Point2 lower(static_cast<float>(x * 4096), static_cast<float>(y * 4096));
      Point2 upper(lower.x + 4096.0f, lower.y + 4096.0f);
      short dx = 0, dy = 0;
      if (point.x - DAT_1436e9b28 <= lower.x)
        dx = -1;
      else if (point.x + DAT_1436e9b28 >= upper.x)
        dx = 1;
      if (point.y - DAT_1436e9b28 <= lower.y)
        dy = -1;
      else if (point.y + DAT_1436e9b28 >= upper.y)
        dy = 1;
      int count = 1;
      if (dx)
        cells[count++] = FUN_140066950(
            world, cellKey(x + dx, static_cast<unsigned short>(row)));
      if (dy)
        cells[count++] = FUN_140066950(
            world, cellKey(x, static_cast<unsigned short>(y + dy)));
      if (dx && dy)
        cells[count++] = FUN_140066950(
            world, cellKey(x + dx, static_cast<unsigned short>(y + dy)));
    }
    for (int i = 0; i < 4 && cells[i]; ++i)
      FUN_1403c13f0(cells[i], point);
  } else {
    FUN_1403c13f0(cell, point);
  }
}
}   // namespace f4m_1403c10f0
