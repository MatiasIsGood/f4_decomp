// src/f4staging/f4blk_140b30000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b30a00
namespace f4m_140b30a00 {
class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;
};

class IDEvent
{
public:
    virtual ~IDEvent();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint32_t uiUnknown20;   // meaning unknown
    uint32_t uiUnknown24;   // set to 2 once the event is handled (meaning is a guess)
    BSFixedString strUserEvent;
    uint64_t uiUnknown30;   // meaning unknown
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;
    float fHeldDownSecs;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint64_t uiUnknown08;   // meaning unknown
};

extern uint64_t DAT_145b5b6d8;

namespace
{
    class InspectModeRepeatHandler : public BSInputEventUser
    {
    public:
        virtual void HandleEvent(const ButtonEvent* apEvent);

        float fNextRepeatTime;      // names are guesses
        float fRepeatDelay;
        const BSFixedString* pHeldEvent;
        bool bRepeat;
    };

    // src: PC_PDB_2019 0x140b30a00
    void InspectModeRepeatHandler::HandleEvent(const ButtonEvent* apEvent)
    {
        float fNow = (float)DAT_145b5b6d8 * 0.001f;

        if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f
            && (!pHeldEvent || !(*pHeldEvent == apEvent->strUserEvent)))
        {
            pHeldEvent = &apEvent->strUserEvent;
            fNextRepeatTime = fNow + fRepeatDelay;
            return;
        }

        if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs >= 0.0f && fNow > fNextRepeatTime)
        {
            fNextRepeatTime = fNow + fRepeatDelay;
            pHeldEvent = &apEvent->strUserEvent;
            bRepeat = true;
            const_cast<ButtonEvent*>(apEvent)->uiUnknown24 = 2;
        }
        else if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
        {
            pHeldEvent = &BSFixedString::QEmptyString();
            return;
        }

        const_cast<ButtonEvent*>(apEvent)->uiUnknown24 = 2;
    }
}
}   // namespace f4m_140b30a00
