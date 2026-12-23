// src/f4staging/f4blk_141370000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <intrin.h>

// @f4 0x141370d60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141370d60 {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// Files the thread's allocations under one memory context for the scope's lifetime.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) { uint32_t& ctx = DAT_146a8c9c0; uiPrevious = ctx; ctx = auiContext; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString() throw();

    const char* pString;
};

template <class T, unsigned int N>
class FixedLengthMemoryManagementPol
{
public:
    T cBuffer[N];
};

// A string in a fixed buffer of N characters.
template <class T, unsigned int N, template <class, unsigned int> class MemoryManagementPol>
class BSStringT : public MemoryManagementPol<T, N>
{
public:
    BSStringT() : pString(0), usLength(0), usBufferLength(0) {}

    int SPrintF(const char* apFormat, ...);
    const T* QString() const { return pString ? pString : ""; }

    T* pString;
    unsigned short usLength;
    unsigned short usBufferLength;
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : iRefCount(0) {}

    long iRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager<T>::Acquire(pObject);
    }
    ~BSTSmartPointer() throw() { RefManager<T>::Release(pObject); }

    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// The end marker every empty scatter table points at (the word 0xDEADBEEF); each instantiation has its own.
struct BSTScatterTableSentinel
{
};

template <class Key, class Value>
struct BSTScatterTableEndMarker
{
    static const BSTScatterTableSentinel* Get();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

// An empty hash map (the scatter table's fields as the modding community names them).
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableEndMarker<Key, Value>::Get()), pEntries(0) {}

    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const BSTScatterTableSentinel* pSentinel;
    unsigned __int64 uiAllocatorPad;
    void* pEntries;
};

template <class Event>
class BSTEventSource;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

// src: modding community (member names)
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : lock(), notifying(false) {}

    InitializedSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

template <class T>
struct BSTFreeListElem;

// src: modding community (member names)
template <class T>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();

    unsigned int uiLock;
    BSTFreeListElem<T>* pFree;
};

// The pool behind a message queue: N free-list elements (out-of-line constructor).
template <class T, unsigned int N>
class BSTStaticFreeList : public BSTFreeList<T>
{
public:
    BSTStaticFreeList();

    char cElements[N * 0x10];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage) = 0;
    virtual bool TryPush(const T& arMessage) = 0;
    virtual bool Pop(T& arMessage) = 0;
    virtual bool TryPop(T& arMessage) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    BSTCommonMessageQueue() : uiLock(0) {}
    virtual ~BSTCommonMessageQueue();

    unsigned int uiLock;
};

// A message queue whose elements come from a free list (linked list with a tail pointer).
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    explicit BSTCommonLLMessageQueue(BSTFreeList<T>* apFreeList) : pFreeList(apFreeList), pHead(0), ppTail(&pHead) {}
    virtual ~BSTCommonLLMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// A singleton whose instance pointer is set by the instance's own construction.
template <class T, template <class> class Op = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { InstancePointer() = static_cast<T*>(this); }

    static T*& InstancePointer();

    char cUnk00;
};

class BSLog;
class InputEnableLayerDestroyedEvent;
struct PositionPlayerEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;

class BSStorage : public BSIntrusiveRefCounted
{
public:
    BSStorage() : pStreamBuffer(0), bUseStreamBuffer(false) {}
    virtual ~BSStorage();

    void* pStreamBuffer;
    bool bUseStreamBuffer;
};

namespace BSScript
{
struct StatsEvent;
struct LogEvent;
class IVMSaveLoadInterface;
class IVMDebugInterface;
class IClientVM
{
public:
    virtual ~IClientVM();
};

class IStackCallbackSaveInterface
{
public:
    virtual ~IStackCallbackSaveInterface();
};

class IProfilePolicy
{
public:
    virtual ~IProfilePolicy();
};

class ISavePatcherInterface
{
public:
    virtual ~ISavePatcherInterface();
};

struct IMemoryPagePolicy
{
    virtual ~IMemoryPagePolicy();
};

struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
};

class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();

    char cUnk08[0x48];
};

class IStore : public BSStorage
{
public:
    virtual ~IStore();
};

struct ILoader : public BSIntrusiveRefCounted
{
    virtual ~ILoader();
    virtual ILoader* Clone() const = 0;
    virtual void SetScriptStore(const BSTSmartPointer<IStore>& arStore) = 0;
};

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader(ILoader* apLoader) = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk40() = 0;
    virtual void Unk41() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual void Unk44() = 0;
    virtual void Unk45() = 0;
    virtual void Unk46() = 0;
    virtual void Unk47() = 0;
    virtual void Unk48() = 0;
    virtual void Unk49() = 0;
    virtual void Unk50() = 0;
    virtual void Unk51() = 0;
    virtual void Unk52() = 0;
    virtual void Unk53() = 0;
    virtual void Unk54() = 0;
    virtual void Unk55() = 0;
    virtual void Unk56() = 0;
    virtual void Unk57() = 0;
    virtual void RegisterForStatsEvent(BSTEventSink<StatsEvent>* apSink) = 0;
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal
{
// An error message kept as its value until a listener asks for the text.
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(T aValue) : kValue(aValue) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    T kValue;
    BSFixedString kMessage;
};
}

class ErrorLogger : public BSTEventSource<LogEvent>
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };

    ErrorLogger(const char* apLogName);
    virtual ~ErrorLogger();

    void PostError(const ICachedErrorMessage& arMessage, Severity aeSeverity) { PostCachedError(arMessage, aeSeverity); }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);

public:
    BSFixedString sLogName;
    BSSpinLock DataLock;
    char cThreadErrors[0x30];
};

class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy
{
public:
    SimpleAllocMemoryPagePolicy(unsigned int auiMinPageSize, unsigned int auiMaxPageSize, unsigned int auiMaxAllocatedMemory,
                                unsigned int auiMaxStackDepth);

    unsigned int uiMinPageSize;
    unsigned int uiMaxPageSize;
    unsigned int uiMaxAllocatedMemory;
    unsigned int uiMaxStackDepth;
    char cUnk18[0x18];
};

class CompiledScriptLoader : public ILoader
{
public:
    CompiledScriptLoader(ErrorLogger& arkErrorLogger, bool abLoadDebugInformation, bool abLoadDocStrings);
    virtual ILoader* Clone() const;
    virtual void SetScriptStore(const BSTSmartPointer<IStore>& arStore);

    char cUnk10[0x28];
};

bool CreateVirtualMachine(BSTSmartPointer<IVirtualMachine>& arpVM, IVMSaveLoadInterface*& arpSaveLoadInterface,
                          IVMDebugInterface*& arpDebugInterface, ErrorLogger& arkErrorLogger,
                          IMemoryPagePolicy& arkMemoryPagePolicy, IObjectHandlePolicy& arkHandlePolicy,
                          ObjectBindPolicy& arkObjectBindPolicy, IClientVM& arkClientVM,
                          IStackCallbackSaveInterface& arkStackCallbackSaveInterface, IProfilePolicy* apProfilePolicy,
                          ISavePatcherInterface& arkSavePatcherInterface);
}

class GameVM;

namespace GameScript
{
struct StatsEvent;
class DelayFunctor;

// The script log: Logs/Script, written through a BSLog.
class Logger : public BSScript::ErrorLogger
{
public:
    Logger() : BSScript::ErrorLogger("Papyrus"), sLogPath("Logs/Script"), pLog(0) {}
    virtual ~Logger();

    BSFixedString sLogPath;
    BSLog* pLog;
};

class HandlePolicy : public BSScript::IObjectHandlePolicy
{
public:
    virtual ~HandlePolicy();

    InitializedSpinLock kPersistLock;
    BSTHashMap<unsigned __int64, unsigned int> kPersistRefCount;
    BSTHashMap<unsigned __int64, bool> kTemporaryPersist;
    InitializedSpinLock kRemapLock;
    BSTHashMap<unsigned int, unsigned int> kSaveLoadRemap;
};

class ObjectBindPolicy : public BSScript::ObjectBindPolicy
{
public:
    ObjectBindPolicy();

    char cUnk50[0x88];
};

class FragmentSystem
{
public:
    FragmentSystem();

    char cUnk00[0x188];
};

class Profiler : public BSScript::IProfilePolicy
{
public:
    Profiler();

    char cUnk08[0xf8];
};

class SavePatcher : public BSScript::ISavePatcherInterface
{
public:
    virtual ~SavePatcher();
};

// Reads compiled scripts for the loader.
class Store : public BSScript::IStore
{
public:
    Store() : pFile(0), bUnk38(false), bUnk39(true) {}
    virtual ~Store();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pFile;
    BSTSmartPointer<BSStorage> spUnk28;
    BSFixedString sFileName;
    bool bUnk38;
    bool bUnk39;
};

class BasicEventHandler
{
public:
    BasicEventHandler(GameVM& arVM);
};

class CombatEventHandler
{
public:
    CombatEventHandler();
};

class CustomEventHandler
{
public:
    CustomEventHandler();
};

class DistanceEventHandler
{
public:
    DistanceEventHandler();
};

class FragmentEventHandler
{
public:
    FragmentEventHandler(GameVM* apVM);
};

class InventoryEventHandler
{
public:
    InventoryEventHandler(GameVM* apVM);
};

class LOSEventHandler
{
public:
    LOSEventHandler();
};

class MenuEventHandler
{
public:
    MenuEventHandler();
};

class SleepEventHandler
{
public:
    SleepEventHandler();
};

class TeleportEventHandler
{
public:
    TeleportEventHandler();
};

class TimerEventHandler
{
public:
    TimerEventHandler(GameVM* apVM);
};

class TrackedStatsEventHandler
{
public:
    TrackedStatsEventHandler();
};

class WaitEventHandler
{
public:
    WaitEventHandler();
};

void BindEverythingToScript(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM);
void PreloadScriptArchive(BSScript::IVirtualMachine& arVM);
}

class GameVM : public BSTSingletonSDM<GameVM>,
               public BSScript::IClientVM,
               public BSScript::IStackCallbackSaveInterface,
               public BSTEventSink<BSScript::StatsEvent>,
               public BSTEventSink<InputEnableLayerDestroyedEvent>,
               public BSTEventSink<PositionPlayerEvent>,
               public BSTEventSink<TESFormDeleteEvent>,
               public BSTEventSink<TESFormIDRemapEvent>,
               public BSTEventSink<TESInitScriptEvent>,
               public BSTEventSink<TESResolveNPCTemplatesEvent>,
               public BSTEventSink<TESUniqueIDChangeEvent>,
               public BSTEventSource<GameScript::StatsEvent>
{
public:
    typedef BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > FunctorQueue;
    typedef BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512> FunctorPool;

    GameVM();
    virtual ~GameVM();

private:
    void RegisterForAllGameEvents();

public:
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    BSScript::IVMDebugInterface* pDebugInterface;
    BSScript::SimpleAllocMemoryPagePolicy kMemoryPagePolicy;
    BSScript::CompiledScriptLoader kScriptLoader;
    GameScript::Logger kLogger;
    GameScript::HandlePolicy kHandlePolicy;
    GameScript::ObjectBindPolicy kObjectBindPolicy;
    BSTSmartPointer<BSScript::IStore> pScriptStore;
    GameScript::FragmentSystem kFragmentSystem;
    GameScript::Profiler kProfiler;
    GameScript::SavePatcher kSavePatcher;
    InitializedSpinLock kFreezeLock;
    bool bFrozen;
    InitializedSpinLock kVMTimeLock;
    unsigned int uiCurrentTime;
    unsigned int uiCurrentMenuModeTime;
    unsigned int uiCurrentGameTime;
    bool bUpdateHasBeenRun;
    bool bSaveLoad;
    FunctorPool kRenderSafeFunctorPool1;
    FunctorQueue kRenderSafeFunctorQueue1;
    FunctorPool kRenderSafeFunctorPool2;
    FunctorQueue kRenderSafeFunctorQueue2;
    FunctorPool kPostRenderFunctorPool1;
    FunctorQueue kPostRenderFunctorQueue1;
    FunctorPool kPostRenderFunctorPool2;
    FunctorQueue kPostRenderFunctorQueue2;
    InitializedSpinLock kRenderSafeQueueLock;
    FunctorQueue* pRenderSafeQueueToReadFrom;
    FunctorQueue* pRenderSafeQueueToWriteTo;
    InitializedSpinLock kPostRenderQueueLock;
    FunctorQueue* pPostRenderQueueToReadFrom;
    FunctorQueue* pPostRenderQueueToWriteTo;
    InitializedSpinLock kUserLogLock;
    BSTHashMap<BSFixedString, BSScript::ErrorLogger*> kUserLogs;
    InitializedSpinLock kStatsWarningLock;
    unsigned int uiInitialSuspendOverageTime;
    unsigned int uiInitialRunningOverageTime;
    unsigned int uiInitialStackMemoryOverageTime;
    unsigned int uiLastWarningTime;
    unsigned int uiOverflowFlags;
};

extern SettingT<INISettingCollection> fVMUpdateBudgetMS;
extern SettingT<INISettingCollection> fVMExtraTaskletBudgetMS;
extern SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS;
extern SettingT<INISettingCollection> iVMMinMemoryPageSize;
extern SettingT<INISettingCollection> iVMMaxMemoryPageSize;
extern SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes;
extern SettingT<INISettingCollection> iVMMaxStackDepth;
extern SettingT<INISettingCollection> bVMLoadDebugInfo;
extern SettingT<INISettingCollection> bVMEnableProfiling;

extern GameVM* DAT_1458d3308;   // BSTSingletonSDM<GameVM>::pinstanceS
template <> inline GameVM*& BSTSingletonSDM<GameVM>::InstancePointer() { return DAT_1458d3308; }

extern BSTScatterTableSentinel DAT_143815174;
extern BSTScatterTableSentinel DAT_14380b2ac;
extern BSTScatterTableSentinel DAT_1436cdad4;
extern BSTScatterTableSentinel DAT_1438151a0;
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, unsigned int>::Get() { return &DAT_143815174; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, bool>::Get() { return &DAT_14380b2ac; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned int, unsigned int>::Get() { return &DAT_1436cdad4; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<BSFixedString, BSScript::ErrorLogger*>::Get() { return &DAT_1438151a0; }

// The event handlers' singletons: each instance pointer (pinstanceS) and the static buffer it is built in (cBuffer).
extern GameScript::BasicEventHandler* DAT_145add3b8;
extern char DAT_145add7a0[];
extern GameScript::CombatEventHandler* DAT_145adcbb0;
extern char DAT_145add3e0[];
extern GameScript::CustomEventHandler* DAT_145adccc0;
extern char DAT_145add4b0[];
extern GameScript::DistanceEventHandler* DAT_1459da220;
extern char DAT_145add500[];
extern GameScript::FragmentEventHandler* DAT_145adcc80;
extern char DAT_145add9c0[];
extern GameScript::InventoryEventHandler* DAT_145adcde0;
extern char DAT_145adda30[];
extern GameScript::LOSEventHandler* DAT_1459da228;
extern char DAT_145add540[];
extern GameScript::MenuEventHandler* DAT_145adcf00;
extern char DAT_145add580[];
extern GameScript::SleepEventHandler* DAT_145add090;
extern char DAT_145add690[];
extern GameScript::TeleportEventHandler* DAT_145add3c0;
extern char DAT_145add6d0[];
extern GameScript::TimerEventHandler* DAT_1459da230;
extern char DAT_145addab0[];
extern GameScript::TrackedStatsEventHandler* DAT_145add3c8;
extern char DAT_145add710[];
extern GameScript::WaitEventHandler* DAT_145add3d0;
extern char DAT_145add760[];

// TESObjectREFR_Events::UnregisterForInitScript / UnregisterForFormIDRemap
void FUN_140436590(BSTEventSink<TESInitScriptEvent>* apSink);
void FUN_140435d90(BSTEventSink<TESFormIDRemapEvent>* apSink);

// src: PC_PDB_2019 0x141370d60
GameVM::GameVM()
    : kMemoryPagePolicy(iVMMinMemoryPageSize.uValue.u, iVMMaxMemoryPageSize.uValue.u, iVMMaxAllocatedMemoryBytes.uValue.u,
                        iVMMaxStackDepth.uValue.u),
      kScriptLoader(kLogger, bVMLoadDebugInfo.uValue.b, false),
      bFrozen(false),
      uiCurrentTime(0),
      uiCurrentMenuModeTime(0),
      uiCurrentGameTime(0),
      bUpdateHasBeenRun(false),
      bSaveLoad(false),
      kRenderSafeFunctorQueue1(&kRenderSafeFunctorPool1),
      kRenderSafeFunctorQueue2(&kRenderSafeFunctorPool2),
      kPostRenderFunctorQueue1(&kPostRenderFunctorPool1),
      kPostRenderFunctorQueue2(&kPostRenderFunctorPool2),
      pRenderSafeQueueToReadFrom(&kRenderSafeFunctorQueue1),
      pRenderSafeQueueToWriteTo(&kRenderSafeFunctorQueue2),
      pPostRenderQueueToReadFrom(&kPostRenderFunctorQueue1),
      pPostRenderQueueToWriteTo(&kPostRenderFunctorQueue2),
      uiInitialSuspendOverageTime(0),
      uiInitialRunningOverageTime(0),
      uiInitialStackMemoryOverageTime(0),
      uiLastWarningTime(0),
      uiOverflowFlags(0)
{
    BSScript::IProfilePolicy* pProfilePolicy = 0;
    if (bVMEnableProfiling.uValue.b)
        pProfilePolicy = &kProfiler;
    MemoryContextScope kContext(0x12);
    if (!BSScript::CreateVirtualMachine(pImpl, pSaveLoadInterface, pDebugInterface, kLogger, kMemoryPagePolicy, kHandlePolicy,
                                        kObjectBindPolicy, *this, *this, pProfilePolicy, kSavePatcher))
    {
        pImpl = 0;
        pSaveLoadInterface = 0;
        kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Unable to initialize script virtual machine"),
                          BSScript::ErrorLogger::kError);
        return;
    }

    pScriptStore = new GameScript::Store;
    kScriptLoader.SetScriptStore(pScriptStore);
    pImpl->SetLoader(&kScriptLoader);
    GameScript::BindEverythingToScript(pImpl);

    if (!DAT_145add3b8)
        DAT_145add3b8 = new (DAT_145add7a0) GameScript::BasicEventHandler(*this);
    if (!DAT_145adcbb0)
        DAT_145adcbb0 = new (DAT_145add3e0) GameScript::CombatEventHandler;
    if (!DAT_145adccc0)
        DAT_145adccc0 = new (DAT_145add4b0) GameScript::CustomEventHandler;
    if (!DAT_1459da220)
        DAT_1459da220 = new (DAT_145add500) GameScript::DistanceEventHandler;
    if (!DAT_145adcc80)
        DAT_145adcc80 = new (DAT_145add9c0) GameScript::FragmentEventHandler(this);
    if (!DAT_145adcde0)
        DAT_145adcde0 = new (DAT_145adda30) GameScript::InventoryEventHandler(this);
    if (!DAT_1459da228)
        DAT_1459da228 = new (DAT_145add540) GameScript::LOSEventHandler;
    if (!DAT_145adcf00)
        DAT_145adcf00 = new (DAT_145add580) GameScript::MenuEventHandler;
    if (!DAT_145add090)
        DAT_145add090 = new (DAT_145add690) GameScript::SleepEventHandler;
    if (!DAT_145add3c0)
        DAT_145add3c0 = new (DAT_145add6d0) GameScript::TeleportEventHandler;
    if (!DAT_1459da230)
        DAT_1459da230 = new (DAT_145addab0) GameScript::TimerEventHandler(this);
    if (!DAT_145add3c8)
        DAT_145add3c8 = new (DAT_145add710) GameScript::TrackedStatsEventHandler;
    if (!DAT_145add3d0)
        DAT_145add3d0 = new (DAT_145add760) GameScript::WaitEventHandler;

    RegisterForAllGameEvents();
    pImpl->RegisterForStatsEvent(this);
    FUN_140436590(this);
    FUN_140435d90(this);

    if (fVMUpdateBudgetMS.uValue.f > 10.0f)
        fVMUpdateBudgetMS.uValue.f = 10.0f;
    else if (!(fVMUpdateBudgetMS.uValue.f >= 0.1f))
        fVMUpdateBudgetMS.uValue.f = 0.1f;
    if (fVMExtraTaskletBudgetMS.uValue.f > 10.0f)
        fVMExtraTaskletBudgetMS.uValue.f = 10.0f;
    else if (!(fVMExtraTaskletBudgetMS.uValue.f >= 0.1f))
        fVMExtraTaskletBudgetMS.uValue.f = 0.1f;
    if (fVMPostLoadUpdateTimeMS.uValue.f > 10000.0f)
        fVMPostLoadUpdateTimeMS.uValue.f = 10000.0f;
    else if (!(fVMPostLoadUpdateTimeMS.uValue.f >= 0.1f))
        fVMPostLoadUpdateTimeMS.uValue.f = 0.1f;

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> messageBuffer;
    messageBuffer.SPrintF("Update budget: %fms (Extra tasklet budget: %fms, Load screen budget: %fms)",
                          fVMUpdateBudgetMS.uValue.f, fVMExtraTaskletBudgetMS.uValue.f, fVMPostLoadUpdateTimeMS.uValue.f);
    kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(messageBuffer.QString()), BSScript::ErrorLogger::kInfo);
    messageBuffer.SPrintF("Memory page: %u (min) %u (max) %u (max total)", kMemoryPagePolicy.uiMinPageSize,
                          kMemoryPagePolicy.uiMaxPageSize, kMemoryPagePolicy.uiMaxAllocatedMemory);
    kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(messageBuffer.QString()), BSScript::ErrorLogger::kInfo);
    messageBuffer.SPrintF("Maximum stack depth: %u", kMemoryPagePolicy.uiMaxStackDepth);
    kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(messageBuffer.QString()), BSScript::ErrorLogger::kInfo);
    kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(
                          "This is a script log only and does not contain information on any other part of the game, including crashes."),
                      BSScript::ErrorLogger::kInfo);

    GameScript::PreloadScriptArchive(*pImpl);
}
}   // namespace f4m_141370d60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
