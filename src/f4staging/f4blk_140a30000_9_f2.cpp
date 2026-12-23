// src/f4staging/f4blk_140a30000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>

// @f4 0x140a39060
namespace f4m_140a39060 {
// addr: 0x140a39060
// src: Fallout 4 PC_PDB_2019 0x140a39060 HUDMarkerData::CalculateLocationMarkerScale

extern float DAT_145a61480;
extern float DAT_143730448;
extern float DAT_143730430;
extern float DAT_1437637e8;
extern float DAT_142c4b198;

struct HUDMarkerData_140a39060 {
    uint32_t hRef;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    int eMarkerIconType;
    int eRelativeMarker;
    char pad[12];
};

float FUN_140a39060(const HUDMarkerData_140a39060* self)
{
    float maxDist = DAT_145a61480;
    float scale;
    if (maxDist != 0.0f) {
        float dist = self->fDistanceToPlayerSqr;
        if (dist >= maxDist)
            dist = maxDist;
        float t = (dist - maxDist) / (0.0f - maxDist);
        scale = (DAT_143730448 - DAT_143730430) * t + DAT_143730430;
    } else {
        scale = DAT_143730448;
    }
    return DAT_142c4b198 * DAT_1437637e8 * scale;
}
}   // namespace f4m_140a39060

// @f4 0x140a390d0
namespace f4m_140a390d0 {
extern float DAT_1437303a0;
extern float DAT_145a61480;
extern float DAT_145a61484;

// src: PDB 1.10.155 HUDMarkerData::CalculateLocationMarkerAlpha
struct HUDMarkerData
{
    int hMarkerTarget;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;

    float FUN_140a390d0();
};

float HUDMarkerData::FUN_140a390d0()
{
    float reveal = DAT_145a61480;
    float full = DAT_145a61484;
    if (reveal != full)
    {
        float distance = fDistanceToPlayerSqr;
        if (distance >= reveal)
            distance = reveal;

        float alpha = (distance - reveal) / (full - reveal) * (100.0f - DAT_1437303a0) + DAT_1437303a0;
        if (alpha > 100.0f)
            return 100.0f;
        if (alpha < 0.0f)
            return 0.0f;
        return alpha;
    }
    return 100.0f;
}
}   // namespace f4m_140a390d0

// @f4 0x140a392c0
namespace f4m_140a392c0 {
extern const float DAT_142c4b7a8;
extern float DAT_14372fb30;
extern float DAT_14372fb48;

class HUDMarkerData {
public:
    float CalculateFloatingQuestMarkerAlpha() const;

private:
    enum MarkerIconTypes {
        kQuestMarker = 1,
        kDoorQuestMarker = 2,
    };

    unsigned int hMarkerTarget;
    float tMarkerLocation[3];
    float movieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
};

// src: PC_PDB_2019 0x140a392c0
float HUDMarkerData::CalculateFloatingQuestMarkerAlpha() const {
    const float fullAlpha = DAT_142c4b7a8;
    if (eMarkerIconType == kQuestMarker || eMarkerIconType == kDoorQuestMarker) {
        const float alpha = (std::sqrt(fDistanceToPlayerSqr) - DAT_14372fb48) /
                            (DAT_14372fb30 - DAT_14372fb48) * fullAlpha;
        if (!(alpha > fullAlpha)) {
            if (alpha < 0.0f) {
                return 0.0f;
            }
            return alpha;
        }
    }
    return fullAlpha;
}
}   // namespace f4m_140a392c0
