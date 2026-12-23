// src/f4staging/f4blk_140190000_1_f5_mnipoint3copy-nipoint3math-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint2.h"
#include "NiMatrix3.h"
#include "BSTSingletonSDM.h"

// @f4 0x140191e10
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_140191e10 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

struct COORD_DATA {
    NiPoint2 Cellpoint, Blockpoint;
    // Both grid coordinates are pairs of signed 32-bit values.
    struct GridPoint { long x, y; } Block;
    int iBlock;
    NiPoint2 Tilepoint;
    GridPoint Tile;
    int iShape;
    NiPoint3 Vertcoord;
    int iVertidx;
    int iTrivertidx[3];
    bool bTriright, bTriupper;
};

class NiColorA {
public:
    float r, g, b, a;
};

static inline void MakeZero(NiMatrix3 &rot)
{
    _mm_store_ps(rot.m_pEntry[0].m_pt, _mm_setzero_ps());
    _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_setzero_ps());
    _mm_store_ps(rot.m_pEntry[2].m_pt, _mm_setzero_ps());
}

static inline void MakeZRotation(NiMatrix3 &rot, float fSin, float fCos)
{
    rot.m_pEntry[0].m_pt[0] = fCos;
    rot.m_pEntry[1].m_pt[0] = -fSin;
    rot.m_pEntry[2].m_pt[0] = 0.0f;
    rot.m_pEntry[0].m_pt[1] = fSin;
    rot.m_pEntry[1].m_pt[1] = fCos;
    rot.m_pEntry[2].m_pt[1] = 0.0f;
    rot.m_pEntry[0].m_pt[2] = 0.0f;
    rot.m_pEntry[1].m_pt[2] = 0.0f;
    rot.m_pEntry[2].m_pt[2] = 1.0f;
}

// Q14: loads rot rows 0..1 before kMat row 2 (and rot row 2 after column 0) and holds
// xWeights[3]/columns[3] in local arrays (as in submitted/0x1408424e0) to keep the game's
// sloperot[1]/sloperot[0]/sloperot[2] register order and +0x078a movaps xmm0/xmm6 schedule.
static __forceinline NiMatrix3 Multiply(const NiMatrix3 &kMat, const NiMatrix3 &rot)
{
    NiMatrix3 result;
    __m128 s0 = _mm_load_ps(kMat.m_pEntry[0].m_pt);
    __m128 s1 = _mm_load_ps(kMat.m_pEntry[1].m_pt);
    __m128 r0 = _mm_load_ps(rot.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(rot.m_pEntry[1].m_pt);
    __m128 s2 = _mm_load_ps(kMat.m_pEntry[2].m_pt);
    __m128 columns[3];
    __m128 xWeights[3];
    xWeights[0] = _mm_shuffle_ps(r0, r0, 0);
    columns[0] = _mm_mul_ps(_mm_shuffle_ps(r0, r0, 85), s1);
    columns[0] = _mm_add_ps(_mm_mul_ps(xWeights[0], s0), columns[0]);
    columns[0] = _mm_add_ps(columns[0], _mm_mul_ps(_mm_shuffle_ps(r0, r0, 170), s2));
    __m128 r2 = _mm_load_ps(rot.m_pEntry[2].m_pt);
    xWeights[1] = _mm_shuffle_ps(r1, r1, 0);
    columns[1] = _mm_mul_ps(_mm_shuffle_ps(r1, r1, 85), s1);
    columns[1] = _mm_add_ps(columns[1], _mm_mul_ps(xWeights[1], s0));
    columns[1] = _mm_add_ps(columns[1], _mm_mul_ps(_mm_shuffle_ps(r1, r1, 170), s2));
    xWeights[2] = _mm_shuffle_ps(r2, r2, 0);
    columns[2] = _mm_mul_ps(_mm_shuffle_ps(r2, r2, 85), s1);
    columns[2] = _mm_add_ps(columns[2], _mm_mul_ps(xWeights[2], s0));
    columns[2] = _mm_add_ps(columns[2], _mm_mul_ps(_mm_shuffle_ps(r2, r2, 170), s2));
    _mm_store_ps(result.m_pEntry[0].m_pt, columns[0]);
    _mm_store_ps(result.m_pEntry[1].m_pt, columns[1]);
    _mm_store_ps(result.m_pEntry[2].m_pt, columns[2]);
    return result;
}

class TESObjectLAND {
public:
    bool GetCoordData(COORD_DATA *cdata, const NiPoint3 &coord, unsigned int auiFlags) const;
    void GetLandData(const COORD_DATA &arData, float &arHeight, NiPoint3 &arLandNormal,
                     NiPoint3 &arFaceNormal, NiColorA &arLandColor) const;
};

class TES {
public:
    bool GetLandHeight(const NiPoint3 &acoord, float &afHeight);
    bool GetLandNormal(const NiPoint3 &aCoord, NiPoint3 &aNormal, NiPoint3 &aFaceNormal);
    bool GetLandColor(const NiPoint3 &acoord, NiColorA &acolor);
};

struct GrassParam {
    const char *pcGeomFilename;
    unsigned int iGrassID;
    float fPositionRange;
    float fHeightRange;
    float fColorRange;
    float fWaveOffsetRange, fWavePeriod;
    bool bVertexLighting, bUniformScaing;
    bool bFitToSlope;
};

struct CreateGrassParams {
    int iCellx;
    int iCelly;
    int iBlock;
    const TESObjectLAND *pLand;
    const NiPoint3 *pCoord;
    const GrassParam *pGrassParam;
    const float *pfDensityA;
    float fHeightLimit;
    // The water dispatch indexes six cases with a 32-bit enum.
    int eWaterState;
    float fCellWaterHeight;
    unsigned int uiMinSlope;
    unsigned int uiMaxSlope;
    mutable unsigned int RandomSeed;
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
    char managerData[0x6f];
    unsigned int uiEvalChunkRadius;
    unsigned short *pInstanceData;

    bool CheckCreateFromDensity(float fgrassSizeInv, float const *apfDensityA, float afX, float afY);

    unsigned int CreateGrass(const CreateGrassParams &arParams);
};

namespace BSRandom {
float Float0To1Seed(unsigned int aSeed);
}

// The conversion takes a float and returns the half-precision value stored in the instance buffer.
extern unsigned short FUN_141c94510(float afValue);
extern float FUN_141c94520(unsigned short ausValue);
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern int DAT_1436d8b98;
extern float DAT_1436d8ad8;
extern float DAT_1436d8ad4;
extern unsigned int DAT_1436d8ad0;
extern float DAT_145c09830[512];
extern TES *DAT_145aa4288;

struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

static inline float FastCos(float afAngle)
{
    return DAT_145c09830[(int)(afAngle * (512.0f / DAT_1436d8ad8)) & 0x1ff];
}

static inline NiPoint3 Perpendicular(const NiPoint3 &n)
{
    float fAbsX = fabsf(n.x);
    float fAbsY = fabsf(n.y);
    float fAbsZ = fabsf(n.z);
    if (fAbsX <= fAbsY && fAbsX <= fAbsZ)
        return NiPoint3(0.0f, -n.z, n.y);
    if (fAbsY <= fAbsX && fAbsY <= fAbsZ)
        return NiPoint3(-n.z, 0.0f, n.x);
    return NiPoint3(-n.y, n.x, 0.0f);
}

// src: PC_PDB_2019 0x140191e10
unsigned int BGSGrassManager::CreateGrass(const CreateGrassParams &arParams)
{
    MemoryContextScope kContext(0x20);

    const GrassParam *pGrass = arParams.pGrassParam;
    const TESObjectLAND *pLand = arParams.pLand;
    const float *pfDensityA = arParams.pfDensityA;

    float fSize = (float)uiEvalChunkRadius * 2.0f;
    unsigned int uiCount = (unsigned int)(fSize / pGrass->fPositionRange);
    unsigned int uiMaxCount = (unsigned int)(fSize / (float)DAT_1436d8b98);
    if (uiCount > uiMaxCount)
        uiCount = uiMaxCount;
    float fgrassSizeInv = 1.0f / (float)uiCount;

    float fMinSlope = FastCos((float)arParams.uiMinSlope * DAT_1436d8ad4);
    float fMaxSlope = FastCos((float)arParams.uiMaxSlope * DAT_1436d8ad4);

    float fCellX = (float)((arParams.iCellx / 12) * 12);
    float fCellY = (float)((arParams.iCelly / 12) * 12);

    float fHalfStep = fgrassSizeInv * fSize * 0.5f;
    unsigned int uiIndex = 0;

    float fX = 0.5f;
    for (unsigned int uiX = 0; uiX < uiCount; ++uiX, fX += 1.0f) {
        float fY = 0.5f;
        for (unsigned int uiY = 0; uiY < uiCount; ++uiY, fY += 1.0f) {
            NiPoint3 kPos(*arParams.pCoord);
            kPos.x += fX * fHalfStep * 2.0f;
            kPos.y += fY * fHalfStep * 2.0f;
            if (!CheckCreateFromDensity(fgrassSizeInv, pfDensityA, fX, fY))
                continue;
            kPos.x += (BSRandom::Float0To1Seed(arParams.RandomSeed++) * 2.0f - 1.0f) * fHalfStep;
            kPos.y += (BSRandom::Float0To1Seed(arParams.RandomSeed++) * 2.0f - 1.0f) * fHalfStep;
            float fOffsetX = fCellX * 4096.0f;
            kPos.x -= fOffsetX;
            float fOffsetY = fCellY * 4096.0f;
            kPos.y -= fOffsetY;
            kPos.x = FUN_141c94520(FUN_141c94510(kPos.x));
            kPos.y = FUN_141c94520(FUN_141c94510(kPos.y));
            float fPosX = kPos.x;
            float fPosY = kPos.y;

            NiPoint3 faceNormal;

            NiPoint3 landNormal;
            COORD_DATA aCoordData;
            NiPoint3 worldpos(fOffsetX + fPosX, fOffsetY + fPosY, 0.0f);
            NiColorA landColor = { 0.0f, 0.0f, 0.0f, 0.0f };
            float fheight = 0.0f;
            if (pLand->GetCoordData(&aCoordData, worldpos, 5)) {
                pLand->GetLandData(aCoordData, fheight, landNormal, faceNormal, landColor);
            } else {
                if (!DAT_145aa4288->GetLandHeight(worldpos, fheight))
                    continue;
                DAT_145aa4288->GetLandNormal(worldpos, landNormal, faceNormal);
                DAT_145aa4288->GetLandColor(worldpos, landColor);
            }

            float fCellWaterHeight = arParams.fCellWaterHeight;
            float fHeightLimit = arParams.fHeightLimit;
            float fH = fheight;
            switch (arParams.eWaterState) {
            case 0:
                if (fH < fCellWaterHeight - fHeightLimit)
                    continue;
                break;
            case 1:
                if (fH < fCellWaterHeight || fH > fHeightLimit + fCellWaterHeight)
                    continue;
                break;
            case 2:
                if (fH > fCellWaterHeight - fHeightLimit)
                    continue;
                break;
            case 3:
                if (fH > fCellWaterHeight || fH < fCellWaterHeight - fHeightLimit)
                    continue;
                break;
            case 4:
                if (fH < fHeightLimit + fCellWaterHeight && fH > fCellWaterHeight - fHeightLimit)
                    continue;
                break;
            case 5:
                if (fH > fHeightLimit + fCellWaterHeight || fH < fCellWaterHeight - fHeightLimit)
                    continue;
                break;
            }

            landNormal = faceNormal;
            if (landNormal.z < fMaxSlope || landNormal.z > fMinSlope)
                continue;

            float fColor = landColor.r * 0.31f + landColor.g * 0.37f + landColor.b * 0.32f;
            float fColorRand = BSRandom::Float0To1Seed(arParams.RandomSeed++);
            float fColorRange = pGrass->fColorRange;
            fColor *= (fColorRand - 0.5f) * (fColorRange * 0.5f) + (1.0f - fColorRange);
            if (fColor >= 1.0f)
                fColor = 0.99f;
            else if (fColor < 0.0f)
                fColor = 0.0f;

            pInstanceData[uiIndex++] = FUN_141c94510(fPosX);
            pInstanceData[uiIndex++] = FUN_141c94510(fPosY);
            pInstanceData[uiIndex++] = FUN_141c94510(fH);
            pInstanceData[uiIndex++] = FUN_141c94510(fColor);

            float fCos = BSRandom::Float0To1Seed(arParams.RandomSeed++) * 2.0f - 1.0f;
            float fSin = sqrtf(1.0f - fCos * fCos);
            NiMatrix3 rot;
            MakeZero(rot);
            MakeZRotation(rot, fSin, fCos);
            if (pGrass->bFitToSlope) {
                NiPoint3 kPerp = Perpendicular(landNormal);
                kPerp.Unitize();
                NiMatrix3 sloperot;
                NiPoint3 kCross = kPerp.Cross(landNormal);
                // Q14: zero the three w lanes first and write rows 1, 2, 0 so kCross stores last.
                sloperot.m_pEntry[0].v.w = 0.0f;
                sloperot.m_pEntry[1].v.w = 0.0f;
                sloperot.m_pEntry[2].v.w = 0.0f;
                sloperot.m_pEntry[1].v.x = kPerp.x;
                sloperot.m_pEntry[1].v.y = kPerp.y;
                sloperot.m_pEntry[1].v.z = kPerp.z;
                sloperot.m_pEntry[2].v.x = landNormal.x;
                sloperot.m_pEntry[2].v.y = landNormal.y;
                sloperot.m_pEntry[2].v.z = landNormal.z;
                sloperot.m_pEntry[0].v.x = kCross.x;
                sloperot.m_pEntry[0].v.y = kCross.y;
                sloperot.m_pEntry[0].v.z = kCross.z;
                rot = Multiply(sloperot, rot);
            }
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[0].m_pt[0]);
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[1].m_pt[0]);
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[2].m_pt[0]);
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[1].m_pt[2]);
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[0].m_pt[1]);
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[1].m_pt[1]);
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[2].m_pt[1]);
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[2].m_pt[2]);
            pInstanceData[uiIndex++] = FUN_141c94510(rot.m_pEntry[0].m_pt[2]);
            pInstanceData[uiIndex++] = FUN_141c94510((BSRandom::Float0To1Seed(arParams.RandomSeed++) * 2.0f - 1.0f) * pGrass->fHeightRange);
            pInstanceData[uiIndex++] = 0;
            pInstanceData[uiIndex++] = 0;
        }
    }
    return uiIndex / DAT_1436d8ad0;
}
}   // namespace f4m_140191e10
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
