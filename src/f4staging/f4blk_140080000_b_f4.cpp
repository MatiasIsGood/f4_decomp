// src/f4staging/f4blk_140080000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14008ba70
namespace f4m_14008ba70 {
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
    kExtraData_RunOncePacks = 0x1b
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESPackage;

// src: PC_PDB_2019 (struct name).  Reasoned field.
struct RunOncePackage {
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

    TESPackage* pPackage;  // 00
};

// BSSimpleList<RunOncePackage*>::~BSSimpleList
void FUN_1400aa7a0(BSSimpleList<RunOncePackage*>* apNode);

// Destroys a node taken out of a list and frees it.
static __forceinline void DeleteNode(BSSimpleList<RunOncePackage*>* apNode)
{
    FUN_1400aa7a0(apNode);
    MemoryManager::GetSingleton().Deallocate(apNode, false);
}

// BSSimpleList<T>::Remove, inlined.
static __forceinline void RemoveItem(BSSimpleList<RunOncePackage*>* apList, RunOncePackage* const& arItem)
{
    if (!apList->m_pkNext && !apList->m_item)
        return;
    BSSimpleList<RunOncePackage*>* pPrev = apList;
    for (BSSimpleList<RunOncePackage*>* pNode = apList; pNode; pPrev = pNode, pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem) {
            if (pNode == apList) {
                BSSimpleList<RunOncePackage*>* pNext = apList->m_pkNext;
                if (pNext) {
                    apList->m_pkNext = pNext->m_pkNext;
                    apList->m_item = pNext->m_item;
                    pNext->m_pkNext = nullptr;
                    DeleteNode(pNext);
                } else {
                    apList->m_item = nullptr;
                }
            } else {
                pPrev->m_pkNext = pNode->m_pkNext;
                pNode->m_pkNext = nullptr;
                DeleteNode(pNode);
            }
            return;
        }
    }
}

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraRunOncePacks : public BSExtraData {
public:
    BSSimpleList<RunOncePackage*>* pPackages;  // 18
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void RemoveRunOnceDayPackage(TESPackage* apPackage);
};

// src: PC_PDB_2019 0x14008ba70
void ExtraDataList::RemoveRunOnceDayPackage(TESPackage* apPackage)
{
    ExtraRunOncePacks* pExtra = static_cast<ExtraRunOncePacks*>(FUN_1400436a0(this, kExtraData_RunOncePacks));
    if (pExtra) {
        for (BSSimpleList<RunOncePackage*>* pNode = pExtra->pPackages; pNode; pNode = pNode->m_pkNext) {
            RunOncePackage* pRunOnce = pNode->m_item;
            if (!pRunOnce)
                return;
            if (pRunOnce->pPackage == apPackage) {
                ScopedMemoryContext context(94);
                RemoveItem(pExtra->pPackages, pRunOnce);
                delete pRunOnce;
                return;
            }
        }
    }
}
}   // namespace f4m_14008ba70

// @f4 0x14008bf90
namespace f4m_14008bf90 {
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
    kExtraData_EnableStateParent = 0x36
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
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraEnableStateParent : public BSExtraData {
public:
    ExtraEnableStateParent();
    virtual ~ExtraEnableStateParent();

    char pad18[0x1c - 0x18];
    ObjectRefHandle hParent;  // 1C
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetEnableStateParent(ObjectRefHandle ahParent);
};

// src: PC_PDB_2019 0x14008bf90
void ExtraDataList::SetEnableStateParent(ObjectRefHandle ahParent)
{
    ScopedMemoryContext context(94);
    if (ahParent) {
        ExtraEnableStateParent* pExtra =
            static_cast<ExtraEnableStateParent*>(FUN_1400436a0(this, kExtraData_EnableStateParent));
        if (pExtra) {
            pExtra->hParent.uiHandle = ahParent.uiHandle;
        } else {
            pExtra = new ExtraEnableStateParent;
            pExtra->hParent.uiHandle = ahParent.uiHandle;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_EnableStateParent);
    }
}
}   // namespace f4m_14008bf90
