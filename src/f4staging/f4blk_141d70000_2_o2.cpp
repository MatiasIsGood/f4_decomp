// src/f4staging/f4blk_141d70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141d72080
namespace f4m_141d72080 {
// mov byte ptr [rip -> DAT_146542c15], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_146542c15; }

void FUN_141d72080(char v)
{
    DAT_146542c15 = v;
}
}   // namespace f4m_141d72080

// @f4 0x141d722a0
namespace f4m_141d722a0 {
// src: PC_PDB_2019 0x141d722a0
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase_141d722a0 { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase_141d722a0, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool RegisterCharProxyController(bhkCharProxyController* apController) throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController* apController) throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool RegisterCharacterForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::RegisterCharacterForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.RegisterCharRigidBodyController(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.RegisterCharProxyController(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace f4m_141d722a0

// @f4 0x141d72370
namespace f4m_141d72370 {
// src: PC_PDB_2019 0x141d72370
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase_141d72370 { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase_141d72370, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool UnregisterCharProxyController(bhkCharProxyController* apController) throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool UnregisterCharRigidBodyController(bhkCharRigidBodyController* apController) throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::UnregisterCharacterForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.UnregisterCharRigidBodyController(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.UnregisterCharProxyController(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace f4m_141d72370

// @f4 0x141d72440
namespace f4m_141d72440 {
// src: PC_PDB_2019 0x141d72440
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase_141d72440 { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase_141d72440, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool IsCharProxyControllerRegistered(bhkCharProxyController* apController) const throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool IsCharacterRegisteredForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::IsCharacterRegisteredForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.IsCharRigidBodyControllerRegistered(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.IsCharProxyControllerRegistered(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace f4m_141d72440

// @f4 0x141d725e0
namespace f4m_141d725e0 {
// FUN_141d725e0 - bhkWorld::RemovePhysicsSystem (context only)

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

struct hknpPhysicsSystem {
    void removeFromWorld();
};

struct hknpWorld {
    unsigned char reserved[0x6d8];
    BSReadWriteLock m_lock;
};

struct bhkWorld {
    unsigned char reserved[0x60];
    hknpWorld* m_world;
};

extern __declspec(thread) bool DAT_146a8d539;

void FUN_141d725e0(bhkWorld* self, hknpPhysicsSystem* system) {
    hknpWorld* world = self->m_world;
    int mode = 1;
    if (!DAT_146a8d539) {
        if (world) {
            world->m_lock.LockForWrite();
        }
    } else {
        world = 0;
        mode = 2;
    }
    hknpPhysicsSystem* sys = system;
    sys->removeFromWorld();
    if (world) {
        if (!mode) {
            world->m_lock.UnlockRead();
            return;
        }
        world->m_lock.UnlockWrite();
    }
}
}   // namespace f4m_141d725e0

// @f4 0x141d72680
namespace f4m_141d72680 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;
extern __declspec(thread) bool DAT_146a8d539;

struct Allocator
{
    virtual void Release();
    virtual void* Allocate(size_t bytes);
};

struct ThreadData
{
    void* allocatorSlots[11];
    Allocator* allocator;
};

struct WorldLock
{
    uint32_t ownerThread;
    uint32_t state;
};
struct PhysicsWorld
{
    uint8_t worldState[0x6d8];
    WorldLock lock;
};

void FUN_141b109b0(WorldLock*);
void FUN_141b10bf0(WorldLock*);
void FUN_141b10c00(WorldLock*);

struct WorldLockScope
{
    PhysicsWorld* world;
    enum Mode { kRead, kWrite, kBypass } mode;

    void Enter(PhysicsWorld* target)
    {
        world = target;
        mode = kWrite;
        if (!DAT_146a8d539)
        {
            if (world)
                FUN_141b109b0(&world->lock);
        }
        else
        {
            world = 0;
            mode = kBypass;
        }
    }

    void Leave()
    {
        if (world)
        {
            if (mode == kRead)
                FUN_141b10bf0(&world->lock);
            else
                FUN_141b10c00(&world->lock);
        }
    }
};

struct PhysicsSystemData;
struct PhysicsTransform;
struct PhysicsSystem
{
    const void* dispatch;
    uint32_t references;
    PhysicsSystemData* data;
    PhysicsWorld* world;
    struct IndexArray
    {
        uint32_t* entries;
        int32_t count;
        int32_t capacityAndFlags;
    };
    IndexArray bodies;
    IndexArray constraints;
};

PhysicsSystem* FUN_1414de1f0(void* storage, PhysicsSystemData* data, PhysicsWorld* world,
    const PhysicsTransform* transform, uint32_t collisionFilter, bool activate, uint32_t options);

struct PhysicsContext
{
    uint8_t contextState[0x60];
    PhysicsWorld* world;

    PhysicsSystem* FUN_141d72680(PhysicsSystemData* data, const PhysicsTransform* transform);
};

PhysicsSystem* PhysicsContext::FUN_141d72680(PhysicsSystemData* data, const PhysicsTransform* transform)
{
    WorldLockScope scope;
    scope.Enter(world);
    ThreadData* thread = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    void* storage = thread->allocator->Allocate(sizeof(PhysicsSystem));
    PhysicsSystem* system = storage ? FUN_1414de1f0(storage, data, world, transform, 0, false, 5) : 0;
    scope.Leave();
    return system;
}
}   // namespace f4m_141d72680

// @f4 0x141d72860
namespace f4m_141d72860 {
uint64_t FUN_141b12c80(uint32_t, uint64_t, uint64_t, uint64_t);

extern uint32_t DAT_146542bec;
extern uint64_t DAT_146542cb8;

uint64_t FUN_141d72860(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = DAT_146542bec;
    const uint64_t value2 = FUN_141b12c80(value1, arg2, arg3, arg4);
    const uint64_t value3 = DAT_146542cb8;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 8));
    return value4;
}
}   // namespace f4m_141d72860

// @f4 0x141d729e0
namespace f4m_141d729e0 {
extern "C" uint32_t DAT_146542bec;
extern "C" void** DAT_146542cb8;

extern "C" void FUN_141d729e0(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (value == p[0x170]) {
        return;
    }
    p[0x170] = value;
    uint32_t count = DAT_146542bec;
    uint32_t i = 0;
    if (count == 0) {
        return;
    }
    do {
        void* entry = DAT_146542cb8[i];
        if (entry != nullptr) {
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(entry) + 0x58) = value;
            count = DAT_146542bec;
        }
        ++i;
    } while (i < count);
}
}   // namespace f4m_141d729e0

// @f4 0x141d72a30
namespace f4m_141d72a30 {
// src: PC_PDB_2019, class and lock methods
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void LockForWrite() throw();
    void UnlockRead() throw();
    void UnlockWrite() throw();

private:
    uint32_t writerThread;
    uint32_t lockCount;
};

// src: PC_PDB_2019, solver type and method; reasoned name for the step count
struct hknpSolverInfo
{
    void setTauAndDamping(float tau, float damping) throw();

    std::aligned_storage<0xb4, 4>::type solverParameters;
    uint32_t m_numSteps;
};

// src: PC_PDB_2019, class; reasoned names for the partially reconstructed layouts
class hknpWorld : public hkReferencedObject
{
public:
    std::aligned_storage<0x320, 8>::type simulationState;
    hknpSolverInfo m_solverInfo;
    std::aligned_storage<0x2f0, 8>::type worldState;
};

class hknpBSWorld : public hknpWorld
{
public:
    BSReadWriteLock worldLock;
};

class NiObject : public NiRefObject
{
};

class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: PC_PDB_2019, array specialization and member layout
template <class T, class Allocator>
class BSTArray : private Allocator, public BSTArrayBase
{
};

class bhkWorld : public NiObject
{
protected:
    void ScaleSolverInfo();

private:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern __declspec(thread) bool DAT_146a8d539;

extern const float DAT_142c97370;
extern const float DAT_142c4b1b4;
extern const float DAT_142c48d60;
extern float DAT_146542c1c;
extern const float DAT_142c66f24;
extern const float DAT_142cc01c4;
extern const float DAT_142c5fdb0;

// src: reasoned name for the scoped physics world lock
class ScopedPhysicsWorldLock
{
public:
    enum Mode
    {
        Read,
        Write,
        Unlocked
    };

    ScopedPhysicsWorldLock(hknpBSWorld* world, Mode mode) throw() :
        world(world), mode(mode)
    {
        if (!DAT_146a8d539)
        {
            if (world)
            {
                if (mode == Read)
                    world->worldLock.LockForRead();
                else
                    world->worldLock.LockForWrite();
            }
        }
        else
        {
            this->world = nullptr;
            this->mode = Unlocked;
        }
    }

    ~ScopedPhysicsWorldLock() throw()
    {
        if (world)
        {
            if (mode == Read)
                world->worldLock.UnlockRead();
            else
                world->worldLock.UnlockWrite();
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: PC_PDB_2019 0x141d72a30
void bhkWorld::ScaleSolverInfo()
{
    hknpBSWorld* world = spWorldNP.val();
    ScopedPhysicsWorldLock lock(world, ScopedPhysicsWorldLock::Write);

    const float baseStep = DAT_142c97370;
    const float targetTime = DAT_142c4b1b4;
    const float damping = DAT_142c48d60;
    const uint32_t minSteps = 4;
    const float stepTime = baseStep / DAT_146542c1c;
    const float targetSteps = targetTime / stepTime + DAT_142c66f24;
    uint32_t numSteps = static_cast<uint32_t>(targetSteps);
    if (numSteps < minSteps)
        numSteps = minSteps;

    hknpSolverInfo& solverInfo = world->m_solverInfo;
    const float simulatedTime = static_cast<float>(numSteps) * stepTime;
    const float tau = DAT_142cc01c4 / (simulatedTime * DAT_142c5fdb0);
    solverInfo.setTauAndDamping(tau, damping);
    solverInfo.m_numSteps = numSteps;
}
}   // namespace f4m_141d72a30

// @f4 0x141d72b30
namespace f4m_141d72b30 {
struct Object;
struct Result1;
struct Result3;

struct Object
{
	char pad00[0x148];
	unsigned __int64 u148;
	unsigned __int64 u150;
	unsigned int u158;
};

struct Result1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result3
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern unsigned int DAT_145b02960;
unsigned int FUN_141dcfd90(unsigned __int64);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void FUN_1414ae9c0(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_1414ae960(unsigned __int64, unsigned int, unsigned int);

void FUN_141d72b30(Object* apThis)
{
	unsigned int r0 = FUN_141dcfd90(apThis->u148);
	unsigned int v0 = (unsigned int)r0;
	if ((int)((unsigned int)r0) > (int)apThis->u158)
	{
	unsigned __int64 v1 = apThis->u150;
	if (v1)
	{
	Result1* r1 = (Result1*)TlsGetValue(DAT_145b02960);
	FUN_1414ae9c0(r1->u58, v1);
	}
	Result3* r3 = (Result3*)TlsGetValue(DAT_145b02960);
	unsigned __int64 r4 = FUN_1414ae960(r3->u58, v0, 0x10);
	apThis->u158 = v0;
	apThis->u150 = r4;
	}
}
}   // namespace f4m_141d72b30

// @f4 0x141d72be0
namespace f4m_141d72be0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    int m80; // +0x80
    uint8_t pad84[0x4];
    int m88; // +0x88
    unsigned short m8c; // +0x8c
    uint8_t pad8e[0x2];
    unsigned int m90; // +0x90
    int m94; // +0x94
    void* m98; // +0x98
    int ma0; // +0xa0
    unsigned short ma4; // +0xa4
    uint8_t pada6[0x2];
    unsigned int ma8; // +0xa8
    int mac; // +0xac
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    uint8_t padc0[0x10];
    Object2* md0; // +0xd0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual int vf2(int);
};



void FUN_141d72be0(Object* apArg1)
{
    apArg1->m80 = 0x7f7fffee;
    (&apArg1->mb8)[0] = 0;
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m70 = _mm_setzero_ps();
    (&apArg1->m88)[0] = 0x7fffffff;
    apArg1->m90 = 0xffffffff;
    apArg1->m8c = 0xffff;
    apArg1->m94 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0x7fffffff;
    apArg1->ma8 = 0xffffffff;
    apArg1->ma4 = 0xffff;
    apArg1->mac = 0;
    apArg1->mb0 = 0;
    if (apArg1->md0 != 0)
    {
        apArg1->md0->vf2(0); return;
    }
}
}   // namespace f4m_141d72be0

// @f4 0x141d72c70
namespace f4m_141d72c70 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpAutoReadAccess
{
public:
    explicit hknpAutoReadAccess(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
    ~hknpAutoReadAccess() { check->releaseReadAccess(); }
    hknpThreadSafetyCheck* check;
};

class hknpBody { public: uint8_t data[0x90]; };

class hknpBSWorld
{
public:
    uint8_t pad00[0x20];
    hknpBody* m_bodies;                      // 0x20
    uint8_t pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_check;           // 0x690
};

class bhkPickData
{
public:
    const hknpBody* GetBody() const;

    uint8_t npCastQuery[0xa0];
    int bodyId;                              // 0xa0
    uint8_t pad[0x1c];
    hknpBSWorld* spCastWorld;          // 0xc0
};

// src: PC_PDB_2019 0x141d72c70
const hknpBody* bhkPickData::GetBody() const
{
    const hknpBody* body = 0;
    hknpBSWorld* world = spCastWorld;
    if (world) {
        int id = bodyId;
        if (id != 0x7fffffff) {
            hknpAutoReadAccess access(&world->m_check);
            body = &world->m_bodies[id];
        }
    }
    return body;
}
}   // namespace f4m_141d72c70

// @f4 0x141d72d10
namespace f4m_141d72d10 {
uint64_t FUN_141d8c5f0(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_141d72d10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xbc);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc0);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa0);
            return FUN_141d8c5f0(value2, value3, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_141d72d10

// @f4 0x141d72d40
namespace f4m_141d72d40 {
class NiAVObject;

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hknpBody
{
public:
    unsigned char pad00[0x40];
    unsigned int m_flags;
    unsigned char pad44[0x4c];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    unsigned char pad00[0x20];
    hknpBody* m_bodies;
    unsigned int m_bodiesSize;
    unsigned int m_bodiesCapacityAndFlags;
    unsigned char pad30[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

struct hknpRayCastQueryResult
{
    unsigned char pad00[0x40];
    hknpBodyId m_bodyId;
    unsigned char pad44[0x1c];
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x10];
    NiAVObject* m_pkSceneObject;

    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
};

class bhkPickData
{
public:
    unsigned char pad00[0xc0];
    const hknpBSWorld* spCastWorld;

    NiAVObject* GetNiAVObject(const hknpRayCastQueryResult& arResult) const;
};

// src: PC_PDB_2019 0x141d72d40
NiAVObject* bhkPickData::GetNiAVObject(const hknpRayCastQueryResult& arResult) const
{
    NiAVObject* pResult = 0;
    if (spCastWorld)
    {
        unsigned int bValid;
        {
            const hknpBSWorld* pWorld = spCastWorld;
            hknpBodyId bodyId = arResult.m_bodyId;
            hknpWorld::ReadGuard g(&pWorld->m_threadSafetyCheck);
            bValid = bodyId.m_serialAndIndex != 0x7fffffff
                && static_cast<unsigned int>(bodyId.m_serialAndIndex) < (pWorld->m_bodiesCapacityAndFlags & 0x3fffffff)
                && (pWorld->m_bodies[bodyId.m_serialAndIndex].m_flags & 3) != 0;
        }
        if (bValid)
        {
            const hknpBody& body = spCastWorld->getBody(arResult.m_bodyId);
            bhkNPCollisionObject* pCol = bhkNPCollisionObject::Getbhk(body);
            if (pCol)
                pResult = pCol->m_pkSceneObject;
        }
    }
    return pResult;
}
}   // namespace f4m_141d72d40

// @f4 0x141d72e40
namespace f4m_141d72e40 {
class Target_141d72e40 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void* Slot05();
};

struct Object_141d72e40 {
    char unk00[0xd0];
    Target_141d72e40* target;  // d0
    int disabled;              // d8
};

// src: reasoned; slot 5 of the target unless disabled (then null). Name unknown.
void* FUN_141d72e40(const Object_141d72e40* object)
{
    if (object->disabled == 0) {
        return object->target->Slot05();
    }
    return 0;
}
}   // namespace f4m_141d72e40

// @f4 0x141d72e60
namespace f4m_141d72e60 {
struct hknpBodyIdDiscriminant;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpCollisionQueryType {
    enum Enum : int;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkUint32 m_hitFlags;
};

struct hknpRayCastQueryResult : hknpCollisionResult {};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {};

class bhkPickData {
public:
    bool GetAllCollectorRayHitAt(unsigned int index, hknpRayCastQueryResult& hit) const;

private:
    enum CollectorType { ALL_HITS };

    unsigned char m_queryState[0xd0];
    hknpAllHitsCollector* m_allHitsCollector;
    CollectorType m_collectorType;
};

// src: PC_PDB_2019 0x141d72e60
bool bhkPickData::GetAllCollectorRayHitAt(unsigned int index, hknpRayCastQueryResult& hit) const
{
    bool found = false;
    if (m_collectorType == ALL_HITS && m_allHitsCollector &&
        m_allHitsCollector->getNumHits() > static_cast<int>(index)) {
        found = true;
        static_cast<hknpCollisionResult&>(hit) = m_allHitsCollector->getHits()[index];
    }
    return found;
}
}   // namespace f4m_141d72e60

// @f4 0x141d72f60
namespace f4m_141d72f60 {
void FUN_14151ed50(void* target);

struct Object_141d72f60 {
    char unk00[0xd0];
    void* target;   // d0
    int disabled;   // d8
};

// src: reasoned; FUN_14151ed50 on the target unless disabled. Name unknown.
void FUN_141d72f60(const Object_141d72f60* object)
{
    if (object->disabled == 0) {
        FUN_14151ed50(object->target);
    }
}
}   // namespace f4m_141d72f60

// @f4 0x141d72f80
namespace f4m_141d72f80 {
class Target_141d72f80 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
};

struct Object_141d72f80 {
    char unk00[0xd0];
    Target_141d72f80* target;  // d0
    int disabled;              // d8
};

// src: reasoned; slot 3 of the target unless disabled or missing. Name unknown.
void FUN_141d72f80(const Object_141d72f80* object)
{
    if (object->disabled == 0) {
        Target_141d72f80* target = object->target;
        if (target) {
            target->Slot03();
        }
    }
}
}   // namespace f4m_141d72f80

// @f4 0x141d72fb0
namespace f4m_141d72fb0 {
float FUN_141d72fb0(uint64_t arg1, float arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x3c);
    *reinterpret_cast<float*>(arg1 + 0x80) = (value1 * arg2);
    return (value1 * arg2);
}
}   // namespace f4m_141d72fb0

// @f4 0x141d72fd0
namespace f4m_141d72fd0 {
// FUN_141d72fd0: whether the 32-bit value at +0xBC is not zero.
// src: reasoned (name unknown)
struct Object_141d72fd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t unkB8;  // B8
    uint32_t value;  // BC

    bool FUN_141d72fd0();
};

bool Object_141d72fd0::FUN_141d72fd0()
{
    return value != 0;
}
}   // namespace f4m_141d72fd0

// @f4 0x141d72ff0
namespace f4m_141d72ff0 {
extern "C" __m128 DAT_142db9e90;

struct QuaternionSource
{
    uint8_t unknown000[0x30];
    __m128 components;
    uint8_t unknown040[0x40];
    float scalar;
};

extern "C" __m128 FUN_141d72ff0(QuaternionSource* object)
{
    float scalar = object->scalar;
    __m128 components = object->components;
    __m128 scalarVector = _mm_load_ss(&scalar);
    __m128 zero = _mm_setzero_ps();
    __m128 wComponent = _mm_shuffle_ps(components, components, 0xff);
    scalarVector = _mm_shuffle_ps(scalarVector, scalarVector, 0);
    __m128 reciprocal = _mm_rcp_ps(wComponent);
    __m128 zeroMask = _mm_cmpeq_ps(wComponent, zero);
    __m128 product = _mm_mul_ps(reciprocal, wComponent);
    __m128 result = _mm_sub_ps(DAT_142db9e90, product);
    result = _mm_mul_ps(result, reciprocal);
    result = _mm_mul_ps(result, scalarVector);
    return _mm_andnot_ps(zeroMask, result);
}
}   // namespace f4m_141d72ff0
