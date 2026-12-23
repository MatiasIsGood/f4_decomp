// src/f4staging/f4blk_141000000_4_f2_mbstarrayheap-bsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include <math.h>
#include <new>

// @f4 0x141004a40
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_141004a40 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141004a40 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout names of the stand-in types; gaps named by offset)

class Actor;
class CombatObject;
struct BSFastNavmeshEdgeHandle;
class BSNavmeshInfo;

// src: PDB 1.10.155 (members, the size, 0x10)
struct BSNavmeshTriHandle
{
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
    unsigned char unknown00a[0x6];
};

// src: PDB 1.10.155 (base, the size, 0x18, gap named by offset)
struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x58)
class CombatCoverEdge
{
public:
    unsigned int QCoverKey() const { return uiCoverKey; }

    BSNavmeshEdgeHandle hEdge;              // 00
    NiPoint3 VertexArray[2];                // 18
    NiPoint3 Normal;                        // 30
    NiPoint3 EdgeVector;                    // 3c
    float fLength;                          // 48
    unsigned int uiCoverKey;                // 4c
    unsigned short usCoverEdgeIndexArray[2]; // 50
};

// src: PDB 1.10.155 (enumeration)
enum ACTOR_STANCE
{
    STANCE_NORMAL = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5,
    STANCE_COUNT = 6
};

// src: PDB 1.10.155 (enumeration)
enum COVER_TYPE
{
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6,
    COVER_TYPE_COUNT = 7,
    COVER_TYPE_MASK = 0xffffff,
    COVER_PARTIAL = 2,
    COVER_NARROW = 3,
    COVER_FULL = 4,
    COVER_DIRECTION_LEFT = 0x40000000,
    COVER_DIRECTION_RIGHT = -2147483647 - 1,
    COVER_DIRECTION_MASK = -1073741824
};

// src: PDB 1.10.155 (class template, member)
template <class T0>
class CombatFlagsT
{
public:
    T0 Flags;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x8)
class CombatCoverData
{
public:
    COVER_TYPE eCoverType;                    // 00
    unsigned char ucMinCoverHeight;           // 04
    unsigned char ucMaxCoverHeight;           // 05
    CombatFlagsT<short> Flags;                // 06
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x18)
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];                    // 08
    float fLOSOffsetArray[2];                 // 10
};

class CombatCoverLocation;

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, the size, 0x10)
class CombatCoverSegment
{
public:
    CombatCoverSegment(float afStart, float afEnd)
    {
        pCoverLocation = 0;
        fStart = afStart;
        fEnd = afEnd;
    }
    CombatCoverSegment();
    void SetData(float afStart, float afEnd, CombatCoverLocation* apCoverLocation)
    {
        fStart = afStart;
        pCoverLocation = apCoverLocation;
        fEnd = afEnd;
    }

    CombatCoverLocation* pCoverLocation;      // 00
    float fStart;                             // 08
    float fEnd;                               // 0c
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: operator[], InsertUninitialized and Insert with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    bool InsertUninitialized(unsigned int aiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QBuffer(), this->QAllocSize(), aiIndex, sizeof(T));
    }

    bool Insert(unsigned int aiIndex, T&& amValue)
    {
        bool bResult = InsertUninitialized(aiIndex);
        if (bResult)
            new (&(*this)[aiIndex]) T(static_cast<T&&>(amValue));
        return bResult;
    }
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0xc0)
class CombatCoverLocation
{
public:
    float QCoverOffset() const { return fCoverOffset; }

    unsigned char unknown000[0x10];
    CombatCoverEdge CoverEdge;                // 10
    CombatCoverEdgeSegment CoverEdgeSegment;  // 68
    NiPoint3 CoverLocation;                   // 80
    NiPoint3 AttackLocation;                  // 8c
    NiPoint3 ThreatLocation;                  // 98
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor; // a4
    ACTOR_STANCE eActorStance;                // a8
    CombatFlagsT<int> Flags;                  // ac
    float fCoverOffset;                       // b0
    float fAttackOffset;                      // b4
    unsigned char ucMinHeight;                // b8
    unsigned char ucMaxHeight;                // b9
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x70)
class CombatCoverReservation
{
protected:
    void ReserveCoverSegment(CombatCoverLocation* apCoverLocation, unsigned int auiSegment, float afWidth);

public:

    CombatCoverEdge CoverEdge;                                      // 00
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray; // 58
};

// src: PC_PDB_2019 0x141004a40
void CombatCoverReservation::ReserveCoverSegment(CombatCoverLocation* apCoverLocation, unsigned int auiSegment, float afWidth)
{
    const float fOldStart = SegmentArray[auiSegment].fStart;
    const float fOldEnd = SegmentArray[auiSegment].fEnd;
    const float fHalfWidth = afWidth * 0.5f;
    SegmentArray[auiSegment].SetData(apCoverLocation->QCoverOffset() - fHalfWidth, apCoverLocation->QCoverOffset() + fHalfWidth, apCoverLocation);
    if (fabsf(apCoverLocation->fCoverOffset + fHalfWidth - fOldEnd) > 0.1f)
        SegmentArray.Insert(auiSegment + 1, CombatCoverSegment(apCoverLocation->fCoverOffset + fHalfWidth, fOldEnd));
    if (fabsf(apCoverLocation->fCoverOffset - fHalfWidth - fOldStart) > 0.1f)
        SegmentArray.Insert(auiSegment, CombatCoverSegment(fOldStart, apCoverLocation->fCoverOffset - fHalfWidth));
}
}   // namespace f4m_141004a40
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
