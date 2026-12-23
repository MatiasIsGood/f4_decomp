// src/f4staging/f4blk_140730000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "TESForm.h"

// @f4 0x14073e230
namespace f4m_14073e230 {
// Does nothing (an empty override or callback).
void FUN_14073e230()
{
}
}   // namespace f4m_14073e230

// @f4 0x14073e240
namespace f4m_14073e240 {
extern "C" int FUN_1424af7d0(void* self, uint16_t key);
extern "C" void FUN_14073e2b0(void* self, int index);

struct Cls_14073e240 {
    uint8_t unk00[0x28];
    uint8_t unk28[0x28];
    void* unk50;
};

extern "C" void FUN_14073e240(Cls_14073e240* self, uint16_t key)
{
    int idx = FUN_1424af7d0(&self->unk28, key);
    while (idx != -1) {
        FUN_14073e2b0(self, idx);
        idx = FUN_1424af7d0(&self->unk28, key);
    }
    uint64_t off = (uint64_t)key + (uint64_t)key * 2;
    uint8_t* base = static_cast<uint8_t*>(self->unk50);
    *reinterpret_cast<uint32_t*>(base + off * 8 + 0x10) &= 0xfffffbffU;
}
}   // namespace f4m_14073e240

// @f4 0x14073e3e0
namespace f4m_14073e3e0 {
struct Obj {
    char m_pad_0x0[0x210];
    void* m_value;
};

void FUN_14073e3e0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14073e3e0

// @f4 0x14073e8d0
namespace f4m_14073e8d0 {
// addr: 0x14073e8d0
// src: PC_PDB_2019 0x14073e8d0
// src: public symbol name, PC_PDB_2019 0x14073e8d0

// ExtraNavMeshPortal vftable
extern void* DAT_142c524e8[];

// BSPointerHandle<TESObjectREFR>
struct BSPointerHandle_14073e8d0
{
    uint32_t handle;
    BSPointerHandle_14073e8d0() : handle(0) {}
    BSPointerHandle_14073e8d0(const BSPointerHandle_14073e8d0& other) : handle(other.handle) {}
    const uint32_t* get() const { return &handle; }
};

// PathingDoor
struct PathingDoor_14073e8d0
{
    // QDoor
    BSPointerHandle_14073e8d0 FUN_1407789b0() const throw();
};

// BSHandleRefObject
struct BSHandleRefObject_14073e8d0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct ExtraNavMeshPortal_14073e8d0;

// ExtraDataList
struct ExtraDataList_14073e8d0
{
    // SetNavMeshPortal
    void FUN_1400959c0(ExtraNavMeshPortal_14073e8d0* apPortal) throw();
};

// TESObjectREFR
struct TESObjectREFR_14073e8d0
{
    char pad000[0x20];
    BSHandleRefObject_14073e8d0 handleRefObject;
    char pad030[0xd0];
    ExtraDataList_14073e8d0* pExtraList;
};

// NiPointer<TESObjectREFR>
struct NiPointer_14073e8d0
{
    TESObjectREFR_14073e8d0* m_pObject;
};

// LookupREFRByHandle
bool FUN_14000ac90(const uint32_t* handle, NiPointer_14073e8d0& out) throw();

inline TESObjectREFR_14073e8d0* LookupDoor_14073e8d0(const uint32_t* handle)
{
    NiPointer_14073e8d0 spdoor;
    spdoor.m_pObject = 0;
    FUN_14000ac90(handle, spdoor);
    return spdoor.m_pObject;
}

// NavMesh door entry
struct NavMeshDoor_14073e8d0
{
    PathingDoor_14073e8d0* pDoor;
    uint16_t usPortalId;
};

// NavMesh
struct NavMesh_14073e8d0
{
    char pad000[0x80];
    NavMeshDoor_14073e8d0* pDoors;
    char pad088[8];
    uint32_t uiDoorCount;

    // CreateDoorConnectionsFromNavmesh
    void FUN_14073e8d0();
};

// NavMeshPortal
struct NavMeshPortal_14073e8d0
{
    NavMesh_14073e8d0* pMesh;
    uint16_t usPortalId;
};

// BSExtraData
struct BSExtraData_14073e8d0
{
    void* vftable;
    BSExtraData_14073e8d0* pNext;
    uint16_t usFlags;
    uint8_t ucType;

    BSExtraData_14073e8d0(uint8_t type) : pNext(0), usFlags(0), ucType(type) {}
};

// ExtraNavMeshPortal
struct ExtraNavMeshPortal_14073e8d0 : BSExtraData_14073e8d0
{
    NavMeshPortal_14073e8d0 portal;

    ExtraNavMeshPortal_14073e8d0(NavMesh_14073e8d0* apMesh, uint16_t usId)
        : BSExtraData_14073e8d0(0x57)
    {
        vftable = DAT_142c524e8;
        portal.pMesh = apMesh;
        portal.usPortalId = usId;
    }
};

void NavMesh_14073e8d0::FUN_14073e8d0()
{
    const uint32_t count = uiDoorCount;
    for (uint32_t i = 0; i < count; ++i) {
        NavMeshDoor_14073e8d0& door = pDoors[i];
        TESObjectREFR_14073e8d0* refr = LookupDoor_14073e8d0(door.pDoor->FUN_1407789b0().get());
        if (!refr)
            continue;
        ExtraNavMeshPortal_14073e8d0 extraPortal(this, door.usPortalId);
        refr->pExtraList->FUN_1400959c0(&extraPortal);
        BSHandleRefObject_14073e8d0* ref = &refr->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14073e8d0

// @f4 0x14073e9e0
namespace f4m_14073e9e0 {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;

  bool IsEdgeExtraInfo(int aiEdge) const { return (TriangleFlags & (1 << aiEdge)) != 0; }
  void SetTriangle(int aiEdge, unsigned short ausTriangle) {
    TriangleFlags &= ~(1 << aiEdge);
    Triangles[aiEdge] = ausTriangle;
  }
};

class NavMesh {
public:
  char pad00[0x50];
  BSTArray<BSNavmeshTriangle> Triangles;

  BSNavmeshTriangle &GetTriangle(unsigned short ausTriIndex) { return Triangles[ausTriIndex]; }
  void LinkSingleTriangle(unsigned short aiTriIndex);
};

// src: PC_PDB_2019 0x14073e9e0
void NavMesh::LinkSingleTriangle(unsigned short aiTriIndex) {
  if (aiTriIndex == 0xffff)
    return;
  BSNavmeshTriangle &tri = GetTriangle(aiTriIndex);
  for (int i = 0; i < 3; ++i) {
    if (!tri.IsEdgeExtraInfo(i))
      tri.SetTriangle(i, 0xffff);
  }
  for (int edge = 0; edge < 3; ++edge) {
    unsigned int nextEdge = edge + 1 == 3 ? 0 : edge + 1;
    for (unsigned int j = 0; j < Triangles.size; ++j) {
      if (j == aiTriIndex)
        continue;
      BSNavmeshTriangle &other = GetTriangle(j);
      for (unsigned int k = 0; k < 3; ++k) {
        unsigned int nextK = k + 1;
        if (nextK == 3)
          nextK = 0;
        if (tri.Vertices[edge] == other.Vertices[nextK] && tri.Vertices[nextEdge] == other.Vertices[k]) {
          tri.SetTriangle(edge, j);
          other.SetTriangle(k, aiTriIndex);
        }
      }
    }
  }
}
}   // namespace f4m_14073e9e0

// @f4 0x14073ebb0
namespace f4m_14073ebb0 {
namespace Navigation {

struct BSNavmeshTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
  bool external(int edge) const { return (flags & (1u << edge)) != 0; }
};
struct Portal {
  unsigned type, meshID;
  unsigned short triangle;
  unsigned char edge;
};
template <class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
  T *entries() const { return static_cast<T *>(data); }
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const;
  unsigned refCount;
  MeshArray<NiPoint3> vertices;
  MeshArray<BSNavmeshTriangle> triangles;
  MeshArray<Portal> portals;
};
class BSNavmeshInfo;
extern bool FUN_14250ee00(BSNavmeshInfo const *self, BSNavmesh *&aReturnNavMeshPtr);
struct BSNavmeshInfoMap {
  virtual ~BSNavmeshInfoMap();
  virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned);
  virtual BSNavmeshInfo *GetNavmeshInfo(unsigned);
};
extern BSNavmeshInfoMap *DAT_145a05f90;
struct TESChildCell {
  virtual ~TESChildCell();
};
struct NavMesh : TESForm, TESChildCell, BSNavmesh {
  bool FUN_14073ebb0();
  __forceinline void RepairPortal(Portal *portal, unsigned short triangleIndex, int side,
                                  bool &valid) {
    BSNavmeshInfo *info = DAT_145a05f90->GetNavmeshInfo(portal->meshID);
    if (info) {
      BSNavmesh *other = 0;
      if (FUN_14250ee00(info, other)) {
        if (portal->triangle < other->triangles.size) {
          RepairReturnLink(other, portal, triangleIndex, side, valid);
        } else {
          valid = false;
        }
      } else
        valid = false;
    } else
      valid = false;
  }
  __forceinline void RepairReturnLink(BSNavmesh *&other, Portal *portal,
                                      unsigned short triangleIndex, int side, bool &valid) {
    bool missingForward = true, missingReturn = true;
    BSNavmeshTriangle &adjacent = other->triangles.entries()[portal->triangle];
    for (int reverse = 0; static_cast<unsigned>(reverse) < 3; ++reverse) {
      if (!adjacent.external(reverse))
        continue;
      unsigned short backIndex = adjacent.neighbors[reverse];
      if (backIndex < other->portals.size) {
        Portal *back = &other->portals.entries()[backIndex];
        if (!back) {
          valid = false;
          continue;
        }
        if (back->meshID == QNavmeshID() && back->triangle == triangleIndex) {
          if (portal->edge == reverse)
            missingForward = false;
          else {
            portal->edge = static_cast<unsigned char>(reverse);
            missingForward = false;
          }
          if (back->edge == side)
            missingReturn = false;
          else {
            back->edge = static_cast<unsigned char>(side);
            missingReturn = false;
          }
        }
      } else
        valid = false;
    }
    if (missingForward || missingReturn)
      valid = false;
  }
};
// Repairs both directions of each external triangle connection.
bool NavMesh::FUN_14073ebb0() {
  bool valid = true;
  int count = static_cast<unsigned short>(triangles.size);
  for (unsigned short triangleIndex = 0; triangleIndex < count; ++triangleIndex) {
    BSNavmeshTriangle &triangle = triangles.entries()[triangleIndex];
    for (int side = 0; side < 3; ++side) {
      if (!triangle.external(side))
        continue;
      unsigned short portalIndex = triangle.neighbors[side];
      if (portalIndex < portals.size) {
        Portal *portal = &portals.entries()[portalIndex];
        if (portal) {
          if (!portal->meshID || portal->meshID == ~0u) {
            valid = false;
            continue;
          }
          RepairPortal(portal, triangleIndex, side, valid);
        } else
          valid = false;
      } else
        valid = false;
    }
  }
  return valid;
}
} // namespace Navigation
}   // namespace f4m_14073ebb0
