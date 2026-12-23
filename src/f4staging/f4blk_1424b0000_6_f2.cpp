// src/f4staging/f4blk_1424b0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1424b6dd0
namespace f4m_1424b6dd0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float f) {
    x *= f;
    y *= f;
    z *= f;
    return *this;
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  float w;
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  operator __m128() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(*this, p); }
  float SqrLengthXY() const {
    __m128 v = *this;
    __m128 sq = _mm_mul_ss(v, v);
    v = _mm_shuffle_ps(v, v, 0x55);
    v = _mm_mul_ss(v, v);
    return _mm_cvtss_f32(_mm_add_ss(sq, v));
  }
};

class BSPathingDoor {
public:
  virtual ~BSPathingDoor();
  volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    T *pOld = pPtr;
    T *pNew = other.pPtr;
    if (pNew != pOld) {
      if (pNew)
        _InterlockedIncrement(&pNew->refCount);
      pPtr = pNew;
      if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
        delete pOld;
    }
    return *this;
  }
  T *pPtr;
};

template <class T> class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](uint32_t i) const { return static_cast<T *>(data)[i]; }
};

struct BSNavmeshVertex {
  NiPoint3 location;
};
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short triangles[3];
  float height;
  unsigned triangleFlags;
  char traversalFlags[4];
};
struct BSNavmeshClosedDoorInfo {
  BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
  unsigned short iTriangleIndex;
};

class BSNavmesh {
public:
  bool GetClosedDoorClosestToPoint(const NiPoint3A &aTestPoint, float aMaxDistance,
                                   BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &arOutClosedDoor,
                                   NiPoint3 &arOutDoorLocation);
  void *vtable;
  char refCounted[8];
  BSTHeapArray<BSNavmeshVertex> Vertices;
  BSTHeapArray<BSNavmeshTriangle> Triangles;
  char ExtraEdgeInfo[0x18];
  char DoorPortals[0x18];
  BSTHeapArray<BSNavmeshClosedDoorInfo> ClosedDoors;
};

// src: PC_PDB_2019 0x1424b6dd0
bool BSNavmesh::GetClosedDoorClosestToPoint(
    const NiPoint3A &aTestPoint, float aMaxDistance,
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &arOutClosedDoor,
    NiPoint3 &arOutDoorLocation) {
  float fMaxDistanceSq = aMaxDistance * aMaxDistance;
  bool bFound = false;
  for (unsigned i = 0; i < ClosedDoors.size; ++i) {
    if (ClosedDoors[i].iTriangleIndex < Triangles.size) {
      const BSNavmeshTriangle &tri = Triangles[ClosedDoors[i].iTriangleIndex];
      NiPoint3A doorCenterLoc(Vertices[tri.vertices[0]].location);
      doorCenterLoc += Vertices[tri.vertices[1]].location;
      doorCenterLoc += Vertices[tri.vertices[2]].location;
      doorCenterLoc *= 0.333333f;
      NiPoint3A toDoorVec = aTestPoint - doorCenterLoc;
      float fDistanceSq = toDoorVec.SqrLengthXY();
      if (fDistanceSq < fMaxDistanceSq && toDoorVec.z < tri.height && toDoorVec.z > -64.0f) {
        arOutDoorLocation = doorCenterLoc;
        fMaxDistanceSq = fDistanceSq;
        arOutClosedDoor = ClosedDoors[i].spDoor;
        bFound = true;
      }
    }
  }
  return bFound;
}
}   // namespace f4m_1424b6dd0
