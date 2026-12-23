// src/f4staging/f4blk_140110000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <windows.h>

// @f4 0x14011e020
namespace f4m_14011e020 {
class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0x12];
    uint8_t formType; // +0x1A
};

class TESWorldSpace : public TESForm {};

class NiPath
{
public:
    static bool GetExecutableDirectory(char* apOut, size_t auiSize);
    static void RemoveDotDots(char* apPath);
};

template <class T, int N, class Alloc>
class BSStringT;

class FixedLengthMemoryManagementPol
{
public:
    char buf[0x104];
    uint32_t pad104;
};

template <>
class BSStringT<char, 260, FixedLengthMemoryManagementPol> : public FixedLengthMemoryManagementPol
{
public:
    const char* pData; // +0x108
    uint32_t unk110;   // +0x110
    BSStringT() : pData(0), unk110(0) {}
    int SPrintF(const char* apFmt, ...);
};

class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY = 0
    };
};

class BSFile
{
public:
    uint8_t pad0[0x1a8];
    BSFile(const char* apPath, NiFile::OpenMode aeMode, size_t auiSize, bool abText);
    virtual ~BSFile();
    virtual bool Open(bool ab1, bool ab2);
    virtual size_t GetLine(char* apBuf, size_t auiMax, wchar_t awcDelim);
    void Close();
};

extern "C" TESForm* FUN_140152eb0(const char* apEditorID);
extern "C" const char DAT_142c4bb83;

namespace
{
    // src: PC_PDB_2019 0x14011e020
    bool RunCOCInfoLookUp(const char* apCellID, int& aiOutX, int& aiOutY, TESWorldSpace*& apOutWorldSpace)
    {
        bool bFound = false;
        char path[260];
        path[0] = 0;
        memset(path + 1, 0, sizeof(path) - 1);
        NiPath::GetExecutableDirectory(path, sizeof(path));
        NiPath::RemoveDotDots(path);

        BSStringT<char, 260, FixedLengthMemoryManagementPol> datFile;
        datFile.SPrintF("%sCOCInfo.dat", path);

        BSFile file(datFile.pData ? datFile.pData : &DAT_142c4bb83, NiFile::READ_ONLY, 0x2800, false);
        if (file.Open(false, false))
        {
            bFound = true;
            char pline[1024];
            while (!apOutWorldSpace && file.GetLine(pline, sizeof(pline), L'\n'))
            {
                char* t1 = strchr(pline, '\t');
                if (t1)
                {
                    *t1++ = 0;
                    char* t2 = strchr(t1, '\t');
                    if (t2)
                    {
                        *t2++ = 0;
                        char* t3 = strchr(t2, '\t');
                        if (t3)
                        {
                            *t3++ = 0;
                            if (_stricmp(pline, apCellID) == 0)
                            {
                                TESForm* form = FUN_140152eb0(t1);
                                if (form && form->formType == 0x4a)
                                {
                                    apOutWorldSpace = static_cast<TESWorldSpace*>(form);
                                    aiOutX = atoi(t2);
                                    aiOutY = atoi(t3);
                                }
                            }
                        }
                    }
                }
            }
            file.Close();
        }
        return bFound;
    }
}

void* g_keepRunCOCInfoLookUp = (void*)&RunCOCInfoLookUp;
}   // namespace f4m_14011e020

// @f4 0x14011e2b0
namespace f4m_14011e2b0 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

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

class NiFile
{
public:
    enum OpenMode
    {
        kOpenRead = 0,   // reasoned name: the mode value 0 this call passes
    };
};

// src: PC_PDB_2019 (class TESFile; only the fields this function uses, at their real offsets)
class TESFile
{
public:
    TESFile(const char* apPath, const char* apFilename, unsigned int auiFlags, NiFile::OpenMode aeMode, TESFile* apParent);

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }

    bool CloseTES(bool abForce);
    void AddToDataHandler();

    unsigned long long uiUnknown0;   // m_lastError, meaning unknown
    TESFile* pThreadSafeParent;
    unsigned long long uiUnknown10;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown18;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown20;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown28;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown30;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown38;   // ThreadSafeFileMap, meaning unknown
    unsigned long long uiUnknown40;   // spPageCache, meaning unknown
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];   // real fixed-size path buffer
    char m_Path[260];       // real fixed-size path buffer
    char* m_pBuffer;
    unsigned int m_uiBufferAllocSize;
    unsigned int m_firstCellOffset;
    unsigned int m_currCellOffset;
    void* m_pCurrCell;
    unsigned int m_currRefOffset;
    unsigned int uiUnknown29C;   // m_currentform, meaning unknown
    unsigned long long uiUnknown2A0;   // m_currentform, meaning unknown
    unsigned long long uiUnknown2A8;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B0;   // m_currentform, meaning unknown
    unsigned int uiUnknown2B4;   // m_currentchunkID, meaning unknown
    unsigned int m_actualChunkSize;
    unsigned int m_filesize;
    unsigned int m_fileoffset;
    unsigned int m_formoffset;
    unsigned int m_chunkoffset;
    unsigned int uiUnknown2CC;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D0;   // m_saveform, meaning unknown
    unsigned long long uiUnknown2D8;   // m_saveform, meaning unknown
    unsigned int uiUnknown2E0;   // m_saveform, meaning unknown
    unsigned int m_saveformoffset;
    unsigned int m_savechunkoffset;
    unsigned long long uiUnknown2F0;   // m_grouplist, meaning unknown
    unsigned long long uiUnknown2F8;   // m_grouplist, meaning unknown
    bool bHasGroups;
    unsigned long long uiUnknown308;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown310;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown318;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown320;   // m_FileInfo, meaning unknown
    unsigned long long uiUnknown328;   // fileHeaderInfo, meaning unknown
    unsigned int uiUnknown330;   // fileHeaderInfo, meaning unknown
    unsigned int m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    TESFile** m_pMasterPtrs;
    unsigned long long uiUnknown368;   // DeletedFormTime, meaning unknown
    unsigned char cCompileIndex;
    unsigned short sSmallFileCompileIndex;
    unsigned long long uiUnknown378;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown380;   // cCreatedBy, meaning unknown
    unsigned long long uiUnknown388;   // cSummary, meaning unknown
    unsigned long long uiUnknown390;   // cSummary, meaning unknown
    char* pDecompressedFormBuffer;
    unsigned int iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    unsigned int iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event> class BSTEventSink;
class BGSHotloadCompletedEvent;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

// Gamebryo array (24 bytes); member names are reasoned.
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();
    T* pItems;
    unsigned short usCapacity;
    unsigned short usCount;
    unsigned short usUsedCount;
    unsigned short usGrowBy;
};

// Gamebryo list (24 bytes); member names are reasoned.
template <class T>
class NiTList
{
public:
    void* pHead;
    void* pTail;
    unsigned int uiCount;
};

class TESObjectList;
class TESForm;
class TESRegionList;
class TESObjectCELL;
class BGSAddonNode;

// src: PC_PDB_2019 (class TESDataHandler; members up to the file list, at their real offsets)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

namespace
{
    // src: PC_PDB_2019 0x14011e2b0
    void AddFileToDataHandlerRecurse(const char* apFilename, const char* apDirectory)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(97), false, 0, 0);

        char ptemp[260];
        strcpy_s(ptemp, 260, apFilename);
        _strupr_s(ptemp, 260);

        TESFile* pFile = 0;
        for (BSSimpleList<TESFile*>* pNode = &DAT_1458cf080->listFiles; pNode && pNode->m_item; pNode = pNode->m_pkNext)
        {
            TESFile* pItem = pNode->m_item;
            if (!_stricmp(ptemp, pItem->m_Filename))
            {
                pFile = pItem;
                break;
            }
        }

        if (!pFile)
        {
            pFile = new TESFile(apDirectory, ptemp, 0x800, NiFile::kOpenRead, 0);
            pFile->CloseTES(false);
            pFile->AddToDataHandler();
        }

        for (BSSimpleList<char*>* pNode = &pFile->listMasters; pNode && (pNode->m_pkNext || pNode->m_item); pNode = pNode->m_pkNext)
            AddFileToDataHandlerRecurse(pNode->m_item, apDirectory);
    }
}
}   // namespace f4m_14011e2b0
