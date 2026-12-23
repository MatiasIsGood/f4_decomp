// src/f4staging/f4blk_140b10000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x140b1a6f0
namespace f4m_140b1a6f0 {
class TESForm;
class TBO_InstanceData;
class TESObjectREFR;
class TESObjectWEAP;
class BGSConstructibleObject;

class TESValueForm
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstanceData) throw();
};

class Actor
{
public:
    void RewardExperience(float afXP, bool abIsKill, TESObjectREFR* apTarget, TESObjectWEAP* apWeapon) throw();
};

extern Actor* DAT_145aa4388;

class ExamineMenu
{
public:
    void RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject* apObject, float afBase, float afMult, float afMax);
};

// src: PC_PDB_2019 0x140b1a6f0
void ExamineMenu::RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject* apObject, float afBase, float afMult, float afMax)
{
    unsigned int value = (unsigned int)TESValueForm::GetFormValue((const TESForm*)apObject, 0);
    if (value)
    {
        float xp = floorf((float)value * afMult + afBase);
        float r = 1.0f;
        if (!(xp < 1.0f))
            r = xp;
        if (r >= afMax)
            r = afMax;
        xp = r;
        DAT_145aa4388->RewardExperience(xp, false, 0, 0);
    }
}
}   // namespace f4m_140b1a6f0

// @f4 0x140b1ac00
namespace f4m_140b1ac00 {
class InputEvent;
class IDEvent;
class ButtonEvent;
class CharacterEvent;
class MouseMoveEvent;
class CursorMoveEvent;
class ThumbstickEvent;
class DeviceConnectEvent;
class KinectEvent;

// Two interned strings are equal when they are the same entry of the pool.
inline bool operator==(const BSFixedString& a_lhs, const BSFixedString& a_rhs)
{
    return a_lhs.pData == a_rhs.pData;
}

// An event that carries the id of a device control and the name of the user event it was bound to.
class IDEvent
{
public:
    virtual ~IDEvent();
    virtual bool unresolved_vfunc_008();
    virtual const BSFixedString* GetUserEvent() const;   // 0x10, src: PC_PDB_2019 0x140b45630

    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    unsigned int unk20;            // 0x20
    unsigned int unk24;            // 0x24
    BSFixedString userEvent;       // 0x28
    unsigned int id;               // 0x30
    unsigned int unk34;            // 0x34
};

// An event of one button of a device: its value and how long it has been held.
class ButtonEvent : public IDEvent
{
public:
    float fValue;                  // 0x38
    float fHeldDownSecs;           // 0x3C
};

// The part of a menu that the input events are sent to. The event handlers are overloads of one name,
// which the compiler lays out in the vtable in the reverse order of their declaration.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                     // 0x00
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);      // 0x08, src: PC_PDB_2019 0x14210f6f0
    virtual void HandleEvent(const ButtonEvent* apEvent);           // 0x40
    virtual void HandleEvent(const CharacterEvent* apEvent);        // 0x38
    virtual void HandleEvent(const MouseMoveEvent* apEvent);        // 0x30
    virtual void HandleEvent(const CursorMoveEvent* apEvent);       // 0x28
    virtual void HandleEvent(const ThumbstickEvent* apEvent);       // 0x20
    virtual void HandleEvent(const DeviceConnectEvent* apEvent);    // 0x18
    virtual void HandleEvent(const KinectEvent* apEvent);           // 0x10
};

// The 3D view of the item shown by the inventory; it takes the input events itself and can be zoomed.
class Inventory3DManager : public BSInputEventUser
{
public:
    void HandleEvent(const ThumbstickEvent* apEvent);   // 0x20, src: PC_PDB_2019 0x14128b8b0
    void HandleEvent(const MouseMoveEvent* apEvent);    // 0x30, src: PC_PDB_2019 0x14128ba20
    void HandleEvent(const ButtonEvent* apEvent);   // 0x40, src: PC_PDB_2019 0x14128bb50
    void Zoom(float a_delta);   // src: PC_PDB_2019 0x14128b3d0

    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0A0;   // 0x0A0
    void* unk0A8;   // 0x0A8
    void* unk0B0;   // 0x0B0
    void* unk0B8;   // 0x0B8
    void* unk0C0;   // 0x0C0
    void* unk0C8;   // 0x0C8
    void* unk0D0;   // 0x0D0
    void* unk0D8;   // 0x0D8
    void* unk0E0;   // 0x0E0
    void* unk0E8;   // 0x0E8
    void* unk0F0;   // 0x0F0
    void* unk0F8;   // 0x0F8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
};

// The head of a menu, a class of its own so that the part below does not start at offset 0.
class IMenuHead
{
public:
    virtual void unresolved_vfunc_000();

    void* unk008;   // 0x008
};

class IMenu : public IMenuHead, public BSInputEventUser
{
public:
    void HandleEvent(const ButtonEvent* apEvent);   // 0x40, src: PC_PDB_2019 0x14210f730
};

// A menu of a workbench; it shows the selected item in a 3D view of its own.
class WorkbenchMenuBase : public IMenu
{
public:
    // Q14: the forwarding is its own member, so the 3D view's address is formed at this call.
    void ForwardEventTo3D(const ButtonEvent* apEvent) { inventory3D.HandleEvent(apEvent); }

    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0A0;   // 0x0A0
    void* unk0A8;   // 0x0A8
    void* unk0B0;   // 0x0B0
    void* unk0B8;   // 0x0B8
    void* unk0C0;   // 0x0C0
    void* unk0C8;   // 0x0C8
    void* unk0D0;   // 0x0D0
    void* unk0D8;   // 0x0D8
    void* unk0E0;   // 0x0E0
    void* unk0E8;   // 0x0E8
    void* unk0F0;   // 0x0F0
    void* unk0F8;   // 0x0F8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    Inventory3DManager inventory3D;   // 0x110 (0x128 bytes)
    unsigned int unk238;            // 0x238
    float fMaxZoomScale;            // 0x23C
    float fMinZoomScale;            // 0x240
    unsigned int unk244;            // 0x244
    void* unk248;   // 0x248
    void* unk250;   // 0x250
    void* unk258;   // 0x258
    void* unk260;   // 0x260
    void* unk268;   // 0x268
    void* unk270;   // 0x270
    void* unk278;   // 0x278
    void* unk280;   // 0x280
    void* unk288;   // 0x288
    void* unk290;   // 0x290
    void* unk298;   // 0x298
    void* unk2A0;   // 0x2A0
    void* unk2A8;   // 0x2A8
    void* unk2B0;   // 0x2B0
    void* unk2B8;   // 0x2B8
    void* unk2C0;   // 0x2C0
    void* unk2C8;   // 0x2C8
    void* unk2D0;   // 0x2D0
    void* unk2D8;   // 0x2D8
    void* unk2E0;   // 0x2E0
    void* unk2E8;   // 0x2E8
    void* unk2F0;   // 0x2F0
    void* unk2F8;   // 0x2F8
    void* unk300;   // 0x300
    void* unk308;   // 0x308
    void* unk310;   // 0x310
    void* unk318;   // 0x318
    void* unk320;   // 0x320
    void* unk328;   // 0x328
    void* unk330;   // 0x330
    void* unk338;   // 0x338
};

// The menu of a workbench that shows one item up close; the triggers move the 3D view closer or farther.
// Member names and offsets: src: PC_PDB_2019 0x140b1ac00
class ExamineMenu : public WorkbenchMenuBase
{
public:
    void HandleEvent(const ButtonEvent* apEvent);

    void* unk340;   // 0x340
    void* unk348;   // 0x348
    void* unk350;   // 0x350
    void* unk358;   // 0x358
    void* unk360;   // 0x360
    int eInspectModeState;         // 0x368 (ExamineMenu::INSPECT_MODE_STATE)
    unsigned int unk36C;           // 0x36C
    void* unk370;   // 0x370
    void* unk378;   // 0x378
    void* unk380;   // 0x380
    void* unk388;   // 0x388
    void* unk390;   // 0x390
    void* unk398;   // 0x398
    void* unk3A0;   // 0x3A0
    void* unk3A8;   // 0x3A8
    void* unk3B0;   // 0x3B0
    void* unk3B8;   // 0x3B8
    void* unk3C0;   // 0x3C0
    void* unk3C8;   // 0x3C8
    void* unk3D0;   // 0x3D0
    void* unk3D8;   // 0x3D8
    void* unk3E0;   // 0x3E0
    void* unk3E8;   // 0x3E8
    unsigned int unk3F0;           // 0x3F0
    unsigned int ModStack;         // 0x3F4
    void* unk3F8;   // 0x3F8
    void* unk400;   // 0x400
    void* unk408;   // 0x408
    void* unk410;   // 0x410
    void* unk418;   // 0x418
    void* unk420;   // 0x420
    void* unk428;   // 0x428
    void* unk430;   // 0x430
    void* unk438;   // 0x438
    void* unk440;   // 0x440
    void* unk448;   // 0x448
    void* unk450;   // 0x450
    void* unk458;   // 0x458
    unsigned int uiSlotObjectIndex;   // 0x460
    unsigned int unk464;           // 0x464
    void* unk468;   // 0x468
    void* unk470;   // 0x470
    void* unk478;   // 0x478
    void* unk480;   // 0x480
    void* unk488;   // 0x488
    void* unk490;   // 0x490
    void* unk498;   // 0x498
    void* unk4A0;   // 0x4A0
    void* unk4A8;   // 0x4A8
    void* unk4B0;   // 0x4B0
    void* unk4B8;   // 0x4B8
    void* unk4C0;   // 0x4C0
    void* unk4C8;   // 0x4C8
    void* unk4D0;   // 0x4D0
    void* unk4D8;   // 0x4D8
    void* unk4E0;   // 0x4E0
    void* unk4E8;   // 0x4E8
    void* unk4F0;   // 0x4F0
    void* unk4F8;   // 0x4F8
    void* unk500;   // 0x500
    void* unk508;   // 0x508
    void* unk510;   // 0x510
    void* unk518;   // 0x518
    void* unk520;   // 0x520
    void* unk528;   // 0x528
    void* unk530;   // 0x530
    void* unk538;   // 0x538
    void* unk540;   // 0x540
    void* unk548;   // 0x548
    void* unk550;   // 0x550
    bool bQueueItemHighlight;      // 0x558
    float ZoomDistance;            // 0x55C
    float LastFrameDelta;          // 0x560
    float MenuCursorLeftPct;       // 0x564
    float MenuCursorRightPct;      // 0x568
    float MenuCursorTopPct;        // 0x56C
    float MenuCursorBottomPct;     // 0x570
    void* unk578;   // 0x578
    void* unk580;   // 0x580
    void* unk588;   // 0x588
    void* unk590;   // 0x590
    void* unk598;   // 0x598
    void* unk5A0;   // 0x5A0
    void* unk5A8;   // 0x5A8
    void* unk5B0;   // 0x5B0
    void* unk5B8;   // 0x5B8
    void* unk5C0;   // 0x5C0
    void* unk5C8;   // 0x5C8
    void* unk5D0;   // 0x5D0
    void* unk5D8;   // 0x5D8
    void* pKeyword;                 // 0x5E0
    bool bQueueChangeCameraPosition;   // 0x5E8
    bool bReturnToInspect;             // 0x5E9
    bool bHighlightStoredItem;         // 0x5EA
    bool bTextEntry;                   // 0x5EB
    bool bVirtualKeyboardPendingEvt;   // 0x5EC
    bool InspectMode;                  // 0x5ED
};

// Repeats the examine input while the button is held; one unnamed instance serves every examine menu.
namespace
{
    class InspectModeRepeatHandler : public BSInputEventUser
    {
    public:
        void HandleEvent(const ButtonEvent* apEvent);   // 0x40, src: PC_PDB_2019 0x140b30a00

        void* unk008;                         // 0x008
        void* unk010;                         // 0x010
        void* unk018;                         // 0x018
        bool unk020;                          // 0x020
    };
}

// The names of the two trigger buttons.
namespace UserEvents
{
    const BSFixedString& QLTrigger();   // src: PC_PDB_2019 0x1409f5c00
    const BSFixedString& QRTrigger();   // src: PC_PDB_2019 0x1409f5c70
}

extern InspectModeRepeatHandler DAT_14377d758;   // the repeat handler
extern bool FUN_140b316f0(InspectModeRepeatHandler* apHandler, const ButtonEvent* apEvent);
extern SettingT<INISettingCollection> fInspectModeZoomDelta;        // src: PC_PDB_2019 0x14377d6c8
extern SettingT<INISettingCollection> fInspectModeMaxZoomDistance;  // src: PC_PDB_2019 0x14377d6e0
extern SettingT<INISettingCollection> fInspectModeMinZoomDistance;  // src: PC_PDB_2019 0x14377d6f8
extern float DAT_145b5b6d0;                     // seconds of the last frame

// src: PC_PDB_2019 0x140b1ac00
void ExamineMenu::HandleEvent(const ButtonEvent* apEvent)
{
    if (InspectMode)
    {
        ForwardEventTo3D(apEvent);
        if (FUN_140b316f0(&DAT_14377d758, apEvent))
        {
            DAT_14377d758.HandleEvent(apEvent);
            if (apEvent->unk24 == 2 && DAT_14377d758.unk020 && DAT_14377d758.unk018)
            {
                if (*apEvent->GetUserEvent() == UserEvents::QLTrigger())
                {
                    float fNewZoom = ZoomDistance + fInspectModeZoomDelta.uValue.f * DAT_145b5b6d0;
                    if (!(fNewZoom < -(fInspectModeMaxZoomDistance.uValue.f * fMaxZoomScale)))
                        fNewZoom = -(fInspectModeMaxZoomDistance.uValue.f * fMaxZoomScale);
                    inventory3D.Zoom(fNewZoom - ZoomDistance);
                    ZoomDistance = fNewZoom;
                }
                else if (*apEvent->GetUserEvent() == UserEvents::QRTrigger())
                {
                    float fNewZoom = ZoomDistance - fInspectModeZoomDelta.uValue.f * DAT_145b5b6d0;
                    if (!(fNewZoom > fInspectModeMinZoomDistance.uValue.f * fMinZoomScale))
                        fNewZoom = fInspectModeMinZoomDistance.uValue.f * fMinZoomScale;
                    inventory3D.Zoom(fNewZoom - ZoomDistance);
                    ZoomDistance = fNewZoom;
                }
            }
        }
    }

    if ((apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f) || (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f))
        IMenu::HandleEvent(apEvent);
}
}   // namespace f4m_140b1ac00
