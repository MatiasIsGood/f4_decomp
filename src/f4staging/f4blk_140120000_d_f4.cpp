// src/f4staging/f4blk_140120000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <stdio.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14012d740
namespace f4m_14012d740 {
// Sets up a plugin file object: clears its state, opens the file and reads its
// header, reads the master information when the file has contents, then closes
// the file again (putting back the old copy if one was kept).

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8c6f9;

// Switches the calling thread's memory context for the lifetime of the object.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* initState);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(memory, false);
}

class BSFile
{
public:
    virtual ~BSFile();
};

class NiFile
{
public:
    enum OpenMode
    {
        READ_ONLY,
        WRITE_ONLY,
        APPEND_ONLY
    };
};

struct TESDataHandler
{
    uint8_t unk000[0x100d];
    bool    bHasDesiredFiles;    // +0x100d
};
extern TESDataHandler* DAT_1458cf080;
extern char DAT_1436d59d0[];
int  FUN_141b474c0(const char* path);
void FUN_141b15ee0(const char* text, void* a, void* b, void* c);

class TESFile;
struct FORM_GROUP;

// One slot of the per-thread file table.
struct FileMapEntry
{
    uint64_t key;
    TESFile* value;              // +0x08
    void*    next;               // +0x10
};
void FUN_140135da0(FileMapEntry* entry, TESFile** value);

struct FORM
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

struct FILE_HEADER
{
    float    version;
    uint32_t formCount;
    uint32_t nextFormID;
};

struct FileInfo
{
    uint64_t accessTime;
    uint64_t modifyTime;
    uint64_t createTime;
    uint64_t fileSize;
};

struct FileString
{
    char*    pString;
    uint16_t usLen;
    uint16_t usMaxLen;
};

inline void ZeroStruct(void* memory, size_t size) { memset(memory, 0, size); }

class TESFile
{
public:
    TESFile(const char* ppath, const char* pfilename, unsigned int auiBufferSize, NiFile::OpenMode accessmode, TESFile* apParentFile);
    bool OpenTES(const char* ppath, const char* pfilename, NiFile::OpenMode accessmode, bool abLockFile);
    void FUN_14012ed70(TESFile* apParentFile);
    void EndGroup();
    void CloseGroup();

    // Closes every open group and the file; when a locked copy was kept, the
    // temporary ".tes" file takes the place of the original.
    inline bool CloseFile(bool abForce)
    {
        if (!abForce && DAT_1458cf080 && !DAT_1458cf080->bHasDesiredFiles)
            return true;
        MemoryContextScope context(9);
        while (m_grouplist.m_item)
        {
            if (DAT_146a8c6f9)
                EndGroup();
            else
                CloseGroup();
        }
        if (m_pFile)
        {
            delete m_pFile;
            m_pFile = 0;
        }
        if (pDecompressedFormBuffer)
        {
            pDecompressedFormBuffer = 0;
            iDecompressedFormBufferSize = 0;
        }
        if (m_pLockedFile)
        {
            char path[0x104];
            strcpy_s(path, 0x104, m_Path);
            strcat_s(path, 0x104, m_Filename);
            char tempPath[0x104];
            strcpy_s(tempPath, 0x104, m_Path);
            char* dot = strchr(m_Filename, '.');
            if (dot)
            {
                *dot = 0;
                strcat_s(tempPath, 0x104, m_Filename);
                strcat_s(tempPath, 0x104, ".tes");
                *dot = '.';
            }
            else
            {
                strcat_s(tempPath, 0x104, m_Filename);
                strcat_s(tempPath, 0x104, ".tes");
            }
            if (m_pLockedFile)
                delete m_pLockedFile;
            m_pLockedFile = 0;
            if (FUN_141b474c0(path) != 0)
            {
                m_lastError = 9;
                FUN_141b15ee0("ShowNext", 0, 0, 0);
                return false;
            }
            if (rename(tempPath, path) != 0)
            {
                m_lastError = 9;
                FUN_141b15ee0("ShowNext", 0, 0, 0);
                return false;
            }
        }
        return true;
    }

    uint32_t      m_lastError;                 // +0x000
    TESFile*      pThreadSafeParent;           // +0x008
    uint8_t       mapPad[0x0c];                // +0x010
    uint32_t      mapCapacity;                 // +0x01c
    uint32_t      mapFree;                     // +0x020
    uint32_t      mapGood;                     // +0x024
    void*         mapSentinel;                 // +0x028
    uint64_t      mapAllocatorPad;             // +0x030
    FileMapEntry* mapEntries[1];               // +0x038
    void*         spPageCache;                 // +0x040
    BSFile*       m_pLockedFile;               // +0x048
    BSFile*       m_pFile;                     // +0x050
    void*         pFormUserDataBitArray;       // +0x058
    void*         pFormVersionBitArray;        // +0x060
    void*         pFormIDBitArray;             // +0x068
    char          m_Filename[0x104];           // +0x070
    char          m_Path[0x104];               // +0x174
    char*         m_pBuffer;                   // +0x278
    uint32_t      m_uiBufferAllocSize;         // +0x280
    uint32_t      m_firstCellOffset;           // +0x284
    uint32_t      m_currCellOffset;            // +0x288
    void*         m_pCurrCell;                 // +0x290
    uint32_t      m_currRefOffset;             // +0x298
    FORM          m_currentform;               // +0x29c
    uint32_t      m_currentchunkID;            // +0x2b4
    uint32_t      m_actualChunkSize;           // +0x2b8
    uint32_t      m_filesize;                  // +0x2bc
    uint32_t      m_fileoffset;                // +0x2c0
    uint32_t      m_formoffset;                // +0x2c4
    uint32_t      m_chunkoffset;               // +0x2c8
    FORM          m_saveform;                  // +0x2cc
    uint32_t      m_saveformoffset;            // +0x2e4
    uint32_t      m_savechunkoffset;           // +0x2e8
    BSSimpleList<FORM_GROUP*> m_grouplist;     // +0x2f0
    bool          bHasGroups;                  // +0x300
    FileInfo      m_FileInfo;                  // +0x308
    FILE_HEADER   fileHeaderInfo;              // +0x328
    uint32_t      m_Flags;                     // +0x334
    BSSimpleList<char*> listMasters;           // +0x338
    BSSimpleList<uint64_t*> listMastersData;   // +0x348
    uint32_t      iMasterCount;                // +0x358
    TESFile**     m_pMasterPtrs;               // +0x360
    uint64_t      DeletedFormTime;             // +0x368
    uint8_t       cCompileIndex;               // +0x370
    uint16_t      sSmallFileCompileIndex;      // +0x372
    FileString    cCreatedBy;                  // +0x378
    FileString    cSummary;                    // +0x388
    char*         pDecompressedFormBuffer;     // +0x398
    uint32_t      iDecompressedFormBufferSize; // +0x3a0
    void*         pReservedDecompressionBuffer;     // +0x3a8
    uint32_t      iReservedDecompressionBufferSize; // +0x3b0
    void*         pInteriorCellOffsetData;     // +0x3b8
};

// src: PC_PDB_2019 0x14012d740
TESFile::TESFile(const char* ppath, const char* pfilename, unsigned int auiBufferSize, NiFile::OpenMode accessmode, TESFile* apParentFile)
{
    mapSentinel = DAT_1436d59d0;
    mapCapacity = 0;
    mapFree = 0;
    mapGood = 0;
    mapEntries[0] = 0;
    spPageCache = 0;
    m_grouplist.m_item = 0;
    m_grouplist.m_pkNext = 0;
    listMasters.m_item = 0;
    listMasters.m_pkNext = 0;
    listMastersData.m_item = 0;
    listMastersData.m_pkNext = 0;
    cCreatedBy.pString = 0;
    cCreatedBy.usLen = 0;
    cCreatedBy.usMaxLen = 0;
    cSummary.pString = 0;
    cSummary.usLen = 0;
    cSummary.usMaxLen = 0;
    pReservedDecompressionBuffer = 0;
    iReservedDecompressionBufferSize = 0;
    pInteriorCellOffsetData = 0;
    pDecompressedFormBuffer = 0;
    iDecompressedFormBufferSize = 0;
    m_firstCellOffset = 0;
    m_currCellOffset = 0;
    m_pCurrCell = 0;
    pThreadSafeParent = 0;
    if (mapEntries[0])
    {
        FileMapEntry* entry = mapEntries[0];
        uint32_t i = mapCapacity;
        while (i--)
        {
            if (entry->next)
            {
                FUN_140135da0(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(mapEntries[0]);
        mapCapacity = 0;
        mapEntries[0] = 0;
    }
    else
        mapCapacity = 0;
    mapFree = 0;
    mapGood = 0;
    m_lastError = 0;
    m_filesize = 0;
    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    fileHeaderInfo.nextFormID = 0;
    m_Flags = 0;
    m_pMasterPtrs = 0;
    m_pLockedFile = 0;
    m_pFile = 0;
    iMasterCount = 0;
    cCompileIndex = 0xff;
    m_currRefOffset = 0;
    m_saveformoffset = 0;
    m_savechunkoffset = 0;
    m_pBuffer = 0;
    m_uiBufferAllocSize = auiBufferSize ? auiBufferSize : 0x10000;
    ZeroStruct(&m_currentform, sizeof(m_currentform));
    memset(&m_FileInfo, 0, sizeof(m_FileInfo));
    memset(&DeletedFormTime, 0, sizeof(DeletedFormTime));
    m_currentchunkID = 0;
    m_actualChunkSize = 0;
    memset(&fileHeaderInfo, 0, sizeof(fileHeaderInfo));
    fileHeaderInfo.nextFormID = 0x800;
    fileHeaderInfo.version = 1.0f;
    if (OpenTES(ppath, pfilename, accessmode, false))
    {
        if (m_FileInfo.fileSize)
            FUN_14012ed70(apParentFile);
        CloseFile(false);
    }
}
}   // namespace f4m_14012d740

// @f4 0x14012db50
namespace f4m_14012db50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Returns a block to the engine heap.
inline void HeapFree(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// Switches the thread's memory context and remembers the previous one.
struct ContextScope_FUN_14012db50 {
    uint32_t old;
    explicit ContextScope_FUN_14012db50(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ContextScope_FUN_14012db50() { DAT_146a8c9c0 = old; }
};

// The engine's singly linked list with an embedded head node; the destructor frees the nodes.
struct MasterList_FUN_140134640 {
    ~MasterList_FUN_140134640();
    char* m_item;
    MasterList_FUN_140134640* m_pkNext;
};
struct MasterDataList_FUN_1401346e0 {
    ~MasterDataList_FUN_1401346e0();
    void* m_item;
    MasterDataList_FUN_1401346e0* m_pkNext;
};
struct GroupList_FUN_140134780 {
    ~GroupList_FUN_140134780();
    void* m_item;
    GroupList_FUN_140134780* m_pkNext;
};

// Frees every item, then every node after the head, and clears the head item.
template <class L>
__forceinline void FreeAll(L& list)
{
    for (L* node = &list; node; node = node->m_pkNext) {
        if (node->m_item)
            HeapFree(node->m_item);
    }
    while (list.m_pkNext) {
        L* after = list.m_pkNext->m_pkNext;
        list.m_pkNext->m_pkNext = 0;
        L* removed = list.m_pkNext;
        if (removed) {
            removed->~L();
            HeapFree(removed);
        }
        list.m_pkNext = after;
    }
    list.m_item = 0;
}

// The scatter table of a hash map.
struct Table_FUN_1401348e0 {
    ~Table_FUN_1401348e0();
    void FUN_140133ce0(void** item, bool flag);
    uint32_t unk00;
    uint32_t size;
    uint32_t free;
};

struct FileMap_FUN_14012db50 {
    uint64_t unk00;
    Table_FUN_1401348e0 table;
    uint8_t unk14[0x1c];
};

namespace BSFile {
struct PageCache_FUN_141b544c0 {
    ~PageCache_FUN_141b544c0();
    long refCount;
};
}

struct PageCachePtr_FUN_14012db50 {
    BSFile::PageCache_FUN_141b544c0* ptr;
    ~PageCachePtr_FUN_14012db50()
    {
        BSFile::PageCache_FUN_141b544c0* p = ptr;
        if (p && !_InterlockedDecrement(&p->refCount)) {
            p->~PageCache_FUN_141b544c0();
            HeapFree(p);
        }
    }
};

struct String_FUN_14012db50 {
    char* data;
    uint16_t length;
    uint16_t capacity;
    ~String_FUN_14012db50()
    {
        if (data) {
            HeapFree(data);
            data = 0;
        }
    }
};

struct CellOffsets_FUN_14012db50 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ~CellOffsets_FUN_14012db50()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

class TESFile {
public:
    ~TESFile();
    bool FUN_14012e8b0(bool flag);
    void FUN_140133420();

    uint32_t m_lastError;                               // 000
    TESFile* pThreadSafeParent;                         // 008
    FileMap_FUN_14012db50 ThreadSafeFileMap;            // 010
    PageCachePtr_FUN_14012db50 spPageCache;             // 040
    uint8_t unk048[0x230];                              // 048
    char* m_pBuffer;                                    // 278
    uint8_t unk280[0x70];                               // 280
    GroupList_FUN_140134780 m_grouplist;                // 2F0
    uint8_t unk300[0x38];                               // 300
    MasterList_FUN_140134640 listMasters;               // 338
    MasterDataList_FUN_1401346e0 listMastersData;       // 348
    uint32_t iMasterCount;                              // 358
    TESFile** m_pMasterPtrs;                            // 360
    uint64_t DeletedFormTime;                           // 368
    uint64_t unk370;                                    // 370
    String_FUN_14012db50 cCreatedBy;                    // 378
    String_FUN_14012db50 cSummary;                      // 388
    char* pDecompressedFormBuffer;                      // 398
    uint32_t iDecompressedFormBufferSize;               // 3A0
    void* pReservedDecompressionBuffer;                 // 3A8
    uint32_t iReservedDecompressionBufferSize;          // 3B0
    CellOffsets_FUN_14012db50* pInteriorCellOffsetData; // 3B8
};

// src: PC_PDB_2019 0x14012db50
TESFile::~TESFile()
{
    ContextScope_FUN_14012db50 outer(0x61);
    FUN_14012e8b0(true);
    FreeAll(listMasters);
    FreeAll(listMastersData);
    HeapFree(m_pBuffer);
    HeapFree(m_pMasterPtrs);
    m_pMasterPtrs = 0;
    FUN_140133420();
    {
        ContextScope_FUN_14012db50 saved(0x61);
        Table_FUN_1401348e0* table = &ThreadSafeFileMap.table;
        if (table->size - table->free) {
            void* item;
            table->FUN_140133ce0(&item, true);
        }
    }
    if (!pThreadSafeParent) {
        CellOffsets_FUN_14012db50* offsets = pInteriorCellOffsetData;
        if (offsets) {
            offsets->~CellOffsets_FUN_14012db50();
            HeapFree(offsets);
        }
    }
    pInteriorCellOffsetData = 0;
    HeapFree(pReservedDecompressionBuffer);
    
}
}   // namespace f4m_14012db50
