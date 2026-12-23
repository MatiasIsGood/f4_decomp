// src/f4staging/f4blk_141d60000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x141d6e1c0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d6e1c0 {
#define g_vectorfConstants DAT_143828450

class NiObject {
protected:
    NiObject();
public:
    virtual ~NiObject();
    unsigned refCount;
};
struct hknpWorldCinfo;
extern void FUN_141b10fd0(BSTArrayHeapAllocator *self);
extern void FUN_141b10d00(BSTArrayBase *self);
struct StepListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    StepListenerArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};
class BSReadWriteLock {
public:
    unsigned writerThread;
    volatile unsigned lock;
    BSReadWriteLock();
};
class bhkCharProxyManager {
public:
    bhkCharProxyManager();
    char managerData[0x70];
};
class bhkCharRigidBodyManager {
public:
    bhkCharRigidBodyManager();
    char managerData[0x70];
};
class hclWorld : public hkReferencedObject {
public:
    struct Options { bool enableOnTheFlyNotifications; Options(); };
    hclWorld(const Options &options);
    char worldData[0xa0 - sizeof(hkReferencedObject)];
};
class hclBSWorld : public hclWorld {
public:
    virtual ~hclBSWorld();
    BSReadWriteLock lock;
    hclBSWorld(const Options &options) : hclWorld(options) {}
    static void *operator new(size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size)); }
};
class hknpBSWorld : public hkReferencedObject {
public:
    char worldState[0x330 - sizeof(hkReferencedObject)];
    float tau;
    char solverData[12];
    hkSimdFloat32 damping;
};
class bhkWorld : public NiObject {
public:
    hkRefPtr<hkReferencedObject> spTaskQueue;
    StepListenerArray StepListenerA;
    hkRefPtr<hkReferencedObject> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock, CharRigidBodyManagerLock, StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr<hclBSWorld> spClothWorld;
    char *pClothStepBuffer;
    int iClothStepBufferSize, eAdditionMode;
    void *pTrapListener;
    float fOriginalTau, fOriginalDamping;
    bool bGlobalWindActivated, bAdded, bEnabled;
    bhkWorld(const hknpWorldCinfo &arhknpWInfo);
    virtual ~bhkWorld();
    virtual void Init(const hknpWorldCinfo &arhknpWInfo);
};
extern unsigned DAT_146542be8;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x33; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x141d6e1c0
bhkWorld::bhkWorld(const hknpWorldCinfo &arhknpWInfo)
  : Origin(hkVector4f::getConstant<HK_QUADREAL_0>()), eAdditionMode(2), pTrapListener(0),
    bGlobalWindActivated(true), bAdded(false), bEnabled(false) {
    ++DAT_146542be8;
    MemoryContext context;
    hclWorld::Options options;
    options.enableOnTheFlyNotifications = true;
    spClothWorld.setAndDontIncrementRefCount(new hclBSWorld(options));
    pClothStepBuffer = 0;
    iClothStepBufferSize = 0;
    Init(arhknpWInfo);
    fOriginalTau = spWorldNP->tau;
    fOriginalDamping = spWorldNP->damping.getReal();
}
}   // namespace f4m_141d6e1c0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d6e840
namespace f4m_141d6e840 {
// Returns the gravity vector of the physics world, under a read mark of the world.

// src: Havok (class name)
class hkVector4f {
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b10930
    void LockForRead();
    // src: PC_PDB_2019 0x141b109b0
    void LockForWrite();
    // src: PC_PDB_2019 0x141b10bf0
    void UnlockRead();
    // src: PC_PDB_2019 0x141b10c00
    void UnlockWrite();

    uint32_t unk00;
    uint32_t unk04;
};

// src: Havok (class name)
class hknpThreadSafetyCheck {
public:
    // src: PC_PDB_2019 0x1414b2500
    void acquireReadAccess();
    // src: PC_PDB_2019 0x1414b2640
    void releaseReadAccess();

    uint64_t unk00;
    uint64_t unk08;
};

// src: Havok (class name)
class hknpWorld {
public:
    const hkVector4f& getGravity() const
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_gravity;
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    hkVector4f m_gravity;  // src: reasoned name
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpBSWorld : public hknpWorld {
public:
    // src: reasoned name (0x141d6d8d0 where not inlined)
    void MarkForRead() { worldLock.LockForRead(); }
    // src: reasoned name (0x141d6d890 where not inlined)
    void MarkForWrite() { worldLock.LockForWrite(); }
    // src: reasoned name (0x141d6d8f0 where not inlined)
    void UnmarkForRead() { worldLock.UnlockRead(); }
    // src: reasoned name (0x141d6d8b0 where not inlined)
    void UnmarkForWrite() { worldLock.UnlockWrite(); }

    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    BSReadWriteLock worldLock;  // src: reasoned name
};

// Set while the current thread must not take world marks.
extern __declspec(thread) bool DAT_146a8d539;

// src: PC_PDB_2019 (class name)
class bhkWorld {
public:
    // src: PC_PDB_2019 0x141d6e840
    const hkVector4f& GetGravity() const;

    void* vtable00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpBSWorld* worldNP;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class bhkAutoWorldMark {
public:
    enum MarkType {
        kRead,   // src: reasoned name
        kWrite,  // src: reasoned name
        kNone    // src: reasoned name
    };

    // src: PC_PDB_2019 0x140064d40 where not inlined
    bhkAutoWorldMark(const bhkWorld* world, MarkType type) : markType(type)
    {
        if (!DAT_146a8d539) {
            if (world) {
                markedWorld = world->worldNP;
                if (markedWorld) {
                    if (markType == kRead) {
                        markedWorld->MarkForRead();
                    } else {
                        markedWorld->MarkForWrite();
                    }
                }
            } else {
                markedWorld = 0;
            }
        } else {
            markedWorld = 0;
            markType = kNone;
        }
    }

    // src: PC_PDB_2019 0x1400586c0 where not inlined
    ~bhkAutoWorldMark()
    {
        if (markedWorld) {
            if (markType == kRead) {
                markedWorld->UnmarkForRead();
            } else {
                markedWorld->UnmarkForWrite();
            }
            markedWorld = 0;
            markType = kNone;
        }
    }

    hknpBSWorld* markedWorld;  // src: reasoned name
    MarkType markType;         // src: reasoned name
};

// The gravity used when there is no physics world.
extern const hkVector4f DAT_143828470;

// src: PC_PDB_2019 0x141d6e840
const hkVector4f& bhkWorld::GetGravity() const
{
    bhkAutoWorldMark mark(this, bhkAutoWorldMark::kRead);
    if (worldNP) {
        return worldNP->getGravity();
    }
    return DAT_143828470;
}
}   // namespace f4m_141d6e840

// @f4 0x141d6e910
namespace f4m_141d6e910 {
class hknpWorld;
struct hknpBodyId
{
    uint32_t value;
};
class bhkTrapListener;
class bhkWorld;

extern __declspec(thread) uint8_t DAT_146a8d539;

class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

template <class T0, class T1>
class hkSignal2
{
public:
    struct Slot;
    template <class TListener, class TFunc>
    Slot* subscribe(TListener* apListener, TFunc aFunc, const char* apName);

private:
    void* m_data;
};

class hknpWorld
{
public:
    uint8_t unk_000[0x4d8];
    hkSignal2<hknpWorld*, hknpBodyId> bodyAddedSignal;
    hkSignal2<hknpWorld*, hknpBodyId> bodyRemovedSignal;
    uint8_t unk_4e8[0x1f0];
    BSReadWriteLock lock;
};

class bhkTrapListener
{
public:
    uint8_t unk_00[8];
    bhkWorld* world;

    void FUN_141d7dbf0(hknpWorld* apWorld, hknpBodyId aBodyId);
    void FUN_141d7dc00(hknpWorld* apWorld, hknpBodyId aBodyId);
};

class bhkWorld
{
public:
    uint8_t unk_000[0x60];
    hknpWorld* world;
    uint8_t unk_068[0xf8];
    bhkTrapListener* trapListener;

    void AddTrapListener(bhkTrapListener* apListener);
};

struct ScopedWorldWriteLock
{
    hknpWorld* target;
    int mode;

    ScopedWorldWriteLock(hknpWorld* apWorld) : target(apWorld), mode(1)
    {
        if (!DAT_146a8d539)
        {
            target->lock.LockForWrite();
        }
        else
        {
            target = 0;
            mode = 2;
        }
    }

    ~ScopedWorldWriteLock()
    {
        if (target)
        {
            if (mode == 0)
                target->lock.UnlockRead();
            else
                target->lock.UnlockWrite();
        }
    }
};

// src: PC_PDB_2019 0x141d6e910
void bhkWorld::AddTrapListener(bhkTrapListener* apListener)
{
    if (this->world)
    {
        ScopedWorldWriteLock lock(this->world);
        this->world->bodyAddedSignal.subscribe(apListener, &bhkTrapListener::FUN_141d7dbf0, "bhkTrapListener");
        this->world->bodyRemovedSignal.subscribe(apListener, &bhkTrapListener::FUN_141d7dc00, "bhkTrapListener");
    }

    this->trapListener = apListener;
    if (apListener)
        apListener->world = this;
}
}   // namespace f4m_141d6e910
