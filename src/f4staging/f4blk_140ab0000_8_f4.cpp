// src/f4staging/f4blk_140ab0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <stdlib.h>

// @f4 0x140ab8390
namespace f4m_140ab8390 {
class BSFixedString
{
public:
    explicit BSFixedString(const char* apText);
    ~BSFixedString();

    const char* pData;

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }
};

namespace UserEvents
{
    const BSFixedString& QSecondaryActivate();
}

class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool IsIDEvent() const;
    virtual const BSFixedString& QUserEvent() const;
};

struct ShowRolloverParameters
{
    BSFixedString RolloverNoun;
    BSFixedString ActivateButtonText;
    BSFixedString ActivateButtonTextSecondary;
    bool ActivateButtonEnabled;
    bool SecondaryButtonEnabled;
    bool Holotape;
    bool Legendary;
    bool TaggedForSearch;
    int InputContextOverride;
};

template <class T>
class BSTOptional
{
public:
    union
    {
        double alignment;
        unsigned char AlignedBuffer[sizeof(T)];
    };
    bool hasValue;
};

class RolloverValueSource
{
public:
    virtual ~RolloverValueSource();
    BSTOptional<ShowRolloverParameters> OptionalValue;
    BSSpinLock DataLock;

    bool HasValue()
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        return OptionalValue.hasValue;
    }
};

class HUDRolloverModel
{
    uint8_t m_modelData[0x4f8];
    RolloverValueSource CurrentRolloverState;

    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
};

extern BSFixedString DAT_145a66330;
extern unsigned int DAT_145a66338;
extern "C" void FUN_142bcb0d0();

namespace UserEvents
{
    inline const BSFixedString& QSpecialActivate()
    {
        if ((DAT_145a66338 & 1) == 0)
        {
            DAT_145a66338 |= 1;
            new (&DAT_145a66330) BSFixedString("SpecialActivate");
            atexit(FUN_142bcb0d0);
        }
        return DAT_145a66330;
    }
}

// src: PC_PDB_2019 0x140ab8390
bool HUDRolloverModel::ShouldHandleEvent(const InputEvent* apEvent)
{
    return CurrentRolloverState.HasValue() &&
           (apEvent->QUserEvent() == UserEvents::QSpecialActivate() ||
            apEvent->QUserEvent() == UserEvents::QSecondaryActivate());
}
}   // namespace f4m_140ab8390

// @f4 0x140ab8c90
namespace f4m_140ab8c90 {
// src: reasoned name. HUD rollover model (Game/Interface/HUD/HUDRolloverModel.cpp): the robot being built at a
// robot workbench, looked up once through BuildABot::QBuildRobot and then kept as a handle; returns a smart pointer
// to it (null when the handle no longer resolves).

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;    // 00
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { Handle.iBits = 0; }

    Handle Handle;    // 00
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    T* m_pObject;    // 00
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BuildABot::QBuildRobot)
namespace BuildABot
{
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

// src: reasoned (an optional value: the value, then whether it is set)
template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& arValue)
    {
        if (!bHasValue)
        {
            new (&Value) T(arValue);
            bHasValue = true;
        }
        else
            Value = arValue;
        return *this;
    }

    T Value;           // 00
    bool bHasValue;    // 04
};

class HUDRolloverBuildRobotGetter
{
public:
    NiPointer<TESObjectREFR> GetRobot() const;

    BSTOptional<BSPointerHandle<TESObjectREFR> >* pRobotHandle;    // 00
};

NiPointer<TESObjectREFR> HUDRolloverBuildRobotGetter::GetRobot() const
{
    BSTOptional<BSPointerHandle<TESObjectREFR> >& rHandle = *pRobotHandle;
    if (!rHandle.bHasValue)
    {
        BSPointerHandle<TESObjectREFR> hRobot = BuildABot::QBuildRobot();
        rHandle = hRobot;
    }
    NiPointer<TESObjectREFR> spRobot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rHandle.Value, spRobot);
    return spRobot;
}
}   // namespace f4m_140ab8c90
