// src/f4staging/f4blk_1403a0000_2_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"

// @f4 0x1403a2390
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403a2390 {
// Source: disassembly of 0x1403a2390; pdb_class TESObjectLAND, TESObjectLAND::LoadedLandData, OBJ_LAND, COORD_DATA,
// TESChildCell; pdb_function 0x1403a2390 (params cdata, coord, auiFlags; locals iy, ix, point); shared TESForm.h, NiPoint3.h.
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectCELL
{
public:
    void GetDataXandY(int& riX, int& riY) const;
};

class NiNode;
class BSTriShape;
class TESLandTexture;
class QueuedFile;
class hknpShape;

template<class T> class NiPointer
{
public:
    T* m_pObject;
};

struct NiPoint2
{
    float x;
    float y;
};

struct tagPOINT
{
    long x;
    long y;
};

struct CHAR_NORM
{
    char x;
    char y;
    char z;
};

struct OBJ_LAND
{
    unsigned int iFlags;
};

class TESChildCell
{
public:
    virtual ~TESChildCell();   // vftable slot 0 (scalar deleting destructor 0x1403aa210)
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

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        NiNode* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        CHAR_NORM pNormals[4][289];
        BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> SaveLoadHfDataA;
        NiPointer<BSTriShape> spGeom[4];
        NiPointer<BSTriShape> spBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX;
        int iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };

    // Q14: cell coordinates from the loaded data, else from the parent cell
    void GetCellXY(int& riX, int& riY) const
    {
        if (pLoadedData)
        {
            riX = pLoadedData->iCellX;
            riY = pLoadedData->iCellY;
        }
        else if (pParentCell)
        {
            pParentCell->GetDataXandY(riX, riY);
        }
        else
        {
            riY = 0;
            riX = 0;
        }
    }

    float GetWorldCellX() const;
    float GetWorldCellY() const;
    bool GetCoordData(COORD_DATA* cdata, const NiPoint3& coord, unsigned int auiFlags) const;

protected:
    void GetVertex(int iQuad, int iVert, NiPoint3& rPoint) const;

public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

// src: PC_PDB_2019 0x1403a2390
bool TESObjectLAND::GetCoordData(COORD_DATA* cdata, const NiPoint3& coord, unsigned int auiFlags) const
{
    int iy;
    int ix;
    int iBest = 0;
    NiPoint3 point;

    GetCellXY(ix, iy);

    float fCellX = (float)ix * 4096.0f;
    float fCellY = (float)iy * 4096.0f;

    if (!pLoadedData)
        return false;
    if (coord.x < fCellX || coord.x > fCellX + 4096.0f || coord.y < fCellY || coord.y > fCellY + 4096.0f)
        return false;

    cdata->Cellpoint.x = coord.x - fCellX;
    cdata->Cellpoint.y = coord.y - fCellY;
    cdata->Block.x = (int)(cdata->Cellpoint.x / 2048.0f);
    if (!((int)cdata->Cellpoint.x % 2048) && (int)cdata->Cellpoint.x)
        cdata->Block.x--;
    cdata->Block.y = (int)(cdata->Cellpoint.y / 2048.0f);
    if (!((int)cdata->Cellpoint.y % 2048) && (int)cdata->Cellpoint.y)
        cdata->Block.y--;
    cdata->iBlock = cdata->Block.x + cdata->Block.y * 2;

    if (auiFlags & 8)
        return true;

    float fBlockX = (float)(cdata->Block.x * 2048) + fCellX;
    float fBlockY = (float)(cdata->Block.y * 2048) + fCellY;
    cdata->Blockpoint.x = coord.x - fBlockX;
    cdata->Blockpoint.y = coord.y - fBlockY;

    NiPoint3 kOrigin(GetWorldCellX() + 2048.0f, GetWorldCellY() + 2048.0f, 0.0f);

    cdata->Tile.x = (int)(cdata->Blockpoint.x / 128.0f);
    if (!((int)cdata->Blockpoint.x % 128) && (int)cdata->Blockpoint.x)
        cdata->Tile.x--;
    cdata->Tile.y = (int)(cdata->Blockpoint.y / 128.0f);
    if (!((int)cdata->Blockpoint.y % 128) && (int)cdata->Blockpoint.y)
        cdata->Tile.y--;

    cdata->Tilepoint.x = coord.x - ((float)(cdata->Tile.x * 128) + fBlockX);
    cdata->Tilepoint.y = coord.y - ((float)(cdata->Tile.y * 128) + fBlockY);
    cdata->iShape = cdata->iBlock;

    if (!((cdata->Tile.x + cdata->Tile.y) % 2))
    {
        cdata->bTriright = false;
        cdata->iTrivertidx[1] = cdata->Tile.y * 17 + cdata->Tile.x;
        cdata->iTrivertidx[2] = cdata->Tile.y * 17 + cdata->Tile.x + 18;
        if (cdata->Tilepoint.x > cdata->Tilepoint.y)
        {
            cdata->iTrivertidx[0] = cdata->Tile.y * 17 + cdata->Tile.x + 1;
            cdata->bTriupper = false;
        }
        else
        {
            cdata->iTrivertidx[0] = (cdata->Tile.y + 1) * 17 + cdata->Tile.x;
            cdata->bTriupper = true;
        }
    }
    else
    {
        cdata->bTriright = true;
        cdata->iTrivertidx[1] = cdata->Tile.y * 17 + cdata->Tile.x + 1;
        cdata->iTrivertidx[2] = (cdata->Tile.y + 1) * 17 + cdata->Tile.x;
        if (cdata->Tilepoint.x + cdata->Tilepoint.y > 128.0f)
        {
            cdata->iTrivertidx[0] = cdata->Tile.y * 17 + cdata->Tile.x + 18;
            cdata->bTriupper = true;
        }
        else
        {
            cdata->iTrivertidx[0] = cdata->Tile.y * 17 + cdata->Tile.x;
            cdata->bTriupper = false;
        }
    }

    if (auiFlags & 4)
    {
        if (!((int)coord.x % 128) && !((int)coord.y % 128))
        {
            cdata->iVertidx = ((int)cdata->Blockpoint.y / 128) * 17 + (int)cdata->Blockpoint.x / 128;
        }
        else
        {
            float fBest = 3.402823466e+38f;
            float fY = coord.y - kOrigin.y;
            float fX = coord.x - kOrigin.x;
            for (int i = 0; i < 3; ++i)
            {
                GetVertex(cdata->iBlock, cdata->iTrivertidx[i], point);
                float fDist = (point.x - fX) * (point.x - fX) + (point.y - fY) * (point.y - fY);
                if (fDist < fBest)
                {
                    fBest = fDist;
                    iBest = i;
                }
            }
            cdata->iVertidx = cdata->iTrivertidx[iBest];
        }
    }
    else
    {
        cdata->iVertidx = cdata->iTrivertidx[0];
    }

    if (auiFlags & 3)
    {
        GetVertex(cdata->iBlock, cdata->iVertidx, point);
        if (auiFlags & 2)
        {
            NiPoint3 kVert(point.x + kOrigin.x, point.y + kOrigin.y, point.z);
            NiPoint3& rVert = cdata->Vertcoord;
            // Q14: height first, then x and y, all through the one reference
            rVert.z = kVert.z;
            rVert.x = kVert.x;
            rVert.y = kVert.y;
            return GetCoordData(cdata, rVert, auiFlags & ~2);
        }
        cdata->Vertcoord.x = GetWorldCellX() + point.x + 2048.0f;
        cdata->Vertcoord.y = GetWorldCellY() + point.y + 2048.0f;
    }
    return true;
}
}   // namespace f4m_1403a2390
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
