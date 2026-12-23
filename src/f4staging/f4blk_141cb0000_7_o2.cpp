// src/f4staging/f4blk_141cb0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPointer_NiTexture.h"
#include <atomic>
#include <stdint.h>

// @f4 0x141cb7100
namespace f4m_141cb7100 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
namespace BSResource {
enum ErrorCode { Success = 0 };
}
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 42; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
namespace BSGraphics {
class Texture { public: char header[0x3d]; unsigned char degradeLevel; };
class Renderer {
public:
  bool TextureUpgrade(Texture*, unsigned, bool, Texture*&);
  Texture* TextureDegrade(Texture*, unsigned, bool);
  void DecRef(Texture*);
};
}
extern BSGraphics::Renderer DAT_1461e0900;
class NiTexture : public NiRefObject {
public:
  BSFixedString m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  void* spStream;
  BSGraphics::Texture* pRendererTexture;
  unsigned char DesiredDegradeLevel;
};

extern void FUN_141cb9310(void *);

namespace BSTextureStreamer {
class LocalHeap {
public:
  void *Allocate(unsigned);
};
struct TextureRequest {
  struct {
    char header[12];
    unsigned char ucDataFileIndex, ucMipCount;
    unsigned short usChunkOffset;
    char chunkData[0x70];
  } Desc;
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
  unsigned short mipCount, dataFileIndex, firstChunk, lastChunk;
};
extern TextureRequest *FUN_141cb0d60(TextureRequest *);
class Manager {
  char queueAndThreadState[0x98d90];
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
  void Schedule(TextureRequest*);
  void HandleModifyRequest(TextureModifyBatch&, TextureModifyBatch&, LocalHeap&, TextureRequest*) throw();
};

struct BSShaderResourceManager {
  struct Methods {
    void* resourceMethods[38];
    bool (*UpdateStreamingTextureToDesiredMipLevel)(BSShaderResourceManager*, NiTexture*, unsigned&, const void*, ReadDescriptor&);
    void (*FinishStreamingTextureUpgade)(BSShaderResourceManager*, NiTexture*);
  }* methods;
};
extern BSShaderResourceManager* DAT_145c08f08;
inline void Append(TextureModifyBatch& batch, TextureRequest* req) {
  *batch.ppTail = req;
  batch.ppTail = &req->pNext;
  *batch.ppTail = 0;
}

// src: PC_PDB_2019 0x141cb7100
void Manager::HandleModifyRequest(TextureModifyBatch& arWaitQueue, TextureModifyBatch& arRescheduleQueue,
                                  LocalHeap& arHeap, TextureRequest* apReq) throw()
{
  TextureRequest* request = apReq;
  unsigned uioldLevel = 0;
  Unlink(request);
  NiTexture* texture = request->spTexture;
  if (texture->spStream) {
    BSGraphics::Texture* old = texture->pRendererTexture;
    if (old) {
      unsigned oldLevel = old->degradeLevel;
      unsigned desired = texture->DesiredDegradeLevel;
      if (desired < oldLevel) {
        BSGraphics::Texture* pnewbsgtex = 0;
        bool upgraded = DAT_1461e0900.TextureUpgrade(old, desired, (texture->uiFlags >> 7) & 1, pnewbsgtex);
        texture->uiFlags &= ~0x80;
        if (pnewbsgtex != old) {
          texture->pRendererTexture = pnewbsgtex;
          DAT_1461e0900.DecRef(old);
        }
        if (upgraded) {
          request->eType = 3;
          Schedule(request);
          return;
        }
      } else if (desired > oldLevel) {
        BSGraphics::Texture* degraded = DAT_1461e0900.TextureDegrade(old, desired, false);
        if (degraded != old) {
          texture->pRendererTexture = degraded;
          DAT_1461e0900.DecRef(old);
        }
      }
    }
    texture->uiFlags &= ~0x10;
    ReleaseRequest(apReq);
    return;
  }
  MemoryContext context;
  ReadDescriptor readDesc;
  readDesc.sizes = request->uiUncompressedSizesA;
  readDesc.buffer = 0;
  bool read = DAT_145c08f08->methods->UpdateStreamingTextureToDesiredMipLevel(DAT_145c08f08, request->spTexture, uioldLevel,
      reinterpret_cast<const char*>(&request->Desc) + request->Desc.usChunkOffset, readDesc);
  NiTexture* current = request->spTexture;
  if (uioldLevel > current->DesiredDegradeLevel) {
    if (read) {
      request->Desc.ucMipCount = static_cast<unsigned char>(readDesc.mipCount);
      request->Desc.ucDataFileIndex = static_cast<unsigned char>(readDesc.dataFileIndex);
      request->usFirstDesiredChunk = readDesc.firstChunk;
      request->usLastDesiredChunk = readDesc.lastChunk;
      if (CalculateTotalSrcSize(request)) {
        if (request->uiTotalLoadSize < 0x1ffffc0) {
          request->pInputBuffer = arHeap.Allocate(request->uiTotalLoadSize);
          if (request->pInputBuffer) {
            StartStreamingChunks(request);
            Append(arWaitQueue, request);
          } else {
            request->eType = 3;
            Schedule(request);
          }
        } else {
          LoadChunks(request);
          current = request->spTexture;
          goto finish;
        }
      }
      return;
    }
    current->uiFlags &= ~0x10;
    goto release;
  } else if (uioldLevel < current->DesiredDegradeLevel) {
    if (read)
      goto release;
    if (request->puiUserTag) {
      *request->puiUserTag += request->bNeedTagSignal;
      request->bNeedTagSignal = false;
      request = apReq;
      request->bDegradeInProgress = true;
    }
    Append(arRescheduleQueue, request);
    return;
  }
finish:
  DAT_145c08f08->methods->FinishStreamingTextureUpgade(DAT_145c08f08, current);
release:
  ReleaseRequest(apReq);
}
}
}   // namespace f4m_141cb7100

// @f4 0x141cb7530
namespace f4m_141cb7530 {
unsigned int FUN_141b56d40(void* lock, unsigned int mode);

struct Object_141cb7530 {
    void* unk00;    // 00
    void* unk08;    // 08
    char lock[8];   // 10
};

// src: reasoned; true when FUN_141b56d40 on the +0x10 lock (mode 2) returns 0 or 1. Name unknown.
bool FUN_141cb7530(Object_141cb7530* object)
{
    return FUN_141b56d40(object->lock, 2) < 2;
}
}   // namespace f4m_141cb7530

// @f4 0x141cb7550
namespace f4m_141cb7550 {
extern unsigned char DAT_145fff160[];
extern void* DAT_145fff158;
void* FUN_141cb2740(void*);

void FUN_141cb7550()
{
    if (DAT_145fff158 == 0)
    {
        DAT_145fff158 = FUN_141cb2740(DAT_145fff160);
    }
}
}   // namespace f4m_141cb7550

// @f4 0x141cb7580
namespace f4m_141cb7580 {
extern unsigned char DAT_145fff160[];
extern void* DAT_145fff158;
void* FUN_141cb2740(void*);

void FUN_141cb7580()
{
    if (DAT_145fff158 == 0)
    {
        DAT_145fff158 = FUN_141cb2740(DAT_145fff160);
    }
}
}   // namespace f4m_141cb7580

// @f4 0x141cb75c0
namespace f4m_141cb75c0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern char DAT_142c57bb0[];
unsigned int FUN_141b58820(void*, void*, unsigned int);

unsigned char FUN_141cb75c0(Object* apThis)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x2a;
	unsigned int r0 = FUN_141b58820(&apThis->k10, DAT_142c57bb0, 0x58);
	DAT_146a8c9c0 = v0;
	return !(unsigned int)r0;
}
}   // namespace f4m_141cb75c0

// @f4 0x141cb7630
namespace f4m_141cb7630 {
struct Object_141cb7630
{
    bool FUN_141cb7630() const;

    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Compares the field with zero.
bool Object_141cb7630::FUN_141cb7630() const
{
    return value != 0;
}
}   // namespace f4m_141cb7630

// @f4 0x141cb7640
namespace f4m_141cb7640 {
namespace BSTextureStreamer {
struct LocalHeap {
    struct Block {
        uint64_t uiSizeAndFlags;
        void* pMem;
    };
    struct FreeBlock : Block {
        FreeBlock* pLeft;
        FreeBlock* pRight;
        FreeBlock** ppRoot;
        FreeBlock* pLeftSibling;
        FreeBlock* pRightSibling;
        uint64_t uiParentAndBlack;
    };
    struct FreeBlockAccess {
        static uint64_t GetKey(const FreeBlock* n) {
            return n->uiSizeAndFlags & 0x3FFFFFFFFFFFFFFFULL;
        }
    };
};
}  // namespace BSTextureStreamer

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x141cb7640
template <>
void BSTIntrusiveRBTree<
    BSTextureStreamer::LocalHeap::FreeBlock,
    uint64_t,
    BSTextureStreamer::LocalHeap::FreeBlockAccess>::Insert(
    BSTextureStreamer::LocalHeap::FreeBlock*& arpTreeRoot,
    BSTextureStreamer::LocalHeap::FreeBlock* apInsertNode,
    BSTextureStreamer::LocalHeap::FreeBlock*& arpCurrent) {
    typedef BSTextureStreamer::LocalHeap::FreeBlock Node;
    typedef BSTextureStreamer::LocalHeap::FreeBlockAccess Access;
    if (!arpTreeRoot) {
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Node* pparent;
    Node* pcurrent = arpTreeRoot;
    uint64_t insertKey = Access::GetKey(apInsertNode);
    bool found = false;
    do {        uint64_t curKey = Access::GetKey(pcurrent);

        pparent = pcurrent;
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Node* cur = apInsertNode;
        Node* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Access::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if ((~par->uiParentAndBlack & 1) != 0) {
            for (;;) {
                Node* grandParent = reinterpret_cast<Node*>(par->uiParentAndBlack & ~static_cast<uintptr_t>(1));
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_141cb7640

// @f4 0x141cb7780
namespace f4m_141cb7780 {
// src: PC_PDB_2019 0x141cb7780

namespace BSTextureStreamer
{
    enum TextureRequestType
    {
        kTextureRequestTypeNone = 0
    };

    struct TextureRequest
    {
        unsigned __int64 Desc[16];
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        void* Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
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
        TextureRequestType eType;
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;
        bool bQueueAllocated;
        bool bNeedTagSignal;
        bool bDegradeInProgress;
    };

    struct TextureRequestAccess
    {
        static unsigned __int64 QKey(const TextureRequest* apReq)
        {
            return ((static_cast<unsigned __int64>(apReq->eType) << 28 | apReq->uiPriority) << 32) | apReq->uiReqID;
        }
    };
}

template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : public TB
{
public:
    struct LeftRight;
    struct RightLeft;

private:
    // Q14: out-of-line callee in the same header does not escape &pparent or &pcurrent
    template <class TDir>
    __declspec(noalias) static bool ResolveInsertUpwards(T0*& arpTreeRoot, T0*& arpCurrent, T0*& arpParent, T0* apGrandParent);

public:
    // src: PC_PDB_2019 0x141cb7780
    static void Insert(T0*& arpTreeRoot, T0* apInsertNode, T0*& arpCurrent)
    {
        if (arpTreeRoot == nullptr)
        {
            apInsertNode->pLeft = nullptr;
            apInsertNode->pRight = nullptr;
            apInsertNode->uiParentAndBlack = 1;
            apInsertNode->ppRoot = &arpTreeRoot;
            arpTreeRoot = apInsertNode;
            arpCurrent = apInsertNode;
        }
        else
        {
            T0* pparent = nullptr;
            T0* pcurrent = arpTreeRoot;
            TA insertKey = TB::QKey(apInsertNode);
            bool found = false;
            do
            {
                pparent = pcurrent;
                TA nodeKey = TB::QKey(pcurrent);
                if (insertKey < nodeKey)
                    pcurrent = pcurrent->pLeft;
                else if (insertKey > nodeKey)
                    pcurrent = pcurrent->pRight;
                else
                {
                    arpCurrent = pcurrent;
                    found = true;
                }
            } while (pcurrent && !found);

            if (!found)
            {
                pcurrent = apInsertNode;
                pcurrent->pLeft = nullptr;
                pcurrent->pRight = nullptr;
                pcurrent->uiParentAndBlack = reinterpret_cast<unsigned __int64>(pparent) & ~1ULL;
                pcurrent->ppRoot = &arpTreeRoot;
                TA parentKey = TB::QKey(pparent);
                // Q14: keeps parentKey distinct across the comparison so insertKey/found match the original register assignment
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (insertKey < parentKey)
                    pparent->pLeft = apInsertNode;
                else
                    pparent->pRight = apInsertNode;

                bool isRed = !(pparent->uiParentAndBlack & 1);
                if (isRed)
                {
                    while (true)
                    {
                        T0* pgrandparent = reinterpret_cast<T0*>(pparent->uiParentAndBlack & ~1ULL);
                        bool done = (pparent == pgrandparent->pLeft)
                            ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, pcurrent, pparent, pgrandparent)
                            : ResolveInsertUpwards<RightLeft>(arpTreeRoot, pcurrent, pparent, pgrandparent);
                        if (done)
                            break;
                    }
                }
                arpCurrent = apInsertNode;
            }
        }
    }
};

// src: PC_PDB_2019 0x141cb7780
template void BSTIntrusiveRBTree<BSTextureStreamer::TextureRequest, unsigned __int64, BSTextureStreamer::TextureRequestAccess>::Insert(
    BSTextureStreamer::TextureRequest*& arpTreeRoot,
    BSTextureStreamer::TextureRequest* apInsertNode,
    BSTextureStreamer::TextureRequest*& arpCurrent);
}   // namespace f4m_141cb7780

// @f4 0x141cb7930
namespace f4m_141cb7930 {
uint64_t FUN_141cb7640(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141cb7930(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    FUN_141cb7640((arg1 + 8), arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value3 = outputValue1;
    if (!(value3 != arg2)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x30) = arg2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x28) = arg2;
        *reinterpret_cast<uint64_t*>(arg2) = (*reinterpret_cast<const uint64_t*>(arg2) | 0x4000000000000000ULL);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
        return 0x4000000000000000ULL;
    }
    *reinterpret_cast<uint64_t*>(arg2 + 0x30) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    *reinterpret_cast<uint64_t*>(arg2 + 0x28) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    *reinterpret_cast<uint64_t*>(value7 + 0x30) = arg2;
    *reinterpret_cast<uint64_t*>(value3 + 0x28) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    return value7;
}
}   // namespace f4m_141cb7930

// @f4 0x141cb7b80
namespace f4m_141cb7b80 {
// BSTextureStreamer::Manager: the singleton object (destroyed through its virtual destructor).
class BSTextureStreamer_Manager {
public:
    virtual ~BSTextureStreamer_Manager();
};

extern BSTextureStreamer_Manager* g_145fff158;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer>
struct BSTextureStreamer_ManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTextureStreamer_ManagerSDM::KillSDM()
{
    if (g_145fff158) {
        g_145fff158->~BSTextureStreamer_Manager();
        g_145fff158 = nullptr;
    }
}
}   // namespace f4m_141cb7b80

// @f4 0x141cb7bb0
namespace f4m_141cb7bb0 {
// BSTextureStreamer::Manager: the singleton object (destroyed through its virtual destructor).
class BSTextureStreamer_Manager {
public:
    virtual ~BSTextureStreamer_Manager();
};

extern BSTextureStreamer_Manager* g_145fff158;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTextureStreamer::Manager,BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>>>
struct BSTextureStreamer_ManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTextureStreamer_ManagerSDMBase::KillSDM()
{
    if (g_145fff158) {
        g_145fff158->~BSTextureStreamer_Manager();
        g_145fff158 = nullptr;
    }
}
}   // namespace f4m_141cb7bb0

// @f4 0x141cb7be0
namespace f4m_141cb7be0 {
struct Request_141cb7be0
{
    uint8_t  unk000[0x0C];
    uint8_t  unk00C;
    uint8_t  unk00D;
    uint8_t  unk00E[0x72];
    uint64_t unk080;      // 0x80, passed by address
    uint8_t  unk088[0x40];
    void*    unk0C8;
    uint8_t  unk0D0[0x18];
    uint32_t unk0E8;
    uint8_t  unk0EC[0x14];
    uint16_t unk100;
    uint16_t unk102;
    uint32_t unk104;
};

struct Handler_141cb7be0;
void FUN_141cb7c50(Handler_141cb7be0* handler, void* unk0C8, Request_141cb7be0* request, uint64_t* unk080,
                   uint32_t unk00D, uint32_t unk00C, uint32_t unk100, uint32_t unk102, bool unk104IsOne,
                   uint32_t unk0E8);

// Unpacks the request's fields and forwards them to the handler's worker function.
void FUN_141cb7be0(Handler_141cb7be0* handler, Request_141cb7be0* request)
{
    FUN_141cb7c50(handler, request->unk0C8, request, &request->unk080, request->unk00D, request->unk00C,
                  request->unk100, request->unk102, request->unk104 == 1, request->unk0E8);
}
}   // namespace f4m_141cb7be0
