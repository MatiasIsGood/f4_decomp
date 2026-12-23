// src/f4staging/f4blk_140b30000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>

// @f4 0x140b3c000
namespace f4m_140b3c000 {
// src: PC_PDB_2019 0x140b3c000 (LooksInputRepeatHandler::HandleEvent, apEvent)
// src: PDB 1.10.155 (class, struct, enum, member and method names and layouts)

struct BSStringPool
{
    struct Entry;
};

// src: PC_PDB_2019 0x141b41d40, 0x140158810; src: PDB 1.10.155 (member, constructor, destructor, QEmptyString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

extern unsigned int DAT_145a67538;  // UserEvents::QLeft::LeftStr guard bit
extern BSFixedString DAT_145a67530; // UserEvents::QLeft::LeftStr (src: PDB 1.10.155)
void FUN_142bccb00();               // UserEvents::QLeft::LeftStr dynamic atexit destructor (src: PDB 1.10.155)

extern unsigned int DAT_145a67548;  // UserEvents::QRight::RightStr guard bit
extern BSFixedString DAT_145a67540; // UserEvents::QRight::RightStr (src: PDB 1.10.155)
void FUN_142bccb10();               // UserEvents::QRight::RightStr dynamic atexit destructor (src: PDB 1.10.155)

namespace UserEvents
{
    // src: PC_PDB_2019 0x140b45390, 0x140b453f0, 0x140b455d0, 0x140b45210, 0x140b45450, 0x140b45330
    const BSFixedString& QKeyLeft();
    const BSFixedString& QKeyRight();
    const BSFixedString& QUp();
    const BSFixedString& QDown();
    const BSFixedString& QKeyUp();
    const BSFixedString& QKeyDown();

    // src: PDB 1.10.155 (QLeft, LeftStr, QRight, RightStr; function-local statics written out because human statics lack map names)
    inline const BSFixedString& QLeft()
    {
        if ((DAT_145a67538 & 1) == 0)
        {
            DAT_145a67538 |= 1;
            new (&DAT_145a67530) BSFixedString("Left");
            atexit(FUN_142bccb00);
        }
        return DAT_145a67530;
    }

    // src: PDB 1.10.155 (QRight, RightStr)
    inline const BSFixedString& QRight()
    {
        if ((DAT_145a67548 & 1) == 0)
        {
            DAT_145a67548 |= 1;
            new (&DAT_145a67540) BSFixedString("Right");
            atexit(FUN_142bccb10);
        }
        return DAT_145a67540;
    }
}

extern uint64_t DAT_145b5b6d8;

// src: PDB 1.10.155 (class, enum HANDLED_RESULT, member eHandled, SetHandled_Stop)
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();

    void SetHandled_Stop() const { eHandled = HR_HANDLED_STOP; }

    uint8_t unknown008[0x1C];
    mutable HANDLED_RESULT eHandled;  // 24
};

// src: PDB 1.10.155 (class, base, member strUserEvent)
class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent;  // 28
    uint8_t unknown030[0x8];
};

// src: PDB 1.10.155 (class, base, members fValue, fHeldDownSecs)
class ButtonEvent : public IDEvent
{
public:
    float fValue;         // 38
    float fHeldDownSecs;  // 3C
};

// src: PDB 1.10.155 (virtual destructor, layout)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PC_PDB_2019 0x140b3c000 (HandleEvent); src: PDB 1.10.155 (struct, base, members)
struct LooksInputRepeatHandler : public BSInputEventUser
{
    virtual void HandleEvent(const ButtonEvent* apEvent);

    float RepeatTimerA[3];               // 10
    const float fLongRepeatRate;         // 1C
    const float fShortRepeatRate;        // 20
    const BSFixedString* pLastEventA[3]; // 28
    bool ProcessInputEventA[3];          // 40
    bool SculptMode;                     // 43
    bool FeatureMode;                    // 44
    bool BumpersRepeat;                  // 45
};

void LooksInputRepeatHandler::HandleEvent(const ButtonEvent* apEvent)
{
    float fNow = (float)DAT_145b5b6d8 * 0.001f;

    int iIndex = 0;
    // interned strings: equal entries are the same pointer (the PDB's BSFixedString has no operator==)
    const BSFixedString& rEvent = apEvent->strUserEvent; // Q14: the event's user-event string, kept for the bytes (the PDB lists no such local; read at each use instead, the target DIFFERs)
    if (rEvent.pData == UserEvents::QLeft().pData || rEvent.pData == UserEvents::QRight().pData
        || rEvent.pData == UserEvents::QKeyLeft().pData || rEvent.pData == UserEvents::QKeyRight().pData)
    {
        iIndex = 1;
    }
    else if (rEvent.pData == UserEvents::QUp().pData || rEvent.pData == UserEvents::QDown().pData
        || rEvent.pData == UserEvents::QKeyUp().pData || rEvent.pData == UserEvents::QKeyDown().pData)
    {
        iIndex = 2;
    }

    if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f
        && pLastEventA[iIndex]->pData != apEvent->strUserEvent.pData)
    {
        pLastEventA[iIndex] = &apEvent->strUserEvent;
        RepeatTimerA[iIndex] = fNow + fLongRepeatRate;
        return;
    }

    if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs >= 0.0f && fNow > RepeatTimerA[iIndex])
    {
        RepeatTimerA[iIndex] = fNow + fShortRepeatRate;
        ProcessInputEventA[iIndex] = true;
        apEvent->SetHandled_Stop();
    }
    else if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        pLastEventA[iIndex] = &BSFixedString::QEmptyString();
        return;
    }

    apEvent->SetHandled_Stop();
}
}   // namespace f4m_140b3c000
