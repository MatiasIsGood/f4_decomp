// src/f4staging/f4blk_1428a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x1428ad130
namespace f4m_1428ad130 {
extern const float DAT_142c48d68;
extern const float DAT_142c4b1f4;

namespace Umbra {
class Vector3 {
  public:
    float v[3];
    Vector3(float a, float b, float c) {
        v[0] = a;
        v[1] = b;
        v[2] = c;
    }
};

struct PortalTome;
struct VertexOffset {
    unsigned bytes;

    const Vector3 *resolve(const PortalTome *tome) const {
        return reinterpret_cast<const Vector3 *>(reinterpret_cast<const char *>(tome) + bytes);
    }
};

struct PortalTome {
    unsigned version, checksum, byteSize, metadata[2];
    Vector3 minimum, maximum;
    unsigned spatialIndex[17];
    VertexOffset gateVertices;
};

struct PortalGeometry {
    const PortalTome *tome;
    int targetCluster, numGates;
    Vector3 cachedMin, cachedMax;
    Vector3 center, boundMin, boundMax;
    int numVertices, firstVertex;
    int gateIndices[16];
    bool userPortal;
};

static inline const float &smaller(const float &a, const float &b) { return a <= b ? a : b; }
static inline const float &larger(const float &a, const float &b) { return a >= b ? a : b; }

struct PortalBounds {
    Vector3 low, high;
    void include(Vector3 point) {
        low = Vector3(smaller(low.v[0], point.v[0]), smaller(low.v[1], point.v[1]),
                      smaller(low.v[2], point.v[2]));
        high = Vector3(larger(high.v[0], point.v[0]), larger(high.v[1], point.v[1]),
                       larger(high.v[2], point.v[2]));
    }
};

static inline const PortalGeometry *geometryFor(const void *handle) {
    if (!handle)
        return 0;
    return reinterpret_cast<const PortalGeometry *>((reinterpret_cast<uintptr_t>(handle) + 7) &
                                                    ~uintptr_t(7));
}

class PortalInfo {
    unsigned char m_mem[160];

  public:
    void getAABB(Vector3 &minimum, Vector3 &maximum) const;
};

// src: PDB 1.10.155
void PortalInfo::getAABB(Vector3 &minimum, Vector3 &maximum) const {
    const PortalGeometry *geometry = geometryFor(m_mem);
    if (geometry->userPortal) {
        PortalBounds bounds = {Vector3(DAT_142c48d68, DAT_142c48d68, DAT_142c48d68),
                               Vector3(DAT_142c4b1f4, DAT_142c4b1f4, DAT_142c4b1f4)};
        const int count = geometry->numVertices;
        const VertexOffset offset = geometry->tome->gateVertices;
        for (int i = 0; i < count; ++i) {
            const int index = geometry->firstVertex + i;
            const Vector3 *vertices = offset.resolve(geometry->tome);
            bounds.include(vertices[index]);
        }
        minimum = bounds.low;
        maximum = bounds.high;
    } else {
        minimum = geometry->cachedMin;
        maximum = geometry->cachedMax;
    }
}
} // namespace Umbra
}   // namespace f4m_1428ad130

// @f4 0x1428ad7a0
namespace f4m_1428ad7a0 {
struct Object;

struct Memberf0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf0];
	Memberf0_Object kf0;
};

void FUN_1428af2b0(unsigned __int64, void*, Object*);

unsigned int FUN_1428ad7a0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1428af2b0(auiArg1, &apThis->kf0, apThis);
	return 0;
}
}   // namespace f4m_1428ad7a0

// @f4 0x1428ada60
namespace f4m_1428ada60 {
// Projects a normalised-device-space box (min/max corners in [-1, 1]) onto a 128 x 128 raster: the covered
// pixel rectangle is clamped to the raster and the near depth is mapped to 16 bits. False when the rectangle
// is empty or the box lies behind the near plane. Real name unknown.
class Raster1428ada60 {
public:
    bool FUN_1428ada60(int& riLeft, int& riBottom, int& riRight, int& riTop, int& riDepth,
                       const float* apMin, const float* apMax);
};

bool Raster1428ada60::FUN_1428ada60(int& riLeft, int& riBottom, int& riRight, int& riTop, int& riDepth,
                                    const float* apMin, const float* apMax)
{
    riLeft = (int)((apMin[0] + 1.0f) * 0.5f * 128.0f);
    riLeft = std::max(riLeft, 0);
    riTop = (int)((apMin[1] + 1.0f) * 0.5f * 128.0f);
    riTop = std::max(riTop, 0);
    riRight = 1 - (int)((apMax[0] + 1.0f) * -0.5f * 128.0f);
    riRight = std::min(riRight, 128);
    riBottom = 1 - (int)((apMax[1] + 1.0f) * -0.5f * 128.0f);
    riBottom = std::min(riBottom, 128);
    if (riLeft >= riRight || riTop >= riBottom || apMax[2] < 0.0f)
        return false;
    riDepth = 1 - (int)(apMax[2] * -65534.0f);
    riDepth = std::min(riDepth, 0xffff);
    return true;
}
}   // namespace f4m_1428ada60

// @f4 0x1428adec0
namespace f4m_1428adec0 {
struct TomeInfo_1428adec0
{
    uint8_t pad[0x18];
    uint32_t count; // +0x18
};

struct TomeSource_1428adec0
{
    uint8_t pad0[8];
    TomeInfo_1428adec0* info; // +8
    void* arg; // +0x10
    void* base; // +0x18
    uint8_t pad1[8];
    uint32_t total; // +0x28
};

struct TomeMetrics_1428adec0
{
    uint32_t count;
    uint32_t size;
};

struct ExtPortals_1428adec0
{
    void* base; // +0
    TomeMetrics_1428adec0 metrics; // +8
    uint32_t offset; // +0x10
};

uint32_t FUN_1428a4310(void* arg); // src: reasoned

ExtPortals_1428adec0* Umbra_MappedTome_getExtPortals(TomeSource_1428adec0* source, ExtPortals_1428adec0* result) // src: PDB 1.10.155
{
    TomeInfo_1428adec0* info = source->info;
    if (info == nullptr)
    {
        result->base = nullptr;
        result->metrics.count = 0;
        result->metrics.size = 0;
        result->offset = 0;
        return result;
    }

    uint32_t count = info->count;
    void* base = source->base;
    uint32_t delta = source->total - FUN_1428a4310(source->arg);

    ExtPortals_1428adec0 tmp;
    tmp.base = base;
    tmp.metrics.count = count;
    tmp.metrics.size = 16;
    tmp.offset = delta;
    *result = tmp;
    return result;
}
}   // namespace f4m_1428adec0
