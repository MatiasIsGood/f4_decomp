// src/f4staging/f4blk_1403a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <cstdint>

// @f4 0x1403a60e0
namespace f4m_1403a60e0 {
extern "C" int FUN_1403b1040(void* self);
extern "C" int FUN_1403b1060(void* self);
extern "C" float DAT_142c4cfe8;

struct Cls_1403a60e0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" float* FUN_1403a60e0(Cls_1403a60e0* self, float* out)
{
    int x;
    void* p = self->unk40;
    if (p != nullptr) {
        x = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p) + 0x6560);
    } else {
        void* q = self->unk30;
        if (q != nullptr) {
            x = FUN_1403b1040(q);
        } else {
            x = 0;
        }
    }
    out[0] = static_cast<float>(x << 12) + DAT_142c4cfe8;

    void* p2 = self->unk40;
    int y;
    if (p2 != nullptr) {
        y = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p2) + 0x6564);
    } else {
        void* q2 = self->unk30;
        if (q2 != nullptr) {
            y = FUN_1403b1060(q2);
        } else {
            y = 0;
        }
    }
    out[1] = static_cast<float>(y << 12) + DAT_142c4cfe8;

    void* p3 = self->unk40;
    float z;
    if (p3 != nullptr) {
        z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p3) + 0x6568);
    } else {
        z = 0.0f;
    }
    out[2] = z;
    return out;
}
}   // namespace f4m_1403a60e0

// @f4 0x1403a61a0
namespace f4m_1403a61a0 {
extern unsigned char DAT_1459d6b00;
void FUN_1403a7190();

void FUN_1403a61a0()
{
    FUN_1403a7190();
    DAT_1459d6b00 = 1;
}
}   // namespace f4m_1403a61a0

// @f4 0x1403a61c0
namespace f4m_1403a61c0 {
extern unsigned char DAT_1459d6b00;
void FUN_1403a7850();

void FUN_1403a61c0()
{
    if (DAT_1459d6b00 != 0)
    {
        FUN_1403a7850();
    }
    DAT_1459d6b00 = 0;
}
}   // namespace f4m_1403a61c0

// @f4 0x1403a67a0
namespace f4m_1403a67a0 {
struct TextureSet;

struct LandTexture {
  void *formData[4];
  TextureSet *textureSet;
  TextureSet *getSet() const { return textureSet; }
};

enum { layerCount = 12, verticesPerLayer = 17 * 17 };
typedef unsigned char LandWeights[verticesPerLayer];

// src: reasoned from merging terrain textures by set and assigning the base weight
void MergeLandTextureLayers(const LandTexture *base, LandTexture **layers, LandWeights *weights) {
  TextureSet *baseSet = base ? base->getSet() : 0;
  for (short layer = 0; layer < layerCount; ++layer) {
    TextureSet *set = layers[layer] ? layers[layer]->getSet() : 0;
    if (!set)
      continue;
    for (short other = layer + 1; other < layerCount; ++other) {
      TextureSet *otherSet = layers[other] ? layers[other]->getSet() : 0;
      if (otherSet && set == otherSet) {
        for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
          weights[layer][vertex] += weights[other][vertex];
          for (unsigned src = other + 1; src < layerCount; ++src)
            weights[src - 1][vertex] = weights[src][vertex];
          weights[layerCount - 1][vertex] = 0;
        }
        for (unsigned src = other + 1; src < layerCount; ++src)
          layers[src - 1] = layers[src];
        layers[layerCount - 1] = 0;
        --other;
      }
    }
    if (baseSet && set == baseSet) {
      for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
        for (unsigned src = layer + 1; src < layerCount; ++src)
          weights[src - 1][vertex] = weights[src][vertex];
        weights[layerCount - 1][vertex] = 0;
      }
      for (unsigned src = layer + 1; src < layerCount; ++src)
        layers[src - 1] = layers[src];
      layers[layerCount - 1] = 0;
      --layer;
    }
  }

  for (int vertex = 0; vertex < verticesPerLayer; ++vertex) {
    int sum = 0;
    for (unsigned layer = layerCount; layer > 0; --layer) {
      sum += weights[layer - 1][vertex];
      weights[layer][vertex] = weights[layer - 1][vertex];
    }
    int remainder = 255 - sum;
    remainder = remainder < 0 ? 0 : remainder;
    weights[0][vertex] = static_cast<unsigned char>(remainder > 255 ? 255 : remainder);
  }
}
}   // namespace f4m_1403a67a0

// @f4 0x1403a6a60
namespace f4m_1403a6a60 {
class BSGeometry;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiRTTI;
class NiAVObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};
class NiNode {
public:
    char sceneObject[0x128];
    NiAVObject** m_ppkData;
    unsigned short m_usMaxSize, m_usSize;
};
struct NiPoint2 { float x, y; };
struct CFilter { unsigned uiFilter; };
struct hknpBSMaterialProperties;
class CellHfCollision {
public:
    struct CreateData {
        NiPoint3 Scale, Translation;
        NiPoint2 Width;
        const float* pfHeightData;
        const unsigned short* pShapeTagData;
        BSGeometry** ppGeometry;
        unsigned iGeometryCount;
        float fOffset;
        int iBlockSize;
        float fFriction;
        CFilter CollisionFilter;
    };
    void Kill();
    bool Create(const CreateData&, hknpBSMaterialProperties*);
};
class ExtraDataList { public: CellHfCollision* GetCellHfCollision() const; };
class TESObjectCELL {
public:
    char cellComponents[0x48];
    ExtraDataList* spExtraList;
    void GetDataXandY(int&, int&) const;
};
struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase {};
extern void FUN_14005c490(CellHfCollision*, ShapeArray&, const CellHfCollision::CreateData&);
extern void FUN_1403aa540(ShapeArray*, bool);
extern int FUN_1403b5840(const TESObjectCELL*, unsigned);
namespace HeightField { unsigned QHighResEdgeSize(); }
extern float DAT_1436e98a0;
extern const float DAT_142c4cfe8, DAT_142c48d60;
extern NiPoint2 DAT_1459d6bc0;
extern unsigned DAT_1459d6bc8;
struct TESChildCell { virtual ~TESChildCell(); };
class TESObjectLAND : public TESForm, public TESChildCell {
public:
    struct LoadedLandData {
        NiNode* ppMesh[4];
        float pfHeights[1156];
        unsigned char pPercentArrays[13872];
        unsigned char pColors[3468];
        unsigned char pNormals[3468];
        ShapeArray SaveLoadHfDataA;
        char texturesAndBounds[0x6568 - 0x6390];
        float fBaseHeight;
    };
    struct { unsigned iFlags; } Data;
    TESObjectCELL* pParentCell;
    void* spQueuedTextures;
    LoadedLandData* pLoadedData;
    void CreateCellHfCollision(float*, unsigned short*, hknpBSMaterialProperties*, unsigned, bool);
};
// src: PC_PDB_2019 0x1403a6a60
void TESObjectLAND::CreateCellHfCollision(float* apHeights, unsigned short* apShapeTags, hknpBSMaterialProperties* apMaterialProperties, unsigned auiSize, bool abForce)
{
    if (!pParentCell) return;
    CellHfCollision* collision = pParentCell->spExtraList->GetCellHfCollision();
    if (!collision || !pLoadedData) return;
    if (!apHeights) apHeights = pLoadedData->pfHeights;
    collision->Kill();
    BSGeometry* pquadstrips[4];
    for (unsigned char quad = 0; quad < 4; ++quad) {
        pquadstrips[quad] = 0;
        NiNode* node = pLoadedData->ppMesh[quad];
        if (node && (FUN_1403b5840(pParentCell, quad) != 2 || abForce)) {
            pquadstrips[quad] = node->m_usSize > 0 && node->m_ppkData[0] ? node->m_ppkData[0]->IsGeometry() : 0;
        }
    }
    CellHfCollision::CreateData cdata;
    cdata.pfHeightData = apHeights;
    cdata.pShapeTagData = apShapeTags;
    cdata.ppGeometry = pquadstrips;
    cdata.iGeometryCount = 4;
    cdata.fFriction = DAT_1436e98a0;
    cdata.CollisionFilter.uiFilter = 0x10011;
    cdata.fOffset = pLoadedData->fBaseHeight;
    unsigned edge = (Data.iFlags & 0x20) ? HeightField::QHighResEdgeSize() : 17;
    float scale = DAT_142c4cfe8 / float(edge - 1);
    cdata.Scale.x = scale;
    cdata.Scale.y = DAT_142c48d60;
    cdata.Scale.z = scale;
    cdata.iBlockSize = edge;
    int ix, iy;
    pParentCell->GetDataXandY(ix, iy);
    if (!(DAT_1459d6bc8 & 1)) {
        DAT_1459d6bc8 |= 1;
        DAT_1459d6bc0.x = DAT_142c4cfe8;
        DAT_1459d6bc0.y = DAT_142c4cfe8;
    }
    const NiPoint2& halfCell = DAT_1459d6bc0;
    const NiPoint2 center = {float(ix * 4096) + halfCell.x, float(iy * 4096) + halfCell.y};
    cdata.Translation.x = center.x;
    cdata.Translation.y = center.y;
    cdata.Translation.z = 0.0f;
    cdata.Width = halfCell;
    if (!pLoadedData->SaveLoadHfDataA.size)
        collision->Create(cdata, apMaterialProperties);
    else
        FUN_14005c490(collision, pLoadedData->SaveLoadHfDataA, cdata);
    FUN_1403aa540(&pLoadedData->SaveLoadHfDataA, true);
}
}   // namespace f4m_1403a6a60

// @f4 0x1403a6d30
namespace f4m_1403a6d30 {
struct Object_1403a6d30
{
    uint32_t FUN_1403a6d30() const;

    uint8_t unk00[0x28];
    uint32_t unkBits : 5; // 0x28
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_1403a6d30::FUN_1403a6d30() const
{
    return flag;
}
}   // namespace f4m_1403a6d30

// @f4 0x1403a6e40
namespace f4m_1403a6e40 {
extern float DAT_142c56184;
extern float DAT_140000000[];

extern "C" float FUN_1404933b0(void* p);

struct TESForm_1403a6e40
{
    char pad00[0x40];
    uint8_t flags40;
    char pad41[0xc8 - 0x41];
    void* world;
};

struct LoadedLandData_1403a6e40
{
    char pad00[0x20];
    float heights[1];
};

class TESObjectLAND
{
public:
    char pad00[0x30];
    TESForm_1403a6e40* parentCell;
    char pad38[8];
    LoadedLandData_1403a6e40* loadedData;

    // src: PC_PDB_2019 0x1403a6e40
    void GetVertex(int aiblock, int index, NiPoint3& vert) const;
};

void TESObjectLAND::GetVertex(int aiblock, int index, NiPoint3& vert) const
{
    if (!loadedData)
    {
        TESForm_1403a6e40* cell = parentCell;
        float height = DAT_142c56184;
        if (cell && !(cell->flags40 & 1) && cell->world)
            height = FUN_1404933b0(cell->world);
        vert.z = height;
        vert.x = 0.0f;
        vert.y = 0.0f;
        return;
    }
    int row = index / 17;
    int col = index - row * 17;
    vert.x = (float)(col * 128) + DAT_140000000[aiblock + 0x59d6b38 / 4];
    vert.y = (float)(row * 128) + DAT_140000000[aiblock + 0x59d6b48 / 4];
    float z = loadedData->heights[aiblock * 0x121 + index];
    vert.z = z;
    vert.z = vert.z + *(float*)((char*)loadedData + 0x6568);
}
}   // namespace f4m_1403a6e40

// @f4 0x1403a6f20
namespace f4m_1403a6f20 {
class NiPoint3 {
public:
    float x, y, z;
    void Unitize();
};

struct NormalTriplet {
    int8_t x, y, z;
};

struct LandData {
    uint8_t pad00[0x55EC];
    NormalTriplet normals[289][289];
};

struct TESObjectLAND {
    uint8_t pad00[0x40];
    LandData* data;
};

void FUN_1403a6f20(const TESObjectLAND* land, int32_t row, int32_t col, NiPoint3* out) {
    if (!land->data) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 1.0f;
        return;
    }
    out->x = static_cast<float>(land->data->normals[row][col].x) * (1.0f / 127.0f);
    out->y = static_cast<float>(land->data->normals[row][col].y) * (1.0f / 127.0f);
    out->z = static_cast<float>(land->data->normals[row][col].z) * (1.0f / 127.0f);
    out->Unitize();
}
}   // namespace f4m_1403a6f20

// @f4 0x1403a6fc0
namespace f4m_1403a6fc0 {
extern "C" void FUN_1403a6fc0(void* self, int32_t x, int32_t y, void* r9)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint8_t* field = *reinterpret_cast<uint8_t**>(base + 0x40);
    if (field != nullptr) {
        float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r9) + 8);
        value -= *reinterpret_cast<float*>(field + 0x6568);
        int64_t ix = static_cast<int64_t>(x);
        int64_t iy = static_cast<int64_t>(y);
        int64_t index = ix * 0x121 + iy;
        *reinterpret_cast<float*>(field + index * 4 + 0x20) = value;
    }
}
}   // namespace f4m_1403a6fc0
