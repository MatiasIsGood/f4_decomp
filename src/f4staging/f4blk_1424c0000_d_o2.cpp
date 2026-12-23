// src/f4staging/f4blk_1424c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1424cd0e0
namespace f4m_1424cd0e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned int m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x1c];
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x1c8];
    int m1c8; // +0x1c8
    int m1cc; // +0x1cc
    int m1d0; // +0x1d0
    uint8_t pad1d4[0x114];
    Object3* m2e8; // +0x2e8
    uint8_t pad2f0[0x8];
    Object4* m2f8; // +0x2f8
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1(void*);
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void* FUN_141b0f450(void*, void*);
Object* FUN_141b13f70(void*, int, int);

void FUN_1424cd0e0(Object2* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = FUN_141b0e470(DAT_1438cc980);
    Object* result3 = (Object*)(FUN_141b13f70(result2, 0x40, 0x40 - 0x38));
    Object* value4;
    if (result3 != 0)
    {
        result3->m0 = 0xffffffff;
        result3->m4 = DAT_145c08da0;
        result3->m8 = DAT_145c08da4;
        (&result3->mc)[0] = DAT_145c08da8;
        result3->m10 = 0;
        result3->m30 = 0x3f800000;
        result3->m38 = 0;
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    apArg1->m2e8 = (Object3*)value4;
    value4->m0 = 2;
    Object3* value5 = apArg1->m2e8;
    apArg1->m2e8->m4 = apArg1->m1c8;
    value5->m8 = apArg1->m1cc;
    value5->mc = apArg1->m1d0;
    apArg1->m2e8->m10 = 0;
    if (apArg1->m2f8 != 0)
    {
        apArg1->m2f8->vf1(&apArg1->m2e8->m4); return;
    }
}
}   // namespace f4m_1424cd0e0

// @f4 0x1424cd7d0
namespace f4m_1424cd7d0 {
class MemoryManager;
class ScrapHeap;

class NiPoint3 {
public:
  NiPoint3() {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  float x, y, z;
};

class BSScrapArrayAllocator {
public:
  ScrapHeap *pScrapHeap;
  void *pBuffer;
  uint32_t uiAllocSize;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T &operator[](uint32_t i) const { return static_cast<const T *>(pBuffer)[i]; }
  void Add(const T &item) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, uiAllocSize, sizeof(T));
    if (index != 0xffffffff)
      new (static_cast<T *>(pBuffer) + index) T(item);
  }
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

class MemoryManager {
protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

public:
  ScrapHeap *GetThreadScrapHeap();
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};
class ScrapHeap {
public:
  void *Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
};

struct BSFastNavmesh {
  char pad00[0x10];
  NiPoint3 *pVertices;
};

struct BSFastNavmeshVertHandle {
  BSFastNavmesh *pNavmesh;
  unsigned short usVertex;
  const NiPoint3 &Location() const { return pNavmesh->pVertices[usVertex]; }
};

struct BSFastNavmeshTriangleHandle {
  BSFastNavmesh *pNavmesh;
  unsigned short usTriangle;
  BSFastNavmeshTriangleHandle() {}
  BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle &rhs)
      : pNavmesh(rhs.pNavmesh), usTriangle(rhs.usTriangle) {}
  BSFastNavmeshTriangleHandle &operator=(const BSFastNavmeshTriangleHandle &rhs) {
    pNavmesh = rhs.pNavmesh;
    usTriangle = rhs.usTriangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshTriangleHandle Triangle;
  int iEdge;
};

struct PathEdgeVert {
  BSFastNavmeshVertHandle Vert;
  BSFastNavmeshEdgeHandle Edge;
};

struct Sphere {
  Sphere(const NiPoint3 &c, float r) : Center(c), fRadius(r) {}
  NiPoint3 Center;
  float fRadius;
};

struct BSPathSmootherPOV {
  BSPathSmootherPOV() : eType(-1), Bound(DAT_145c08da0, 0.0f), fCost(1.0f), pParent(0) {}
  static void *operator new(size_t aSize) {
    return MemoryManager::GetSingleton()->GetThreadScrapHeap()->Allocate(aSize, 8);
  }
  int eType;
  Sphere Bound;
  char pad14[4];
  BSFastNavmeshEdgeHandle Edge;
  float fCost;
  BSPathSmootherPOV *pParent;
};

struct BSPathingRequest {
  char pad00[0xc0];
  float fRadius;
};

struct IPathSmootherTracker {
  virtual void Unk0();
  virtual void AddPoint(const NiPoint3 &arPoint);
};

class BSPathSmootherPOVSearch {
public:
  char base[432];
  BSPathingRequest &rRequest;
  char pad1b8[0x228 - 0x1b8];
  BSScrapArray<BSPathSmootherPOV *> LeftPOVs;
  BSScrapArray<BSPathSmootherPOV *> RightPOVs;
  char pad268[0x2f8 - 0x268];
  IPathSmootherTracker *pTracker;

private:
  void AddPOVForVert(const BSScrapArray<PathEdgeVert> &arVerts, unsigned int aiIndex, bool abMakeLeftPOV);
};

// src: PC_PDB_2019 0x1424cd7d0
void BSPathSmootherPOVSearch::AddPOVForVert(const BSScrapArray<PathEdgeVert> &arVerts, unsigned int aiIndex,
                                            bool abMakeLeftPOV) {
  const BSFastNavmeshVertHandle &rVert = arVerts[aiIndex].Vert;
  BSPathSmootherPOV *pPOV = new BSPathSmootherPOV;
  pPOV->eType = abMakeLeftPOV ? 0 : 1;
  pPOV->Edge = arVerts[aiIndex].Edge;
  pPOV->Bound.Center = rVert.Location();
  pPOV->Bound.fRadius = rRequest.fRadius;
  if (abMakeLeftPOV)
    LeftPOVs.Add(pPOV);
  else
    RightPOVs.Add(pPOV);
  if (pTracker)
    pTracker->AddPoint(pPOV->Bound.Center);
}
}   // namespace f4m_1424cd7d0
