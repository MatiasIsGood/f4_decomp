// src/f4staging/f4blk_140120000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x14012fa50
namespace f4m_14012fa50 {
typedef void *HANDLE;
static const unsigned MAX_PATH = 260;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
union ULARGE_INTEGER {
  struct {
    unsigned long LowPart, HighPart;
  };
  unsigned __int64 QuadPart;
};
extern "C" __declspec(dllimport) HANDLE __stdcall
FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);

class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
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
extern const char DAT_142c57b00[];
extern int FormatTextBuffer(char *, size_t, const char *, ...);
class TESFile {
public:
  char fileState[112];
  char m_Filename[260];
  char pathAndHeaders[452];
  BSSimpleList<char *> listMasters;
  BSSimpleList<ULARGE_INTEGER *> listMastersData;
  unsigned iMasterCount;
  void AddMaster(const char *szMaster);
};

// src: PC_PDB_2019 0x14012fa50
void TESFile::AddMaster(const char *szMaster) {
  if (!_stricmp(m_Filename, szMaster))
    return;
  MemoryContext context(97);
  size_t length = strlen(szMaster);
  char *name =
      static_cast<char *>(GetMemoryManager().Allocate(length + 1, 0, false));
  strcpy_s(name, length + 1, szMaster);
  if (name) {
    BSSimpleList<char *> *node = &listMasters;
    while (node->m_pkNext)
      node = node->m_pkNext;
    if (node->m_item) {
      typedef BSSimpleList<char *> Node;
      void *storage = GetMemoryManager().Allocate(sizeof(Node), 0, false);
      Node value = {name, 0};
      node->m_pkNext = new (storage) Node(value);
    } else {
      node->m_item = name;
    }
  }
  char message[MAX_PATH];
  WIN32_FIND_DATAA fdata;
  FormatTextBuffer(message, sizeof(message), DAT_142c57b00, szMaster);
  HANDLE file = FindFirstFileA(message, &fdata);
  if (file != reinterpret_cast<HANDLE>(-1))
    FindClose(file);
  else
    memset(&fdata, 0, sizeof(fdata));
  ULARGE_INTEGER *size = static_cast<ULARGE_INTEGER *>(
      GetMemoryManager().Allocate(sizeof(ULARGE_INTEGER), 0, false));
  size->LowPart = fdata.nFileSizeLow;
  size->HighPart = fdata.nFileSizeHigh;
  {
    BSSimpleList<ULARGE_INTEGER *> *node = &listMastersData;
    while (node->m_pkNext)
      node = node->m_pkNext;
    if (node->m_item) {
      typedef BSSimpleList<ULARGE_INTEGER *> Node;
      void *storage = GetMemoryManager().Allocate(sizeof(Node), 0, false);
      Node value = {size, 0};
      node->m_pkNext = new (storage) Node(value);
    } else {
      node->m_item = size;
    }
  }
  ++iMasterCount;
}
}   // namespace f4m_14012fa50

// @f4 0x14012fcf0
namespace f4m_14012fcf0 {
// src: PC_PDB_2019 0x14012fcf0

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct TlsScopeGuard {
    TlsScopeGuard(uint32_t val) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = val; }
    ~TlsScopeGuard() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x14012fcf0
class TESFile {
public:
    void AddMaster(const char* apFileName);
    bool AddMasters(BSSimpleList<TESFile*>* apMasterFiles);

    uint8_t unk00[0x70];
    char fileName[0x334 - 0x70]; // +0x70
    uint32_t flags334; // +0x334
    BSSimpleList<const char*> masterNames; // +0x338
};

// src: PC_PDB_2019 0x14012fcf0
bool TESFile::AddMasters(BSSimpleList<TESFile*>* apMasterFiles)
{
    TlsScopeGuard tlsGuard(0x61);
    bool bAdded = false;
    if (apMasterFiles) {
        BSSimpleList<TESFile*>* pNode = apMasterFiles;
        do {
            if (!pNode->m_pkNext && !pNode->m_item) {
                break;
            }
            TESFile* pFile = pNode->m_item;
            if ((pFile->flags334 & 1) && pFile != this) {
                BSSimpleList<const char*>* pMaster = &masterNames;
                bool bFound = false;
                while (pMaster && (pMaster->m_pkNext || pMaster->m_item)) {
                    if (_stricmp(pMaster->m_item, pFile->fileName) == 0) {
                        bFound = true;
                        break;
                    }
                    pMaster = pMaster->m_pkNext;
                }
                if (!bFound) {
                    AddMaster(pFile->fileName);
                    bAdded = true;
                }
            }
            pNode = pNode->m_pkNext;
        } while (pNode);
    }
    return bAdded;
}
}   // namespace f4m_14012fcf0

// @f4 0x14012fe00
namespace f4m_14012fe00 {
union _ULARGE_INTEGER {
    unsigned __int64 QuadPart;
};

extern void FUN_140136440(BSSimpleList<char*>*, void*, void*);
extern void FUN_140136510(BSSimpleList<_ULARGE_INTEGER*>*, void*, void*);

struct MemoryContextScope {
    unsigned uiPrevious;
    MemoryContextScope(unsigned uiContext) : uiPrevious(DAT_146a8c9c0) {
        DAT_146a8c9c0 = uiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

template <class T>
static __forceinline void ListRemoveAll(BSSimpleList<T>* p);

template <>
__forceinline void ListRemoveAll<char*>(BSSimpleList<char*>* p) {
    FUN_140136440(p, 0, 0);
}

template <>
__forceinline void ListRemoveAll<_ULARGE_INTEGER*>(BSSimpleList<_ULARGE_INTEGER*>* p) {
    FUN_140136510(p, 0, 0);
}

template <class T>
static __forceinline bool ListIsEmpty(const BSSimpleList<T>* p) {
    return !p->m_pkNext && !p->m_item;
}

template <class T>
static __forceinline void ListDeleteNode(BSSimpleList<T>* pNode) {
    ListRemoveAll(pNode);
    MemoryManager::Instance().Deallocate(pNode, false);
}

template <class T>
static __forceinline void ListRemoveHead(BSSimpleList<T>* pList) {
    BSSimpleList<T>* pNext = pList->m_pkNext;
    if (pNext) {
        pList->m_pkNext = pNext->m_pkNext;
        pList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        ListDeleteNode(pNext);
    } else {
        pList->m_item = 0;
    }
}

template <class T>
static __forceinline void ListRemove(BSSimpleList<T>* pList, T aItem) {
    if (!aItem || ListIsEmpty(pList))
        return;
    BSSimpleList<T>* pCur = pList;
    BSSimpleList<T>* pPrev = pList;
    do {
        if (pCur->m_item == aItem)
            break;
        pPrev = pCur;
        pCur = pCur->m_pkNext;
    } while (pCur);
    if (pCur) {
        if (pCur == pList) {
            ListRemoveHead(pList);
        } else {
            pPrev->m_pkNext = pCur->m_pkNext;
            pCur->m_pkNext = 0;
            ListDeleteNode(pCur);
        }
    }
}

class TESFile {
public:
    char pad000[0x338];
    BSSimpleList<char*> listMasters;
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;
    unsigned int iMasterCount;
    char pad35C[0x64];

    void RemoveMaster(unsigned int aiIndex);
};

// src: PC_PDB_2019 0x14012fe00
void TESFile::RemoveMaster(unsigned int aiIndex) {
    MemoryContextScope context(97);
    if (!aiIndex)
        return;

    BSSimpleList<char*>* pMaster = &listMasters;
    BSSimpleList<_ULARGE_INTEGER*>* pData = &listMastersData;
    BSSimpleList<char*>* pPrevMaster = 0;
    BSSimpleList<_ULARGE_INTEGER*>* pPrevData = 0;
    --aiIndex;

    while (pMaster && !ListIsEmpty(pMaster)) {
        if (!aiIndex) {
            _ULARGE_INTEGER* pDataItem = pData->m_item;
            char* pMasterItem = pMaster->m_item;
            if (pPrevMaster) {
                ListRemove(pPrevMaster, pMasterItem);
                ListRemove(pPrevData, pDataItem);
            } else {
                ListRemoveHead(pMaster);
                ListRemoveHead(pData);
            }
            MemoryManager::Instance().Deallocate(pMasterItem, false);
            MemoryManager::Instance().Deallocate(pDataItem, false);
            --iMasterCount;
            return;
        }
        --aiIndex;
        pPrevData = pData;
        pData = pData->m_pkNext;
        pPrevMaster = pMaster;
        pMaster = pMaster->m_pkNext;
    }
}
}   // namespace f4m_14012fe00
