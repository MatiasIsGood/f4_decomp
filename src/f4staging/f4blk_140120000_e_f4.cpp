// src/f4staging/f4blk_140120000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <stdio.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14012e8b0
namespace f4m_14012e8b0 {
struct TESDataHandler {
    char state[0x100d];
    bool bClearingData;
};
extern TESDataHandler* DAT_1458cf080;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8c6f9;

struct BSFile {
    virtual ~BSFile();
};
struct FORM_GROUP;
struct TESFile {
    unsigned m_lastError;
    char threadAndCache[0x44];
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* bitArrays[3];
    char m_Filename[260];
    char m_Path[260];
    char parseState[120];
    BSSimpleList<FORM_GROUP*> m_grouplist;
    char headerAndMasters[152];
    char* pDecompressedFormBuffer;
    unsigned iDecompressedFormBufferSize;
    bool CloseTES(bool abForceClose);
};
extern void FUN_140130740(TESFile*);
extern void FUN_140130910(TESFile*);
extern int FUN_141b474c0(const char*);
extern void FUN_141b15ee0(const char*, void*, void*, void*);
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 0x14012e8b0
bool TESFile::CloseTES(bool abForceClose) {
    if (!abForceClose && DAT_1458cf080 && !DAT_1458cf080->bClearingData)
        return true;
    MemoryContext context(9);
    while (m_grouplist.m_item) {
        if (DAT_146a8c6f9)
            FUN_140130740(this);
        else
            FUN_140130910(this);
    }
    if (m_pFile) {
        delete m_pFile;
        m_pFile = 0;
    }
    if (pDecompressedFormBuffer) {
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
    if (m_pLockedFile) {
        char szFilename[260], szTempname[260];
        strcpy_s(szFilename, m_Path);
        strcat_s(szFilename, m_Filename);
        strcpy_s(szTempname, m_Path);
        char* extension = strchr(m_Filename, '.');
        if (extension) {
            *extension = 0;
            strcat_s(szTempname, m_Filename);
            strcat_s(szTempname, ".tes");
            *extension = '.';
        } else {
            strcat_s(szTempname, m_Filename);
            strcat_s(szTempname, ".tes");
        }
        delete m_pLockedFile;
        m_pLockedFile = 0;
        if (FUN_141b474c0(szFilename) || rename(szTempname, szFilename)) {
            m_lastError = 9;
            FUN_141b15ee0("ShowNext", 0, 0, 0);
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14012e8b0

// @f4 0x14012eaf0
namespace f4m_14012eaf0 {
struct TESDataHandler {
    char state[0x100d];
    bool bClearingData;
};
extern TESDataHandler* DAT_1458cf080;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8c6f9;

struct BSFile {
    virtual ~BSFile();
};
struct FORM_GROUP;
struct TESFile {
    unsigned m_lastError;
    char threadAndCache[0x44];
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* bitArrays[3];
    char m_Filename[260];
    char m_Path[260];
    char parseState[120];
    BSSimpleList<FORM_GROUP*> m_grouplist;
    char headerAndMasters[152];
    char* pDecompressedFormBuffer;
    unsigned iDecompressedFormBufferSize;
    bool CloseTES(bool abForceClose);
    bool DeleteTES();
};
extern void FUN_140130740(TESFile*);
extern void FUN_140130910(TESFile*);
extern int FUN_141b474c0(const char*);
extern void FUN_141b15ee0(const char*, void*, void*, void*);
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

inline bool TESFile::CloseTES(bool abForceClose) {
    if (!abForceClose && DAT_1458cf080 && !DAT_1458cf080->bClearingData)
        return true;
    MemoryContext context(9);
    while (m_grouplist.m_item) {
        if (DAT_146a8c6f9)
            FUN_140130740(this);
        else
            FUN_140130910(this);
    }
    if (m_pFile) {
        delete m_pFile;
        m_pFile = 0;
    }
    if (pDecompressedFormBuffer) {
        pDecompressedFormBuffer = 0;
        iDecompressedFormBufferSize = 0;
    }
    if (m_pLockedFile) {
        char szFilename[260], szTempname[260];
        strcpy_s(szFilename, m_Path);
        strcat_s(szFilename, m_Filename);
        strcpy_s(szTempname, m_Path);
        char* extension = strchr(m_Filename, '.');
        if (extension) {
            *extension = 0;
            strcat_s(szTempname, m_Filename);
            strcat_s(szTempname, ".tes");
            *extension = '.';
        } else {
            strcat_s(szTempname, m_Filename);
            strcat_s(szTempname, ".tes");
        }
        delete m_pLockedFile;
        m_pLockedFile = 0;
        if (FUN_141b474c0(szFilename) || rename(szTempname, szFilename)) {
            m_lastError = 9;
            FUN_141b15ee0("ShowNext", 0, 0, 0);
            return false;
        }
    }
    return true;
}

// src: PC_PDB_2019 0x14012eaf0
bool TESFile::DeleteTES() {
    MemoryContext context(9);
    CloseTES(false);
    char szFilename[260];
    strcpy_s(szFilename, m_Path);
    strcat_s(szFilename, m_Filename);
    return FUN_141b474c0(szFilename) == 0;
}
}   // namespace f4m_14012eaf0

// @f4 0x14012ed70
namespace f4m_14012ed70 {
union ULARGE_INTEGER {
  struct {
    unsigned long LowPart, HighPart;
  };
  unsigned __int64 QuadPart;
};
class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *data;
    AutoScrapBuffer(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    ~AutoScrapBuffer();
  };
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment,
                 bool abAlignmentRequired);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
static inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980;
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
extern void FUN_141b10fd0(void *);
extern void FUN_141b10d00(void *);
extern bool FUN_141b10f40(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize,
                          unsigned int auiElemSize);
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
struct InteriorCellOffsetDataStruct {
  unsigned uiCellID, uiOffset, uiSize;
};
class InteriorCellOffsetArray {
public:
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
  InteriorCellOffsetArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
  }
  void *operator new(size_t aSize) {
    return GetMemoryManager().Allocate(aSize, 0, false);
  }
  void operator delete(void *) {}
  void SetAllocSize(unsigned auiNewAllocSize) {
    struct AllocatorFunctor {
      const void *const *table;
      InteriorCellOffsetArray *allocator;
    };
    AllocatorFunctor functor = {DAT_142c4a948, this};
    FUN_141b10f40(&base, &functor, allocator.capacity, auiNewAllocSize,
                  sizeof(InteriorCellOffsetDataStruct));
    functor.table = DAT_142c496c8;
  }
};
class BSFile {
public:
  virtual void BSFile0();
  virtual void BSFile1();
  virtual void BSFile2();
  virtual void BSFile3();
  virtual void BSFile4();
  virtual void BSFile5();
  virtual void BSFile6();
  virtual void Seek(int aiOffset, int aiWhence);
  virtual void BSFile8();
  virtual void BSFile9();
  virtual void BSFile10();
  virtual unsigned GetFileSize();
};
struct FORM {
  unsigned form, length, flags, formID, versionControl;
  unsigned short formVersion, vcVersion;
};
struct FILE_HEADER {
  float fVersion;
  unsigned uiFormCount, uiNextFormID;
};
class BSStringT {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
};
extern bool FUN_140044040(BSStringT *self, char const *apString,
                          unsigned __int64 auiMaxLen);
extern int FUN_1401537f0(unsigned int aiFormString);
extern int DAT_142e0f0b0[];
extern unsigned DAT_1436d67f8;
extern const char DAT_142c57af8[], DAT_142c57afc[];
class NiFile {
public:
  enum OpenMode { READ_ONLY };
};
enum TES_RETURN_CODE { TES_SUCCESS = 0, TES_OPEN_FAILED = 2, TES_NOT_TES = 11 };
class TESFile {
public:
  TES_RETURN_CODE m_lastError;
  char fileState[0x50 - 4];
  BSFile *m_pFile;
  char bitArrays[0x70 - 0x58];
  char m_Filename[260];
  char m_Path[260];
  char bufferState[0x29c - 0x278];
  FORM m_currentform;
  unsigned m_currentchunkID;
  unsigned m_actualChunkSize;
  unsigned m_filesize;
  unsigned m_fileoffset;
  unsigned m_formoffset;
  unsigned m_chunkoffset;
  char saveState[0x300 - 0x2cc];
  bool bHasGroups;
  char fileInfo[0x328 - 0x301];
  FILE_HEADER fileHeaderInfo;
  unsigned m_Flags;
  BSSimpleList<char *> listMasters;
  BSSimpleList<ULARGE_INTEGER *> listMastersData;
  unsigned iMasterCount;
  TESFile **m_pMasterPtrs;
  unsigned long long DeletedFormTime;
  unsigned char cCompileIndex;
  unsigned short sSmallFileCompileIndex;
  BSStringT cCreatedBy;
  BSStringT cSummary;
  char decompression[0x3b8 - 0x398];
  InteriorCellOffsetArray *pInteriorCellOffsetData;

protected:
  void ClearMasterLists();
  bool ReadFormHeader();
  bool ReadChunkHeader();

public:
  bool OpenTES(const char *apPath, const char *apFilename,
               NiFile::OpenMode aeAccessmode, bool abLock);
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool NextChunk();
  bool NextForm(bool abSkipIgnored);
  __forceinline int GetFormType() {
    if (!m_currentform.form) {
      if (!ReadFormHeader())
        return 0;
      m_currentchunkID = 0;
      m_actualChunkSize = 0;
      ReadChunkHeader();
    }
    return FUN_1401537f0(m_currentform.form);
  }
  __forceinline void SetOffsetToStart() {
    if (m_pFile)
      m_pFile->Seek(0, DAT_142e0f0b0[0]);
    m_fileoffset = 0;
    m_formoffset = 0;
    m_chunkoffset = 0;
    memset(&m_currentform, 0, sizeof(m_currentform));
    GetFormType();
  }
  __forceinline bool IsExtension(const char *apExtension) const {
    return !_stricmp(m_Filename + strlen(m_Filename) - 3, apExtension);
  }
  TES_RETURN_CODE LoadTESInfo(TESFile *apParentFile);
};
static __forceinline bool IsGroupOrNone(unsigned char aeType) {
  if (aeType == 0 || aeType == 2)
    return true;
  return false;
}
template <class T> static __forceinline void AddTail(BSSimpleList<T> &arList, T aItem) {
  BSSimpleList<T> *node = &arList;
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item) {
    typedef BSSimpleList<T> Node;
    void *storage = GetMemoryManager().Allocate(sizeof(Node), 0, false);
    Node value = {aItem, 0};
    node->m_pkNext = new (storage) Node(value);
  } else {
    node->m_item = aItem;
  }
}

// src: PC_PDB_2019 0x14012ed70
TES_RETURN_CODE TESFile::LoadTESInfo(TESFile *apParentFile) {
  MemoryContext context(0x61);
  ClearMasterLists();
  if (!m_pFile) {
    if (!OpenTES(m_Path, m_Filename, NiFile::READ_ONLY, false))
      return TES_OPEN_FAILED;
  } else {
    SetOffsetToStart();
  }
  m_filesize = m_pFile->GetFileSize();
  if (m_currentform.form != DAT_1436d67f8)
    return TES_NOT_TES;
  if (apParentFile)
    pInteriorCellOffsetData = apParentFile->pInteriorCellOffsetData;
  else
    pInteriorCellOffsetData = new InteriorCellOffsetArray;
  do {
    switch (static_cast<int>(m_currentchunkID)) {
    case 'MANC': {
      MemoryManager::AutoScrapBuffer buff(m_actualChunkSize, 8);
      char *pBuffer = buff.data;
      GetChunkData(pBuffer, 0x200);
      FUN_140044040(&cCreatedBy, pBuffer, 0);
      break;
    }
    case 'MANS': {
      MemoryManager::AutoScrapBuffer buff(m_actualChunkSize, 8);
      char *pBuffer = buff.data;
      GetChunkData(pBuffer, 0x200);
      FUN_140044040(&cSummary, pBuffer, 0);
      break;
    }
    case 'CCNI': {
      unsigned uiownedInteriorCellCount = 0;
      GetChunkData(&uiownedInteriorCellCount, sizeof(uiownedInteriorCellCount));
      if (!apParentFile)
        pInteriorCellOffsetData->SetAllocSize(
            uiownedInteriorCellCount * sizeof(InteriorCellOffsetDataStruct));
      break;
    }
    case 'ATAD': {
      ULARGE_INTEGER *pData = static_cast<ULARGE_INTEGER *>(
          GetMemoryManager().Allocate(sizeof(ULARGE_INTEGER), 0, false));
      GetChunkData(pData, sizeof(ULARGE_INTEGER));
      if (pData)
        AddTail(listMastersData, pData);
      break;
    }
    case 'TSAM': {
      unsigned uiSize = m_actualChunkSize;
      char *pMaster =
          static_cast<char *>(GetMemoryManager().Allocate(uiSize, 0, false));
      GetChunkData(pMaster, uiSize);
      if (pMaster)
        AddTail(listMasters, pMaster);
      ++iMasterCount;
      break;
    }
    case 'RDEH':
      GetChunkData(&fileHeaderInfo, sizeof(fileHeaderInfo));
      if (fileHeaderInfo.uiNextFormID <= 0x7ff)
        fileHeaderInfo.uiNextFormID = 0x800;
      fileHeaderInfo.uiNextFormID =
          (fileHeaderInfo.uiNextFormID & 0xffffff) | (cCompileIndex << 24);
      break;
    }
  } while (NextChunk());
  m_Flags &= ~0x391u;
  m_Flags |= m_currentform.flags & 0x391;
  if (IsExtension(DAT_142c57af8) || IsExtension(DAT_142c57afc))
    m_Flags |= 1;
  if (IsExtension(DAT_142c57afc))
    m_Flags |= 0x200;
  while (GetFormType() == 1)
    NextForm(true);
  bHasGroups = IsGroupOrNone(static_cast<unsigned char>(GetFormType()));
  SetOffsetToStart();
  return TES_SUCCESS;
}
}   // namespace f4m_14012ed70
