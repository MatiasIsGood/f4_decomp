// src/f4staging/f4blk_141280000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x14128b8b0
namespace f4m_14128b8b0 {
class InputEvent;
class IDEvent;
class ButtonEvent;
class CharacterEvent;
class MouseMoveEvent;
class CursorMoveEvent;
class DeviceConnectEvent;
class KinectEvent;

// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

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

// An event of one thumbstick of a device: its position on both axes.
class ThumbstickEvent : public IDEvent
{
public:
    float fX;                      // 0x38
    float fY;                      // 0x3C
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

// A point or a direction on a plane.
class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float a_x, float a_y)
    {
        x = a_x;
        y = a_y;
    }

    float x;   // 0x00
    float y;   // 0x04
};

// Two points are equal when both of their coordinates are.
inline bool operator==(const NiPoint2& a_lhs, const NiPoint2& a_rhs)
{
    return a_lhs.x == a_rhs.x && a_lhs.y == a_rhs.y;
}

// The 3D view of the item shown by the inventory; it takes the input events itself and can be turned.
class Inventory3DManager : public BSInputEventUser
{
public:
    void HandleEvent(const ThumbstickEvent* apEvent);   // 0x20, src: PC_PDB_2019 0x14128b8b0
    void RotateModel(const NiPoint2& a_rotate);   // src: PC_PDB_2019 0x14128bf60

    bool unk08;                        // 0x008
    unsigned char unk09;               // 0x009
    unsigned char unk0A;               // 0x00A
    unsigned char unk0B;               // 0x00B
    unsigned char unk0C;               // 0x00C
    unsigned char unk0D;               // 0x00D
    unsigned char unk0E;               // 0x00E
    unsigned char unk0F;               // 0x00F
    unsigned char unk10;               // 0x010
    unsigned char unk11;               // 0x011
    unsigned char unk12;               // 0x012
    unsigned char unk13;               // 0x013
    float unk14;                       // 0x014
    float unk18;                       // 0x018
    float unk1C;                       // 0x01C
    float unk20;                       // 0x020
    void* unk28;                       // 0x028
    void* unk30;                       // 0x030
    void* unk38;                       // 0x038
    void* unk40;                       // 0x040
    void* unk48;                       // 0x048
    void* unk50;                       // 0x050
    void* unk58;                       // 0x058
    void* unk60;                       // 0x060
    void* unk68;                       // 0x068
    void* unk70;                       // 0x070
    void* unk78;                       // 0x078
    void* unk80;                       // 0x080
    void* unk88;                       // 0x088
    void* unk90;                       // 0x090
    void* unk98;                       // 0x098
    NiPoint2 lastStick;                // 0x0A0
};

extern unsigned int DAT_145a67128;      // guard of RightStickStr
extern BSFixedString DAT_145a67120;     // RightStickStr
extern void FUN_142bcbb80();            // exit-time destructor of RightStickStr
extern NiPoint2 DAT_145c08fd8;          // the position of a thumbstick at rest
extern SettingT<INISettingCollection> fInventory3DItemRotSpeed;   // src: PC_PDB_2019 0x143807d30
extern float DAT_145b5b6d4;             // seconds of the last frame

// src: PC_PDB_2019 0x14128b8b0
void Inventory3DManager::HandleEvent(const ThumbstickEvent* apEvent)
{
    // Q14: initialisation of the local static RightStickStr, written out.
    unsigned int flags = DAT_145a67128;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145a67128 = flags;
        new (&DAT_145a67120) BSFixedString("RightStick");
        atexit(FUN_142bcbb80);
    }

    if (apEvent->GetUserEvent()->pData == DAT_145a67120.pData)
    {
        NiPoint2 stick(apEvent->fX, apEvent->fY);
        if (!(stick == DAT_145c08fd8) && lastStick == DAT_145c08fd8)
            unk10 |= 8;
        if (!(lastStick == DAT_145c08fd8) && stick == DAT_145c08fd8)
            unk10 &= ~8;
        lastStick = stick;

        // The stick turns the model around the axis it is deflected from, the faster the farther it is pushed.
        const float fSpeed = fInventory3DItemRotSpeed.uValue.f * DAT_145b5b6d4;
        const bool bX = fabs(apEvent->fX) > fabs(apEvent->fY);
        const float fRotateX = bX ? -(apEvent->fX * fSpeed) : 0.0f;
        const float fRotateY = bX ? 0.0f : -(apEvent->fY * fSpeed);
        RotateModel(NiPoint2(fRotateX, fRotateY));
        const_cast<ThumbstickEvent*>(apEvent)->unk24 = 2;
    }
}
}   // namespace f4m_14128b8b0

// @f4 0x14128bb50
namespace f4m_14128bb50 {
class BSFixedString
{
public:
    BSFixedString(const char* text);

    const char* data;
};

extern BSFixedString DAT_145a69000;
extern unsigned int DAT_145a69008;
void FUN_142bd12d0();

class ButtonEvent
{
public:
    virtual ~ButtonEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    enum EventType { Button = 1 };
    enum Handling { Consumed = 2 };

    EventType eventType;
    unsigned char eventData[0x18];
    mutable Handling handling;
    unsigned char idEventData[0x10];
    float fValue;
    float fHeldDownSecs;
};

class Inventory3DManager
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

private:
    unsigned char managerData[0x131];
    bool bMouseRotation;
};

// src: PC_PDB_2019 0x14128bb50
void Inventory3DManager::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->eventType == ButtonEvent::Button) {
        const unsigned int initialized = DAT_145a69008;
        if (!(initialized & 1)) {
            DAT_145a69008 = initialized | 1;
            new (&DAT_145a69000) BSFixedString("Click");
            atexit(FUN_142bd12d0);
        }

        if (DAT_145a69000.data == apEvent->QUserEvent().data &&
            apEvent->handling != ButtonEvent::Consumed) {
            if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f) {
                bMouseRotation = true;
                apEvent->handling = ButtonEvent::Consumed;
            }
            if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f) {
                bMouseRotation = false;
                apEvent->handling = ButtonEvent::Consumed;
            }
        }
    }
}
}   // namespace f4m_14128bb50
