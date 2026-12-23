// src/f4staging/f4blk_140ea0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x140ea28c0
namespace f4m_140ea28c0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}

    NiPoint3 operator-(const NiPoint3& right) const
    {
        return NiPoint3(x - right.x, y - right.y, z - right.z);
    }

    float GetZAngleFromVector() const;

private:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

class TESObjectREFR {
public:
    const NiPoint3& GetLookingAtLocation(NiPoint3& result) const
    {
        return *dispatch->getLookingAtLocation(this, &result);
    }

private:
    struct Dispatch {
        const void* precedingEntries[123];
        NiPoint3* (*getLookingAtLocation)(const TESObjectREFR*, NiPoint3*);
    };
    const Dispatch* dispatch;
};

class MenuTopicManager {
public:
    TESObjectREFR* GetActorIsInDialogue();

    char dialogueData[0x4c];
    bool dialogueActive;
};

class PlayerCamera {
public:
    char cameraData[0x194];
    float yaw;
};

extern "C" MenuTopicManager* DAT_1458ceb30;
extern "C" PlayerCamera* DAT_1458ceb28;
extern "C" bool DAT_1437960cc;

class PlayerCharacter : public TESObjectREFR {
public:
    float GetDialogueViewingOffsetAngle();
};

// src: PC_PDB_2019 0x140ea28c0
float PlayerCharacter::GetDialogueViewingOffsetAngle()
{
    float viewingOffset = FLT_MAX;
    if (DAT_1458ceb30->dialogueActive && DAT_1437960cc) {
        TESObjectREFR* speaker = DAT_1458ceb30->GetActorIsInDialogue();
        if (speaker) {
            NiPoint3 lookAtLocations[2];
            const NiPoint3& playerLookAt = GetLookingAtLocation(lookAtLocations[0]);
            const NiPoint3 displacement = speaker->GetLookingAtLocation(lookAtLocations[1]) - playerLookAt;
            if (displacement.x != 0.0f || displacement.y != 0.0f) {
                const float yaw = DAT_1458ceb28->yaw;
                viewingOffset = displacement.GetZAngleFromVector() - yaw;
                const float pi = 3.14159265358979323846f;
                const float twoPi = 2.0f * pi;
                if (viewingOffset > pi)
                    viewingOffset = fmodf(viewingOffset - (-pi), twoPi) - pi;
                else if (viewingOffset < -pi)
                    viewingOffset = fmodf(viewingOffset - (-pi), twoPi) + pi;
            }
        }
    }
    return viewingOffset;
}
}   // namespace f4m_140ea28c0
