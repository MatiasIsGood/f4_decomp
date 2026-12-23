// src/f4staging/f4blk_142480000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>

// @f4 0x14248e060
namespace f4m_14248e060 {
enum MEM_CONTEXT { kPathingMemory = 0x47 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

struct BSIntrusiveRefCounted {
    volatile long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        Policy::Release(pointer);
    }
    T* get() const { return pointer; }

private:
    T* pointer;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& navmesh, uint16_t& triangle) const;

private:
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const void* navmeshInfos;
    BSPathingCell* cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

class BSPathing {
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSight(BSPathingLocation& start, const NiPoint3& end, BSPathingLocation* result,
        CheckLineOfSightFilter* filter);
    bool CheckLineOfSight(BSPathingLocation& start, const NiPoint3& end, BSNavmesh* endNavmesh,
        uint16_t endTriangle, BSPathingLocation* result, CheckLineOfSightFilter* filter);
};

// src: PC_PDB_2019 0x14248e060
bool BSPathing::CheckLineOfSight(BSPathingLocation& start, const NiPoint3& end, BSNavmesh* endNavmesh,
    uint16_t endTriangle, BSPathingLocation* result, CheckLineOfSightFilter* filter)
{
    AutoMemContext context(kPathingMemory);
    BSPathingLocation endLocation;
    BSPathingLocation* location = result ? result : &endLocation;
    bool visible = CheckLineOfSight(start, end, location, filter);
    if (visible) {
        BSTSmartPointer<BSNavmesh> navmesh;
        uint16_t triangle = UINT16_MAX;
        visible = location->GetNavMeshAndTriangle(navmesh, triangle) && navmesh.get() == endNavmesh &&
            triangle == endTriangle;
    }
    return visible;
}
}   // namespace f4m_14248e060

// @f4 0x14248e6b0
namespace f4m_14248e6b0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 74; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class MemoryManager;
extern unsigned DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
static inline MemoryManager *manager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  return &DAT_1438cc980;
}
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class BSPathingLOSMap {
public:
  char NavMeshToOffsetMap[48];
  signed char *pTriangleScores;
  char NavMeshes[24];
  unsigned iTotalTriangleCount, iTotalTrianglesSeen, iTotalTrianglesUnseen;
  char extrema[4];
  NiPoint3 Center;
  float fRadius;
  long iRefCount;
  BSPathingLOSMap(NiPoint3, float);
  ~BSPathingLOSMap();
  static void *operator new(size_t n) {
    return FUN_141b0efd0(manager(), n, 0, false);
  }
  static void operator delete(void *p) { FUN_141b0f2e0(manager(), p, false); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->iRefCount);
  }
  ~BSTSmartPointer() {
    T *held = ptr;
    if (held && !_InterlockedDecrement(&held->iRefCount))
      delete held;
  }
  T *operator->() const { return ptr; }
};
class BSPathingLOSGridMap {
public:
  char gridData[64];
  BSPathingLocation Center;
  float fRadius, fSightRadius;
  NiPoint3 GetCenter() const { return Center.Location; }
  float GetRadius() const { return fRadius; }
  bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap> &);
  bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap> &);
};
template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  unsigned capacity, state, size;
  T &operator[](unsigned i) const { return data[i]; }
};
class BSPathing {
public:
  bool ComputeLineOfSightMapForLocation(BSPathingLocation &,
                                        BSTSmartPointer<BSPathingLOSMap> &,
                                        bool, float, float);
  bool ComputeLineOfSightMap(BSTSmartPointer<BSPathingLOSGridMap> &,
                             BSScrapArray<BSPathingLocation> &,
                             BSScrapArray<float> *);
};
// src: PC_PDB_2019 0x14248e6b0
bool BSPathing::ComputeLineOfSightMap(
    BSTSmartPointer<BSPathingLOSGridMap> &aspGridMap,
    BSScrapArray<BSPathingLocation> &aLocations,
    BSScrapArray<float> *apHeadings) {
  MemoryContext context;
  if (aspGridMap->fRadius <= 0.0f)
    return false;
  BSTSmartPointer<BSPathingLOSMap> spLosMap(
      new BSPathingLOSMap(aspGridMap->GetCenter(), aspGridMap->GetRadius()));
  aspGridMap->SetLOSMapFromSeenTriangles(spLosMap);
  __int64 count = aLocations.size;
  int locationIndex = 0;
  for (__int64 index = 0; index < count; ++locationIndex, ++index) {
    BSPathingLocation &location =
        aLocations[static_cast<unsigned>(locationIndex)];
    float heading = apHeadings ? apHeadings->data[index] : -1.0f;
    ComputeLineOfSightMapForLocation(location, spLosMap, true,
                                     aspGridMap->fSightRadius, heading);
  }
  unsigned seen = 0, unseen = 0;
  for (unsigned j = 0; j < spLosMap->iTotalTriangleCount; ++j) {
    signed char score = spLosMap->pTriangleScores[j];
    if (score != 127) {
      if (score > 0)
        ++seen;
      else
        ++unseen;
    }
  }
  spLosMap->iTotalTrianglesSeen = seen;
  spLosMap->iTotalTrianglesUnseen = unseen;
  aspGridMap->SetSeenTrianglesFromLOSMap(spLosMap);
  return true;
}
}   // namespace f4m_14248e6b0
