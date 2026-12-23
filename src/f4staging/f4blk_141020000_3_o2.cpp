// src/f4staging/f4blk_141020000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonImplicit.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <float.h>
#include <stdint.h>
#include <atomic>

// @f4 0x1410231b0
namespace f4m_1410231b0 {
class BGSDialogueBranch;
class BSAudioManager;
class TESTopic;
class TESTopicInfo;

extern float DAT_145ac7a08; // src: reasoned as the clock for dialogue timers

// src: PC_PDB_2019 0x1409baf30
template <class T>
class CombatBlackboardKey;

class CombatBlackboard;

// src: PC_PDB_2019 0x1409baf30 (CombatBlackboard::GetValue<AITimer>)
// The call writes the timer to the supplied buffer and returns a reference to it.
const AITimer& FUN_1409baf30(const CombatBlackboard* apBlackboard, AITimer& arResult,
                            const CombatBlackboardKey<AITimer>& arKey);

// src: PC_PDB_2019 (name); the fields are the two dialogue topic tables of the executable (56 bytes per entry).
struct CombatDialogueTopicData
{
    const char* pName;                                 // 0x00
    const CombatBlackboardKey<AITimer>* pTimerKey;     // 0x08
    Setting* pMinElapsedTime;                          // 0x10
    Setting* pMaxElapsedTime;                          // 0x18
    Setting* pGlobalMaxElapsedTime;                    // 0x20
    Setting* pDistanceMult;                            // 0x28
    int eSpeakerTimerMode;                             // 0x30
    int eListenerTimerMode;                            // 0x34
};

class CombatGroup;

// src: modding community (Gamebryo array layout) and RTTI (template class names).
template <class T>
class NiTMallocInterface;

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usEffectiveSize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

// src: reasoned prefix layout from the combat group array and global dialogue timer access.
class CombatManager
{
public:
    const CombatBlackboard& GetBlackboard() const { return *pBlackboard; }

    BSReadWriteLock groupLock;
    NiTPrimitiveArray<CombatGroup*> combatGroups;
    CombatGroup* pPlayerCombatGroup;
    CombatBlackboard* pBlackboard;
};

// src: RTTI (class and its nested class, vtables 0x142c92538 and 0x142c92568)
class BSISoundOutputModel
{
public:
    class BSIAttenuationCharacteristics
    {
    public:
        virtual ~BSIAttenuationCharacteristics();
        virtual float GetMaxDistance() const;
    };

    virtual ~BSISoundOutputModel();

    BSIAttenuationCharacteristics* pAttenuation;   // 0x08 of the model
};

// src: RTTI (vtables 0x142c92618 and 0x142c92878): a form with the sound output model at +0x20
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
};

// src: RTTI (class name) and dialogue output selection (object table prefix).
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* defaultObjects[193];
    enum { kDialogueSoundOutput = 192 }; // src: reasoned from the dialogue attenuation lookup
};

// src: PC_PDB_2019 0x1407fa8e0 (type names) and topic table selection (values).
enum DIALOGUE_TYPE : int
{
    DIALOGUE_TYPE_COMBAT = 3,
    DIALOGUE_TYPE_DETECTION = 5
};

enum DIALOGUE_SUBTYPE : int;

// src: PC_PDB_2019 0x1407fa8e0
class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(
        DIALOGUE_TYPE aeDialogueType,
        DIALOGUE_SUBTYPE aeDialogueSubtype,
        TESObjectREFR* apSpeaker,
        TESObjectREFR* apListener,
        TESTopic* apTopic,
        BGSDialogueBranch* apBranch,
        BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x1410b6b10
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apObject, const NiPoint3& arPoint);
};

// src: reasoned from the flag tested before the combat dialogue search.
// Q14: Express the flag as a bit index.
inline bool ActorHasCombatFlag(const Actor* apActor)
{
    return (apActor->uiFlags >> 13) & 1;
}

// src: PC_PDB_2019 (reference methods) and reasoned from the dialogue interrupt check.
// This view supplies the additional reference virtuals needed to query the speaker.
class ActorVTableSlots : public Actor
{
public:
    virtual void Predestroy();
    virtual void ReservedReferenceSlot();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool HasActiveDialogue();            // slot 78 (+0x270)
};

// src: PC_PDB_2019 0x1410231b0
class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESTopicInfo* FindDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiDialogueType, int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const;

protected:
    bool CheckDialogueTimer(CombatController* apCombat, const CombatDialogueTopicData* apTopicData, float afOverrideTimer) const;

    BSReadWriteLock Lock;   // 0x04
};

// src: PC_PDB_2019 0x140db8920 (Actor::GetProcessLevel)
int FUN_140db8920(const Actor* apActor);

BSAudioManager* FUN_141ac9a70(); // src: PC_PDB_2019 (BSAudioManager::QPlatformInstance)
const NiPoint3& FUN_141acceb0(BSAudioManager* apManager); // src: PC_PDB_2019 (BSAudioManager::GetListenerFront)

extern SettingT<INISettingCollection> bDisableCombatDialogue; // src: PC_PDB_2019
// src: reasoned ranges from the two dialogue subtype tables.
enum
{
    kFirstCombatTopic = 25,
    kLastCombatTopic = 45,
    kFirstDetectionTopic = 63,
    kLastDetectionTopic = 74
};

extern const CombatDialogueTopicData DAT_1437b7c40[kLastCombatTopic - kFirstCombatTopic + 1];
extern const CombatDialogueTopicData DAT_1437b80e0[kLastDetectionTopic - kFirstDetectionTopic + 1];
extern CombatManager* DAT_1459d9dc8;
extern BGSStoryTeller* DAT_1458d0778;

// src: reasoned from the timer's start and target times.
inline bool IsDialogueTimerFinished(const AITimer& timer)
{
    return DAT_145ac7a08 - timer.fStartTime >= timer.fTargetTime;
}

// src: PC_PDB_2019 0x1410231b0
TESTopicInfo* CombatDialogueManager::FindDialogue(
    Actor* apSpeaker,
    TESObjectREFR* apTarget,
    int aiDialogueType,
    int aiDialogueTopic,
    bool abInterrupt,
    float afOverrideTimer) const
{
    Actor* const speaker = apSpeaker;
    TESTopicInfo* result = nullptr;

    if (!bDisableCombatDialogue.uValue.b && speaker && ActorHasCombatFlag(speaker) &&
        FUN_140db8920(speaker) == 0 && (abInterrupt || !static_cast<ActorVTableSlots*>(speaker)->HasActiveDialogue()))
    {
        const CombatDialogueTopicData* topicData = nullptr;

        if (aiDialogueType != DIALOGUE_TYPE_COMBAT)
        {
            if (aiDialogueType == DIALOGUE_TYPE_DETECTION &&
                static_cast<unsigned int>(aiDialogueTopic) - kFirstDetectionTopic <= kLastDetectionTopic - kFirstDetectionTopic)
                topicData = &DAT_1437b80e0[aiDialogueTopic - kFirstDetectionTopic];
        }
        else if (static_cast<unsigned int>(aiDialogueTopic) - kFirstCombatTopic <= kLastCombatTopic - kFirstCombatTopic)
        {
            topicData = &DAT_1437b7c40[aiDialogueTopic - kFirstCombatTopic];
        }

        if (CheckDialogueTimer(speaker->pCombatController, topicData, afOverrideTimer))
        {
            AITimer timerBuffer;
            if (!topicData || !topicData->pGlobalMaxElapsedTime ||
                IsDialogueTimerFinished(FUN_1409baf30(
                    &DAT_1459d9dc8->GetBlackboard(), timerBuffer, *topicData->pTimerKey)))
            {
                const float distanceMult = topicData && topicData->pDistanceMult ? topicData->pDistanceMult->uValue.f : 1.0f;
                const BGSSoundOutput* soundOutput = static_cast<BGSSoundOutput*>(
                    BGSDefaultObjectManager::QInstance().defaultObjects[BGSDefaultObjectManager::kDialogueSoundOutput]);
                const float baseDistance = soundOutput && soundOutput->pAttenuation
                    ? soundOutput->pAttenuation->GetMaxDistance()
                    : FLT_MAX;
                const float distanceSquared = CombatUtilities::CalculateDistanceSquared(speaker, FUN_141acceb0(FUN_141ac9a70()));
                BGSStoryTeller* pStoryTeller = DAT_1458d0778;
                const float maxDistance = baseDistance * distanceMult;

                result = distanceSquared > maxDistance * maxDistance
                    ? nullptr
                    : pStoryTeller->GetRunningQuestTopicInfo(
                        static_cast<DIALOGUE_TYPE>(aiDialogueType),
                        static_cast<DIALOGUE_SUBTYPE>(aiDialogueTopic),
                        speaker,
                        apTarget,
                        nullptr,
                        nullptr,
                        nullptr);
            }
        }
    }

    return result;
}
}   // namespace f4m_1410231b0

// @f4 0x1410233b0
namespace f4m_1410233b0 {
// src: PC_PDB_2019 0x1410233b0
class CombatController;
struct CombatDialogueTopicData { uint8_t data[0x38]; };
extern CombatDialogueTopicData DAT_1437b7c40[];
extern CombatDialogueTopicData DAT_1437b80e0[];
class CombatDialogueManager {
protected:
    bool CheckDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopic, float afOverrideTimer) const;
public:
    bool CheckDialogueTimer(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic, float afOverrideTimer) const;
};
bool CombatDialogueManager::CheckDialogueTimer(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic, float afOverrideTimer) const
{
    const CombatDialogueTopicData* pTopic = 0;
    switch (aiDialogueType) {
    case 3:
        if ((uint32_t)(aiDialogueTopic - 0x19) <= 0x14)
            pTopic = &DAT_1437b7c40[aiDialogueTopic - 0x19];
        break;
    case 5:
        if ((uint32_t)(aiDialogueTopic - 0x3f) <= 0xb)
            pTopic = &DAT_1437b80e0[aiDialogueTopic - 0x3f];
        break;
    }
    return CheckDialogueTimer(apCombatController, pTopic, afOverrideTimer);
}
}   // namespace f4m_1410233b0

// @f4 0x141023410
namespace f4m_141023410 {
struct EffectTarget;

struct EffectData
{
	uint8_t unk00[0x38];
};

extern EffectData DAT_1437b7c40[];  // type 3 entries (ids 0x19..0x2D)
extern EffectData DAT_1437b80e0[];  // type 5 entries (ids 0x3F..0x4A)

class EffectApplier
{
public:
	void FUN_1410238f0(EffectTarget* a_target, EffectData* a_data, bool a_useA, float a_value);
	void FUN_141023410(EffectTarget* a_target, int32_t a_type, int32_t a_id, bool a_useA, float a_value);
};

void EffectApplier::FUN_141023410(EffectTarget* a_target, int32_t a_type, int32_t a_id, bool a_useA, float a_value)
{
	EffectData* data = 0;
	switch (a_type) {
	case 3:
		if (a_id >= 0x19 && a_id <= 0x2D)
			data = &DAT_1437b7c40[a_id - 0x19];
		break;
	case 5:
		if (a_id >= 0x3F && a_id <= 0x4A)
			data = &DAT_1437b80e0[a_id - 0x3F];
		break;
	}
	FUN_1410238f0(a_target, data, a_useA, a_value);
}
}   // namespace f4m_141023410

// @f4 0x141023480
namespace f4m_141023480 {
extern "C" char DAT_1437b7c40;
extern "C" char DAT_1437b80e0;
extern "C" float DAT_145ac7a08;

class AITimer {
public:
    float initial;
    float duration;
};

template <class T> class CombatBlackboardKey {};

class CombatBlackboard {
public:
    uint64_t pad00;
    void* key;
    void* p10;
    void* p18;
    template <class T> void Set(const CombatBlackboardKey<T>& key, const T& value);
};

namespace BSRandom {
float Float(float min, float max);
}

class CombatDialogueManager {
public:
    void SetDialogueTimer(CombatBlackboard* blackboard, int type, int index, float duration) const;
};

namespace {
struct TimerEntry141023480 {
    uint64_t f00;
    void* key;
    void* p10;
    void* p18;
    uint8_t rest[0x20];
};
}

// src: PC_PDB_2019 0x141023480
void CombatDialogueManager::SetDialogueTimer(CombatBlackboard* blackboard, int type, int index, float duration) const
{
    TimerEntry141023480* entry = 0;
    switch (type)
    {
    case 5:
    {
        if ((unsigned int)(index - 0x3f) <= 0xb)
            entry = (TimerEntry141023480*)((char*)&DAT_1437b80e0 + (int64_t)(int)(index - 0x3f) * 0x38);
        break;
    }
    case 3:
    {
        if ((unsigned int)(index - 0x19) <= 0x14)
            entry = (TimerEntry141023480*)((char*)&DAT_1437b7c40 + (int64_t)(int)(index - 0x19) * 0x38);
        break;
    }
    }
    if (!blackboard || !entry || !entry->key)
        return;
    float t = duration;
    if (!(t >= 0.0f))
        t = BSRandom::Float(*(float*)((char*)entry->p10 + 8), *(float*)((char*)entry->p18 + 8));
    AITimer timer;
    timer.duration = t;
    timer.initial = DAT_145ac7a08;
    blackboard->Set(*(CombatBlackboardKey<AITimer>*)entry->key, timer);
}
}   // namespace f4m_141023480

// @f4 0x141023550
namespace f4m_141023550 {
extern uint8_t DAT_1437b83c0;

int FUN_140db8920(void* obj);

struct GameObject_141023550
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual bool unk270();

    char pad08[0x434];    
    uint32_t flags;       
};

bool FUN_141023550(void* self, GameObject_141023550* target, bool arg3)
{
    return DAT_1437b83c0 == 0
        && target != 0
        && (((uint8_t)(target->flags >> 13) & 1) != 0)
        && FUN_140db8920(target) == 0
        && (arg3 || !target->unk270());
}
}   // namespace f4m_141023550

// @f4 0x1410237c0
namespace f4m_1410237c0 {
extern float DAT_145ac7a08; // Current AI time.

class AITimeStamp
{
public:
    float GetElapsedTime() const { return DAT_145ac7a08 - time; }

private:
    float time;
};

class AITimer
{
public:
    bool IsExpired() const { return IsExpired(duration); }
    bool IsExpired(float interval) const { return startTime.GetElapsedTime() >= interval; }

private:
    AITimeStamp startTime;
    float duration;
};

template <class T> class CombatBlackboardKey;
class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& key) const;
};

class CombatGroup
{
public:
    CombatBlackboard* GetBlackboard() const { return blackboard; }

private:
    char groupData[0x78];
    CombatBlackboard* blackboard;
};

class CombatState;
class CombatPathController;
class CombatController
{
public:
    CombatGroup* GetCombatGroup() const { return group; }
    CombatBlackboard* GetBlackboard() const { return blackboard; }

private:
    char controllerData[0x40];
    CombatGroup* group;
    CombatState* state;
    CombatPathController* pathController;
    CombatBlackboard* blackboard;
};

struct CombatDialogueTopicData
{
    enum TIMER_SCOPE { kNoTimer, kControllerTimer, kGroupTimer, kControllerAndGroupTimers };

    char topicData[8];
    const CombatBlackboardKey<AITimer>* timerKey;
    char additionalTopicData[0x20];
    TIMER_SCOPE timerScope;
};

class CombatDialogueManager
{
protected:
    bool CheckDialogueTimer(CombatController* controller, const CombatDialogueTopicData* topic, float interval) const;
};

// src: PC_PDB_2019 0x1410237c0
bool CombatDialogueManager::CheckDialogueTimer(CombatController* controller, const CombatDialogueTopicData* topic,
                                                float interval) const
{
    bool expired = true;
    if (controller && topic && topic->timerKey && topic->timerScope != CombatDialogueTopicData::kNoTimer) {
        if (topic->timerScope == CombatDialogueTopicData::kControllerTimer ||
            topic->timerScope == CombatDialogueTopicData::kControllerAndGroupTimers) {
            const CombatBlackboard* board = controller->GetBlackboard();
            expired = !(interval >= 0.0f) ? board->GetValue(*topic->timerKey).IsExpired()
                                          : board->GetValue(*topic->timerKey).IsExpired(interval);
        }
        if (expired && (topic->timerScope == CombatDialogueTopicData::kGroupTimer ||
                        topic->timerScope == CombatDialogueTopicData::kControllerAndGroupTimers)) {
            const CombatBlackboard* board = controller->GetCombatGroup()->GetBlackboard();
            expired = !(interval >= 0.0f) ? board->GetValue(*topic->timerKey).IsExpired()
                                          : board->GetValue(*topic->timerKey).IsExpired(interval);
        }
    }
    return expired;
}
}   // namespace f4m_1410237c0

// @f4 0x1410238f0
namespace f4m_1410238f0 {
// Stand-ins for the game's types that the shared headers do not define yet; the layouts are the ones the
// 2019-10-20 PC development build has.

// src: the start time a new timer takes (a global the symbol map does not name)
extern float DAT_145ac7a08;

// src: BSRandom::Float, the map's name of 0x141b12e50
namespace BSRandom
{
    float Float(float afMin, float afMax);
}

// src: PC_PDB_2019: the type of the two timer fields of a dialogue topic; which blackboard the timer goes on
enum TIMER
{
    TIMER_NONE = 0,
    TIMER_CONTROLLER = 1,             // the combat controller's own blackboard
    TIMER_GROUP = 2,                  // its combat group's blackboard
    TIMER_CONTROLLER_AND_GROUP = 3
};

// src: one entry of a combat blackboard (the key of CombatBlackboard::Set, 0x1409bb070)
template <class T>
class CombatBlackboardKey;

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

// src: a timer on a combat blackboard (the map's CombatBlackboard::Set<AITimer> takes it by class), 8 bytes:
// when it started and how long it runs
class AITimer
{
public:
    AITimer(float afDuration) : fStart(DAT_145ac7a08), fDuration(afDuration) {}

    float fStart;                     // +0x00
    float fDuration;                  // +0x04
};

// src: PC_PDB_2019 layout of CombatGroup (296 bytes, no vtable) as far as this function reads it.  The three element
// arrays and the smart pointer before the blackboard are declared by offset.
class CombatGroup
{
public:
    unsigned int uiGroupID;           // +0x00
    unsigned int uiGroupNum;          // +0x04
    void* m08;                        // +0x08: TargetArray, a BSTArray<CombatTarget, BSTArrayHeapAllocator>
    void* m10;                        // +0x10
    void* m18;                        // +0x18
    void* m20;                        // +0x20: MemberArray, a BSTArray<CombatMember, BSTArrayHeapAllocator>
    void* m28;                        // +0x28
    void* m30;                        // +0x30
    void* m38;                        // +0x38: spDetectionListener, a NiPointer<CombatGroupDetectionListener>
    void* m40;                        // +0x40: ClusterArray, a BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>
    void* m48;                        // +0x48
    void* m50;                        // +0x50
    AITimer CombatStrengthTimer;      // +0x58
    AITimer UpdateTimer;              // +0x60
    AITimer CombatMusicUpdateTimer;   // +0x68
    AITimer StealthPointUpdateTimer;  // +0x70
    CombatBlackboard* pCombatBlackboard;   // +0x78
};

// src: PC_PDB_2019 layout of CombatController (400 bytes, no vtable) as far as this function reads it.  Its first 64
// bytes are the base CombatEventSource, declared by offset: none of its members is read here.
class CombatController
{
public:
    void* m00;                        // +0x00
    void* m08;                        // +0x08
    void* m10;                        // +0x10
    void* m18;                        // +0x18
    void* m20;                        // +0x20
    void* m28;                        // +0x28
    void* m30;                        // +0x30
    void* m38;                        // +0x38
    CombatGroup* pCombatGroup;        // +0x40
    void* pCombatState;               // +0x48: CombatState*, not read here
    void* pCombatInventory;           // +0x50: CombatInventory*, not read here
    CombatBlackboard* pCombatBlackboard;   // +0x58
};

// src: PC_PDB_2019 layout of CombatDialogueTopicData (56 bytes)
struct CombatDialogueTopicData
{
    const char* pName;                              // +0x00
    CombatBlackboardKey<AITimer>* pTimerKey;        // +0x08
    SettingT<GameSettingCollection>* pTimeMinSetting;     // +0x10
    SettingT<GameSettingCollection>* pTimeMaxSetting;     // +0x18
    SettingT<GameSettingCollection>* pGlobalTimeSetting;  // +0x20
    SettingT<GameSettingCollection>* pDistanceMultSetting;   // +0x28
    TIMER eTimer;                                   // +0x30
    TIMER eFailureTimer;                            // +0x34
};

class CombatDialogueManager
{
protected:
    void SetDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopicData, bool abResult, float afTime) const;
};

// src: the inlined helper both Set calls of SetDialogueTimer go through (reasoned from the code)
inline void StartBlackboardTimer(CombatBlackboard* apBlackboard, const CombatBlackboardKey<AITimer>& arKey, float afDuration)
{
    apBlackboard->Set(arKey, AITimer(afDuration));
}

// src: PC_PDB_2019 0x1410238f0
void CombatDialogueManager::SetDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopicData, bool abResult, float afTime) const
{
    if (apCombatController && apTopicData && apTopicData->pTimerKey)
    {
        const TIMER eTimer = abResult ? apTopicData->eTimer : apTopicData->eFailureTimer;
        if (eTimer != TIMER_NONE)
        {
            // a time that is not positive asks for a random one between the topic's limits
            const float fTime = !(afTime >= 0.0f) ? BSRandom::Float(apTopicData->pTimeMinSetting->uValue.f, apTopicData->pTimeMaxSetting->uValue.f) : afTime;

            if (eTimer == TIMER_CONTROLLER || eTimer == TIMER_CONTROLLER_AND_GROUP)
            {
                StartBlackboardTimer(apCombatController->pCombatBlackboard, *apTopicData->pTimerKey, fTime);
            }

            if (eTimer == TIMER_GROUP || eTimer == TIMER_CONTROLLER_AND_GROUP)
            {
                StartBlackboardTimer(apCombatController->pCombatGroup->pCombatBlackboard, *apTopicData->pTimerKey, fTime);
            }
        }
    }
}
}   // namespace f4m_1410238f0

// @f4 0x141023a30
namespace f4m_141023a30 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141023a30(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141023a30

// @f4 0x141023a60
namespace f4m_141023a60 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141023a60(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141023a60

// @f4 0x141023a90
namespace f4m_141023a90 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141023a90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141023a90

// @f4 0x141023b10
namespace f4m_141023b10 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141023b10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141023b10

// @f4 0x141023bc0
namespace f4m_141023bc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141023bc0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141023bc0

// @f4 0x141023be0
namespace f4m_141023be0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141023be0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141023be0

// @f4 0x141023c30
namespace f4m_141023c30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141023c30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141023c30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141023c30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141023c30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141023c30(void* context, Entry141023c30** item)
{
    EntryManager141023c30* manager = DAT_1438ccfd0;
    Entry141023c30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141023c30

// @f4 0x141023c80
namespace f4m_141023c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141023c80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141023c80

// @f4 0x141023d00
namespace f4m_141023d00 {
struct EntryFilter141023d00 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_141023d00(const EntryFilter141023d00* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141023d00

// @f4 0x141023d40
namespace f4m_141023d40 {
void FUN_1400115b0(void* apArg1);

int FUN_141023d40(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141023d40

// @f4 0x141023d80
namespace f4m_141023d80 {
struct Form_141023d80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141023d80
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141023d80** form);

struct Functor_141023d80
{
    const uint8_t* formType;
    Collector_141023d80** collector;

    uint32_t operator()(Form_141023d80** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141023d80(Functor_141023d80* self, Form_141023d80** form)
{
    return (*self)(form);
}
}   // namespace f4m_141023d80

// @f4 0x141023db0
namespace f4m_141023db0 {
extern "C" {
    void FUN_141b109b0(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_141023db0(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        FUN_141b109b0(value);
    }
    return self;
}
}   // namespace f4m_141023db0

// @f4 0x141023eb0
namespace f4m_141023eb0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141023eb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141023eb0

// @f4 0x141023f00
namespace f4m_141023f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141023f00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141023f00

// @f4 0x141023f80
namespace f4m_141023f80 {
extern "C" void FUN_1400229c0(void* out);
extern "C" uint32_t DAT_1438cce04;

struct Cls_141023f80 {
    uint32_t f00;
    uint32_t f04;
    uint32_t f08;
    uint32_t f0c;
};

extern "C" Cls_141023f80* FUN_141023f80(Cls_141023f80* self, void* arg)
{
    self->f00 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->f04 = 0xbf800000U;
    self->f08 = 0xbf800000U;
    self->f0c = 0;
    if (arg != nullptr && (*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(arg) + 0x28) & 0x3ff) == 0) {
        self->f00 = DAT_1438cce04;
        return self;
    }
    uint32_t tmp;
    FUN_1400229c0(&tmp);
    self->f00 = tmp;
    return self;
}
}   // namespace f4m_141023f80
