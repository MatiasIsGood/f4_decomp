// src/f4staging/f4blk_1403a0000_5_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "TESForm.h"
#include <math.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1403a53c0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403a53c0 {
// Finds the land normal at a point: the stored vertex normal when the point is a vertex, otherwise the blend of the
// triangle's three vertex normals, and the triangle's face normal.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Partial declarations for the cell and land data referenced here.
class TESObjectCELL
{
public:
    int GetDataX() const;
    int GetDataY() const;
};

class QueuedFile;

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

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        void* pMesh[4];                          // 0x0000 (element type not known)
        float fHeights[4][289];                  // 0x0020
        unsigned char unknown1230[0x4860 - 0x1230];
        unsigned char cColors[4][289][3];        // 0x4860
        signed char cNormals[4][289][3];         // 0x55ec
        unsigned char unknown6378[0x6560 - 0x6378];
        int iCellX;                              // 0x6560
        int iCellY;                              // 0x6564
        float fBaseHeight;                       // 0x6568
    };

    bool GetLandNormal(const COORD_DATA& cdata, NiPoint3& aNormal, NiPoint3& aFaceNormal);

    // Use the loaded cell coordinates when available, falling back to the parent cell.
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

protected:
    void GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const;
    void GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const;

public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

static_assert(sizeof(TESObjectLAND) == 0x48, "TESObjectLAND layout");
static_assert(sizeof(COORD_DATA) == 0x50, "COORD_DATA layout");
static_assert(offsetof(TESObjectLAND::LoadedLandData, cNormals) == 0x55ec, "land normal data");

// Decode the signed normal components and default to straight up for unloaded land.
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
        arNormal.x = pLoadedData->cNormals[aiBlock][aiVertidx][0] / 127.0f;
        arNormal.y = pLoadedData->cNormals[aiBlock][aiVertidx][1] / 127.0f;
        arNormal.z = pLoadedData->cNormals[aiBlock][aiVertidx][2] / 127.0f;
        arNormal.Unitize();
    }
}

// src: PC_PDB_2019 0x1403a53c0
bool TESObjectLAND::GetLandNormal(const COORD_DATA& cdata, NiPoint3& aNormal, NiPoint3& aFaceNormal)
{
    const int iVertidx = cdata.iVertidx;
    const int iBlock = cdata.iBlock;
    NiPoint2 kPos;
    kPos.x = (float)(GetCellX() * 4096);
    kPos.y = (float)(GetCellY() * 4096);
    kPos.x += (float)((iBlock & 1) << 11);
    kPos.y += (float)((iBlock & 2) << 10);
    kPos.x += (float)(((unsigned int)iVertidx % 17) << 7);
    kPos.y += (float)(((unsigned int)iVertidx / 17) << 7);

    // A vertex hit supplies both normals directly.
    {
        NiPoint3 v0;
        GetVertex(cdata.iBlock, cdata.iVertidx, v0);
        NiPoint3 center;
        center = NiPoint3((float)(GetCellX() * 4096) + 2048.0f, (float)(GetCellY() * 4096) + 2048.0f, 0.0f);
        const NiPoint3& kWorldVertex = v0 + center;
        if (kWorldVertex.x == kPos.x && kWorldVertex.y == kPos.y)
        {
            GetNormal(cdata.iBlock, cdata.iVertidx, aNormal);
            aFaceNormal = aNormal;
            return true;
        }
    }

    float fWeightX = fmodf(kPos.x, 128.0f) / 128.0f;
    float fWeightY = fmodf(kPos.y, 128.0f) / 128.0f;
    NiPoint3 kNormal = NiPoint3::UNIT_Z;

    NiPoint3 normal0;
    NiPoint3 normal1;
    NiPoint3 normal2;
    GetNormal(cdata.iBlock, cdata.iTrivertidx[0], normal0);
    GetNormal(cdata.iBlock, cdata.iTrivertidx[1], normal1);
    GetNormal(cdata.iBlock, cdata.iTrivertidx[2], normal2);

    if (!cdata.bTriright && !cdata.bTriupper)
    {
        kNormal = normal2 * fWeightY;
        kNormal = kNormal + (normal1 * (1.0f - fWeightX) + normal0 * fWeightX) * (1.0f - fWeightY);
    }
    if (!cdata.bTriright && cdata.bTriupper)
    {
        kNormal = (normal0 * (1.0f - fWeightX) + normal2 * fWeightX) * fWeightY + (1.0f - fWeightY) * normal1;
    }
    if (cdata.bTriright && !cdata.bTriupper)
    {
        kNormal = (normal0 * (1.0f - fWeightX) + normal1 * fWeightX) * (1.0f - fWeightY) + fWeightY * normal2;
    }
    if (cdata.bTriright && cdata.bTriupper)
    {
        kNormal = (normal2 * (1.0f - fWeightX) + normal0 * fWeightX) * fWeightY + (1.0f - fWeightY) * normal1;
    }
    aNormal = kNormal;
    aNormal.Unitize();

    NiPoint3 kEdge1;
    {
        NiPoint3 v1a;
        NiPoint3 v1b;
        GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v1a);
        GetVertex(cdata.iBlock, cdata.iTrivertidx[1], v1b);
        kEdge1 = v1a - v1b;
    }
    NiPoint3 kEdge2;
    {
        NiPoint3 v2a;
        NiPoint3 v2b;
        GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v2a);
        GetVertex(cdata.iBlock, cdata.iTrivertidx[2], v2b);
        kEdge2 = v2a - v2b;
    }
    // The winding depends on the orientation of the triangle.
    if ((cdata.bTriright && !cdata.bTriupper) || (!cdata.bTriright && cdata.bTriupper))
    {
        aFaceNormal = kEdge1.UnitCross(kEdge2);
        return true;
    }
    else
    {
        aFaceNormal = kEdge2.UnitCross(kEdge1);
    }
    return true;
}
}   // namespace f4m_1403a53c0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
