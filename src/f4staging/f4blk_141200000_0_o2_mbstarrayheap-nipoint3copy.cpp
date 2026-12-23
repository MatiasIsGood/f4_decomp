// src/f4staging/f4blk_141200000_0_o2_mbstarrayheap-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x141200930
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141200930 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern float DAT_142c48d60; // the pooled 1.0f the floor adjustment subtracts

// src: PDB 1.10.155 (class, base, member, method, parameter, local and enumerator names, layouts)

class BSPathingSolution;
class BSPathingLocation;
template <class TMapValue> class BSScrapArray;
template <class FirstType, class SecondType> struct BSTTuple;

namespace BSContainer
{
    // src: PDB 1.10.155 (enumerator names and values)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class CombatPathingSolution;

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor, operator[] and Clear with
// their parameters); a private stand-in until include/ has the template
template <class ElementType, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    ElementType& operator[](unsigned int aiIndex) { return static_cast<ElementType*>(this->QBuffer())[aiIndex]; }
    const ElementType& operator[](unsigned int aiIndex) const { return static_cast<const ElementType*>(this->QBuffer())[aiIndex]; }

    void Clear(bool abFreeMemory)
    {
        ElementType* item = static_cast<ElementType*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~ElementType();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

class BSPathingNode
{
public:
    NiPoint3 Location;
    uint8_t unknown00C[0x3C];
};

template <class TMapValue>
struct BSTSmartPointerIntrusiveRefCount;

template <class TMapValue, template <class> class TMapPolicy>
class BSTSmartPointer;

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
template <>
class BSTSmartPointer<class BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
{
public:
    operator BSPathingSolution*() const { return pPtr; }
    BSPathingSolution* operator->() const { return pPtr; }

    BSPathingSolution* pPtr;
};

// src: PDB 1.10.155 (base, members, the method and its parameters); a private stand-in until include/ has it
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
    uint8_t unknown004[0x8C];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    uint8_t unknown0A8[0x8];
};

class LocationNearPathFunctor;

// src: PDB 1.10.155 (base, members, the walk and its parameter); the segment's layout is a private stand-in
// until include/ has it: its members are read at their offsets by the walk's caller and by the closest-point
// helper, and are marked unproven in the note
class CombatPathingSolution
{
public:
    struct Segment
    {
        Segment(const NiPoint3& arStartLocation, const NiPoint3& arEndLocation, unsigned int aiNodeIndex, float afStartFraction)
        {
            startLocation = arStartLocation;
            endLocation = arEndLocation;
            nodeIndex = aiNodeIndex;
            startFraction = afStartFraction;
        }

        NiPoint3 startLocation;
        NiPoint3 endLocation;
        unsigned int nodeIndex;
        float startFraction;
    };

    // FUN_141200930: the walk over the path segments with the given functor
    BSContainer::ForEachResult FUN_141200930(const LocationNearPathFunctor& arFunctor) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fPosition;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its
// call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the captures' referents and the call operator's parameter, from the closure's own copy
// 0x1411fc370); a private stand-in until include/ has it
class LocationNearPathFunctor
{
public:
    // FUN_1411fc370 (src: PDB 1.10.155 <lambda>::operator())
    BSContainer::ForEachResult FUN_1411fc370(const CombatPathingSolution::Segment& arSegment) const;

    BSPathingLocation& targetLocation;
    const CombatPathingSolution& path;
    float& fMaxDistanceSquared;
    BSScrapArray<BSTTuple<NiPoint3, float> >& closestLocationArray;
};

// src: PDB 1.10.155 0x141200930 (function name, parameter name)
BSContainer::ForEachResult CombatPathingSolution::FUN_141200930(const LocationNearPathFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    NiPoint3A currentPathLocation;

    if (spPath && spPath->CurrentPathingNodes.size >= 2 && spPath->ComputeLocationFromParameter(fPosition, currentPathLocation))
    {
        float flooredPosition = static_cast<float>(static_cast<int>(fPosition)); // the floored path parameter, adjusted below before the start index is taken (the PDB lists no such local)
        if (!(fPosition - flooredPosition >= 0.0f))
            flooredPosition -= DAT_142c48d60;
        unsigned int startIndex = static_cast<unsigned int>(static_cast<int>(flooredPosition));
        for (unsigned int i = startIndex; i < spPath->CurrentPathingNodes.size - 1 && result == BSContainer::Continue; ++i)
        {
            float startFraction = (i == startIndex) ? fPosition - static_cast<float>(startIndex) : 0.0f; // Q14: the first segment's fraction, kept for the bytes (420 B with it, 426 B without; the PDB lists no such local)
            const NiPoint3* startLocation = (i == startIndex) ? static_cast<const NiPoint3*>(&currentPathLocation) : &spPath->CurrentPathingNodes[i].Location; // Q14: the segment's start point, kept for the bytes (420 B with it, 419 B without; the PDB lists no such local)
            const NiPoint3* endLocation = &spPath->CurrentPathingNodes[i + 1].Location; // Q14: the segment's end point, kept for the bytes (420 B either way, but without it the instruction scheduling differs; the PDB lists no such local)
            result = arFunctor.FUN_1411fc370(Segment(
                *startLocation,
                *endLocation,
                i,
                startFraction));
        }
    }
    return result;
}
}   // namespace f4m_141200930
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
