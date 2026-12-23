// src/f4staging/f4blk_141dc0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141dc9ab0
namespace f4m_141dc9ab0 {
extern __declspec(thread) bool DAT_146a8d539;

struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    hknpBodyId() : m_serialAndIndex(0xffffffff) {}
    hknpBodyId(uint32_t id) : m_serialAndIndex(id) {}
};

class hknpCharacterRigidBodyListener : public hkReferencedObject
{
public:
    virtual ~hknpCharacterRigidBodyListener() {}
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    uint64_t m_accessState;
    uint64_t m_lockWord;
};

class hknpBodyManager
{
public:
    void clearAllPropertiesFromBody(hknpBodyId id);

    uint64_t m_bodiesData;
    uint64_t m_bodiesSizeAndCap;
    uint64_t m_bodyProperties;
    uint64_t m_bodyPropertiesCap;
};

class bhkWorld;

struct hknpWorldBlock64
{
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
    uint64_t f4;
    uint64_t f5;
    uint64_t f6;
    uint64_t f7;
};

struct hknpWorldSubsystems
{
    hknpWorldBlock64 motionManager0;
    hknpWorldBlock64 motionManager1;
    hknpWorldBlock64 motionManager2;
    hknpWorldBlock64 motionManager3;
    hknpWorldBlock64 constraintManager0;
    hknpWorldBlock64 constraintManager1;
    hknpWorldBlock64 constraintManager2;
    hknpWorldBlock64 constraintManager3;
    hknpWorldBlock64 broadPhase0;
    hknpWorldBlock64 broadPhase1;
    hknpWorldBlock64 broadPhase2;
    hknpWorldBlock64 broadPhase3;
    hknpWorldBlock64 simulation0;
    hknpWorldBlock64 simulation1;
    hknpWorldBlock64 simulation2;
    hknpWorldBlock64 simulation3;
    hknpWorldBlock64 solver0;
    hknpWorldBlock64 solver1;
    hknpWorldBlock64 solver2;
    hknpWorldBlock64 solver3;
    hknpWorldBlock64 dispatcher0;
    hknpWorldBlock64 dispatcher1;
    hknpWorldBlock64 dispatcher2;
    hknpWorldBlock64 dispatcher3;
    hknpWorldBlock64 eventDispatcher;
    uint64_t worldFlag0;
    uint64_t worldFlag1;
    uint64_t worldFlag2;
    uint64_t worldFlag3;
};

class hknpWorld
{
public:
    uint64_t vftable;
    uint64_t refCountAndSize;
    hknpBodyManager m_bodyManager;
    hknpWorldSubsystems m_subsystems;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    uint64_t worldTail0;
    uint64_t worldTail1;
    uint64_t worldTail2;
    uint64_t worldTail3;
    uint64_t worldTail4;
    uint64_t worldTail5;
    uint64_t m_userData;

    void clearAllPropertiesFromBody(hknpBodyId id)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        m_bodyManager.clearAllPropertiesFromBody(id);
        m_threadSafetyCheck.releaseWriteAccess();
    }
};

class hknpBSWorld : public hknpWorld
{
public:
    bhkWorld* GetBhkWorld() const { return reinterpret_cast<bhkWorld*>(m_userData); }
};

extern "C" void FUN_141d6d890(hknpWorld* apWorld);
extern "C" void FUN_141d6d8b0(hknpWorld* apWorld);
extern "C" void FUN_141d6d8f0(hknpWorld* apWorld);

struct WorldReadLock
{
    enum Mode { kWrite = 0, kRead = 1, kNone = 2 };
    hknpWorld* pWorld;
    int32_t iMode;

    void Enter(hknpWorld* apWorld)
    {
        iMode = kRead;
        pWorld = apWorld;
        if (!DAT_146a8d539)
        {
            FUN_141d6d890(apWorld);
        }
        else
        {
            pWorld = 0;
            iMode = kNone;
        }
    }

    void Leave()
    {
        if (pWorld)
        {
            if (iMode == kWrite)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
};

class hknpCharacterRigidBody
{
public:
    uint64_t vftable;
    uint64_t refCountAndSize;
    uint64_t rigidBodyPtr;
    uint64_t listenerPtr;
    hknpWorld* m_world;

    void setListener(hknpCharacterRigidBodyListener* apListener);
};

struct bhkCharacterControllerState
{
    hknpWorldBlock64 state0;
    hknpWorldBlock64 state1;
    hknpWorldBlock64 state2;
    hknpWorldBlock64 state3;
    hknpWorldBlock64 state4;
    hknpWorldBlock64 state5;
    hknpWorldBlock64 state6;
    hknpWorldBlock64 state7;
    hknpWorldBlock64 state8;
    hknpWorldBlock64 state9;
    hknpWorldBlock64 state10;
    hknpWorldBlock64 state11;
    hknpWorldBlock64 state12;
    hknpWorldBlock64 state13;
    hknpWorldBlock64 state14;
    hknpWorldBlock64 state15;
    hknpWorldBlock64 state16;
    uint64_t tail0;
};

class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
    virtual void v40();
    virtual hknpBodyId GetBodyId() const;

    bhkCharacterControllerState m_state;

    hknpBodyId GetBodyIdVirtual() const { return GetBodyId(); }
};

class bhkWorld
{
public:
    uint64_t vftable;
    uint64_t refCount;
    uint64_t worldHeader0;
    uint64_t worldHeader1;
    uint64_t worldHeader2;
    uint64_t worldHeader3;
    uint64_t worldHeader4;
    uint64_t worldHeader5;
    uint64_t worldHeader6;
    uint64_t worldHeader7;
    uint64_t worldHeader8;
    uint64_t worldHeader9;
    hknpWorld* pHknpWorld;

    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arController);
};

class bhkCharacterRigidBody
{
public:
    virtual ~bhkCharacterRigidBody();
    uint64_t refCount;
    hknpCharacterRigidBody* pRigidBody;
    uint64_t rigidBodyTail;
};

class bhkCharacterPointCollector
{
public:
    virtual ~bhkCharacterPointCollector();
};

class bhkCharRigidBodyController
    : public bhkCharacterController
    , public hknpCharacterRigidBodyListener
{
public:
    bhkCharacterRigidBody CharRigidBody;
    bhkCharacterPointCollector PointCollector;

    virtual ~bhkCharRigidBodyController();
};

// src: PC_PDB_2019 0x141dc9ab0
bhkCharRigidBodyController::~bhkCharRigidBodyController()
{
    hknpCharacterRigidBody* pBody = CharRigidBody.pRigidBody;
    hknpBSWorld* pBS = static_cast<hknpBSWorld*>(pBody->m_world);
    bhkWorld* pBhkWorld = pBS ? pBS->GetBhkWorld() : 0;
    if (pBhkWorld)
    {
        pBody->setListener(0);
        hknpWorld* pWorld = pBhkWorld->pHknpWorld;
        if (pWorld)
        {
            WorldReadLock lock;
            lock.Enter(pWorld);
            pWorld->clearAllPropertiesFromBody(GetBodyIdVirtual());
            lock.Leave();
        }
        pBhkWorld->UnregisterCharacterForNextUpdate(*this);
    }
}
}   // namespace f4m_141dc9ab0
