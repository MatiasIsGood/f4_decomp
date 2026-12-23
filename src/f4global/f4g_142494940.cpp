#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <new>

class ScrapHeap {
public:
  void *Allocate(size_t, size_t);
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  static T *GetPtr(BSScrapArray &array, unsigned i) { return &array[i]; }
  T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
  const T &operator[](unsigned index) const { return static_cast<const T *>(this->data)[index]; }
  unsigned AddUninitializedElement() {
    return AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->QAllocSize(),
                            sizeof(T));
  }
  void Add(const T &value) {
    unsigned index = AddUninitializedElement();
    if (index != ~0u)
      new (GetPtr(*this, index)) T(value);
  }
};

struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};

class BSNavmeshVertex;
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long refCount;
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  const BSNavmeshTriangle *GetTriangle() const {
    const BSNavmeshTriangle *triangles = static_cast<const BSNavmeshTriangle *>(pNavMesh->Triangles.data);
    return triangles + usTriangle;
  }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};

struct TrianglePathSplitLocationAndAction {
  BSFastNavmeshTriLocation Location;
  class MovementMessage *spAction;
};

struct TrianglePathSegment {
  TrianglePathSplitLocationAndAction StartLocAndAction, EndLocAndAction;
  BSScrapArray<BSFastNavmeshTriLocation> Nodes;
  BSScrapArray<struct BSFastNavmeshEdgeHandle> Links;
};

struct GenerateNodeForArcParameters {
  float fMinThresholdAngle, fMinThresholdRadius, fMaxThresholdAngle, fStepAngle;
};

class BSPathingRequest;
class BSPathingNode;
typedef BSScrapArray<BSPathingNode> NodeArray;
struct ISmoothingRayValidator {
  virtual ~ISmoothingRayValidator();
};

struct IPathingNodeGenerator {
  virtual ~IPathingNodeGenerator();
  NodeArray &rOutNodes;
};
// Each validator and generator uses the thread scrap heap with eight-byte alignment.
class WaterPathRayValidator : public ISmoothingRayValidator {
public:
  static void *operator new(size_t n) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n, 8);
  }
  WaterPathRayValidator();
};

class GroundPathRayValidator : public ISmoothingRayValidator {
public:
  static void *operator new(size_t n) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n, 8);
  }
  GroundPathRayValidator(const BSPathingRequest &);
  float fGoalZDelta;
};

class WaterPathPathingNodeGenerator : public IPathingNodeGenerator {
public:
  static void *operator new(size_t n) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n, 8);
  }
  WaterPathPathingNodeGenerator(const BSPathingRequest &, const GenerateNodeForArcParameters &,
                                const NiPoint3 &, const NiPoint3 &, NodeArray &);
  const GenerateNodeForArcParameters &rArcParameters;
  float fActorRadius, fActorHeight;
  NiPoint3 PlaneOrigin, PlaneNormal;
};

class GroundPathPathingNodeGenerator : public IPathingNodeGenerator {
public:
  static void *operator new(size_t n) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n, 8);
  }
  GroundPathPathingNodeGenerator(const BSPathingRequest &, const GenerateNodeForArcParameters &, NodeArray &);
  const GenerateNodeForArcParameters &rArcParameters;
  float fActorRadius, fActorHeight;
  bool bCanFloat;
};

struct ITrianglePathSplitter {
  virtual ~ITrianglePathSplitter();
};

class TrianglePathWaterAndLedgeSplitter : public ITrianglePathSplitter {
public:
  virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment &, NodeArray &,
                                                         ISmoothingRayValidator *&, IPathingNodeGenerator *&);
  const BSPathingRequest &rRequest;
  float fActorRadius;
  GenerateNodeForArcParameters ArcParameters;
  BSScrapArray<ISmoothingRayValidator *> ScrapAllocatedValidators;
  BSScrapArray<IPathingNodeGenerator *> ScrapAllocatedGenerators;
};

static inline NiPoint3 WaterSide(const NiPoint3 &up, const NiPoint3 &direction) {
  return NiPoint3(up.y * direction.z - up.z * direction.y, up.z * direction.x - up.x * direction.z,
                  up.x * direction.y - up.y * direction.x);
}

// src: PC_PDB_2019 0x142494940
bool TrianglePathWaterAndLedgeSplitter::GetRayValidatorAndNodeGeneratorForSegment(
    const TrianglePathSegment &arSegment, NodeArray &arOutNodes, ISmoothingRayValidator *&arpOutValidator,
    IPathingNodeGenerator *&arpOutGenerator) {
  const BSFastNavmeshTriLocation &first = arSegment.Nodes[0];
  const BSNavmeshTriangle *triangle = first.GetTriangle();
  if (triangle && (triangle->ucTraversalFlags & 4)) {
    const NiPoint3 &origin = arSegment.StartLocAndAction.Location.Location;
    const NiPoint3 &end = arSegment.EndLocAndAction.Location.Location;
    NiPoint3 delta = end;
    delta -= origin;
    const NiPoint3 side = WaterSide(NiPoint3::UNIT_Z, delta);
    NiPoint3 normal = delta.Cross(side);
    arpOutValidator = new WaterPathRayValidator;
    arpOutGenerator = new WaterPathPathingNodeGenerator(rRequest, ArcParameters, origin, normal, arOutNodes);
  } else {
    arpOutValidator = new GroundPathRayValidator(rRequest);
    arpOutGenerator = new GroundPathPathingNodeGenerator(rRequest, ArcParameters, arOutNodes);
  }
  ScrapAllocatedValidators.Add(arpOutValidator);
  ScrapAllocatedGenerators.Add(arpOutGenerator);
  return true;
}
