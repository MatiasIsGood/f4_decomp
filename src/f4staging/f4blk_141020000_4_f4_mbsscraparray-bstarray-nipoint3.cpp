// src/f4staging/f4blk_141020000_4_f4_mbsscraparray-bstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x141024fc0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141024fc0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

float FUN_141b8f780(const NiPoint3* apPoint) throw();   // NiPoint3::GetZAngleFromVector

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern const float DAT_14371d258;      // the half size of a cluster's box in the other axes

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        InitialReserve(kAllocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 (CombatMathUtilities::Box)
    class Box
    {
    public:
        char cData[0x60];
    };

    void CreateBoundingBox(const BSScrapArray<NiPoint3>& arPoints, float afHeading, const NiPoint3& arExtents, Box& arBox) throw();
}
class CombatClusterMember;

// The members' lambda of Update: sums the weighted positions and collects the points.
struct ClusterGatherFunctor
{
    NiPoint3& rClusterHeading;
    NiPoint3& rActorHeading;
    BSScrapArray<NiPoint3>& rPoints;
    float& rftotalWeight;
};

// The lambda's wrapper as the member loop takes it.
struct ClusterGatherVisitor
{
    ClusterGatherFunctor* pFunctor;
};

void FUN_1410356b0(void* apMembers, ClusterGatherVisitor* apVisitor) throw();

// src: PC_PDB_2019 (CombatCluster: the member count at 0x20, the box at 0x30, the angle at 0x90)
class CombatCluster
{
public:
    void Update();

    char cData00[0x10];
    char MemberArray[0x10];               // 0x10
    unsigned int uiMemberCount;        // 0x20 (the member array's size)
    char cData24[0x0c];
    CombatMathUtilities::Box Box;     // 0x30
    float fHeading;                      // 0x90
};

// Recomputes the cluster's center, facing and bounding box from its members.
// src: PC_PDB_2019 0x141024fc0
void CombatCluster::Update()
{
    NiPoint3 actorHeadingVector(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
    NiPoint3 clusterHeadingVector(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
    float ftotalWeight = 0.0f;
    BSScrapArray<NiPoint3> locationArray(uiMemberCount);
    {
        ClusterGatherFunctor kFunctor = { clusterHeadingVector, actorHeadingVector, locationArray, ftotalWeight };
        ClusterGatherVisitor kVisitor = { &kFunctor };
        FUN_1410356b0(MemberArray, &kVisitor);
    }
    const float fScale = 1.0f / ftotalWeight;
    clusterHeadingVector.x *= fScale;
    clusterHeadingVector.y *= fScale;
    clusterHeadingVector.z *= fScale;
    fHeading = FUN_141b8f780(&clusterHeadingVector);
    CombatMathUtilities::CreateBoundingBox(locationArray, fHeading, NiPoint3(DAT_14371d258, DAT_14371d258, DAT_14371d258), Box);
}
}   // namespace f4m_141024fc0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
