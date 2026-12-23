// src/f4staging/f4blk_140790000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140796c60
namespace f4m_140796c60 {
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);

// The base of all pathing requests.  src: PC_PDB_2019
class PathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();

    char pad008[0x138];
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T>
struct BSTSmartPointer {
    BSTSmartPointer() : pT(0) {}
    T* pT;
};

// A dynamic array.  src: PC_PDB_2019
// The allocator part of a BSTArray, built by its out-of-line constructor.  src: reasoned name
struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { FUN_141b10fd0(this); }
};

// The count part of a BSTArray, built by its out-of-line constructor.  src: reasoned name
struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
};

class BSPathingLOSGridMap;

// A pathing request that needs a line of sight.  src: PC_PDB_2019
class PathingRequestLOS : public PathingRequest {
public:
    PathingRequestLOS();

    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;  // 0x140
    BSTArray<NiPoint3> IgnoreLocations;                 // 0x148
    float fIgnoreLocationRadius;                        // 0x160
    NiPoint3 SearchCenter;                              // 0x164
    float fSearchCenterRadius;                          // 0x170
};

// src: PC_PDB_2019 0x140796c60
PathingRequestLOS::PathingRequestLOS() : fIgnoreLocationRadius(500.0f), fSearchCenterRadius(0.0f)
{
}
}   // namespace f4m_140796c60
