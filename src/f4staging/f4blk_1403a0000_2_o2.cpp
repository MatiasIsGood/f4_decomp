// src/f4staging/f4blk_1403a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x1403a2230
namespace f4m_1403a2230 {
// Bit 2 of this global setting asks for land quads to be culled.
extern const uint32_t DAT_1459d6be0;

class TESObjectCELL
{
public:
    enum QUAD_HIDE_STATE
    {
        QUAD_HIDE_NONE = 0,
        QUAD_HIDE_HIDDEN = 1,
        QUAD_HIDE_ALL_POSITIONS = 2
    };

    QUAD_HIDE_STATE GetHideLand(uint32_t auiQuad) const;

    char Reserved00[0x44];
    uint8_t ucCellState;     // 0x44
    char Reserved45[0x3b];
    uint32_t uiCellFlags;    // 0x80
};

// The land object's own data, OBJ_LAND.
struct OBJ_LAND
{
    uint32_t uiLowFlags : 10;   // bits 0 to 9
    uint32_t bBlocked : 1;      // bit 10
    uint32_t uiRest : 21;
    uint32_t uiFormType;        // 0x04
};

class TESObjectLAND
{
public:
    char Reserved00[0x28];        // TESForm and TESChildCell
    OBJ_LAND Data;                // 0x28
    TESObjectCELL* pParentCell;   // 0x30

    bool ShouldQuadBeCulled(uint32_t auiQuad, bool abAllowAttaching) const;
};

bool TESObjectLAND::ShouldQuadBeCulled(uint32_t auiQuad, bool abAllowAttaching) const   // src: PC_PDB_2019 0x1403a2230
{
    bool bCulled = (DAT_1459d6be0 >> 2) & 1;

    if (pParentCell)
    {
        uint8_t ucState = pParentCell->ucCellState;

        bCulled |= !(ucState == 8 || (abAllowAttaching && ucState == 7)) ||
                   pParentCell->GetHideLand(auiQuad) >= TESObjectCELL::QUAD_HIDE_HIDDEN;

        bool bBlocked = Data.bBlocked;
        bCulled |= bBlocked && pParentCell->uiCellFlags == 0;
    }

    return bCulled;
}
}   // namespace f4m_1403a2230

// @f4 0x1403a22c0
namespace f4m_1403a22c0 {
extern uint32_t DAT_1459d6be0;      // land/terrain settings flags

class TESObjectCELL {
public:
    enum QUAD_HIDE_STATE { kNone = 0 };
    QUAD_HIDE_STATE GetHideLand(unsigned int auiQuad) const;

    char pad00[0x44];
    unsigned char cCellState;           // 0x44
    char pad45[0x80 - 0x45];
    int iHideLandCount;                 // 0x80
};

class LandNode_1403a22c0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void SetCulled(bool abCull);
};

class TESObjectLAND {
public:
    struct LoadedLandData {
        LandNode_1403a22c0* pNodes[4];
    };

    void UpdateCullState();
    bool IsNoHide() const { return (Data >> 10) & 1; }

    char pad00[0x28];
    uint32_t Data;                      // 0x28
    char pad2c[0x30 - 0x2c];
    TESObjectCELL* pParentCell;         // 0x30
    char pad38[0x40 - 0x38];
    LoadedLandData* pLoadedData;        // 0x40
};

// src: PC_PDB_2019 0x1403a22c0
void TESObjectLAND::UpdateCullState()
{
    if (pLoadedData) {
        for (unsigned int i = 0; i < 4; ++i) {
            LandNode_1403a22c0* node = pLoadedData->pNodes[i];
            if (node) {
                bool bCull = (DAT_1459d6be0 >> 2) & 1;
                TESObjectCELL* cell = pParentCell;
                if (cell) {
                    bCull |= (cell->cCellState != 8 || cell->GetHideLand(i) >= 1);
                    bCull |= (IsNoHide() && pParentCell->iHideLandCount == 0);
                }
                node->SetCulled(bCull);
            }
        }
    }
}
}   // namespace f4m_1403a22c0

// @f4 0x1403a28e0
namespace f4m_1403a28e0 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float x, y, z;
};

struct COORD_DATA {
    float cellX, cellY;
    float quadrantX, quadrantY;
    int quadrantColumn, quadrantRow;
    int quadrant;
    float squareX, squareY;
    int squareColumn, squareRow;
    int vertexQuadrant;
    NiPoint3 vertexLocation;
    int vertexIndex;
};

class TESObjectCELL {
public:
    void GetDataXandY(int& x, int& y) const;
};

struct LAND_LOADED_DATA {
    char geometryData[0x6560];
    int cellX, cellY;
};

class TESObjectLAND {
    char formData[0x30];
    TESObjectCELL* parentCell;
    void* landData;
    LAND_LOADED_DATA* loadedData;

    void GetCellCoordinates(int& x, int& y) const {
        if (loadedData) {
            x = loadedData->cellX;
            y = loadedData->cellY;
        } else if (parentCell) {
            parentCell->GetDataXandY(x, y);
        } else {
            y = 0;
            x = 0;
        }
    }

public:
    void GetVertexLocation(unsigned int quadrant, unsigned int vertex, int* cellX, int* cellY,
                           NiPoint3& location) const;
    bool GetCoordData(COORD_DATA* coords, int quadrant, int vertex, int* cellX, int* cellY) const;
};

// src: PC_PDB_2019 0x1403a28e0
bool TESObjectLAND::GetCoordData(COORD_DATA* coords, int quadrant, int vertex, int* cellX, int* cellY) const {
    const float cellSize = 4096.0f;
    const int quadrantSize = 2048;

    NiPoint3 location;
    GetVertexLocation(quadrant, vertex, cellX, cellY, location);

    int x, y;
    GetCellCoordinates(x, y);

    const float originX = static_cast<float>(cellX ? *cellX : x) * cellSize;
    const float originY = static_cast<float>(cellY ? *cellY : y) * cellSize;

    coords->quadrant = quadrant;
    coords->vertexIndex = vertex;
    coords->vertexQuadrant = quadrant;
    coords->vertexLocation = location;

    const float landX = location.x - originX;
    const float landY = location.y - originY;
    coords->cellX = landX;
    coords->cellY = landY;

    coords->quadrantColumn = static_cast<int>(landX / static_cast<float>(quadrantSize));
    const int localX = static_cast<int>(landX);
    if (localX % quadrantSize == 0 && localX != 0) {
        --coords->quadrantColumn;
    }

    coords->quadrantRow = static_cast<int>(landY / static_cast<float>(quadrantSize));
    const int localY = static_cast<int>(landY);
    if (localY % quadrantSize == 0 && localY != 0) {
        --coords->quadrantRow;
    }

    const int row = coords->quadrantRow;
    const int column = coords->quadrantColumn;
    const float quadrantOriginX = static_cast<float>(column * quadrantSize) + originX;
    const float quadrantOriginY = static_cast<float>(row * quadrantSize) + originY;
    coords->quadrant = column + 2 * row;
    coords->quadrantX = location.x - quadrantOriginX;
    coords->quadrantY = location.y - quadrantOriginY;
    return true;
}
}   // namespace f4m_1403a28e0

// @f4 0x1403a2ac0
namespace f4m_1403a2ac0 {
// src: PC_PDB_2019 0x1403a2ac0

class TESObjectCELL {
public:
    int GetDataX() const;
    int GetDataY() const;
};

struct LoadedLandData {
    uint64_t f00[0x6560 / 8];
    int iX; // +0x6560
    int iY; // +0x6564
};

class TESObjectLAND {
public:
    uint64_t f00[0x30 / 8];
    TESObjectCELL* pParentCell; // +0x30
    uint64_t f38;
    LoadedLandData* pLoadedData; // +0x40

    void GetVertexLocation(
        int iQuadrant,
        unsigned int uiVertex,
        const int* apiX,
        const int* apiY,
        NiPoint3* apOut) const;
};

// src: PC_PDB_2019 0x1403a2ac0
void TESObjectLAND::GetVertexLocation(
    int iQuadrant,
    unsigned int uiVertex,
    const int* apiX,
    const int* apiY,
    NiPoint3* apOut) const
{
    int iX = apiX ? *apiX : (pLoadedData ? pLoadedData->iX : (pParentCell ? pParentCell->GetDataX() : 0));
    apOut->x = static_cast<float>(iX << 12);

    int iY = apiY ? *apiY : (pLoadedData ? pLoadedData->iY : (pParentCell ? pParentCell->GetDataY() : 0));

    apOut->z = 0.0f;
    unsigned int uiRow = uiVertex / 17;
    unsigned int uiCol = uiVertex % 17;
    apOut->x = static_cast<float>(uiCol << 7) +
        (static_cast<float>((iQuadrant & 1) << 11) + apOut->x);
    apOut->y = static_cast<float>((iQuadrant & 2) << 10) +
        static_cast<float>(iY << 12) +
        static_cast<float>(uiRow << 7);
}
}   // namespace f4m_1403a2ac0

// @f4 0x1403a2f70
#pragma push_macro("FORM_SLOTS")
namespace f4m_1403a2f70 {
extern SettingT<INISettingCollection> fTexturePctThreshold;
extern SettingT<INISettingCollection> iMaxGrassTypesPerTexture;
extern float DAT_1436e35e8;  // TESGrass::fWaveOffsetRange.uValue.f

class TESModel {
public:
    virtual void Initialize();
    virtual void Clear();
    virtual void Copy();
    virtual void InitializeComponent();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual const char* GetModel() const;
};

class TESGrass {
public:
#define FORM_SLOTS(prefix) virtual void FormSlot##prefix##0(); virtual void FormSlot##prefix##1(); virtual void FormSlot##prefix##2(); virtual void FormSlot##prefix##3(); virtual void FormSlot##prefix##4(); virtual void FormSlot##prefix##5(); virtual void FormSlot##prefix##6(); virtual void FormSlot##prefix##7();
    FORM_SLOTS(0) FORM_SLOTS(1) FORM_SLOTS(2) FORM_SLOTS(3)
    FORM_SLOTS(4) FORM_SLOTS(5) FORM_SLOTS(6) FORM_SLOTS(7)
    FORM_SLOTS(8) FORM_SLOTS(9) FORM_SLOTS(A) FORM_SLOTS(B)
#undef FORM_SLOTS
    virtual void FormSlotC0();
    virtual void FormSlotC1();
    virtual void FormSlotC2();
    virtual void FormSlotC3();
    virtual void FormSlotC4();
    virtual void FormSlotC5();
    virtual void FormSlotC6();
    virtual unsigned char GetDensity() const;
    virtual void SetDensity(unsigned char);
    virtual void GrassSlot105();
    virtual void GrassSlot106();
    virtual void GrassSlot107();
    virtual void GrassSlot108();
    virtual void GrassSlot109();
    virtual void GrassSlot110();
    virtual void GrassSlot111();
    virtual void GrassSlot112();
    virtual void GrassSlot113();
    virtual void GrassSlot114();
    virtual float GetPositionRange() const;
    virtual void SetPositionRange(float);
    virtual float GetHeightRange() const;
    virtual void SetHeightRange(float);
    virtual float GetColorRange() const;
    virtual void SetColorRange(float);
    virtual float GetWavePeriod() const;
    virtual void SetWavePeriod(float);
    virtual bool UsesVertexLighting() const;
    virtual void SetVertexLighting(bool);
    virtual bool UsesUniformScaling() const;
    virtual void SetUniformScaling(bool);
    virtual bool FitsToSlope() const;

    unsigned char formState[0xc];
    unsigned int formID;
    unsigned char boundObjectState[0x50];
    TESModel model;
};

class TESGrassAreaParam {
public:
    const char* modelPath;
    unsigned int formID;
    float positionRange;
    float heightRange;
    float colorRange;
    float waveOffsetRange;
    float wavePeriod;
    bool vertexLighting;
    bool uniformScaling;
    bool fitToSlope;
    unsigned int reserved;
    float density[9];

    static float AverageDensity(const TESGrassAreaParam* parameters, unsigned int index)
    {
        float total = 0.0f;
        for (unsigned int sample = 0; sample < SampleCount; ++sample) {
            const float sampleDensity = parameters[index].density[sample];
            total = sample == 0 ? sampleDensity : total + sampleDensity;
        }
        return total * (1.0f / 9.0f);
    }

    void ClearDensity()
    {
        for (int sample = 0; sample < SampleCount; ++sample) {
            density[sample] = 0.0f;
        }
    }

    enum { SampleCount = 9 };
};
static_assert(sizeof(TESGrassAreaParam) == 0x50, "Grass parameter stride");

class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};

class TESObjectLAND {
public:
    int GetGrassParameters(int quadrant, int vertex, TESGrassAreaParam* parameters, unsigned int capacity) const;
    float GetDefaultTexturePercent(int quadrant, int vertex) const;

private:
    enum { VerticesPerSide = 17, VerticesPerQuadrant = 289, TextureLayerCount = 12 };
    struct LoadedLand {
        unsigned char vertexData[0x1230];
        unsigned char textureAlpha[4][VerticesPerQuadrant][TextureLayerCount];
        unsigned char geometryData[0x1b60];
        TESLandTexture* defaultTexture[4];
        TESLandTexture* textures[4][TextureLayerCount];
    };
    static_assert(offsetof(LoadedLand, defaultTexture) == 0x63c0, "Land texture offset");

    static unsigned char BlendAlpha(const LoadedLand* land, int64_t quadrant, int64_t vertex,
                                    unsigned int layer)
    {
        // One byte per layer, with one row for each vertex.
        static_assert(offsetof(LoadedLand, textureAlpha) % TextureLayerCount == 0,
                      "Land alpha rows start on a row boundary");
        const int64_t row = vertex + offsetof(LoadedLand, textureAlpha) / TextureLayerCount
            + quadrant * VerticesPerQuadrant;
        return (reinterpret_cast<const unsigned char*>(land) + row * TextureLayerCount)[layer];
    }

    unsigned char formState[0x40];
    LoadedLand* loadedLand;
};

// src: PC_PDB_2019 0x1403a2f70
int TESObjectLAND::GetGrassParameters(int quadrant, int vertex, TESGrassAreaParam* parameters,
                                     unsigned int capacity) const
{
    float threshold = fTexturePctThreshold.uValue.f;
    if (!(threshold >= 0.0f)) {
        threshold = 0.0f;
    } else if (threshold > 1.0f) {
        threshold = 0.9f;
    }
    const int maxGrassTypes = iMaxGrassTypesPerTexture.uValue.i;
    unsigned int count = 0;

    // A quadrant's base texture gets the coverage left over by the blend textures.
    if (loadedLand->defaultTexture[quadrant]) {
        BSSimpleList<TESGrass*>* node = loadedLand->defaultTexture[quadrant]->GetGrassList();
        int grassTypes = 0;
        for (; node; node = node->m_pkNext) {
            if (count >= capacity || grassTypes > maxGrassTypes) {
                break;
            }
            TESGrass* grass = node->m_item;
            if (grass) {
                ++grassTypes;
                TESGrassAreaParam& area = parameters[count];
                memset(&area, 0, sizeof(area));
                area.modelPath = grass->model.GetModel();
                area.formID = grass->formID;
                area.waveOffsetRange = DAT_1436e35e8;
                area.wavePeriod = grass->GetWavePeriod();
                area.colorRange = grass->GetColorRange();
                area.positionRange = grass->GetPositionRange();
                area.heightRange = grass->GetHeightRange();
                area.vertexLighting = grass->UsesVertexLighting();
                area.fitToSlope = grass->FitsToSlope();
                area.uniformScaling = grass->UsesUniformScaling();
                const float density = grass->GetDensity() * 0.01f;
                area.density[0] = GetDefaultTexturePercent(quadrant, vertex - VerticesPerSide - 1) > threshold ? density : 0.0f;
                area.density[1] = GetDefaultTexturePercent(quadrant, vertex - VerticesPerSide) > threshold ? density : 0.0f;
                area.density[2] = GetDefaultTexturePercent(quadrant, vertex - VerticesPerSide + 1) > threshold ? density : 0.0f;
                area.density[3] = GetDefaultTexturePercent(quadrant, vertex - 1) > threshold ? density : 0.0f;
                area.density[4] = GetDefaultTexturePercent(quadrant, vertex) > threshold ? density : 0.0f;
                area.density[5] = GetDefaultTexturePercent(quadrant, vertex + 1) > threshold ? density : 0.0f;
                area.density[6] = GetDefaultTexturePercent(quadrant, vertex + VerticesPerSide - 1) > threshold ? density : 0.0f;
                area.density[7] = GetDefaultTexturePercent(quadrant, vertex + VerticesPerSide) > threshold ? density : 0.0f;
                area.density[8] = GetDefaultTexturePercent(quadrant, vertex + VerticesPerSide + 1) > threshold ? density : 0.0f;
                if (!(TESGrassAreaParam::AverageDensity(parameters, count) >= threshold)) {
                    area.ClearDensity();
                }
                ++count;
            }
        }
    }

    // A blend texture must cover at least one vertex of the 3-by-3 neighborhood.
    ptrdiff_t textureSlot = 0;
    for (unsigned short layer = 0; layer < TextureLayerCount; ++layer, ++textureSlot) {
        const unsigned int layerIndex = layer;
        if (loadedLand->textures[quadrant][textureSlot] &&
            (BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide + 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, vertex, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide - 1, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide, layerIndex) > 25 ||
             BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide + 1, layerIndex) > 25)) {
            int grassTypes = 0;
            BSSimpleList<TESGrass*>* node = loadedLand->textures[quadrant][textureSlot]->GetGrassList();
            for (; node; node = node->m_pkNext) {
                if (count >= capacity || grassTypes > maxGrassTypes) {
                    break;
                }
                TESGrass* grass = node->m_item;
                if (grass) {
                    ++grassTypes;
                    TESGrassAreaParam& area = parameters[count];
                    memset(&area, 0, sizeof(area));
                    area.modelPath = grass->model.GetModel();
                    area.formID = grass->formID;
                    area.waveOffsetRange = DAT_1436e35e8;
                    area.wavePeriod = grass->GetWavePeriod();
                    area.colorRange = grass->GetColorRange();
                    area.positionRange = grass->GetPositionRange();
                    area.heightRange = grass->GetHeightRange();
                    area.vertexLighting = grass->UsesVertexLighting();
                    area.fitToSlope = grass->FitsToSlope();
                    area.uniformScaling = grass->UsesUniformScaling();
                    const float density = grass->GetDensity() * 0.01f;
                    const unsigned int alphaThreshold = static_cast<unsigned int>(threshold * 255.0f);
                    area.density[2] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[1] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[0] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - VerticesPerSide - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[5] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[4] =
                        BlendAlpha(loadedLand, quadrant, vertex, layerIndex) > alphaThreshold ? density : 0.0f;
                    area.density[3] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[8] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide + 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[7] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    area.density[6] =
                        BlendAlpha(loadedLand, quadrant, static_cast<int64_t>(vertex) + VerticesPerSide - 1, layerIndex)
                            > alphaThreshold ? density : 0.0f;
                    if (!(TESGrassAreaParam::AverageDensity(parameters, count) >= threshold)) {
                        area.ClearDensity();
                    }
                    ++count;
                }
            }
        }
    }
    return count;
}
}   // namespace f4m_1403a2f70
#pragma pop_macro("FORM_SLOTS")
