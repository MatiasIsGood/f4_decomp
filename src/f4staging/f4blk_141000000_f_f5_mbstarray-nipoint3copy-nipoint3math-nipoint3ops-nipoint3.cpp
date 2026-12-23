// src/f4staging/f4blk_141000000_f_f5_mbstarray-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <new>

// @f4 0x14100f050
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NDEBUG")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14100f050 {
// Names and layouts: src: PC_PDB_2019
#define NDEBUG
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

enum COVER_TYPE : int
{
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6,
};

template <class T>
__forceinline T BSMin(T a, T b) { return a < b ? a : b; }

template <class T>
__forceinline T BSMax(T a, T b) { return a > b ? a : b; }

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    bool Check(T aFlag) const { return (Flags & aFlag) != 0; }
    void Set(T aFlag, bool abSet)
    {
        if (abSet)
            Flags = static_cast<T>(Flags | aFlag);
        else
            Flags = static_cast<T>(Flags & ~aFlag);
    }

    T Flags;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const T1& a1, const T2& a2) : first(a1), second(a2) {}
    T1 first;
    T2 second;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    void Deallocate();

    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return uiUsingInternalBuffer ? static_cast<void*>(&Buffer.InternalA[0]) : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? static_cast<const void*>(&Buffer.InternalA[0]) : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator()
    {
        Core.Initialize();
    }
    ~BSTSmallArrayHeapAllocator() {}

    unsigned int QAllocSize() const { return Core.QAllocSize(); }
    void* QBuffer() { return Core.QBuffer(); }
    const void* QBuffer() const { return Core.QBuffer(); }
    void Deallocate() { Core.Deallocate(); }

    BSTSmallArrayHeapAllocatorCore Core;
    unsigned char BufferSpaceExtension[N - 8];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const T* operator->() const { return p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (this->Core.uiUsingInternalBuffer || this->Core.Buffer.pExternal)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
    const T* QBuffer() const { return static_cast<const T*>(Allocator::QBuffer()); }
    unsigned int QSize() const { return this->size; }

    T& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    const_iterator begin() const { return const_iterator(this->size == 0 ? 0 : QBuffer()); }
    const_iterator end() const { return const_iterator(this->size == 0 ? 0 : QBuffer() + this->size); }

    unsigned int Add(const T& arVal);

    template <class A1, class A2, class A3, class A4, class A5>
    unsigned int Add(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5);

    template <class A1, class A2>
    __forceinline unsigned int Emplace2(const A1& a1, const A2& a2)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pDest = &QBuffer()[uiIndex];
            if (pDest)
            {
                new (pDest) T(a1, a2);
            }
        }
        return uiIndex;
    }

    template <class A1, class A2, class A3, class A4, class A5>
    __forceinline unsigned int Emplace5(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pDest = &QBuffer()[uiIndex];
            if (pDest)
            {
                new (pDest) T(a1, a2, a3, a4, a5);
            }
        }
        return uiIndex;
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
public:
};

struct BSNavmeshCoverEdgeBase
{
    struct BitMask
    {
        unsigned int uiMask;
        unsigned int uiStart;
        unsigned int uiBits;
        unsigned int uiShift;
    };
};

extern BSNavmeshCoverEdgeBase::BitMask DAT_1438a55c8;    // HEIGHT_MASK
extern BSNavmeshCoverEdgeBase::BitMask DAT_1438a55d8[2]; // CONTINUOUS_MASK[2]
extern BSNavmeshCoverEdgeBase::BitMask DAT_1438a5628[2]; // LOS_MASK[2]
extern BSNavmeshCoverEdgeBase::BitMask DAT_1438a5648[2]; // EXTEND_EDGE_MASK[2]
extern const unsigned char DAT_14302faf5;                // LEDGE_COVER_HEIGHT (16)
extern const float DAT_14302fb00;                        // VERTEX_POSITION_MULT (1/65535)
extern float DAT_1437201b0;                              // fCombatCoverEdgeOffset
extern const float DAT_142c48d68;                        // NI_INFINITY (FLT_MAX)
extern const float DAT_142c4caf0;                        // FPERROR (0.0001f)

class BSNavmeshCoverEdge : public BSNavmeshCoverEdgeBase
{
public:
    unsigned char QHeight() const { return static_cast<unsigned char>(uiData & DAT_1438a55c8.uiMask); }
    unsigned int QContinuous() const { return uiData & (DAT_1438a55d8[0].uiMask | DAT_1438a55d8[1].uiMask); }
    unsigned int QContinuous(unsigned int auiEnd) const { return uiData & DAT_1438a55d8[auiEnd].uiMask; }
    unsigned int QHasLOS() const { return uiData & (DAT_1438a5628[0].uiMask | DAT_1438a5628[1].uiMask); }
    unsigned int QHasLOS(unsigned int auiEnd) const { return uiData & DAT_1438a5628[auiEnd].uiMask; }
    unsigned int QLOSDistance(unsigned int auiEnd) const { return (uiData & DAT_1438a5628[auiEnd].uiMask) >> DAT_1438a5628[auiEnd].uiShift; }
    unsigned int QExtendEdge(unsigned int auiEnd) const { return (uiData & DAT_1438a5648[auiEnd].uiMask) >> DAT_1438a5648[auiEnd].uiShift; }
    float QVertexPosition(unsigned int auiEnd) const { return static_cast<float>(usVertexArray[auiEnd]) * DAT_14302fb00; }

    unsigned short usVertexArray[2]; // +0x00
    unsigned int uiData;             // +0x04
};

class BSNavmeshVertex
{
public:
    NiPoint3 Location;
};

class BSNavmesh
{
public:
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausIndex) const;
    NiPoint3 GetVertexLocation(unsigned short ausIndex) const { return pVertices[ausIndex].Location; }

    unsigned char pad00[0x10];
    BSNavmeshVertex* pVertices; // +0x10
    unsigned char pad18[0x1f0];
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;     // +0x00
    unsigned short usTriIdx; // +0x08
    unsigned char pad0A[0x6];
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;          // +0x10
    unsigned char pad14[0x4];
};

struct BSNavmeshTriHandle
{
    BSNavmeshTriHandle& operator=(const BSNavmeshTriHandle& r)
    {
        pNavMeshInfo = r.pNavMeshInfo;
        usTriIdx = r.usTriIdx;
        return *this;
    }

    void* pNavMeshInfo;      // +0x00
    unsigned short usTriIdx; // +0x08
    unsigned char pad0A[0x6];
};

struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
    BSNavmeshEdgeHandle& operator=(const BSNavmeshEdgeHandle& r)
    {
        BSNavmeshTriHandle::operator=(r);
        iEdgeIndex = r.iEdgeIndex;
        return *this;
    }

    int iEdgeIndex;          // +0x10
    unsigned char pad14[0x4];
};

class CombatNavmeshCoverEdge
{
public:
    NiPoint3 VertexArray[2];         // +0x00
    BSFastNavmeshEdgeHandle hEdge;   // +0x18
    unsigned int uiCoverKey;         // +0x30
    unsigned short usCoverEdgeIndex; // +0x34
};

class CombatCoverEdge
{
public:
    // Q14: same-TU callee CombatCoverEdge::CombatCoverEdge (0x1410085b0) does not escape vertex refs
    __declspec(noalias) CombatCoverEdge(
        const BSFastNavmeshEdgeHandle& arEdge,
        unsigned short ausStartIndex,
        unsigned short ausEndIndex,
        const NiPoint3& arStartVertex,
        const NiPoint3& arEndVertex);

    __forceinline CombatCoverEdge& operator=(const CombatCoverEdge& r)
    {
        hEdge = r.hEdge;
        VertexArray[0] = r.VertexArray[0];
        VertexArray[1] = r.VertexArray[1];
        Normal = r.Normal;
        EdgeVector = r.EdgeVector;
        fLength = r.fLength;
        uiCoverKey = r.uiCoverKey;
        usCoverEdgeIndexArray[0] = r.usCoverEdgeIndexArray[0];
        usCoverEdgeIndexArray[1] = r.usCoverEdgeIndexArray[1];
        return *this;
    }

    BSNavmeshEdgeHandle hEdge;               // +0x00
    NiPoint3 VertexArray[2];                 // +0x18
    NiPoint3 Normal;                         // +0x30
    NiPoint3 EdgeVector;                     // +0x3c
    float fLength;                           // +0x48
    unsigned int uiCoverKey;                 // +0x4c
    unsigned short usCoverEdgeIndexArray[2]; // +0x50
};

class CombatCoverData
{
public:
    CombatCoverData() {}
    CombatCoverData(COVER_TYPE aeType, unsigned char aucMinH, unsigned char aucMaxH)
        : eCoverType(aeType), Flags(0)
    {
        ucMinCoverHeight = aucMinH;
        ucMaxCoverHeight = aucMaxH;
    }

    COVER_TYPE eCoverType;          // +0x00
    unsigned char ucMinCoverHeight; // +0x04
    unsigned char ucMaxCoverHeight; // +0x05
    CombatFlagsT<short> Flags;      // +0x06
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    CombatCoverEdgeSegment() {}
    CombatCoverEdgeSegment(const CombatCoverData& arData, float afStart, float afEnd, float afLeftLOS, float afRightLOS)
        : CombatCoverData(arData)
    {
        fOffsetArray[0] = afStart;
        fOffsetArray[1] = afEnd;
        fLOSOffsetArray[0] = afLeftLOS;
        fLOSOffsetArray[1] = afRightLOS;
    }

    float fOffsetArray[2];    // +0x08
    float fLOSOffsetArray[2]; // +0x10
};

class CombatCoverSearchData
{
public:
    COVER_TYPE GetCoverType(unsigned char aucHeight, float afLength) const;

    unsigned char GetCoverHeight(COVER_TYPE aeType) const
    {
        unsigned char ucHeight = 0xFF;
        switch (aeType)
        {
        case COVER_LEDGE:
            if (ucActorCrouchCoverHeight < ucActorStandCoverHeight)
                ucHeight = DAT_14302faf5;
            break;
        case COVER_CROUCH:
            ucHeight = ucActorVeryLowCoverHeight;
            break;
        case COVER_VERY_LOW:
            if (ucActorVeryLowCoverHeight >= ucActorLowCoverHeight)
                ucHeight = ucActorLowCoverHeight;
            break;
        case COVER_LOW:
            ucHeight = ucActorLowCoverHeight;
            break;
        case COVER_MID:
            ucHeight = ucActorMidCoverHeight;
            break;
        case COVER_HIGH:
            ucHeight = ucActorHighCoverHeight;
            break;
        }
        return ucHeight;
    }

    float QActorWidth() const { return fActorRadius * 2.0f; }

    float QActorAttackOffset(COVER_TYPE aeType) const
    {
        return (aeType == COVER_HIGH) ? fActorHighAttackOffset : fActorLowAttackOffset;
    }

    __forceinline bool CheckUseCoverType(COVER_TYPE aeType) const
    {
        return GetCoverHeight(aeType) < 0xFF &&
            (Flags.Check(0x800) ? (aeType >= COVER_HIGH) : (Flags.Check(5) || aeType >= COVER_VERY_LOW));
    }

    bool CheckUseEdges(const CombatCoverData& arData) const
    {
        return Flags.Check(5) && arData.eCoverType >= COVER_MID;
    }

    bool CheckUseEdgeMiddle(const CombatCoverData& arData) const
    {
        return (Flags.Check(2) || arData.eCoverType < COVER_MID) && !arData.Flags.Check(4);
    }

    __forceinline float GetEdgeOffset(const CombatCoverEdgeSegment& arSegment, unsigned int auiEdge) const
    {
        float fResult = DAT_142c48d68;
        if (arSegment.fLOSOffsetArray[auiEdge] < DAT_142c48d68)
        {
            float fOffset = Flags.Check(0x10000) ? QActorAttackOffset(arSegment.eCoverType) : (fActorRadius + DAT_1437201b0);
            float fBase = Flags.Check(0x10000) ? arSegment.fLOSOffsetArray[auiEdge] : arSegment.fOffsetArray[auiEdge];

            if (arSegment.Flags.Check(4))
            {
                fResult = (arSegment.fOffsetArray[1] + arSegment.fOffsetArray[0]) * 0.5f;
            }
            else if (auiEdge == 0)
            {
                fResult = BSMin(fBase + fOffset, (arSegment.fOffsetArray[1] - fActorRadius) - DAT_142c4caf0);
            }
            else
            {
                fResult = BSMax(fBase - fOffset, (arSegment.fOffsetArray[0] + fActorRadius) + DAT_142c4caf0);
            }

            if (!arSegment.Flags.Check(4))
            {
                float fDist = (auiEdge == 0) ? fResult : (arSegment.fOffsetArray[1] - fResult);
                if (fDist < fActorRadius)
                    fResult = DAT_142c48d68;
            }
        }
        return fResult;
    }

    unsigned int hActor;                        // +0x00
    CombatFlagsT<int> Flags;                    // +0x04
    unsigned char pad08[0x10];
    float fActorRadius;                         // +0x18
    float fActorHighAttackOffset;               // +0x1c
    float fActorLowAttackOffset;                // +0x20
    float fActorSpeed;                          // +0x24
    unsigned char ucActorMinCoverHeight;        // +0x28
    unsigned char ucActorVeryLowCoverHeight;    // +0x29
    unsigned char ucActorLowCoverHeight;        // +0x2a
    unsigned char ucActorLowNarrowCoverHeight;  // +0x2b
    unsigned char ucActorMidCoverHeight;        // +0x2c
    unsigned char ucActorHighCoverHeight;       // +0x2d
    unsigned char ucActorStandCoverHeight;      // +0x2e
    unsigned char ucActorCrouchCoverHeight;     // +0x2f
    unsigned char pad30[0x48];
};

namespace BSNavmeshCoverUtilities
{
    unsigned short FindContinuousEdgeExtent(const BSNavmesh* apNavMesh, unsigned short ausEdgeIndex, unsigned int auiDir);
    float GetVertexPosition(const BSNavmeshCoverEdge& arEdge, unsigned int auiVertex);
}

namespace
{
    class CoverSegment : public CombatCoverData
    {
    public:
        CoverSegment(unsigned short ausStart, unsigned short ausEnd, COVER_TYPE aeType, unsigned char aucMinH, unsigned char aucMaxH)
            : CombatCoverData(aeType, aucMinH, aucMaxH), usStartIndex(ausStart), usEndIndex(ausEnd)
        {
        }

        unsigned short usStartIndex; // +0x08
        unsigned short usEndIndex;   // +0x0a
    };

    class CoverHeightArray : public BSTSmallArray<BSTTuple<unsigned char, float>, 64>
    {
    public:
        CoverHeightArray() : ucMinHeight(0xFF), ucMaxHeight(0) {}

        void AddHeight(unsigned char aucHeight, float afLength)
        {
            Emplace2(aucHeight, afLength);
            ucMinHeight = BSMin(ucMinHeight, aucHeight);
            ucMaxHeight = BSMax(ucMaxHeight, aucHeight);
        }

        unsigned char ucMinHeight; // +0x210
        unsigned char ucMaxHeight; // +0x211
    };

    template <class T>
    struct BetweenFunctor
    {
        BetweenFunctor(T aMin, T aMax) : MinValue(aMin), MaxValue(aMax) {}
        bool operator()(T aVal) const { return aVal >= MinValue && aVal <= MaxValue; }
        bool TestRange(T aMin, T aMax) const { return aMin <= MaxValue && aMax >= MinValue; }
        T MinValue;
        T MaxValue;
    };

    template <class T>
    struct EqualFunctor
    {
        EqualFunctor(T aVal) : Value(aVal) {}
        bool operator()(T aVal) const { return aVal == Value; }
        bool TestRange(T aMin, T aMax) const { return aMin <= Value && aMax >= Value; }
        T Value;
    };

    template <class T>
    struct GreaterOrEqualFunctor
    {
        GreaterOrEqualFunctor(T aVal) : Value(aVal) {}
        bool operator()(T aVal) const { return aVal >= Value; }
        bool TestRange(T aMin, T aMax) const { (void)aMin; return aMax >= Value; }
        T Value;
    };

    template <class HeightPred, class LengthPred>
    __forceinline void FindCoverSegments(
        const CombatCoverSearchData& arSearchData,
        const CoverHeightArray& arHeights,
        COVER_TYPE aeCoverType,
        unsigned short ausBaseIndex,
        const HeightPred& arHeightPred,
        const LengthPred& arLengthPred,
        BSTSmallArray<CoverSegment, 32>& arSegments)
    {
        if (!arSearchData.CheckUseCoverType(aeCoverType))
            return;
        if (!arHeightPred.TestRange(arHeights.ucMinHeight, arHeights.ucMaxHeight))
            return;

        unsigned short usStart = 0xFFFF;
        unsigned char ucMin = 0xFF;
        unsigned char ucMax = 0;
        float fLen = 0.0f;
        for (unsigned short i = 0; i < arHeights.QSize() + 1; ++i)
        {
            unsigned char h = 0;
            if (i < arHeights.QSize() && (h = arHeights[i].first) != 0 && arHeightPred(h))
            {
                usStart = BSMin(usStart, i);
                ucMin = BSMin(ucMin, h);
                ucMax = BSMax(ucMax, h);
                fLen += arHeights[i].second;
            }
            else if (usStart != 0xFFFF)
            {
                if (arLengthPred(fLen))
                {
                    arSegments.Emplace5(
                        static_cast<unsigned short>(ausBaseIndex + usStart),
                        static_cast<unsigned short>(ausBaseIndex + static_cast<unsigned short>(i - 1)),
                        aeCoverType,
                        ucMin,
                        ucMax);
                }
                usStart = 0xFFFF;
                ucMin = 0xFF;
                ucMax = 0;
                fLen = 0.0f;
            }
        }
    }
}

class CombatCoverUtilities
{
protected:
    static bool FindCoverEdgeSegments(
        const CombatCoverSearchData& arSearchData,
        const CombatNavmeshCoverEdge& arNavmeshEdge,
        CombatCoverEdge& arCoverEdge,
        BSTSmallArray<CombatCoverEdgeSegment, 16>& arCoverEdgeSegmentArray);
};

// src: PC_PDB_2019 0x14100f050
bool CombatCoverUtilities::FindCoverEdgeSegments(
    const CombatCoverSearchData& arSearchData,
    const CombatNavmeshCoverEdge& arNavmeshEdge,
    CombatCoverEdge& arCoverEdge,
    BSTSmallArray<CombatCoverEdgeSegment, 16>& arCoverEdgeSegmentArray)
{
    BSNavmesh* pNavMesh = arNavmeshEdge.hEdge.pNavMesh;
    unsigned short usCoverEdgeIndex = arNavmeshEdge.usCoverEdgeIndex;
    const BSNavmeshCoverEdge& rStartEdge = pNavMesh->QCoverEdge(usCoverEdgeIndex);
    BSTSmallArray<CoverSegment, 32> segmentArray;

    if (rStartEdge.QContinuous())
    {
        unsigned short usEndIndex = BSNavmeshCoverUtilities::FindContinuousEdgeExtent(pNavMesh, usCoverEdgeIndex + 1, 1);
        const BSNavmeshCoverEdge& rEndEdge = pNavMesh->QCoverEdge(usEndIndex);

        {
            NiPoint3 coverEdgeVertexArray[2];
            coverEdgeVertexArray[0] = pNavMesh->pVertices[rStartEdge.usVertexArray[0]].Location;
            coverEdgeVertexArray[1] = pNavMesh->pVertices[rEndEdge.usVertexArray[1]].Location;
            arCoverEdge = CombatCoverEdge(
                arNavmeshEdge.hEdge,
                usCoverEdgeIndex,
                usEndIndex,
                coverEdgeVertexArray[0],
                coverEdgeVertexArray[1]);
        }

        if (arCoverEdge.fLength >= arSearchData.fActorRadius)
        {
            CoverHeightArray heightArray;
            for (unsigned short usIdx = usCoverEdgeIndex; usIdx <= usEndIndex; ++usIdx)
            {
                const BSNavmeshCoverEdge& rEdge = pNavMesh->QCoverEdge(usIdx);
                unsigned char ucHeight = rEdge.QHeight();
                float fEdgeLength = arCoverEdge.fLength;
                float fPos1 = BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 1);
                float fPos0 = BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 0);
                heightArray.AddHeight(ucHeight, (fPos1 - fPos0) * fEdgeLength);
            }

            FindCoverSegments(arSearchData, heightArray, COVER_LEDGE, usCoverEdgeIndex,
                EqualFunctor<unsigned char>(DAT_14302faf5),
                GreaterOrEqualFunctor<float>(arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_CROUCH, usCoverEdgeIndex,
                BetweenFunctor<unsigned char>(arSearchData.ucActorMinCoverHeight, arSearchData.ucActorVeryLowCoverHeight),
                GreaterOrEqualFunctor<float>(arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_VERY_LOW, usCoverEdgeIndex,
                BetweenFunctor<unsigned char>(arSearchData.ucActorLowCoverHeight, arSearchData.ucActorVeryLowCoverHeight),
                GreaterOrEqualFunctor<float>(arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_LOW, usCoverEdgeIndex,
                BetweenFunctor<unsigned char>(arSearchData.ucActorLowCoverHeight, static_cast<unsigned char>(arSearchData.ucActorMidCoverHeight - 1)),
                GreaterOrEqualFunctor<float>(arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_MID, usCoverEdgeIndex,
                BetweenFunctor<unsigned char>(arSearchData.ucActorLowNarrowCoverHeight, static_cast<unsigned char>(arSearchData.ucActorLowCoverHeight - 1)),
                BetweenFunctor<float>(arSearchData.fActorRadius, arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_MID, usCoverEdgeIndex,
                GreaterOrEqualFunctor<unsigned char>(arSearchData.ucActorLowCoverHeight),
                GreaterOrEqualFunctor<float>(arSearchData.fActorRadius), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_HIGH, usCoverEdgeIndex,
                GreaterOrEqualFunctor<unsigned char>(arSearchData.ucActorHighCoverHeight),
                GreaterOrEqualFunctor<float>(arSearchData.fActorRadius), segmentArray);
        }
    }
    else
    {
        unsigned char ucHeight = rStartEdge.QHeight();
        NiPoint3 coverEdgeVertexArray[2];
        coverEdgeVertexArray[0] = pNavMesh->pVertices[rStartEdge.usVertexArray[0]].Location;
        coverEdgeVertexArray[1] = pNavMesh->pVertices[rStartEdge.usVertexArray[1]].Location;

        COVER_TYPE eCoverType = arSearchData.GetCoverType(ucHeight, (coverEdgeVertexArray[1] - coverEdgeVertexArray[0]).Length());
        if (eCoverType != COVER_NONE && arSearchData.CheckUseCoverType(eCoverType))
        {
            arCoverEdge = CombatCoverEdge(
                arNavmeshEdge.hEdge,
                usCoverEdgeIndex,
                usCoverEdgeIndex,
                coverEdgeVertexArray[0],
                coverEdgeVertexArray[1]);

            if (arCoverEdge.fLength >= arSearchData.fActorRadius)
            {
                segmentArray.Add(usCoverEdgeIndex, usCoverEdgeIndex, eCoverType, ucHeight, ucHeight);
                if (eCoverType == COVER_VERY_LOW)
                {
                    segmentArray.Add(usCoverEdgeIndex, usCoverEdgeIndex, COVER_LOW, ucHeight, ucHeight);
                }
                if ((eCoverType == COVER_VERY_LOW || eCoverType == COVER_LOW || eCoverType == COVER_HIGH) &&
                    rStartEdge.QHasLOS() &&
                    (arSearchData.ucActorMidCoverHeight < 0xFF && !arSearchData.Flags.Check(0x800)))
                {
                    segmentArray.Add(usCoverEdgeIndex, usCoverEdgeIndex, COVER_MID, ucHeight, ucHeight);
                }
            }
        }
    }

    for (BSTSmallArray<CoverSegment, 32>::const_iterator pSeg = segmentArray.begin(), pEnd = segmentArray.end(); pSeg != pEnd; ++pSeg)
    {
        const BSNavmeshCoverEdge& rFirst = pNavMesh->QCoverEdge(pSeg->usStartIndex);
        const BSNavmeshCoverEdge& rLast = pNavMesh->QCoverEdge(pSeg->usEndIndex);

        float fStartFrac = rFirst.QContinuous(0) ? rFirst.QVertexPosition(0) : 0.0f;
        float fEndFrac = rLast.QContinuous(1) ? rLast.QVertexPosition(1) : 1.0f;

        float fEdgeLen = arCoverEdge.fLength;
        float fStart = fEdgeLen * fStartFrac;
        float fEnd = fEdgeLen * fEndFrac;
        float fSegLen = fEnd - fStart;
        if (fSegLen < arSearchData.fActorRadius)
            continue;

        short sFlags = (arSearchData.QActorWidth() > fSegLen) ? 4 : 0;
        // Q14: 2-end loop preserves 4 -> 8 -> 0x10 flag evaluation order with 16-bit mask ops
        for (unsigned int uiEnd = 0; uiEnd < 2; ++uiEnd)
        {
            if (uiEnd == 0)
                sFlags |= rFirst.QExtendEdge(0) ? 8 : 0;
            else
                sFlags |= rLast.QExtendEdge(1) ? 0x10 : 0;
        }

        float fRightLOS = rLast.QHasLOS(1) ? (fEnd + static_cast<float>(rLast.QLOSDistance(1))) : DAT_142c48d68;
        float fLeftLOS = rFirst.QHasLOS(0) ? (fStart - static_cast<float>(rFirst.QLOSDistance(0))) : DAT_142c48d68;

        CombatCoverData kCoverData = *pSeg;
        kCoverData.Flags.Flags = sFlags;

        CombatCoverEdgeSegment coverEdgeSegment(kCoverData, fStart, fEnd, fLeftLOS, fRightLOS);

        if (arSearchData.CheckUseEdges(coverEdgeSegment))
        {
            float fLeftAttack = arSearchData.GetEdgeOffset(coverEdgeSegment, 0);
            float fRightAttack = arSearchData.GetEdgeOffset(coverEdgeSegment, 1);

            bool bRightValid = (fRightAttack >= coverEdgeSegment.fOffsetArray[0] && fRightAttack <= coverEdgeSegment.fOffsetArray[1]);
            bool bLeftValid = (fLeftAttack >= coverEdgeSegment.fOffsetArray[0] && fLeftAttack <= coverEdgeSegment.fOffsetArray[1]);
            coverEdgeSegment.Flags.Set(1, bLeftValid);
            coverEdgeSegment.Flags.Set(2, bRightValid);

            if (coverEdgeSegment.Flags.Check(1) || coverEdgeSegment.Flags.Check(2) || arSearchData.CheckUseEdgeMiddle(coverEdgeSegment))
            {
                arCoverEdgeSegmentArray.Add(coverEdgeSegment);
            }
        }
        else if (!coverEdgeSegment.Flags.Check(4))
        {
            arCoverEdgeSegmentArray.Add(coverEdgeSegment);
        }
    }

    return arCoverEdgeSegmentArray.QSize() > 0;
}
}   // namespace f4m_14100f050
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
