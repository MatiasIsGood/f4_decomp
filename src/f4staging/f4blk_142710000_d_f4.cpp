// src/f4staging/f4blk_142710000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x14271d350
namespace f4m_14271d350 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" bool FUN_14271d880(uint32_t size, void* outPage);

struct AutoMemContext_14271d350 {
    explicit AutoMemContext_14271d350(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_14271d350() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

struct LockGuard_14271d350 {
    explicit LockGuard_14271d350(BSSpinLock* l) : lock(l) {
        lock->Lock();
    }
    ~LockGuard_14271d350() {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

namespace BSScript {
class MemoryPage;
template <class T, class Alloc> class BSTSmartPointer {
public:
    T* ptr;
};
}
struct BSTSmartPointerAutoPtr {};

namespace BSScript {
class IMemoryPagePolicy {
public:
    enum AllocationStatus {
        ALLOC_SUCCESS = 0,
        ALLOC_FAILURE = 1,
        ALLOC_LIMIT_EXCEEDED = 2
    };
    enum NewPageStrategy {
        STRATEGY_DEFAULT = 0,
        STRATEGY_IGNORE_LIMIT = 1
    };
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void DisposePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& apPage);
};

class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy {
public:
    uint32_t uiMinPageSizeC;
    uint32_t uiMaxPageSizeC;
    uint32_t uiMaxAllocatedMemoryC;
    uint32_t MaxStackDepthC;
    bool bIgnoreMemoryLimit;
    bool bOutOfMemory;
    uint8_t unk1a[2];
    BSSpinLock kDataLock;
    uint32_t uiCurrentMemorySize;
    uint32_t uiMaxAdditionalAllocations;

    virtual AllocationStatus AllocatePage(uint32_t auiSizeInBytes, NewPageStrategy aeStrategy, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& apNewPage);
};

// src: PC_PDB_2019 0x14271d350
IMemoryPagePolicy::AllocationStatus SimpleAllocMemoryPagePolicy::AllocatePage(uint32_t auiSizeInBytes, NewPageStrategy aeStrategy, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& apNewPage) {
    AutoMemContext_14271d350 ctx(0x12);
    AllocationStatus status = ALLOC_SUCCESS;
    DisposePage(apNewPage);
    LockGuard_14271d350 guard(&kDataLock);
    uint32_t sz = (auiSizeInBytes > uiMinPageSizeC) ? auiSizeInBytes : uiMinPageSizeC;
    if (uiMaxAllocatedMemoryC > uiCurrentMemorySize && (uiMaxAllocatedMemoryC - uiCurrentMemorySize) >= sz) {
        if (FUN_14271d880(sz, &apNewPage)) {
            uiCurrentMemorySize += sz;
        } else {
            status = ALLOC_FAILURE;
        }
        bOutOfMemory = (status != ALLOC_SUCCESS);
    } else {
        bool outOfMem = false;
        if (aeStrategy != STRATEGY_IGNORE_LIMIT && !bIgnoreMemoryLimit) {
            status = ALLOC_LIMIT_EXCEEDED;
            outOfMem = true;
        } else {
            bOutOfMemory = bIgnoreMemoryLimit;
            if (FUN_14271d880(sz, &apNewPage)) {
                uiCurrentMemorySize += sz;
                uint32_t excess = uiCurrentMemorySize - uiMaxAllocatedMemoryC;
                uiMaxAdditionalAllocations = (uiMaxAdditionalAllocations > excess) ? uiMaxAdditionalAllocations : excess;
            } else {
                status = ALLOC_FAILURE;
                outOfMem = true;
            }
        }
        if (outOfMem) {
            bOutOfMemory = true;
        }
    }
    return status;
}
}
}   // namespace f4m_14271d350

// @f4 0x14271d4b0
namespace f4m_14271d4b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // the thread's memory-context id

// Saves the thread's memory-context id, sets a new one and restores it on exit.
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiSavedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSavedContext; }
    uint32_t uiSavedContext;
};

template <class T>
struct BSTSmartPointerAutoPtr;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSScript {
class MemoryPage;

struct IMemoryPagePolicy {
    enum AllocationStatus {
        kAllocSuccess = 0,
        kAllocFailed = 1,
        kAllocNoMemory = 2
    };

    virtual ~IMemoryPagePolicy();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual AllocationStatus GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& arPage) = 0;
    virtual void Unk_05();

protected:
    static bool CreatePage(uint32_t auiPageSize, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& arPage);
};

class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy {
public:
    virtual AllocationStatus GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& arPage);

    const uint32_t uiMinPageSizeC;         // +0x08
    const uint32_t uiMaxPageSizeC;         // +0x0c
    const uint32_t uiMaxAllocatedMemoryC;  // +0x10
    const uint32_t MaxStackDepthC;         // +0x14
    bool bIgnoreMemoryLimit;               // +0x18
    bool bOutOfMemory;                     // +0x19
    BSSpinLock kDataLock;                  // +0x1c
    uint32_t uiCurrentMemorySize;          // +0x24
    uint32_t uiMaxAdditionalAllocations;   // +0x28
};
}

// src: PC_PDB_2019 0x14271d4b0
BSScript::IMemoryPagePolicy::AllocationStatus BSScript::SimpleAllocMemoryPagePolicy::GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& apNewPage)
{
    MemoryContextScope kContext(0x12);
    AllocationStatus eStatus = kAllocSuccess;
    Unk_05();
    {
        BSAutoLock<BSSpinLock> kLock(kDataLock);
        uint32_t uiPageSize = uiMaxAllocatedMemoryC - uiCurrentMemorySize;
        if (uiMaxPageSizeC < uiPageSize)
            uiPageSize = uiMaxPageSizeC;
        if (uiPageSize) {
            if (CreatePage(uiPageSize, apNewPage))
                uiCurrentMemorySize += uiPageSize;
            else
                eStatus = kAllocFailed;
        } else {
            eStatus = kAllocNoMemory;
        }
    }
    return eStatus;
}
}   // namespace f4m_14271d4b0

// @f4 0x14271da00
namespace f4m_14271da00 {
// src: PC_PDB_2019 0x14271da00

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew) {
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            }
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
                delete pOld;
            }
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript {
class ErrorLogger;

class IStore {
public:
    virtual ~IStore();

    unsigned int uiRefCount;
};

namespace Internal {
class ReadableStringTable {
public:
    ReadableStringTable();

    unsigned char unknown0[0x18];
};
}

struct ILoader {
    virtual ILoader* Clone() const = 0;
};

class CompiledScriptLoader : public ILoader {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings)
        : rErrorHandler(arErrorHandler), ucFileMajorVersion(0), ucFileMinorVersion(0), ucLoadFlags(0)
    {
        if (abLoadDebugInfo) {
            ucLoadFlags |= 1;
        }
        if (abLoadDocStrings) {
            ucLoadFlags |= 2;
        }
    }
    virtual ILoader* Clone() const;
    bool GetLoadDebugInformation() const { return (ucLoadFlags & 1) != 0; }
    bool GetLoadDocStrings() const { return GetLoadDebugInformation() && (ucLoadFlags & 2) != 0; }

    ErrorLogger& rErrorHandler;                                                // 0x08
    BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount> pScriptStore;    // 0x10
    Internal::ReadableStringTable StringTable;                                 // 0x18
    unsigned char ucFileMajorVersion;                                          // 0x30
    unsigned char ucFileMinorVersion;                                          // 0x31
    unsigned char ucLoadFlags;                                                 // 0x32
};

ILoader* CompiledScriptLoader::Clone() const
{
    MemoryContextScope Context(0x15);
    CompiledScriptLoader* pClone = new CompiledScriptLoader(rErrorHandler, GetLoadDebugInformation(), GetLoadDocStrings());
    pClone->pScriptStore = pScriptStore;
    return pClone;
}
}
}   // namespace f4m_14271da00

// @f4 0x14271db70
namespace f4m_14271db70 {
// BSScript::CompiledScriptLoader::GetClass: loads the named compiled script into arUnlinkedClass under the script
// loader memory context. Notes the thread's error/fatal counts, clears the class, opens the script through the
// store (fatal error if there is no store or it cannot be opened), reads header, string table, debug info, user
// flags and the object, then clears the string table and closes the store. Succeeds only if every step worked and
// no new errors or fatal errors were posted meanwhile.
// No exception frame in the game: builds without /EHsc.
// Q14: the CachedErrorMessageImpl<lambda_de202769c8cb78fbd5d5b701638899ab> / <lambda_2f1b5f214f0a62905ff748180067474c>
// vtables cannot bind by name (VC2012 lambda hashes depend on the source path), so novtable stand-ins install
// extern DAT_14307d2c0 / DAT_14307d2d8 as the vptr (user OK 2026-12-03).

extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext {
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};

class ReadableStringTable {
public:
    void Clear();

    void* pData[3];   // 00
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    unsigned int GetThreadErrorCount() const;
    unsigned int GetThreadFatalCount() const;

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IStore {
public:
    virtual ~IStore();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual bool Open(const char* apFileName);   // 30
    virtual void Close();                        // 38
};

namespace UnlinkedTypes {
struct Object {
    void ClearClassInfo();
};
}

class ILoader {
public:
    virtual ~ILoader();
};

class CompiledScriptLoader : public ILoader {
public:
    virtual bool GetClass(const char* asName, UnlinkedTypes::Object& arUnlinkedClass);

protected:
    bool ReadHeader(UnlinkedTypes::Object& arUnlinkedClass);
    bool ReadStringTable();
    bool ReadDebuggingInfo(UnlinkedTypes::Object& arUnlinkedClass, const BSFixedString& asName);
    bool ReadUserFlagInfo(UnlinkedTypes::Object& arUnlinkedClass);
    bool FindObject(UnlinkedTypes::Object& arUnlinkedClass, const BSFixedString& asName);

    ErrorLogger& rErrorHandler;                    // 08
    BSTSmartPointer<IStore> pScriptStore;          // 10
    Internal::ReadableStringTable StringTable;     // 18
    unsigned char ucFileMajorVersion;              // 30
    unsigned char ucFileMinorVersion;              // 31
    unsigned char ucLoadFlags;                     // 32
};
}

extern const void* const DAT_14307d2c0[];   // vtable of CachedErrorMessageImpl<lambda_de202769c8cb78fbd5d5b701638899ab>
extern const void* const DAT_14307d2d8[];   // vtable of CachedErrorMessageImpl<lambda_2f1b5f214f0a62905ff748180067474c>

namespace BSScript {
// the "no script store" lambda's closure: [&asName]
struct NoStoreErrorClosure_14271db70 {
    NoStoreErrorClosure_14271db70(const char*& arName) : asName(arName) {}
    static const void* const* Vtable() { return DAT_14307d2c0; }
    const char*& asName;
};
// the "cannot open" lambda's closure: [&asName]
struct OpenErrorClosure_14271db70 {
    OpenErrorClosure_14271db70(const char*& arName) : asName(arName) {}
    static const void* const* Vtable() { return DAT_14307d2d8; }
    const char*& asName;
};
}

// src: PC_PDB_2019 0x14271db70
bool BSScript::CompiledScriptLoader::GetClass(const char* asName, UnlinkedTypes::Object& arUnlinkedClass) {
    AutoMemContext kContext(0x15);
    const unsigned int uiErrorCount = rErrorHandler.GetThreadErrorCount();
    const unsigned int uiFatalCount = rErrorHandler.GetThreadFatalCount();
    arUnlinkedClass.ClearClassInfo();
    bool bResult = true;
    if (!pScriptStore) {
        rErrorHandler.PostError(NoStoreErrorClosure_14271db70(asName), ErrorLogger::kFatal);
        bResult = false;
    } else if (!pScriptStore->Open(asName)) {
        rErrorHandler.PostError(OpenErrorClosure_14271db70(asName), ErrorLogger::kFatal);
        bResult = false;
    }
    BSFixedString sName(asName);
    bResult = bResult && ReadHeader(arUnlinkedClass) && ReadStringTable() && ReadDebuggingInfo(arUnlinkedClass, sName) &&
              ReadUserFlagInfo(arUnlinkedClass) && FindObject(arUnlinkedClass, sName);
    StringTable.Clear();
    if (pScriptStore)
        pScriptStore->Close();
    bResult = bResult && rErrorHandler.GetThreadErrorCount() == uiErrorCount && rErrorHandler.GetThreadFatalCount() == uiFatalCount;
    return bResult;
}
}   // namespace f4m_14271db70
