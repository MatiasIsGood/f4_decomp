// src/f4staging/f4blk_141dc0000_4_o2_mhkmaskalign-hkmasktocmpfdat142e43890.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e43890
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"

// @f4 0x141dc4350
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dc4350 {
#define HK_MASKTOCMP_F DAT_142e43890
#define HKMASKALIGN_SPECIAL_MEMBERS

// Stand-ins built from the PDB layouts; the thread-local profile scope and the
// flat controller stand-ins are the smallest forms this function needs.

extern unsigned long DAT_145b02f18;
extern float DAT_142c48d60;
extern float DAT_142c54428;
extern hkVector4f DAT_143828660;
extern char DAT_142c630d0;

template <class TMapPointer>
class NiPointer;

class BSTArrayHeapAllocator;

template <class TMapValue, class TMapAllocator>
class BSTArray;

class bhkNPCollisionObject;

// src: Havok 2014.1.0 SDK, hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    __forceinline char* getEnd()
    {
        return m_end.val();
    }

    __forceinline char* getCapacityMinus16()
    {
        return m_capacityMinus16.val();
    }

    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    __forceinline void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

static __forceinline void ProfileMarkerBegin(const char* name)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* entry = (hkMonitorStream::TimerCommand*)stream->getEnd();
        entry->m_commandAndMonitor = name;
        entry->m_time0 = (unsigned int)__rdtsc();
        stream->setEnd((char*)(entry + 1));
    }
}

static __forceinline void ProfileMarkerEnd()
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* entry = (hkMonitorStream::TimerCommand*)stream->getEnd();
        entry->m_commandAndMonitor = &DAT_142c630d0;
        unsigned int time = (unsigned int)__rdtsc();
        stream->setEnd((char*)(entry + 1));
        entry->m_time0 = time;
    }
}

class bhkCharacterController;

class hknpCharacterStateManager;

class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
    };

    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
};

class bhkCharacterState : public hknpCharacterState
{
public:
    virtual void Update(bhkCharacterController& controller) = 0;
};

class hknpCharacterStateManager
{
public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType stateType) const;
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    hknpCharacterState::hknpCharacterStateType getState() const;

    CharacterType m_characterType;                                  // 0x10
    const hknpCharacterStateManager* m_stateManager;                // 0x18
    hknpCharacterState::hknpCharacterStateType m_currentState;      // 0x20
    hknpCharacterState::hknpCharacterStateType m_previousState;     // 0x24
    hkBool m_filterEnable;                                          // 0x28
    hkReal m_maxLinearAcceleration;                                 // 0x2c
    hkReal m_maxLinearSpeed;                                        // 0x30
    hkReal m_gain;                                                  // 0x34
    hkVector4f m_previousSurfaceVelocity;                           // 0x40
    int m_numUpdatesInCurrentState;                                 // 0x50
};

class hknpCharacterSurfaceInfo
{
public:
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hkBool m_isSurfaceDynamic;                          // 0x0
    hkEnum<SupportedState, hkUint8> m_supportedState;   // 0x1
    hkReal m_surfaceDistanceExcess;                     // 0x4
    hkVector4f m_surfaceNormal;                         // 0x10
    hkVector4f m_surfaceVelocity;                       // 0x20
};

class bhkICharOrientationController
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void UpdateSupportQueryLocationsImpl(bhkCharacterController& controller) = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void UpdateSupportedImpl(bool& supported) = 0;
};

class NiAVObject;
class bhkPhysicsSystem;

class bhkNPCollisionObject
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void unknown140() = 0;
    virtual void unknown148() = 0;
    virtual void unknown150() = 0;
    virtual void unknown158() = 0;
    virtual void unknown160() = 0;
    virtual void unknown168() = 0;
    virtual void unknown170() = 0;
    virtual void unknown178() = 0;
    virtual void unknown180() = 0;

    unsigned int m_uiRefCount;          // 0x8 (NiRefObject)
    NiAVObject* m_pkSceneObject;        // 0x10 (NiCollisionObject)
    unsigned short m_uFlags;            // 0x18 (bhkNPCollisionObjectBase)
    bhkPhysicsSystem* spSystem;         // 0x20
    unsigned int uiSystemBodyIdx;       // 0x28
};

class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class hknpShape;
class DamageImpactData;

struct hkStepInfo
{
    hkPadSpu<hkReal> m_startTime;
    hkPadSpu<hkReal> m_endTime;
    hkPadSpu<hkReal> m_deltaTime;
    hkPadSpu<hkReal> m_invDeltaTime;
};

class NiExtraData
{
public:
    virtual ~NiExtraData();

    unsigned int m_uiRefCount;  // 0x8
    BSFixedString m_kName;      // 0x10
};

class BSBound : public NiExtraData
{
public:
    NiPoint3 Center;    // 0x18
    NiPoint3 Extents;   // 0x24
};

// The engine's hash map with the PDB's layout (48 bytes): empty traits, policy and allocator bases, the
// scatter-table kernel at +0x8 and its entry table at +0x28. This function does not use it.
class BSTHashMapTraits {};
class BSTScatterTableTraits {};
class BSTScatterTableDefaultHashPolicy {};
class BSTScatterTableHeapAllocator {};

class BSTScatterTableKernel : public BSTScatterTableTraits, public BSTScatterTableDefaultHashPolicy
{
public:
    unsigned int uiSize;        // 0x4
    unsigned int uiFree;        // 0x8
    unsigned int uiLastFree;    // 0xc
    void* pTerminator;          // 0x10
};

class BSTScatterTableBase : public BSTScatterTableKernel, public BSTScatterTableHeapAllocator
{
public:
    void* pTable;               // 0x20
};

class BSTHashMap : public BSTHashMapTraits, public BSTScatterTableBase
{
};

class bhkCharacterController : public bhkNPCollisionObject,
                               public BSTEventSource<bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<bhkCharacterStateChangeEvent>
{
public:
    virtual float unknown188() = 0;
    virtual void unknown190() = 0;
    virtual void GetPositionImpl(hkVector4f& position, bool a2) const = 0;
    virtual void unknown1a0() = 0;
    virtual void GetPredictedPositionImpl(hkVector4f& position, bool a2) const = 0;
    virtual void unknown1b0() = 0;
    virtual void unknown1b8() = 0;
    virtual void unknown1c0() = 0;
    virtual void GetLinearVelocityImpl(hkVector4f& velocity) const = 0;
    virtual void unknown1d0() = 0;
    virtual void unknown1d8() = 0;
    virtual void unknown1e0() = 0;
    virtual void unknown1e8() = 0;
    virtual void CheckSupportImpl() = 0;
    virtual void unknown1f8() = 0;
    virtual void unknown200() = 0;
    virtual void unknown208() = 0;
    virtual void unknown210() = 0;
    virtual void unknown218() = 0;
    virtual void unknown220() = 0;
    virtual void unknown228() = 0;
    virtual bool HasPhysicsStepSubscriptionsImpl() const = 0;

    void GetLinearVelocity(hkVector4f& velocity) const { GetLinearVelocityImpl(velocity); }

    void SetSupportBody(bhkNPCollisionObject* body);
    bool IsFlagSet(unsigned int flag) const { return (iFlags & flag) != 0; }
    void ClearFlag(unsigned int flag) { iFlags &= ~flag; }
    void MarkFlag(unsigned int flag) { iFlags |= flag; }
    void SetFlag(unsigned int flag, bool value) { if (value) iFlags |= flag; else iFlags &= ~flag; }

protected:
    void HoldCollisionObjectResources(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>* deferredReleaseColObjs);
    bool IntegrateStep(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>* deferredReleaseColObjs);

public:
    enum SHAPE_TYPES
    {
    };

    enum CHARACTER_SIZE
    {
    };

    hkVector4f ForwardVec;         // 0x140
    hkStepInfo StepInfo;           // 0x150
    hkVector4f OutVelocity;        // 0x160
    hkVector4f InitialVelocity;    // 0x170
    hkVector4f VelocityMod;        // 0x180
    hkVector4f Direction;          // 0x190
    hkVector4f RotCenter;          // 0x1a0
    hkVector4f PushDelta;          // 0x1b0
    hkVector4f FakeSupportStart;   // 0x1c0
    hkVector4f hkUp;               // 0x1d0
    hkVector4f hkSupportNorm;      // 0x1e0
    BSBound CollisionBound;        // 0x1f0
    BSBound BumperCollisionBound;  // 0x220
    NiPoint3 CachedLinearVelocity; // 0x250
    NiPoint3 RemainderDeltaWS;     // 0x25c
    bhkICharOrientationController* pOrientationCtrl; // 0x268
    hknpCharacterSurfaceInfo SurfaceInfo;            // 0x270
    hknpCharacterContext Context;                    // 0x2a0
    unsigned int iFlags;                             // 0x300
    hknpCharacterState::hknpCharacterStateType eWantState; // 0x304
    float fVelocityTime;                                   // 0x308
    float fRotMod;
    float fRotModTime;
    float fCalculatePitchTimer;
    float fAcrobatics;
    float fCenter;
    float fWaterHeight;
    float fJumpHeight;
    float fFallStartHeight;
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
    float fScale;
    float fSwimFloatHeight;
    float fActorHeight;
    float fSpeedPct;                                       // 0x34c
    unsigned int iPushCount;                               // 0x350
    SHAPE_TYPES eShapeType;                                // 0x354
    SHAPE_TYPES eSizedShapeType;                           // 0x358
    hkRefPtr<hknpShape> spShapes[2];                       // 0x360
    float fRadius;                                         // 0x370
    float fHeight;
    float fDestRadius;
    float fLODDistance;
    CHARACTER_SIZE eSize;                                  // 0x380
    unsigned int iPriority;
    int iSupportCount;
    bhkNPCollisionObject* spSupportBody;                   // 0x390
    float fBumpedForce;                                    // 0x398
    bhkNPCollisionObject* spBumpedBody;                    // 0x3a0
    bhkNPCollisionObject* spBumpedCharCollisionObject;     // 0x3a8
    BSTHashMap BumpedBodyIdExpirationM;                    // 0x3b0
    void* pUserData;                                       // 0x3e0
    BSTHashMap DamageImpacts;                              // 0x3e8
    float fMaxSlope;                                       // 0x418
    unsigned int eSupportMaterial;                         // 0x41c
    unsigned int eSupportLayer;                            // 0x420
    float fStepHeight;                                     // 0x424
    float StepHeightMod;                                   // 0x428
    float StepHeightModTimer;                              // 0x42c
    float fCastDepthC;                                     // 0x430
    unsigned int iNumCollisions;                           // 0x434
    unsigned int uiStickyCollisionGroup;                   // 0x438
    bool bAllSurfacesStopped;                              // 0x43c
    bool bStickyCollisions;
    bool bFakeSupport;
    bool bCalculatePitch;
    bool bUseBumper;                                       // 0x440
    bool bHasBumper;
    bool bInAirPreMove;
};

class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener() {}

    unsigned int m_memSizeAndRefCount;
};

// src: PC_PDB_2019 0x141dc4350
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
public:
    void BeforeWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>* apDeferredReleaseColObjs);

    hkVector4f CachedPredictedPosition; // 0x460
};

static_assert(sizeof(bhkCharacterController) == 0x450, "bhkCharacterController layout");
static_assert(sizeof(hknpCharacterContext) == 0x60, "hknpCharacterContext layout");

void bhkCharProxyController::BeforeWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>* apDeferredReleaseColObjs)
{
    if (HasPhysicsStepSubscriptionsImpl())
    {
        HoldCollisionObjectResources(apDeferredReleaseColObjs);
        CachedPredictedPosition = DAT_143828660;
        InitialVelocity = OutVelocity;
        hkVector4f& outVelocity = OutVelocity;
        GetLinearVelocity(outVelocity);
        float linearVelocityScale = 69.99125f;
        float velocityX = outVelocity.getComponent(0).getReal();
        CachedLinearVelocity.x = velocityX * linearVelocityScale;
        CachedLinearVelocity.y = outVelocity.getComponent(1).getReal() * linearVelocityScale;
        CachedLinearVelocity.z = outVelocity.getComponent(2).getReal() * linearVelocityScale;
        ClearFlag(1u << 9);
        MarkFlag(1u << 16);
        pOrientationCtrl->UpdateSupportQueryLocationsImpl(*this);
        CheckSupportImpl();
        ClearFlag(1u << 16);
        bool bsupported = (SurfaceInfo.m_supportedState == hknpCharacterSurfaceInfo::SUPPORTED) && !bAllSurfacesStopped;
        pOrientationCtrl->UpdateSupportedImpl(bsupported);
        if (IsFlagSet(1u << 13))
        {
            if (!((bsupported || IsFlagSet(1u << 9)) && !(OutVelocity(2) <= 0.0f)))
            {
                ClearFlag(1u << 13);
            }
            else
            {
                hkSimdFloat32 outLength = outVelocity.length3();
                if (outLength.getReal() > 0.0f && bsupported && IsFlagSet(1u << 9) && !(fMaxSlope > hkSupportNorm(2)))
                {
                    hkVector4f scaledOutVelocity;
                    scaledOutVelocity.setMul(outVelocity, hkSimdFloat32(DAT_142c48d60 / outLength.getReal()));
                    if (!(scaledOutVelocity.dot3(hkSupportNorm).getReal() > DAT_142c54428))
                        ClearFlag(1u << 13);
                }
            }
            bsupported = false;
        }
        SetFlag(1u << 8, bsupported);
        if (!bsupported)
            SetSupportBody(0);
        ProfileMarkerBegin("Ttupdate character state");
        const hknpCharacterStateManager* stateManager = Context.m_stateManager;
        bhkCharacterState* state = static_cast<bhkCharacterState*>(stateManager->getState(Context.getState()));
        state->Update(*this);
        ProfileMarkerEnd();
        IntegrateStep(apDeferredReleaseColObjs);
        eWantState = (hknpCharacterState::hknpCharacterStateType)11;
    }
}
}   // namespace f4m_141dc4350
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
