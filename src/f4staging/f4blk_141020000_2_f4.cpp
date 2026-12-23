// src/f4staging/f4blk_141020000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x141022f20
namespace f4m_141022f20 {
class Actor;
class CombatBlackboard;
class CombatController;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e2aaa0
    bool ProcessGreet(Actor* apSpeaker, TESTopic* apTopic, TESTopicInfo* apInfo, bool abArg4, bool abArg5,
        bool abArg6, bool abArg7);
};

extern float DAT_145ac7a08;   // AITimer::fTimer

// A timer entry of the combat blackboard: the time it was started and the time it is due.  // src: PDB 1.10.155
class AITimer
{
public:
    AITimer(float fStartTimeValue, float fTargetTimeValue)
        : fStartTime(fStartTimeValue), fTargetTime(fTargetTimeValue) {}

    // src: reasoned name (the time since the start has reached the target)
    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    float fStartTime;  // 0x00
    float fTargetTime; // 0x04
};

template <class T>
class CombatBlackboardKey;

struct CombatDialogueTopicData;

// The combat blackboard: a keyed store of per-actor combat state.  // src: PDB 1.10.155
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& key) const;

    template <class T>
    void Set(const CombatBlackboardKey<T>& key, const T& value);
};

// One entry of the combat dialogue topic tables.  // src: PDB 1.10.155
struct CombatDialogueTopicData
{
    const char* pName;                                    // 0x00
    CombatBlackboardKey<AITimer>* pTimerKey;              // 0x08
    SettingT<GameSettingCollection>* pTimeMinSetting;     // 0x10
    SettingT<GameSettingCollection>* pTimeMaxSetting;     // 0x18
    SettingT<GameSettingCollection>* pGlobalTimeSetting;  // 0x20
    SettingT<GameSettingCollection>* pDistanceMultSetting; // 0x28
    int eTimer;                                           // 0x30
    int eFailureTimer;                                    // 0x34
};

// The engine's read/write lock as the PDB has it.  // src: PDB 1.10.155
struct BSReadWriteLock
{
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;    // 0x00
    unsigned int uiLock;            // 0x04
};

// src: reasoned name (holds a write lock for its scope; no lock when given none)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock)
    {
        if (pLock)
            pLock->LockForWrite();
    }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// The combat group a speaker fights for; its member lock guards the group.  // src: reasoned
struct CombatGroup
{
    char pad0[0x120];     // 0x000
    BSReadWriteLock Lock; // 0x120
};

class CombatController
{
public:
    char pad0[0x40];           // 0x000
    CombatGroup* pCombatGroup; // 0x040
};

struct CombatManager
{
    char pad0[0x28];                     // 0x000
    CombatBlackboard* pCombatBlackboard; // 0x028
};

// src: reasoned layout (numbered stand-ins for the virtual functions in front of the two the dialogue code calls)
class Actor
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0a();
    virtual void Virtual0b();
    virtual void Virtual0c();
    virtual void Virtual0d();
    virtual void Virtual0e();
    virtual void Virtual0f();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1a();
    virtual void Virtual1b();
    virtual void Virtual1c();
    virtual void Virtual1d();
    virtual void Virtual1e();
    virtual void Virtual1f();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual2a();
    virtual void Virtual2b();
    virtual void Virtual2c();
    virtual void Virtual2d();
    virtual void Virtual2e();
    virtual void Virtual2f();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    virtual void Virtual38();
    virtual void Virtual39();
    virtual void Virtual3a();
    virtual void Virtual3b();
    virtual void Virtual3c();
    virtual void Virtual3d();
    virtual void Virtual3e();
    virtual void Virtual3f();
    virtual void Virtual40();
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void Virtual45();
    virtual void Virtual46();
    virtual void Virtual47();
    virtual void Virtual48();
    virtual void Virtual49();
    virtual void Virtual4a();
    virtual void Virtual4b();
    virtual void Virtual4c();
    virtual void Virtual4d();
    virtual bool IsTalking() const;                          // 0x270  src: reasoned name
    virtual void Virtual4f();
    virtual void Virtual50();
    virtual void Virtual51();
    virtual void Virtual52();
    virtual void Virtual53();
    virtual void Virtual54();
    virtual void Virtual55();
    virtual void Virtual56();
    virtual void Virtual57();
    virtual void Virtual58();
    virtual void Virtual59();
    virtual void Virtual5a();
    virtual void Virtual5b();
    virtual void Virtual5c();
    virtual void Virtual5d();
    virtual void Virtual5e();
    virtual void Virtual5f();
    virtual void Virtual60();
    virtual void StopCurrentDialogue(bool abForce);          // 0x308  src: reasoned name

    char pad0[0x300 - sizeof(void*)];    // 0x008
    AIProcess* pCurrentProcess;          // 0x300
    char pad1[0x328 - 0x308];            // 0x308
    CombatController* pCombatController; // 0x328
};

class TESTopicInfo
{
public:
    char pad0[0x20];        // 0x000
    TESTopic* pParentTopic; // 0x020
};

// The combat dialogue manager: its own lock guards the shared dialogue state.  // src: PDB 1.10.155
class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiDialogueType, int aiDialogueTopic,
                       TESTopicInfo* apDialogue, float afOverrideTimer) const;

protected:
    // src: PC_PDB_2019 0x1410235c0
    bool StartPlayerDialogue(TESObjectREFR* apTarget, int aiDialogueTopic, TESTopicInfo* apInfo) const;
    // src: PC_PDB_2019 0x1410237c0
    bool CheckDialogueTimer(CombatController* apController, const CombatDialogueTopicData* apTopicData,
        float afOverrideTimer) const;
    // src: PC_PDB_2019 0x1410238f0
    void SetDialogueTimer(CombatController* apController, const CombatDialogueTopicData* apTopicData,
        bool abDialogueStarted, float afDuration) const;

public:

    char pad0[4];                  // 0x000
    mutable BSReadWriteLock Lock;  // 0x004
};

extern CombatDialogueTopicData DAT_1437b7c40[]; // CombatDialogueTopicDataArray
extern CombatDialogueTopicData DAT_1437b80e0[]; // DetectionDialogueTopicDataArray
extern CombatManager* DAT_1459d9dc8;            // CombatManager::pinstanceS
extern Actor* DAT_1459d6fd0;                    // Actor::pPlayerRefr
extern const float DAT_142c4b1f0;               // -1.0f

// Starts a combat dialogue line: picks the topic entry for the dialogue type, takes the group and manager locks,
// honours the dialogue timer and reports the result.
// src: PC_PDB_2019 0x141022f20
bool CombatDialogueManager::StartDialogue(Actor* apSpeaker, TESObjectREFR* apTarget,
                   int aiDialogueType, int aiDialogueTopic, TESTopicInfo* apDialogue, float afOverrideTimer) const
{
    int dialogueResult = 0;
    CombatDialogueTopicData* pTopicData = nullptr;

    switch (aiDialogueType)
    {
    case 3:
        if ((unsigned int)(aiDialogueTopic - 25) <= 20)
            pTopicData = &DAT_1437b7c40[aiDialogueTopic - 25];
        break;
    case 5:
        if ((unsigned int)(aiDialogueTopic - 63) <= 11)
            pTopicData = &DAT_1437b80e0[aiDialogueTopic - 63];
        break;
    }

    CombatController* pCombatController = apSpeaker->pCombatController;
    BSAutoWriteLock groupLock(pCombatController != nullptr && pTopicData != nullptr
        && ((unsigned int)(pTopicData->eTimer - 2) <= 1 || (unsigned int)(pTopicData->eFailureTimer - 2) <= 1)
            ? &pCombatController->pCombatGroup->Lock : nullptr);
    BSAutoWriteLock managerLock(pTopicData != nullptr && pTopicData->pGlobalTimeSetting != nullptr ? &Lock : nullptr);

    if (apDialogue != nullptr)
    {
        if (groupLock.pLock == nullptr
            || CheckDialogueTimer(apSpeaker->pCombatController, pTopicData, afOverrideTimer))
        {
            if (managerLock.pLock != nullptr && pTopicData != nullptr && pTopicData->pGlobalTimeSetting != nullptr)
            {
                CombatBlackboard* pBlackboard = DAT_1459d9dc8->pCombatBlackboard;
                if (!pBlackboard->GetValue(*pTopicData->pTimerKey).IsExpired())
                    dialogueResult = 3;
            }

            if (dialogueResult != 3)
            {
                if (apSpeaker->IsTalking())
                    apSpeaker->StopCurrentDialogue(false);

                bool bStarted;
                if (apSpeaker == DAT_1459d6fd0)
                    bStarted = StartPlayerDialogue(apTarget, aiDialogueTopic, apDialogue);
                else
                    bStarted = apSpeaker->pCurrentProcess->ProcessGreet(apSpeaker, apDialogue->pParentTopic, apDialogue,
                                             false, false, false, false);

                dialogueResult = bStarted ? 7 : 6;
            }
        }
        else
        {
            dialogueResult = 2;
        }
    }

    bool bDialogueStarted = dialogueResult == 7;
    SetDialogueTimer(apSpeaker->pCombatController, pTopicData, bDialogueStarted, DAT_142c4b1f0);

    if (dialogueResult == 7 && pTopicData != nullptr && pTopicData->pGlobalTimeSetting != nullptr)
    {
        SettingT<GameSettingCollection>* pGlobalSetting = pTopicData->pGlobalTimeSetting;
        CombatManager* pCombatManager = DAT_1459d9dc8;
        pCombatManager->pCombatBlackboard->Set(*pTopicData->pTimerKey, AITimer(DAT_145ac7a08, pGlobalSetting->uValue.f));
    }

    return bDialogueStarted;
}
}   // namespace f4m_141022f20
