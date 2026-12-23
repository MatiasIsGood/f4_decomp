// src/f4staging/f4blk_141b50000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include <io.h>

// @f4 0x141b54110
namespace f4m_141b54110 {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElem) : m_pElem(apElem) {}
        ~iterator() {}
        T* operator->() const { return m_pElem; }

    private:
        T* m_pElem;
    };

    bool empty() const { return size == 0; }
    iterator back() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + (size - 1)); }
};

template <class T>
class BSTAtomicValue
{
public:
    T value;
};

class BSEventFlag
{
public:
    void* hEvent;
};

namespace BSJobs {

class JobListLocal
{
public:
    struct JobInstance;

    bool TryWait();
    void Wait();
    void Reset();
    bool IsDone() const { return (Flags >> 1) & 1; }

    BSTArray<JobInstance, BSTArrayHeapAllocator> JobA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountAStatic;
    BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator> StalledJobCountA;
    BSFixedString Name;
    BSEventFlag ThreadSignOffEvent;
    BSTAtomicValue<__int64> lDoneGuards[4];
    BSTAtomicValue<__int64> CurrentJob;
    BSTAtomicValue<__int64> lNumThreadsSignedUp;
    BSTAtomicValue<__int64> lVersion;
    BSTAtomicValue<__int64>* lpWaitForGuard;
    BSEventFlag* pEventFlag;
    unsigned int NumSyncs;
    unsigned int LastSignalJob;
    unsigned int CurrentDoneGuard;
    unsigned int UsedThreads;
    unsigned int Flags;
    unsigned char OverallPriority;
};

inline void JobListLocal::Wait()
{
    if (!JobA.empty())
    {
        if (IsDone())
            return;
        if (SignalJobCountA.empty())
            return;
        while (SignalJobCountA.back()->value > 0)
            SwitchToThread();
        _InterlockedIncrement64(&lVersion.value);
        while (lNumThreadsSignedUp.value > 0)
            WaitForSingleObjectEx(ThreadSignOffEvent.hEvent, 0xffffffff, 0);
        Reset();
    }
    Flags |= 2;
}

// src: PC_PDB_2019 0x141b54110
bool JobListLocal::TryWait()
{
    if (!JobA.empty() && SignalJobCountA.back()->value > 0)
        return false;
    Wait();
    return true;
}

}
}   // namespace f4m_141b54110

// @f4 0x141b542f0
namespace f4m_141b542f0 {
class BSIntrusiveRefCounted {public:BSIntrusiveRefCounted():refCount(0){}unsigned int refCount;};
class BSSystemFileAsyncFunctor {
public:
    BSSystemFileAsyncFunctor():uiState(0),Data(){}
    virtual ~BSSystemFileAsyncFunctor();
    volatile unsigned int uiState;
    unsigned int RequestingThread;
    OVERLAPPED Data;
};
class BSCriticalSection {public:BSCriticalSection(){InitializeCriticalSection(&section);}CRITICAL_SECTION section;};
class BSEventFlag {public:BSEventFlag():event(CreateEventA(0,FALSE,FALSE,0)){}HANDLE event;};
extern char DAT_1438cc980[];extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager& GetSingleton(){if(DAT_1438cce00!=2)UpdateInitState(DAT_1438cc980,&DAT_1438cce00);return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);}
    void* Allocate(size_t,unsigned int,bool);
protected:static void UpdateInitState(char*,unsigned int*);
};
namespace BSBTreeFile {
struct PageInfo {uint64_t state[3];};
class PageInfoTable {
public:
    static unsigned int QRequiredTableSize(unsigned int);
    PageInfoTable(PageInfo**,unsigned int,PageInfo*,unsigned int);
    PageInfo *pAvail,*pLRU;
    PageInfo** ppTable;
    PageInfo* pInfoA;
    unsigned int uiTableSize,uiActiveCount,uiDirtyOnLRU;
};
template<int PageBits> class PageCache : public PageInfoTable {
public:
    __forceinline PageCache(PageInfo** table,unsigned int tableSize,PageInfo* info,unsigned int count,char* pages):PageInfoTable(table,tableSize,info,count),pMemory(pages),uiPageCount(count){}
    char* pMemory;
    unsigned int uiPageCount;
};
}
class BSFile {public:class PageCache;};
class BSFile::PageCache : public BSIntrusiveRefCounted {
public:
    struct PhysReadType : public BSSystemFileAsyncFunctor {PhysReadType():Transferred(0){}virtual ~PhysReadType();uint64_t Transferred;};
    struct ReadState {uint64_t TotalBytes,FilePage;volatile unsigned int Tag;unsigned int TagValue;};
    PageCache(unsigned int aPageCount);
    PhysReadType PhysRead;
    BSCriticalSection Prot;
    BSEventFlag ReadFinishedEvent;
    const unsigned int PageCount;
    void* pPageRoot;
    char* pMemoryRoot;
    BSBTreeFile::PageCache<16> Cache;
    ReadState* pReadStateA;
    static void* AllocatePages(unsigned int count){size_t bytes=size_t(count)<<16;void* pages=VirtualAlloc(0,bytes,MEM_RESERVE,PAGE_READWRITE);if(pages)VirtualAlloc(pages,bytes,MEM_COMMIT,PAGE_READWRITE);return pages;}
    static char* AllocateTable(unsigned int count){size_t bytes=(size_t(BSBTreeFile::PageInfoTable::QRequiredTableSize(count))+size_t(count)*3)*8;return static_cast<char*>(MemoryManager::GetSingleton().Allocate(bytes,0,false));}
};
// src: PC_PDB_2019 0x141b542f0
BSFile::PageCache::PageCache(unsigned int aPageCount):PageCount(aPageCount),pPageRoot(AllocatePages(aPageCount)),pMemoryRoot(AllocateTable(aPageCount)),Cache(reinterpret_cast<BSBTreeFile::PageInfo**>(pMemoryRoot),BSBTreeFile::PageInfoTable::QRequiredTableSize(aPageCount),reinterpret_cast<BSBTreeFile::PageInfo*>(pMemoryRoot+size_t(BSBTreeFile::PageInfoTable::QRequiredTableSize(aPageCount))*8),aPageCount,static_cast<char*>(pPageRoot)) {
    MemoryManager& memory=MemoryManager::GetSingleton();
    size_t bytes=size_t(aPageCount)*sizeof(ReadState);
    pReadStateA=static_cast<ReadState*>(memory.Allocate(bytes,0,false));
    memset(pReadStateA,0,bytes);
}
}   // namespace f4m_141b542f0

// @f4 0x141b54c50
namespace f4m_141b54c50 {
class BSSystemFile;
extern BSSystemFile *FUN_141b473c0(BSSystemFile *self, BSSystemFile *source);
class BSSystemFile {
public:
  unsigned flags;
  void *file;
  BSSystemFile(BSSystemFile &&source) { FUN_141b473c0(this, &source); }
  ~BSSystemFile();
};

class NiFile {
public:
  enum OpenMode { ReadOnly, WriteOnly, ReadWrite, AppendOnly };
  virtual ~NiFile();
  size_t absoluteCurrentPos;
  size_t m_uiBufferAllocSize, m_uiBufferReadSize, m_uiPos, m_uiCurrentFilePos;
  char *m_pBuffer;
  BSSystemFile m_kFile;
  OpenMode m_eMode;
  bool m_bGood;
protected:
  NiFile();
};

struct PageCachePointer {
  void *ptr;
  PageCachePointer() : ptr(0) {}
};
class BSFile : public NiFile {
public:
  bool Exists() const {
    unsigned kind = m_kFile.flags & 0x3fffffff;
    if (kind == 0 || kind == 3) return true;
    return _access(pFileName, 0) != -1;
  }
  BSFile(const char *apName, OpenMode aeMode, size_t auiBufferSize, bool abTextMode);
  bool bUseAuxBuffer;
  char *m_pAuxBuffer;
  int iAuxTrueFilePos;
  unsigned iAuxBufferMinIndex, iAuxBufferMaxIndex;
  char pFileName[260];
  size_t uiResult, uiIOSize, uiTrueFilePos, uiFileSize;
  bool bVirtualAlloc;
  PageCachePointer spPageCache;
  unsigned PathID, uiStreamerPriority;
  unsigned char BasePageOffset;
  bool bReadThroughStreamer;
};
extern bool FUN_141b55170(BSFile *self, bool, bool abTextMode);

// src: PC_PDB_2019 0x141b54c50
BSFile::BSFile(const char *apName, OpenMode aeMode, size_t auiBufferSize, bool abTextMode)
    : PathID(-1), bReadThroughStreamer(false) {
  m_eMode = aeMode;
  m_uiBufferAllocSize = auiBufferSize;
  m_uiBufferReadSize = 0;
  m_uiPos = 0;
  m_pBuffer = 0;
  { BSSystemFile oldFile(static_cast<BSSystemFile &&>(m_kFile)); }
  uiTrueFilePos = 0;
  uiIOSize = 0;
  uiResult = 0;
  uiFileSize = 0;
  bUseAuxBuffer = false;
  m_pAuxBuffer = 0;
  iAuxTrueFilePos = -1;
  iAuxBufferMinIndex = iAuxBufferMaxIndex = 0;
  if (strlen(apName) >= sizeof(pFileName)) {
    pFileName[0] = 0;
  } else {
    strcpy_s(pFileName, sizeof(pFileName), apName);
    if (aeMode == WriteOnly || aeMode == AppendOnly)
      FUN_141b55170(this, false, abTextMode);
  }
  if (aeMode == ReadOnly) {
    m_bGood = Exists();
  }
}
}   // namespace f4m_141b54c50
