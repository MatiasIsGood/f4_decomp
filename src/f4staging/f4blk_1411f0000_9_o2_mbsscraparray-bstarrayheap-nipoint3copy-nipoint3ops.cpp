// src/f4staging/f4blk_1411f0000_9_o2_mbsscraparray-bstarrayheap-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include <type_traits>

// @f4 0x1411f9300
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1411f9300 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class MovementMessage;
class BSPathingSolution;

// src: PDB 1.10.155 (node and action types); location is the node's first member
class BSPathingNode
{
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 (solution pointer type and pointer layout)
template <>
class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingSolution* pPtr;
};

// src: PDB 1.10.155 (base, node array and methods)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    bool ComputeLocationFromParameter(float parameter, NiPoint3A& location) const;

    BSPathingNode* GetLastNode()
    {
        if (CurrentPathingNodes.size == 0)
            return nullptr;
        return &static_cast<BSPathingNode*>(CurrentPathingNodes.QBuffer())[CurrentPathingNodes.size - 1];
    }

    // src: inferred boundary of the unmodeled state before CurrentPathingNodes
    std::aligned_storage<0x8c, 4>::type pathState;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

// src: PDB 1.10.155 (tuple type and member names)
template <class T, class U>
struct BSTTuple
{
    T First;
    U Second;
};

// src: PDB 1.10.155 (scrap array and allocator)
void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    void Release()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    bool InitialReserve(unsigned int count)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T));
    }

    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->QBuffer())[index];
    }
};

// src: PC_PDB_2019 (solution fields)
class CombatPathingSolution
{
public:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fPosition;
};

// src: reasoned name for the path segment visitor; members are its reference captures
struct NearPathSegmentVisitor
{
    NearPathSegmentVisitor(BSPathingLocation& location, const CombatPathingSolution& path,
                           float& maxDistanceSquared, BSScrapArray<BSTTuple<NiPoint3, float>>& closestLocations)
        : location(location), path(path), maxDistanceSquared(maxDistanceSquared), closestLocations(closestLocations)
    {
    }

    BSPathingLocation& location;
    const CombatPathingSolution& path;
    float& maxDistanceSquared;
    BSScrapArray<BSTTuple<NiPoint3, float>>& closestLocations;
};

void FUN_141200930(const CombatPathingSolution& path, const NearPathSegmentVisitor& visitor);

// src: PC_PDB_2019 0x1410b4720
class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& location, const NiPoint3& point);
};

class CombatPathUtilities
{
public:
    static bool CheckLocationNearPath(const CombatPathingSolution& arPath, BSPathingLocation& arLocation,
                                      float afDistance, NiPoint3& arClosestLocation);
};

// src: PC_PDB_2019 0x1411f9300
bool CombatPathUtilities::CheckLocationNearPath(const CombatPathingSolution& arPath, BSPathingLocation& arLocation,
                                              float afDistance, NiPoint3& arClosestLocation)
{
    bool found = false;
    __declspec(align(16)) NiPoint3A currentPathLocation;
    if (arPath.spPath.pPtr && arPath.spPath.pPtr->CurrentPathingNodes.size >= 2 &&
        arPath.spPath.pPtr->ComputeLocationFromParameter(arPath.fPosition, currentPathLocation))
    {
        const NiPoint3 lastLocation = arPath.spPath.pPtr->GetLastNode()->Location.Location;
        NiPoint3 direction = lastLocation;
        direction.z -= currentPathLocation.z;
        direction.x -= currentPathLocation.x;
        direction.y -= currentPathLocation.y;
        const float lengthSquared = direction.Dot(direction);
        // Q14: Keep the component products separate before summing the projection.
        NiPoint3 offset;
        offset.x = arLocation.Location.x - currentPathLocation.x;
        offset.z = arLocation.Location.z - currentPathLocation.z;
        offset.y = arLocation.Location.y - currentPathLocation.y;
        direction.x *= offset.x;
        direction.y *= offset.y;
        direction.z *= offset.z;
        const float projection = (direction.y + direction.x + direction.z) / lengthSquared;
        if (projection >= 0.0f && !(projection > 1.0f))
        {
            float fmaxDistanceSquared = afDistance * afDistance;
            BSScrapArray<BSTTuple<NiPoint3, float>> closestLocationArray;
            FUN_141b10d00(&closestLocationArray);
            closestLocationArray.InitialReserve(16);
            FUN_141200930(arPath, NearPathSegmentVisitor(arLocation, arPath, fmaxDistanceSquared, closestLocationArray));

            for (unsigned int index = 0; index < closestLocationArray.size; ++index)
            {
                if (found)
                    break;

                found = CombatUtilities::CheckNavmeshLineOfSight(arLocation, closestLocationArray[index].First);
                arClosestLocation = found ? closestLocationArray[index].First : arClosestLocation;
            }
            closestLocationArray.Release();
        }
    }
    return found;
}
}   // namespace f4m_1411f9300
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
