// src/f4staging/f4blk_140110000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>

// @f4 0x1401189d0
namespace f4m_1401189d0 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// BSFixedString::QString (pdb name; the shared header does not declare it yet).
const char* FUN_141b41fe0(const BSFixedString* apString);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* p) { pItem = p; }
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& r) const { return pItem != r.pItem; }
        const T* pItem;
    };
    const_iterator begin() const { return !size ? 0 : (const T*)data; }
    const_iterator end() const { return !size ? 0 : (const T*)data + size; }
};

namespace NiFile
{
    enum OpenMode
    {
        READ_ONLY = 0
    };
}

class TESFile
{
public:
    TESFile(const char* apPath, const char* apFilename, unsigned int auiBufferSize, NiFile::OpenMode aeMode,
            TESFile* apParent);

    bool CloseTES(bool abForce);
    void SetChecked(bool abChecked);

    char cUnknown00[0x70];  // not used here
    char m_Filename[260];
    char cUnknown174[0x24c];  // not used here
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
};

class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance();

    char cUnknown00[0x6c8];  // not used here
    BSTArray<BSFixedString, BSTArrayHeapAllocator> DLCMasterFiles;
};

class TESDataHandler
{
public:
    void AddDownloadedContentToFileList();

    char cUnknown00[0xfb0];  // not used here
    BSSimpleList<TESFile*> listFiles;
};

// src: PC_PDB_2019 0x1401189d0
void TESDataHandler::AddDownloadedContentToFileList()
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x61), false, 0, 0);
    BSSystemUtility::QInstance();
    const BSTArray<BSFixedString, BSTArrayHeapAllocator>& rDLCFiles = BSGameDataSystemUtility::QInstance().DLCMasterFiles;
    for (BSTArray<BSFixedString, BSTArrayHeapAllocator>::const_iterator it = rDLCFiles.begin(), e = rDLCFiles.end(); it != e; ++it)
    {
        char pdlcFilename[260];
        char pdlcDirectory[260];
        char pextension[260];
        const char* pPath = FUN_141b41fe0(&*it);
        _splitpath_s(pPath, 0, 0, pdlcDirectory, 260, pdlcFilename, 260, pextension, 260);
        strcat_s(pdlcFilename, 260, pextension);

        TESFile* pfile = 0;
        for (BSSimpleList<TESFile*>* pNode = &listFiles; pNode && pNode->m_item; pNode = pNode->m_pkNext)
        {
            TESFile* pitem = pNode->m_item;
            if (!_stricmp(pdlcFilename, pitem->m_Filename))
            {
                pfile = pitem;
                break;
            }
        }

        if (!pfile)
        {
            pfile = new (MemoryManager::Instance().Allocate(sizeof(TESFile), 0, false)) TESFile(pdlcDirectory, pdlcFilename, 0x800, NiFile::READ_ONLY, 0);
            if (pfile)
            {
                pfile->CloseTES(false);
                pfile->SetChecked(true);
                BSSimpleList<TESFile*>* pLast = &listFiles;
                while (pLast->m_pkNext)
                    pLast = pLast->m_pkNext;
                if (pLast->m_item)
                {
                    BSSimpleList<TESFile*>* pNode = (BSSimpleList<TESFile*>*)MemoryManager::Instance().Allocate(sizeof(BSSimpleList<TESFile*>), 0, false);
                    // BSSimpleList::AddTail: the new node holds the file and ends the list.
                    pLast->m_pkNext = pNode ? (pNode->m_item = pfile, pNode->m_pkNext = 0, pNode) : 0;
                }
                else
                {
                    pLast->m_item = pfile;
                }
            }
        }
        else
        {
            pfile->CloseTES(false);
            pfile->SetChecked(true);
        }
    }
}
}   // namespace f4m_1401189d0
