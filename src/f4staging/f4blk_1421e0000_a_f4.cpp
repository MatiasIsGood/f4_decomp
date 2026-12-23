// src/f4staging/f4blk_1421e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1421ea520
namespace f4m_1421ea520 {
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4 {
public:
  __declspec(align(16)) T M[3][4];
  Matrix3x4() {
    memset(M, 0, sizeof(M));
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
  }
  static Matrix3x4 Translation(T x, T y, T z) {
    Matrix3x4 tr;
    tr.M[0][3] = x;
    tr.M[1][3] = y;
    tr.M[2][3] = z;
    return tr;
  }
  static Matrix3x4 Scaling(T x, T y, T z) {
    Matrix3x4 scale;
    scale.M[0][0] = x;
    scale.M[1][1] = y;
    scale.M[2][2] = z;
    return scale;
  }
  Matrix3x4(const Matrix3x4 &a, const Matrix3x4 &b) { MultiplyMatrix(a, b); }
  Matrix3x4 &operator=(const Matrix3x4 &other) {
    memcpy(&M[0][0], &other.M[0][0], sizeof(T));
    memcpy(&M[0][1], &other.M[0][1], sizeof(T));
    memcpy(&M[0][2], &other.M[0][2], sizeof(T));
    memcpy(&M[0][3], &other.M[0][3], sizeof(T));
    memcpy(&M[1][0], &other.M[1][0], sizeof(T));
    memcpy(&M[1][1], &other.M[1][1], sizeof(T));
    memcpy(&M[1][2], &other.M[1][2], sizeof(T));
    memcpy(&M[1][3], &other.M[1][3], sizeof(T));
    memcpy(&M[2][0], &other.M[2][0], sizeof(T));
    memcpy(&M[2][1], &other.M[2][1], sizeof(T));
    memcpy(&M[2][2], &other.M[2][2], sizeof(T));
    memcpy(&M[2][3], &other.M[2][3], sizeof(T));
    return *this;
  }

  void MultiplyMatrix(const Matrix3x4 &, const Matrix3x4 &);
};
typedef Matrix3x4<float> Matrix3F;
struct NodeData {
  char state[10];
  unsigned short Flags;
  bool Is3D() const { return (Flags >> 9) & 1; }
  bool HasViewMatrix3D() const { return (Flags >> 11) & 1; }
};
struct SnapshotPage {
  char pageLinks[40];
  NodeData *pData[72];
};
struct EntryPage;
class TreeNode {
public:
  char entryState[56];
  void SetViewMatrix3D(const Matrix3F &);
  const NodeData *GetReadOnlyData() const;
};
struct EntryPage {
  char links[32];
  SnapshotPage *pCurrent;
  char state[16];
  TreeNode Entries[72];
};
inline const NodeData *TreeNode::GetReadOnlyData() const {
  const EntryPage *page = reinterpret_cast<const EntryPage *>(
      reinterpret_cast<size_t>(this) & ~size_t(4095));
  return page->pCurrent->pData[static_cast<unsigned>(this - page->Entries)];
}
} // namespace Render
class MemoryHeap {
public:
  struct Methods {
    void *preceding[14];
    void *(*AllocAutoHeap)(MemoryHeap *, const void *, size_t,
                           const unsigned *);
  } *methods;
};
extern MemoryHeap *DAT_146577eb0;
namespace GFx {
using Render::Matrix3F;
using Render::TreeNode;
class DisplayObjectBase;
struct MovieImpl {
  char movieState[88];
  struct LevelInfo {
    unsigned level;
    DisplayObjectBase *pSprite;
  } *MovieLevels;
  char levelStorage[40];
  TreeNode *pRenderRoot;
  void *hDisplayRoot;
  TreeNode *pTopMostRoot;
  struct {
    unsigned flags[4];
    int Width, Height;
    char viewSettings[56];
  } mViewport;
  struct Rect {
    float x1, y1, x2, y2;
    float Width() const { return x2 - x1; }
    float Height() const { return y2 - y1; }
  } VisibleFrameRect;
  float GetViewScaleX() const {
    return float(mViewport.Width) / VisibleFrameRect.Width();
  }
  float GetViewScaleY() const {
    return float(mViewport.Height) / VisibleFrameRect.Height();
  }
};
struct ASMovieRootBase {
  char rootState[16];
  MovieImpl *pMovieImpl;
};
class DisplayObjectBase {
public:
  struct PerspectiveDataType {
    double FieldOfView, FocalLength;
    float ProjectionCenter[2];
    Matrix3F ViewMatrix3D;
    PerspectiveDataType();
  };
  virtual void SetViewMatrix3D(const Matrix3F &);
  char refState[24];
  ASMovieRootBase *pASRoot;
  unsigned Id, Depth, CreateFrame;
  DisplayObjectBase *pParent;
  float LastHitTestX, LastHitTestY;
  TreeNode *pRenNode;
  void *pGeomData;
  PerspectiveDataType *pPerspectiveData;
  TreeNode *GetRenderNode() const;
};

// src: PC_PDB_2019 0x1421ea520
void DisplayObjectBase::SetViewMatrix3D(const Matrix3F &m) {
  bool hasView = pRenNode && pRenNode->GetReadOnlyData()->HasViewMatrix3D();
  if (pParent && pParent->pRenNode &&
      pParent->pRenNode->GetReadOnlyData()->Is3D() &&
      !pParent->pPerspectiveData && !hasView)
    return;
  if (!pPerspectiveData) {
    unsigned stat = 322;
    void *memory = DAT_146577eb0->methods->AllocAutoHeap(
        DAT_146577eb0, this, sizeof(PerspectiveDataType), &stat);
    pPerspectiveData = memory ? new (memory) PerspectiveDataType : 0;
  }
  pPerspectiveData->ViewMatrix3D = m;
  MovieImpl *movie = pASRoot->pMovieImpl;

  Matrix3F viewportInv(Matrix3F::Translation(movie->VisibleFrameRect.x1,
                                             movie->VisibleFrameRect.y1, 0.0f),
                       Matrix3F::Scaling(1.0f / movie->GetViewScaleX(),
                                         1.0f / movie->GetViewScaleY(), 1.0f));
  Matrix3F view(m, viewportInv);
  GetRenderNode()->SetViewMatrix3D(view);
  if (movie->MovieLevels[0].pSprite == this) {
    movie->pRenderRoot->SetViewMatrix3D(view);
    movie->pTopMostRoot->SetViewMatrix3D(view);
  }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421ea520
