// src/f4staging/f4blk_141cb0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x141cb60b0
namespace f4m_141cb60b0 {
struct Allocator_141cb60b0;
struct Block_141cb60b0;

void FUN_141cb9540(Allocator_141cb60b0* allocator, Block_141cb60b0* block);
void FUN_141cb7640(Block_141cb60b0** root, Block_141cb60b0* block, Block_141cb60b0** existing);

struct Allocator_141cb60b0
{
    uint8_t* heapBase;                 
    Block_141cb60b0* root;             
    uint32_t freeCount;                
    uint32_t allocatedCount;           
};

struct Block_141cb60b0
{
    uint64_t size;                     
    Block_141cb60b0* previous;         
    uint8_t unk10[0x18];               
    Block_141cb60b0* listNext;         
    Block_141cb60b0* listPrev;         
};

struct BlockPrefix_141cb60b0
{
    uint64_t size;                     
    Block_141cb60b0* previous;         
};

static inline Block_141cb60b0* NextBlock_141cb60b0(Allocator_141cb60b0* allocator, Block_141cb60b0* block, uint64_t header)
{
    uint8_t* end = reinterpret_cast<uint8_t*>(block) + (header & 0x3fffffffffffffffULL) + 0x10;
    return end < allocator->heapBase + 0x2000000 ? reinterpret_cast<Block_141cb60b0*>(end) : 0;
}

// src: PC_PDB_2019 0x141cb60b0
void FUN_141cb60b0(Allocator_141cb60b0* allocator, uint8_t* memory)
{
    BlockPrefix_141cb60b0* prefix = reinterpret_cast<BlockPrefix_141cb60b0*>(memory - offsetof(Block_141cb60b0, unk10));
    Block_141cb60b0* block = reinterpret_cast<Block_141cb60b0*>(prefix);
    Block_141cb60b0* previous = prefix->previous;
    const uint64_t sizeMask = 0x3fffffffffffffffULL;
    const uint64_t allocatedBit = 0x8000000000000000ULL;

    while (previous != 0 && (previous->size & allocatedBit) == 0)
    {
        FUN_141cb9540(allocator, previous);
        uint64_t mergedSize = (block->size & sizeMask) + 0x10;
        previous->size += mergedSize;
        block = previous;
        previous = block->previous;
    }

    uint64_t header = block->size;
    Block_141cb60b0* following = NextBlock_141cb60b0(allocator, block, header);
    while (following != 0)
    {
        if ((following->size & allocatedBit) != 0)
        {
            following->previous = block;
            break;
        }
        uint64_t followingSize = following->size & sizeMask;
        block->size = header + 0x10 + followingSize;
        FUN_141cb9540(allocator, following);
        header = block->size;
        following = NextBlock_141cb60b0(allocator, block, header);
    }

    block->size &= 0x7fffffffffffffffULL;

    Block_141cb60b0* treeRoot = 0;
    FUN_141cb7640(&allocator->root, block, &treeRoot);
    Block_141cb60b0* found = treeRoot;

    if (found == block)
    {
        block->listPrev = block;
        block->listNext = block;
        block->size |= 0x4000000000000000ULL;
    }
    else
    {
        block->listPrev = found;
        block->listNext = found->listNext;
        found->listNext->listPrev = block;
        found->listNext = block;
    }

    ++allocator->freeCount;
    --allocator->allocatedCount;
}
}   // namespace f4m_141cb60b0

// @f4 0x141cb6200
namespace f4m_141cb6200 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned context) throw() : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

class BSEventFlag {
public:
  void *hEvent;
};

extern void FUN_141b10930(BSReadWriteLock *lock) throw();
extern void FUN_141b10bf0(BSReadWriteLock *lock) throw();
template <class T> struct BSAutoLockReadLockPolicy {
  static void Lock(T &lock) throw() { FUN_141b10930(&lock); }
  static void Unlock(T &lock) throw() { FUN_141b10bf0(&lock); }
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream() throw();
  unsigned uiTotalSize;
  long uiFlags;
  void IncRef() throw() {
    long current = uiFlags;
    long expected;
    do {
      expected = current;
      current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
    } while (current != expected);
  }
  void DecRef() throw() {
    long current = uiFlags;
    long expected, updated;
    do {
      expected = current;
      updated = current - 0x1000;
      current = _InterlockedCompareExchange(&uiFlags, updated, expected);
    } while (current != expected);
    if ((updated & 0xfffff000) == 0)
      delete this;
  }
};
} // namespace BSResource
template <class T> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) throw() {
    T *old = ptr;
    if (old != rhs.ptr) {
      ptr = rhs.ptr;
      if (ptr)
        ptr->IncRef();
      if (old)
        old->DecRef();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

class NiTexture;

namespace BSTextureStreamer {
class StreamDetailI;
struct ChunkDesc {
  unsigned __int64 uiOffset;
  unsigned uiSize;
  char pad0c[0xc];
};
struct RequestDesc {
  char pad00[0xc];
  unsigned char ucDataFileIndex;
  unsigned char ucMipCount;
  unsigned short usChunkOffset;
  char pad10[0x70];
};
struct TextureRequest {
  RequestDesc Desc;
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  void *Handle;
  NiTexture *spTexture;
  const char *Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;

  const ChunkDesc *GetChunks() const {
    return reinterpret_cast<const ChunkDesc *>(
        reinterpret_cast<const char *>(this) + Desc.usChunkOffset);
  }
};

struct InputStream {
  void *pBuffer;
  void *pad[3];
};

struct StreamedLoad {
  StreamDetailI *pZStream;
  const ChunkDesc *pChunks;
  const unsigned *pUncompressedSizes;
  InputStream *pStream;
  void *pCurrent;
  void *pEnd;
  void *pShadowBuffer;
  unsigned __int64 uiShadowBufferSize;
  unsigned uiMipCount;
  unsigned uiMip;
  unsigned uiChunk;
  unsigned uiFirstChunk;
  unsigned uiLastChunk;
};
} // namespace BSTextureStreamer

class TextureLoader {
public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
  virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void LoadStreamed(NiTexture *apTexture,
                            BSTextureStreamer::StreamedLoad *apLoad) throw();
  virtual void v29();
  virtual void LoadStreamedSlice(NiTexture *apTexture,
                                 BSTextureStreamer::StreamedLoad *apLoad,
                                 unsigned auiSlice) throw();
};
extern TextureLoader *DAT_145c08f08;
inline void LoadStreamedNoThrow(TextureLoader *apLoader, NiTexture *apTexture, BSTextureStreamer::StreamedLoad *apLoad) throw() {
  apLoader->LoadStreamed(apTexture, apLoad);
}
inline void LoadStreamedSliceNoThrow(TextureLoader *apLoader, NiTexture *apTexture, BSTextureStreamer::StreamedLoad *apLoad, unsigned auiSlice) throw() {
  apLoader->LoadStreamedSlice(apTexture, apLoad, auiSlice);
}

namespace BSTextureStreamer {
class Manager {
public:
  virtual unsigned ThreadProc();

  char pad08[0x98d80 - 8];
  StreamDetailI *pThreadZStream;
  void *pThreadShadowBuffer;
  TextureRequest *pRootRequest;
  TextureRequest *pLowestRequest;
  BSEventFlag HasWork;
  BSEventFlag AnyTextureComplete;
  BSReadWriteLock StreamArrayLock;
  void *Pg;
  char pad98dc0[0x20];
  BSTSmartPointer<BSResource::Stream> *pStreams;
  unsigned uiStreamCapacity;
  unsigned pad98dec;
  unsigned uiStreamCount;

  void DecompressStreamedLoad(TextureRequest *apReq);
  bool GetStream(unsigned auiIndex,
                 BSTSmartPointer<BSResource::Stream> &aspStream) throw() {
    bool bFound = auiIndex < uiStreamCount;
    if (bFound)
      aspStream = pStreams[auiIndex];
    return bFound;
  }
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;

// src: PC_PDB_2019 0x141cb6200
void Manager::DecompressStreamedLoad(TextureRequest *apReq) {
  MemoryContextScope memoryContext(0x2a);
  BSTSmartPointer<BSResource::Stream> spStream;
  BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
  if (GetStream(apReq->Desc.ucDataFileIndex, spStream)) {
    InputStream stream;
    StreamedLoad plst;
    plst.pZStream = pThreadZStream;
    plst.pEnd = 0;
    plst.uiMip = plst.uiChunk = 0;
    plst.pCurrent = 0;
    plst.pChunks = apReq->GetChunks();
    plst.pUncompressedSizes = apReq->uiUncompressedSizesA;
    plst.pStream = &stream;
    plst.pShadowBuffer = pThreadShadowBuffer;
    plst.uiShadowBufferSize = 0x80000;
    plst.uiMipCount = apReq->Desc.ucMipCount;
    plst.uiFirstChunk = apReq->usFirstDesiredChunk;
    plst.uiLastChunk = apReq->usLastDesiredChunk;
    stream.pBuffer = apReq->pInputBuffer;
    MemoryContextScope loadContext(0x2a);
    if (apReq->eType == 1)
      LoadStreamedSliceNoThrow(DAT_145c08f08, apReq->spTexture, &plst,
                                       apReq->uiMinLODOrSlice);
    else
      LoadStreamedNoThrow(DAT_145c08f08, apReq->spTexture, &plst);
  }
}
}   // namespace f4m_141cb6200

// @f4 0x141cb63e0
namespace f4m_141cb63e0 {
struct TextureResult
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TextureRequest
{
    TextureResult* result;
    uint64_t unk08;
    uint16_t width;
    uint16_t height;
    uint16_t depth;
    uint16_t levels;
};

void FUN_141ba5550(uint32_t format);
void* FUN_141ba5050(void* name, TextureRequest* request, void* data, uint64_t unused, bool flagA, bool flagB);
int FUN_141cb7c50(void* self, void* texture, void* name, TextureResult* result, uint32_t width, uint32_t height,
                  uint32_t depth, uint32_t levels, bool flag, uint32_t extra);
void FUN_141cb0aa0(void* manager, void* key, void** texture);
void FUN_141cb4a90(void* manager, void* key);
extern void* DAT_1458d0800;

bool FUN_141cb63e0(void* self, void* key, void* data, void* name, bool flagA, uint32_t format, bool flagB)
{
    FUN_141ba5550(format);
    TextureResult result;
    TextureRequest request;
    request.result = &result;
    void* texture = FUN_141ba5050(name, &request, data, 0, flagA, flagB);
    int error = FUN_141cb7c50(self, texture, name, &result, request.width, request.height, request.depth,
                              request.levels, false, 0);
    if (error == 0)
    {
        void* created = texture;
        FUN_141cb0aa0(DAT_1458d0800, key, &created);
    }
    else
        FUN_141cb4a90(DAT_1458d0800, key);
    return error == 0;
}
}   // namespace f4m_141cb63e0

// @f4 0x141cb64f0
namespace f4m_141cb64f0 {
struct RefCountedNode_141cb64f0
{
    void* dispatch;
    uint32_t unk08;
    uint32_t refState;
};

struct ReferenceArrayOwner_141cb64f0
{
    RefCountedNode_141cb64f0** items;
};

void FUN_141cb64f0(ReferenceArrayOwner_141cb64f0* owner, uint32_t firstIndex, uint32_t count)
{
    RefCountedNode_141cb64f0** slot = owner->items + firstIndex;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedNode_141cb64f0* node = *slot;
        if (node != 0)
        {
            uint32_t observed = node->refState;
            uint32_t desired;
            uint32_t previous;
            do
            {
                previous = observed;
                desired = previous - 0x1000;
                observed = _InterlockedCompareExchange((long*)&node->refState, desired, previous);
            } while (observed != previous);

            if ((desired & 0xfffff000) == 0)
            {
                void** vtable = (void**)node->dispatch;
                ((void (*)(RefCountedNode_141cb64f0*, int))vtable[0])(node, 1);
            }
        }
        ++slot;
    }
}
}   // namespace f4m_141cb64f0

// @f4 0x141cb65d0
namespace f4m_141cb65d0 {
extern "C" void* FUN_141cb8160(void* self);
extern "C" void FUN_140125320(void* self);
extern "C" void FUN_141cb3ed0(void* self, void* ptr);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* DAT_142c17500;

struct Cls_141cb65d0 {
    uint8_t unk00[0x98580];
    uint8_t unk98580[0x400];
    uint8_t unk98980[0x420];
    void* unk98da0;
};

struct RefCounted_141cb65d0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" bool FUN_141cb65d0(Cls_141cb65d0* self, void** param)
{
    void* rax = FUN_141cb8160(&self->unk98980);
    void* rsi = rax;
    bool bl = rax != nullptr;
    if (bl) {
        RefCounted_141cb65d0* rc = *reinterpret_cast<RefCounted_141cb65d0**>(param);
        _InterlockedIncrement(&rc->refCount);
        FUN_140125320(rsi);
        FUN_141cb3ed0(&self->unk98580, rsi);
        SetEvent(self->unk98da0);
    }
    return bl;
}
}   // namespace f4m_141cb65d0

// @f4 0x141cb6840
namespace f4m_141cb6840 {
void FUN_141cb3770(void* target, void* entry);

struct Entry_141cb6840 {
    char bytes[0x80];
};

struct Table_141cb6840 {
    Entry_141cb6840 entries[0x1f];  // 000
    char unkf80[0x7c];
    unsigned int count;              // ffc (the high bit is a flag)
};

// src: reasoned; when the index is in range, hands that entry to FUN_141cb3770; returns whether it was. Name unknown.
bool FUN_141cb6840(Table_141cb6840* table, unsigned int index, void* target)
{
    bool valid = index < (table->count & 0x7fffffff);
    if (valid) {
        FUN_141cb3770(target, &table->entries[index]);
    }
    return valid;
}
}   // namespace f4m_141cb6840

// @f4 0x141cb6880
namespace f4m_141cb6880 {
// Counted pointer whose count lives in the upper bits of the object's word at +0x0C.
struct CountedPointer {
    void* object;

    CountedPointer& FUN_140125260(const CountedPointer& other);
};

// Array of counted pointers.
struct CountedPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Owner of a counted-pointer array at +0x20.
struct PointerArrayOwner {
    void* unk00;                 // +0x00
    void* unk08;                 // +0x08
    void* unk10;                 // +0x10
    void* unk18;                 // +0x18
    CountedPointerArray entries; // +0x20

    bool FUN_141cb6880(CountedPointer& result, uint32_t index) const;
};

// Copies the entry at index into result; returns false when index is out of range.
bool PointerArrayOwner::FUN_141cb6880(CountedPointer& result, uint32_t index) const
{
    bool valid = index < entries.size;
    if (valid) {
        result.FUN_140125260(static_cast<const CountedPointer*>(entries.data)[index]);
    }
    return valid;
}
}   // namespace f4m_141cb6880

// @f4 0x141cb68b0
namespace f4m_141cb68b0 {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID, 12 bytes: a file, extension and directory hash; uiDir at 8, the other names assumed)
    struct ID
    {
        unsigned __int64 QFileAndExt() const { return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile; }
        bool operator==(const ID& arOther) const { return (QFileAndExt() == arOther.QFileAndExt()) & (uiDir == arOther.uiDir); }

        unsigned int uiFile;   // 0x00
        unsigned int uiExt;    // 0x04
        unsigned int uiDir;    // 0x08
    };
}

namespace BSResource
{
    class Stream;
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace BSTextureStreamer
{
    class Pager;
}

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSTextureIndex
{
    // src: PC_PDB_2019 (BSTSmallIndexScatterTable over the data file IDs, 32 bytes: a slot per ID hash, each holding the
    // file's index in its high half and the next slot of the chain in its low half, 0xffff ending either; field names
    // assumed)
    struct DataFileScatterTable
    {
        unsigned int QFirstSlot(unsigned int auiHash) const { return pSlots[auiHash & uiMask]; }
        unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

        void* pArray;           // 0x00
        unsigned int* pSlots;   // 0x08
        unsigned int uiSize;    // 0x10
        unsigned int uiMask;    // 0x14
        char cData18[0x20 - 0x18];
    };

    // src: PC_PDB_2019 (BSTextureIndex::Index<Pager, Header>, 3168 bytes: NameTable at 0, DataFileA at 0x20,
    // DataFileNameIDA at 0x38)
    template <class Pager, class Header>
    class Index
    {
    public:
        unsigned int GetDataFileIndex(const BSResource::ID& aNameID);

        DataFileScatterTable NameTable;                                                                            // 0x00
        BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataFileA;   // 0x20
        BSResource::ID DataFileNameIDA[256];                                                                       // 0x38
    };

    // The index of the data file with this ID, or the data file count when there is none.
    // src: PC_PDB_2019 0x141cb68b0
    template <class Pager, class Header>
    unsigned int Index<Pager, Header>::GetDataFileIndex(const BSResource::ID& aNameID)
    {
        unsigned int uiSlot = NameTable.QFirstSlot(aNameID.uiFile);
        unsigned int uiIndex = DataFileA.size;
        if ((uiSlot & 0xffff0000) != 0xffff0000)
        {
            const unsigned int uiFirst = uiSlot >> 16;
            if (DataFileNameIDA[uiFirst] == aNameID)
                uiIndex = uiFirst;
            else
            {
                const unsigned int uiNotFound = DataFileA.size;
                const DataFileScatterTable& rTable = NameTable;
                while (uiIndex == uiNotFound && (uiSlot & 0xffff) != 0xffff)
                {
                    uiSlot = rTable.QNextSlot(uiSlot);
                    const unsigned int uiFile = uiSlot >> 16;
                    if (DataFileNameIDA[uiFile] == aNameID)
                        uiIndex = uiFile;
                }
            }
        }
        return uiIndex;
    }

    template class Index<BSTextureStreamer::Pager, BSGraphics::TextureHeader>;
}
}   // namespace f4m_141cb68b0

// @f4 0x141cb6d00
namespace f4m_141cb6d00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int FUN_141cb6d00(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace f4m_141cb6d00

// @f4 0x141cb6d10
namespace f4m_141cb6d10 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
namespace BSResource {
enum ErrorCode { Success = 0 };
}
extern void *DAT_1458d0800;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 42; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class NiTexture : public NiRefObject {
public:
  static void SetLoadLevel(unsigned);
  static NiTexture *CreateStreaming(const void *, void *, const char *, bool, bool, bool);
};

extern const char *FUN_141b41fe0(const BSFixedString *);

extern void FUN_141cb9310(void *);
extern void FUN_141cb4a90(void *, void *);

extern void FUN_141cb0aa0(void *, void *, NiTexture **);
namespace BSTextureStreamer {
class LocalHeap {
public:
  void *Allocate(unsigned);
};
struct TextureRequest {
  unsigned char Desc[128];
  unsigned uiUncompressedSizesA[4];
  size_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  void *Handle;
  NiTexture *spTexture;
  BSFixedString Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  unsigned eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal, bDegradeInProgress;
};
struct TextureModifyBatch {
  void *batch;
  TextureRequest *pHead;
  TextureRequest **ppTail;
};
struct ReadDescriptor {
  unsigned *sizes;
  void *buffer;
  unsigned short chunkCount, mipCount, firstChunk, lastChunk;
};
extern TextureRequest *FUN_141cb0d60(TextureRequest *);
extern void FUN_141cb09d0(void *, void *, TextureRequest **);
class Manager {
  char queueAndThreadState[0x90280];
  char freeRequestQueue[626064 - 0x90280];
  TextureRequest *pRootRequest;
  TextureRequest *pLowestRequest;
  void Unlink(TextureRequest *request) {
    if (request == pLowestRequest)
      pLowestRequest = FUN_141cb0d60(request);
    FUN_141cb9310(request);
  }

public:
  static unsigned CalculateTotalSrcSize(TextureRequest *);
  void ReleaseRequest(TextureRequest *&);
  BSResource::ErrorCode LoadChunks(TextureRequest *);
  void StartStreamingChunks(TextureRequest *);
  void HandleLoadRequest(TextureModifyBatch &, LocalHeap &, TextureRequest *) throw();
};

extern void *FUN_140125320(void *, void *);
extern BSFixedString *FUN_141b41ca0(BSFixedString *);
extern BSFixedString &FUN_141b41fc0(BSFixedString *, BSFixedString &&);
extern void FUN_141b41e60(BSFixedString *);
extern void FUN_141cb3f90(void *, TextureRequest *);
// @f4-second-body 0x141cb9070
void Manager::ReleaseRequest(TextureRequest *&request) {
  if (request->puiUserTag) {
    unsigned prior = *request->puiUserTag;
    *request->puiUserTag = prior + request->bNeedTagSignal;
  }
  NiTexture *old = request->spTexture;
  if (old) {
    request->spTexture = 0;
    old->DecRefCount();
  }
  FUN_140125320(&request->Handle, 0);
  request->pNext = 0;
  BSFixedString empty;
  BSFixedString *value = FUN_141b41ca0(&empty);
  FUN_141b41fc0(&request->Name, static_cast<BSFixedString &&>(*value));
  FUN_141b41e60(&empty);
  request->pInputBuffer = 0;
  request->puiUserTag = 0;
  request->bEscalated = false;
  request->bNeedTagSignal = true;
  request->bDegradeInProgress = false;
  if (request->bQueueAllocated)
    FUN_141cb3f90(freeRequestQueue, request);
  request = 0;
}

// src: PC_PDB_2019 0x141cb6d10
void Manager::HandleLoadRequest(TextureModifyBatch &arWaitQueue, LocalHeap &arHeap,
                                TextureRequest *apReq) throw() {
  MemoryContext context;
  unsigned size;
  NiTexture *&destination = apReq->spTexture;
  if (!destination) {
    ReadDescriptor readDesc;
    readDesc.sizes = apReq->uiUncompressedSizesA;
    readDesc.buffer = 0;
    NiTexture::SetLoadLevel(apReq->uiMinLODOrSlice);
    const char *filename = FUN_141b41fe0(&apReq->Name);
    NiTexture *texture = NiTexture::CreateStreaming(apReq, &readDesc, filename, false,
                                                    apReq->bForceSRGB, apReq->bAllowDegrade);
    NiTexture *old = destination;
    if (old != texture) {
      if (texture)
        texture->IncRefCount();
      destination = texture;
      if (old)
        old->DecRefCount();
    }
    apReq->usFirstDesiredChunk = readDesc.firstChunk;
    apReq->usLastDesiredChunk = readDesc.lastChunk;
    size = readDesc.chunkCount ? CalculateTotalSrcSize(apReq) : 0;
  } else {
    size = apReq->uiTotalLoadSize;
  }
  if (size) {
    if (size < 0x1ffffc0) {
      apReq->pInputBuffer = arHeap.Allocate(size);
      if (apReq->pInputBuffer) {
        StartStreamingChunks(apReq);
        Unlink(apReq);
        *arWaitQueue.ppTail = apReq;
        arWaitQueue.ppTail = &apReq->pNext;
        *arWaitQueue.ppTail = 0;
      }
      return;
    }
    if (LoadChunks(apReq) == BSResource::Success) {
      NiTexture *texture = destination;
      FUN_141cb0aa0(DAT_1458d0800, &apReq->Handle, &texture);
    } else {
      FUN_141cb4a90(DAT_1458d0800, &apReq->Handle);
    }
  } else {
    TextureRequest *request = apReq;
    FUN_141cb09d0(DAT_1458d0800, &apReq->Handle, &request);
  }
  Unlink(apReq);
  ReleaseRequest(apReq);
}
} // namespace BSTextureStreamer
}   // namespace f4m_141cb6d10

// @f4 0x141cb6f50
namespace f4m_141cb6f50 {
namespace BSTextureStreamer
{
    struct TextureRequest;
    struct TextureModifyBatch { void* vtable; TextureRequest* pHead; TextureRequest** ppTail; };
    struct LocalHeap { char* pMemoryBase; void* pFreeList; unsigned int uiFreeBlocks; unsigned int uiAllocatedBlocks; };
    struct TextureRequest
    {
        char desc[0x80];
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        char handle[8];
        void* spTexture;
        char name[8];
        volatile unsigned int* puiUserTag;
        void* pInputBuffer;
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;
        volatile unsigned int uiIoTag;
        unsigned int uiIoTagValue;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
        unsigned int eType;
    };
    struct Manager
    {
        char base[0x98d98];
        TextureRequest* pLowestRequest;
        void HandleLoadToArraySliceRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    };
    struct ChunkReadDesc
    {
        unsigned int* puiUncompressedSizesA;
        unsigned int unk08;
        unsigned int unk0c;
        unsigned short usChunkCount;
        unsigned short usPad12;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
    };
    struct RendererVTable
    {
        char pad[0xe8];
        char (*createArraySlice)(void*, void*, TextureRequest*, ChunkReadDesc*, unsigned int);
    };
    struct RendererManager { RendererVTable* vtable; };
}

extern "C" __declspec(thread) int DAT_146a8c9c0;
extern BSTextureStreamer::RendererManager* DAT_145c08f08;

extern "C"
{
    unsigned int FUN_141cb49b0(BSTextureStreamer::TextureRequest*);
    void* FUN_141cb4380(BSTextureStreamer::LocalHeap*, unsigned int);
    void FUN_141cba3c0(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest*);
    BSTextureStreamer::TextureRequest* FUN_141cb0d60(BSTextureStreamer::TextureRequest*);
    void FUN_141cb9310(BSTextureStreamer::TextureRequest*);
    void FUN_141cb7be0(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest*);
    __declspec(noalias) void FUN_141cb9070(BSTextureStreamer::Manager*, BSTextureStreamer::TextureRequest**);
}

// Saves the thread-local load marker and installs a temporary one.
struct LoadTagScope
{
    int saved;
    LoadTagScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 42; }
};

// src: PC_PDB_2019 0x141cb6f50
void BSTextureStreamer::Manager::HandleLoadToArraySliceRequest(
        TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq)
{
    unsigned int uiTotalLoadSize = 0;
    char createdSlice = 0;

    if (apReq->uiTotalLoadSize == 0)
    {
        ChunkReadDesc readDesc;
        readDesc.puiUncompressedSizesA = apReq->uiUncompressedSizesA;
        LoadTagScope scope;
        RendererManager* pRenderer = DAT_145c08f08;
        createdSlice = pRenderer->vtable->createArraySlice(
            pRenderer, apReq->spTexture, apReq, &readDesc, apReq->uiMinLODOrSlice);
        if (createdSlice == 1)
        {
            apReq->usFirstDesiredChunk = readDesc.usFirstDesiredChunk;
            apReq->usLastDesiredChunk = readDesc.usLastDesiredChunk;
            if (readDesc.usChunkCount != 0)
                uiTotalLoadSize = FUN_141cb49b0(apReq);
        }
        DAT_146a8c9c0 = scope.saved;
    }
    else
    {
        uiTotalLoadSize = apReq->uiTotalLoadSize;
        createdSlice = 1;
    }

    if (uiTotalLoadSize != 0)
    {
        if (uiTotalLoadSize < 0x1ffffc0)
        {
            void* pBuffer = FUN_141cb4380(&arHeap, uiTotalLoadSize);
            apReq->pInputBuffer = pBuffer;
            if (pBuffer != nullptr)
            {
                FUN_141cba3c0(this, apReq);
                if (apReq == this->pLowestRequest)
                    this->pLowestRequest = FUN_141cb0d60(apReq);
                FUN_141cb9310(apReq);
                *arWaitQueue.ppTail = apReq;
                arWaitQueue.ppTail = &apReq->pNext;
                apReq->pNext = nullptr;
            }
            return;
        }
        FUN_141cb7be0(this, apReq);
    }
    else if (createdSlice != 0)
    {
        return;
    }

    if (apReq == this->pLowestRequest)
        this->pLowestRequest = FUN_141cb0d60(apReq);
    FUN_141cb9310(apReq);
    FUN_141cb9070(this, &apReq);
}
}   // namespace f4m_141cb6f50
