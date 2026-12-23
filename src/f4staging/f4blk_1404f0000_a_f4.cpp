// src/f4staging/f4blk_1404f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404fab40
namespace f4m_1404fab40 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESTopicInfo;
class BGSSoundOutput;
class BGSSoundCategory;
class Actor;
class DialogueItem;
template <class T> class BSSimpleList;

extern uint32_t DAT_1438cce04;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0)
            return BSPointerHandle<T>();
        return CreateHandle(apObject);
    }
};

class BSSoundHandle {
public:
    BSSoundHandle() : uiID((uint32_t)-1), bAssumeSuccess(false), eState(0) {}

    uint32_t uiID;
    bool bAssumeSuccess;
    uint8_t eState;
};

class TESTopic;

class TESObjectREFR {
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097(bool abForce);
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void* VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual bool VirtualSlot192(bool abCheck);
    uint32_t QRefCount() const { return uiRefCount & 0x3ff; }
    void FUN_14047f6e0(TESTopic* apTopic);
    void SetSayToTopic(TESTopic* apTopic) { FUN_14047f6e0(apTopic); }
    void FUN_14047f6b0(DialogueItem* apItem, TESTopicInfo* apInfo, TESTopic* apOther);
    void SetSayToTopic(DialogueItem* apItem, TESTopicInfo* apInfo, TESTopic* apOther) { FUN_14047f6b0(apItem, apInfo, apOther); }
    bool VoiceSoundFunction(BSSoundHandle& arSoundHandle, TESTopic* apTopic, Actor* apTarget, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory);

    uint8_t unk008[0x1a - 0x8];
    uint8_t cFormType;
    uint8_t unk01b[0x28 - 0x1b];
    long uiRefCount;
    uint8_t unk02c[0x110 - 0x2c];
};

class AIProcess {
public:
    void ClearLipAnim(Actor* apActor);
    void ClearGreetingInfoData();
    void ClearScriptHeadTrackTarget(Actor* apActor);
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    bool ProcessGreet(Actor* apActor, TESTopic* apTopic, TESTopicInfo* apInfo, bool abSubtitle, bool abA, bool abB, bool abC);
};

enum PROCESS_TYPE { PROCESS_TYPE_NONE };

class Actor : public TESObjectREFR {
public:
    PROCESS_TYPE GetCurrentProcessType() const;
    int FUN_140db8920() const;
    int GetProcessLevel() const { return FUN_140db8920(); }
    bool GetEssential(bool abCheckProtected) const;

    uint8_t unk110[0x130 - 0x110];
    uint32_t uiBoolBits;
    uint8_t unk134[0x300 - 0x134];
    AIProcess* currentProcess;
    uint8_t unk308[0x37c - 0x308];
    BSPointerHandle<Actor> hDialogueTarget;
};

class PlayerCharacter : public Actor {
public:
    bool IsSleepingorResting();
};

extern PlayerCharacter* DAT_145aa4388;

enum TOPIC_INFO_RESULT_SCRIPT { TOPIC_INFO_RESULT_SCRIPT_BEGIN, TOPIC_INFO_RESULT_SCRIPT_END };

class DialogueItem {
public:
    DialogueItem();
    ~DialogueItem();
    bool FirstResponse();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT aeType, bool abForce);

    uint8_t data[0x40];
};

class TESTopic {
public:
    DialogueItem* CreateDialogueItem(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopicInfo* apInfo, TESTopic* apParent, BSSimpleList<DialogueItem*>* apList);
    bool InitDialogueItem(DialogueItem& arItem, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopicInfo* apInfo, TESTopic* apParent, BSSimpleList<DialogueItem*>* apList);
};

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool SayToFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                              TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                              unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404fab40
bool Script::SayToFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                           TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                           unsigned int& auiOffset)
{
    afReturnValue = 0.0f;
    Actor* ptarget = 0;
    TESTopic* ptopic = 0;
    int isubtitle = 0;
    int iDoNotForceTargetHeadTrack = 0;
    bool bSubtitle = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                         &ptarget, &ptopic, &isubtitle, &iDoNotForceTargetHeadTrack) == false)
        return false;

    if (isubtitle > 0)
        bSubtitle = true;
    Actor* voice = 0;
    if (apRefObject && apRefObject->cFormType == 0x41)
        voice = static_cast<Actor*>(apRefObject);

    if (ptopic) {
        if (voice && ptarget) {
            voice->VirtualSlot097(false);
            if (voice->currentProcess && !voice->VirtualSlot192(true) && ptarget->currentProcess) {
                voice->currentProcess->ClearLipAnim(voice);
                voice->currentProcess->ClearGreetingInfoData();
                if (voice->GetCurrentProcessType() == 0) {
                    if (!iDoNotForceTargetHeadTrack) {
                        ptarget->currentProcess->ClearScriptHeadTrackTarget(ptarget);
                        ptarget->currentProcess->SetActionHeadTrackTarget(ptarget, voice);
                        BSPointerHandle<Actor> htarget = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(voice);
                        ptarget->hDialogueTarget = htarget;
                    }
                    voice->currentProcess->ClearScriptHeadTrackTarget(voice);
                    voice->currentProcess->SetActionHeadTrackTarget(voice, ptarget);
                }
                if (!DAT_145aa4388->IsSleepingorResting() && voice->GetProcessLevel() == 0
                    && !(voice->GetEssential(true) && (voice->uiBoolBits & 0x1e0000) == 0xe0000)) {
                    voice->hDialogueTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(ptarget);
                    voice->currentProcess->ProcessGreet(voice, ptopic, 0, bSubtitle, false, true, true);
                } else {
                    DialogueItem item;
                    if (ptopic->InitDialogueItem(item, voice, ptarget, 0, 0, 0)) {
                        item.FirstResponse();
                        item.RunResult(TOPIC_INFO_RESULT_SCRIPT_BEGIN, false);
                        item.RunResult(TOPIC_INFO_RESULT_SCRIPT_END, false);
                    }
                }
            }
        } else if (apRefObject && apRefObject->VirtualSlot140()) {
            apRefObject->SetSayToTopic(ptopic);
            DialogueItem* pItem = ptopic->CreateDialogueItem(apRefObject, 0, 0, 0, 0);
            if (pItem)
                apRefObject->SetSayToTopic(pItem, 0, 0);
            BSSoundHandle aSoundHand;
            apRefObject->VoiceSoundFunction(aSoundHand, ptopic, ptarget, 0, 0);
        }
    }
    return true;
}
}   // namespace f4m_1404fab40
