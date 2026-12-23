// src/f4staging/f4blk_1403a0000_4_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <math.h>
#include <stdint.h>

// @f4 0x1403a4750
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403a4750 {
// Samples the land at a point: interpolated height, vertex normal, face normal and vertex colour.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class TESWorldSpace
{
public:
    float GetDefaultLandHeight();
};

class TESObjectCELL
{
public:
    int GetDataX() const;
    int GetDataY() const;

    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    unsigned char cCellFlags;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    uint64_t uiUnknownB0;
    uint64_t uiUnknownB8;
    uint64_t uiUnknownC0;
    TESWorldSpace* pWorldSpace;
};

extern const float DAT_142c56184;
extern float DAT_1459d6b38[4];
extern float DAT_1459d6b48[4];

class QueuedFile;
class NiNode;
class BSTriShape;
class TESLandTexture;
class hknpShape;

class TESChildCell
{
public:
    virtual TESObjectCELL* GetSaveParentCell() const;
};

struct tagPOINT
{
    long x;
    long y;
};

struct COORD_DATA
{
    NiPoint2 Cellpoint;
    NiPoint2 Blockpoint;
    tagPOINT Block;
    int iBlock;
    NiPoint2 Tilepoint;
    tagPOINT Tile;
    int iShape;
    NiPoint3 Vertcoord;
    int iVertidx;
    int iTrivertidx[3];
    bool bTriright;
    bool bTriupper;
};

struct OBJ_LAND
{
    uint32_t iFlags;
};

extern NiColorA DAT_143848ca0;

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        NiNode* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        signed char pNormals[4][289][3];
        BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> SaveLoadHfDataA;
        NiPointer<BSTriShape> spGeom[4];
        NiPointer<BSTriShape> spBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX;
        int iCellY;
        float fBaseHeight;
    };

    void GetLandData(const COORD_DATA& arData, float& arHeight, NiPoint3& arLandNormal, NiPoint3& arFaceNormal, NiColorA& arLandColor) const;
    void GetColorA(int aiBlock, int aiVertidx, NiColorA& arColor) const;

    int GetCellX() const
    {
        if (pLoadedData)
            return pLoadedData->iCellX;
        if (pParentCell)
            return pParentCell->GetDataX();
        return 0;
    }

    int GetCellY() const
    {
        if (pLoadedData)
            return pLoadedData->iCellY;
        if (pParentCell)
            return pParentCell->GetDataY();
        return 0;
    }

    // World position of the south-west corner of the cell.
    void GetCellOrigin(NiPoint2& arPoint) const
    {
        arPoint.x = (float)(GetCellX() << 12);
        arPoint.y = (float)(GetCellY() << 12);
    }

    // World position of a height vertex: cell corner, quadrant offset, then 128 units per row and column.
    void GetWorldPoint(int aiBlock, int aiVertidx, NiPoint2& arPoint) const
    {
        GetCellOrigin(arPoint);
        arPoint.x += (float)((aiBlock & 1) << 11);
        arPoint.y += (float)((aiBlock & 2) << 10);
        arPoint.x += (float)(((unsigned int)aiVertidx % 17) << 7);
        arPoint.y += (float)(((unsigned int)aiVertidx / 17) << 7);
    }

protected:
    void GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const;
    void GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const;

public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

void TESObjectLAND::GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const
{
    if (!pLoadedData)
    {
        float fHeight = DAT_142c56184;
        if (pParentCell && !(pParentCell->cCellFlags & 1) && pParentCell->pWorldSpace)
            fHeight = pParentCell->pWorldSpace->GetDefaultLandHeight();
        arVertex.x = 0.0f;
        arVertex.y = 0.0f;
        arVertex.z = fHeight;
    }
    else
    {
        arVertex.x = (float)(aiVertidx % 17 * 128) + DAT_1459d6b38[aiBlock];
        arVertex.y = (float)(aiVertidx / 17 * 128) + DAT_1459d6b48[aiBlock];
        arVertex.z = pLoadedData->pfHeights[aiBlock][aiVertidx];
        arVertex.z += pLoadedData->fBaseHeight;
    }
}

void TESObjectLAND::GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const
{
    if (!pLoadedData)
    {
        arNormal.x = 0.0f;
        arNormal.y = 0.0f;
        arNormal.z = 1.0f;
    }
    else
    {
        arNormal.x = pLoadedData->pNormals[aiBlock][aiVertidx][0] / 127.0f;
        arNormal.y = pLoadedData->pNormals[aiBlock][aiVertidx][1] / 127.0f;
        arNormal.z = pLoadedData->pNormals[aiBlock][aiVertidx][2] / 127.0f;
        arNormal.Unitize();
    }
}

// src: PC_PDB_2019 0x1403a4750
void TESObjectLAND::GetLandData(const COORD_DATA& arData, float& arHeight, NiPoint3& arLandNormal, NiPoint3& arFaceNormal, NiColorA& arLandColor) const
{
    if (!pLoadedData)
    {
        arHeight = 0.0f;
        arLandNormal = NiPoint3::ZERO;
        arFaceNormal = NiPoint3::ZERO;
        arLandColor = DAT_143848ca0;
        return;
    }

    NiPoint3 v0;
    NiPoint3 shiftedvert;
    NiPoint3 vert0;
    NiPoint3 vert2;
    NiPoint3 vert1;
    GetVertex(arData.iBlock, arData.iTrivertidx[0], vert0);
    GetVertex(arData.iBlock, arData.iTrivertidx[1], vert1);
    GetVertex(arData.iBlock, arData.iTrivertidx[2], vert2);

    if (!arData.bTriright)
    {
        float fSlopeX = (vert0.z - vert1.z) / 128.0f;
        float fSlopeY = (vert2.z - vert0.z) / 128.0f;
        if (!arData.bTriupper)
            arHeight = vert1.z + fSlopeX * arData.Tilepoint.x + fSlopeY * arData.Tilepoint.y;
        else
            arHeight = vert1.z + fSlopeX * arData.Tilepoint.y + fSlopeY * arData.Tilepoint.x;
    }
    else
    {
        if (arData.bTriupper)
            arHeight = vert0.z - ((128.0f - arData.Tilepoint.x) * ((vert0.z - vert2.z) / 128.0f) + (128.0f - arData.Tilepoint.y) * ((vert0.z - vert1.z) / 128.0f));
        else
            arHeight = vert0.z + (vert1.z - vert0.z) / 128.0f * arData.Tilepoint.x + (vert2.z - vert0.z) / 128.0f * arData.Tilepoint.y;
    }

    NiPoint2 kWorld;
    GetWorldPoint(arData.iBlock, arData.iVertidx, kWorld);

    GetVertex(arData.iBlock, arData.iVertidx, v0);
    // The game adds to shiftedvert without setting it first; the sums start from whatever the stack holds.
    shiftedvert.x += (float)(GetCellX() << 12) + v0.x + 2048.0f;
    shiftedvert.y += (float)(GetCellY() << 12) + v0.y + 2048.0f;

    if (shiftedvert.x == kWorld.x && shiftedvert.y == kWorld.y)
    {
        GetNormal(arData.iBlock, arData.iVertidx, arLandNormal);
        arFaceNormal = arLandNormal;
    }
    else
    {
        float fWeightX = fmodf(kWorld.x, 128.0f) / 128.0f;
        float fWeightY = fmodf(kWorld.y, 128.0f) / 128.0f;
        NiPoint3 kNormal = NiPoint3::UNIT_Z;

        NiPoint3 normal0;
        NiPoint3 normal1;
        NiPoint3 normal2;
        GetNormal(arData.iBlock, arData.iTrivertidx[0], normal0);
        GetNormal(arData.iBlock, arData.iTrivertidx[1], normal1);
        GetNormal(arData.iBlock, arData.iTrivertidx[2], normal2);

        if (!arData.bTriright && !arData.bTriupper)
            kNormal = ((1.0f - fWeightX) * normal1 + normal0 * fWeightX) * (1.0f - fWeightY) + normal2 * fWeightY;
        if (!arData.bTriright && arData.bTriupper)
            kNormal = ((1.0f - fWeightX) * normal0 + normal2 * fWeightX) * fWeightY + (1.0f - fWeightY) * normal1;
        if (arData.bTriright && !arData.bTriupper)
            kNormal = (1.0f - fWeightY) * ((1.0f - fWeightX) * normal0 + normal1 * fWeightX) + normal2 * fWeightY;
        if (arData.bTriright && arData.bTriupper)
            kNormal = (normal2 * (1.0f - fWeightX) + normal0 * fWeightX) * fWeightY + (1.0f - fWeightY) * normal1;
        arLandNormal = kNormal;
        arLandNormal.Unitize();

        NiPoint3 kEdge1 = vert0 - vert1;
        NiPoint3 kEdge2 = vert0 - vert2;
        if ((arData.bTriright && !arData.bTriupper) || (!arData.bTriright && arData.bTriupper))
            arFaceNormal = kEdge1.UnitCross(kEdge2);
        else
            arFaceNormal = kEdge2.UnitCross(kEdge1);
    }

    GetColorA(arData.iBlock, arData.iVertidx, arLandColor);
}
}   // namespace f4m_1403a4750
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
