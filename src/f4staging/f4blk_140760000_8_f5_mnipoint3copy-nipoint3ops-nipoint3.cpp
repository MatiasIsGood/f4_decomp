// src/f4staging/f4blk_140760000_8_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140768c10
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140768c10 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class TESWorldSpace;
class TESObjectCELL;

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefCount::Release(pObject);
    }

    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    volatile long uiRefCount;
};

// src: reasoned (0x18 bytes; only the vertex indices are used here)
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // 0x00
    unsigned short Edges[3];      // 0x06
    unsigned int Data[3];         // 0x0c
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    bool FindRandomPointWithinRadius(const NiPoint3& aPoint, float afRadius, NiPoint3* apRetPt);
    bool FindClosestTriangleForLocation(const NiPoint3& aPoint, unsigned short& ausTriangle,
                                        bool& abOnTriangle, float* apDistance) const;

    volatile long uiRefCount;                                            // 0x08
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;                  // 0x10, src: reasoned
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;        // 0x28, src: reasoned
};

class BSPathingLocation
{
public:
    BSPathingLocation(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell>& aspCell);
    ~BSPathingLocation();
    bool ResolveNavMeshInfo();
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& aspNavMesh) const;

private:
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

class Pathing
{
public:
    bool FindPointOnNavMesh(TESWorldSpace* apWorldSpace, TESObjectCELL* apCell,
                            const NiPoint3& aLocation, float aRadius, NiPoint3* apRetPt);
    bool GetPathingCell(const NiPoint3& aLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace,
                        BSTSmartPointer<BSPathingCell>& aspCell);

    // src: reasoned (the cell pointer is a temporary released right after the location is built)
    BSTSmartPointer<BSPathingCell> GetPathingCell(const NiPoint3& aLocation, TESObjectCELL* apCell,
                                                  TESWorldSpace* apWorldSpace)
    {
        BSTSmartPointer<BSPathingCell> spCell;
        GetPathingCell(aLocation, apCell, apWorldSpace, spCell);
        return spCell;
    }
};

// src: PC_PDB_2019 0x140768c10
bool Pathing::FindPointOnNavMesh(TESWorldSpace* apWorldSpace, TESObjectCELL* apCell,
                                 const NiPoint3& aLocation, float aRadius, NiPoint3* apRetPt)
{
    bool bFound = false;
    BSPathingLocation loc(aLocation, GetPathingCell(aLocation, apCell, apWorldSpace));
    BSTSmartPointer<BSNavmesh> testMesh;
    if (loc.ResolveNavMeshInfo() && loc.GetNavMesh(testMesh))
    {
        bFound = testMesh->FindRandomPointWithinRadius(aLocation, aRadius, apRetPt);
        if (!bFound)
        {
            // Fall back to the center of the closest triangle.
            unsigned short usTriIndex = 0xffff;
            bool bonTri = false;
            bFound = testMesh->FindClosestTriangleForLocation(aLocation, usTriIndex, bonTri, 0);
            if (bFound)
            {
                const NiPoint3* pVerts = static_cast<const NiPoint3*>(testMesh->Vertices.data);
                const BSNavmeshTriangle& tri = static_cast<const BSNavmeshTriangle*>(testMesh->Triangles.data)[usTriIndex];
                NiPoint3 center = pVerts[tri.Vertices[0]];
                center += pVerts[tri.Vertices[1]];
                center += pVerts[tri.Vertices[2]];
                center *= 0.333333f;
                *apRetPt = center;
            }
        }
    }

    if (!bFound)
    {
        // No navmesh point: pick a random point within the radius.
        float fOffsetX = BSRandom::Float(-aRadius, aRadius);
        float fMaxY = sqrtf(aRadius * aRadius - fOffsetX * fOffsetX);
        float fOffsetY = BSRandom::Float(-fMaxY, fMaxY);
        *apRetPt = NiPoint3(aLocation.x + fOffsetX, aLocation.y + fOffsetY, aLocation.z);
    }
    return bFound;
}
}   // namespace f4m_140768c10
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
