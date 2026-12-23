// src/f4staging/f4blk_140eb0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"

// @f4 0x140eb2ea0
namespace f4m_140eb2ea0 {
class Actor;
class ActorValueInfo;
class TESForm;
class ActorValue {
public:
    char actorValues[0x228];
    ActorValueInfo* pSNEAK;
};
template<class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};
namespace PowerArmor { bool QActorInPowerArmor(const Actor&); }
class ActorState {
public:
    char movementState[12];
    unsigned flags;
    bool HasMoveModeBits(unsigned short bits) const { return DoGetMoveModeBits(bits); }
protected:
    bool DoGetMoveModeBits(unsigned short) const;
};
class Actor {
public:
    struct VTable {
        void* precedingMethods[254];
        bool (*IsInCombat)(const Actor*);
        void* combatMethods[9];
        void (*UseSkill)(Actor*, ActorValueInfo*, float, TESForm*);
    };
    const VTable* methods;
    char referenceState[0x128-8];
    ActorState state;
    bool GetMoving() const;
    bool IsOnMount() const;
    bool IsSneaking() const {
        return (state.flags & 0x3800) == 0x800 &&
            (!state.HasMoveModeBits(0x400) || PowerArmor::QActorInPowerArmor(*this)) && !IsOnMount();
    }
};
class PlayerCharacter : public Actor {
public:
    void ShowStealthMeter(float afDelta);
};
class CombatManager {
public:
    float GetTargetLostPercentage(Actor*) const;
    float GetStealthPoints(Actor*) const;
};
class ProcessLists {
public:
    int RequestHighestDetectionLevelAgainstActor(Actor*, unsigned&);
};
extern BSFixedString* FUN_141b41d40(BSFixedString*, const char*);
extern BSFixedString* FUN_141b41d70(BSFixedString*, const BSFixedString&);
extern void FUN_141b41e60(BSFixedString*);
class TutorialEvent {
public:
    BSFixedString name;
    void* data;
    explicit TutorialEvent(const BSFixedString& key) { FUN_141b41d70(&name, key); data = 0; }
    ~TutorialEvent() { FUN_141b41e60(&name); }
};
template<class T> class BSTEventSource {
public:
    void Notify(const T&) throw(); // Q14: the event notification has no unwind frame.
};
struct ScriptEventSourceHolder {
    char precedingSources[0x120];
    BSTEventSource<TutorialEvent> tutorials;
};
extern ScriptEventSourceHolder* DAT_1458d0898;
extern PlayerCharacter* DAT_145aa4388;
extern ProcessLists* DAT_1458cee98;
extern CombatManager* DAT_1459d9dc8;
enum DetectionState { Hidden, Detected, Caution, Danger };
extern DetectionState DAT_145ac8ae0;
extern Setting* DAT_1437962c8[];
extern float DAT_1437195f0;
namespace SendHUDMessage {
    void ShowStealthMeter(const char*, float, bool);
    void HideStealthMeter();
}
namespace GamePlayFormulas {
    float GetSneakPerSecondSkillUsage(int);
}

// src: PC_PDB_2019 0x140eb2ea0
void PlayerCharacter::ShowStealthMeter(float afDelta) {
    unsigned uiLOSCount = 1;
    bool stationary = false;
    bool warning = false;
    int detection;
    if (methods->IsInCombat(this)) {
        float lost = DAT_1459d9dc8->GetTargetLostPercentage(DAT_145aa4388);
        if (lost < 1.0f) {
            detection = static_cast<int>(lost * 100.0f);
            DAT_145ac8ae0 = Danger;
        } else {
            if (DAT_145ac8ae0 != Caution) {
                BSFixedString key;
                {
                    TutorialEvent event(*FUN_141b41d40(&key, "DetectionStateCautionEntered"));
                    DAT_1458d0898->tutorials.Notify(event);
                }
                FUN_141b41e60(&key);
            }
            detection = static_cast<int>(DAT_1459d9dc8->GetStealthPoints(this));
            DAT_145ac8ae0 = Caution;
        }
        warning = true;
    } else {
        detection = DAT_1458cee98->RequestHighestDetectionLevelAgainstActor(DAT_145aa4388, uiLOSCount);
        DAT_145ac8ae0 = detection > 0 ? Detected : Hidden;
        if (detection < 0)
            detection *= static_cast<unsigned>(100.0f / DAT_1437195f0);
        stationary = !GetMoving();
    }
    const char* text = DAT_1437962c8[DAT_145ac8ae0]->uValue.str;
    if (detection > 100)
        detection = 100;
    else if (detection < 0)
        detection = 0;
    float percent = static_cast<float>(detection);
    if (IsSneaking())
        SendHUDMessage::ShowStealthMeter(text, percent, warning);
    else
        SendHUDMessage::HideStealthMeter();
    if (IsSneaking() && uiLOSCount && !stationary) {
        ActorValueInfo* skill = BSTSingletonImplicit<ActorValue>::QInstance().pSNEAK;
        methods->UseSkill(this, skill, GamePlayFormulas::GetSneakPerSecondSkillUsage(detection) * afDelta, 0);
    }
}
}   // namespace f4m_140eb2ea0
