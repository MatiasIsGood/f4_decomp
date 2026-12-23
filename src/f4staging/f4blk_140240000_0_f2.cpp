// src/f4staging/f4blk_140240000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x140240330
namespace f4m_140240330 {
extern "C" float fmodf(float value, float divisor);
extern float DAT_1458e09a8;

// src: reasoned from the floating remainder and negative result adjustment.
float WrapValueToPeriod(float value)
{
    float remainder = fmodf(value, DAT_1458e09a8);
    if (remainder < 0.0f)
        remainder += DAT_1458e09a8;
    return remainder;
}
}   // namespace f4m_140240330

// @f4 0x140240360
namespace f4m_140240360 {
class NiCamera;
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

bool PointInFrustum(NiPoint3 point, NiCamera* camera, float margin);
extern "C" NiCamera* FUN_140d3c6b0(); // Gets the current world camera.
extern float DAT_1436dbf30; // Maximum ground clearance in workshop units.
extern float DAT_1436dba9c; // World units per workshop unit.
extern float DAT_1436dbe40; // Placement frustum margin.

namespace Workshop {
struct PlacementItemData {
    char precedingData[0x80];
    float groundOffset;
    float baseHeightOffset;
    char placementOptions[0x2D];
    bool clampUpToGround;
    bool raiseOnly;
};

struct GroundInfo {
    char precedingData[0x38];
    float groundHeight;
    char groundHitData[0x1C];
    bool offsetClampingBlocked;

    bool ClampToGround(const PlacementItemData& item, NiPoint3& position, bool force);
};

// src: PC_PDB_2019 0x140240360
bool GroundInfo::ClampToGround(const PlacementItemData& item, NiPoint3& position, bool force)
{
    if (item.clampUpToGround) {
        if (position.z - item.baseHeightOffset >= groundHeight) {
            return false;
        }
        position.z = groundHeight + item.baseHeightOffset;
        return false;
    }

    if (item.groundOffset != 0.0f && offsetClampingBlocked) {
        return false;
    }

    if (groundHeight > -FLT_MAX) {
        if (!force && position.z - item.baseHeightOffset - groundHeight > DAT_1436dba9c * DAT_1436dbf30) {
            return false;
        }

        NiPoint3 grounded;
        grounded.z = groundHeight + item.baseHeightOffset;
        grounded.x = position.x;
        grounded.y = position.y;
        if (force || !(fabsf(position.z - grounded.z) >= 10.0f) ||
            PointInFrustum(grounded, FUN_140d3c6b0(), DAT_1436dbe40)) {
            if (!item.raiseOnly || grounded.z > position.z) {
                position.z = grounded.z;
                return true;
            }
        }
    }
    return false;
}
}
}   // namespace f4m_140240360
