// src/f4staging/f4blk_140bd0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140bd3c90
namespace f4m_140bd3c90 {
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_HIDE = 4 };

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

extern UI* DAT_1458d0898;

namespace InterfaceStrings
{
const BSFixedString& QVATSMenu();
}

class BSUIMessageData
{
public:
    static void SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiValue);
};

namespace VANS
{
void SetShowEffect(bool abShow);
}

namespace VATSMenuPrivate
{
bool CanShowMenu();
}

class IDEvent
{
public:
    char pad00[0x38];
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;           // 0x38
    float fHeldDownSecs;    // 0x3c
};

extern float DAT_14372e138;

class VATSMenu
{
public:
    static void HandleMenuButton(const ButtonEvent& arButtonEvent);

protected:
    static void OpenMenu();
};

// src: PC_PDB_2019 0x140bd3c90
void VATSMenu::HandleMenuButton(const ButtonEvent& arButtonEvent)
{
    UI* ui = DAT_1458d0898;
    if (!ui->GetMenuOpen(InterfaceStrings::QVATSMenu()) && VATSMenuPrivate::CanShowMenu())
    {
        if (arButtonEvent.fValue != 0.0f && arButtonEvent.fHeldDownSecs >= DAT_14372e138)
        {
            BSUIMessageData::SendUIMessage(InterfaceStrings::QVATSMenu(), (UI_MESSAGE_TYPE)1, 4);
            VANS::SetShowEffect(true);
        }
        else if (arButtonEvent.fValue == 0.0f && arButtonEvent.fHeldDownSecs >= 0.0f)
        {
            OpenMenu();
        }
    }
}
}   // namespace f4m_140bd3c90

// @f4 0x140bd3d50
namespace f4m_140bd3d50 {
// BSFixedString constructor from a C string.
void FUN_141b41d40(BSFixedString* str, const char* text);
// Releases the static "ZoomIn" string at exit.
void FUN_142bcc7f0();
int FUN_142936bcc(void (*func)());

extern uint32_t DAT_145a673a8;
extern BSFixedString DAT_145a673a0;

struct MenuStateQuery;
bool FUN_141b2bf40(MenuStateQuery* query);
extern MenuStateQuery* DAT_145a5f668;

struct CursorState;
void FUN_142113b70(CursorState* cursor);
extern CursorState* DAT_145a67210;

struct InputQueue;
void FUN_1420443b0(InputQueue* queue);
extern InputQueue* DAT_1458d0898;

struct InputEvent {
    virtual ~InputEvent();
    virtual void Unk01();
    virtual const BSFixedString* GetControlID();

    void* unk08;
    void* unk10;
    void* unk18;
    int unk20;
    int deviceType;
    void* unk28;
    void* unk30;
    float x;
    float y;
};

struct ViewNotifier {
    virtual ~ViewNotifier();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
};

struct ViewOwner {
    void FUN_140bd78c0(int mode);

    // Deep fields of an otherwise unknown object.
    ViewNotifier* Notifier() { return reinterpret_cast<ViewNotifier*>(reinterpret_cast<char*>(this) + 0xb0); }
    int PendingState() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x230); }
    int Mode() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x1238); }
};

struct ZoomHandler {
    void FUN_140bd3d50(InputEvent* event);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t flags;
    uint32_t unk4c;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    ViewOwner* owner;
};

// Handles the "ZoomIn" control: clears or sets the zoom flags from the event values.
void ZoomHandler::FUN_140bd3d50(InputEvent* event)
{
    owner->Notifier()->Unk08();
    if (event->deviceType == 2)
        return;
    if (!(DAT_145a673a8 & 1)) {
        DAT_145a673a8 |= 1;
        FUN_141b41d40(&DAT_145a673a0, "ZoomIn");
        FUN_142936bcc(FUN_142bcc7f0);
    }
    if (event->GetControlID()->pData != DAT_145a673a0.pData)
        return;
    if (FUN_141b2bf40(DAT_145a5f668))
        return;
    if (owner->Mode() != 4)
        return;
    if (event->x != 0.0f && event->y == 0.0f) {
        flags &= ~0x10404u;
    } else if (event->x == 0.0f && event->y >= 0.0f) {
        flags |= 0x10404;
        FUN_142113b70(DAT_145a67210);
        if (owner->PendingState() != 0)
            owner->FUN_140bd78c0(3);
    }
    FUN_1420443b0(DAT_1458d0898);
}
}   // namespace f4m_140bd3d50
