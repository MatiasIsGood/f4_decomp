// src/f4staging/f4blk_140080000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSimpleList.h"

// @f4 0x14008e630
namespace f4m_14008e630 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

// Saves the thread's allocation context, switches it, and restores it.
struct ScopedAllocationContext
{
    void Enter(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    void Leave() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        T* operator->() const { return pPtr; }
        iterator& operator++()
        {
            ++pPtr;
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    iterator begin() { return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data)); }
    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }
};

class TESObjectREFR
{
public:
    void* pVTable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
};

struct BSExtraData
{
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint8_t ucType;
};

class ExtraPowerLinks : public BSExtraData
{
public:
    struct Link
    {
        uint32_t uiFormID;
        uint32_t uiLinkIndex;
    };

    BSTArray<Link> Links;
};

class ExtraDataList
{
public:
    BSExtraData* FUN_1400436a0(uint8_t aucType);   // GetByType
    bool FUN_140043ea0(uint8_t aucType);           // RemoveExtra

    void FUN_14008e630(TESObjectREFR& arChild);

    void* pVTable;
};

// src: PC_PDB_2019 0x14008e630
void ExtraDataList::FUN_14008e630(TESObjectREFR& arChild)
{
    ExtraPowerLinks* pLinks = static_cast<ExtraPowerLinks*>(FUN_1400436a0(0xd0));
    if (pLinks)
    {
        ScopedAllocationContext context;
        context.Enter(0x5e);
        BSTArray<ExtraPowerLinks::Link>& links = pLinks->Links;
        BSTArray<ExtraPowerLinks::Link>::iterator it = links.begin();
        // The array helper this loop comes from tests its own this pointer before each end() comparison.
        while (&links != 0 && it != links.end())
        {
            if (it->uiFormID == arChild.uiFormID)
                it = links.Erase(it);
            else
                ++it;
        }
        if (pLinks->Links.size == 0)
            FUN_140043ea0(0xd0);
        context.Leave();
    }
}
}   // namespace f4m_14008e630

// @f4 0x14008ea30
namespace f4m_14008ea30 {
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
    kExtraData_ActivateRef = 0x52
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    unsigned int uiHandle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

// src: PC_PDB_2019 (struct name).  Reasoned fields.
struct REF_ACTIVATE_DATA {
    REF_ACTIVATE_DATA() : fDelay(0.0f) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    ObjectRefHandle hRef;  // 00
    float fDelay;          // 04
};

// Puts an item at the front of an engine list (the old head moves into a new second node).
template <class T>
__forceinline void PushFront(BSSimpleList<T>& arList, const T& arItem)
{
    if (arList.m_item) {
        BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<T>), 0, false));
        if (pNode) {
            pNode->m_item = arList.m_item;
            pNode->m_pkNext = nullptr;
        } else {
            pNode = nullptr;
        }
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
    }
    arList.m_item = arItem;
}

// src: PC_PDB_2019 (class and member names)
class ExtraActivateRef : public BSExtraData {
public:
    ExtraActivateRef();
    virtual ~ExtraActivateRef();

    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef);

    char pad18[0x20 - 0x18];
    BSSimpleList<REF_ACTIVATE_DATA*> kParents;  // 20
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddActivateParent(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14008ea30
void ExtraDataList::AddActivateParent(TESObjectREFR* apRef)
{
    if (apRef) {
        ScopedMemoryContext context(94);
        ExtraActivateRef* pExtra = static_cast<ExtraActivateRef*>(FUN_1400436a0(this, kExtraData_ActivateRef));
        if (pExtra) {
            if (!pExtra->GetData(apRef)) {
                REF_ACTIVATE_DATA* pData = new REF_ACTIVATE_DATA();
                pData->hRef = apRef->GetHandle();
                PushFront(pExtra->kParents, pData);
            }
        } else {
            pExtra = new ExtraActivateRef();
            AddExtra(pExtra);
            REF_ACTIVATE_DATA* pData = new REF_ACTIVATE_DATA();
            pData->hRef = apRef->GetHandle();
            PushFront(pExtra->kParents, pData);
        }
    }
}
}   // namespace f4m_14008ea30

// @f4 0x14008ec40
namespace f4m_14008ec40 {
class TESObjectREFR;
struct REF_ACTIVATE_DATA;

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_EXTRA_DATA = 0x5E
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

typedef BSSimpleList<REF_ACTIVATE_DATA*> ActivateParentList;

// BSSimpleList<REF_ACTIVATE_DATA*>::Remove (BSSimpleList.h does not declare its members yet): takes the node holding
// arItem out of the list; the callback and its user data may be null.
void FUN_1400b41a0(ActivateParentList* apList, REF_ACTIVATE_DATA* const& arItem,
                   void (*apfnCallback)(ActivateParentList*, void*), void* apUserData);

// One piece of extra data on a reference.
struct BSExtraData
{
    virtual ~BSExtraData();

    BSExtraData*   pNext;     // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char  eType;     // 0x12
};

// The references that activate this one when it is activated (member names reasoned).
struct ExtraActivateRef : public BSExtraData
{
    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef);

    void* unk18;                      // 0x18
    ActivateParentList ParentsList;   // 0x20
};

class ExtraDataList
{
public:
    enum { EXTRA_ACTIVATE_REF = 0x52 };

    BSExtraData* GetByType(unsigned char aeType);
    bool RemoveExtra(unsigned char aeType);
    void RemoveActivateParent(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14008ec40
void ExtraDataList::RemoveActivateParent(TESObjectREFR* apRef)
{
    if (apRef)
    {
        AutoMemContext memContext(MEM_CONTEXT_EXTRA_DATA);
        ExtraActivateRef* pExtra = static_cast<ExtraActivateRef*>(GetByType(EXTRA_ACTIVATE_REF));
        if (pExtra)
        {
            // Q14: the list's Remove takes its item by reference, and the game hands it a copy kept on the stack
            // while the pointer itself stays in a register for the delete; written here as an explicit copy.
            REF_ACTIVATE_DATA* pFound = pExtra->GetData(apRef);
            REF_ACTIVATE_DATA* pdata = pFound;
            if (pFound)
            {
                ActivateParentList& rList = pExtra->ParentsList;
                FUN_1400b41a0(&rList, pdata, 0, 0);
                ::operator delete(pFound);
                if (!rList.m_pkNext && !rList.m_item)
                    RemoveExtra(EXTRA_ACTIVATE_REF);
            }
        }
    }
}
}   // namespace f4m_14008ec40

// @f4 0x14008ed60
namespace f4m_14008ed60 {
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
    kExtraData_ActivateRef = 0x52
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    unsigned int uiHandle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

// src: PC_PDB_2019 (struct name).  Reasoned fields.
struct REF_ACTIVATE_DATA {
    REF_ACTIVATE_DATA() : fDelay(0.0f) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    ObjectRefHandle hRef;  // 00
    float fDelay;          // 04
};

// Puts an item at the front of an engine list (the old head moves into a new second node).
template <class T>
__forceinline void PushFront(BSSimpleList<T>& arList, const T& arItem)
{
    if (arList.m_item) {
        BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<T>), 0, false));
        if (pNode) {
            pNode->m_item = arList.m_item;
            pNode->m_pkNext = nullptr;
        } else {
            pNode = nullptr;
        }
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
    }
    arList.m_item = arItem;
}

// src: PC_PDB_2019 (class and member names)
class ExtraActivateRef : public BSExtraData {
public:
    ExtraActivateRef();
    virtual ~ExtraActivateRef();

    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef);

    char pad18[0x20 - 0x18];
    BSSimpleList<REF_ACTIVATE_DATA*> kParents;  // 20
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetActivateDelay(TESObjectREFR* apRef, float afVal);
};

// src: PC_PDB_2019 0x14008ed60
void ExtraDataList::SetActivateDelay(TESObjectREFR* apRef, float afVal)
{
    if (apRef) {
        ScopedMemoryContext context(94);
        REF_ACTIVATE_DATA* pData = nullptr;
        ExtraActivateRef* pExtra = static_cast<ExtraActivateRef*>(FUN_1400436a0(this, kExtraData_ActivateRef));
        if (!pExtra) {
            pExtra = new ExtraActivateRef();
            AddExtra(pExtra);
        } else {
            pData = pExtra->GetData(apRef);
        }
        if (!pData) {
            REF_ACTIVATE_DATA* pNew = new REF_ACTIVATE_DATA();
            pData = pNew;
            if (pData) {
                PushFront(pExtra->kParents, pData);
            }
            pData->hRef = apRef->GetHandle();
        }
        pData->fDelay = afVal;
    }
}
}   // namespace f4m_14008ed60
