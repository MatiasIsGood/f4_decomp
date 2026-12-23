#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class Actor;
class AnimationFileManagerSingleton;
class BGSFootIkRaycastInterfaceDB;
class BGSRangeFormationsSingleton;
class BGSSceneFillerSingleton;
class CombatManager;
class Main;
class PlayerCharacter;
class ProcessLists;
class TES;
class TESObjectCELL;
class bhkWorld;
namespace BSJobs {
class JobList;
enum SyncType {};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
namespace Workshop { void UpdateItemPositions(); }
namespace Workshop { bool QEnabled(); }
void FUN_140cbe2c0(uint8_t *a1);
namespace BSJobs {
class JobList {
public:
    void InsertSyncPoint(::BSJobs::SyncType);
    void Submit(::BSJobs::JobList *, bool);
};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    bool GetQueryLaunched() const;
};
}
class AnimationFileManagerSingleton {
public:
    void Update();
};
class BGSFootIkRaycastInterfaceDB {
public:
    void ResetFootIKCastResults();
};
class BGSRangeFormationsSingleton {
public:
    void Update();
};
class BGSSceneFillerSingleton {
public:
    void UpdateSceneFillers();
};
class CombatManager {
public:
    void QueueCombatJobs(::BSJobs::JobList &) const;
};
class Main {
public:
    void OnIdle_PollControls();
    void OnIdle_UpdatePlayer();
    void LaunchVisibilityQueries();
};
class PlayerCharacter {
public:
    bool HasRequestedPositionPlayer() const;
};
class ProcessLists {
public:
    void RunActorUpdates(float, bool);
    void QueueActorProcesses(::BSJobs::JobList &, ::BSJobs::JobList &);
    void UpdateClothLOD(::Actor &, float, float, unsigned int &, float &);
};
class TES {
public:
    void UpdateCellAnimations(::BSJobs::JobList *);
};
class TESObjectCELL {
public:
    ::bhkWorld * GetbhkWorld() const;
};

extern char DAT_14378e4e0;
extern uint8_t * DAT_1458ceb20;
extern uint8_t * DAT_1458cee98;
extern uint8_t * DAT_1458d0aa8;
extern uint8_t * DAT_1459d7600;
extern uint8_t * DAT_1459d9dc8;
extern uint8_t * DAT_1459db6a8;
extern uint8_t * DAT_145a057e0;
extern uint32_t DAT_145a6bcd0;
extern uint32_t DAT_145a6bcd8;
extern uint8_t * DAT_145a6bd38;
extern int64_t DAT_145a6bd40;
extern uint32_t DAT_145a6bd80;
extern uint32_t DAT_145a6bd84;
extern uint8_t * DAT_145aa4278;
extern uint8_t * DAT_145aa4288;
extern uint8_t * DAT_145aa4388;

uint64_t FUN_140cbd670(...);
uint64_t FUN_140cbe130(...);
uint64_t FUN_140cbdf50(...);

void FUN_141b503d0(uint8_t *, vfunc_t *, uint8_t *, char *);

void FUN_141d6fcc0(uint8_t *, uint8_t *, vfunc_t *);

void FUN_140cbe2c0(uint8_t *a1)
{
    uint8_t *self;
    uint8_t *this_00;
    bool v1;
    uint8_t *this_01;
    uint32_t home_10;
    float home_18;

    ((::ProcessLists *)(DAT_1458cee98))->RunActorUpdates(0.0f, false);
    ((::BGSSceneFillerSingleton *)(DAT_145a057e0))->UpdateSceneFillers();
    ((::BGSRangeFormationsSingleton *)(DAT_1458ceb20))->Update();
    if (DAT_1459db6a8 != (uint8_t *)0x0) {
        ((::AnimationFileManagerSingleton *)(DAT_1459db6a8))->Update();
    }
    ((::BGSFootIkRaycastInterfaceDB *)(DAT_1459d7600))->ResetFootIKCastResults();
    self = *(uint8_t **)(DAT_145a6bd40 + (uint64_t)DAT_145a6bcd8 * 8);
    this_00 = *(uint8_t **)(DAT_145a6bd40 + (uint64_t)DAT_145a6bcd0 * 8);
    FUN_141b503d0(this_00,FUN_140cbd670,(uint8_t *)0x0,"Sky");
    ((::ProcessLists *)(DAT_1458cee98))->QueueActorProcesses(*(::BSJobs::JobList *)(self), *(::BSJobs::JobList *)(this_00));
    ((::BSJobs::JobList *)(self))->InsertSyncPoint((::BSJobs::SyncType)(1));
    ((::BSJobs::JobList *)(self))->InsertSyncPoint((::BSJobs::SyncType)(2));
    ((::CombatManager *)(DAT_1459d9dc8))->QueueCombatJobs(*(::BSJobs::JobList *)(self));
    v1 = ::Workshop::QEnabled();
    if (v1) {
        ::Workshop::UpdateItemPositions();
    }
    ((::TES *)(DAT_145aa4288))->UpdateCellAnimations((::BSJobs::JobList *)(self));
    ((::Main *)(DAT_145aa4278))->OnIdle_PollControls();
    ((::Main *)(DAT_145aa4278))->OnIdle_UpdatePlayer();
    if ((*(uint8_t **)(DAT_145aa4388 + 0xb8) != (uint8_t *)0x0) && (this_01 = ((uint8_t *)(((::TESObjectCELL *)(*(uint8_t **)(DAT_145aa4388 + 0xb8)))->GetbhkWorld())), this_01 != (uint8_t *)0x0)) {
        if ((DAT_145a6bd84 & 1) == 0) {
            DAT_145a6bd84 = DAT_145a6bd84 | 1;
            DAT_145a6bd80 = 6;
        }
        home_10 = 0;
        home_18 = 0.0f;
        ((::ProcessLists *)(DAT_1458cee98))->UpdateClothLOD(*(::Actor *)(DAT_145aa4388), 0.0f, 1.0f / (float)DAT_145a6bd80, *(unsigned int *)(&home_10), *(float *)(&home_18));
        if (home_10 > 0) {
            FUN_141d6fcc0(this_01,DAT_145a6bd38,FUN_140cbdf50);
            ((::BSJobs::JobList *)(DAT_145a6bd38))->InsertSyncPoint((::BSJobs::SyncType)(1));
            ((::BSJobs::JobList *)(DAT_145a6bd38))->InsertSyncPoint((::BSJobs::SyncType)(2));
        }
        FUN_141b503d0(DAT_145a6bd38,FUN_140cbe130,(uint8_t *)0x0,(char *)0x0);
        ((::BSJobs::JobList *)(DAT_145a6bd38))->Submit((::BSJobs::JobList *)((uint8_t *)0x0), false);
    }
    if (((DAT_14378e4e0 == '\x01') && (v1 = ((::BSPrecomputedVisibility::MultiCellVisibilityData *)(DAT_1458d0aa8))->GetQueryLaunched(), !v1)) && (v1 = ((::PlayerCharacter *)((uint8_t *)DAT_145aa4388))->HasRequestedPositionPlayer(), !v1)) {
        ((::Main *)(DAT_145aa4278))->LaunchVisibilityQueries();
    }
    return;
}
