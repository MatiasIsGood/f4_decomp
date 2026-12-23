// src/f4staging/f4blk_1400f0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1400fa2e0
namespace f4m_1400fa2e0 {
// src: PC_PDB_2019 0x1400fa2e0

class TESLandTexture {};

struct LandTextureCache {
    uint64_t unk00;
    TESLandTexture* tex; // +0x08
    int x; // +0x10
    int y; // +0x14
};

LandTextureCache* FUN_140100f60();

// src: PC_PDB_2019 0x1400fa2e0
class TESObjectLAND {
public:
    TESLandTexture* GetMainTexture(const NiPoint3& arPos);
};

// src: PC_PDB_2019 0x1400fa2e0
class TESObjectCELL {
public:
    TESObjectLAND* GetLand();
};

// src: PC_PDB_2019 0x1400fa2e0
class TES {
public:
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    TESLandTexture* GetLandTexture(const NiPoint3& arPos);
};

static int FloorFloat(float afVal)
{
    int i = static_cast<int>(afVal);
    float f = static_cast<float>(i);
    float res = (afVal - f < 0.0f) ? (f - 1.0f) : f;
    return static_cast<int>(res);
}

// src: PC_PDB_2019 0x1400fa2e0
TESLandTexture* TES::GetLandTexture(const NiPoint3& arPos)
{
    LandTextureCache* pCache = FUN_140100f60();
    int gridX = FloorFloat(arPos.x);
    int gridY = FloorFloat(arPos.y);
    int cacheX = gridX - (gridX % 128);
    int cacheY = gridY - (gridY % 128);
    if (cacheX == pCache->x && cacheY == pCache->y) {
        return pCache->tex;
    }
    TESObjectCELL* pCell = GetGridCellCell(gridX >> 12, gridY >> 12);
    if (!pCell) {
        return 0;
    }
    TESLandTexture* pTex = pCell->GetLand()->GetMainTexture(arPos);
    if (pTex) {
        pCache->tex = pTex;
        pCache->x = cacheX;
        pCache->y = cacheY;
    }
    return pTex;
}
}   // namespace f4m_1400fa2e0

// @f4 0x1400fa480
namespace f4m_1400fa480 {
extern const float DAT_142c56184;
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  void operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
  }
  void operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
  }
  void operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
  }
  float normalize() {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    float length = sqrtf(sum);
    if (length > 1e-6f) {
      *this *= 1.0f / length;
    } else {
      x = 0;
      y = 0;
      z = 0;
      length = 0;
    }
    return length;
  }
};
struct TerrainLand;
struct WorldSpace;
enum CellState {
  NotLoaded,
  Unloading,
  LoadingData,
  Loading,
  Loaded,
  Detaching,
  AttachQueued,
  Attaching,
  Attached
};
struct Cell {
  char formData[0x44];
  unsigned char state;
};
static unsigned getState(const Cell *c) { return c->state; }
struct CellGrid;
struct DataHandler;
extern unsigned DAT_1436d9b50;
extern DataHandler *DAT_1458cf080;
extern Cell **FUN_1401d2d00(CellGrid *, int, int);
extern Cell *FUN_140113480(DataHandler *, int, int, WorldSpace *, bool);
extern TerrainLand *FUN_1403b1530(Cell *);
extern bool FUN_1403a3930(TerrainLand *, const NiPoint3 &, float &);
struct World {
  char worldState[0x18];
  CellGrid *grid;
  char gridState[0x28];
  int centerX, centerY;
  char locationState[0x88];
  WorldSpace *worldSpace;
  static int coordinate(float value) {
    float n = float(int(value));
    return int(value - n < 0.0f ? n - 1.0f : n) >> 12;
  }
  Cell *cellAtGrid(int x, int y) const {
    unsigned size = DAT_1436d9b50;
    int ix = x + int(size / 2) - centerX;
    int iy = y + int(size / 2) - centerY;
    Cell *cell = 0;
    if (ix < int(size) && iy < int(size) && ix >= 0 && iy >= 0)
      cell = *FUN_1401d2d00(grid, ix, iy);
    if (!cell && worldSpace)
      cell =
          FUN_140113480(DAT_1458cf080, short(x), short(y), worldSpace, false);
    return cell;
  }
};
bool FUN_1400fa480(const World &world, const NiPoint3 &start,
                   const NiPoint3 &end, NiPoint3 &point, float stepSize) {
  NiPoint3 step = end - start;
  float length = step.normalize();
  point.x = start.x;
  point.y = start.y;
  point.z = start.z;
  int count = int(length / stepSize);
  step *= stepSize;
  float elevation;
  for (int i = 0; i < count; ++i) {
    int x = World::coordinate(point.x);
    int y = World::coordinate(point.y);
    elevation = DAT_142c56184;
    Cell *cell = world.cellAtGrid(x, y);
    if (!cell)
      return false;
    bool found = false;
    switch (getState(cell)) {
    case Loading:
    case Loaded:
    case Detaching:
    case AttachQueued:
    case Attaching:
    case Attached:
      found = FUN_1403a3930(FUN_1403b1530(cell), point, elevation);
      break;
    }
    if (!found)
      return false;
    if (elevation >= point.z) {
      point -= step;
      return true;
    }
    point += step;
  }
  point -= step;
  int x = World::coordinate(end.x);
  int y = World::coordinate(end.y);
  elevation = DAT_142c56184;
  Cell *cell = world.cellAtGrid(x, y);
  bool found = false;
  if (cell) {
    switch (getState(cell)) {
    case Loading:
    case Loaded:
    case Detaching:
    case AttachQueued:
    case Attaching:
    case Attached:
      found = FUN_1403a3930(FUN_1403b1530(cell), end, elevation);
      break;
    }
  }
  if (!found)
    return false;
  if (elevation >= end.z)
    return true;
  return false;
}
}   // namespace f4m_1400fa480
