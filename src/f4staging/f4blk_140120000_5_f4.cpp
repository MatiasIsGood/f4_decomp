// src/f4staging/f4blk_140120000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140125d00
namespace f4m_140125d00 {
// src: PC_PDB_2019 0x140125d00
// Shared/FileIO/TESDataHandler.cpp: BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream>,
//     BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();

    // The reference count lives in the upper 20 bits of m_uiFlags; returns the remaining count bits.
    unsigned int DecRef()
    {
        unsigned int uiCurrent = m_uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&m_uiFlags), (long)uiNew, (long)uiExpected);
        } while (uiCurrent != uiExpected);
        return uiNew & 0xFFFFF000;
    }

    unsigned int m_uiTotalSize;
    unsigned int m_uiFlags;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* pPtr)
    {
        if (pPtr->DecRef() == 0)
            delete pPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefManager<T>::Release(pOld);
    }

    T* pPtr;
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;

template <class KEY, class VALUE>
struct BSTScatterTableDefaultKVStorage
{
    KEY key;
    VALUE value;
};

template <class KEY, class VALUE, template <class, class> class STORAGE>
struct BSTScatterTableEntry : public STORAGE<KEY, VALUE>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

typedef BSTScatterTableEntry<BSFixedString, StreamPointer, BSTScatterTableDefaultKVStorage> StreamEntry;

void* FUN_140125d00(StreamEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~StreamEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace f4m_140125d00
