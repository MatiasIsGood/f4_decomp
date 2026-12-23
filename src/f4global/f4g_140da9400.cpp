#include "f4_common.h"
typedef uint64_t vfunc_t(...);

enum ACTOR_SOUND_HANDLE {};
class AIProcess;
class Actor;
class BSSoundHandle;
class DialogueItem;
class DialogueResponse;
class TESObjectREFR;
namespace DialogueMenuUtils { void HideButtons(); }
class AIProcess {
public:
    bool StopCurrentIdle(::Actor &, bool, bool);
    ::DialogueItem * GetGreetingInfo();
    void ClearLipAnim(::Actor *);
    ::BSSoundHandle const & GetSoundHandle(::ACTOR_SOUND_HANDLE) const;
};
class Actor {
public:
    virtual void FadeCurrentDialogue();
};
class BSSoundHandle {
public:
    bool IsPlaying() const;
    bool IsPaused() const;
    bool FadeOutAndRelease(unsigned short);
};
class DialogueItem {
public:
    void SetCurrentResponse(::DialogueResponse *);
    bool QOnLastResponse() const;
};
class TESObjectREFR {
public:
    void SetSceneDialogueActionsComplete();
};

extern int DAT_14371b5e8;
extern int64_t DAT_1458ceb30;
extern uint8_t * DAT_1459d6fd0;
extern int64_t DAT_145aa4388;

int64_t FUN_141ac9a70();

inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }

// src: PC_PDB_2019 0x140da9400
void Actor::FadeCurrentDialogue()
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    uint8_t *v2;
    int64_t v3;
    uint8_t *this_00;
    uint64_t home_8;

    v2 = ((uint8_t *)&(((::AIProcess *)(*(uint8_t **)(self + 0x300)))->GetSoundHandle((::ACTOR_SOUND_HANDLE)(0))));
    home_8 = *(uint64_t *)v2;
    v1 = ((::BSSoundHandle *)((uint8_t *)&home_8))->IsPlaying();
    if (((v1) || (v1 = ((::BSSoundHandle *)((uint8_t *)&home_8))->IsPaused(), v1)) || (v3 = FUN_141ac9a70(), bit_5(*(uint32_t *)(v3 + 0x20c)))) {
        this_00 = ((uint8_t *)(((::AIProcess *)(*(uint8_t **)(self + 0x300)))->GetGreetingInfo()));
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->StopCurrentIdle(*(::Actor *)(self), false, false);
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearLipAnim((::Actor *)(self));
        ((::BSSoundHandle *)((uint8_t *)&home_8))->FadeOutAndRelease((uint16_t)DAT_14371b5e8);
        if ((float)DAT_14371b5e8 * 0.001f < *(float *)(self + 0x38c)) {
            *(float *)(self + 0x38c) = (float)DAT_14371b5e8 * 0.001f;
        }
        *(uint32_t *)(self + 0x440) = *(uint32_t *)(self + 0x440) | 0x80;
        if ((this_00 != (uint8_t *)0x0) && (v1 = ((::DialogueItem *)(this_00))->QOnLastResponse(), v1)) {
            ((::DialogueItem *)(this_00))->SetCurrentResponse((::DialogueResponse *)((uint8_t *)0x0));
            v3 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x2e0)))(self);
            if (self == DAT_1459d6fd0) {
                if (v3 != 0) {
                    *(uint32_t *)(v3 + 0xb8) = *(uint32_t *)(v3 + 0xb8) & 0xfffffbff;
                }
                if (*(char *)(DAT_1458ceb30 + 0x55) != '\0') {
                    ::DialogueMenuUtils::HideButtons();
                    ((::TESObjectREFR *)((uint8_t *)self))->SetSceneDialogueActionsComplete();
                    return;
                }
            }
            else {
                if (v3 != 0) {
                    *(uint32_t *)(v3 + 0xb8) = *(uint32_t *)(v3 + 0xb8) & 0xfffffbff;
                }
                *(uint8_t *)(DAT_145aa4388 + 0xe00) = *(uint8_t *)(DAT_145aa4388 + 0xe00) & 0xdf;
                *(uint8_t *)(DAT_1458ceb30 + 0x53) = 1;
            }
            ((::TESObjectREFR *)((uint8_t *)self))->SetSceneDialogueActionsComplete();
        }
    }
    return;
}
