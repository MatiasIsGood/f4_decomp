// src/f4staging/f4blk_1407a0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1407a11a0
namespace f4m_1407a11a0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float inX, float inY, float inZ) : x(inX), y(inY), z(inZ) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator*(float scalar) const {
        return NiPoint3(x * scalar, y * scalar, z * scalar);
    }

    bool operator==(const NiPoint3& rhs) const {
        return x == rhs.x && y == rhs.y && z == rhs.z;
    }

    float Unitize() {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-6f) {
            float invLength = 1.0f / length;
            x *= invLength;
            y *= invLength;
            z *= invLength;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            length = 0.0f;
        }
        return length;
    }
};

extern bool FUN_1407a10c0(void* space, NiPoint3& point, float clearance);

namespace PathBuilderFlight {

// Checks whether the segment from start to end maintains the requested clearance.
// src: reasoned name (PathBuilderFlight namespace from RTTI in this unit)
bool IsSegmentClear(void* space, const NiPoint3& start, const NiPoint3& end, float clearance) {
    NiPoint3 clampedEnd = end;
    FUN_1407a10c0(space, clampedEnd, clearance);
    bool clear = (end == clampedEnd);
    if (clear) {
        NiPoint3 direction = end - start;
        float distance = direction.Unitize();
        uint32_t stepCount = static_cast<uint32_t>(distance / clearance);

        for (uint32_t i = 0; i <= stepCount && clear; ++i) {
            NiPoint3 sample = start + direction * (static_cast<float>(i) * clearance);
            NiPoint3 clampedSample = sample;
            FUN_1407a10c0(space, clampedSample, clearance);
            clear = (sample == clampedSample);
        }
    }

    return clear;
}

}  // namespace PathBuilderFlight
}   // namespace f4m_1407a11a0

// @f4 0x1407a1490
namespace f4m_1407a1490 {
extern const NiPoint3 DAT_145c08da0;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

class BSPathingCell;

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 pos;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BSPathingNode
{
public:
    BSPathingLocation location;
    NiPoint3 tangent;
    uint32_t unk3C;
    uint64_t unk40;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
    const T& Back() const { return (*this)[this->size - 1]; }
};

class PathingRequestFly
{
public:
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation startLocation;
};

class BSPathingSolution
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;
};

BSPathingLocation* FUN_142488fd0(
    BSPathingLocation* self,
    const NiPoint3& arPos,
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspCell);
BSPathingLocation* FUN_142488de0(BSPathingLocation* self, const BSPathingLocation* arOther);
void FUN_1424891c0(BSPathingLocation* self);
uint32_t FUN_1407990d0(
    BSTArray<BSPathingNode, BSTArrayHeapAllocator>* self,
    BSPathingLocation* aLocation,
    NiPoint3* aTangent);

namespace PathBuilderFlight
{
    bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arPos, float afRadius);

    // src: PC_PDB_2019 0x1407a1490
    void PadSolution(
        const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution,
        float afRadius)
    {
        if (aspSolution.pPtr->nodes.size >= 2)
        {
            BSPathingSolution* solution = aspSolution.pPtr;
            const BSPathingNode* nodes = static_cast<const BSPathingNode*>(solution->nodes.data);
            NiPoint3 lastPos = nodes[solution->nodes.size - 1].location.pos;
            const NiPoint3& prevPos = nodes[solution->nodes.size - 2].location.pos;

            float dx = lastPos.x - prevPos.x;
            float dy = lastPos.y - prevPos.y;
            float dz = lastPos.z - prevPos.z;

            float len = sqrtf(dy * dy + dx * dx + dz * dz);
            if (len > 1e-6f)
            {
                float invLen = 1.0f / len;
                dx *= invLen;
                dy *= invLen;
                dz *= invLen;
            }
            else
            {
                dx = 0.0f;
                dy = 0.0f;
                dz = 0.0f;
            }

            NiPoint3 pos;
            pos.x = dx * afRadius * 2.0f + lastPos.x;
            pos.y = dy * afRadius * 2.0f + lastPos.y;
            pos.z = dz * afRadius * 2.0f + lastPos.z;

            ValidateFlightPathLocation(*aspRequest.pPtr, pos, afRadius);

            BSPathingSolution* destSolution = aspSolution.pPtr;
            const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& cell =
                aspRequest.pPtr->startLocation.GetCell();
            BSPathingLocation padLoc;
            BSPathingLocation* createdLoc = FUN_142488fd0(&padLoc, pos, cell);
            NiPoint3 zeroTangent;
            zeroTangent.x = DAT_145c08da0.x;
            zeroTangent.y = DAT_145c08da0.y;
            zeroTangent.z = DAT_145c08da0.z;
            BSPathingLocation copiedLoc;
            BSPathingLocation* copyPtr = FUN_142488de0(&copiedLoc, createdLoc);
            FUN_1407990d0(&destSolution->nodes, copyPtr, &zeroTangent);
            FUN_1424891c0(&padLoc);
        }
    }
}
}   // namespace f4m_1407a1490

// @f4 0x1407a1670
namespace f4m_1407a1670 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    bool operator==(const NiPoint3& p) const {
        return x == p.x && y == p.y && z == p.z;
    }
    NiPoint3 operator-(const NiPoint3& p) const {
        NiPoint3 delta = {x - p.x, y - p.y, z - p.z};
        return delta;
    }
};

extern const NiPoint3 DAT_145c08da0;

struct PathPoint {
    NiPoint3 position;
    unsigned char pointData[0x2c];
    NiPoint3 tangent;
    unsigned char pointTail[4];
};

struct PathPoints : BSTArrayHeapAllocator, BSTArrayBase {
    PathPoint& operator[](unsigned i) const { return static_cast<PathPoint*>(data)[i]; }
};

struct PathData {
    unsigned char pathData[0x90];
    PathPoints points;
};

void FUN_1407a1670(PathData* const* path) {
    const unsigned count = (*path)->points.size;
    if (count < 2)
        return;
    for (unsigned i = 0; i < count; ++i) {
        PathPoint& point = (*path)->points[i];
        if (point.tangent == DAT_145c08da0) {
            unsigned before = i == 0 ? 0 : i - 1;
            unsigned after = i == count - 1 ? count - 1 : i + 1;
            point.tangent = (*path)->points[after].position - (*path)->points[before].position;
        }
    }
}
}   // namespace f4m_1407a1670
