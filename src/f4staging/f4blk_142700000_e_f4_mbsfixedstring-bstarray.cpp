// src/f4staging/f4blk_142700000_e_f4_mbsfixedstring-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x14270eee0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14270eee0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class ScrapHeap
{
public:
    void Deallocate(void* apMem);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(RefCountPolicy<T>::Acquire(arPtr.pPtr)) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = arRhs.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
            RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t QSize() const { return this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* apMem) const;
    ScrapHeap* pScrapHeap;
};

template <class T, class TAllocator, unsigned int uiPageSize>
class BSTObjectArena : public TAllocator
{
public:
    struct Page
    {
        T aData[uiPageSize];
        Page* pNext;
    };

    void RemoveHeadPage(bool abFree)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurrPage)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurrPage = 0;
        }
        else
        {
            pCurrHeadPos = pNext->aData;
        }
        if (abFree)
        {
            this->Deallocate(pHead);
            pHead = pNext;
        }
        else
        {
            pHead->pNext = pFreePages;
            pFreePages = pHead;
            pHead = pNext;
        }
    }

    void Clear(bool abFree)
    {
        while (uiSize)
        {
            ++pCurrHeadPos;
            if (pCurrHeadPos >= pHead->aData + uiPageSize)
            {
                RemoveHeadPage(abFree);
            }
            --uiSize;
        }
        while (pHead)
        {
            RemoveHeadPage(abFree);
        }
        ppTail = &pHead;
        pCurrPage = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFree)
        {
            while (pFreePages)
            {
                Page* pNext = pFreePages->pNext;
                this->Deallocate(pFreePages);
                pFreePages = pNext;
            }
        }
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurrPage;
    Page* pFreePages;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int uiSize;
};

template <class TKey, class TValue>
struct BSTScrapHashMap
{
    struct Entry
    {
        TKey Key;
        TValue Value;
        Entry* pNext;
    };

    const Entry* GetAtImpl(const Entry* apTable, unsigned int auiHash, const TKey& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = apTable + (auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* pEntry = GetAtImpl(pTable, uiCRC, arKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    uint8_t pad00[0x0c];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    ScrapHeap* pScrapHeap;
    Entry* pTable;
};

namespace BSScript
{
namespace Internal
{

class ReadableTypeTable
{
public:
    struct SaveTypeInfo : public BSIntrusiveRefCounted
    {
        static void operator delete(void* apMemory)
        {
            if (apMemory)
            {
                ScrapHeap** ppHeap = static_cast<ScrapHeap**>(apMemory) - 1;
                (*ppHeap)->Deallocate(ppHeap);
            }
        }

        BSFixedString sParentType;
        BSScrapArray<unsigned int> kVariables;
    };

    bool GetTypeIndexArray(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const;

private:
    bool BuildTypeIndexArrayRecursive(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const;

public:
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pSaveTypeInfo;
};

bool ReadableTypeTable::GetTypeIndexArray(const BSFixedString& asType, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexArray) const
{
    bool bSuccess = false;
    BSTSmartPointer<SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> pInfo;
    if (pSaveTypeInfo)
    {
        bSuccess = pSaveTypeInfo->GetAt(asType, pInfo) && pInfo;
        bool bDone = false;
        unsigned int uiTotalCount = 0;

        while (bSuccess && !bDone)
        {
            bDone = (pInfo->sParentType.pData == BSShaderDataEmptyPath().pData);
            uiTotalCount += pInfo->kVariables.QSize();
            if (!bDone)
            {
                bSuccess = pSaveTypeInfo->GetAt(pInfo->sParentType, pInfo) && pInfo;
            }
        }

        if (bSuccess)
        {
            if (uiTotalCount > 0)
            {
                arIndexArray.Clear(false);
                if (BuildTypeIndexArrayRecursive(asType, arIndexArray)) bSuccess = true; else bSuccess = false;
            }
            else
            {
                arIndexArray.Clear(true);
            }
        }
    }

    return bSuccess;
}

} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14270eee0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
