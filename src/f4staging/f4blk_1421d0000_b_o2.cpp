// src/f4staging/f4blk_1421d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421dbe30
namespace f4m_1421dbe30 {
namespace Scaleform {
namespace Render {
struct ToleranceParams;
class TransformerBase;
class TessBase {
public:
  virtual ~TessBase();
  virtual void Clear();
  virtual float GetLastX() const;
  virtual float GetLastY() const;
  virtual void AddVertex(float, float);
  virtual void ClosePath();
  virtual void FinalizePath(unsigned, unsigned, bool, bool);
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
class Stroker : public TessBase { public: void GenerateStroke(TessBase*); };
struct MeshGenerator {
  char generatorState[0xa0];
  TessBase tess;
  char tessellationState[0x560];
  Stroker stroker;
  char strokeState[0x50];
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
  void addStroke(MeshGenerator *, const ToleranceParams &,
                 const TransformerBase *, unsigned, unsigned, float, float);
};
// src: PC_PDB_2019 0x1421dbe30
void ShapeMeshProvider::addStroke(MeshGenerator *gen,
                                  const ToleranceParams &param,
                                  const TransformerBase *tr, unsigned startPos,
                                  unsigned strokeStyleIdx, float snapOffset,
                                  float morphRatio) {
  addToStrokeSorter(gen, param, tr, startPos, strokeStyleIdx, snapOffset,
                    morphRatio);
  Stroker *stroker = &gen->stroker;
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
    stroker->GenerateStroke(&gen->tess);
  }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421dbe30
