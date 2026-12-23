// src/f4staging/f4blk_1403a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1403a37e0
namespace f4m_1403a37e0 {
class NiNode;
class QueuedFile;
class TESObjectCELL;

struct COORD_DATA
{
    float cellX, cellY;
    unsigned char cellCoordinates[0x8];
    int quadrantX, quadrantY, quadrant;
    float x, y;
    unsigned char gridCoordinates[0x1c];
    int corner, edgeStart, edgeEnd;
    bool oppositeDiagonal, secondTriangle;
};

class TESObjectLAND
{
public:
    bool GetLandHeight(const COORD_DATA& coords, float& height);

private:
    struct LoadedLandData
    {
        NiNode* blocks[4];
        float heights[4 * 17 * 17];
        unsigned char surfaceData[0x5330];
        int cellX, cellY;
        float baseHeight;
    };

    unsigned char formState[0x28];
    unsigned int flags;
    TESObjectCELL* pParentCell;
    QueuedFile* pQueuedTextures;
    LoadedLandData* pLoadedData;
};

extern "C" const float DAT_1436e9728;
extern "C" const float DAT_142c4cfe4;

// src: PC_PDB_2019 0x1403a37e0
bool TESObjectLAND::GetLandHeight(const COORD_DATA& coords, float& height)
{
    const ptrdiff_t tile = static_cast<ptrdiff_t>(coords.quadrant) * (17 * 17);
    const float base = pLoadedData->baseHeight;
    const float corner = base + pLoadedData->heights[tile + coords.corner];
    const float edgeStart = base + pLoadedData->heights[tile + coords.edgeStart];
    const float edgeEnd = base + pLoadedData->heights[tile + coords.edgeEnd];

    if (!coords.oppositeDiagonal) {
        const float adjacentSlope = (corner - edgeStart) * DAT_1436e9728;
        const float oppositeSlope = (edgeEnd - corner) * DAT_1436e9728;
        if (!coords.secondTriangle)
            height = adjacentSlope * coords.x + edgeStart + oppositeSlope * coords.y;
        else
            height = adjacentSlope * coords.y + edgeStart + oppositeSlope * coords.x;
    } else if (coords.secondTriangle) {
        const float x = DAT_142c4cfe4 - coords.x;
        const float y = DAT_142c4cfe4 - coords.y;
        const float xSlope = (corner - edgeEnd) * DAT_1436e9728;
        const float ySlope = (corner - edgeStart) * DAT_1436e9728;
        height = corner - (x * xSlope + y * ySlope);
    } else {
        const float xSlope = (edgeStart - corner) * DAT_1436e9728;
        const float ySlope = (edgeEnd - corner) * DAT_1436e9728;
        height = xSlope * coords.x + corner + ySlope * coords.y;
    }
    return true;
}
}   // namespace f4m_1403a37e0

// @f4 0x1403a3930
namespace f4m_1403a3930 {
extern float DAT_142c56184;

struct PathState {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
};

struct TargetDetail {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    uint32_t flags;
    uint32_t field44;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fieldA0;
    void* fieldA8;
    void* fieldB0;
    void* fieldB8;
    void* fieldC0;
    void* detail;
};

struct PathQuery {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    TargetDetail* target;
};

bool FUN_1403a2390(PathQuery* self, PathState* state, void* arg, int32_t mode);
bool FUN_1403a37e0(PathQuery* self, PathState* state, float* out);
float FUN_1404933b0(void* detail);

// FUN_1403a3930: evaluates the query and, when it fails, writes the default value for the target.
bool FUN_1403a3930(PathQuery* self, void* arg, float* out)
{
    PathState state;
    if (!FUN_1403a2390(self, &state, arg, 0)) {
        float value = DAT_142c56184;
        TargetDetail* target = self->target;
        if (target && !(target->flags & 1)) {
            void* detail = target->detail;
            if (detail)
                value = FUN_1404933b0(detail);
        }
        *out = value;
        return false;
    }
    return FUN_1403a37e0(self, &state, out);
}
}   // namespace f4m_1403a3930

// @f4 0x1403a39c0
namespace f4m_1403a39c0 {
struct FUN_1403a39c0_Result
{
    uint64_t unk00;
    float    value; // 0x08
    uint32_t unk0c;
};

void FUN_1403a6e40(void* a, void* b, void* c, FUN_1403a39c0_Result* result);

// Reasoned: condition-style getter: the value of the computed result.
bool FUN_1403a39c0(void* a, void* b, void* c, float* value)
{
    FUN_1403a39c0_Result result;
    FUN_1403a6e40(a, b, c, &result);
    *value = result.value;
    return true;
}
}   // namespace f4m_1403a39c0

// @f4 0x1403a39f0
namespace f4m_1403a39f0 {
extern "C" float DAT_142c48d68;
extern "C" float DAT_142c56184;
extern "C" float FUN_1404933b0(void* worldSpace);

struct Cell
{
    char gap[0x40];
    unsigned char flags;
    char gap2[0x87];
    void* worldSpace;
};

struct LoadedLandData
{
    char gap[0x20];
    float heights[1];
    char gap2[0x6544];
    float offset;
};

struct TESObjectLAND
{
    char gap[0x30];
    Cell* parentCell;
    char gap2[8];
    LoadedLandData* loadedData;
    float GetMinBlockHeight(int iblock);
};

// src: PC_PDB_2019 0x1403a39f0
float TESObjectLAND::GetMinBlockHeight(int iblock)
{
    __int64 block = iblock;
    if ((int)block > 15)
        return DAT_142c48d68;
    float minimum = DAT_142c48d68;
    for (int i = 0; i < 0x121; ++i)
    {
        float height;
        LoadedLandData* data = loadedData;
        if (!data)
        {
            height = DAT_142c56184;
            Cell* cell = parentCell;
            if (cell && !(cell->flags & 1) && cell->worldSpace)
                height = FUN_1404933b0(cell->worldSpace);
        }
        else
        {
            height = data->heights[block * 0x121 + i] + data->offset;
        }
        if (!(height >= minimum))
            minimum = height;
    }
    return minimum;
}
}   // namespace f4m_1403a39f0

// @f4 0x1403a3ce0
namespace f4m_1403a3ce0 {
struct Target;
struct Arg;

// src: reasoned name
struct Source {
    char unknown000[0x18];
    uint32_t first;
    char unknown01c[0x20];
    uint32_t second;
};

void FUN_1403a4560(Target* target, uint32_t first, uint32_t second, Arg* arg);

// Passes the source's two values on; always succeeds.
bool FUN_1403a3ce0(Target* target, const Source* source, Arg* arg)
{
    FUN_1403a4560(target, source->first, source->second, arg);
    return true;
}
}   // namespace f4m_1403a3ce0

// @f4 0x1403a3d00
namespace f4m_1403a3d00 {
extern "C" float fmodf(float dividend, float divisor);

class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}

    NiColorA& operator*=(float scale)
    {
        r *= scale;
        g *= scale;
        b *= scale;
        a *= scale;
        return *this;
    }

    NiColorA& operator+=(const NiColorA& color)
    {
        r += color.r;
        g += color.g;
        b += color.b;
        a += color.a;
        return *this;
    }

    NiColorA operator*(float scale) const
    {
        return NiColorA(*this) *= scale;
    }

    NiColorA operator+(const NiColorA& color) const
    {
        return NiColorA(*this) += color;
    }

    float r, g, b, a;
};

struct COORD_DATA {
    float cellX, cellY;
    float quadrantOffsetX, quadrantOffsetY;
    int quadrantX, quadrantY, quadrant;
    float x, y;
    int quadX, quadY, vertexQuadrant;
    NiPoint3 nearestVertexPosition;
    int nearestVertex;
    int corner, edgeStart, edgeEnd;
    bool oppositeDiagonal, secondTriangle;
};

class TESObjectLAND {
public:
    bool GetLandColor(const NiPoint3& point, NiColorA& color);
    bool GetCoordData(COORD_DATA* coords, const NiPoint3& point, unsigned int flags) const;
    void GetColorA(int quadrant, int vertex, NiColorA& color) const;
};

// src: PC_PDB_2019 0x1403a3d00
bool TESObjectLAND::GetLandColor(const NiPoint3& point, NiColorA& color)
{
    COORD_DATA coords;
    if (!GetCoordData(&coords, point, 5))
        return false;

    NiColorA corner, edgeStart, edgeEnd;
    const float x = fmodf(point.x, 128.0f) * (1.0f / 128.0f);
    const float y = fmodf(point.y, 128.0f) * (1.0f / 128.0f);
    const int quadrant = coords.quadrant;
    GetColorA(quadrant, coords.corner, corner);
    GetColorA(quadrant, coords.edgeStart, edgeStart);
    GetColorA(quadrant, coords.edgeEnd, edgeEnd);

    if (!coords.oppositeDiagonal && !coords.secondTriangle)
        color = (edgeStart * (1.0f - x) + corner * x) * (1.0f - y) + edgeEnd * y;
    if (!coords.oppositeDiagonal && coords.secondTriangle)
        color = (corner * (1.0f - x) + edgeEnd * x) * y + edgeStart * (1.0f - y);
    if (coords.oppositeDiagonal && !coords.secondTriangle)
        color = (corner * (1.0f - x) + edgeStart * x) * (1.0f - y) + edgeEnd * y;
    if (coords.oppositeDiagonal && coords.secondTriangle)
        color = (edgeEnd * (1.0f - x) + corner * x) * y + edgeStart * (1.0f - y);
    return true;
}
}   // namespace f4m_1403a3d00
