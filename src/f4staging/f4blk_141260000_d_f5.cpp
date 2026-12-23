// src/f4staging/f4blk_141260000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x14126d730
namespace f4m_14126d730 {
namespace Scaleform {
namespace GFx {
class Value
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeNumber = 5, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs,
                    unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(TypeUndefined) {}
    Value(double v) : pObjectInterface(0), Type(TypeNumber) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    bool IsUndefined() const { return GetType() == TypeUndefined; }
    double GetNumber() const { return mValue.NValue; }
    bool Invoke(const char* methodName, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, methodName, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* methodName, Value* presult, const Value& arg)
    {
        return Invoke(methodName, presult, &arg, 1);
    }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    ValueType GetType() const { return ValueType(Type & TypeMask); }
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return GetType() == TypeDisplayObject; }
    union ValueUnion { double NValue; void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
class Movie;
}
}

// Gamebryo RGBA color.
class NiColorA
{
public:
    bool operator==(const NiColorA& c) const { return r == c.r && g == c.g && b == c.b && a == c.a; }

    float r;
    float g;
    float b;
    float a;
};

// A value that may be unset.  src: PC_PDB_2019 0x14126ee90 (BSTOptional<NiColorA>::SetValueIfDifferent)
template <class T>
class BSTOptional
{
public:
    bool SetValueIfDifferent(const T& aValue)
    {
        const bool bDifferent = !(*this == aValue);
        if (bDifferent)
        {
            if (bInitialized)
                Value = aValue;
            else
                Create(aValue);
        }
        return bDifferent;
    }

    // src: reasoned (an unset value equals nothing)
    bool operator==(const T& aValue) const { return bInitialized && aValue == Value; }

    void Create(const T& aValue)
    {
        Value = aValue;
        bInitialized = true;
    }

    T Value;              // 0x00
    bool bInitialized;    // 0x10
};

// The event the fader menu sends when its fade color changes.  src: reasoned (value type)
class FaderMenuDisplayState
{
public:
    typedef NiColorA DataType;
};

template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();

    bool SetValueIfDifferent(const typename T::DataType& aValue)
    {
        BSAutoLock<BSSpinLock> locker(Lock);
        const bool bChanged = OptionalValue.SetValueIfDifferent(aValue);
        if (bChanged)
            BroadcastEvent();
        return bChanged;
    }

    void ClearValueIfHasValue()
    {
        BSAutoLock<BSSpinLock> locker(Lock);
        if (OptionalValue.bInitialized)
        {
            OptionalValue.bInitialized = false;
            BroadcastEvent();
        }
    }

    BSTOptional<typename T::DataType> OptionalValue;   // 0x08
    BSSpinLock Lock;                                   // 0x1c
};

class GameMenuBase
{
public:
    virtual ~GameMenuBase();
    void AdvanceMovie(float afTimeDelta, unsigned int auiTime);

    unsigned __int64 uiUnknown08[3];        // 0x08
    Scaleform::GFx::Value MenuObj;          // 0x20
    Scaleform::GFx::Movie* uiMovie;         // 0x40
};

class FaderMenu : public GameMenuBase
{
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    unsigned char ucUnknown48[0xb0];                          // 0x48
    BSTValueEventSource<FaderMenuDisplayState> FaderDisplayState;   // 0xf8
    bool bFadeIsVisible;      // 0x120
    bool bFadeIsBlack;        // 0x121
    bool bFadeIsActive;       // 0x122
    bool bRemainVisible;      // 0x123
    bool bBlockPlayerInput;   // 0x124
};

extern float DAT_145b5b6d4;                          // elapsed game seconds
extern const NiColorA DAT_143848ca0;    // fade color when the fade is not black
extern const NiColorA DAT_143848cb0;    // fade color when the fade is black

// Reads a movie variable into a value (bound as Movie::GetVariableArraySize).
bool FUN_142101df0(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* path);

// src: PC_PDB_2019 0x14126d730
void FaderMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    GameMenuBase::AdvanceMovie(afTimeDelta, static_cast<unsigned int>(auiTime));

    if (bFadeIsActive)
    {
        Scaleform::GFx::Value elapsedGameSecs(DAT_145b5b6d4);
        MenuObj.Invoke("updateFade", 0, elapsedGameSecs);
    }

    if (bFadeIsVisible && uiMovie)
    {
        NiColorA fadeColor = bFadeIsBlack ? DAT_143848cb0 : DAT_143848ca0;
        Scaleform::GFx::Value fadeValue;
        FUN_142101df0(uiMovie, &fadeValue, "root1.Menu_mc.FadeValue");
        fadeColor.a = fadeValue.IsUndefined() ? 0.0f : static_cast<float>(fadeValue.GetNumber());
        FaderDisplayState.SetValueIfDifferent(fadeColor);
    }
    else
    {
        FaderDisplayState.ClearValueIfHasValue();
    }
}
}   // namespace f4m_14126d730
