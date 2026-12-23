// src/f4staging/f4blk_141db0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include "MemoryManager.h"

// @f4 0x141db92b0
namespace f4m_141db92b0 {
struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
  uint32_t saved;
};

class BSEventFlag {
public:
  void *handle;
};

namespace BSJobs {
class JobList {
public:
  static void operator delete(void *apMem) {
    MemoryManager::Instance().Deallocate(apMem, false);
  }
  ~JobList();
  void *impl;
};
}

class hkThreadPool : public hkReferencedObject {
public:
  char hkThreadPoolData[0x20 - 0x10];
};

class hkJobQueue {
public:
  static void operator delete(void *p, size_t size) {
    hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(size));
  }
  ~hkJobQueue();
  char data[0x350];
};

class bhkMultithreadedSystem {
public:
  void *singletonBase;
  SettingT<INISettingCollection> iNumThreads;
  unsigned int uiMTResourceOwner;
  hkJobQueue *pJobQueue;
  hkThreadPool *pJobThreadPool;
  BSEventFlag JobsComplete;
  BSJobs::JobList *pJobList;
  void QuitMTSystem();
};

// src: PC_PDB_2019 0x141db92b0
void bhkMultithreadedSystem::QuitMTSystem() {
  ScopedMemoryContext context(50);
  if (uiMTResourceOwner) {
    delete pJobQueue;
    pJobQueue = 0;
    if (pJobThreadPool)
      pJobThreadPool->removeReference();
    pJobThreadPool = 0;
    delete pJobList;
    pJobList = 0;
  }
  uiMTResourceOwner = 0;
}
}   // namespace f4m_141db92b0

// @f4 0x141db9c60
namespace f4m_141db9c60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// src: PC_PDB_2019 (MemoryContextScope)
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// src: Gamebryo NiBinaryStream (only the read path used here)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual size_t DoRead(void* apvBuffer, size_t auiBytes);

    size_t Read(void* apvBuffer, size_t auiBytes)
    {
        size_t uiBytesRead = DoRead(apvBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    size_t m_uiAbsoluteCurrentPos;   // 08
};

// src: Gamebryo NiStream (only the input stream used here)
class NiStream
{
public:
    char cPad[0x398];
    NiBinaryStream* m_pkIstr;   // 398
};

template <typename T>
inline void NiStreamLoadBinary(NiStream& arStream, T& aValue)
{
    arStream.m_pkIstr->Read(&aValue, sizeof(T));
}

namespace bhkStream
{
    int LoadBinary(NiStream& arStream, hkArray<unsigned int, hkContainerHeapAllocator>& arArray);
}

// src: PC_PDB_2019 0x141db9c60
int bhkStream::LoadBinary(NiStream& arStream, hkArray<unsigned int, hkContainerHeapAllocator>& arArray)
{
    MemoryContextScope kContext(50);
    int ielements = 0;
    NiStreamLoadBinary(arStream, ielements);
    arArray.clearAndDeallocate();
    arArray.setSize(ielements);
    int iBytes = ielements * sizeof(unsigned int);
    for (int i = 0; i < ielements; ++i)
    {
        NiStreamLoadBinary(arStream, arArray[i]);
    }
    return iBytes;
}
}   // namespace f4m_141db9c60

// @f4 0x141db9fb0
namespace f4m_141db9fb0 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) throw() {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) throw() { m_pkIstr->Read(&value, sizeof(T)); }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class hknpShape;
namespace hkSerializeUtil {
struct ErrorDetails;
}
extern hknpShape* FUN_14005d7e0(const void* buf, int bufLen, hkSerializeUtil::ErrorDetails* errorOut) throw();

template <typename T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int n) : m_data(hkAllocateStack<T>(n)), m_size(n) {}
    ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
    T* begin() { return m_data; }
    T* m_data;
    int m_size;
};

namespace bhkStream {
unsigned int LoadBinary(NiStream& arStream, hknpShape*& apShape);
}

// src: PC_PDB_2019 0x141db9fb0
unsigned int bhkStream::LoadBinary(NiStream& arStream, hknpShape*& apShape)
{
    MemoryContext context(0x32);
    int isize = 0;
    unsigned int uiBytesRead = sizeof(isize);
    arStream.Read(isize);
    if (isize) {
        hkLocalBuffer<char> buffer(isize);
        arStream.m_pkIstr->Read(buffer.begin(), isize);
        apShape = FUN_14005d7e0(buffer.begin(), isize, 0);
        uiBytesRead += isize;
    }
    return uiBytesRead;
}
}   // namespace f4m_141db9fb0
