// src/f4staging/f4blk_141000000_c_f2_mnipoint3copy-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x14100ce70
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14100ce70 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern float DAT_142c48d68; // the large distance constant

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const = 0;

    bool GetEdgeForCoverEdge(uint16_t ausCoverIndex, uint16_t& arusTriangle, int& ariEdge) const;
};

class BSNavmeshInfo {
public:
    uint64_t unk00;           // 0x00
    uint64_t unk08;           // 0x08
    uint64_t unk10;           // 0x10
    uint64_t unk18;           // 0x18
    uint64_t unk20;           // 0x20
    uint64_t unk28;           // 0x28
    uint64_t unk30;           // 0x30
    uint64_t unk38;           // 0x38
    BSNavmesh* pNavmesh;      // 0x40
};

class BSNavmeshEdgeHandle {
public:
    BSNavmeshInfo* pNavmeshInfo; // 0x00
    uint64_t unk08;              // 0x08
    uint64_t unk10;              // 0x10
};

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;          // 0x00
    NiPoint3 VertexArray[2];            // 0x18
    NiPoint3 Normal;                    // 0x30
    NiPoint3 EdgeVector;                // 0x3C
    float fLength;                      // 0x48
    uint32_t uiCoverKey;                // 0x4C
    uint16_t usCoverEdgeIndexArray[2];  // 0x50
    uint32_t unk54;                     // 0x54
};

class CombatCoverEdgeSegment {
public:
    uint64_t unk00;           // 0x00
    uint64_t unk08;           // 0x08
    uint64_t unk10;           // 0x10
};

class CombatObject {
public:
    uint64_t unk00;           // 0x00
    uint64_t unk08;           // 0x08
};

class CombatCoverLocation : public CombatObject {
public:
    CombatCoverEdge CoverEdge;                  // 0x10
    CombatCoverEdgeSegment CoverEdgeSegment;    // 0x68
    NiPoint3 CoverLocation;                     // 0x80
    NiPoint3 AttackLocation;                    // 0x8C
    NiPoint3 ThreatLocation;                    // 0x98
    uint32_t hActor;                            // 0xA4
    int eActorStance;                           // 0xA8
    int Flags;                                  // 0xAC
    float fCoverOffset;                         // 0xB0
    float fAttackOffset;                        // 0xB4
    uint8_t ucMinHeight;                        // 0xB8
    uint8_t ucMaxHeight;                        // 0xB9
};

class CombatCoverSearchData {
public:
    uint64_t unk00;                    // 0x00
    uint64_t unk08;                    // 0x08
    uint64_t unk10;                    // 0x10
    uint64_t unk18;                    // 0x18
    uint64_t unk20;                    // 0x20
    uint16_t unk28;                    // 0x28
    uint8_t ucActorLowCoverHeight;     // 0x2A
    uint8_t unk2B;                     // 0x2B
    uint8_t unk2C;                     // 0x2C
    uint8_t ucActorHighCoverHeight;    // 0x2D
    uint16_t unk2E;                    // 0x2E
    uint64_t unk30;                    // 0x30
    uint64_t unk38;                    // 0x38
    uint64_t unk40;                    // 0x40
    uint64_t unk48;                    // 0x48
    uint64_t unk50;                    // 0x50
    uint64_t unk58;                    // 0x58
    uint64_t unk60;                    // 0x60
    uint64_t unk68;                    // 0x68
    uint64_t unk70;                    // 0x70
};

class CombatCoverSearchArray {
public:
    void* pBuffer;            // 0x00
    uint32_t uiCapacity;      // 0x08
    uint32_t unk0C;           // 0x0C
    uint32_t uiSize;          // 0x10
    uint32_t unk14;           // 0x14
};

class CombatCoverSearchKeySet {
public:
    uint64_t unk00;           // 0x00
    uint32_t uiSize;          // 0x08
    uint32_t uiFree;          // 0x0C
    uint32_t uiLastFree;      // 0x10
    uint32_t unk14;           // 0x14
    void* pSentinel;          // 0x18
    uint64_t unk20;           // 0x20
    void* pEntries;           // 0x28
};

class CombatCoverSearch : public CombatObject {
public:
    CombatCoverSearchData SearchData;                   // 0x010
    CombatCoverSearchArray CoverEdgeArray;              // 0x088
    CombatCoverSearchArray CoverEdgeSegmentArray;       // 0x0A0
    CombatCoverSearchArray CoverEdgeLocationArray;      // 0x0B8
    CombatCoverSearchKeySet CoverKeySet;                // 0x0D0
    CombatCoverSearchKeySet CoverLocationKeySet;        // 0x100
    void* pCoverSearchResult;                           // 0x130
    const void* pRequest;                               // 0x138
    void* spSearchArea;                                 // 0x140
    int eResult;                                        // 0x148
    NiPoint3 CoverLocation;                             // 0x14C
    NiPoint3 CurrentLocation;                           // 0x158
    float fCurrentDistance;                             // 0x164
    float fCurrentCoverOffset;                          // 0x168
};

class CombatConnectedCoverLocation {
public:
    uint64_t unk00;           // 0x00
    uint64_t unk08;           // 0x08
};

template <class Element, int Size>
class BSTSmallArray {
public:
    uint32_t uiCapacity : 31;       // 0x000
    uint32_t bLocal : 1;
    union {
        Element* pHeapBuffer;
        Element LocalBuffer[Size];
    };                              // 0x008
    uint32_t size;                  // 0x108
};

class CombatNavmeshCoverEdge {
public:
    NiPoint3 StartVertex;     // 0x00
    NiPoint3 EndVertex;       // 0x0C
    BSNavmesh* pNavmesh;      // 0x18
    uint16_t usTriangle;      // 0x20
    uint16_t unk22;           // 0x22
    uint32_t unk24;           // 0x24
    int iEdge;                // 0x28
    uint32_t unk2C;           // 0x2C
    uint32_t uiCoverKey;      // 0x30
    uint16_t usCoverIndex;    // 0x34

    CombatNavmeshCoverEdge(BSNavmesh* apNavmesh, uint16_t ausCoverIndex, const NiPoint3& arStartVertex, const NiPoint3& arEndVertex);
    CombatNavmeshCoverEdge() {}

    // Q14: inline initialisation with the body of the out-of-line constructor; the original expands it in place
    void InitInlined(BSNavmesh* apNavmesh, uint16_t ausCoverIndex, const NiPoint3& arStartVertex, const NiPoint3& arEndVertex) {
        StartVertex = arStartVertex;
        EndVertex = arEndVertex;
        pNavmesh = apNavmesh;
        usTriangle = 0xFFFF;
        iEdge = -1;
        usCoverIndex = ausCoverIndex;
        pNavmesh->GetEdgeForCoverEdge(usCoverIndex, usTriangle, iEdge);
        uint32_t uiIndex = usCoverIndex;
        uiCoverKey = (pNavmesh->QNavmeshID() << 16) | uiIndex;
    }

    // Q14: edge length helper
    float GetLength() const {
        return (StartVertex - EndVertex).Length();
    }
};

namespace BSNavmeshCoverUtilities {
    uint16_t FindConnectedCoverEdge(const BSNavmesh* apNavmesh, uint16_t ausCoverIndex, uint32_t auiSide);
    uint8_t GetConnectionHeight(const BSNavmesh* apNavmesh, uint16_t ausFromIndex, uint16_t ausToIndex, uint32_t auiSide);
    uint16_t FindContinuousEdgeExtent(const BSNavmesh* apNavmesh, uint16_t ausCoverIndex, uint32_t auiSide);
    uint16_t FindContinuousConnectedEdgeExtent(const BSNavmesh* apNavmesh, uint16_t ausCoverIndex, uint32_t auiSide);
    void GetCoverEdgeVertices(const BSNavmesh* apNavmesh, uint16_t ausLeftIndex, uint16_t ausRightIndex, NiPoint3& arLeftVertex, NiPoint3& arRightVertex);
}

class CombatCoverUtilities {
public:
    static uint16_t GetCoverIndex(const CombatCoverEdge& arCoverEdge, float afCoverOffset);
    static bool FindConnectedCoverLocations(
        const CombatCoverLocation* apCoverLocation,
        CombatCoverSearch* apCoverSearch,
        float afMaxDistance,
        BSTSmallArray<CombatConnectedCoverLocation, 16>& arConnectedCoverLocationArray);
protected:
    static uint32_t FindConnectedCoverLocations(
        const CombatNavmeshCoverEdge& arNavmeshEdge,
        CombatCoverSearch* apCoverSearch,
        uint16_t ausLeftIndex,
        uint16_t ausRightIndex,
        uint8_t aucMinHeight,
        BSTSmallArray<CombatConnectedCoverLocation, 16>& arConnectedCoverLocationArray);
};

// src: PC_PDB_2019 0x14100ce70
bool CombatCoverUtilities::FindConnectedCoverLocations(
    const CombatCoverLocation* apCoverLocation,
    CombatCoverSearch* apCoverSearch,
    float afMaxDistance,
    BSTSmallArray<CombatConnectedCoverLocation, 16>& arConnectedCoverLocationArray)
{
    BSNavmeshInfo* pNavmeshInfo = apCoverLocation->CoverEdge.hEdge.pNavmeshInfo;
    if (pNavmeshInfo && pNavmeshInfo->pNavmesh) {
        BSNavmesh* pNavmesh = pNavmeshInfo->pNavmesh;
        uint16_t usCoverIndex = GetCoverIndex(apCoverLocation->CoverEdge, apCoverLocation->fCoverOffset);
        if (pNavmesh && usCoverIndex != 0xFFFF) {
            // Q14: high height read first, then the smaller of the two by a conditional
            uint8_t ucHigh = apCoverSearch->SearchData.ucActorHighCoverHeight;
            uint8_t ucLow = apCoverSearch->SearchData.ucActorLowCoverHeight;
            uint8_t ucHeight = (ucLow < ucHigh) ? ucLow : ucHigh;
            uint32_t usLeftIndex = BSNavmeshCoverUtilities::FindContinuousConnectedEdgeExtent(pNavmesh, usCoverIndex, 0);
            uint32_t usRightIndex = BSNavmeshCoverUtilities::FindContinuousConnectedEdgeExtent(pNavmesh, usCoverIndex, 1);
            NiPoint3 vertexArray[2];
            BSNavmeshCoverUtilities::GetCoverEdgeVertices(pNavmesh, usLeftIndex, usRightIndex, vertexArray[0], vertexArray[1]);
            CombatNavmeshCoverEdge startNavmeshEdge(pNavmesh, apCoverLocation->CoverEdge.usCoverEdgeIndexArray[0], vertexArray[0], vertexArray[1]);
            apCoverSearch->fCurrentCoverOffset = apCoverLocation->fCoverOffset;
            apCoverSearch->fCurrentDistance = 0.0f;
            uint32_t uiFlags = FindConnectedCoverLocations(startNavmeshEdge, apCoverSearch, usLeftIndex, usRightIndex, ucHeight, arConnectedCoverLocationArray);

            apCoverSearch->fCurrentCoverOffset = FLT_MAX;
            float fDist = (uiFlags & 1) ? apCoverLocation->fCoverOffset : DAT_142c48d68;
            while (fDist < afMaxDistance) {
                uint16_t usNextIndex = BSNavmeshCoverUtilities::FindConnectedCoverEdge(pNavmesh, usLeftIndex, 0);
                if (usNextIndex == 0xFFFF || BSNavmeshCoverUtilities::GetConnectionHeight(pNavmesh, usLeftIndex, usNextIndex, 0) < ucHeight) {
                    break;
                }
                usLeftIndex = BSNavmeshCoverUtilities::FindContinuousConnectedEdgeExtent(pNavmesh, usNextIndex, 0);
                NiPoint3 connectedVertexArray[2];
                CombatNavmeshCoverEdge navmeshEdge;

                BSNavmeshCoverUtilities::GetCoverEdgeVertices(pNavmesh, usLeftIndex, usNextIndex, connectedVertexArray[0], connectedVertexArray[1]);
                navmeshEdge.InitInlined(pNavmesh, BSNavmeshCoverUtilities::FindContinuousEdgeExtent(pNavmesh, usLeftIndex, 0), connectedVertexArray[0], connectedVertexArray[1]);
                apCoverSearch->fCurrentDistance = fDist;
                uint32_t uiHit = FindConnectedCoverLocations(navmeshEdge, apCoverSearch, usLeftIndex, usNextIndex, ucHeight, arConnectedCoverLocationArray);
                fDist += (uiHit & 1) ? navmeshEdge.GetLength() : DAT_142c48d68;
            }

            // Q14: the backward default is read before the cover offset store
            float fBackDist = DAT_142c48d68;
            apCoverSearch->fCurrentCoverOffset = -FLT_MAX;
            if (uiFlags & 2) {
                fBackDist = apCoverLocation->CoverEdge.fLength - apCoverLocation->fCoverOffset;
            }
            while (fBackDist < afMaxDistance) {
                uint16_t usNextIndex = BSNavmeshCoverUtilities::FindConnectedCoverEdge(pNavmesh, usRightIndex, 1);
                if (usNextIndex == 0xFFFF || BSNavmeshCoverUtilities::GetConnectionHeight(pNavmesh, usRightIndex, usNextIndex, 1) < ucHeight) {
                    break;
                }
                usRightIndex = BSNavmeshCoverUtilities::FindContinuousConnectedEdgeExtent(pNavmesh, usNextIndex, 1);
                NiPoint3 connectedVertexArray[2];
                CombatNavmeshCoverEdge navmeshEdge;

                BSNavmeshCoverUtilities::GetCoverEdgeVertices(pNavmesh, usNextIndex, usRightIndex, connectedVertexArray[0], connectedVertexArray[1]);
                navmeshEdge.InitInlined(pNavmesh, usNextIndex, connectedVertexArray[0], connectedVertexArray[1]);
                apCoverSearch->fCurrentDistance = fBackDist;
                uint32_t uiHit = FindConnectedCoverLocations(navmeshEdge, apCoverSearch, usNextIndex, usRightIndex, ucHeight, arConnectedCoverLocationArray);
                fBackDist += (uiHit & 2) ? navmeshEdge.GetLength() : DAT_142c48d68;
            }
        }
    }
    return arConnectedCoverLocationArray.size > 0;
}
}   // namespace f4m_14100ce70
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
