// src/f4staging/f4blk_141290000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141297770
namespace f4m_141297770 {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

// One button of a device: the device, the id, its value and how long it has been held.
class ButtonEvent
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual const BSFixedString* GetUserEvent() const;

    unsigned int device;            // 0x08
    unsigned int unk0C;             // 0x0C
    void* unk10;                    // 0x10
    void* unk18;                    // 0x18
    unsigned int unk20;             // 0x20
    unsigned int unk24;             // 0x24
    void* unk28;                    // 0x28
    unsigned int id;                // 0x30
    unsigned int unk34;             // 0x34
    float fValue;                   // 0x38
    float fHeldDownSecs;            // 0x3C
};

// An entry of the model database: its state is in the top three bits of its flags.
struct ModelEntry
{
    enum
    {
        kStateMask = 0x70000000,
        kStateLoading = 0x30000000,
        kStateLoaded = 0x40000000
    };

    void* unk00;                    // 0x00
    unsigned int unk08;             // 0x08
    unsigned int uiFlags;           // 0x0C
    void* unk10;                    // 0x10
    void* unk18;                    // 0x18
    void* pObject;                  // 0x20

    bool IsLoadingOrLoaded() const
    {
        const unsigned int uiState = uiFlags & kStateMask;
        return uiState - kStateLoading == 0 || uiState - kStateLoading == kStateLoaded - kStateLoading;
    }
};

// The head of a menu, a class of its own so that the menu's base below does not start at offset 0.
class IMenu
{
public:
    virtual void Slot0();

    void* unk08;                    // 0x08
};

class LoadingMenu;

// The part of the menu that receives the input events.
class GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    void* unk08;                    // 0x08
    void* unk10;                    // 0x10
    void* unk18;                    // 0x18
    void* unk20;                    // 0x20
    void* unk28;                    // 0x28
    void* unk30;                    // 0x30
    void* unk38;                    // 0x38
    void* unk40;                    // 0x40
    void* unk48;                    // 0x48
    void* unk50;                    // 0x50
    void* unk58;                    // 0x58
    void* unk60;                    // 0x60
    void* unk68;                    // 0x68
    void* unk70;                    // 0x70
    void* unk78;                    // 0x78
    void* unk80;                    // 0x80
    void* unk88;                    // 0x88
    void* unk90;                    // 0x90
    void* unk98;                    // 0x98
    void* unkA0;                    // 0xA0
    void* unkA8;                    // 0xA8
    void* unkB0;                    // 0xB0
    void* unkB8;                    // 0xB8
    void* unkC0;                    // 0xC0
    void* unkC8;                    // 0xC8
    void* unkD0;                    // 0xD0
    void* unkD8;                    // 0xD8
    void* unkE0;                    // 0xE0
    void* unkE8;                    // 0xE8
    void* unkF0;                    // 0xF0
    void* unkF8;                    // 0xF8
    void* unk100;                   // 0x100
    ModelEntry* hForegroundModel;   // 0x108
};

class LoadingMenu : public IMenu, public GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

protected:
    void ToggleHoloMode();
    void AdjustZoom(float a_delta);
};

extern unsigned int DAT_145a66db8;      // guard of XButtonStr
extern BSFixedString DAT_145a66db0;     // XButtonStr
extern void FUN_142bcba20();            // destructor of XButtonStr
extern unsigned int DAT_145a5fa28;      // guard of LTriggerStr
extern BSFixedString DAT_145a5fa20;     // LTriggerStr
extern void FUN_142bc6fe0();            // destructor of LTriggerStr
extern unsigned int DAT_145a5fa58;      // guard of RTriggerStr
extern BSFixedString DAT_145a5fa50;     // RTriggerStr
extern void FUN_142bc70c0();            // destructor of RTriggerStr
extern bool DAT_145adbe0c;
extern float DAT_1438082d0;

// src: PC_PDB_2019 0x141297770
void LoadingMenu::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->device == 2)
    {
        // Q14: initialisation of the local static XButtonStr, written out.
        unsigned int flags = DAT_145a66db8;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145a66db8 = flags;
            new (&DAT_145a66db0) BSFixedString("XButton");
            atexit(FUN_142bcba20);
        }
        if (apEvent->GetUserEvent()->pData == DAT_145a66db0.pData && apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
        {
            // Q14: the handle is read again through its address, as a resource handle does on every access.
            ModelEntry** ppEntry = &hForegroundModel;
            ModelEntry* pEntry = hForegroundModel;
            if (pEntry && pEntry->IsLoadingOrLoaded())
            {
                if ((*ppEntry)->pObject)
                    ToggleHoloMode();
            }
        }

        // Q14: initialisation of the local static LTriggerStr, written out.
        flags = DAT_145a5fa28;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145a5fa28 = flags;
            new (&DAT_145a5fa20) BSFixedString("LTrigger");
            atexit(FUN_142bc6fe0);
        }
        if (apEvent->GetUserEvent()->pData == DAT_145a5fa20.pData && apEvent->fValue != 0.0f && apEvent->fHeldDownSecs >= 0.0f)
        {
            AdjustZoom(-DAT_1438082d0);
        }
        else
        {
            // Q14: initialisation of the local static RTriggerStr, written out.
            flags = DAT_145a5fa58;
            if ((flags & 1) == 0)
            {
                flags |= 1;
                DAT_145a5fa58 = flags;
                new (&DAT_145a5fa50) BSFixedString("RTrigger");
                atexit(FUN_142bc70c0);
            }
            if (apEvent->GetUserEvent()->pData == DAT_145a5fa50.pData && apEvent->fValue != 0.0f && apEvent->fHeldDownSecs >= 0.0f)
                AdjustZoom(DAT_1438082d0);
        }
    }

    if (DAT_145adbe0c && apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        if ((apEvent->device == 0 && apEvent->id == 9) || (apEvent->device == 2 && apEvent->id == 0x2000))
            DAT_145adbe0c = false;
    }
    const_cast<ButtonEvent*>(apEvent)->unk24 = 2;
}
}   // namespace f4m_141297770
