// src/f4staging/f4blk_1409e0000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1409e7fc0
namespace f4m_1409e7fc0 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

extern uint32_t DAT_145a5fa28;
extern BSFixedString DAT_145a5fa20;
void FUN_142bc6fe0();

namespace UserEvents {
const BSFixedString& QLShoulder();
const BSFixedString& QLTrigger();
const BSFixedString& QRTrigger();
const BSFixedString& QRotateLeft();
const BSFixedString& QRotateRight();
}

class BSHandleRefObject : public NiRefObject {
public:
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(uiCount & 0x3FF))
            DeleteThis();
        return uiCount;
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vfunc74();
    virtual void vfunc75();
    virtual void vfunc76();
    virtual void vfunc77();
    virtual void vfunc78();
    virtual void vfunc79();
    virtual void Update3DPosition(bool abWarp);

    void SetAngleOnReferenceZ(float afAngle);

    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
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
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    float fAngleX;
    float fAngleY;
    float fAngleZ;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int SIZE, int AGE>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    Handle Handle_;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_145a5f970;
extern TESObjectREFR* DAT_145aa4388;

class BGSAction;
class TESIdleForm;

BGSAction* FUN_140802dd0();

class ActionInput {
public:
    enum ACTIONPRIORITY {
        kPriority0,
        kPriority1,
        kPriority2
    };

    struct Data {
        Data() : fData(0.0f) {}

        float fData;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

public:
    void* spRef;
    void* spTarget;
    BGSAction* pAction;
    uint32_t ePriority;
    Data ActionData;
};

class BGSActionDataStrings {
public:
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
};

// Q14: the two event strings sit in a second base so that they are constructed before this class's vtable store, as in
// the game's code (the PDB lists them as plain members of BGSActionData)
class BGSActionData : public ActionInput, public BGSActionDataStrings {
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTarget, aData), eResult(0), pAnimObjIdle(0), pSequencer(0), uiFlags(0)
    {
    }
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    int32_t eResult;
    TESIdleForm* pAnimObjIdle;
    TESIdleForm* pSequencer;
    uint32_t uiFlags;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget = 0, Data aData = Data())
        : BGSActionData(aePriority, apRef, apAction, apTarget, aData), uiUnk58(0)
    {
    }
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    uint32_t uiUnk58;
};

class InputEvent {
public:
    virtual ~InputEvent();

    int32_t eInputDevice;
    int32_t iDeviceID;
    InputEvent* pNext;
    uint32_t uiTimeCode;
    int32_t eHandled;
    void* unk20;
};

class IDEvent : public InputEvent {
public:
    const BSFixedString& QUserEvent() const { return strUserEvent; }

    BSFixedString strUserEvent;
    int32_t iIDCode;
};

class ButtonEvent : public IDEvent {
public:
    float fValue;
    float fHeldDownSecs;
};

class BSInputEventSingleUser {
public:
    virtual ~BSInputEventSingleUser();
    virtual void HandleEvent(const ButtonEvent* apEvent);

    void* unk08;
    void* unk10;
    void* unk18;
};

namespace BuildABot {
class InputHandler : public BSInputEventSingleUser {
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    float fTimeDelta;
    bool bMouseRotation;
};
}

// src: PC_PDB_2019 0x1409e7fc0
void BuildABot::InputHandler::HandleEvent(const ButtonEvent* apEvent)
{
    // Q14: the handle lookup writes into this function-scope slot; see the note at the lookup below
    TESObjectREFR* pRobot;
    if (apEvent->fValue != 0.0f || apEvent->fHeldDownSecs < 0.0f) {
        // Q14: the function-local static LTriggerStr written out by hand, because the shared symbol map has no names
        // for it or its guard yet
        if (!(DAT_145a5fa28 & 1)) {
            DAT_145a5fa28 |= 1;
            new (&DAT_145a5fa20) BSFixedString("LTrigger");
            atexit(FUN_142bc6fe0);
        }
        if (apEvent->QUserEvent() == DAT_145a5fa20 || apEvent->QUserEvent() == UserEvents::QRTrigger() ||
            apEvent->QUserEvent() == UserEvents::QRotateLeft() || apEvent->QUserEvent() == UserEvents::QRotateRight()) {
            NiPointer<TESObjectREFR> sprobot;
            // Q14: the original keeps the looked-up pointer in a stack slot of its own (not shared with the action data
            // temporary of the other branch) and then holds it in a register; a smart pointer filled in directly, or a
            // temporary returned by an inline accessor, does not compile to that, so the lookup goes through a raw
            // pointer declared at function scope
            pRobot = 0;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_145a5f970, *reinterpret_cast<NiPointer<TESObjectREFR>*>(&pRobot));
            sprobot.m_pObject = pRobot;
            if (sprobot) {
                float fRotation;
                if (apEvent->QUserEvent() == UserEvents::QLTrigger() || apEvent->QUserEvent() == UserEvents::QRotateLeft())
                    fRotation = apEvent->fValue;
                else
                    fRotation = apEvent->fValue * -1.0f;
                sprobot->SetAngleOnReferenceZ(sprobot->fAngleZ + fRotation * 0.1f);
                sprobot->Update3DPosition(true);
            }
        } else if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f && apEvent->QUserEvent() == UserEvents::QLShoulder()) {
            TESObjectREFR* pPlayer = DAT_145aa4388;
            TESActionData switchCamera(ActionInput::kPriority2, pPlayer, FUN_140802dd0());
            switchCamera.DoIt();
        }
    }
}
}   // namespace f4m_1409e7fc0
