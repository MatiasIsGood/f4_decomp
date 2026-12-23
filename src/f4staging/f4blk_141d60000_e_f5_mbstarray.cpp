// src/f4staging/f4blk_141d60000_e_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>

// @f4 0x141d6ec00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d6ec00 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The thread's current memory context id and the "physics world already locked by this thread" flag
// (thread-local, +0x9c0 and +0x1539 in the TLS block; no symbols in the map).
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8d539;

struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~BSMemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    unsigned uiPrevious;
};

// Havok monitor stream (hkMonitorStream.h); the timer macros write a name and a time stamp.
extern unsigned long DAT_145b02f18;
struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned m_time0;
    };
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    bool memoryAvailable() { return m_end < m_capacityMinus16; }
    void timer(const char* name)
    {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hkTaskGraph {
    hkTaskGraph()
        : m_nodes(0), m_numNodes(0), m_nodesCapacityAndFlags(0x80000000), m_deps(0), m_numDeps(0), m_depsCapacityAndFlags(0x80000000)
    {
    }
    ~hkTaskGraph();
    void* m_nodes;
    int m_numNodes;
    int m_nodesCapacityAndFlags;
    void* m_deps;
    int m_numDeps;
    int m_depsCapacityAndFlags;
};

extern void FUN_141b109b0(BSReadWriteLock* self);  // BSReadWriteLock::LockForWrite
extern void FUN_141b10c00(BSReadWriteLock* self);  // BSReadWriteLock::UnlockWrite
extern void FUN_141b10930(BSReadWriteLock* self);  // BSReadWriteLock::LockForRead
extern void FUN_141b10bf0(BSReadWriteLock* self);  // BSReadWriteLock::UnlockRead

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            FUN_141b10bf0(pLock);
    }

private:
    BSReadWriteLock* pLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b109b0(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            FUN_141b10c00(pLock);
    }

private:
    BSReadWriteLock* pLock;
};

class bhkNPCollisionObject : public NiRefObject {};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

// BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>>>::DestructItems (kept out of line by the game)
extern void FUN_141d7b5e0(void* self, unsigned int aiStartIndex, unsigned int aiCount);

// bscore/bstarray.h: the kit declares the allocator and BSTArrayBase; the array template itself is written here.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    ~BSTArray()
    {
        if (data) {
            DestructRange(0, size);
            Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    Iterator begin() { return Iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
    // __forceinline: the game has Clear inline in SetSize(0); plain inline leaves a call
    __forceinline void Clear()
    {
        if (data) {
            DestructRange(0, size);
            size = 0;
        }
    }
    // __forceinline: the game has SetSize inline in bhkWorld::Update; plain inline leaves a call (match depends on it)
    __forceinline bool SetSize(unsigned auiNewSize)
    {
        if (auiNewSize == 0) {
            Clear();
        } else if (auiNewSize != size) {
            if (auiNewSize > capacity) {
                bool bResult;
                if (capacity == 0)
                    bResult = Allocate(auiNewSize, sizeof(T));
                else
                    bResult = Reallocate(auiNewSize, size, 0, 0, sizeof(T));
                if (!bResult)
                    return false;
                ConstructRange(size, auiNewSize - size);
            } else if (auiNewSize < size) {
                FUN_141d7b5e0(this, auiNewSize, size - auiNewSize);
            } else {
                ConstructRange(size, auiNewSize - size);
            }
        }
        size = auiNewSize;
        return true;
    }

private:
    // __forceinline: the game has the element-destroy loop inline in Clear (SetSize(0)); plain inline leaves a call
    __forceinline void DestructRange(unsigned auiStart, unsigned auiCount)
    {
        T* pItem = static_cast<T*>(data) + auiStart;
        for (unsigned i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
    void ConstructRange(unsigned auiStart, unsigned auiCount)
    {
        T* pItem = static_cast<T*>(data) + auiStart;
        for (unsigned i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T;
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject> > CollisionObjectArray;

struct hknpSolverData;

// bhkIWorldStepListener: the per-step callbacks, in vtable order (slots +0x8 to +0x50).
class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener();
    virtual void BeforeWholePhysicsUpdateTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph);
    virtual void BeforeWholePhysicsUpdate();
    virtual void BeforeAnyPhysicsStepTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph, float afFraction, float afDelta);
    virtual void BeforeAnyPhysicsStep(float afFraction, float afDelta);
    virtual void BetweenPhysicsCollideAndSolveTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph, hknpSolverData* apCollideData, float afFraction, float afDelta);
    virtual void BetweenPhysicsCollideAndSolve(hknpSolverData* apCollideData, float afFraction, float afDelta);
    virtual void AfterAnyPhysicsStepTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph, float afFraction, float afDelta);
    virtual void AfterAnyPhysicsStep(float afFraction, float afDelta);
    virtual void AfterWholePhysicsUpdateTasks(unsigned auiThreads, hkTaskGraph& arTaskGraph);
    virtual void AfterWholePhysicsUpdate();

    BSTArray<CollisionObjectArray>* pCollisionObjectArrays;  // 0x8
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    char managerState[0x60];
};
class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    char managerState[0x60];
};

class bhkTrapListener {
public:
    virtual void Update(float afTime);
};

class hkbnpPhysicsInterface {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void f18();
    virtual void f20();
    virtual void f28();
    virtual void f30();
    virtual void f38();
    virtual void f40();
    virtual void f48();
    virtual void f50();
    virtual void PostStep();  // +0x58
};

class hknpBSWorld {
public:
    char worldState[0x6d8];
    BSReadWriteLock worldLock;  // 0x6d8
};

namespace BSJobs {
class JobList;
}

class bhkMultithreadedSystem {
public:
    char systemState[0x40];
    BSJobs::JobList* pJobList;  // 0x40
};

class NiObject : public NiRefObject {};

class hkTaskQueue;
class hclBSWorld;

// The hkRefPtr members are written as the plain pointers they hold (the kit forbids a private hkRefPtr).
class bhkWorld : public NiObject {
public:
    virtual bool Update(unsigned auiUpdateFlags);

    hkTaskQueue* spTaskQueue;                         // 0x10
    BSTArray<bhkIWorldStepListener*> StepListenerA;            // 0x18
    hkbnpPhysicsInterface* spBehaviorInterface;       // 0x30
    BSReadWriteLock CharProxyManagerLock;                      // 0x38
    BSReadWriteLock CharRigidBodyManagerLock;                  // 0x40
    BSReadWriteLock StepListenerALock;                         // 0x48
    float Origin[4];                                           // 0x50
    hknpBSWorld* spWorldNP;                           // 0x60
    bhkCharProxyManager CharProxyManager;                      // 0x68
    bhkCharRigidBodyManager CharRigidBodyManager;              // 0xd8
    hclBSWorld* spClothWorld;                         // 0x148
    char* pClothStepBuffer;                                    // 0x150
    int iClothStepBufferSize;                                  // 0x158
    int eAdditionMode;                                         // 0x15c
    bhkTrapListener* pTrapListener;                            // 0x160
    float fOriginalTau;                                        // 0x168
    float fOriginalDamping;                                    // 0x16c
    bool bGlobalWindActivated;                                 // 0x170
    bool bAdded;                                               // 0x171
    bool bEnabled;                                             // 0x172
};

class bhkWorldLock {
public:
    enum Mode { Read, Write, None };
    explicit bhkWorldLock(bhkWorld* apWorld, Mode aeMode = Write) : eMode(aeMode)
    {
        if (!DAT_146a8d539) {
            pWorld = apWorld->spWorldNP;
            if (pWorld)
                FUN_141b109b0(&pWorld->worldLock);
        } else {
            pWorld = 0;
            eMode = None;
        }
    }
    ~bhkWorldLock()
    {
        if (pWorld) {
            if (eMode == Read)
                FUN_141b10bf0(&pWorld->worldLock);
            else
                FUN_141b10c00(&pWorld->worldLock);
        }
    }

private:
    hknpBSWorld* pWorld;
    Mode eMode;
};

struct StepInput {
    float fDeltaTime;        // 0x00
    void* pStepAllocator;    // 0x08
    unsigned uiNumThreads;   // 0x10
    unsigned uiFlags;        // 0x14
};

// The step lambdas' closures (captures in capture order) and the StepHelper instances they are passed to.
struct BeforeWholeUpdateStep {
    BeforeWholeUpdateStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};
struct BeforeAnyStep {
    BeforeAnyStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};
struct CollideStep {
    hknpBSWorld* pWorld;
    StepInput* pStepInput;
    hknpSolverData** ppCollideData;
};
struct BetweenCollideAndSolveStep {
    BetweenCollideAndSolveStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};
struct SolveStep {
    hknpBSWorld* pWorld;
    hknpSolverData** ppCollideData;
};
struct AfterAnyStep {
    AfterAnyStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};
struct AfterWholeUpdateStep {
    AfterWholeUpdateStep() {}  // a capture-less closure is not initialized (no byte store in the listing)
};

extern void FUN_141d75410(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const BeforeWholeUpdateStep&);
extern void FUN_141d75c90(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const BeforeAnyStep&);
extern void FUN_141d758f0(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const CollideStep&);
extern void FUN_141d75750(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const BetweenCollideAndSolveStep&);
extern void FUN_141d75ac0(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const SolveStep&);
extern void FUN_141d755b0(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const AfterAnyStep&);
extern void FUN_141d75270(hkTaskGraph&, BSJobs::JobList*, unsigned, bool, const AfterWholeUpdateStep&);

extern void FUN_141d72090(bhkWorld* self, bhkIWorldStepListener& arListener);  // bhkWorld::AddPhysicsStepListener
extern void FUN_141d72a30(bhkWorld* self);                                     // bhkWorld::ScaleSolverInfo
extern void FUN_141db9050(bhkMultithreadedSystem* self, bool abLargerSPUBufferSize);  // AcquireMTResources
extern unsigned int FUN_141db90a0(const bhkMultithreadedSystem* self);         // QMaxNumHavokJobThreads
// callees.h guesses DrawFootIKGeometry(hkbCharacter&, const hkQsTransformf&) for this address ("unproven"); the
// listing passes no arguments and widens al into AcquireMTResources' bool, so it is a bool() function.
extern bool FUN_141dc9380();
// callees.h guesses BSJobs::SetPrioritize(bool) ("unproven"); the listing passes no arguments and compares eax
// with the thread count, so it returns an unsigned count.
extern unsigned FUN_141b50740();
extern void FUN_141dd44d0(bhkCharRigidBodyManager* self);  // UnregisterAllCharRigidBodyControllers
extern void FUN_141dd22b0(bhkCharProxyManager* self);      // UnregisterAllCharProxyControllers
extern float FUN_141b12e50(float aMin, float aMax);        // BSRandom::Float

extern bhkMultithreadedSystem* DAT_1459db6b0;
extern BSTArray<CollisionObjectArray> DAT_146542c70;
extern float DAT_146542c40;
extern unsigned DAT_146542c44;
extern float DAT_146542c1c;
extern float DAT_146542c24;
extern float DAT_146542c2c;
extern unsigned DAT_146542c34;
extern void* DAT_146542bf0;
extern float DAT_143851fe8;
extern bool DAT_146542c14;

static inline float Clamp(float afValue, float afMin, float afMax)
{
    return afValue > afMax ? afMax : (afValue < afMin ? afMin : afValue);
}

// src: PC_PDB_2019 0x141d6ec00
bool bhkWorld::Update(unsigned auiUpdateFlags)
{
    BSMemoryContextScope memoryContext(0x33);
    hkMonitorStream& rootStream = hkMonitorStream::getInstance();
    rootStream.timer("TtbhkWorld::Update");
    bool bUpdated = false;
    DAT_146542c40 = 0.0f;
    DAT_146542c44 = 0;
    FUN_141d72090(this, CharProxyManager);
    FUN_141d72090(this, CharRigidBodyManager);
    if (bEnabled && DAT_146542c1c > 0.0f) {
        bhkWorldLock worldLock(this);
        hknpBSWorld* pworld = spWorldNP;
        bhkMultithreadedSystem* pMTSystem = DAT_1459db6b0;
        FUN_141db9050(pMTSystem, FUN_141dc9380());
        unsigned uiSteps = DAT_146542c34;
        float fDelta = DAT_146542c1c;
        float fTotal = DAT_146542c2c;
        float fStepped = static_cast<float>(uiSteps) * fDelta;
        DAT_146542c24 += fTotal - fStepped;
        FUN_141d72a30(this);
        unsigned uiThreads = FUN_141db90a0(DAT_1459db6b0);
        unsigned uiJobThreads = FUN_141b50740();
        if (uiJobThreads < uiThreads)
            uiThreads = uiJobThreads;
        DAT_146542c70.SetSize(uiThreads + 1);

        StepInput stepInput;
        stepInput.fDeltaTime = fDelta;
        stepInput.pStepAllocator = DAT_146542bf0;
        stepInput.uiFlags = 0;
        stepInput.uiNumThreads = uiThreads + 1;
        hkTaskGraph taskGraph;
        BSJobs::JobList* pJobList = DAT_1459db6b0->pJobList;
        {
            hkMonitorStream& stream = hkMonitorStream::getInstance();
            stream.timer("TtPhysicsStepListeners-BeforeWholePhysicsUpdate");
            {
                BSAutoReadLock listenerLock(StepListenerALock);
                for (unsigned i = 0; i < StepListenerA.size; ++i) {
                    bhkIWorldStepListener* pListener = StepListenerA[i];
                    pListener->pCollisionObjectArrays = &DAT_146542c70;
                    pListener->BeforeWholePhysicsUpdateTasks(uiThreads, taskGraph);
                    FUN_141d75410(taskGraph, pJobList, uiThreads, true, BeforeWholeUpdateStep());
                    StepListenerA[i]->BeforeWholePhysicsUpdate();
                }
            }
            stream.timer("Et");
        }
        hknpSolverData* pcollideData;
        // Q14: the listing builds the solve closure once, after the loop's zero-trip test and before the first pass
        // (the collide closure is rebuilt on every pass). A closure declared before a plain for loop is stored before
        // the test, and one declared in the body is stored on every pass, so the loop is written in its tested form.
        unsigned uiStep = 0;
        if (uiStep < uiSteps) {
        SolveStep solve = { pworld, &pcollideData };
        do {
            ++uiStep;
            float fFraction = Clamp(static_cast<float>(uiStep) * fDelta / fTotal, 0.0f, 1.0f);
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtPhysicsStepListeners-BeforeAnyPhysicsStep");
                {
                    BSAutoReadLock listenerLock(StepListenerALock);
                    for (unsigned i = 0; i < StepListenerA.size; ++i) {
                        StepListenerA[i]->BeforeAnyPhysicsStepTasks(uiThreads, taskGraph, fFraction, fDelta);
                        FUN_141d75c90(taskGraph, pJobList, uiThreads, true, BeforeAnyStep());
                        StepListenerA[i]->BeforeAnyPhysicsStep(fFraction, fDelta);
                    }
                }
                stream.timer("Et");
            }
            pcollideData = 0;
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtCollide");
                CollideStep collide = { pworld, &stepInput, &pcollideData };
                FUN_141d758f0(taskGraph, pJobList, uiThreads, true, collide);
                stream.timer("Et");
            }
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtPhysicsStepListeners-BetweenPhysicsCollideAndSolve");
                {
                    BSAutoReadLock listenerLock(StepListenerALock);
                    for (unsigned i = 0; i < StepListenerA.size; ++i) {
                        StepListenerA[i]->BetweenPhysicsCollideAndSolveTasks(uiThreads, taskGraph, pcollideData, fFraction, fDelta);
                        FUN_141d75750(taskGraph, pJobList, uiThreads, true, BetweenCollideAndSolveStep());
                        StepListenerA[i]->BetweenPhysicsCollideAndSolve(pcollideData, fFraction, fDelta);
                    }
                }
                stream.timer("Et");
            }
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtSolve");
                FUN_141d75ac0(taskGraph, pJobList, uiThreads, true, solve);
                stream.timer("Et");
            }
            {
                hkMonitorStream& stream = hkMonitorStream::getInstance();
                stream.timer("TtPhysicsStepListeners-AfterAnyPhysicsStep");
                {
                    BSAutoReadLock listenerLock(StepListenerALock);
                    for (unsigned i = 0; i < StepListenerA.size; ++i) {
                        StepListenerA[i]->AfterAnyPhysicsStepTasks(uiThreads, taskGraph, fFraction, fDelta);
                        FUN_141d755b0(taskGraph, pJobList, uiThreads, true, AfterAnyStep());
                        StepListenerA[i]->AfterAnyPhysicsStep(fFraction, fDelta);
                    }
                }
                stream.timer("Et");
            }
        } while (uiStep < uiSteps);
        }
        {
            hkMonitorStream& stream = hkMonitorStream::getInstance();
            stream.timer("TtPhysicsStepListeners-AfterWholePhysicsUpdate");
            {
                BSAutoReadLock listenerLock(StepListenerALock);
                for (unsigned i = 0; i < StepListenerA.size; ++i) {
                    StepListenerA[i]->AfterWholePhysicsUpdateTasks(uiThreads, taskGraph);
                    FUN_141d75270(taskGraph, pJobList, uiThreads, true, AfterWholeUpdateStep());
                    StepListenerA[i]->AfterWholePhysicsUpdate();
                }
            }
            stream.timer("Et");
        }
        if (!(auiUpdateFlags & 1)) {
            if (pTrapListener)
                pTrapListener->Update(fStepped);
        }
        {
            BSAutoWriteLock listenerLock(StepListenerALock);
            if (StepListenerA.data)
                StepListenerA.size = 0;
        }
        {
            BSAutoWriteLock managerLock(CharRigidBodyManagerLock);
            FUN_141dd44d0(&CharRigidBodyManager);
        }
        {
            BSAutoWriteLock managerLock(CharProxyManagerLock);
            FUN_141dd22b0(&CharProxyManager);
        }
        if (spBehaviorInterface)
            spBehaviorInterface->PostStep();
        for (CollisionObjectArray& rarray : DAT_146542c70)
            rarray.Clear();
        bUpdated = true;
    }
    if (DAT_143851fe8 > 0.0f)
        Sleep(static_cast<int>(FUN_141b12e50(0.0f, DAT_143851fe8)));
    DAT_146542c14 = bUpdated;
    rootStream.timer("Et");
    return bUpdated;
}
}   // namespace f4m_141d6ec00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
