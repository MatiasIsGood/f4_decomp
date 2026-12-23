#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "BSPathingLocation.h"
#include <float.h>
#include <intrin.h>

extern const NiPoint3 DAT_1438487e0;

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> CellPtr;

extern const CellPtr& FUN_142489a50(const BSPathingLocation*);
// The location constructors return the initialized object for the following assignment.
extern BSPathingLocation* FUN_142488da0(BSPathingLocation*);
extern BSPathingLocation* FUN_142488fd0(BSPathingLocation*, const NiPoint3&, const CellPtr&);
extern BSPathingLocation& FUN_1424891f0(BSPathingLocation*, const BSPathingLocation&);
extern void FUN_1424891c0(BSPathingLocation*);

class BSPathingCell {
public:
  virtual ~BSPathingCell();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual bool IsSameCell(const CellPtr &) const;
  bool Matches(const BSPathingLocation &loc) const;
  long refCount;
};

inline bool BSPathingCell::Matches(const BSPathingLocation &loc) const {
  return IsSameCell(FUN_142489a50(&loc));
}

class BSPathing {
public:
  virtual ~BSPathing();
  virtual bool FindCell(const NiPoint3 &, const CellPtr &, CellPtr &);
};

extern BSPathing *DAT_145a060e0;

class BSNavmeshMath {
public:
  static void ProjectPointOntoSegment(const NiPoint3 &, const NiPoint3 &,
                                      const NiPoint3 &, float &,
                                      NiPoint3 &);
};

class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
  const BSPathingLocation& GetLocation() const { return Location; }
};

template <class Node, int N> class BSTSmallArray;

template <> class BSTSmallArray<BSVirtualPathingNode, 2> {
  typedef BSVirtualPathingNode Node;
public:
  unsigned capacity;
  union {
    Node *heap;
    unsigned char local[sizeof(Node) * 2];
  } storage;
  unsigned size;

  bool local() const { return (capacity >> 31) != 0; }
  Node* localBuffer() {
    return reinterpret_cast<Node*>(storage.local);
  }
  bool empty() const { return size == 0; }
  unsigned GetSize() const { return size; }
  Node &operator[](unsigned i) { return GetAt(i); }
  Node &GetAt(unsigned i) {
    Node* nodes = data();
    return nodes[i];
  }
  Node* data() {
    return local() ? localBuffer() : storage.heap;
  }
};

class BSPathingSolution {
public:
  unsigned refCount;
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  const BSPathingLocation& GetVirtualLocation(unsigned i) {
    return GetVirtualNode(i)->GetLocation();
  }
  unsigned GetVirtualNodeCount() const { return VirtualPathingNodes.GetSize(); }
  BSVirtualPathingNode* GetVirtualNode(unsigned i) { return &VirtualPathingNodes[i]; }
  const NiPoint3& GetVirtualPoint(unsigned i) {
    return GetVirtualLocation(i).Location;
  }
  bool InCell(unsigned i, const BSPathingLocation& location) {
    const BSPathingLocation& node = GetVirtualLocation(i);
    return FUN_142489a50(&node).pPtr->Matches(location);
  }

  bool FindClosestPointOnVirtualPath(BSPathingLocation &, BSPathingLocation &,
                                     float &);
};

static inline float DistanceSquared(const NiPoint3& a, const NiPoint3& b) {
  const NiPoint3 delta = a - b;
  return delta.Dot(delta);
}

struct ScopedCell : CellPtr {
  ScopedCell() { pPtr = 0; }
  ~ScopedCell() {
    BSPathingCell* cell = pPtr;
    if (cell && !_InterlockedDecrement(&cell->refCount))
      delete cell;
  }
};

struct ScopedLocation : BSPathingLocation {
  ScopedLocation() { FUN_142488da0(this); }
  ~ScopedLocation() { FUN_1424891c0(this); }
};

// src: PC_PDB_2019 0x14249e3b0
bool BSPathingSolution::FindClosestPointOnVirtualPath(
    BSPathingLocation &arLocation, BSPathingLocation &arRetClosestPoint,
    float &arfRetParameter) {
  if (VirtualPathingNodes.empty() || !FUN_142489a50(&arLocation).pPtr)
    return false;
  float bestDistance = FLT_MAX, bestParameter = FLT_MAX;
  ScopedLocation closestPointLocation;
  unsigned next = 0;
  while (next < GetVirtualNodeCount()) {
    unsigned first = ~0u;
    for (; next < GetVirtualNodeCount() && first == ~0u; ++next) {
      if (InCell(next, arLocation))
        first = next;
    }
    if (first == ~0u) {
      next = GetVirtualNodeCount();
      continue;
    }
    unsigned last = ~0u;
    for (next = first + 1; next < GetVirtualNodeCount() && last == ~0u;
         ++next) {
      if (!InCell(next, arLocation))
        last = next - 1;
    }
    if (last == ~0u)
      last = GetVirtualNodeCount() - 1;
    if (first < last) {
      for (unsigned i = first; i < last; ++i) {
        const NiPoint3 &start = GetVirtualPoint(i);
        const NiPoint3 &end = GetVirtualPoint(i + 1);
        NiPoint3 retPoint = DAT_1438487e0;
        float fsegmentPercent = FLT_MAX;
        BSNavmeshMath::ProjectPointOntoSegment(arLocation.Location,
                                               start, end,
                                               fsegmentPercent, retPoint);
        float distance = DistanceSquared(retPoint, arLocation.Location);
        ScopedCell spcell;
        if (distance < bestDistance) {
          BSPathing *pathing = DAT_145a060e0;
          if (pathing->FindCell(retPoint,
                                FUN_142489a50(&GetVirtualLocation(i)),
                                spcell)) {
            bestDistance = distance;
            bestParameter = i + fsegmentPercent;
            BSPathingLocation projected;
            FUN_1424891f0(&closestPointLocation, *FUN_142488fd0(&projected, retPoint, spcell));
            FUN_1424891c0(&projected);
          }
        }
      }
    } else {
      const NiPoint3 &nodePos = GetVirtualPoint(first);
      float distance = DistanceSquared(nodePos, arLocation.Location);
      if (distance < bestDistance) {
        bestDistance = distance;
        FUN_1424891f0(&closestPointLocation, GetVirtualLocation(first));
        bestParameter = float(first);
      }
    }
    next = last + 1;
  }
  bool found;
  if (bestDistance != FLT_MAX) {
    found = true;
    FUN_1424891f0(&arRetClosestPoint, closestPointLocation);
    arfRetParameter = bestParameter;
  } else {
    found = false;
  }
  return found;
}
