// src/f4staging/f4blk_140d70000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140d73430
namespace f4m_140d73430 {
// src: PC_PDB_2019 0x140d73430 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)


// Private stand-ins until include/ has the types.

// NI_PI (src: PDB 1.10.155), a header constant of each unit
const float NI_PI = 3.1415926535897932f;

// TWOPI and RAD_TO_DEG (src: PDB 1.10.155), header constants of the unit, which the shared map does not name
extern const float DAT_1437925d0;
extern const float DAT_1437925d4;

// src: PDB 1.10.155 (members, the copy constructor it declares, GetUnclampedZAngleFromVector)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (member)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, ToEulerAnglesZXY and its parameters)
class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

// src: PDB 1.10.155 (member, GetWorldTranslate, GetWorldRotate)
class NiAVObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return m_kWorld.m_Rotate; }

    uint8_t unknown000[0x70];
    NiTransform m_kWorld;  // 70
};

// src: PDB 1.10.155 (GetHeadNode, GetLookAt)
class AIProcess
{
public:
    NiAVObject* FUN_140e78520();      // AIProcess::GetHeadNode (src: PDB 1.10.155)
    bool FUN_140e3c5b0() const;       // AIProcess::GetLookAt (src: PDB 1.10.155)
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (the virtual destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base, virtual slots 1-4, QClassType)
class IMovementQueryDeltas : public IMovementInterface
{
public:
    virtual float GetMovementSpeed() const = 0;
    virtual const NiPoint3& GetMovementDirection() const = 0;
    virtual const NiPoint3& GetRotationSpeed() const = 0;
    virtual void GetPredictedLocation(NiPoint3&) const = 0;

    // IMovementQueryDeltas::TypeString (src: PDB 1.10.155), the name the interface is registered under, which the
    // shared map does not name: read through its placeholder
    static const BSFixedString& QClassType();
};

extern const BSFixedString DAT_146594b18;

inline const BSFixedString& IMovementQueryDeltas::QClassType()
{
    return DAT_146594b18;
}

// src: PDB 1.10.155 (virtual slots 0-4)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

// src: PDB 1.10.155 (base, the overrides of slots 1-4, the GetInterface member template): an interface is looked up
// by the name its class registers it under
class MovementControllerAI : public IMovementControllerRegisterInterface
{
public:
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void UnregisterInterface(const BSFixedString&);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (base)
class MovementControllerNPC : public MovementControllerAI
{
};

// src: PDB 1.10.155 (member)
struct RACE_DATA
{
    uint8_t unknown000[0x20];
    int iFlags;  // 20
    uint8_t unknown024[0xDC];
};

// src: PDB 1.10.155 (member, QUsesHeadTrackAnims): bit 15 of the race's flags, which the game's copy of the
// accessor (0x1408a9890) tests
class TESRace
{
public:
    bool QUsesHeadTrackAnims() const { return (Data.iFlags & 0x8000) != 0; }

    uint8_t unknown000[0x180];
    RACE_DATA Data;  // 180
};

// FixedStrings::strLookAtOutOfRange (src: PDB 1.10.155), which the shared map does not name
extern const BSFixedString DAT_1458d5218;

// src: PDB 1.10.155 (the destructor in slot 0, GetGraphVariableImpl in slot 21, GetGraphVariable); the other slots
// by their offset
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual bool GetGraphVariableImpl(const BSFixedString& name, bool& value) const;

    bool GetGraphVariable(const BSFixedString& name, bool& value) const { return GetGraphVariableImpl(name, value); }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base)
class BSHandleRefObject : public NiRefObject
{
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    class Event;
}

// src: PDB 1.10.155 (the virtual destructor)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    uint8_t unknown050[0x70];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};

// src: PDB 1.10.155 (base, members, GetRace, CalculateIsFacingActor)
class Actor : public TESObjectREFR
{
public:
    TESRace* GetRace() const { return pRace; }

    bool CalculateIsFacingActor(TESObjectREFR* apTarget) const;

    uint8_t unknown110[0x1F0];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x10];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;  // 318
    uint8_t unknown320[0xF8];
    TESRace* pRace;  // 418
};

// src: f4decomp symbol map (the game settings this function reads)
extern SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue;
extern SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue;

// Whether the actor's head faces the target closely enough to start a scene's dialogue: the heading from the head to
// the target against the head's own heading, within the game setting's angle (a wider one while the actor moves at
// speed); outside it, the actor still counts as facing unless its head tracking reports the look-at out of range.
bool Actor::CalculateIsFacingActor(TESObjectREFR* apTarget) const
{
    bool bfacing = true;
    NiAVObject* pheadNode = pCurrentProcess ? pCurrentProcess->FUN_140e78520() : 0;
    if (pheadNode)
    {
        float fangleX = 0.0f;
        float fangleY = 0.0f;
        float fangleZ = 0.0f;
        NiPoint3 vec = apTarget->data.Location - pheadNode->GetWorldTranslate();
        pheadNode->GetWorldRotate().ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
        // the angle between the heading to the target and the head's own heading, folded into 0..pi
        float fangle = vec.GetUnclampedZAngleFromVector() - fangleZ;
        if (fangle != 0.0f)
        {
            if (fangle < 0.0f)
            {
                if (fangle > -NI_PI)
                    fangle = -fangle;
                else
                    fangle += DAT_1437925d0;
            }
            else if (fangle > NI_PI)
            {
                fangle = DAT_1437925d0 - fangle;
            }
        }
        fangle = fabsf(fangle * DAT_1437925d4);

        float fmaxAngle = fAIMaxAngleRangeToStartSceneDialogue.uValue.f;
        bool bmoving = false;
        if (spMovementController.GetPtr())
        {
            IMovementQueryDeltas* pdeltas = spMovementController->GetInterface<IMovementQueryDeltas>();
            if (pdeltas)
                bmoving = pdeltas->GetMovementSpeed() >= 5.0f;
        }
        if (bmoving)
            fmaxAngle = fAIMaxAngleRangeMovingToStartSceneDialogue.uValue.f;
        if (fangle > fmaxAngle)
            bfacing = false;
    }

    if (!bfacing)
    {
        bool boutOfRange = false;
        if (GetRace()->QUsesHeadTrackAnims() && pCurrentProcess->FUN_140e3c5b0())
            GetGraphVariable(DAT_1458d5218, boutOfRange);
        bfacing = !boutOfRange;
    }
    return bfacing;
}
}   // namespace f4m_140d73430
