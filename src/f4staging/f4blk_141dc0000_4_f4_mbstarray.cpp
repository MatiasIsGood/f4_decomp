// src/f4staging/f4blk_141dc0000_4_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <new>

// @f4 0x141dc46c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141dc46c0 {
#define BSTARRAY_SPECIAL_MEMBERS

class hkStepInfo {
public:
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    struct ObjectInteraction {
        hkVector4f data[3];
    };
    char pad10[0x34 - 0x10];
    hkUint32 m_collisionFilterInfo;
    char pad38[0xa0 - 0x38];
    hkVector4f m_velocity;
};

class bhkCharacterProxy {
public:
    void Integrate(hkStepInfo &arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *apObjectInteractionsOut);
    hknpCharacterProxy *GetProxy() const {
        return static_cast<hknpCharacterProxy *>(spProxyNP.val());
    }

    char niObject[0x10];
    hkRefPtr<hkReferencedObject> spProxyNP;
    char pad18[8];
    char m_ignoredCollisionStartCollector[0x440 - 0x20];
};

extern const void *DAT_142c6b140[];   // BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor vtable
extern const void *DAT_142c496c8[];   // BSTArrayBase::IAllocatorFunctor vtable
struct AlignedAllocatorFunctor {
    const void *const *vtable;
    BSTAlignedHeapArrayAllocatorBase *allocator;
};

template <class T> class BSTAlignedArray : public BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, public BSTArrayBase {
public:
    T *data() { return static_cast<T *>(pBuffer); }
    __forceinline unsigned Add(const T &arItem) {
        AlignedAllocatorFunctor functor;
        functor.vtable = DAT_142c6b140;
        functor.allocator = this;
        unsigned index = AddUninitialized(
            reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(functor), iAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (data() + index) T(arItem);
        return index;
    }
};

class bhkCharProxyManager {
public:
    struct DeferredHkObjectInteractionsCmd {
        DeferredHkObjectInteractionsCmd() {}
        DeferredHkObjectInteractionsCmd(const DeferredHkObjectInteractionsCmd &);
        hknpCharacterProxy *pProxy;
        hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> ObjectInteractions;
    };
    struct ThreadLocalCharRBDeferredCmds {
        char pad00[0x48];
        BSTAlignedArray<DeferredHkObjectInteractionsCmd> DeferredHkObjectInteractionsCmdA;
    };
};

extern unsigned int DAT_146542c34;
extern float DAT_146542c1c;
extern const hkVector4f DAT_143828470;   // g_vectorfConstants[HK_QUADREAL_0]

class hknpCharacterProxyListener {
public:
    virtual ~hknpCharacterProxyListener();
    void *pad08;
};

class bhkCharacterController {
public:
    virtual ~bhkCharacterController();
    char pad08[0x150 - 0x8];
    hkStepInfo StepInfo;
    char pad160[0x450 - 0x160];
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    unsigned int NoSupportShapeKey;
    bool bNoStairFixup;
    bhkCharProxyManager::ThreadLocalCharRBDeferredCmds *pDeferredCommands;
};

// src: PC_PDB_2019 0x141dc46c0
void bhkCharProxyController::BeforeWholePhysicsUpdate_UpdateTriggersSeen()
{
    float fDeltaTime = static_cast<float>(DAT_146542c34) * DAT_146542c1c;
    if (!(fDeltaTime > 0.0f))
        fDeltaTime = DAT_146542c1c;
    StepInfo.m_deltaTime = fDeltaTime;
    StepInfo.m_invDeltaTime = fDeltaTime > 0.0f ? 1.0f / fDeltaTime : 0.0f;

    hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *pInteractions = 0;
    if (pDeferredCommands) {
        bhkCharProxyManager::DeferredHkObjectInteractionsCmd cmd;
        cmd.pProxy = Proxy.GetProxy();
        unsigned index = pDeferredCommands->DeferredHkObjectInteractionsCmdA.Add(cmd);
        pInteractions = &pDeferredCommands->DeferredHkObjectInteractionsCmdA.data()[index].ObjectInteractions;
    }

    const hkVector4f savedVelocity = Proxy.GetProxy()->m_velocity;
    Proxy.GetProxy()->m_velocity = DAT_143828470;

    struct CollisionFilterInfo {
        hkUint32 bits;
        hkUint32 layer() const { return bits & 0x7f; }
    };
    const CollisionFilterInfo savedFilterInfo = { Proxy.GetProxy()->m_collisionFilterInfo };
    CollisionFilterInfo filterInfo = savedFilterInfo;
    if (savedFilterInfo.layer() == 0x1e)
        filterInfo.bits |= 0x8000;
    Proxy.GetProxy()->m_collisionFilterInfo = filterInfo.bits;

    Proxy.Integrate(StepInfo, pInteractions);

    Proxy.GetProxy()->m_velocity = savedVelocity;
    Proxy.GetProxy()->m_collisionFilterInfo = savedFilterInfo.bits;
}
}   // namespace f4m_141dc46c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
