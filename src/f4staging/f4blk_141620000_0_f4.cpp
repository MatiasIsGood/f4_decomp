// src/f4staging/f4blk_141620000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x141620dc0
namespace f4m_141620dc0 {
namespace BShkbHkxDB {
    class ProjectDBData;
}

// A Havok behavior character (0xD8 bytes); its members are not modelled here.
class hkbCharacter
{
    std::aligned_storage<0xD8, 8>::type unk000;
};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class BShkbAnimationGraphSwapData;
class hkbGeneratorOutput;
class NiAVObject;

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The per-update context a behavior graph runs in.
class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void activate(const hkbContext& context);   // 0x38

    std::aligned_storage<0x1a2, 1>::type unk008;
    hkBool m_isActive;                                  // 0x1aa
};

// The game's physics world; the Havok behavior physics interface it hands to behavior contexts is at 0x30 (name reasoned).
class bhkWorld
{
public:
    std::aligned_storage<0x30, 8>::type unk000;
    hkbPhysicsInterface* pBehaviorPhysicsInterface;     // 0x30
};

class BShkbAnimationGraph;

class BSBehaviorGraphSwapSingleton
{
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arGraph);
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

// Bases and members of BShkbAnimationGraph (layout from the 2019 PC symbols; unmodelled members are opaque storage).
class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
};

struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
class BShkNonTransformController;
struct BSBoneLODSetting;

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    std::aligned_storage<24, 8>::type LoadedEventPayloadA;
    std::aligned_storage<40, 8>::type iStateQueueA;
    std::aligned_storage<40, 8>::type SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;      // 0x378
    unsigned __int64 uiHolderID;                        // 0x380
    NiAVObject* spSkeletonRoot;                         // 0x388 (NiPointer)
    hkbGeneratorOutput* pOutput;                        // 0x390
    hkbGeneratorOutput* pLastOutput;                    // 0x398
    BShkbAnimationGraphSwapData* pSwapData;             // 0x3A0
    float fTimestep;                                    // 0x3A8
    float fCurrentOutputWeight;                         // 0x3AC
    float fPreviousOutputWeight;                        // 0x3B0
    bhkWorld* pPhysicsWorld;                            // 0x3B8
    unsigned short usNumBones;                          // 0x3C0
    bool bDirtyNonTransTargets;                         // 0x3C2
    bool bIsInLoad;                                     // 0x3C3
    bool bIsInActivate;                                 // 0x3C4
    bool bUpdate;                                       // 0x3C5
    bool bGenerate;                                     // 0x3C6
    bool bUseBoneLOD;                                   // 0x3C7
    bool bControlsGamebryoAnimation;                    // 0x3C8
    bool bFootIKEnabled;                                // 0x3C9
    bool bQueuedRelinkGlobalTransitions;                // 0x3CA

public:
    bool ActivateImpl();
};

// src: PC_PDB_2019 0x141620dc0
bool BShkbAnimationGraph::ActivateImpl()
{
    MemoryContextScope memoryContext(0x73);
    if (sphkbBehaviorGraph.val() && !sphkbBehaviorGraph.val()->m_isActive)
    {
        bIsInActivate = true;
        hkbContext context(&CharacterInstance, pPhysicsWorld ? pPhysicsWorld->pBehaviorPhysicsInterface : 0, 0);
        sphkbBehaviorGraph.val()->activate(context);
        bIsInActivate = false;
        if (pSwapData)
        {
            DAT_145a58600->PerformQueuedGlobalTransitionRelink(*this);
            bQueuedRelinkGlobalTransitions = false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141620dc0
