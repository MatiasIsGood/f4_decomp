// src/f4staging/f4blk_142490000_1_f4_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x1424911e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424911e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BSPathingLocation {
public:
  BSPathingLocation(const BSPathingLocation &other);
  NiPoint3 Location;
  const void *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
};

class BSVirtualPathingNode;
class BSPathingNode;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  template <class A> unsigned int Add(A aP0);
  template <class A, class B> unsigned int Add(A aP0, B aP1);
  T &operator[](unsigned int i) const { return ((T *)this->data)[i]; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BSPathingSolution {
public:
  BSPathingSolution();
  static void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);

  uint32_t refCount;
  BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualNodes;
  char pad88[8];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
  char padA8[8];
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  const BSTSmartPointer &operator=(T *apRhs);
  T *operator->() const { return pObject; }
  T *pObject;
};

extern float DAT_1438a3348;

class BSPathing {
public:
  bool MakeSimplePathFromPoints(const BSScrapArray<BSPathingLocation> &arPoints,
                                BSTSmartPointer<BSPathingSolution> &aspRetPath) const;
};

// src: PC_PDB_2019 0x1424911e0
bool BSPathing::MakeSimplePathFromPoints(
    const BSScrapArray<BSPathingLocation> &arPoints,
    BSTSmartPointer<BSPathingSolution> &aspRetPath) const {
  MemoryContext context(0x4a);
  if (arPoints.size > 1) {
    aspRetPath = new BSPathingSolution;
    aspRetPath->VirtualNodes.Add(arPoints[0]);
    unsigned int count = arPoints.size;
    for (unsigned int i = 0; i < count; ++i) {
      unsigned int prev = i == 0 ? 0 : i - 1;
      unsigned int next = i == count - 1 ? count - 1 : i + 1;
      NiPoint3 tangent = arPoints[next].Location;
      tangent -= arPoints[prev].Location;
      tangent *= DAT_1438a3348;
      aspRetPath->Nodes.Add(arPoints[i], tangent);
    }
    aspRetPath->VirtualNodes.Add(arPoints[arPoints.size - 1]);
    aspRetPath->SetLoadedVirtualNodeIndices(0, 1);
    return true;
  }
  return false;
}
}   // namespace f4m_1424911e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
