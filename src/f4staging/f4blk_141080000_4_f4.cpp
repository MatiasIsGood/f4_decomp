// src/f4staging/f4blk_141080000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x1410840e0
namespace f4m_1410840e0 {
// src: PC_PDB_2019 0x1410840e0

class CombatGroup;
class CombatBlackboard;

class BSReadWriteLock {
public:
    BSReadWriteLock();
    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

template <class T>
class NiTPrimitiveArray {
public:
    NiTPrimitiveArray() : usMaxSize(0), usSize(0), usESize(0), usGrowBy(1) { pBase = 0; }
    virtual ~NiTPrimitiveArray() {}
    T* pBase;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

struct AITimeStamp {
    AITimeStamp() : fTime(-3.402823466e+38F) {}
    float fTime;
};

struct AITimer {
    AITimer() : fStart(-3.402823466e+38F), fTarget(-3.402823466e+38F) {}
    float fStart;
    float fTarget;
};

class CombatBehaviorTreeManager {
public:
    void Init();
};

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};



class CombatManager;

// BSTSingletonSDM<CombatManager,...>::pinstanceS (data symbol not bound in the kit)
extern CombatManager* DAT_1459d9dc8;

template <class T, class B>
struct BSTSingletonSDM {
    BSTSingletonSDM() { DAT_1459d9dc8 = static_cast<T*>(this); }
    bool bUnknown00;  // one-byte slot ahead of the derived members
};
struct BSTSingletonSDMOpStaticBuffer {};



class CombatUtilities {
public:
    static void Init();
};
namespace CombatMathUtilities { void Init(); }

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatManager();
    void InitializeData();

    NiTPrimitiveArray<CombatGroup*> CombatGroups;
    void* pLocalActorTargetingMap;
    CombatBlackboard* pCombatBlackboard;
    BSReadWriteLock CombatGroupLock;
    BSReadWriteLock LocalActorLock;
    AITimeStamp fCombatMusicStartedTimeStamp;
    AITimer CombatMusicStopTimer;
    AITimer CombatMusicUpdateTimer;
    unsigned int uiCombatantCount;
    unsigned int uiNextGroupID;
};

CombatManager::CombatManager()
{
    uiCombatantCount = 0;
    uiNextGroupID = 1;
    CombatUtilities::Init();
    CombatMathUtilities::Init();
    BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().Init();
    InitializeData();
}
}   // namespace f4m_1410840e0

// @f4 0x141084610
namespace f4m_141084610 {
struct Child;

struct Lock {
    char state;
};

struct Container {
    char pad[0x10];
    Child** children;
    char pad2[0x2];
    uint16_t childCount;
    char pad3[0x30 - 0x1c];
    Lock lock;
};

extern __declspec(thread) int DAT_146a8c9c0;
extern void* DAT_1458e2a30;
extern void* DAT_145aa4388;
extern void* DAT_1458d3478;
extern float DAT_145b5b6d0;

void FUN_141b109b0(Lock* lock);
void FUN_141b10c00(Lock* lock);
bool FUN_141026ce0(Child* child);
void FUN_141025c00(Child* child);
float FUN_140fe3ab0(void* object);
void FUN_140efbcc0(void* object, float value);
void FUN_1410a7ae0(void* object);

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

struct LockGuard {
    Lock* lock;
    LockGuard(Lock* target)
    {
        lock = target;
        FUN_141b109b0(target);
    }
    ~LockGuard()
    {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

inline void ApplyScaled(void* target, void* source, float factor)
{
    FUN_140efbcc0(target, FUN_140fe3ab0(source) * factor);
}

void FUN_141084610(Container* container, bool skip)
{
    AllocationTagScope tag(0x71);
    if (!skip) {
        LockGuard guard(&container->lock);
        for (uint32_t index = 0; index < container->childCount; ++index) {
            Child* child = container->children[index];
            if (child && !FUN_141026ce0(child)) {
                FUN_141025c00(child);
            }
        }
        ApplyScaled(DAT_145aa4388, DAT_1458e2a30, DAT_145b5b6d0);
        FUN_1410a7ae0(DAT_1458d3478);
    }
}
}   // namespace f4m_141084610

// @f4 0x141084ba0
namespace f4m_141084ba0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContextGuard
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

extern void* FUN_1400030d0(size_t size);

class CombatGroup
{
public:
    bool AddTarget(class Actor* apTarget);
    bool AddMember(class Actor* apActor);
    void RemoveAllMembers();
};

class CombatController
{
public:
    static void* operator new(size_t size) { return FUN_1400030d0(size); }
    CombatController(class Actor* apActor, CombatGroup* apGroup);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    CombatGroup* pCombatGroup;
    uint64_t unk48[41];
};

class Actor
{
public:
    bool CanAttackActor(Actor* apTarget);

    uint64_t unk00[101];
    CombatController* pCombatController;
};

class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();
    bool AddCombatant(Actor* apActor, Actor* apTarget);
};

extern void* FUN_1400030d0(size_t size);
extern CombatController* FUN_14089c630(void* mem, Actor* apActor, CombatGroup* apGroup);
extern bool FUN_140d90600(Actor* apActor, Actor* apTarget);
extern bool FUN_141025d50(CombatGroup* apGroup, Actor* apTarget);
extern bool FUN_141026550(CombatGroup* apGroup, Actor* apActor);
extern void FUN_141026bf0(CombatGroup* apGroup);
extern CombatGroup* FUN_141086f10(CombatManager* apMgr);

// src: PC_PDB_2019 0x141084ba0
bool CombatManager::AddCombatant(Actor* apActor, Actor* apTarget)
{
    AllocContextGuard guard;
    guard.Enter(0x71);

    if (apActor->pCombatController == 0)
    {
        if (!FUN_140d90600(apActor, apTarget))
        {
            guard.Leave();
            return false;
        }

        CombatGroup* pGroup = FUN_141086f10(this);
        if (!FUN_141026550(pGroup, apActor) || !FUN_141025d50(pGroup, apTarget))
        {
            FUN_141026bf0(pGroup);
            guard.Leave();
            return false;
        }

        apActor->pCombatController = new CombatController(apActor, pGroup);
        guard.Leave();
        return true;
    }

    bool added = FUN_141025d50(apActor->pCombatController->pCombatGroup, apTarget);
    guard.Leave();
    return added;
}
}   // namespace f4m_141084ba0

// @f4 0x141084ca0
namespace f4m_141084ca0 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class Actor;
class CombatGroup;

class CombatController {
public:
    CombatController(Actor* apActor, CombatGroup* apGroup);

    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned char unknown0[0x40];
    CombatGroup* pCombatGroup;   // 0x40
    unsigned char unknown48[0x148];
};

class CombatGroup {
public:
    bool AddMember(Actor* apActor);
    static bool MergeGroups(CombatGroup* apGroup, CombatGroup* apOtherGroup);
};

class Actor {
public:
    unsigned char unknown0[0x328];
    CombatController* pCombatController;   // 0x328
};

class CombatManager {
public:
    bool AddGroupMember(Actor* apActor, CombatGroup* apGroup);
};

// src: PC_PDB_2019 0x141084ca0
// Puts an actor into a combat group: an actor already in combat has its group merged into apGroup, a new one gets a
// combat controller for the group (memory context 113).
bool CombatManager::AddGroupMember(Actor* apActor, CombatGroup* apGroup)
{
    MemoryContextScope kContext(113);
    bool bAdded = false;
    if (apActor->pCombatController)
    {
        CombatGroup* pOldGroup = apActor->pCombatController->pCombatGroup;
        if (pOldGroup == apGroup)
            bAdded = true;
        else if (CombatGroup::MergeGroups(apGroup, pOldGroup))
            bAdded = true;
    }
    else
    {
        if (apGroup->AddMember(apActor))
        {
            apActor->pCombatController = new CombatController(apActor, apGroup);
            bAdded = true;
        }
    }
    return bAdded;
}
}   // namespace f4m_141084ca0

// @f4 0x141084e20
namespace f4m_141084e20 {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class Actor;

class CombatGroup
{
public:
    bool AddMember(Actor* apActor);
    bool IsMember(Actor* apActor) const;
};

class CombatManager
{
public:
    bool AddMemberToGroup(Actor& arActor, CombatGroup* apGroup);

    uint8_t pad00[8];
    void* vtblPad;                  // 0x08
    CombatGroup** groupData;        // 0x10
    uint16_t groupMax;              // 0x18
    uint16_t groupCount;            // 0x1a
    uint8_t pad1c[0x14];
    BSReadWriteLock CombatGroupLock; // 0x30
};

// src: PC_PDB_2019 0x141084e20
bool CombatManager::AddMemberToGroup(Actor& arActor, CombatGroup* apGroup)
{
    bool result = false;
    if (apGroup) {
        BSAutoWriteLock guard(&CombatGroupLock);
        for (unsigned i = 0; i < groupCount && !result; i++)
            result = groupData[i] == apGroup;
        if (result && !apGroup->IsMember(&arActor))
            result = apGroup->AddMember(&arActor);
    }
    return result;
}
}   // namespace f4m_141084e20
