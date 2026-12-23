#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"

class TESWorldSpace;
class TESObjectCELL;

// src: PC_PDB_2019 (BSPathingCell: the pathing system's cell interface)
class BSPathingCell
{
public:
    virtual ~BSPathingCell();
};

// src: PC_PDB_2019 (PathingCell: the game's pathing cell)
class PathingCell : public BSPathingCell
{
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetInteriorCell() const;
};

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> PathingCellPointer;

// src: PC_PDB_2019 (Pathing)
class Pathing
{
public:
    virtual bool IsCloseTo(const NiPoint3& arPointA, const PathingCellPointer& arCellA, const NiPoint3& arPointB, const PathingCellPointer& arCellB, float afDistance);
};

// Two points are close when both have a cell, the cells share the worldspace and the interior cell, and the points lie
// within the given distance of each other.
// src: PC_PDB_2019 0x14076b920
bool Pathing::IsCloseTo(const NiPoint3& arPointA, const PathingCellPointer& arCellA, const NiPoint3& arPointB, const PathingCellPointer& arCellB, float afDistance)
{
    if (arCellA.pPtr && arCellB.pPtr)
    {
        const PathingCell* pCellA = static_cast<const PathingCell*>(arCellA.pPtr);
        const PathingCell* pCellB = static_cast<const PathingCell*>(arCellB.pPtr);
        if (pCellA->GetWorldSpace() != pCellB->GetWorldSpace())
            return false;
        if (pCellA->GetInteriorCell() != pCellB->GetInteriorCell())
            return false;
        const NiPoint3 kOffset = arPointB - arPointA;
        if (kOffset.x * kOffset.x + kOffset.y * kOffset.y + kOffset.z * kOffset.z <= afDistance * afDistance)
            return true;
        return false;
    }
    return false;
}
