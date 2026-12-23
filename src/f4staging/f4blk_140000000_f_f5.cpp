// src/f4staging/f4blk_140000000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14000f4c0
namespace f4m_14000f4c0 {
// BGSProcedureHeadtrack::Process  // src: PC_PDB_2019 0x14000f4c0


class AIProcess;
class Actor;
class BGSPackageDataList;
class HandleManager;
class TESObjectREFR;
class TESQuest;

// The process levels.  src: PDB 1.10.155 (enum PROCESS_TYPE)
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float GetZAngleFromVector() const;

    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& arPoint) const { return NiPoint3A(_mm_sub_ps(*this, arPoint)); }
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        // The low ten bits count the references; the bits from 11 up hold the object's handle entry index.
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A handle: an entry index in the low bits, the entry's age above it.
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // In use: the bit above the index and age bits.
        unsigned int IsInUse() const { return iHandleEntryBits & (1 << 26); }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class TESObjectREFR;

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[0x200000];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(const BSPointerHandle<T>& aHandle);
    // The header's body: the game keeps it out of line, and this unit's code shows it saw the body.
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiIndex = aHandle.QIndex();
            const unsigned int uiAge = aHandle.QAge();
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& entry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(entry.spPointer.m_pObject);
            if (!entry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& handle) { Interface::GetSmartPointer(handle, *this); }
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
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
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

    uint8_t unknown008[0x18];
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
    uint8_t unknown028[0x8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    uint8_t unknown030[0x90];
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};

template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abVal, T uMask)
    {
        if (abVal)
            Flags |= uMask;
        else
            Flags &= ~uMask;
    }

    T Flags;
};

class Actor : public TESObjectREFR
{
public:
    enum BOOL_FLAGS
    {
        BOOL_SCENE_HEADTRACK_ROTATION = 0x16
    };

    virtual void unknown630();
    virtual float GetHeading() const;

    PROCESS_TYPE FUN_140db8920() const;   // Actor::GetProcessLevel (src: PDB 1.10.155)
    bool FUN_140daf800() const;           // Actor::IsPathing (src: PDB 1.10.155)
    const NiPoint3& GetLocationOnActor() const;
    bool RequestRotate(NiPoint3 aTargetPoint, float afAngleTolerance);

    void SetSceneRotationHeadTrack(bool abVal) { m_uFlags.SetBit(abVal, 1 << BOOL_SCENE_HEADTRACK_ROTATION); }

    uint8_t unknown110[0x1C0];
    NiTFlags<unsigned int, Actor> m_uFlags;
    uint8_t unknown2d4[0x2C];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x188];
};

class AIProcess
{
public:
    void SetProcedureHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);
};

namespace BSRandom
{
    float Float(float aMin, float aMax);
}

extern float DAT_145ac7a08;          // AITimer::fTimer (src: PDB 1.10.155)
extern const float DAT_1436cb5c0;    // TWOPI (src: PDB 1.10.155)
extern const float DAT_1436cb5c4;    // DEG_TO_RAD (src: PDB 1.10.155)
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

class AITimeStamp
{
public:
    float RemainingTime() const { return fTimeStamp - DAT_145ac7a08; }
    float SetRemainingTime(float afTime)
    {
        fTimeStamp = afTime + DAT_145ac7a08;
        return fTimeStamp;
    }

    float fTimeStamp;
};

class AITargetContext
{
public:
    AITargetContext(TESObjectREFR& arUser, const TESQuest* apQuest) : rUser(arUser), pQuest(apQuest) {}

    TESObjectREFR& rUser;
    const TESQuest* pQuest;
};

class IPackageData
{
public:
    virtual ~IPackageData();
};

template <class Interface>
class BGSNamedPackageData : public Interface
{
public:
    static const unsigned __int64 uiUserFlagC = 2;

    bool QUserFlag() const { return (NameAndFlags & uiUserFlagC) != 0; }

    unsigned __int64 NameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData>
{
public:
    bool QData() const { return QUserFlag(); }
};

class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData>
{
public:
    float Data;
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

class IAITarget : public IPackageDataAIWorldLocationHandle
{
public:
    virtual BSPointerHandle<TESObjectREFR> GetRefOrContainer(AITargetContext& arContext) const = 0;
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual bool GetHasFurtherTargets() const = 0;
    virtual void AdvanceToNextTarget() = 0;
};

class BGSProcessParams
{
public:
    Actor& rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList& PackageData;
    uint8_t unknown018[0x20];
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Interface>
class BGSTypedItem : public Interface
{
};

class BGSProcedureHeadtrackExecState : public BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>
{
public:
    AITimeStamp TimeToPickNewTarget;
    bool bInitialized;
};

class BGSProcessContext
{
public:
    Actor& QActor() const { return rParams.rProcessingActor; }
    TESQuest* QQuest() const { return rParams.pQuest; }
    BGSPackageDataList& QPackageData() { return rParams.PackageData; }
    IProcedureTreeExecState& QExecState() const { return rExecState; }
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class IProcedure
{
public:
    virtual ~IProcedure();
};

class BGSProcedureBase : public IProcedure
{
public:
    class ParameterArray
    {
    public:
        // BGSProcedureBase::ParameterArray::GetParam (src: PDB 1.10.155)
        IPackageData* FUN_1406c09e0(unsigned int aiIndex, BGSPackageDataList& aPackageDataList) const;

        uint8_t unknown000[0x20];
    };

    virtual void Process(BGSProcessContext& arContext) const = 0;

    ParameterArray Parameters;
    unsigned int uiFlags;
    void* pFlagOverrides;
};

class BGSProcedureHeadtrack : public BGSProcedureBase
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

void BGSProcedureHeadtrack::Process(BGSProcessContext& arContext) const
{
    Actor& actor = arContext.QActor();
    BGSProcedureHeadtrackExecState& execState = static_cast<BGSProcedureHeadtrackExecState&>(arContext.QExecState());
    AIProcess* process = actor.pCurrentProcess;
    if (!process)
        return;
    const PROCESS_TYPE level = actor.FUN_140db8920();
    if (level != PROCESS_TYPE_HIGH && level != PROCESS_TYPE_MIDDLE_HIGH)
        return;

    IAITarget* target = static_cast<IAITarget*>(Parameters.FUN_1406c09e0(0, arContext.QPackageData()));
    if (!target)
        return;

    const bool bInitialized = execState.bInitialized;
    execState.bInitialized = true;
    const float fRemainingTime = execState.TimeToPickNewTarget.RemainingTime();
    AITargetContext targContext(actor, arContext.QQuest());
    if (fRemainingTime <= 0.0f)
    {
        const BGSPackageDataFloat* minTime = static_cast<const BGSPackageDataFloat*>(Parameters.FUN_1406c09e0(2, arContext.QPackageData()));
        float fMinTime = minTime ? minTime->Data : 0.0f;
        if (fMinTime < 0.0f)
            fMinTime = 0.0f;
        const BGSPackageDataFloat* maxTime = static_cast<const BGSPackageDataFloat*>(Parameters.FUN_1406c09e0(3, arContext.QPackageData()));
        float fMaxTime = maxTime ? maxTime->Data : 0.0f;
        if (fMaxTime < 0.0f)
            fMaxTime = 0.0f;
        if (fMinTime > 0.0f || fMaxTime > 0.0f)
        {
            execState.TimeToPickNewTarget.SetRemainingTime(BSRandom::Float(fMinTime, fMaxTime));
            if (bInitialized)
            {
                do
                {
                    target->AdvanceToNextTarget();
                } while (!BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(target->GetRefOrContainer(targContext))
                         && target->GetHasFurtherTargets());
            }
        }
    }

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(target->GetRefOrContainer(targContext));
    if (sptarget)
    {
        process->SetProcedureHeadTrackTarget(&actor, sptarget);
        const BGSPackageDataBool* rotate = static_cast<const BGSPackageDataBool*>(Parameters.FUN_1406c09e0(4, arContext.QPackageData()));
        const bool bRotate = rotate ? rotate->QData() : false;
        const BGSPackageDataBool* sceneRotation = static_cast<const BGSPackageDataBool*>(Parameters.FUN_1406c09e0(1, arContext.QPackageData()));
        const bool bSceneRotation = sceneRotation ? sceneRotation->QData() : false;
        if (bRotate)
        {
            if (!actor.FUN_140daf800())
            {
                const float fTolerance = fDefaultAngleTolerance.uValue.f * DAT_1436cb5c4;
                NiPoint3 toTarget = sptarget->data.Location - actor.GetLocationOnActor();
                float fAngle = toTarget.GetZAngleFromVector() - actor.GetHeading();
                if (fAngle != 0.0f)
                {
                    if (fAngle < 0.0f)
                    {
                        if (fAngle > -3.14159265f)
                            fAngle = -fAngle;
                        else
                            fAngle += DAT_1436cb5c0;
                    }
                    else if (fAngle > 3.14159265f)
                    {
                        fAngle = DAT_1436cb5c0 - fAngle;
                    }
                }
                if (fabs(fAngle) < fTolerance)
                    arContext.SetNodeSucceeded();
                else
                    actor.RequestRotate(sptarget->data.Location, fTolerance);
            }
        }
        else if (bSceneRotation)
        {
            actor.SetSceneRotationHeadTrack(true);
        }
    }
    else
    {
        arContext.SetNodeSucceeded();
    }
}
}   // namespace f4m_14000f4c0
