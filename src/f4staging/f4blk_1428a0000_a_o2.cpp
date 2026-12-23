// src/f4staging/f4blk_1428a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1428aa260
namespace f4m_1428aa260 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class ReceiverMask
{
 public:
    void FUN_1428a9f50(const Vector3& mn, const Vector3& mx);
};

class ReceiverMaskCuller
{
 public:
    void addAABB(const Vector3& mn, const Vector3& mx);
    void FUN_1428ac110(Vector3& outMin, Vector3& outMax, const Vector3& mn, const Vector3& mx) const;

 private:
    unsigned char m_header[0xc0];
    ReceiverMask m_mask;
};

// src: PDB 1.10.155 0x1428aa260 (Umbra::ReceiverMaskCuller::addAABB)
void ReceiverMaskCuller::addAABB(const Vector3& mn, const Vector3& mx)
{
    Vector3 lsMin;
    Vector3 lsMax;
    FUN_1428ac110(lsMin, lsMax, mn, mx);
    m_mask.FUN_1428a9f50(lsMin, lsMax);
}
}
}   // namespace f4m_1428aa260

// @f4 0x1428aa2c0
namespace f4m_1428aa2c0 {
struct LinePoint {
    float x, y, z;
    LinePoint(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct LineStyle;
struct LineRenderer {
    virtual ~LineRenderer();
    virtual void drawLine(const LinePoint& start, const LinePoint& end, const LineStyle& style);
};

void FUN_1428aa2c0(LineRenderer* renderer, const LinePoint& low, const LinePoint& high, const LineStyle& style) {
    {
        const LinePoint start(low.x, low.y, low.z);
        const LinePoint end(high.x, low.y, low.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, high.y, low.z);
        const LinePoint end(high.x, high.y, low.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, low.y, high.z);
        const LinePoint end(high.x, low.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, high.y, high.z);
        const LinePoint end(high.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, low.y, low.z);
        const LinePoint end(low.x, high.y, low.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, low.y, high.z);
        const LinePoint end(low.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(high.x, low.y, low.z);
        const LinePoint end(high.x, high.y, low.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(high.x, low.y, high.z);
        const LinePoint end(high.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, low.y, low.z);
        const LinePoint end(low.x, low.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(low.x, high.y, low.z);
        const LinePoint end(low.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(high.x, low.y, low.z);
        const LinePoint end(high.x, low.y, high.z);
        renderer->drawLine(start, end, style);
    }
    {
        const LinePoint start(high.x, high.y, low.z);
        const LinePoint end(high.x, high.y, high.z);
        renderer->drawLine(start, end, style);
    }
}
}   // namespace f4m_1428aa2c0

// @f4 0x1428aa670
namespace f4m_1428aa670 {
// Builds a bit set (with a leading word count) for the given number of bits and sets the bit of every index
// found in the source list.

class BitSetHolder
{
public:
    uint32_t* FUN_1428aa670(int32_t bitCount, void* indices);

    char     unknown_00[8];
    char     allocator[1];          // 0x08
};

int32_t* FUN_1429034c0(void* allocator, size_t size, uint32_t flags);
int32_t FUN_1428aed00(void* list);
int32_t* FUN_1428aeb10(void* list);

uint32_t* BitSetHolder::FUN_1428aa670(int32_t bitCount, void* indices)
{
    int32_t words = (bitCount + 31) >> 5;
    size_t count = words;
    int32_t* block = FUN_1429034c0(allocator, count * 4 + 16, 0);
    *block = words;
    uint32_t* bits = (uint32_t*)((uint8_t*)block + 16);
    if (!bits)
        return 0;
    memset(bits, 0, count * 4);
    int32_t i = 0;
    if (FUN_1428aed00(indices) > 0)
    {
        size_t off = 0;
        do
        {
            int64_t index = *(int32_t*)((uint8_t*)FUN_1428aeb10(indices) + off);
            ++i;
            off += 4;
            bits[index >> 5] |= 1u << ((int32_t)index & 31);
        } while (i < FUN_1428aed00(indices));
    }
    return bits;
}
}   // namespace f4m_1428aa670

// @f4 0x1428aa720
namespace f4m_1428aa720 {
namespace Umbra {

template <class T>
static inline const T& minRef(const T& a, const T& b)
{
    return a <= b ? a : b;
}

// Divides `itemCount` items across `taskCount` workers in chunks of `granularity`,
// writing the starting item index and item count for `taskIndex`.
// src: reasoned from Umbra callers (0x1428a6be0, 0x1428b2b90, 0x1428b3560, 0x1428b5920) and alphabetical link order between ReceiverMaskCuller::addAABB (0x1428aa260) and OcclusionBuffer::combine (0x1428abff0)
void calculateTaskRange(int taskIndex, int taskCount, int itemCount, int granularity, int* outStart, int* outCount)
{
    if (itemCount == 0 || taskCount == 0) {
        *outStart = 0;
        *outCount = 0;
        return;
    }

    int tail = itemCount % granularity;
    int alignedTotal = itemCount - tail;
    int rawPerTask = alignedTotal / taskCount;
    int rem = rawPerTask % granularity;
    int basePerTask = rem ? rawPerTask - rem : rawPerTask;
    int leftover = alignedTotal - basePerTask * taskCount;
    int extraTasks = leftover / granularity;

    *outStart = basePerTask * taskIndex;
    *outCount = basePerTask;
    *outStart += minRef(taskIndex, extraTasks) * granularity;
    if (taskIndex < extraTasks)
        *outCount += granularity;

    if (basePerTask == 0) {
        if (taskIndex == minRef(extraTasks, taskCount - 1))
            *outCount += tail;
    } else if (taskIndex == taskCount - 1) {
        *outCount += tail;
    }

    if (*outCount == 0)
        *outStart = 0;
}

}  // namespace Umbra
}   // namespace f4m_1428aa720

// @f4 0x1428aa810
namespace f4m_1428aa810 {
// Umbra occlusion runtime: builds the shadow culler state in the caller's work memory
// (16-byte aligned) and runs the shadow-caster query on it.
// Name unknown in this build (no string or export), so it keeps its placeholder.

namespace FUN_1428a79b0
{
    // Culler working state; begins with an Umbra::ReceiverMaskCuller.
    struct ShadowCullerState
    {
        ShadowCullerState();
    };
}
using FUN_1428a79b0::ShadowCullerState;

int FUN_1428aa9a0(void* query, ShadowCullerState* state, void* visibility, void* receiverMask,
                  void* objects, void* cascades, int cascadeCount, void* frustums, int frustumCount,
                  void* output, int flags);

int FUN_1428aa810(void* query, void* workMem, void* visibility, void* objects, void* cascades,
                  int cascadeCount, void* frustums, int frustumCount, void* output, int flags)
{
    void* aligned = !workMem ? 0 : (void*)(((unsigned __int64)workMem + 15) & ~(unsigned __int64)15);
    ShadowCullerState* state = new (aligned) ShadowCullerState();
    return FUN_1428aa9a0(query, state, visibility, 0, objects, cascades, cascadeCount, frustums,
                         frustumCount, output, flags);
}
}   // namespace f4m_1428aa810

// @f4 0x1428aa8e0
namespace f4m_1428aa8e0 {
namespace FUN_1428a79b0 {
struct Obj {
    Obj();
};
}

extern "C" void FUN_1428aa9a0(void* a1, void* culler, void* z0, void* a3,
                              void* a4, size_t z1, unsigned int z2,
                              size_t p5, unsigned int p6, size_t p7,
                              unsigned int p8);

void FUN_1428aa8e0(void* a1, void* buffer, void* a3, void* a4,
                   size_t p5, unsigned int p6, size_t p7, unsigned int p8)
{
    size_t av = !buffer ? 0 : (((size_t)buffer + 15) & ~(size_t)15);
    void* p = (void*)av;
    FUN_1428a79b0::Obj* culler;
    culler = new (p) FUN_1428a79b0::Obj();
    FUN_1428aa9a0(a1, culler, 0, a3, a4, 0, 0, p5, p6, p7, p8);
}
}   // namespace f4m_1428aa8e0
