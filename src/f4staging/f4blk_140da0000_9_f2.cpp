// src/f4staging/f4blk_140da0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140da9af0
namespace f4m_140da9af0 {
// src: PC_PDB_2019 0x140da9af0
class Actor;
class PlayerCharacter;
class AIProcess;
class ExtraDataList;
class BSSoundHandle;
class TESIdleForm;
class TESObjectREFR;
class TESObjectWEAP;
class BSFixedStringCS;
enum ACTOR_SOUND_HANDLE { Voice };
enum TOPIC_INFO_RESULT_SCRIPT { EndResult = 1 };
struct Scene { char formData[0x28]; unsigned flags; };
struct Topic { char formData[0x32]; unsigned short subtype; };
class TESTopicInfo {
public:
    char formData[0x42]; unsigned char subtitleType, reserved; unsigned short flags;
    unsigned GetChallengeLevel() const;
    unsigned GetSuccessLevel() const;
};
struct Response { char data[0x10]; unsigned short flags; };
class DialogueItem {
public:
    char context[0x18]; TESTopicInfo* info; Topic* topic;
    char responseState[0x15]; bool finished, subtitleShown;
    bool HasNextResponse() const;
    void RunStartSceneOnEndResult();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT, bool);
};
class BSSoundHandle {public: bool IsPlaying() const;};
class AIProcess {
public:
    bool GetPickNewIdle() const;
    const BSSoundHandle& GetSoundHandle(ACTOR_SOUND_HANDLE) const;
    void SetSoundHandle(ACTOR_SOUND_HANDLE,const BSSoundHandle&);
    DialogueItem* GetGreetingInfo();
    const BSFixedStringCS& GetSubtitleItem() const;
    bool IsPlayingPCap() const;
    float GetTryTalkTimer();
    void SetTryTalkTimer(float);
    unsigned short GetTryTalkAmount();
    void SetTryTalkAmount(unsigned short);
    void ModHelloTimer(float);
};
class ExtraDataList {public: TESTopicInfo* GetExtraSayToTopicInfo();};
struct ActorTable { void* entries[0x2e0/8]; Scene* (*getScene)(Actor*); };
struct AnimGraph { struct Table {void* slots[17]; bool (*query)(AnimGraph*,unsigned,bool*);}; Table* table; };
struct ActorFlags {
    unsigned bits;
    bool test(unsigned bit) const { return ((unsigned char)(bits >> bit) & 1) != 0; }
    void set(unsigned bit) { bits |= 1u << bit; }
};
class Actor {
public:
    ActorTable* methods; char formData[12]; unsigned formID;
    char formFlags[2]; unsigned char formType; char refData[0x48-0x1b]; AnimGraph graph;
    char refComponents[0x100-0x50]; ExtraDataList* extra;
    char actorData[0x2d0-0x108]; ActorFlags voiceFlags;
    char runtimeState[0x300-0x2d4]; AIProcess* process;
    char timerData[0x38c-0x308]; float fVoiceTimer, fVoiceLengthTotal;
    char dialogueData[0x440-0x394]; unsigned dialogueFlags;
    char idleState[0x489-0x444]; unsigned char cSoundCallBackSet;
    void SetSoundCallback(char state);
    void UpdateVoiceTimer(bool force);
    bool PlayTalkIdle(TESIdleForm*, const char*);
    void RewardExperience(float,bool,TESObjectREFR*,TESObjectWEAP*);
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xb1c-0x490]; unsigned dialogueHandle;
    char challengeData[0xe01-0xb20]; unsigned char challengeFlags;
    TESTopicInfo* GetChallengeTestInfo() const;
};
struct SpeakerRef { char formData[0x20]; struct Ref {struct Table {void* destructor;void (*release)(Ref*);}; Table* table; volatile long count; void Drop() { if (!(_InterlockedDecrement(&count) & 1023)) table->release(this); }} handleRef; };
struct HandleEntry { unsigned flags, next; SpeakerRef::Ref* ref; };
extern HandleEntry DAT_1438cd030[];
struct SmartPtr_14000ac90 {
    SpeakerRef* ptr;
    void assign(SpeakerRef* value) {
        SpeakerRef* old = ptr;
        if (old != value) {
            if (value) _InterlockedIncrement(&value->handleRef.count);
            ptr = value;
            if (old) old->handleRef.Drop();
        }
    }
};
inline bool ResolveHandle_14000ac90(const unsigned* handle, SmartPtr_14000ac90& out) {
    unsigned raw = *handle;
    if (raw) {
        HandleEntry& entry = DAT_1438cd030[raw & 0x1fffff];
        out.assign(entry.ref ? reinterpret_cast<SpeakerRef*>(reinterpret_cast<char*>(entry.ref)-0x20) : 0);
        if ((raw & 0x3e00000) == (entry.flags & 0x3e00000) && (entry.flags & 0x4000000)) return out.ptr != 0;
    }
    out.assign(0);
    return false;
}
struct Conversation {char data[0x14]; unsigned speaker;};
class SubtitleManager;
extern Conversation* DAT_1458ceb30;
extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern SubtitleManager* DAT_1458d0ae0;
extern float DAT_145b5b6d0, DAT_14372c5a0, DAT_14371abf8, DAT_14371abc8, DAT_14371abe0, DAT_14371b4f8;
extern const char DAT_142c4bb83[];
extern unsigned DAT_1438cce04;
extern BSSoundHandle DAT_143841aa8;

extern bool FUN_141ac81f0(const BSSoundHandle*);
extern void FUN_1412b2f70(SubtitleManager*,Actor*,const BSFixedStringCS&,TESTopicInfo*,bool);
extern void FUN_1412b3220(SubtitleManager*,Actor*);
extern unsigned* FUN_140411410(Actor*,unsigned*);
extern Scene* FUN_1406234f0(TESTopicInfo*,unsigned*);
extern Scene* FUN_140623250(TESTopicInfo*,TOPIC_INFO_RESULT_SCRIPT,unsigned*,bool);
extern Scene* FUN_140622620(TESTopicInfo*);
extern void FUN_1403f7a80(Actor*);
extern Response* FUN_140ca0c20(DialogueItem*);

extern float FUN_14065cd20(unsigned,SpeakerRef*);
extern void FUN_1412ba310();
extern void FUN_140e96c70();
extern Actor* FUN_140152c90(unsigned);

inline void Actor::SetSoundCallback(char state)
{
    Actor* form = FUN_140152c90(formID);
    if (form) {
        Actor* actor = form->formType == 65 ? form : 0;
        if (actor) {
            actor->cSoundCallBackSet = state;
            actor->voiceFlags.set(28);
        }
    }
}

void Actor::UpdateVoiceTimer(bool force)
{
    if (!voiceFlags.test(8) && fVoiceTimer == -1.0f && cSoundCallBackSet != 3) {
        voiceFlags.set(8);
        return;
    }
    if ((!voiceFlags.test(7) && process->GetPickNewIdle()) ||
        (fVoiceTimer != -1.0f && fVoiceTimer != 0.0f &&
         (!FUN_141ac81f0(&process->GetSoundHandle(Voice)) || process->GetSoundHandle(Voice).IsPlaying())) || force) {
        fVoiceTimer -= DAT_145b5b6d0;
        DialogueItem* greeting = process->GetGreetingInfo();
        if (greeting && !greeting->subtitleShown && fVoiceTimer <= DAT_14372c5a0 * fVoiceLengthTotal) {
            TESTopicInfo* info = greeting->info;
            unsigned subtype = greeting->topic ? greeting->topic->subtype : 125;
            if (info && subtype - 113 > 3) {
                bool emphasis = info->subtitleType == 3;
                SubtitleManager* subtitles = DAT_1458d0ae0;
                FUN_1412b2f70(subtitles,this,process->GetSubtitleItem(),info,emphasis);
            }
            greeting->subtitleShown = true;
        }
        if (this != DAT_1459d6fd0 && greeting && greeting->info && ((unsigned char)~(greeting->info->flags >> 11) & 1) && process->GetTryTalkTimer() != -1.0f) {
            bool talking = false;
            graph.table->query(&graph,28,&talking);
            float elapsed = DAT_145b5b6d0;
            process->SetTryTalkTimer(process->GetTryTalkTimer() - elapsed);
            if (!process->IsPlayingPCap() && process->GetPickNewIdle() && !talking && process->GetTryTalkTimer() <= 0) {
                PlayTalkIdle(0,DAT_142c4bb83);
                process->SetTryTalkAmount(process->GetTryTalkAmount()+1);
            }
        }
        if (!((unsigned char)(dialogueFlags >> 6) & 1) && fVoiceTimer < DAT_14371abf8) {
            DialogueItem* item = process->GetGreetingInfo();
            if (item) {
                if (!item->HasNextResponse()) {
                    item->RunStartSceneOnEndResult();
                    dialogueFlags |= 64;
                }
            } else if (TESTopicInfo* info = extra->GetExtraSayToTopicInfo()) {
                unsigned handle;
                FUN_1406234f0(info,FUN_140411410(this,&handle));
                dialogueFlags |= 64;
            }
        }
        float threshold = DAT_14371abc8;
        if (process->IsPlayingPCap()) threshold = DAT_14371abe0;
        Scene* scene = methods->getScene(this);
        if (!((unsigned char)(dialogueFlags >> 1) & 1) && fVoiceTimer < threshold) {
            DialogueItem* item = process->GetGreetingInfo();
            if (item) {
                if (!item->HasNextResponse()) {
                    item->RunResult(EndResult,false);
                    dialogueFlags |= 2;
                }
            } else if (TESTopicInfo* info = extra->GetExtraSayToTopicInfo()) {
                unsigned handle;
                FUN_140623250(info,EndResult,FUN_140411410(this,&handle),false);
                dialogueFlags |= 2;
            }
            if ((unsigned char)(dialogueFlags >> 1) & 1) {
                item = process->GetGreetingInfo();
                if (item && scene && item->info && !item->HasNextResponse() && ((unsigned char)(item->info->flags >> 6) & 1) && FUN_140622620(item->info) != scene) {
                    scene->flags |= 0x100000;
                    item->finished = true;
                }
                FUN_1403f7a80(this);
            }
        }
        if (fVoiceTimer <= 0 || force) {
            FUN_1412b3220(DAT_1458d0ae0,this);
            dialogueFlags &= ~128u;
            TESTopicInfo* challenge = DAT_145aa4388->GetChallengeTestInfo();
            if (!(DAT_145aa4388->challengeFlags & 16) && this == DAT_1459d6fd0 && challenge && challenge->GetSuccessLevel() == 1) {
                SmartPtr_14000ac90 resolved = {0};
                unsigned handle = DAT_1458ceb30->speaker;
                ResolveHandle_14000ac90(&handle,resolved);
                PlayerCharacter* player = DAT_145aa4388;
                unsigned level = challenge->GetChallengeLevel();
                SpeakerRef* speaker = resolved.ptr;
                player->RewardExperience(FUN_14065cd20(level,speaker),false,0,0);
                fVoiceTimer = DAT_14371b4f8;
                DAT_145aa4388->challengeFlags |= 16;
                FUN_1412ba310();
                FUN_140e96c70();
                if (speaker) speaker->handleRef.Drop();
            } else {
                DialogueItem* item = process->GetGreetingInfo();
                if (item && FUN_140ca0c20(item) && FUN_140ca0c20(item)->flags)
                    item->finished = true;
                process->SetSoundHandle(Voice,DAT_143841aa8);
                fVoiceTimer = fVoiceLengthTotal = 0;
                if (((unsigned char)(dialogueFlags >> 3) & 1) && (this != DAT_1459d6fd0 || DAT_145aa4388->dialogueHandle == DAT_1438cce04)) {
                    SetSoundCallback(2);
                } else {
                    SetSoundCallback(1);
                }
                dialogueFlags &= ~2u;
                voiceFlags.set(7);
                dialogueFlags &= ~64u;
            }
        }
    }
    if (process)
        process->ModHelloTimer(-1.0f * DAT_145b5b6d0);
}
}   // namespace f4m_140da9af0
