// src/f4staging/f4blk_142480000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <math.h>

// @f4 0x14248d0a0
namespace f4m_14248d0a0 {
class BSNavmeshInfo;
class BSPathingCell;
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};
class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class BSPathingStreamWrite;
class BSPathingStreamRead;
class BSPathingNumericIDVisitor;
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    virtual unsigned GetType() const;
    virtual unsigned GetNumericID() const;
    virtual void Write(BSPathingStreamWrite&) const;
    virtual void Read(BSPathingStreamRead&);
    virtual void FixupNumericID(BSPathingNumericIDVisitor&);
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;
    virtual bool GetThisSideDoorLoc(BSPathingLocation&) const;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation&) const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};
typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> DoorPtr;
struct BSScrapNavmeshInfoPath {
    BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator> NavmeshInfoArray;
    BSTArray<DoorPtr, BSScrapArrayAllocator> DoorArray;
};

class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
public:
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 71; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};

inline float Distance(const NiPoint3& a, const NiPoint3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}
class BSPathing {
public:
    float ComputeApproxPathLengthFromInfoSearchResults(BSPathingLocation&, BSPathingLocation&, const BSScrapNavmeshInfoPath&);
};

// src: PC_PDB_2019 0x14248d0a0
float BSPathing::ComputeApproxPathLengthFromInfoSearchResults(BSPathingLocation& arStartLoc, BSPathingLocation& arGoalLoc, const BSScrapNavmeshInfoPath& arInfoPath) {
    MemoryContext context;
    NiPoint3 previous = arStartLoc.Location;
    float distance = 0;
    unsigned meshCount = arInfoPath.NavmeshInfoArray.size;
    unsigned doorCount = arInfoPath.DoorArray.size;
    if (doorCount) {
        unsigned i = arInfoPath.DoorArray[0].ptr ? 0 : 1;
        for (; i < meshCount; ++i) {
            if (i < doorCount && arInfoPath.DoorArray[i].ptr) {
                BSPathingLocation thisSideDoorLoc, otherSideDoorLoc;
                if (arInfoPath.DoorArray[i]->GetThisSideDoorLoc(thisSideDoorLoc) &&
                    arInfoPath.DoorArray[i]->GetOtherSideDoorLoc(otherSideDoorLoc)) {
                    distance += Distance(previous, thisSideDoorLoc.Location);
                    previous.x = otherSideDoorLoc.Location.x;
                    previous.y = otherSideDoorLoc.Location.y;
                    previous.z = otherSideDoorLoc.Location.z;
                }
            } else {
                const NiPoint3& next = arInfoPath.NavmeshInfoArray[i]->ApproxLocation;
                float x = next.x;
                float y = next.y;
                float z = next.z;
                float dx = previous.x - x, dy = previous.y - y, dz = previous.z - z;
                distance += sqrtf(dx * dx + dy * dy + dz * dz);
                previous.x = x;
                previous.y = y;
                previous.z = z;
            }
        }
    }
    return distance + Distance(previous, arGoalLoc.Location);
}
}   // namespace f4m_14248d0a0
