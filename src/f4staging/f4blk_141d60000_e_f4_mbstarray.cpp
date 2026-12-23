// src/f4staging/f4blk_141d60000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x141d6e3b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d6e3b0 {
#define BSTARRAY_SPECIAL_MEMBERS

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

extern volatile long DAT_145c08e70;   // NiRefObject::ms_uiObjects
extern unsigned int DAT_146542be8;    // live bhkWorld count

class NiRefObject {
public:
    NiRefObject();
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
    unsigned char pad_000c[0x4];
};

class NiObject : public NiRefObject {
public:
    virtual ~NiObject() {}
};

class hkTaskQueue : public hkReferencedObject {};
class hkbnpPhysicsInterface : public hkReferencedObject {};
class hclBSWorld : public hkReferencedObject {};

class hkSignal {
public:
    void unsubscribeAll(void* apObject);

    void* m_subscriptions;
};

class hknpBSWorld : public hkReferencedObject {
public:
    char pad10[0x4d8 - 0x10];
    hkSignal kSignal4d8;
    hkSignal kSignal4e0;
    char pad4e8[0x6d0 - 0x4e8];
    void* m_userData;
};

class bhkIWorldStepListener;

class BSReadWriteLock {
public:
    uint32_t uiWriterThread;
    volatile long iLock;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class bhkCharProxyManager {
public:
    virtual ~bhkCharProxyManager();
    char pad08[0x70 - 8];
};

class bhkCharRigidBodyManager {
public:
    virtual ~bhkCharRigidBodyManager();
    char pad08[0x70 - 8];
};

class bhkTrapListener;

class bhkWorld;
void FUN_141dc92d0(bhkWorld* apWorld);

class bhkWorld : public NiObject {
public:
    virtual ~bhkWorld();

    hkRefPtr<hkTaskQueue> spTaskQueue;                      // 0x10
    BSTArray<bhkIWorldStepListener*> StepListenerA;         // 0x18
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;    // 0x30
    BSReadWriteLock CharProxyManagerLock;                   // 0x38
    BSReadWriteLock CharRigidBodyManagerLock;               // 0x40
    BSReadWriteLock StepListenerALock;                      // 0x48
    float Origin[4];                                        // 0x50
    hkRefPtr<hknpBSWorld> spWorldNP;                        // 0x60
    bhkCharProxyManager CharProxyManager;                   // 0x68
    bhkCharRigidBodyManager CharRigidBodyManager;           // 0xd8
    hkRefPtr<hclBSWorld> spClothWorld;                      // 0x148
    char* pClothStepBuffer;                                 // 0x150
    int iClothStepBufferSize;                               // 0x158
    int eAdditionMode;                                      // 0x15c
    bhkTrapListener* pTrapListener;                         // 0x160
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// src: PC_PDB_2019 0x141d6e3b0
bhkWorld::~bhkWorld()
{
    --DAT_146542be8;
    MemoryContextScope kContext(0x33);
    FUN_141dc92d0(this);
    if (pTrapListener) {
        spWorldNP->kSignal4d8.unsubscribeAll(pTrapListener);
        spWorldNP->kSignal4e0.unsubscribeAll(pTrapListener);
    }
    hkRefPtr<hknpBSWorld> spWorld = spWorldNP;
    spWorldNP = 0;
    if (spWorld)
        spWorld->m_userData = 0;
    char* pBuffer = pClothStepBuffer;
    if (pBuffer)
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), pBuffer);
}
}   // namespace f4m_141d6e3b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
