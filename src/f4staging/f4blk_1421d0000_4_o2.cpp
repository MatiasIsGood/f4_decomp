// src/f4staging/f4blk_1421d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1421d43d0
namespace f4m_1421d43d0 {
namespace Scaleform {
namespace Render {
class ShapeDataInterface;
struct ShapePosInfo;
class TransformerBase;
struct ToleranceParams;
class VertexPath {
public:
  virtual ~VertexPath();
  virtual void Clear();
  virtual float GetLastX() const;
  virtual float GetLastY() const;
  virtual void AddVertex(float, float);
};
struct StrokeSorter {
  struct PathType {
    unsigned start, numVer;
    unsigned count() const { return numVer & 0x0fffffff; }
  };
  struct VertexType {
    float x, y, Dist;
    unsigned char segType, snapX, snapY;
  };
  template <class T> struct Paged {
    void *pHeap;
    size_t Size, NumPages, MaxPages;
    T **Pages;
    const T &operator[](size_t i) const { return Pages[i >> 4][i & 15]; }
  };
  char sourcePathsAndSortOrder[120];
  Paged<VertexType> OutVertices;
  Paged<PathType> OutPaths;
  void *LastVertex;
  const VertexType &vertex(unsigned p, unsigned i) const {
    const PathType &path = OutPaths[p];
    unsigned n = path.count();
    if (i >= n)
      i -= n;
    return OutVertices[path.start + i];
  }
};
struct StrokeGenerator {
  char heapsAndStroker[168];
  StrokeSorter mStrokeSorter;
  VertexPath mPath;
};
extern int FUN_1421d0b40(const ShapeDataInterface &, ShapePosInfo *, unsigned,
                         const TransformerBase &, StrokeGenerator *);
extern void FUN_1423956d0(VertexPath *, const ToleranceParams &, float, float,
                          float, float);
extern void FUN_142394ef0(VertexPath *, const ToleranceParams &, float, float,
                          float, float, float, float);
extern bool FUN_142397690(const VertexPath &, float, float, float);
template <class T>
bool HitTestRoundJoinStroke(const ShapeDataInterface &, ShapePosInfo *,
                            unsigned, const T &, float, float, float,
                            StrokeGenerator *, const ToleranceParams &);
// src: PC_PDB_2019 0x1421d43d0
template <>
bool HitTestRoundJoinStroke<TransformerBase>(
    const ShapeDataInterface &shape, ShapePosInfo *pos, unsigned strokeStyleIdx,
    const TransformerBase &trans, float scaledWidth, float x, float y,
    StrokeGenerator *gen, const ToleranceParams &tol) {
  FUN_1421d0b40(shape, pos, strokeStyleIdx, trans, gen);
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned p = 0; p < (unsigned)sorter.OutPaths.Size; ++p) {
    unsigned count = sorter.OutPaths[p].count();
    gen->mPath.Clear();
    for (unsigned i = 0; i < count;) {
      const StrokeSorter::VertexType &v = sorter.vertex(p, i++);
      if (v.segType >= 2) {
        if (v.segType == 2) {
          const StrokeSorter::VertexType &end = sorter.vertex(p, i++);
          FUN_1423956d0(&gen->mPath, tol, v.x, v.y, end.x, end.y);
        }
      } else
        gen->mPath.AddVertex(v.x, v.y);
      if (v.segType == 3) {
        const StrokeSorter::VertexType &c = sorter.vertex(p, i++);
        const StrokeSorter::VertexType &end = sorter.vertex(p, i++);
        FUN_142394ef0(&gen->mPath, tol, v.x, v.y, c.x, c.y, end.x, end.y);
      }
    }
    if (FUN_142397690(gen->mPath, scaledWidth, x, y))
      return true;
  }
  return false;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d43d0

// @f4 0x1421d4ec0
namespace f4m_1421d4ec0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421d4ec0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421d4ec0

// @f4 0x1421d4f10
namespace f4m_1421d4f10 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421d4f10(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421d4f10

// @f4 0x1421d4f60
namespace f4m_1421d4f60 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421d4f60(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421d4f60

// @f4 0x1421d4fa0
namespace f4m_1421d4fa0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421d4fa0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421d4fa0
