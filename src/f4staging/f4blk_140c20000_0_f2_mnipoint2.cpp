// src/f4staging/f4blk_140c20000_0_f2_mnipoint2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "NiPointer_NiTexture.h"
#include <math.h>
#include <type_traits>

// @f4 0x140c20210
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace f4m_140c20210 {
#define NIPOINT2_SPECIAL_MEMBERS

class ButtonEvent;
class CharacterEvent;
class MouseMoveEvent;
class CursorMoveEvent;
class ThumbstickEvent;
class DeviceConnectEvent;
class KinectEvent;

// src: RTTI and reasoned event layout.
class InputEvent
{
public:
    enum HandledResult
    {
        kUnhandled,
        kContinue,
        kStop
    };

    virtual ~InputEvent();

    int device;
    int deviceID;
    int eventType;
    InputEvent* next;
    float timeCode;
    mutable HandledResult handledResult;
};

// src: PC_PDB_2019 0x140c20210 for the inheritance and mouse deltas. The ID fields are reasoned.
class IDEvent : public InputEvent
{
public:
    BSFixedString userEvent;
    int idCode;
};

class MouseMoveEvent : public IDEvent
{
public:
    int iMouseInputX;
    int iMouseInputY;
};

// src: RTTI and the input callback slots.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);
    virtual void HandleEvent(const CharacterEvent* apEvent);
    virtual void HandleEvent(const MouseMoveEvent* apEvent);
    virtual void HandleEvent(const CursorMoveEvent* apEvent);
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    virtual void HandleEvent(const DeviceConnectEvent* apEvent);
    virtual void HandleEvent(const KinectEvent* apEvent);

    bool inputEventHandlingEnabled;
};

// src: RTTI. The state after the input interface occupies the rest of the embedded manager.
class Inventory3DManager : public BSInputEventUser
{
    std::aligned_storage<0x130, 8>::type modelState;
};

// src: PC_PDB_2019 0x140c20210 for the vector type. The component names are reasoned.
template <class T>
class BSTPointDefaultOps;

template <class T, class Ops>
class BSTPoint2
{
public:
    T SqrLength() const { return x * x + y * y; }

    T x;
    T y;
};

// src: PC_PDB_2019 0x140c20210 for the member type. The handle fields are reasoned.
struct BSSoundHandle
{
    unsigned int soundID;
    unsigned int state;
};

// src: PC_PDB_2019 0x140c20210 for the controller and handle member types.
class PipboyRadioController
{
    float stationFrequency;
};

namespace InventoryInterface
{
    class Handle
    {
        unsigned int itemID;
    };
}

struct BSAnimationGraphEvent;
class BSTriShape;
class BGSNote;
class BGSTerminal;
class TESBoundObject;
class TESObjectREFR;
class BSInputDeviceManager;

// src: PC_PDB_2019 0x140c20210 for the member type. The pointer layout follows the texture specialization.
template <>
class NiPointer<BSTriShape>
{
    BSTriShape* m_pObject;
};

extern BSInputDeviceManager* DAT_145a5f668;
bool FUN_141b2bf40(BSInputDeviceManager* deviceManager); // src: PC_PDB_2019, IsGamepadConnected.

extern float DAT_143784c10;
extern float DAT_143784c28;
extern unsigned __int64 DAT_145b5b6d8;

// src: PC_PDB_2019 0x140c20210
class PipboyManager :
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSInputEventUser,
    public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual void HandleEvent(const MouseMoveEvent* apEvent);

protected:
    void SmoothInput();
    void SetInputGraphVariables();

    typedef BSTPoint2<float, BSTPointDefaultOps<float> > InputPoint;

    BSSoundHandle hPipboyHumSound;
    InputPoint InputVector;
    InputPoint NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    Inventory3DManager _3DModelManager;
    BGSNote* pHolotapeToLoad;
    BGSTerminal* pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    int eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject* pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
};

// src: PC_PDB_2019 0x140c20210
void PipboyManager::HandleEvent(const MouseMoveEvent* apEvent)
{
    static_assert(offsetof(MouseMoveEvent, iMouseInputX) == 0x38, "Mouse input layout");
    static_assert(offsetof(InputEvent, handledResult) == 0x24, "Input event layout");
    static_assert(offsetof(PipboyManager, NewInput) == 0x2C, "Pipboy input layout");
    static_assert(offsetof(PipboyManager, _3DModelManager) == 0x40, "Pipboy model layout");
    static_assert(offsetof(PipboyManager, bPipboyExamineDirtyFlag) == 0x1C5, "Pipboy examine layout");

    if (_3DModelManager.ShouldHandleEvent(apEvent))
    {
        _3DModelManager.HandleEvent(apEvent);
        return;
    }

    if (!FUN_141b2bf40(DAT_145a5f668))
    {
        NiPoint2 delta(static_cast<float>(apEvent->iMouseInputX),
                         static_cast<float>(-apEvent->iMouseInputY));
        const float scale = (static_cast<float>(DAT_145b5b6d8) * 0.001f) * DAT_143784c10;
        delta.x *= scale;
        delta.y *= scale;

        const float deltaLength = sqrtf(delta.SqrLength());
        if (deltaLength > 1.0f)
        {
            const float inverseLength = 1.0f / deltaLength;
            delta.x *= inverseLength;
            delta.y *= inverseLength;
        }

        delta.x *= DAT_143784c28;
        delta.y *= DAT_143784c28;

        const float inputLength = sqrtf(NewInput.SqrLength());
        if (inputLength > 1.0f)
        {
            const float inverseLength = 1.0f / inputLength;
            NewInput.x *= inverseLength;
            NewInput.y = inverseLength * NewInput.y;
        }

        // Q14: Calculate each squared component as its input is updated.
        NewInput.x += delta.x;
        float newInputLengthSquared = NewInput.x * NewInput.x;
        NewInput.y += delta.y;
        newInputLengthSquared += NewInput.y * NewInput.y;

        const float newInputLength = sqrtf(newInputLengthSquared);
        if (newInputLength > 1.0f)
        {
            const float inverseLength = 1.0f / newInputLength;
            NewInput.x *= inverseLength;
            NewInput.y *= inverseLength;
        }

        SmoothInput();
        SetInputGraphVariables();

        bPipboyExamineDirtyFlag = true;
        apEvent->handledResult = InputEvent::kStop;
    }
}
}   // namespace f4m_140c20210
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
