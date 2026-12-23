// src/f4staging/f4blk_140d30000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <string.h>
#include <intrin.h>

// @f4 0x140d35c10
namespace f4m_140d35c10 {
// src: PC_PDB_2019 0x140d35c10

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { FUN_141b10fd0(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct PositionPlayerEvent;
struct BGSFootstepEvent;
struct Actor;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ScrapHeap {
public:
    ScrapHeap(size_t auiMaxSize, size_t auiPageSize);
    virtual ~ScrapHeap();
    static uint32_t QMaxMemory();

    char pad08[0x88];
};

struct BSPackedTask {
    char data[0x80];
};

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    BSTCommonMessageQueue() : uiLock(0) {}

    uint32_t uiLock;
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T> {
public:
    struct Node;

    BSTCommonScrapHeapMessageQueue(ScrapHeap* apHeap) : pHeap(apHeap), pHead(0), ppTail(&pHead) {}
    virtual ~BSTCommonScrapHeapMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    ScrapHeap* pHeap;
    Node* pHead;
    Node** ppTail;
};

class BSPackedTaskQueue {
public:
    typedef void (*UnpackFunc)(const BSPackedTask&);

    BSPackedTaskQueue(ScrapHeap* apHeap, UnpackFunc apUnpackFunc) : kQueue(apHeap), pUnpackFunc(apUnpackFunc) {}

    BSTCommonScrapHeapMessageQueue<BSPackedTask> kQueue;
    UnpackFunc pUnpackFunc;
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    static void Instantiate(BSPackedTaskQueue& arQueue, BSPackedTaskQueue& arSecondaryQueue);
};

namespace DrawWorld {
    void Init();
}

namespace BSMusicManager {
    void InitSDM();
}

namespace BGSAudioMonitors {
    void InitSDM();
}

namespace RadioManager {
    void InitSDM();
}

void SetThreadName(unsigned long auiThreadID, const char* const apName);

class TESPageCache;

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent> {
public:
    BGSImpactManager();
    virtual int ProcessEvent(const BGSFootstepEvent& arEvent, void* apSource);
};

class BGSFootstepManager {
public:
    BGSFootstepManager();
    virtual ~BGSFootstepManager();

    BSTEventSource<BGSFootstepEvent> FootstepEventSource;
};

extern BGSFootstepManager* DAT_145aa4718;
extern BGSImpactManager* DAT_1459da120;
extern char DAT_145ab39e0[];
extern char DAT_145ac60a0[];

struct BSSaveDataSystemUtilityImage {
    BSSaveDataSystemUtilityImage() : pData(0), uiSize(0), pTexture(0) {}

    void* pData;
    uint32_t uiSize;
    void* pTexture;
};

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    Main(HWND__* ahWnd, HINSTANCE__* ahInstance);
    virtual ~Main();
    virtual int ProcessEvent(const PositionPlayerEvent& arEvent, void* apSource);

    void Main_AudioInit();

    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    uint32_t uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    uint32_t iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache* pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

Main::Main(HWND__* ahWnd, HINSTANCE__* ahInstance)
    : PackedTaskHeap(ScrapHeap::QMaxMemory(), 0x10000),
      TaskQueue(&PackedTaskHeap, TaskQueueInterface::TaskUnpackFunc),
      SecondaryPackedTaskHeap(ScrapHeap::QMaxMemory(), 0x10000),
      SecondaryTaskQueue(&SecondaryPackedTaskHeap, TaskQueueInterface::TaskUnpackFunc),
      pPageCache(0),
      bInMenuMode(false),
      bInDialog(false),
      bRenderingMenuBG(false),
      bSignOutPending(false)
{
    uiLocalMapRenderDelay = 0;
    bQuitGame = false;
    bResetGame = false;
    bFullReset = false;
    bGameActive = false;
    bOnIdle = false;
    bReloadContent = false;
    bFreezeTime = false;
    bFreezeNextFrame = false;
    DrawWorld::Init();
    TaskQueueInterface::Instantiate(TaskQueue, SecondaryTaskQueue);
    iThreadID = GetCurrentThreadId();
    hWnd = ahWnd;
    hInstance = ahInstance;
    SetThreadName(iThreadID, "Main");
    {
        MemoryContextScope context(0x2f);
        if (!DAT_145aa4718)
            DAT_145aa4718 = new (DAT_145ab39e0) BGSFootstepManager;
        if (!DAT_1459da120)
            DAT_1459da120 = new (DAT_145ac60a0) BGSImpactManager;
        DAT_145aa4718->FootstepEventSource.RegisterSink(DAT_1459da120);
    }
    {
        MemoryContextScope context(0x2e);
        Main_AudioInit();
        BSMusicManager::InitSDM();
        BGSAudioMonitors::InitSDM();
        RadioManager::InitSDM();
    }
}
}   // namespace f4m_140d35c10

// @f4 0x140d35e60
namespace f4m_140d35e60 {
// src: PC_PDB_2019 0x140d35e60

void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { FUN_141b11250(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        if (this->data) {
            Deallocate();
            size = 0;
        }
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* pObject;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

struct PositionPlayerEvent;
struct BGSFootstepEvent;
struct Actor;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ScrapHeap {
public:
    virtual ~ScrapHeap();

    char pad08[0x88];
};

struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(*this)); }

    char data[0x80];
};

template <class T>
class BSTCommonScrapHeapMessageQueue {
public:
    virtual ~BSTCommonScrapHeapMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    char pad08[0x28];
};

class BSPackedTaskQueue {
public:
    ~BSPackedTaskQueue() {
        BSPackedTask task;
        while (kQueue.TryPop(task)) {
        }
    }

    BSTCommonScrapHeapMessageQueue<BSPackedTask> kQueue;
};

class TESPageCache {
public:
    ~TESPageCache();
    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent> {
public:
    virtual ~BGSImpactManager();
};

class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();

    BSTEventSource<BGSFootstepEvent> FootstepEventSource;
};

extern BGSFootstepManager* DAT_145aa4718;
extern BGSImpactManager* DAT_1459da120;
extern void* DAT_145aa4168;
extern void* DAT_145aa41d8;
extern void* DAT_145aa4248;
extern NiPointer<NiRefObject> DAT_145aa4358;
extern NiPointer<NiRefObject> DAT_145aa4370;
extern NiPointer<NiRefObject> DAT_145aa4378;
extern NiPointer<NiRefObject> DAT_145aa4380;

class ArchiveManager {
public:
    static void CloseAll();
};

namespace BGSAnimSoundStateManager {
    void KillSDM();
}

class TaskQueueInterface {
public:
    static void Shutdown();
};

namespace DrawWorld {
    void Shutdown();
}

struct BSSaveDataSystemUtilityImage {
    char pad00[0x18];
};

struct HWND__;
struct HINSTANCE__;

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~Main();
    virtual int ProcessEvent(const PositionPlayerEvent& arEvent, void* apSource);

    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    uint32_t uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    uint32_t iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache* pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

Main::~Main()
{
    ArchiveManager::CloseAll();
    DAT_145aa4168 = 0;
    DAT_145aa41d8 = 0;
    DAT_145aa4248 = 0;
    DAT_145aa4718->FootstepEventSource.UnregisterSink(DAT_1459da120);
    if (DAT_145aa4718) {
        DAT_145aa4718->~BGSFootstepManager();
        DAT_145aa4718 = 0;
    }
    if (DAT_1459da120) {
        DAT_1459da120->~BGSImpactManager();
        DAT_1459da120 = 0;
    }
    BGSAnimSoundStateManager::KillSDM();
    DAT_145aa4358 = 0;
    DAT_145aa4370 = 0;
    DAT_145aa4378 = 0;
    DAT_145aa4380 = 0;
    TaskQueueInterface::Shutdown();
    DrawWorld::Shutdown();
    delete pPageCache;
}
}   // namespace f4m_140d35e60
