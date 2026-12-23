// src/f4staging/f4blk_140bb0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140bba210
namespace f4m_140bba210 {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VT_TypeMask = 0x8f,
        VT_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (static_cast<uint8_t>(Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion
    {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    size_t DataAux;
};

} }

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};

class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(unsigned char buttonIndex) = 0;

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    void operator delete(void* memory);
};

enum WARNING_TYPES
{
};

class MessageMenuManager
{
public:
    void Create(const char* pHeader, const char* pBody, IMessageBoxCallback* pCallback, WARNING_TYPES eWarningType,
        const char* pButton1, const char* pButton2, const char* pButton3, const char* pButton4, bool bAllowRepeat);


};

extern MessageMenuManager* DAT_1458d0ae8;

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    int RefCount;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value menuObj;
};

class GameMenuBase : public IMenu
{
};

class SPECIALMenu : public GameMenuBase
{
protected:
    void ConfirmReset();
};

namespace nsSPECIALMenu {

class ConfirmResetPointsCallback : public IMessageBoxCallback
{
public:
    ConfirmResetPointsCallback(Scaleform::GFx::Value* apMenuObj) : pMenuObj(apMenuObj) {}
    virtual ~ConfirmResetPointsCallback();
    virtual void operator()(unsigned char buttonIndex);

    Scaleform::GFx::Value* pMenuObj;
};

}

// src: PC_PDB_2019 0x140bba210
void SPECIALMenu::ConfirmReset()
{
    Scaleform::GFx::Value ret;
    menuObj.GetMember("isDirty", &ret);
    if (ret.GetBool())
    {
        DAT_1458d0ae8->Create("", "$SpecialConfirmResetPoints",
            new nsSPECIALMenu::ConfirmResetPointsCallback(&menuObj), static_cast<WARNING_TYPES>(0x1a), "$OK",
            "$Cancel", 0, 0, false);
    }
}
}   // namespace f4m_140bba210

// @f4 0x140bba330
namespace f4m_140bba330 {
class TESFullName : public BaseFormComponent // src: RTTI and named virtual functions
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    BSFixedString fullName;
};

class TESActorBaseComponents : public TESForm // src: RTTI, with the component offset recovered from the calls
{
    // The bounds and actor data, container, spell list, and AI components precede TESFullName.
    std::aligned_storage<0x100, 8>::type actorComponents;
};

class TESActorBase : public TESActorBaseComponents, public TESFullName {}; // src: RTTI
class TESNPC : public TESActorBase {}; // src: RTTI
class TESObjectREFR // src: PC_PDB_2019 0x14040bc60
{
public:
    const char* GetBaseFullName() const;
};

class Actor : public TESObjectREFR // src: PC_PDB_2019 0x140da4320
{
public:
    TESNPC* GetNPC() const;
};

namespace Scaleform { namespace GFx {
class Value // src: PC_PDB_2019 member names, inline bodies as in the other matched Scaleform users
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        bool Invoke(void*, Value*, const char*, const Value*, unsigned __int64, bool);
        void ObjectRelease(Value*, void*);
    };

    Value() : pObjectInterface(0), Type(TypeUndefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    int GetInt() const { return mValue.IValue; }
    bool GetMember(const char* name, Value* result) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, result, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, 0, 0, IsDisplayObject());
    }
protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return (Type & TypeMask) == TypeDisplayObject; }
    union ValueUnion { int IValue; void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}}

class BSInputEventUser // src: RTTI
{
public:
    virtual ~BSInputEventUser();

private:
    bool bUnknown08;
};

class BSScaleformMovie;
class BSWFToCodeFunctionHandler // src: RTTI and modding community
{
public:
    virtual ~BSWFToCodeFunctionHandler();

private:
    BSScaleformMovie* movie;
};

class IMenu : public BSWFToCodeFunctionHandler, public BSInputEventUser // src: modding community
{
protected:
    Scaleform::GFx::Value stage;
};

class GameMenuBase : public IMenu {}; // src: RTTI

class SPECIALMenu : public GameMenuBase // src: PC_PDB_2019 0x140bba330
{
protected:
    void TryAccept();
};

class IMessageBoxCallback;
enum WARNING_TYPES { WARNING_SPECIAL_MENU = 0x1a }; // src: reasoned from the validation messages
class MessageMenuManager // src: PC_PDB_2019 0x1412ad190
{
public:
    void Create(const char* title, const char* message, IMessageBoxCallback* callback,
                WARNING_TYPES type, const char* button1, const char* button2,
                const char* button3, const char* button4, bool modal);
};

namespace SPECIALMenuEvent {
struct NameChangedEvent // src: PC_PDB_2019 0x140bbb240, with fields inferred from the notification
{
    const char* name;
    bool accepted;
};
}

template <class Event>
class BSTEventSource // src: PC_PDB_2019 0x140bbb240
{
public:
    void Notify(const Event& event);
};

namespace InterfaceStrings {
const BSFixedString& QSPECIALMenu(); // src: PC_PDB_2019 0x14204c3f0
}

enum UI_MESSAGE_TYPE { kHide = 3 }; // src: modding community
class UIMessageQueue // src: PC_PDB_2019 0x14204cb90
{
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};

class TESCamera;
enum CameraStates { kDialogue = 12 }; // src: modding community
class BSIntrusiveRefCounted // src: modding community
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser // src: RTTI and modding community
{
public:
    virtual ~TESCameraState();

private:
    TESCamera* camera;

public:
    CameraStates stateID;
};

class DialogueCameraState : public TESCameraState // src: PC_PDB_2019 0x14083b340
{
public:
    void ForceBackToLastSpeaker(unsigned int speaker);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount // src: modding community
{
    static void Acquire(T* ptr) { ptr->IncRef(); }
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer // src: modding community
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther)
    {
        T* pObject = aOther.pPtr;
        pPtr = pObject;
        if (aOther.pPtr)
            RefManager<T>::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

class NiNode;
class TESCamera // src: RTTI and modding community
{
public:
    virtual ~TESCamera();

    float yawInput;
    float pitchInput;
    NiPoint3 translationInput;
    float zoomInput;
    NiNode* cameraRoot;
    BSTSmartPointer<TESCameraState> currentState;
};

class PlayerCamera : public TESCamera // src: PC_PDB_2019 0x14124e7f0
{
    bool QCameraEquals(unsigned int state) const;
    friend class SPECIALMenu;
};

extern Actor* DAT_145aa4388;
extern MessageMenuManager* DAT_1458d0ae8;
extern const char DAT_142c4bb83[];
extern const char DAT_142d1aa70[];
extern const char DAT_145a68840[];
extern const char* DAT_1437822d0;
extern UIMessageQueue* DAT_1458d0ac8;
extern PlayerCamera* DAT_1458ceb28;

// SPECIALMenuEvent::QSource; the symbol map binds this address under another name.
BSTEventSource<SPECIALMenuEvent::NameChangedEvent>& FUN_140bb86e0();

extern "C" __declspec(dllimport) size_t __cdecl strspn(const char* str, const char* charset);
extern "C" __declspec(dllimport) unsigned long __cdecl strtoul(const char* str, char** endptr, int radix);

// src: PC_PDB_2019 0x140bba330
void SPECIALMenu::TryAccept()
{
    if (DAT_145aa4388->GetNPC()->GetFullNameLength() == 0)
    {
        DAT_1458d0ae8->Create(DAT_142c4bb83, "$SpecialNameEmpty", 0, WARNING_SPECIAL_MENU, DAT_142d1aa70, 0, 0, 0, false);
        return;
    }

    if (strspn(DAT_145aa4388->GetNPC()->GetFullName(), DAT_145a68840) != DAT_145aa4388->GetNPC()->GetFullNameLength())
    {
        DAT_1458d0ae8->Create(DAT_142c4bb83, "$SpecialNameCharacter", 0, WARNING_SPECIAL_MENU, DAT_142d1aa70, 0, 0, 0, false);
        return;
    }

    Scaleform::GFx::Value ret;
    stage.GetMember("pointsRemaining", &ret);
    if (ret.GetInt() > 0)
    {
        DAT_1458d0ae8->Create(DAT_142c4bb83, "$SpecialPointsRemaining", 0, WARNING_SPECIAL_MENU, DAT_142d1aa70, 0, 0, 0, false);
    }
    else
    {
        SPECIALMenuEvent::NameChangedEvent event;
        event.name = DAT_145aa4388->GetBaseFullName();
        event.accepted = true;
        FUN_140bb86e0().Notify(event);

        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(InterfaceStrings::QSPECIALMenu(), kHide);
        stage.Invoke("onExitButtonClicked");

        if (DAT_1458ceb28->QCameraEquals(kDialogue))
        {
            BSTSmartPointer<TESCameraState> spState(DAT_1458ceb28->currentState);
            if (spState.pPtr && spState.pPtr->stateID == kDialogue)
            {
                unsigned int speaker = 0;
                if (*DAT_1437822d0)
                    speaker = strtoul(DAT_1437822d0, 0, 16);
                static_cast<DialogueCameraState*>(spState.pPtr)->ForceBackToLastSpeaker(speaker);
            }
        }
    }
}
}   // namespace f4m_140bba330
