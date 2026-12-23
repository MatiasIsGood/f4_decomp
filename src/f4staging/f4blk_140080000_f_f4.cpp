// src/f4staging/f4blk_140080000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14008f260
namespace f4m_14008f260 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_ActivateRefChildren = 0x53
};


// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    bool IsNull() const { return uiHandle == 0; }
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

void FreeDefaultAlignedAllocation(void* apMemory);

// src: PC_PDB_2019 (class and member names)
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
struct REF_ACTIVATE_DATA {
    ObjectRefHandle hActivateRef;  // 00
};

// BSSimpleList<REF_ACTIVATE_DATA*>::~BSSimpleList (bound in the shared symbol map; BSSimpleList.h does not declare it)
void FUN_1400aa700(BSSimpleList<REF_ACTIVATE_DATA*>* apNode);

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraActivateRefChildren : public BSExtraData {
public:
    virtual ~ExtraActivateRefChildren();

    BSSimpleList<REF_ACTIVATE_DATA*> kChildren;  // 18
};

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

// src: PC_PDB_2019 (class name)
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

private:
    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pPresence;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class ExtraDataList {
public:
    void RemoveActivateRefChild(TESObjectREFR* apRef);

    uint64_t uiRefCount;     // 00
    BaseExtraList kExtraList;  // 08
    BSReadWriteLock kLock;     // 20
};

// src: PC_PDB_2019 0x14008f260
void ExtraDataList::RemoveActivateRefChild(TESObjectREFR* apRef)
{
    if (!apRef) {
        return;
    }
    ScopedMemoryContext context(94);
    ExtraActivateRefChildren* pExtra =
        static_cast<ExtraActivateRefChildren*>(FUN_1400436a0(this, kExtraData_ActivateRefChildren));
    if (!pExtra) {
        return;
    }
    BSSimpleList<REF_ACTIVATE_DATA*>* pList = &pExtra->kChildren;
    BSSimpleList<REF_ACTIVATE_DATA*>* pNode = pList;
    const ObjectRefHandle hRef = apRef->GetHandle();
    for (; pNode; pNode = pNode->m_pkNext) {
        if (!pNode->m_pkNext && !pNode->m_item) {
            break;
        }
        REF_ACTIVATE_DATA* pData = pNode->m_item;
        if (pData->hActivateRef == hRef) {
            BSSimpleList<REF_ACTIVATE_DATA*>* pNext = pNode->m_pkNext;
            if (pNext) {
                pNode->m_pkNext = pNext->m_pkNext;
                pNode->m_item = pNext->m_item;
                pNext->m_pkNext = nullptr;
                FUN_1400aa700(pNext);
                MemoryManager::GetSingleton().Deallocate(pNext, false);
            } else {
                pNode->m_item = nullptr;
            }
            FreeDefaultAlignedAllocation(pData);
            break;
        }
    }
    if (!pList->m_pkNext && !pList->m_item) {
        BSAutoWriteLock kLocker(&kLock);
        BSExtraData* pRemoved = kExtraList.UnlinkExtra(pExtra->ucType);
        if (pRemoved) {
            delete pRemoved;
        }
    }
}
}   // namespace f4m_14008f260

// @f4 0x14008faa0
namespace f4m_14008faa0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_HeadingTarget = 0x45,
    kExtraData_SceneData = 0x92
};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(unsigned int auiHandle) const { return uiHandle == auiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

extern unsigned int DAT_1438cce04;  // the null reference handle value

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr), usFlags(0) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BGSScene;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraSceneData : public BSExtraData {
public:
    explicit ExtraSceneData(BGSScene* apScene) { ucType = kExtraData_SceneData; pScene = apScene; }
    virtual ~ExtraSceneData();

    BGSScene* pScene;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetSceneExtra(BGSScene* apScene);
};

// src: PC_PDB_2019 0x14008faa0
void ExtraDataList::SetSceneExtra(BGSScene* apScene)
{
    ScopedMemoryContext context(94);
    if (apScene) {
        ExtraSceneData* pExtra = static_cast<ExtraSceneData*>(FUN_1400436a0(this, kExtraData_SceneData));
        if (pExtra) {
            pExtra->pScene = apScene;
        } else {
            AddExtra(new ExtraSceneData(apScene));
        }
    } else {
        RemoveExtra(kExtraData_SceneData);
    }
}
}   // namespace f4m_14008faa0

// @f4 0x14008fce0
namespace f4m_14008fce0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_Poison = 0x3E
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

class AlchemyItem;

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class ExtraPoison : public BSExtraData {
public:
    ExtraPoison(AlchemyItem* apPoison, uint32_t auiCount)
        : BSExtraData(kExtraData_Poison), uiCount(auiCount), pPoison(nullptr)
    {
        SetPoison(apPoison);
    }
    virtual ~ExtraPoison();

    void SetPoison(AlchemyItem* apPoison);

    uint32_t uiCount;      // 18
    AlchemyItem* pPoison;  // 20
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetPoison(AlchemyItem* apPoison, uint32_t auiCount);
};

// src: PC_PDB_2019 0x14008fce0
void ExtraDataList::SetPoison(AlchemyItem* apPoison, uint32_t auiCount)
{
    ScopedMemoryContext context(94);
    if (!auiCount) {
        auiCount = 1;
    }
    ExtraPoison* pExtra = static_cast<ExtraPoison*>(FUN_1400436a0(this, kExtraData_Poison));
    if (pExtra) {
        pExtra->SetPoison(apPoison);
        pExtra->uiCount = auiCount;
    } else {
        AddExtra(new ExtraPoison(apPoison, auiCount));
    }
}
}   // namespace f4m_14008fce0
