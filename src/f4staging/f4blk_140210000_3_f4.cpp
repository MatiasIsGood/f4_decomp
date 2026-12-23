// src/f4staging/f4blk_140210000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x140213170
namespace f4m_140213170 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> DAT_1458df96c; // the reference being placed
extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc; // the current workshop

namespace Workshop
{
    bool CanScrapPlacementRef(bool aExcludeSelectableItems);
    bool CanScrapPlacementRef(TESObjectREFR* apWorkshop, TESObjectREFR* apRef, bool aExcludeSelectableItems);
}

// src: PC_PDB_2019 0x140213170
bool Workshop::CanScrapPlacementRef(bool aExcludeSelectableItems)
{
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458df96c, spref);
    if (spref)
    {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
        bResult = CanScrapPlacementRef(spworkshop, spref, aExcludeSelectableItems);
    }
    return bResult;
}
}   // namespace f4m_140213170

// @f4 0x140213350
namespace f4m_140213350 {
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);
bool FUN_141b10d50(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, unsigned int auiCount,
                   unsigned int auiItemSize);

// The memory manager's storage and its initialization fence.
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
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    unsigned int GetFormID() const { return iFormID; }

    void* pVTable;
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject;

namespace TESFullName {
const char* FUN_1401599b0(const TESForm* apForm);
}

class TESObjectREFR : public TESForm
{
public:
    const char* GetDisplayFullName();
    TESForm* FUN_14040bc80() const;
    TESForm* GetObjectReference() const
    {
        const TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
        if (pActor)
            return FUN_14040bc80();
        return pObjectReference;
    }

    unsigned char pad20[0xc0];
    TESForm* pObjectReference;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<TESBoundObject*, unsigned int> ScrapItem;

class HeapScrapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    __forceinline explicit HeapScrapArray(unsigned int auiReserve)
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        FUN_141b10d50(this, functor, auiReserve, sizeof(ScrapItem));
    }
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* data;
    unsigned int capacity;
};

class ScrapResults : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ScrapResults()
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    ~ScrapResults()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    bool FUN_140220310(HeapScrapArray& arDest) const;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

struct FormMapEntry
{
    unsigned int uiKey;
    unsigned int uiValue;
    FormMapEntry* pNext;
};

struct FormMap
{
    bool GetAt(unsigned int auiKey, unsigned int& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        FormMapEntry* pFound = 0;
        if (pEntries) {
            FormMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->uiValue;
        return bFound;
    }

    __forceinline FormMapEntry* Find(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        if (!pEntries)
            return 0;
        FormMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        FormMapEntry* pFound = 0;
        do {
            if (pEntry->uiKey == auiKey) {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
            if (!pEntry)
                return 0;
        } while (pEntry != pSentinel);
        return pFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    FormMapEntry* pSentinel;
    void* pAllocatorPad;
    FormMapEntry* pEntries;
};
extern FormMap DAT_1436dbd80;
extern FormMap DAT_1436dbdb0;

// Message formats and fallback names.
extern const char* DAT_1436dc188;
extern const char* DAT_1436dc1a0;
extern const char* DAT_1436dbb58;
extern TESForm* DAT_1459d6fb0;

class BSFixedString;

namespace InterfaceStrings {
const BSFixedString& QExamineConfirmMenu();
}

namespace BSUIMessageData {
void FUN_14204fc80(const BSFixedString& arMenu, int aeType, void* apData);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace Workshop {
bool FreeBuild();

struct ContextData
{
    float LookPos[3];
    float LookDir[3];
    float fZAngle;
    void* pParentCell;
    void* pWorldSpace;
};

class RequestScrapCallback;
RequestScrapCallback* FUN_140236640(void* apMemory, TESObjectREFR& arRef, const ContextData& arContext,
                                    HeapScrapArray* apItems);

struct ScrapCollector
{
    ScrapResults* pResults;
};

void FUN_1402280c0(TESObjectREFR& arRef, bool abFlag, ScrapCollector& arFunctor);

void RequestScrapRef(TESObjectREFR& arRef, const ContextData& arContext);
}

namespace ExamineConfirmMenu {
class InitDataScrap;
InitDataScrap* FUN_140b14ca0(void* apMemory, const char* apMessage, const char* apButton, const char* apName,
                             const HeapScrapArray& arItems);

void FUN_140b14ee0(Workshop::RequestScrapCallback* apCallback);
}

// src: PC_PDB_2019 0x140213350
void Workshop::RequestScrapRef(TESObjectREFR& arRef, const ContextData& arContext)
{
    ScrapResults volatileScrapResultsA;
    if (!FreeBuild()) {
        ScrapCollector collector = { &volatileScrapResultsA };
        FUN_1402280c0(arRef, false, collector);
    }
    HeapScrapArray* pItems = new HeapScrapArray(volatileScrapResultsA.size);
    volatileScrapResultsA.FUN_140220310(*pItems);

    char message[260];
    const char* pName = arRef.GetDisplayFullName();
    if (pName && *pName) {
        FormatTextBuffer(message, 260, DAT_1436dc188, pName);
    } else {
        bool bNamed = false;
        TESForm* pBase = arRef.GetObjectReference();
        unsigned int uiBaseID = pBase ? pBase->GetFormID() : 0;
        if (uiBaseID != 0) {
          if (arRef.GetObjectReference()->sInGameFormFlags & 1) {
            unsigned int uiOriginalID = 0;
            bool bFound = DAT_1436dbd80.GetAt(uiBaseID, uiOriginalID);
            if (!bFound) {
                FormMapEntry* pEntry = DAT_1436dbdb0.Find(uiBaseID);
                if (pEntry) {
                    uiOriginalID = pEntry->uiValue;
                    bFound = true;
                }
            }
            if (bFound) {
                if (uiOriginalID) {
                    TESForm* pOriginal = TESForm::GetFormByNumericID(uiOriginalID);
                    if (pOriginal && pOriginal->cFormType == 0x8f) {
                        TESForm* pNamed = *(TESForm**)((char*)pOriginal + 0x60);
                        const char* pOriginalName =
                            DAT_1459d6fb0 != pNamed ? TESFullName::FUN_1401599b0(pNamed) : DAT_1436dbb58;
                        FormatTextBuffer(message, 260, DAT_1436dc188, pOriginalName);
                        bNamed = true;
                    }
                }
            }
        }
        }
        if (!bNamed)
            strcpy_s(message, 260, DAT_1436dc1a0);
    }

    void* pCallbackMemory = MemoryManager::GetSingleton().Allocate(0x50, 0, false);
    ExamineConfirmMenu::FUN_140b14ee0(pCallbackMemory ? FUN_140236640(pCallbackMemory, arRef, arContext, pItems) : 0);
    void* pDataMemory = MemoryManager::GetSingleton().Allocate(0x40, 0, false);
    ExamineConfirmMenu::InitDataScrap* pData =
        pDataMemory ? ExamineConfirmMenu::FUN_140b14ca0(pDataMemory, message, "$SCRAP", pName, *pItems) : 0;
    BSUIMessageData::FUN_14204fc80(InterfaceStrings::QExamineConfirmMenu(), 1, pData);
}
}   // namespace f4m_140213350
