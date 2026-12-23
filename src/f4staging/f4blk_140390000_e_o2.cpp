// src/f4staging/f4blk_140390000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14039e3c0
namespace f4m_14039e3c0 {
class TESLandTexture;

class TESObjectLAND
{
public:
    struct LoadedLandData {
        uint8_t pad0[0x63c0];
        TESLandTexture *defQuadTextures[4];
        TESLandTexture *quadTextures[4][12];
    };

    int GetTextureIndex(uint8_t quad, TESLandTexture *texture);
    int GetFirstFreeIndex(uint8_t quad, const TESLandTexture &texture);
    float GetDefaultTexturePercent(int quad, int pos) const;
    float GetTexturePercent(uint8_t quad, uint16_t pos, uint16_t layer);
    void SetTexturePercent(uint8_t quad, uint16_t pos, uint16_t layer, float percent);
    bool FreeLowUseTextures(uint8_t quad, float threshold);
    bool LoadVertices(bool a, bool b);
    void AddTexturePercent(uint8_t quad, uint16_t pos, TESLandTexture *texture, float percent);

    uint8_t pad0[0x28];
    uint8_t formFlags;
    uint8_t pad29[0x40 - 0x29];
    LoadedLandData *loadedData;
};

inline float ClampPercent(float value)
{
    if (value > 1.0f) {
        return 1.0f;
    }
    if (!(0.001f <= value)) {
        return 0.0f;
    }
    return value;
}

void TESObjectLAND::AddTexturePercent(uint8_t quad, uint16_t pos, TESLandTexture *texture, float percent)
{
    if ((formFlags & 8) == 0) {
        LoadVertices(false, true);
    }
    if (0.0f < percent && quad < 4 && pos < 0x121 && texture != 0 && loadedData != 0) {
        if (1.0f < percent) {
            percent = 1.0f;
        }
        int layer = -1;
        float current;
        if (texture != loadedData->defQuadTextures[quad]) {
            layer = GetTextureIndex(quad, texture);
            if (layer == -1) {
                layer = GetFirstFreeIndex(quad, *texture);
                if (layer == -1) {
                    if (!FreeLowUseTextures(quad, 1.0f)) {
                        return;
                    }
                    layer = GetFirstFreeIndex(quad, *texture);
                    if (layer == -1) {
                        return;
                    }
                }
                loadedData->quadTextures[quad][layer] = texture;
            }
            current = GetTexturePercent(quad, pos, (uint16_t)layer);
        }
        else {
            current = GetDefaultTexturePercent(quad, pos);
        }
        float scale = ((1.0f - current) - percent) / (1.0f - current);
        if (!(0.0f <= scale)) {
            scale = 0.0f;
        }
        uint16_t i = 0;
        do {
            float value = GetTexturePercent(quad, pos, i);
            if (i == layer) {
                value = value + percent;
            }
            else {
                value = value * scale;
            }
            SetTexturePercent(quad, pos, i, ClampPercent(value));
            i = i + 1;
        } while (i < 0xc);
    }
}
}   // namespace f4m_14039e3c0

// @f4 0x14039e600
namespace f4m_14039e600 {
class TESLandTexture;
class TESObjectLAND;
class TESWorldSpace;

struct LandLoadedData {
    unsigned char pad[0x6560];
    int cellX;
    int cellY;
};

class TESObjectCELL {
public:
    unsigned char pad0[0x40];
    unsigned char cellFlags;
    unsigned char pad1[0x87];
    TESWorldSpace *pWorld;
    int GetDataX() const;
    int GetDataY() const;
    TESObjectLAND *GetLand();
};

class TESWorldSpace {
public:
    TESObjectCELL *GetCellFromKey(unsigned int auiKey) const;
};

class TESObjectLAND {
public:
    unsigned char pad0[0x30];
    TESObjectCELL *pParentCell;
    unsigned char pad1[0x8];
    LandLoadedData *pLoadedData;

    void AddTexturePercent(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent);
    void AddTexturePercentAll(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent);
};

// src: PC_PDB_2019 0x14039e600
void TESObjectLAND::AddTexturePercentAll(unsigned char acBlock, unsigned short asVertIndex, TESLandTexture *apTexture, float afPercent)
{
    AddTexturePercent(acBlock, asVertIndex, apTexture, afPercent);
    unsigned short vi = asVertIndex;

    bool bLeft = false;
    bool bRight = false, bTop = false, bBottom = false;
    bool bWest = false, bEast = false, bNorthBlock = false, bSouthBlock = false;
    TESObjectCELL *pN = 0, *pS = 0;
    TESObjectCELL *pW = 0, *pE = 0, *pNW = 0, *pNE = 0, *pSW = 0, *pSE = 0;

    int cellX, cellY;
    if (pLoadedData) {
        cellX = pLoadedData->cellX;
    } else if (pParentCell) {
        cellX = pParentCell->GetDataX();
    } else {
        cellX = 0;
    }
    if (pLoadedData) {
        cellY = pLoadedData->cellY;
    } else if (pParentCell) {
        cellY = pParentCell->GetDataY();
    } else {
        cellY = 0;
    }

    TESWorldSpace *pWorld = (pParentCell->cellFlags & 1) ? 0 : pParentCell->pWorld;

    int y = vi / 17;
    int x = vi % 17;

    if (x == 0) {
        bLeft = true;
        if (acBlock % 2 == 0) {
            bWest = true;
            pW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | (unsigned short)cellY);
        }
    } else if ((vi + 1) % 17 == 0) {
        bRight = true;
        if ((acBlock + 1) % 2 == 0) {
            bEast = true;
            pE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | (unsigned short)cellY);
        }
    }

    if (y == 0) {
        bBottom = true;
        if ((acBlock & 0xfe) == 0) {
            bSouthBlock = true;
            unsigned short sy = cellY - 1;
            pS = pWorld->GetCellFromKey(((short)cellX << 16) | sy);
            if (bWest) {
                pSW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | sy);
            } else if (bEast) {
                pSE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | sy);
            }
        }
    } else if (y == 16) {
        bTop = true;
        if ((acBlock & 0xfe) == 2) {
            bNorthBlock = true;
            unsigned short ny = cellY + 1;
            pN = pWorld->GetCellFromKey(((short)cellX << 16) | ny);
            if (bWest) {
                pNW = pWorld->GetCellFromKey(((short)(cellX - 1) << 16) | ny);
            } else if (bEast) {
                pNE = pWorld->GetCellFromKey(((short)(cellX + 1) << 16) | ny);
            }
        }
    }

    if (bLeft) {
        unsigned short i = vi + 16;
        if (bWest) {
            if (pW)
                pW->GetLand()->AddTexturePercent(acBlock + 1, i, apTexture, afPercent);
        } else {
            AddTexturePercent(acBlock - 1, i, apTexture, afPercent);
        }
    } else if (bRight) {
        unsigned short i = vi - 16;
        if (bEast) {
            if (pE)
                pE->GetLand()->AddTexturePercent(acBlock - 1, i, apTexture, afPercent);
        } else {
            AddTexturePercent(acBlock + 1, i, apTexture, afPercent);
        }
    }

    if (bTop) {
        if (bNorthBlock) {
            if (pN)
                pN->GetLand()->AddTexturePercent(acBlock % 2, x, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pNW) pNW->GetLand()->AddTexturePercent(1, 16, apTexture, afPercent);
                } else {
                    if (pN) pN->GetLand()->AddTexturePercent(acBlock % 2 - 1, 16, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pNE) pNE->GetLand()->AddTexturePercent(0, 0, apTexture, afPercent);
                } else {
                    if (pN) pN->GetLand()->AddTexturePercent(acBlock % 2 + 1, 0, apTexture, afPercent);
                }
            }
        } else {
            AddTexturePercent(acBlock + 2, x, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pW) pW->GetLand()->AddTexturePercent(acBlock + 3, 16, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock + 1, 16, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pE) pE->GetLand()->AddTexturePercent(acBlock + 1, 0, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock + 3, 0, apTexture, afPercent);
                }
            }
        }
    } else if (bBottom) {
        vi += 272;
        if (bSouthBlock) {
            if (pS)
                pS->GetLand()->AddTexturePercent(acBlock + 2, vi, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pSW) pSW->GetLand()->AddTexturePercent(3, 288, apTexture, afPercent);
                } else {
                    if (pS) pS->GetLand()->AddTexturePercent(acBlock + 1, 288, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pSE) pSE->GetLand()->AddTexturePercent(2, 272, apTexture, afPercent);
                } else {
                    if (pS) pS->GetLand()->AddTexturePercent(acBlock + 3, 272, apTexture, afPercent);
                }
            }
        } else {
            AddTexturePercent(acBlock - 2, vi, apTexture, afPercent);
            if (bLeft) {
                if (bWest) {
                    if (pW) pW->GetLand()->AddTexturePercent(acBlock - 1, 288, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock - 3, 288, apTexture, afPercent);
                }
            } else if (bRight) {
                if (bEast) {
                    if (pE) pE->GetLand()->AddTexturePercent(acBlock - 3, 272, apTexture, afPercent);
                } else {
                    AddTexturePercent(acBlock - 1, 272, apTexture, afPercent);
                }
            }
        }
    }
}
}   // namespace f4m_14039e600

// @f4 0x14039ed80
namespace f4m_14039ed80 {
// src: PC_PDB_2019 0x14039ed80
// Reciprocal of 255, used to normalise an 8-bit usage sample.
extern float DAT_142c5b73c;

class TESObjectLAND {
public:
    struct LoadedLandData {
        uint8_t usage[0x63e0];
        void* textures[48];
    };

    static void RemoveTextureFromArrays(unsigned char, uint16_t, LoadedLandData*, bool);

    bool FreeLowUseTextures(unsigned char acBlock, float afMinUsage);

private:
    char reserved[64];
    LoadedLandData* pLoadedData;
};

bool TESObjectLAND::FreeLowUseTextures(unsigned char acBlock, float afMinUsage)
{
    bool removed = false;
    if (acBlock < 4) {
        const float inv255 = DAT_142c5b73c;
        uint16_t sampleCount = 289;
        for (uint16_t texture = 0; texture < 12; ++texture) {
            float totalUsage = 0.0f;
            if (texture < 12 && pLoadedData && pLoadedData->textures[acBlock * 12 + texture]) {
                for (uint16_t sample = 0; sample < sampleCount; ++sample) {
                    float sampleUsage = 0.0f;
                    if (sample < sampleCount)
                        sampleUsage = float(pLoadedData->usage[(acBlock * 289 + 388 + sample) * 12 + texture]) * inv255;
                    totalUsage += sampleUsage;
                }
            }
            if (!(totalUsage >= afMinUsage)) {
                RemoveTextureFromArrays(acBlock, texture, pLoadedData, true);
                removed = true;
            }
        }
    }
    return removed;
}
}   // namespace f4m_14039ed80
