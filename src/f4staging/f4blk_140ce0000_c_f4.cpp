// src/f4staging/f4blk_140ce0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x140cec500
namespace f4m_140cec500 {
// BGSSaveLoadThread::ExecuteTask  src: PDB 1.10.155 0x140cec500

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;

private:
    const char* data;
};

class BGSSaveLoadFile;

class BGSSaveLoadManager {
public:
    void CloseSaveFile(BGSSaveLoadFile* file, bool unk);
    void BuildSaveGameList(uint64_t unk);
    void DeleteSaveFile(const char* name, int unk, bool unk2);

    uint8_t unk00[0xd8];
    uint64_t unkD8;
    uint8_t unkE0[0x50];
    BGSSaveLoadFile* currentFile;
};

extern BGSSaveLoadManager* DAT_145a735c8;

class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility& QInstance();

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Execute();
};

struct Task {
    Task() : op(0), file(0), callback(0) {}

    uint32_t op;
    BGSSaveLoadFile* file;
    void (*callback)(bool);
    BSFixedString name;
};

struct TaskQueue {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetTask(Task* task);
};

struct BGSSaveLoadThread {
    uint8_t unk00[0x51];
    bool busy;
    uint8_t unk52[0x2e];
    TaskQueue queue;
};

void FUN_140cec500(BGSSaveLoadThread* self)
{
    self->busy = true;

    Task task;

    while (self->queue.GetTask(&task)) {
        uint32_t op = task.op;
        bool closed = false;
        bool deleteFile = false;

        if (op & 1) {
            if (task.file != DAT_145a735c8->currentFile) {
                DAT_145a735c8->CloseSaveFile(task.file, true);
            }
            closed = true;
            deleteFile = closed;
        } else if (op & 2) {
            if (task.file != DAT_145a735c8->currentFile) {
                DAT_145a735c8->CloseSaveFile(task.file, true);
            }
            closed = true;
            deleteFile = closed;
        } else if (op & 4) {
            DAT_145a735c8->BuildSaveGameList(DAT_145a735c8->unkD8);
            closed = true;
        } else if (op & 8) {
            BSSaveDataSystemUtility::QInstance().Execute();
        }

        if (closed) {
            if (task.name.QLength() != 0) {
                DAT_145a735c8->DeleteSaveFile(task.name.QString(), -1, deleteFile);
            }
        }

        if (task.callback) {
            task.callback(closed);
        }
    }

    self->busy = false;
}
}   // namespace f4m_140cec500

// @f4 0x140cec640
namespace f4m_140cec640 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SaveArray {
    SaveArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the manager's maps.  src: reasoned
extern uint32_t DAT_143789d24;
extern uint32_t DAT_143789d28;
extern uint32_t DAT_1436dba00;

// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
// A thread of the engine.  src: PC_PDB_2019 (class name)
class BSThread {
public:
    // The stack size of a new thread.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum StackSize {
        kStackSize_32K = 0x8000
    };
    virtual ~BSThread();
    // src: PC_PDB_2019 (bound names)
    bool Initialize(StackSize stackSize, const char* name);
    void SetThreadPriority(int priority);
};
// The thread that writes and reads save games.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadThread : public BSThread {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadThread();
    virtual ~BGSSaveLoadThread();
    uint8_t pad08[0x58];
};

// Receives events of one type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace SPECIALMenuEvent {
    // The player renamed the character.  src: PC_PDB_2019 (struct name)
    struct NameChangedEvent;
}
namespace PlayerDifficultySettingChanged {
    // The player changed the difficulty.  src: PC_PDB_2019 (struct name)
    struct Event;
}
// SPECIALMenuEvent::UnregisterSink, which the Buffout 4 PDB calls RegisterSink(BSTEventSink<NameChangedEvent>*)
// src: PC_PDB_2019 0x140bb8650
void FUN_140bb8650(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* sink);
// PlayerDifficultySettingChanged::UnregisterSink, which the Buffout 4 PDB calls RegisterSink(BSTEventSink<Event>*)
// src: PC_PDB_2019 0x140e96820
void FUN_140e96820(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
// The anonymous-namespace player ID updater, the sink that watches the difficulty.  src: PC_PDB_2019 (data name)
extern BSTEventSink<PlayerDifficultySettingChanged::Event> DAT_143789d18;

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// A save game image for the system's save utility.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSSaveDataSystemUtilityImage {
    BSSaveDataSystemUtilityImage() : pBuffer(0), uiSize(0), pFileName(0) {}
    void* pBuffer;
    uint32_t uiSize;
    const char* pFileName;
};
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
class BGSSaveLoadFileEntry;
class BGSSaveLoadFile;
class NiTexture;

// Writes and loads save games.  src: PC_PDB_2019 (class name, base and layout)
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadManager();
    virtual ~BGSSaveLoadManager();

    SaveArray SaveGameListA;                                // +08  (of BGSSaveLoadFileEntry pointers)
    bool bIsSaveListBuilt;                                  // +20
    uint32_t iSaveGameCount;                                // +24
    uint32_t iCurrentSaveGameNumber;                        // +28
    uint64_t SaveGameListBuildID;                           // +30
    uint32_t uiCurrentAutoSaveNumber;                       // +38
    bool bSimulatedMode;                                    // +3C
    bool bAutosaveDisabledForDiskspace;                     // +3D
    uint32_t uiQueuedTasks;                                 // +40
    uint32_t SaveOperationDelayCounter;                     // +44
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;               // +48
    uint64_t uiLastSaveTime;                                // +50
    bool bSavingAllowed;                                    // +58
    char* pMostRecentSaveGame;                              // +60
    int32_t iMostRecentSaveGameDeviceID;                    // +68
    BSTHashMap<&DAT_143789d24> PlayerIDNameMap;             // +70  (uint64_t to BSFixedString)
    BSTHashMap<&DAT_143789d28> EditorIdLocationMap;         // +A0  (BSFixedString to BSFixedString)
    uint64_t CurrentPlayerID;                               // +D0
    uint64_t DisplayPlayerID;                               // +D8
    BSFixedString SavefileNameToDelete;                     // +E0
    BSTHashMap<&DAT_1436dba00> AutosaveFileNames;           // +E8  (uint32_t to BSFixedString)
    BSFixedString QuicksaveFileName;                        // +118
    BSFixedString ExitsaveFileName;                         // +120
    bool bHasSaveData;                                      // +128
    BGSSaveLoadFile* pSaveLoadFile;                         // +130
    bool bReturnedFromSysUtil;                              // +138
    bool bSysUtilLoadDataComplete;                          // +139
    void (*pSysUtilSaveCompleteCallback)();                 // +140
    void (*pSysUtilLoadCompleteCallback)();                 // +148
    BSSaveDataSystemUtilityImage SaveDataCreateImage;       // +150
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;   // +168
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;  // +180
    NiPointer<NiTexture> spScreenshot;                      // +198
    uint8_t pad1A0[0x60];                                   // +1A0
    BGSSaveLoadThread SaveLoadTasksThread;                  // +200
};

// Builds the manager, registers it for name and difficulty changes and starts its thread.
// src: PC_PDB_2019 0x140cec640
BGSSaveLoadManager::BGSSaveLoadManager()
    : bIsSaveListBuilt(false), iSaveGameCount(0), iCurrentSaveGameNumber(0), SaveGameListBuildID(0),
      uiCurrentAutoSaveNumber(0), bSimulatedMode(false), bAutosaveDisabledForDiskspace(false), uiQueuedTasks(0),
      SaveOperationDelayCounter(0), pQueuedEntryToLoad(0), bSavingAllowed(true), pMostRecentSaveGame(0),
      iMostRecentSaveGameDeviceID(-1), CurrentPlayerID(0), DisplayPlayerID(0), SavefileNameToDelete(0),
      bHasSaveData(false), pSaveLoadFile(0), bReturnedFromSysUtil(true), bSysUtilLoadDataComplete(false),
      pSysUtilSaveCompleteCallback(0), pSysUtilLoadCompleteCallback(0)
{
    FUN_140bb8650(this);
    FUN_140e96820(&DAT_143789d18);
    uiLastSaveTime = GetTickCount64();
    SaveLoadTasksThread.Initialize(BSThread::kStackSize_32K, "SaveLoad thread");
    SaveLoadTasksThread.SetThreadPriority(-1);
}
}   // namespace f4m_140cec640

// @f4 0x140cec800
namespace f4m_140cec800 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(c);
    }

    void CheckDelete(const long& c)
    {
        if (c == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class NiTexture : public NiRefObject
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& key, const typename Traits::key_type& value);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

private:
    template <class Func>
    void KillTable(Func& func, bool bFree);

    uint64_t pad00[5];
};

typedef BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8>
    FixedStringTraits;

template <>
inline BSTScatterTableBase<FixedStringTraits>::~BSTScatterTableBase()
{
    KillTable(NoOpFunctor, true);
}

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

template <class Key, class Value>
class BSTHashMap
{
public:
    uint64_t pad00;
    BSTScatterTable<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
        kTable;
};

class BSThread
{
public:
    virtual ~BSThread();

    unsigned char pad08[0x50 - 0x08];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}

    struct Count
    {
        ~Count() { uiCount = 0; }

        uint64_t uiCount;
    };

    unsigned char pad08[0x680 - 0x08];
    Count kCount;
    unsigned char pad688[0x700 - 0x688];
};

class BSWin32Handle
{
public:
    ~BSWin32Handle() { CloseHandle(hHandle); }

    HANDLE hHandle;
};

class __declspec(novtable) BGSSaveLoadThread : public BSThread
{
public:
    struct AsyncRequest
    {
    };

    ~BGSSaveLoadThread() { bRunning = false; }

    bool bRunning;
    BSWin32Handle kRequestEvent;
    unsigned char pad60[0x80 - 0x60];
    BSTMessageQueue<AsyncRequest> RequestQueue;
};

namespace SPECIALMenuEvent
{
struct NameChangedEvent;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

void FUN_140bb8680(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* pSink);
void FUN_140e96850(void* pSink);

extern char DAT_143789d18[];

class BGSSaveLoadFileEntry;
class BGSSaveLoadFile;

inline void BSFree(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& rArray, bool bDelete);

struct BSSaveDataSystemUtilityImage
{
    unsigned char pad00[0x18];
};

// src: PC_PDB_2019 0x140cec800
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
{
public:
    virtual ~BGSSaveLoadManager();

    BSTArray<BGSSaveLoadFileEntry*> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    unsigned __int64 SaveGameListBuildID;
    unsigned int uiCurrentAutoSaveNumber;
    bool bSimulatedMode;
    bool bAutosaveDisabledForDiskspace;
    unsigned int uiQueuedTasks;
    unsigned int SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    unsigned __int64 uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    BSTHashMap<unsigned __int64, BSFixedString> PlayerIDNameMap;
    BSTHashMap<BSFixedString, BSFixedString> EditorIdLocationMap;
    unsigned __int64 CurrentPlayerID;
    unsigned __int64 DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    BSTHashMap<unsigned int, BSFixedString> AutosaveFileNames;
    BSFixedString QuicksaveFileName;
    BSFixedString ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile* pSaveLoadFile;
    bool bReturnedFromSysUtil;
    bool bSysUtilLoadDataComplete;
    void* pSysUtilSaveCompleteCallback;
    void* pSysUtilLoadCompleteCallback;
    BSSaveDataSystemUtilityImage SaveDataCreateImage;
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;
    NiPointer<NiTexture> spScreenshot;
    unsigned char pad1a0[0x200 - 0x1a0];
    BGSSaveLoadThread SaveLoadTasksThread;
};

BGSSaveLoadManager::~BGSSaveLoadManager()
{
    FUN_140bb8680(this);
    FUN_140e96850(DAT_143789d18);
    ClearArray<BGSSaveLoadFileEntry, BSTArrayHeapAllocator>(SaveGameListA, true);
    bIsSaveListBuilt = false;
    iSaveGameCount = 0;
    BSFree(pMostRecentSaveGame);
}
}   // namespace f4m_140cec800

// @f4 0x140cec960
namespace f4m_140cec960 {
// src: PC_PDB_2019 0x140cec960


enum MEM_CONTEXT {
    MEM_CONTEXT_SAVELOAD = 0x58
};

// Thread-local active memory allocation context (.tls + 0x9c0).
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

struct AutoMemContext {
    AutoMemContext(MEM_CONTEXT eNewContext) {
        m_eOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = eNewContext;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = m_eOldContext;
    }

    MEM_CONTEXT m_eOldContext;
};

class BSSaveDataSystemUtility {
public:
    enum RESULT {};

    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual uint32_t vslot05(const char* apName, uint64_t a2, uint64_t a3);

    static BSSaveDataSystemUtility& QInstance();

    // Unmodeled base/utility members up to callback pointers at +0x268..+0x278.
    uint64_t m_sysUtilState[0x260 / 8];
    void (*pSysUtilDeleteCompleteCallback)(RESULT);
    uint64_t (*pSysUtilSaveIdCallback)(const char*);
    void (*pSysUtilLoadNameCallback)(uint64_t, BSFixedString&);
};

class BGSSaveLoadFile;
class BGSSaveLoadFileEntry;
class NiTexture;

template <class T>
struct BGSSaveArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Layout matches PC_PDB_2019 (offsets 8..296, total size 0x980 / 2432 bytes).
class BGSSaveLoadManager {
public:
    BGSSaveLoadManager();
    static void Create();

protected:
    static void SysUtilDeleteCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult);

public:
    void* vtbl; // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
    BGSSaveArray<BGSSaveLoadFileEntry*> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    uint64_t SaveGameListBuildID;
    unsigned int uiCurrentAutoSaveNumber;
    bool bSimulatedMode;
    bool bAutosaveDisabledForDiskspace;
    unsigned int uiQueuedTasks;
    unsigned int SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    uint64_t uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    uint64_t PlayerIDNameMap[6];
    uint64_t EditorIdLocationMap[6];
    uint64_t CurrentPlayerID;
    uint64_t DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    uint64_t AutosaveFileNames[6];
    BSFixedString QuicksaveFileName;
    BSFixedString ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile* pSaveLoadFile;
    bool bReturnedFromSysUtil;
    bool bSysUtilLoadDataComplete;
    void* pSysUtilSaveCompleteCallback;
    void* pSysUtilLoadCompleteCallback;
    uint64_t SaveDataCreateImage[3];
    uint64_t SaveDataBackgroundImage[3];
    uint64_t SaveDataIconEncodedImage[3];
    NiTexture* spScreenshot;
    uint64_t SaveLoadTasksThread[(2432 - 416) / 8];
};

extern BGSSaveLoadManager* DAT_145a735c8;
// 0-arg vslot +0x98 thunk (/OPT:ICF-folded with ValidateUserAsync at 0x14292c1c0).
extern bool FUN_14292c1c0(BSSaveDataSystemUtility*);
extern uint64_t FUN_140cf3350(const char*);
extern void FUN_140cf33f0(uint64_t, BSFixedString&);

void BGSSaveLoadManager::Create() {
    AutoMemContext memCtx(MEM_CONTEXT_SAVELOAD);

    void* pMem = MemoryManager::Instance().Allocate(sizeof(BGSSaveLoadManager), 0, false);
    if (pMem) {
        DAT_145a735c8 = new (pMem) BGSSaveLoadManager();
    } else {
        DAT_145a735c8 = 0;
    }

    DAT_145a735c8->bHasSaveData =
        (FUN_14292c1c0(&BSSaveDataSystemUtility::QInstance()) &&
         BSSaveDataSystemUtility::QInstance().vslot05("-SAVE-", 0, 0) != 0) ? true : false;

    BSSaveDataSystemUtility::QInstance().pSysUtilDeleteCompleteCallback =
        &BGSSaveLoadManager::SysUtilDeleteCompleteCallback;
    BSSaveDataSystemUtility::QInstance().pSysUtilSaveIdCallback = &FUN_140cf3350;
    BSSaveDataSystemUtility::QInstance().pSysUtilLoadNameCallback = &FUN_140cf33f0;
}
}   // namespace f4m_140cec960
