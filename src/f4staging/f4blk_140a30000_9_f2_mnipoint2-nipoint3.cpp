// src/f4staging/f4blk_140a30000_9_f2_mnipoint2-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "BSPointerHandle.h"
#include "NiPoint2.h"
#include "NiPoint3.h"

// @f4 0x140a39170
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140a39170 {
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace Scaleform { namespace Render {
template<class T> class Rect {
public:
    T x1, y1, x2, y2;
};
}}

namespace HUDMenuUtils {
void WorldPtToScreenPt3(const NiPoint3& arWorldPt, NiPoint3& arScreenPt);
}

class TESObjectREFR;

extern float DAT_14372fb48;
enum MarkerIconTypes { kMarkerIcon_None, kMarkerIcon_Quest, kMarkerIcon_QuestDoor };
enum RelativeMarkerHeight : int;
enum MapMarkerSubCategories : int;
enum MARKER_TYPE : int;

class HUDMarkerData {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerTarget;
    NiPoint3 tMarkerLocation;
    NiPoint2 MovieCoords;
    float fHeading, fDistanceToPlayerSqr, fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
    RelativeMarkerHeight eRelativeMarkerHeight;
    MapMarkerSubCategories eMapMarkerSubCategories;
    MARKER_TYPE eMapMarkerType;
    bool bShowFloatingQuestMarker, bHostile;
    bool CalculateFloatingMarkerPositionAndVisiblity(const Scaleform::Render::Rect<float>& visibleRect);
};

// src: PC_PDB_2019 0x140a39170
bool HUDMarkerData::CalculateFloatingMarkerPositionAndVisiblity(const Scaleform::Render::Rect<float>& visibleRect) {
    bool result = false;
    const float distance = sqrtf(fDistanceToPlayerSqr);
    bool visible = true;
    if (eMarkerIconType == kMarkerIcon_Quest || eMarkerIconType == kMarkerIcon_QuestDoor)
        visible = distance <= DAT_14372fb48;
    if (visible) {
        NiPoint3 screenCoord(0.0f, 0.0f, 0.0f);
        HUDMenuUtils::WorldPtToScreenPt3(tMarkerLocation, screenCoord);
        const float left = visibleRect.x1, right = visibleRect.x2;
        const float top = visibleRect.y1, bottom = visibleRect.y2;
        MovieCoords = NiPoint2(
            left + (right - left) * screenCoord.x,
            top + (bottom - top) * (1.0f - screenCoord.y)
        );
        const bool onScreen = MovieCoords.x >= left && MovieCoords.x <= right &&
                              MovieCoords.y >= top && MovieCoords.y <= bottom;
        result = onScreen && screenCoord.z >= 0.0f;
    }
    return result;
}
}   // namespace f4m_140a39170
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
