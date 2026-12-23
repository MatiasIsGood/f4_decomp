// src/f4staging/f4blk_140390000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x14039e290
namespace f4m_14039e290 {
class TESLandTexture;
class TESObjectCELL;

// src: PC_PDB_2019 (TESChildCell: an interface with a vtable, 8 bytes)
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 (TESObjectLAND : TESForm, TESChildCell; 0x48 bytes)
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    // src: reasoned layout of the loaded data (only the quad texture tables and the per-vertex alphas are used here)
    struct LoadedLandData
    {
        unsigned char ucPad0000[0x1230];
        unsigned char ucQuadTextureAlpha[4][289][12];     // 0x1230
        unsigned char ucPad4860[0x63c0 - 0x4860];
        TESLandTexture* pDefQuadTexture[4];               // 0x63c0
        TESLandTexture* pQuadTextureArray[4][12];         // 0x63e0
    };

    void SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex);

    // src: reasoned name (one vertex's alpha of a quad texture, 0..1; 0 when out of range or unloaded)
    float GetQuadTextureAlpha(unsigned char acBlock, unsigned short asVertex, unsigned short asTexture) const
    {
        float fAlpha = 0.0f;
        if (asVertex < 289 && asTexture < 12 && pLoadedData)
            fAlpha = pLoadedData->ucQuadTextureAlpha[acBlock][asVertex][asTexture] * (1.0f / 255.0f);
        return fAlpha;
    }

    unsigned char Data[8];          // 0x28 OBJ_LAND (not used here)
    TESObjectCELL* pParentCell;     // 0x30
    void* spQueuedTextures;         // 0x38 NiPointer<QueuedFile> (not used here)
    LoadedLandData* pLoadedData;    // 0x40
};

// src: PC_PDB_2019 0x14039e290
void TESObjectLAND::SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex)
{
    if (acBlock < 4 && asNewDefaultIndex < 12 && pLoadedData)
    {
        TESLandTexture* pOldDefault = pLoadedData->pDefQuadTexture[acBlock];
        pLoadedData->pDefQuadTexture[acBlock] = pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex];
        pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex] = pOldDefault;
        for (unsigned short i = 0; i < 289; ++i)
        {
            float fTotal = 0.0f;
            for (unsigned short j = 0; j < 12; ++j)
                fTotal += GetQuadTextureAlpha(acBlock, i, j);
            float fNewAlpha = 1.0f - fTotal;
            if (fNewAlpha < 0.0f)
                fNewAlpha = 0.0f;
            pLoadedData->ucQuadTextureAlpha[acBlock][i][asNewDefaultIndex] = (unsigned char)(fNewAlpha * 255.0f);
        }
    }
}
}   // namespace f4m_14039e290
