// src/f4staging/f4blk_142480000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14248b3f0
namespace f4m_14248b3f0 {
// src: PC_PDB_2019 0x14248b3f0

struct BSTSmartPointerIntrusiveRefCount {};

class BSNavmesh;
class BSPathingCell;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer() throw() : m_pObject(0) {}
};

struct FindTriangleForLocationFilter {
    void* vptr;
};

class BSNavmesh {
public:
    volatile long m_refCount;
    char pad[0x2c];
    uint32_t numTriangles;

    bool IsPointInsideTriangle(unsigned short, NiPoint3 const&, FindTriangleForLocationFilter&, float&) const;
    unsigned short FindTriangleForLocation(NiPoint3 const&, FindTriangleForLocationFilter&, float&) const;
    virtual void ReleaseRef(int);
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>&) const;
};

class BSPathingLocation {
private:
    void SetupData(BSPathingLocation const& arHintLoc, FindTriangleForLocationFilter& arFilter);
    void SetupData(NiPoint3 const& arLocation, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const& spCell);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingCellManager {
public:
    virtual void Unused() = 0;
    virtual bool FindCell(BSPathingLocation&, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>&) = 0;
};

class BSPathing {
public:
    virtual void Unused() = 0;
    virtual const void* GetNavMeshes(BSPathingCell*) = 0;
};

extern "C" {
    extern BSPathingCellManager* DAT_145a060e0;
    extern BSPathing* DAT_1458ceb18;
    extern float DAT_142d30a60;
    void FUN_1407455b0(void* dst, void* src);
}

void BSPathingLocation::SetupData(BSPathingLocation const& arHintLoc, FindTriangleForLocationFilter& arFilter)
{
    const unsigned short invalidTriangle = 0xffff;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spMesh;

    const BSNavmeshInfo* pInfo = arHintLoc.pNavMesh;
    if (pInfo) {
        pInfo->GetNavMesh(spMesh);
        if (spMesh.m_pObject) {
            usTriangle = invalidTriangle;
            unsigned short hintTriangle = arHintLoc.usTriangle;
            float fzdiff = 0.0f;

            if (hintTriangle < spMesh.m_pObject->numTriangles) {
                if (spMesh.m_pObject->IsPointInsideTriangle(hintTriangle, Location, arFilter, fzdiff)
                    && !(fzdiff > 0.0f) && fzdiff >= DAT_142d30a60) {
                    usTriangle = hintTriangle;
                    pNavMesh = arHintLoc.pNavMesh;
                    pNavMeshes = 0;
                    FUN_1407455b0(&spCell, (void*)&arHintLoc.spCell);
                }
            }

            if (usTriangle == invalidTriangle) {
                fzdiff = 0.0f;
                unsigned short triangle = spMesh.m_pObject->FindTriangleForLocation(Location, arFilter, fzdiff);
                if (triangle != invalidTriangle && 0.0f == fzdiff) {
                    usTriangle = triangle;
                    pNavMesh = arHintLoc.pNavMesh;
                    pNavMeshes = 0;
                    FUN_1407455b0(&spCell, (void*)&arHintLoc.spCell);
                }
            }
        }
    }

    if (usTriangle == invalidTriangle) {
        if (arHintLoc.spCell.m_pObject) {
            if (DAT_145a060e0->FindCell(*this, arHintLoc.spCell, spCell)) {
                pNavMeshes = DAT_1458ceb18->GetNavMeshes(spCell.m_pObject);
                SetupData(Location, spCell);
            }
        }
    }

    BSNavmesh* const lastMesh = spMesh.m_pObject;
    if (lastMesh) {
        long r = _InterlockedDecrement(&lastMesh->m_refCount);
        if (!r)
            lastMesh->ReleaseRef(1);
    }
}
}   // namespace f4m_14248b3f0
