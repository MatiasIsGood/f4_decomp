#include "f4_common.h"

// src: PC_PDB_2019 0x140b15120

extern "C" int atexit(void (*)());

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(char const* apText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    char const* m_data;
};

namespace UserEvents
{
    BSFixedString const& QActivate();
    BSFixedString const& QCancel();
}

class InputEvent
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual BSFixedString* GetName() const;
    unsigned int eDevice;
    int iDeviceID;
    unsigned int eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    unsigned int eHandled;
    void* pUserData;
};

class ExamineConfirmMenu
{
public:
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
};

extern "C" BSFixedString DAT_145a671a8;
extern "C" unsigned int DAT_145a671b0;
extern "C" char DAT_142d1bd38[];
extern "C" void DAT_142bcbfa0();

extern "C" BSFixedString DAT_145a67198;
extern "C" unsigned int DAT_145a671a0;
extern "C" char DAT_142cde5d0[];
extern "C" void DAT_142bcbf90();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

bool ExamineConfirmMenu::ShouldHandleEvent(InputEvent const* apEvent)
{
    if (!(DAT_145a671b0 & 1))
    {
        DAT_145a671b0 |= 1;
        new (&DAT_145a671a8) BSFixedString(DAT_142d1bd38);
        atexit(DAT_142bcbfa0);
    }

    if (apEvent->GetName()->m_data != DAT_145a671a8.m_data)
    {
        if (!(DAT_145a671a0 & 1))
        {
            DAT_145a671a0 |= 1;
            new (&DAT_145a67198) BSFixedString(DAT_142cde5d0);
            atexit(DAT_142bcbf90);
        }

        if (apEvent->GetName()->m_data != DAT_145a67198.m_data)
        {
            if (apEvent->eEventType != 0 || apEvent->pUserData != UserEvents::QActivate().m_data)
            {
                BSFixedString const* cancel = &UserEvents::QCancel();
                if (apEvent->GetName()->m_data != cancel->m_data)
                    return false;
            }
        }
    }

    return true;
}
