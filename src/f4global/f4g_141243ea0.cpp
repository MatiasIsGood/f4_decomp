#include "f4_common.h"

// src: PC_PDB_2019 0x141243ea0 -- FirstPersonState::HandleEvent
// Virtual slot 8. Decorated target: ?HandleEvent@FirstPersonState@@UEAAXPEBVButtonEvent@@@Z

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}
extern "C" int atexit(void (*)());

class BSFixedString
{
public:
    BSFixedString(char const* text) throw();
    BSFixedString(BSFixedString const& other) throw();
    ~BSFixedString() throw();

    void* unk00;
};

class ButtonEvent
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual BSFixedString const* getName() const;

    uint8_t unk08[0x1c];
    mutable uint32_t result;
    uint8_t unk28[0x10];
    float fValue;
    float fHeldDownSecs;
};

class PlayerCamera
{
public:
    void Force3rdPerson();
    void Set3rdPerson();
    void SetDialogueCameraAllow1stP(bool allow);
};

class FirstPersonState
{
public:
    virtual void HandleEvent(ButtonEvent const* event) throw();

protected:
    void Set3rdPersonSittingValues();

public:
    uint8_t unk00[0x10];
    PlayerCamera* camera;
    uint8_t unk20[0x63];
    bool povFlag;
};

extern int DAT_145a673b8;
extern BSFixedString DAT_145a673b0;
extern char DAT_142d1c0d8[];
extern void DAT_142bcc800();
extern int DAT_145a59228;
extern BSFixedString DAT_145a59220;
extern char DAT_142d07bd0[];
extern void DAT_142bc3ae0();

class TutorialEvent
{
public:
    TutorialEvent(BSFixedString const& eventName) throw() : name(eventName), unk08(0) {}

    BSFixedString name;
    uint64_t unk08;
};

template <class T>
class BSTEventSource
{
public:
    void Notify(T const& event);
};

class PlayerControls
{
public:
    uint8_t unk00[0x8b];
    bool unk8b;
};

class PipboyManager
{
public:
    uint8_t unk00[0x1a8];
    uint32_t unk1a8;
    uint8_t unk1ac[0x1a];
    bool unk1c6;
    bool unk1c7;
};

class UI
{
public:
    bool GetMenuOpen(BSFixedString const& name);

    uint8_t unk00[0x120];
    BSTEventSource<TutorialEvent> tutorialSource;
};

namespace InterfaceStrings {
    BSFixedString const& QScopeMenu();
}

extern UI* DAT_1458d0898;
extern PlayerCamera* DAT_1458ceb28;
extern PlayerControls* DAT_1459da218;
extern PipboyManager* DAT_1459d9dd0;
extern char DAT_142d83820[];
extern float DAT_14379a858;
extern float DAT_1438047e0;

__forceinline static void NotifyThirdPerson(BSFixedString const& name)
{
    TutorialEvent event(name);
    DAT_1458d0898->tutorialSource.Notify(event);
}

// src: PC_PDB_2019 0x141243ea0
void FirstPersonState::HandleEvent(ButtonEvent const* event) throw()
{
    if (0.0f != event->fValue && 0.0f == event->fHeldDownSecs)
    {
        if (!(DAT_145a673b8 & 1))
        {
            DAT_145a673b8 |= 1;
            new (&DAT_145a673b0) BSFixedString(DAT_142d1c0d8);
            atexit(&DAT_142bcc800);
        }
        if (event->getName()->unk00 == DAT_145a673b0.unk00)
        {
            camera->Force3rdPerson();
            Set3rdPersonSittingValues();
            NotifyThirdPerson(BSFixedString(DAT_142d83820));
            goto done;
        }
    }

    if (!(DAT_145a59228 & 1))
    {
        DAT_145a59228 |= 1;
        new (&DAT_145a59220) BSFixedString(DAT_142d07bd0);
        atexit(&DAT_142bc3ae0);
    }
    if (event->getName()->unk00 != DAT_145a59220.unk00)
        goto done;

    if (!DAT_1459da218->unk8b)
        goto done;

    if ((0.0f != event->fValue && 0.0f == event->fHeldDownSecs) || !povFlag)
        povFlag = true;
    if (!povFlag)
        goto checkFlag;

    UI* ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QScopeMenu()))
        goto checkFlag;

    if (DAT_1459d9dd0->unk1c6 || DAT_1459d9dd0->unk1c7 || DAT_1459d9dd0->unk1a8 != 0)
        goto checkFlag;

    if (0.0f == event->fValue && DAT_14379a858 <= event->fHeldDownSecs)
    {
        DAT_1458ceb28->SetDialogueCameraAllow1stP(true);
        camera->Set3rdPerson();
    }
    else if (0.0f != event->fValue && DAT_1438047e0 <= event->fHeldDownSecs)
    {
        camera->Force3rdPerson();
    }
    else
    {
        goto checkFlag;
    }

    Set3rdPersonSittingValues();
    NotifyThirdPerson(BSFixedString(DAT_142d83820));

checkFlag:
    if (0.0f == event->fValue && 0.0f <= event->fHeldDownSecs)
        povFlag = false;

done:
    event->result = 2;
}
