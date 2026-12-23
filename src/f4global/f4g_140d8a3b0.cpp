#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class BGSDialogueBranch;
class BSFixedString;
enum DIALOGUE_SUBTYPE {};
enum DIALOGUE_TYPE {};
class PlayerCharacter;
class TESObjectREFR;
class UI;
bool HasOptionalByteAt10Offset576(unsigned char const *const *);
namespace InterfaceStrings { ::BSFixedString const & QTerminalMenu(); }
void FUN_140d8a3b0(uint8_t *self,bool a1,bool a2);
class AIProcess {
public:
    bool StopCurrentIdle(::Actor &, bool, bool);
    void SetPickNewIdle(bool);
    bool ProcessGreet(::Actor *, ::DIALOGUE_TYPE, ::DIALOGUE_SUBTYPE, ::TESObjectREFR *, ::BGSDialogueBranch *, bool, bool, bool, bool);
    void SetCommandState(bool, bool, ::Actor *);
    void SetScriptHeadTrackTarget(::Actor *, ::TESObjectREFR *);
    void ClearScriptHeadTrackTarget(::Actor *);
};
class Actor {
public:
    void StopMoving(float);
};
class PlayerCharacter {
public:
    void ClearCommandType();
    ::Actor * GetActorDoingPlayerCommand();
    void SetActorDoingPlayerCommand(::Actor *);
    void SayCommand();
};
class UI {
public:
    bool GetMenuOpen(::BSFixedString const &);
};

extern float DAT_14371a4a8;
extern uint8_t * DAT_1458d0898;
extern uint8_t * DAT_145aa4388;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_140d8a3b0(uint8_t *self,bool a1,bool a2)
{
    uint8_t *this_00;
    bool v3;
    char v4;
    uint8_t *v5;
    uint8_t *v6;

    MemoryContextScope ctx0(0x6d);
    if (*(uint8_t ***)(self + 0x300) == (uint8_t **)0x0) {
        return;
    }
    v3 = ::HasOptionalByteAt10Offset576((unsigned char const *const *)(*(uint8_t ***)(self + 0x300)));
    ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCommandState(a1, a2, (::Actor *)(self));
    if (a1) {
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->StopCurrentIdle(*(::Actor *)(self), false, true);
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->SetPickNewIdle(true);
        *(float *)(DAT_145aa4388 + 0xcd8) = DAT_14371a4a8;
        v5 = ((uint8_t *)(((::PlayerCharacter *)(DAT_145aa4388))->GetActorDoingPlayerCommand()));
        if ((v5 != (uint8_t *)0x0) && (v5 != self)) {
            FUN_140d8a3b0(v5,false,false);
        }
        ((::PlayerCharacter *)(DAT_145aa4388))->SetActorDoingPlayerCommand((::Actor *)(self));
        this_00 = DAT_1458d0898;
        v6 = ((uint8_t *)&(::InterfaceStrings::QTerminalMenu()));
        v3 = ((::UI *)(this_00))->GetMenuOpen(*(::BSFixedString const *)(v6));
        if (!v3) {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)DAT_145aa4388 + 0x308)))(DAT_145aa4388,0);
            ((::PlayerCharacter *)(DAT_145aa4388))->SayCommand();
            DAT_145aa4388[0xe02] = (uint8_t)((uint8_t)DAT_145aa4388[0xe02] | 8);
        }
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->SetScriptHeadTrackTarget((::Actor *)(self), (::TESObjectREFR *)((uint8_t *)DAT_145aa4388));
        ((::Actor *)(self))->StopMoving(1.0f);
        return;
    }
    v5 = ((uint8_t *)(((::PlayerCharacter *)(DAT_145aa4388))->GetActorDoingPlayerCommand()));
    if (v5 == self) {
        ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearScriptHeadTrackTarget((::Actor *)(self));
        ((::PlayerCharacter *)(DAT_145aa4388))->ClearCommandType();
        if (!v3) {
            v4 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)DAT_145aa4388 + 0x270)))(DAT_145aa4388));
            if (v4 != '\0') {
                DAT_145aa4388[0xe02] = (uint8_t)((uint8_t)DAT_145aa4388[0xe02] | 8);
                goto LAB_140d8a56b;
            }
        }
        v4 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x7f0)))(self));
        if (v4 == '\0') {
            ((::AIProcess *)(*(uint8_t **)(self + 0x300)))->ProcessGreet((::Actor *)(self), (::DIALOGUE_TYPE)(4), (::DIALOGUE_SUBTYPE)(0x15), (::TESObjectREFR *)((uint8_t *)DAT_145aa4388), (::BGSDialogueBranch *)((uint8_t *)0x0), false, false, true, false);
        }
        ((::PlayerCharacter *)(DAT_145aa4388))->SetActorDoingPlayerCommand((::Actor *)((uint8_t *)0x0));
        return;
    }
LAB_140d8a56b:
    ;
    return;
}
