// src/f4staging/f4blk_1411e0000_3_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1411e3160
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1411e3160 {
// The engine builds and destroys the array base out of line; its special members are opt-in in the shared header.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The counted, polymorphic base of every pathing request.  // src: PC_PDB_2019
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();                         // releases the request through its vtable

    uint32_t uiRefCount;                                 // 0x08
};

// A pathing request issued by the combat path builder.  // src: PC_PDB_2019
class CombatPathingRequest : public BSPathingRequest
{
};

// An intrusive counted pointer: copying takes a reference, destruction drops it.  // src: CommonLibF4
template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }

    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }

    T* pPtr;                                             // 0x00
};

// The action a path node carries.  // src: PC_PDB_2019
class MovementMessage;

// One waypoint of a built path: where it is and how it leaves.  // src: PC_PDB_2019
class BSPathingNode
{
public:
    ~BSPathingNode();                                    // drops the location's cell and the action

    BSPathingLocation kLocation;                                                          // 0x00
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;    // 0x30
    NiPoint3 kTangent;                                                                    // 0x38
};

// A navmesh edge the ray cast walks.  // src: PC_PDB_2019
struct BSNavmeshEdgeLocation
{
    uint32_t uiHandle;                                   // 0x00
};

// The engine's dynamic array: the allocator and the element count are its bases.  // src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems != 0)
        {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDest) const;
};

// A BSTArray on the scrap heap.  // src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// Outcome of a ray-cast path build.  // src: PC_PDB_2019
enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_RESULT_NONE = 0,
    RAYCASTPATH_RESULT_SUCCESS = 1
};

// Owns the navigation ray cast of the path builder.  // src: PC_PDB_2019
class BSPathManager
{
public:
    BSPathManager();

    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest,
                                               const BSScrapArray<BSNavmeshEdgeLocation>& arEdges,
                                               const BSPathingLocation& arStart,
                                               BSScrapArray<BSPathingNode>& arNodes,
                                               bool abAwayFromStart);
};

// BSPathingLocation::operator=
void FUN_1424891f0(BSPathingLocation& arDest, const BSPathingLocation& arSource);

// The atexit destructor of the path manager singleton.
void FUN_142b51850();

extern unsigned char DAT_1458cd0a8[];   // the path manager singleton's storage
extern unsigned int DAT_1458cd0c8;      // its local static guard

inline BSPathManager& GetPathManager()
{
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        ::new (DAT_1458cd0a8) BSPathManager();
        atexit(FUN_142b51850);
    }
    return *reinterpret_cast<BSPathManager*>(DAT_1458cd0a8);
}

// A ray-cast path under construction by the combat path builder.  // src: PC_PDB_2019
class CombatRayCastPath
{
public:
    bool GetResult(BSPathingLocation& arLocation);

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;    // 0x00
    BSPathingLocation StartLocation;                                                      // 0x08
    BSPathingLocation EndLocation;                                                        // 0x38
    RAYCASTPATH_RESULT eResult;                                                           // 0x68
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;                          // 0x70
};

// src: PC_PDB_2019 0x1411e3160
bool CombatRayCastPath::GetResult(BSPathingLocation& arLocation)
{
    if (eResult == RAYCASTPATH_RESULT_NONE)
    {
        BSScrapArray<BSNavmeshEdgeLocation> kEdges;
        BSScrapArray<BSPathingNode> kNodes;

        const BSPathingLocation* pStart = &StartLocation;
        if ((pStart->uiFlags & 2u) > 0)
            pStart = &EndLocation;

        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest(spRequest);
            bool bAwayFromStart = (StartLocation.uiFlags & 2u) > 0;

            eResult = GetPathManager().GetRayCastPathToNavMesh(spPathRequest, kEdges, *pStart, kNodes, !bAwayFromStart);
        }

        kNodes.CopyTo(PathNodeArray);

        if (eResult == RAYCASTPATH_RESULT_SUCCESS)
            FUN_1424891f0(arLocation, PathNodeArray[PathNodeArray.size - 1].kLocation);
    }
    return eResult == RAYCASTPATH_RESULT_SUCCESS;

}
}   // namespace f4m_1411e3160
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
