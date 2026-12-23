// src/f4staging/f4blk_1421d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421dc090
namespace f4m_1421dc090 {
namespace Scaleform {
namespace Render {
struct ToleranceParams;
class TransformerBase;
class TessBase {
public:
  virtual ~TessBase();
  virtual void Clear() = 0;
  virtual float GetLastX() const = 0;
  virtual float GetLastY() const = 0;
  virtual void AddVertex(float, float) = 0;
  virtual void ClosePath() = 0;
  virtual void FinalizePath(unsigned, unsigned, bool, bool) = 0;
};
struct StrokeSorter {
  struct VertexType {
    float x, y, Dist;
    unsigned char segType;
    bool snapX, snapY;
  };
  struct PathType {
    unsigned start, numVer;
  };
  template <class T> struct Pages {
    void *pHeap;
    unsigned long long size, numPages, maxPages;
    T **pages;
    const T &operator[](unsigned long long i) const {
      return pages[i >> 4][i & 15];
    }
  };
  char sourceAndSortedPaths[120];
  Pages<VertexType> OutVertices;
  Pages<PathType> OutPaths;
  const VertexType &GetVertex(unsigned path, unsigned index) const {
    const PathType &p = OutPaths[path];
    unsigned n = p.numVer & 0xfffffff;
    if (index >= n)
      index -= n;
    return OutVertices[p.start + index];
  }
};
struct MeshGenerator {
  char tessellationState[0x660];
  StrokeSorter mStrokeSorter;
};
void TessellateCubicCurve(TessBase *, const ToleranceParams &, float, float,
                          float, float, float, float);
void TessellateQuadCurve(TessBase *, const ToleranceParams *, float, float,
                         float, float);
class ShapeMeshProvider {
  void addToStrokeSorter(MeshGenerator *, const ToleranceParams &,
                         const TransformerBase *, unsigned, unsigned, float,
                         float);
  void addStroke(MeshGenerator *, TessBase *, const ToleranceParams &,
                 const TransformerBase *, unsigned, unsigned, float, float);
};
// src: PC_PDB_2019 0x1421dc090
void ShapeMeshProvider::addStroke(MeshGenerator *gen, TessBase *stroker,
                                  const ToleranceParams &param,
                                  const TransformerBase *tr, unsigned startPos,
                                  unsigned strokeStyleIdx, float snapOffset,
                                  float morphRatio) {
  addToStrokeSorter(gen, param, tr, startPos, strokeStyleIdx, snapOffset,
                    morphRatio);
  stroker->Clear();
  StrokeSorter &sorter = gen->mStrokeSorter;
  for (unsigned i = 0; i < unsigned(sorter.OutPaths.size); ++i) {
    unsigned n = sorter.OutPaths[i].numVer & 0xfffffff;
    for (unsigned j = 0; j < n;) {
      const StrokeSorter::VertexType &v = sorter.GetVertex(i, j++);
      switch (v.segType) {
      case 1:
        stroker->AddVertex(v.x, v.y);
        break;
      case 2: {
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateQuadCurve(stroker, &param, v.x, v.y, end.x, end.y);
        break;
      }
      case 3: {
        const StrokeSorter::VertexType &control = sorter.GetVertex(i, j++);
        const StrokeSorter::VertexType &end = sorter.GetVertex(i, j++);
        TessellateCubicCurve(stroker, param, v.x, v.y, control.x, control.y,
                             end.x, end.y);
        break;
      }
      }
    }
    stroker->FinalizePath(0, 0, false, false);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421dc090
