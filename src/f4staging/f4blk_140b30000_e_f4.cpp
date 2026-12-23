// src/f4staging/f4blk_140b30000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "Setting.h"

// @f4 0x140b3eb60
namespace f4m_140b3eb60 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetMember(void* apData, const char* apName, Value* apValue, bool abIsDisplayObject) const;
        void ObjectRelease(Value* apValue, void* apData);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs,
                    bool abIsDisplayObject);
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_Number = 5,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion
    {
        double NValue;
        unsigned long UIValue;
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        const bool bManaged = (Type & VTC_ManagedBit) != 0;
        if (bManaged)
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

public:
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

namespace InterfaceStrings
{
    const BSFixedString& QMessageBoxMenu();
}

enum INPUT_DEVICE : int;
enum INPUT_EVENT_TYPE : int;

class InputEvent
{
public:
    enum HANDLED_RESULT : int;

    virtual ~InputEvent();

    INPUT_DEVICE eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    mutable HANDLED_RESULT eHandled;
};

class IDEvent : public InputEvent
{
public:
    BSFixedString kUnknown28;  // meaning unknown
    unsigned int uiUnknown30;  // meaning unknown
};

class ThumbstickEvent : public IDEvent
{
public:
    float fXValue;
    float fYValue;
};

class DeviceConnectEvent;
class KinectEvent;

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void OnKinectEvent(const KinectEvent* apEvent);
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* apEvent);
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    bool bUnknown08;  // meaning unknown
};

namespace Scaleform
{
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    unsigned long uiUnknown08;  // meaning unknown
};
}

class SWFToCodeFunctionHandler : public Scaleform::RefCountVImpl
{
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
protected:
    Scaleform::GFx::Value MenuObj;
};

class GameMenuBase : public IMenu
{
};

class LooksMenu : public GameMenuBase
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

protected:
    void ComputeWeightPoint(const NiPoint2& arLoc);
    void MoveAroundBody(float afAmount);
    void MoveHead(float afX, float afY);
    void MoveSculptCursor(float afX, float afY);
};

class BGSChargenUtils
{
public:
    const NiPoint3& GetWeight() const;
    static bool ConvertWeightToTriangleCoord(NiPoint2& arCoord, const NiPoint3& arWeight);
    static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2& arCoord);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
};

extern UI* DAT_1458d0898;  // pinstanceS
extern SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale;
extern SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale;
extern float DAT_145b5b6d0;
extern const float DAT_145a674f8;   // DEG_60
extern unsigned int DAT_145a67440;
extern BGSChargenUtils* DAT_145a67420[];
extern TESObjectREFR* DAT_145a67400;
extern TESObjectREFR* DAT_145a67408;
extern BSFixedString DAT_1458d5028;
extern const float DAT_14377e3f0;  // movementScale
extern float DAT_14377e19c;
extern float DAT_14377e198;
extern SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G;

// src: PC_PDB_2019 0x140b3eb60
void LooksMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    using Scaleform::GFx::Value;

    UI* pUI = DAT_1458d0898;
    if (pUI->GetMenuOpen(InterfaceStrings::QMessageBoxMenu()))
        return;

    Value shouldMoveCursor;
    MenuObj.pObjectInterface->Invoke(MenuObj.mValue.pData, &shouldMoveCursor, "ShouldMoveCursor", 0, 0,
                                    (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);
    Value mode;
    MenuObj.pObjectInterface->GetMember(MenuObj.mValue.pData, "menuMode", &mode,
                                       (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);

    // The right stick turns the head or body.
    if (apEvent->uiUnknown30 == 12 && mode.mValue.UIValue != 2)
    {
        apEvent->eHandled = static_cast<InputEvent::HANDLED_RESULT>(2);
        MoveHead(apEvent->fXValue * apEvent->fXValue * apEvent->fXValue
                     * fLooksMenuHeadTrackYawScale.uValue.f * DAT_145b5b6d0,
                 apEvent->fYValue * apEvent->fYValue * apEvent->fYValue
                     * fLooksMenuHeadTrackPitchScale.uValue.f * DAT_145b5b6d0);
    }
    else if (apEvent->uiUnknown30 == 12 && mode.mValue.UIValue == 2)
    {
        const float fAngle = DAT_145a674f8;
        apEvent->eHandled = static_cast<InputEvent::HANDLED_RESULT>(2);
        MoveAroundBody(fAngle * apEvent->fXValue * DAT_145b5b6d0);
    }
    else if (apEvent->uiUnknown30 == 11 && mode.mValue.UIValue == 2)
    {
        apEvent->eHandled = static_cast<InputEvent::HANDLED_RESULT>(2);
        NiPoint2 currLoc;
        BGSChargenUtils::ConvertWeightToTriangleCoord(currLoc, DAT_145a67420[DAT_145a67440]->GetWeight());
        currLoc.x += DAT_145b5b6d0 * apEvent->fXValue * DAT_14377e3f0;
        currLoc.y -= DAT_145b5b6d0 * apEvent->fYValue * DAT_14377e3f0;
        float fOffset = BGSChargenUtils::GetBodyMorphOffsetFromTriangleCoord(currLoc);
        // Form type 0x41 is an actor reference.
        // Q14: the actor test written in each branch (an actor cast per chargen target); selecting the target first
        // and testing once gives a cmov where the game branches.
        TESObjectREFR* pActor;
        if (DAT_145a67440 == 0)
            pActor = DAT_145a67400->cFormType == 0x41 ? DAT_145a67400 : 0;
        else
            pActor = DAT_145a67408->cFormType == 0x41 ? DAT_145a67408 : 0;
        pActor->SetGraphVariable(DAT_1458d5028, fOffset);
        ComputeWeightPoint(currLoc);
    }
    else if (shouldMoveCursor.mValue.BValue)
    {
        MoveSculptCursor(DAT_145b5b6d0 * apEvent->fXValue * fGamepadCursorSpeedLooksMenu_G.uValue.f + DAT_14377e198,
                         DAT_14377e19c - DAT_145b5b6d0 * apEvent->fYValue * fGamepadCursorSpeedLooksMenu_G.uValue.f);
    }
    else
    {
        Value sculpting;
        MenuObj.pObjectInterface->GetMember(MenuObj.mValue.pData, "sculpting", &sculpting,
                                       (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);
        if (sculpting.mValue.BValue)
        {
            float fX = apEvent->fXValue;
            float fY = apEvent->fYValue;
            Value args[2];
            args[0].mValue.NValue = fX >= 0.0f ? fX * fX : -(fX * fX);
            args[0].Type = Value::VT_Number;
            args[1].mValue.NValue = fY >= 0.0f ? -(fY * fY) : fY * fY;
            args[1].Type = Value::VT_Number;
            MenuObj.pObjectInterface->Invoke(MenuObj.mValue.pData, 0, "SculptModeLStickMouse", args, 2,
                                         (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);
        }
    }
}
}   // namespace f4m_140b3eb60
