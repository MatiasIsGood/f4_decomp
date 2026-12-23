// src/f4staging/f4blk_140b30000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140b38cd0
namespace f4m_140b38cd0 {
// src: PDB 1.10.155 ButtonEvent
struct ButtonEvent {
    void** vtable;
    char reserved0[0x1c];
    int eHandled;
    char reserved1[0x10];
    float fValue;
    float fHeldDownSecs;
};

typedef BSFixedString* UserEventFn(void*);

// Returns the event's interned user-event name. // src: PDB 1.10.155
static inline BSFixedString* userEvent(ButtonEvent* apEvent)
{
    return ((UserEventFn**)apEvent->vtable)[2](apEvent);
}

// src: PDB 1.10.155 LevelUpMenu
struct LevelUpMenu {
    void HandleEvent(ButtonEvent* apEvent); // src: PDB 1.10.155
};

extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142d1c0d0[];
extern const char DAT_142d1c0d8[];
extern BSFixedString DAT_1458d4170;
extern unsigned DAT_1458d4178;
extern BSFixedString DAT_145a673a0;
extern unsigned DAT_145a673a8;
extern BSFixedString DAT_145a673b0;
extern unsigned DAT_145a673b8;
extern BSFixedString DAT_145a673e8;
extern unsigned DAT_145a673f0;

extern void FUN_141b41ca0(void* aString);
extern void FUN_141b41d40(void* aString, const void* aSource);
extern void FUN_141b41ed0(void* aString, const void* aSource);
extern BSFixedString* FUN_140158810();
extern void FUN_140b397a0(void* aMenu, float aDelta);
extern const BSFixedString* FUN_140b3ba40();
extern bool FUN_14210f6f0(void* aMenu, void* apEvent);
extern void FUN_14210f730(void* aMenu, void* apEvent);
extern void FUN_142936bcc(void (*aCleanup)());
extern void FUN_142bcc940();
extern void FUN_142bcc7f0();
extern void FUN_142bcc800();
extern void FUN_142b57d10();

void LevelUpMenu::HandleEvent(ButtonEvent* apEvent)
{
    unsigned guard;
    const BSFixedString* firstZoomDirection;
    float step;
    const BSFixedString* source;
    const BSFixedString* secondZoomDirection;

    guard = DAT_145a673f0;
    if ((guard & 1) == 0) {
        DAT_145a673f0 = guard | 1;
        FUN_141b41ca0(&DAT_145a673e8);
        FUN_142936bcc(FUN_142bcc940);
    }
    guard = DAT_145a673a8;
    if ((guard & 1) == 0) {
        DAT_145a673a8 = guard | 1;
        FUN_141b41d40(&DAT_145a673a0, DAT_142d1c0d0);
        FUN_142936bcc(FUN_142bcc7f0);
    }
    if (userEvent(apEvent)->pData == DAT_145a673a0.pData)
        goto zoomKey;
    guard = DAT_145a673b8;
    if ((guard & 1) == 0) {
        DAT_145a673b8 = guard | 1;
        FUN_141b41d40(&DAT_145a673b0, DAT_142d1c0d8);
        FUN_142936bcc(FUN_142bcc800);
    }
    if (userEvent(apEvent)->pData != DAT_145a673b0.pData)
        goto baseHandle;

zoomKey:
    if (apEvent->fValue != 0.0f) {
        if (apEvent->fHeldDownSecs == 0.0f) {
            guard = DAT_1458d4178;
            if ((guard & 1) == 0) {
                DAT_1458d4178 = guard | 1;
                FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
                FUN_142936bcc(FUN_142b57d10);
            }
            if (DAT_145a673e8.pData != DAT_1458d4170.pData)
                goto heldBranch;
            firstZoomDirection = FUN_140b3ba40();
            step = (userEvent(apEvent)->pData == firstZoomDirection->pData) ? DAT_142c4b1f0 : DAT_142c48d60;
            FUN_140b397a0((char*)this - 16, step);
            source = userEvent(apEvent);
            goto assignSource;
        }
heldBranch:
        if (apEvent->fValue != 0.0f) {
            if (apEvent->fHeldDownSecs >= 0.0f &&
                (DAT_145a673e8.pData == userEvent(apEvent)->pData ||
                 DAT_145a673e8.pData == FUN_140158810()->pData)) {
                secondZoomDirection = FUN_140b3ba40();
                step = (userEvent(apEvent)->pData == secondZoomDirection->pData) ? DAT_142c4b1f0 : DAT_142c48d60;
                FUN_140b397a0((char*)this - 16, step);
                goto setHandled;
            }
            if (apEvent->fValue != 0.0f)
                goto setHandled;
        }
    }
    if (apEvent->fHeldDownSecs < 0.0f ||
        !(DAT_145a673e8.pData == userEvent(apEvent)->pData ||
          DAT_145a673e8.pData == FUN_140158810()->pData))
        goto setHandled;
    FUN_140b397a0((char*)this - 16, 0.0);
    FUN_141b41ed0(&DAT_145a673e8, FUN_140158810());
    goto setHandled;
assignSource:
    FUN_141b41ed0(&DAT_145a673e8, source);
setHandled:
    apEvent->eHandled = 2;
baseHandle:
    if (FUN_14210f6f0(this, apEvent))
        FUN_14210f730(this, apEvent);
}
}   // namespace f4m_140b38cd0
