// src/f4staging/f4blk_141370000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x141374840
namespace f4m_141374840 {
// src: PC_PDB_2019 0x141374840

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

void FUN_141b41ca0(BSFixedString* apString);
void FUN_141b41e60(BSFixedString* apString);
const char* FUN_141b41fe0(const BSFixedString* apString);

int FUN_1400431d0(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern const void* const DAT_142d8dce0[];
extern const char DAT_142d92f48[];
extern const char DAT_142d92fa0[];
extern const char DAT_142d92fb0[];
extern const char DAT_142d92fc8[];
extern const char DAT_142d92fe0[];
extern const void* const DAT_142d8dfc8[];

struct ICachedErrorMessage {
    const void* const* pVTable;
};
void FUN_14270a120(ICachedErrorMessage* apMessage);
void FUN_14270a140(ICachedErrorMessage* apMessage);

struct CachedStringErrorMessage : ICachedErrorMessage {
    explicit CachedStringErrorMessage(const char* apText)
    {
        FUN_14270a120(this);
        pVTable = DAT_142d8dce0;
        pText = apText;
        FUN_141b41ca0(&sCached);
    }
    ~CachedStringErrorMessage()
    {
        FUN_141b41e60(&sCached);
        FUN_14270a140(this);
    }
    const char* pText;
    BSFixedString sCached;
};

struct CachedBufferErrorMessage : ICachedErrorMessage {
    explicit CachedBufferErrorMessage(char* apText)
    {
        FUN_14270a120(this);
        pVTable = DAT_142d8dfc8;
        pText = apText;
        FUN_141b41ca0(&sCached);
    }
    ~CachedBufferErrorMessage()
    {
        FUN_141b41e60(&sCached);
        FUN_14270a140(this);
    }
    char* pText;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2 };
};
void FUN_14270a8f0(ErrorLogger* apLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

class BSStorage {
public:
    enum SeekMode { kSeekSet = 0 };
    BSStorage() : uiRefCount(0), pStreamBuffer(0) {}
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t auiOffset, SeekMode aeMode) const;

    uint32_t uiRefCount;
    void* pStreamBuffer;
};
uint64_t FUN_141b590e0(const BSStorage* apStorage);
void FUN_141b58ea0(BSStorage* apStorage);

extern const void* const DAT_142d92260[];

struct BSCounterStorage {
    BSCounterStorage()
    {
        pVTable = DAT_142d92260;
        uiRefCount = 0;
        pStreamBuffer = 0;
        bFlag = false;
        uiCount = 0;
        uiPosition = 0;
    }
    ~BSCounterStorage() { FUN_141b58ea0(reinterpret_cast<BSStorage*>(this)); }
    BSStorage& AsStorage() { return *reinterpret_cast<BSStorage*>(this); }

    const void* const* pVTable;
    uint32_t uiRefCount;
    void* pStreamBuffer;
    bool bFlag;
    uint64_t uiCount;
    uint64_t uiPosition;
};

class BSMemStorageHeapAllocator {
};

template <class Allocator>
class BSMemStorageAllocated : public BSStorage {
public:
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    explicit BSMemStorageAllocated(uint64_t auiSize);
    char pad20[0x38 - 0x18];
};

struct BSTObjectArenaScrapAllocBase {
    void* pAllocator;
};
void FUN_141b13830(BSTObjectArenaScrapAllocBase* apThis);

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc() { FUN_141b13830(this); }
};

void FUN_1400390c0(void* apArena);

template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char aData[N * sizeof(T)];
        Page* pNext;
    };

    class iterator {
    public:
        iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        T& operator*() const { return *pCurr; }
        bool operator!=(const iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        iterator& operator++()
        {
            ++pCurr;
            if ((char*)pCurr >= pPage->aData + sizeof(pPage->aData)) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurr = (T*)pPage->aData;
            }
            return *this;
        }

        T* pCurr;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() { FUN_1400390c0(this); }

    char* GetAddPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aData + sizeof(pCurr->aData) && pCurr->pNext)
            pPos = pCurr->pNext->aData;
        return pPos;
    }
    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? (T*)pCurrHeadPos : 0, pHead);
    }
    iterator end() const { return iterator((T*)GetAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

struct BSTScatterTableDefaultHashPolicy;
template <class T, class Policy>
class BSTSet;

class IVirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual bool ReloadType(const char* apTypeName);
    virtual void V17();
    virtual void GetScriptsToReload(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arFullReloadList);
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);
};

class IVMSaveLoadInterface {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void CleanupSave();
    virtual void CleanupLoad();
};

class GameVM;
void FUN_1413732a0(GameVM* apThis);
bool FUN_1413734e0(const GameVM* apThis);
void FUN_141373a00(GameVM* apThis);
void FUN_141376220(GameVM* apThis);
void FUN_1413762f0(GameVM* apThis);
bool FUN_1413765e0(GameVM* apThis, BSStorage& arStorage, bool abCounting);
bool FUN_141376bd0(GameVM* apThis, const BSStorage& aStorage, bool& arbFatalLoad);
void FUN_14131c310(void* apPolicy);
void FUN_14131c3d0(void* apPolicy);

class GameVM {
public:
    char pad000[0xb0];
    IVirtualMachine* pImpl;
    IVMSaveLoadInterface* pSaveLoadInterface;
    char pad0c0[0x130 - 0xc0];
    ErrorLogger kLogger;
    char pad131[0x288 - 0x131];
    char kObjectBindPolicy[0xd8];
    char pad360[0x619 - 0x360];
    bool bSaveLoad;

    void ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, bool abKeepData, uint32_t* apuiScriptsSucceeded, uint32_t* apuiScriptsFailed);
};

void GameVM::ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, bool abKeepData, uint32_t* apuiScriptsSucceeded, uint32_t* apuiScriptsFailed)
{
    MemoryContextScope scope(0x12);
    bool bsuccess = false;
    FUN_14270a8f0(&kLogger, CachedStringErrorMessage(DAT_142d92f48), ErrorLogger::kInfo);
    uint32_t uiSucceeded = 0;
    uint32_t uiFailed = 0;
    BSStorage* pStorage = 0;
    if (abKeepData) {
        FUN_1413732a0(this);
        FUN_14131c310(kObjectBindPolicy);
        bSaveLoad = true;
        FUN_141376220(this);
        if (FUN_1413734e0(this) && pSaveLoadInterface) {
            BSCounterStorage kcounterStorage;
            bsuccess = FUN_1413765e0(this, kcounterStorage.AsStorage(), true);
            pStorage = new BSMemStorageAllocated<BSMemStorageHeapAllocator>(FUN_141b590e0(&kcounterStorage.AsStorage()));
            bsuccess = bsuccess && FUN_1413765e0(this, *pStorage, false);
            pSaveLoadInterface->CleanupSave();
        }
    } else {
        bsuccess = true;
    }
    if (bsuccess) {
        FUN_1413762f0(this);
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> kfullReloadList;
        pImpl->GetScriptsToReload(akScriptFiles, kfullReloadList);
        char sbuffer[1024];
        for (BSFixedString& rname : kfullReloadList) {
            IVirtualMachine* pTypeVM = pImpl;
            const char* pName = FUN_141b41fe0(&rname);
            if (pTypeVM->ReloadType(pName)) {
                FUN_1400431d0(sbuffer, sizeof(sbuffer), DAT_142d92fa0, FUN_141b41fe0(&rname));
                IVirtualMachine* pVM = pImpl;
                pVM->PostError(CachedBufferErrorMessage(sbuffer), ErrorLogger::kInfo);
                ++uiSucceeded;
            } else {
                FUN_1400431d0(sbuffer, sizeof(sbuffer), DAT_142d92fb0, FUN_141b41fe0(&rname));
                IVirtualMachine* pVM = pImpl;
                pVM->PostError(CachedBufferErrorMessage(sbuffer), ErrorLogger::kError);
                ++uiFailed;
            }
        }
        FUN_14131c3d0(kObjectBindPolicy);
        if (abKeepData && pStorage) {
            pStorage->Seek(0, BSStorage::kSeekSet);
            bool bfatalLoad;
            bsuccess = FUN_141376bd0(this, *pStorage, bfatalLoad);
            pSaveLoadInterface->CleanupLoad();
        }
    }
    if (abKeepData)
        FUN_141373a00(this);
    delete pStorage;
    if (!bsuccess)
        FUN_14270a8f0(&kLogger, CachedStringErrorMessage(DAT_142d92fc8), ErrorLogger::kError);
    else
        FUN_14270a8f0(&kLogger, CachedStringErrorMessage(DAT_142d92fe0), ErrorLogger::kInfo);

    if (apuiScriptsSucceeded)
        *apuiScriptsSucceeded = uiSucceeded;
    if (apuiScriptsFailed)
        *apuiScriptsFailed = uiFailed;
}
}   // namespace f4m_141374840
