// src/f4staging/f4blk_1403a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1403a4560
namespace f4m_1403a4560 {
struct Color4 {
    float r, g, b, a;
};

extern Color4 DAT_143848ca0;

struct RGB {
    uint8_t r, g, b;
};

struct GridData {
    uint8_t pad00[0x4860];
    RGB colors[289][289];
};

struct TerrainObj {
    uint8_t pad00[0x40];
    GridData* grid;
};

void FUN_1403a4560(TerrainObj* self, int32_t y, int32_t x, Color4* out) {
    if (!self->grid) {
        *out = DAT_143848ca0;
        return;
    }
    const float inv255 = 1.0f / 255.0f;
    out->r = static_cast<float>(self->grid->colors[y][x].r) * inv255;
    out->g = static_cast<float>(self->grid->colors[y][x].g) * inv255;
    out->b = static_cast<float>(self->grid->colors[y][x].b) * inv255;
    out->a = 1.0f;
}
}   // namespace f4m_1403a4560

// @f4 0x1403a4620
namespace f4m_1403a4620 {
// src: PC_PDB_2019 (NiColorA)
class NiColorA
{
public:
    float r;    // 00
    float g;    // 04
    float b;    // 08
    float a;    // 0c
};

// src: PC_PDB_2019 (TESObjectLAND, reduced)
class TESObjectLAND
{
public:
    enum
    {
        QUAD_COUNT = 4,
        QUAD_VERTEX_COUNT = 289     // 17 x 17 vertices per quadrant
    };

    struct LoadedLandData
    {
        char cUnknown0000[0x4860];
        unsigned char ucVertexColors[QUAD_COUNT][QUAD_VERTEX_COUNT][3];    // 4860 rgb per vertex
    };

    void SetColorA(int aiBlock, int index, const NiColorA& arColor);

private:
    char cUnknown00[0x40];
    LoadedLandData* pLoadedData;    // 40
};

// src: PC_PDB_2019 0x1403a4620
// Stores a vertex colour of one quadrant as bytes (alpha is not kept).
void TESObjectLAND::SetColorA(int aiBlock, int index, const NiColorA& arColor)
{
    pLoadedData->ucVertexColors[aiBlock][index][0] = (unsigned char)(arColor.r * 255.0f);
    pLoadedData->ucVertexColors[aiBlock][index][1] = (unsigned char)(arColor.g * 255.0f);
    pLoadedData->ucVertexColors[aiBlock][index][2] = (unsigned char)(arColor.b * 255.0f);
}
}   // namespace f4m_1403a4620

// @f4 0x1403a46b0
namespace f4m_1403a46b0 {
extern "C" bool FUN_1403a2390(void* self, void* out, void* a3, uint32_t a4);

struct Cls_1403a46b0 {
    uint8_t unk00[0x40];
    void** table;
};

struct Cls_1403a46b0_sub {
    uint8_t unk00[0x128];
    void** ptr128;
    uint8_t unk130[2];
    uint16_t count132;
};

extern "C" void* FUN_1403a46b0(Cls_1403a46b0* self, void* a2)
{
    uint8_t buf[0x50];
    if (FUN_1403a2390(self, buf, a2, 8)) {
        void** table = self->table;
        if (table != nullptr) {
            uint32_t idx = *reinterpret_cast<uint32_t*>(buf + 0x18);
            Cls_1403a46b0_sub* sub = static_cast<Cls_1403a46b0_sub*>(table[idx]);
            if (sub != nullptr) {
                if (sub->count132 > 0) {
                    return *sub->ptr128;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_1403a46b0

// @f4 0x1403a4710
namespace f4m_1403a4710 {
uint64_t FUN_1403a4710(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        if (!(value2 == 0)) {
            const uint16_t value3 = *reinterpret_cast<const uint16_t*>(value2 + 0x132);
            if (!(value3 <= 0)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x128);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1403a4710
