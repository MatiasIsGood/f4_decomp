// src/f4staging/f4blk_141260000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14126b7c0
namespace f4m_14126b7c0 {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& o) const { return data == o.data; }
    const char* data;
};

namespace UserEvents {
const BSFixedString& QPrimaryAttack();
const BSFixedString& QMultiActivateA();
const BSFixedString& QMultiActivateB();
const BSFixedString& QMultiActivateX();
const BSFixedString& QMultiActivateY();
}

enum DIALOGUE_SUBTYPE { DS_PLACEHOLDER = 0 };

class ButtonEvent
{
public:
    virtual void v0();
    virtual void v1();
    virtual const BSFixedString& QUserEvent() const;    // 0x10

    char pad08[0x24 - 0x8];
    uint32_t eventType;         // 0x24
    BSFixedString userEvent;    // 0x28
    char pad30[8];
    float fValue;               // 0x38
    float fHeldDownSecs;        // 0x3c
};

class MenuTopicManager
{
public:
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE aSubtype);

    char pad00[0x55];
    bool flag55;
};

extern MenuTopicManager* DAT_1458ceb30;

class IMenu
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void HandleEvent(const ButtonEvent* apEvent);   // 0x40
};

class GameMenuBase : public IMenu
{
};

class DialogueMenu : public GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    char pad[0x154 - sizeof(IMenu)];
    bool buttonsShown;
};

// src: PC_PDB_2019 0x14126b7c0
void DialogueMenu::HandleEvent(const ButtonEvent* apEvent)
{
    IMenu::HandleEvent(apEvent);
    if (apEvent->eventType != 2 && apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f && buttonsShown && !DAT_1458ceb30->flag55)
    {
        if (apEvent->userEvent == UserEvents::QPrimaryAttack() || apEvent->QUserEvent() == UserEvents::QMultiActivateA())
            DAT_1458ceb30->TryToInterruptDialogueLine((DIALOGUE_SUBTYPE)0x71);
        else if (apEvent->QUserEvent() == UserEvents::QMultiActivateB())
            DAT_1458ceb30->TryToInterruptDialogueLine((DIALOGUE_SUBTYPE)0x72);
        else if (apEvent->QUserEvent() == UserEvents::QMultiActivateX())
            DAT_1458ceb30->TryToInterruptDialogueLine((DIALOGUE_SUBTYPE)0x73);
        else if (apEvent->QUserEvent() == UserEvents::QMultiActivateY())
            DAT_1458ceb30->TryToInterruptDialogueLine((DIALOGUE_SUBTYPE)0x74);
    }
}
}   // namespace f4m_14126b7c0
