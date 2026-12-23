// src/f4staging/f4blk_141290000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14129e830
namespace f4m_14129e830 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

namespace Scaleform {
namespace GFx {

// A value exchanged with the Flash movie.
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* pstring)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UInt = v;
    }
    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        double NValue;
        unsigned int UInt;
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform


// src: PC_PDB_2019 (BSSoundHandle)
class BSSoundHandle
{
public:
    bool Play();

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

namespace UIUtils
{
void PlayMenuSound(const char* apSoundName);
}

namespace Rumble
{
void ModifyContinuous(unsigned int auiMotor, float afIntensity);
}

// src: PC_PDB_2019 (IMenu)
class IMenu
{
public:
    virtual ~IMenu();

    uint8_t menuData[0x18];
    Scaleform::GFx::Value menuObj;
};

// src: PC_PDB_2019 (LockpickingMenu)
class LockpickingMenu : public IMenu
{
protected:
    void RotateLock(float afAngleDelta);
    void RotateLockModel(float afAngle);
    void RotateLockpickModel(float afAngle);
    void DamageLockpick();

    char pad040[0x148];
    float fPickAngle;
    float fLockAngle;
    float fLockDamagePickAngle;
    float fPickBreakSecs;
    BSSoundHandle hPickTensionSound;
};

// The tick count when the lock opened; zero while it is still locked.
extern unsigned __int64 DAT_145adbeb0;
// The lock angle at which the lock opens.
extern const float DAT_1438087d8;
// The rumble motors.
extern unsigned int DAT_14380872c;
extern unsigned int DAT_143808728;
// The angles at which the cylinder squeaks, and the rumble while turning.
extern const float DAT_142c6756c;
extern const float DAT_142c4b1c0;
extern const float DAT_142c5442c;

// src: PC_PDB_2019 0x14129e830
void LockpickingMenu::RotateLock(float afAngleDelta)
{
    if (!DAT_145adbeb0)
    {
        float fOldAngle = fLockAngle;
        fLockAngle = fOldAngle + afAngleDelta;
        if (fLockAngle > fLockDamagePickAngle)
            fLockAngle = fLockDamagePickAngle;
        else if (fLockAngle < 0.0f)
            fLockAngle = 0.0f;

        if (fLockAngle == DAT_1438087d8)
        {
            DAT_145adbeb0 = GetTickCount64();
            UIUtils::PlayMenuSound("UILockpickingUnlock");
            Rumble::ModifyContinuous(DAT_14380872c, 0.0f);
            Rumble::ModifyContinuous(DAT_143808728, 0.0f);
        }
        else if (fLockAngle == fLockDamagePickAngle)
        {
            if (fOldAngle != fLockAngle)
                UIUtils::PlayMenuSound("UILockpickingCylinderStop");
            hPickTensionSound.Play();
            DamageLockpick();
        }
        else
        {
            RotateLockModel(fLockAngle);
            RotateLockpickModel(fPickAngle);
        }

        if ((fLockAngle < DAT_142c6756c && fOldAngle >= DAT_142c6756c) || (fLockAngle > DAT_142c6756c && fOldAngle <= DAT_142c6756c))
            UIUtils::PlayMenuSound("UILockpickingCylinderSqueakA");
        else if ((fLockAngle < DAT_142c4b1c0 && fOldAngle >= DAT_142c4b1c0) || (fLockAngle > DAT_142c4b1c0 && fOldAngle <= DAT_142c4b1c0))
            UIUtils::PlayMenuSound("UILockpickingCylinderSqueakB");

        if (fLockAngle == 0.0f && fOldAngle > 0.0f)
            Rumble::ModifyContinuous(DAT_143808728, 0.0f);
        else if (fLockAngle > 0.0f && (fOldAngle == 0.0f || fOldAngle == DAT_1438087d8))
            Rumble::ModifyContinuous(DAT_143808728, DAT_142c5442c);

        Scaleform::GFx::Value param(fLockAngle);
        menuObj.Invoke("UpdateLockAngle", 0, &param, 1);
    }
}
}   // namespace f4m_14129e830
