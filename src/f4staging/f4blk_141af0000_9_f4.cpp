// src/f4staging/f4blk_141af0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141af91d0
namespace f4m_141af91d0 {
// src: PC_PDB_2019 0x141af91d0
// BSAudio/XAudio2/BSXAudio2DataSrc.cpp: BSAudioDataSrc<BSXAudio2DataSrc>::`scalar deleting destructor'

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
class AsyncStream
{
public:
    virtual ~AsyncStream();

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

namespace BSExternalAudioIO
{
struct ExternalLoad;
}

class BSXAudio2DataSrc;

class BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrcBase() {}

    unsigned int uiRefCount;
};

template <class T>
class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrc() {}

    BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncStream;
    BSExternalAudioIO::ExternalLoad* pExtPayload;
};

typedef BSAudioDataSrc<BSXAudio2DataSrc> XAudio2DataSrc;

void* FUN_141af91d0(XAudio2DataSrc* pSource, unsigned int uiFlags)
{
    pSource->XAudio2DataSrc::~XAudio2DataSrc();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pSource, false);
    return pSource;
}
}   // namespace f4m_141af91d0
