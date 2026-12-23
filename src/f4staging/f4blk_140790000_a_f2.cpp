// src/f4staging/f4blk_140790000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14079aa80
namespace f4m_14079aa80 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_,float y_,float z_) : x(x_),y(y_),z(z_) {}
    NiPoint3(const NiPoint3 &p) : x(p.x),y(p.y),z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) { x=p.x; y=p.y; z=p.z; return *this; }
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x-p.x,y-p.y,z-p.z); }
    NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x+p.x,y+p.y,z+p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x*s,y*s,z*s); }
    void operator*=(float s) { x*=s; y*=s; z*=s; }
    void operator+=(const NiPoint3 &p) { x+=p.x; y+=p.y; z+=p.z; }
    void Unitize() {
        float length=sqrtf(x*x+y*y+z*z);
        if (length>1e-6f) { float s=1.0f/length; x*=s; y*=s; z*=s; }
        else { x=0; y=0; z=0; }
    }
};
class BSPathingCell {
public:
    virtual void Destroy(unsigned flags) throw();
    long refCount;
    void DecRefCount() throw() { if (!_InterlockedDecrement(&refCount)) Destroy(1); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy=BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw() { if (ptr) ptr->DecRefCount(); }
    T *operator->() const { return ptr; }
};
class BSPathingLocation {
public:
    NiPoint3 Location;
    void *pNavMesh, *pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3 &,const BSTSmartPointer<BSPathingCell> &) throw();
    BSPathingLocation(const BSPathingLocation &) throw();
    ~BSPathingLocation() throw();
    const BSTSmartPointer<BSPathingCell> &GetCell() const throw();
};
class BSPathingAvoidNodeArray {
public:
    char arrayStorage[0x10];
    unsigned count;
    float ComputeCenter(const NiPoint3 &,NiPoint3 &) const throw();
};
class PathingRequestFlee {
public:
    char baseState[0x10];
    BSPathingLocation start;
    char requestState[0x98-0x40];
    BSPathingAvoidNodeArray *avoidNodes;
    char fleeState[0x140-0xa0];
    float fleeDistance;
};
class TESWorldSpace;
class TESObjectCELL;
class PathingCell : public BSPathingCell {
public:
    TESObjectCELL *GetCell() const throw();
    TESWorldSpace *GetWorldSpace() const throw();
};
extern float FUN_141b12fd0() throw();
extern bool FUN_1403b4b60(TESObjectCELL *,const NiPoint3 &,float &) throw();
class Pathing {
public:
    bool GetPathingCell(const NiPoint3 &,TESObjectCELL *,TESWorldSpace *,BSTSmartPointer<BSPathingCell> &) throw();
};
extern Pathing *DAT_1458cd038;
extern NiPoint3 DAT_1438487b0, DAT_1438487a0, DAT_145c08da0;
class VirtualPathNodeArray {
public:
    char storage[0x88];
    unsigned FUN_140288d40(BSPathingLocation) throw();
};
class PathNodeArray {
public:
    unsigned FUN_1407990d0(BSPathingLocation,NiPoint3) throw();
};
class BSPathingSolution {
public:
    void *base;
    VirtualPathNodeArray virtualNodes;
    PathNodeArray nodes;
    void AddVirtual(const BSPathingLocation &p) { virtualNodes.FUN_140288d40(p); }
    void AddNode(const BSPathingLocation &p, const NiPoint3 &d) { nodes.FUN_1407990d0(p,d); }
    void SetLoadedVirtualNodeIndices(int,int) throw();
};
namespace PathBuilderFlee {
// src: PC_PDB_2019 0x14079aa80
bool BuildFleePathNoNavMesh(const BSTSmartPointer<PathingRequestFlee> &aspRequest,const BSTSmartPointer<BSPathingSolution> &aspSolution) {
    const NiPoint3 &start=aspRequest->start.Location;
    TESObjectCELL *cell=static_cast<PathingCell *>(aspRequest->start.GetCell().ptr)->GetCell();
    TESWorldSpace *world=static_cast<PathingCell *>(aspRequest->start.GetCell().ptr)->GetWorldSpace();
    NiPoint3 fleeFromPoint,fleeToPoint;
    if (aspRequest->avoidNodes && aspRequest->avoidNodes->count) {
        aspRequest->avoidNodes->ComputeCenter(start,fleeFromPoint);
        fleeToPoint=start-fleeFromPoint;
        fleeToPoint.Unitize();
        fleeToPoint*=aspRequest->fleeDistance;
        fleeToPoint+=start;
    } else {
        fleeFromPoint=start;
        float angle=FUN_141b12fd0();
        float distance=aspRequest->fleeDistance;
        fleeToPoint=fleeFromPoint+DAT_1438487a0*(cosf(angle)*distance)+DAT_1438487b0*(sinf(angle)*distance);
    }
    float height;
    if (cell && FUN_1403b4b60(cell,fleeToPoint,height)) fleeToPoint.z=height;
    BSTSmartPointer<BSPathingCell> spstartCell,spfleeToCell;
    bool success = DAT_1458cd038->GetPathingCell(start,cell,world,spstartCell) &&
        DAT_1458cd038->GetPathingCell(fleeToPoint,cell,world,spfleeToCell);
    if (success) {
        BSPathingLocation startLoc(start,spstartCell),fleeToLoc(fleeToPoint,spfleeToCell);
        aspSolution->AddVirtual(startLoc);
        aspSolution->AddVirtual(fleeToLoc);
        aspSolution->AddNode(startLoc,DAT_145c08da0);
        aspSolution->AddNode(fleeToLoc,DAT_145c08da0);
        aspSolution->SetLoadedVirtualNodeIndices(0,1);
    }
    return success;
}
}
}   // namespace f4m_14079aa80
