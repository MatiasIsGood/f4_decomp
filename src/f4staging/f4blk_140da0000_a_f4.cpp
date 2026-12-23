// src/f4staging/f4blk_140da0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x140daa8d0
namespace f4m_140daa8d0 {
class DetectionLevels
{
public:
    short sVisualLevel;
    short sSoundLevel;

    DetectionLevels(short asVisualLevel, short asSoundLevel)
        : sVisualLevel(asVisualLevel),
          sSoundLevel(asSoundLevel)
    {
    }

    short GetHighest() const { return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel; }
};

enum DETECTION_TYPE
{
    DETECTION_TYPE_0 = 0
};

enum ACTOR_LOS_LOCATION
{
    NoLOS,
    Eyes,
    Torso,
    Head,
    Feet
};

class DetectionState : public NiRefObject
{
public:
    static __forceinline void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    DetectionState();

    void SetDetectionData(DetectionLevels aDetectionLevel,
                          DETECTION_TYPE aeDetectionType,
                          bool abLOS,
                          bool ab360LOS,
                          ACTOR_LOS_LOCATION aeLOSLocation,
                          const NiPoint3& arTargetLocation,
                          const NiPoint3& arDetectedLocation,
                          const NiPoint3& arVisibleLocation);

    bool GetLOS() const { return bLOS != 0; }
    bool Get360LOS() const { return b360LOS != 0; }
    ACTOR_LOS_LOCATION GetLOSLocation() const { return static_cast<ACTOR_LOS_LOCATION>(nLOSLocation); }

    NiPoint3 Last360LOSLocation;
    NiPoint3 LastVisibleLocation;
    NiPoint3 LastDetectedLocation;
    NiPoint3 DetectedEventLocation;
    AITimeStamp fLast360LOSTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fDetectionRunTimeStamp;
    DetectionLevels DetectionLevel;
    unsigned int nDetectionType : 2;
    unsigned int bLOS : 1;
    unsigned int b360LOS : 1;
    unsigned int nLOSLocation : 3;
};

class ActorKnowledge : public NiRefObject
{
public:
    char pad_10[0x28 - 0x10];
    DetectionState* pDetectionState;

    void SetDetectionState(DetectionState* apState);
};

extern ActorKnowledge* FUN_140e46390(AIProcess* self, Actor* apOwner, Actor* apTarget);

// src: PC_PDB_2019 0x140daa8d0
// Actor::ForceDetectEvent
void FUN_140daa8d0(Actor* self, Actor& arTarget, DETECTION_TYPE aeEventType, NiPoint3& arEventLocation)
{
    if (self->pCurrentProcess)
    {
        ActorKnowledge* pKnowledge = FUN_140e46390(self->pCurrentProcess, self, &arTarget);
        if (pKnowledge)
        {
            DetectionState* pState = pKnowledge->pDetectionState;
            if (pState)
            {
                if (pState->DetectionLevel.GetHighest() >= 0)
                    return;
            }
            if (!pKnowledge->pDetectionState)
            {
                DetectionState* pNewState = new DetectionState;
                pState = pNewState;
            }
            pState->SetDetectionData(DetectionLevels(0, 0),
                                     aeEventType,
                                     pState->GetLOS(),
                                     pState->Get360LOS(),
                                     pState->GetLOSLocation(),
                                     pState->Last360LOSLocation,
                                     arEventLocation,
                                     pState->LastVisibleLocation);
            pKnowledge->SetDetectionState(pState);
        }
    }
}
}   // namespace f4m_140daa8d0
