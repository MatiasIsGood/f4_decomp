// src/f4staging/f4blk_141cb0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141cb7410
namespace f4m_141cb7410 {
namespace BSResource { class Stream; }
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer { public: T* ptr; };
class BSResourceNiBinaryStream {
    void* streamState[5];
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, bool, bool);
    virtual ~BSResourceNiBinaryStream();
};
struct Texture {
    char objectState[24];
    unsigned flags;
    char textureState[20];
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> resourceStream;
    void* rendererTexture;
};
struct Renderer;
extern Renderer DAT_1461e0900;
void FUN_141d35f40(Renderer*, void*, BSResourceNiBinaryStream*);

namespace BSTextureStreamer {
struct TextureRequest {
    char descriptor[128];
    unsigned uncompressedSizes[4];
    unsigned long long parentAndBlack;
    TextureRequest* left;
    TextureRequest* right;
    TextureRequest** root;
    TextureRequest* next;
    TextureRequest* batchLink;
    void* handle;
    Texture* texture;
    const char* name;
    unsigned* userTag;
    void* inputBuffer;
    unsigned minLOD, priority, requestID, totalLoadSize;
};
struct TextureModifyBatch { void* owner; TextureRequest* head; TextureRequest** tail; };
struct LocalHeap { void* Allocate(unsigned); };
struct Manager {
    char threadState[128];
    char requestQueue[623744 - 128];
    char escalateQueue[626048 - 623744];
    void* threadStream;
    void* threadBuffer;
    TextureRequest* root;
    TextureRequest* lowest;
    void ReleaseRequest(TextureRequest*&);
    void StartStreamingChunks(TextureRequest*);
    void Unlink(TextureRequest*);
    void HandleUpgradeLoadRequest(TextureModifyBatch&, LocalHeap&, TextureRequest*);
};
}
using namespace BSTextureStreamer;
TextureRequest* FUN_141cb0d60(TextureRequest*);
void FUN_141cb9310(TextureRequest*);

inline void Manager::Unlink(TextureRequest* request) {
    if (request == lowest)
        lowest = FUN_141cb0d60(request);
    FUN_141cb9310(request);
}

// src: PC_PDB_2019 0x141cb7410
void Manager::HandleUpgradeLoadRequest(TextureModifyBatch& queue, LocalHeap& heap, TextureRequest* pending) {
    TextureRequest* request = pending;
    Texture* texture = request->texture;
    if (texture->resourceStream.ptr) {
        BSResourceNiBinaryStream stream(pending->texture->resourceStream, true, false);
        FUN_141d35f40(&DAT_1461e0900, texture->rendererTexture, &stream);
        Unlink(request);
        texture->flags &= ~16u;
        ReleaseRequest(pending);
    } else {
        request->inputBuffer = heap.Allocate(request->totalLoadSize);
        if (request->inputBuffer) {
            StartStreamingChunks(request);
            Unlink(request);
            *queue.tail = request;
            queue.tail = &request->next;
            *queue.tail = 0;
        }
    }
}
}   // namespace f4m_141cb7410

// @f4 0x141cb79b0
namespace f4m_141cb79b0 {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSGraphics { struct TextureHeader { uint16_t height, width; uint8_t mipCount, format, flags, tileMode; }; }
namespace BSTextureStreamer {
struct TextureDescHeader { BSResource::ID id; uint32_t flags; };
struct ChunkDesc { uint64_t offset; uint32_t packedSize, unpackedSize; uint16_t startMip, endMip; uint32_t alignment; };
template<class H> struct NativeDesc : TextureDescHeader {
    H Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;
    NativeDesc(const NativeDesc&);
};
}

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void ShiftEntries(Entry* first, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memmove_s(first + 1, bytes, first, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> TextureDesc;
// src: PC_PDB_2019 0x141cb79b0
template<>
void PGFSEDL<TextureDesc, BSResource::ID, 4096>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const TextureDesc& entry, unsigned pos, BSResource::ID& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TextureDesc));
            TextureDesc* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) TextureDesc(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split.Set(src->EntryA[Half].id);
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) TextureDesc(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TextureDesc));
            const TextureDesc* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split.Set(src->EntryA[Half - 1].id);
    }
}
}
}   // namespace f4m_141cb79b0

// @f4 0x141cb7c50
namespace f4m_141cb7c50 {
class BSEventFlag;
class NiTexture;
namespace BSSystemFileStreamer
{
BSEventFlag *GetThreadEventFlag();
}
namespace BSGraphics
{
struct TextureHeader;
}
extern __declspec(thread) unsigned DAT_146a8c9c0;

namespace BSResource
{
struct FileID
{
    unsigned uiFile;
    unsigned uiExt;
};
struct ID : FileID
{
    unsigned uiDir;
};

enum ErrorCode
{
    kNone,
    kNotFound,
    kInvalidPath,
    kFileError
};

class StreamBase
{
  public:
    virtual ~StreamBase();
    unsigned uiTotalSize;
    unsigned uiFlags;

    __forceinline unsigned changeRef(int amount)
    {
        unsigned prev, next, value = uiFlags;
        do
        {
            prev = value;
            next = prev + amount;
            value = _InterlockedCompareExchange(reinterpret_cast<long *>(&uiFlags), next, prev);
        } while (value != prev);
        return next >> 12;
    }
};
class Stream : public StreamBase
{
};

struct StreamPtr
{
    Stream *pPtr;
    StreamPtr() : pPtr(0)
    {
    }
    ~StreamPtr()
    {
        Stream *ptr = pPtr;
        if (ptr && !ptr->changeRef(-4096))
            delete ptr;
    }
    __forceinline StreamPtr &operator=(const StreamPtr &rhs)
    {
        Stream *old = pPtr;
        if (rhs.pPtr != pPtr)
        {
            pPtr = rhs.pPtr;
            if (pPtr)
                pPtr->changeRef(4096);
            if (old && !old->changeRef(-4096))
                delete old;
        }
        return *this;
    }
    __forceinline StreamPtr &operator=(Stream *other)
    {
        Stream *previous = pPtr;
        if (other != previous)
        {
            if (other)
                other->changeRef(4096);
            pPtr = other;
            if (previous && !previous->changeRef(-4096))
                delete previous;
        }
        return *this;
    }
};
}

namespace BSTextureIndex
{
template <class Pager, class Header> struct Index
{
    uint64_t NameTable[4];
    BSTArray<BSResource::StreamPtr, BSTArrayHeapAllocator> DataFileA;
    __forceinline bool GetDataFile(unsigned index, BSResource::StreamPtr &out) const
    {
        bool found = index < DataFileA.size;
        if (found)
            out = static_cast<BSResource::StreamPtr *>(DataFileA.data)[index];
        return found;
    }
};
}

namespace BSBTreeFile
{
class MemoryPager
{
    unsigned uiPageSize;
};
}

namespace BSTextureStreamer
{
class Pager : public BSBTreeFile::MemoryPager
{
};

struct Context
{
    unsigned previous;
    Context() : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = 42;
    }
    ~Context()
    {
        DAT_146a8c9c0 = previous;
    }
};
struct ReadGuard
{
    BSReadWriteLock *lock;
    ReadGuard(BSReadWriteLock *p) : lock(p)
    {
        lock->LockForRead();
    }
    ~ReadGuard()
    {
        if (lock)
            lock->UnlockRead();
    }
};
struct ChunkDesc;
struct PreloadState;
struct TextureDescHeader
{
    BSResource::ID ID;
    unsigned char ucDataFileIndex, ucChunkCount;
    unsigned short usChunkOffset;
};
template <class T> struct NativeDesc : TextureDescHeader
{
    const ChunkDesc *GetChunks() const
    {
        return reinterpret_cast<const ChunkDesc *>(reinterpret_cast<const char *>(this) + usChunkOffset);
    }
};
struct ReadState
{
    void *pBuffers[2];
    BSResource::StreamPtr spStream;
    char *pCurrentOut;
    uint64_t uiPos;
    volatile unsigned uiTags[2];
    unsigned uiTagVals[2], uiBufferSize, uiRemainFetch, uiRemainIn, uiUncompSize;
    unsigned uiWhichFetch, uiWhichWait, uiToFetch, uiChunkRemain, uiChunkToFetch, uiFetchingChunk, uiPriority;
};

class StreamDetailI
{
  public:
    virtual ~StreamDetailI();
    virtual void SetAllocators(void *(*)(void *, unsigned, unsigned), void (*)(void *, void *));
    virtual void SetTotalOut(unsigned);
    virtual void SetAvailableOut(unsigned);
    virtual void SetAvailableOut(void *, unsigned);
    virtual bool InputAvailable();
    virtual bool OutputAvailable();
    virtual bool InitStream();
    virtual void Uninitialize();
    bool isSoftware;
    StreamDetailI() : isSoftware(true)
    {
    }
};
class zlibStreamDetail : public StreamDetailI
{
    uint64_t zlibStream[11];
};
struct Stream
{
    StreamDetailI *pStreamDetail;
    const ChunkDesc *pChunkA;
    const unsigned *puiUncompressedSizesA;
    PreloadState *pPreload;
    ReadState *pRead;
    BSEventFlag *pEventFlag;
    void *pShadowBuffer;
    struct ShadowState
    {
        unsigned uiShadowBufferSize, uiShadowAvail;
    } shadow;
    struct ChunkState
    {
        unsigned uiChunkCount, uiCurrentChunk;
    } chunks;
    unsigned uiCurrentMip, uiFirstAvailChunk, uiLastAvailChunk;

    Stream(BSEventFlag *flag)
        : pStreamDetail(0), pChunkA(0), puiUncompressedSizesA(0), pPreload(0), pRead(0), pEventFlag(flag),
          pShadowBuffer(0)
    {
        // Q14: The shadow and chunk counters each start as a single zeroed pair.
        const uint64_t empty = 0;
        memcpy(&shadow, &empty, sizeof(shadow));
        memcpy(&chunks, &empty, sizeof(chunks));
        uiCurrentMip = 0;
        uiFirstAvailChunk = 0;
        uiLastAvailChunk = 0;
    }
};

struct TextureLoader
{
    struct Methods
    {
        void *preceding[28];
        bool (*ReadTexture)(TextureLoader *, NiTexture *, Stream &);
        void *upgrade;
        bool (*ReadArraySlice)(TextureLoader *, NiTexture *, Stream &, unsigned);
    } *methods;
};
extern TextureLoader *DAT_145c08f08;

class Manager
{
    char threadAndQueues[626096];
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;

  public:
    static void *zscrapAllocate(void *, unsigned, unsigned);
    static void zscrapDeallocate(void *, void *);
    BSResource::ErrorCode LoadChunks(NiTexture *, const NativeDesc<BSGraphics::TextureHeader> &,
                                     const unsigned *, unsigned, unsigned, unsigned, unsigned, bool,
                                     unsigned);
};

// src: PC_PDB_2019 0x141cb7c50
BSResource::ErrorCode Manager::LoadChunks(NiTexture *apTexure,
                                          const NativeDesc<BSGraphics::TextureHeader> &arDesc,
                                          const unsigned *apuiUncompressedSizesA, unsigned auiChunkCount,
                                          unsigned auiDataFileIndex, unsigned auiFirstChunk,
                                          unsigned auiLastChunk, bool abArray, unsigned auiSlice)
{
    BSResource::ErrorCode result;
    if (auiChunkCount)
    {
        BSResource::StreamPtr file;
        ReadGuard guard(&StreamArrayLock);
        if (Tr.GetDataFile(auiDataFileIndex, file))
        {
            ReadState rdst;
            Stream stream(BSSystemFileStreamer::GetThreadEventFlag());
            const unsigned bufferSize = 65536;
            MemoryManager::AutoScrapBuffer buffer(4 * bufferSize + sizeof(zlibStreamDetail), 8);
            char *data = static_cast<char *>(buffer.pPtr);
            StreamDetailI *detail = new (data + 4 * bufferSize) zlibStreamDetail;
            stream.pStreamDetail = detail;
            stream.pStreamDetail->SetAllocators(zscrapAllocate, zscrapDeallocate);
            if (stream.pStreamDetail->InitStream())
            {
                stream.pStreamDetail->SetTotalOut(0);
                stream.pChunkA = arDesc.GetChunks();
                stream.puiUncompressedSizesA = apuiUncompressedSizesA;
                stream.pPreload = 0;
                stream.pRead = &rdst;
                stream.pShadowBuffer = static_cast<char *>(buffer.pPtr) + 2 * bufferSize;
                stream.shadow.uiShadowBufferSize = 2 * bufferSize;
                stream.shadow.uiShadowAvail = 0;
                stream.chunks.uiChunkCount = auiChunkCount;
                stream.uiFirstAvailChunk = auiFirstChunk;
                stream.uiLastAvailChunk = auiLastChunk;
                rdst.pBuffers[0] = buffer.pPtr;
                rdst.pBuffers[1] = static_cast<char *>(buffer.pPtr) + bufferSize;
                rdst.spStream = file.pPtr;
                rdst.uiBufferSize = bufferSize;
                rdst.uiPriority = 0;
                Context context;
                TextureLoader *loader = DAT_145c08f08;
                bool success = abArray ? loader->methods->ReadArraySlice(loader, apTexure, stream, auiSlice)
                                       : loader->methods->ReadTexture(loader, apTexure, stream);
                result = success ? BSResource::kNone : BSResource::kFileError;
                stream.pStreamDetail->Uninitialize();
            }
            else
            {
                result = BSResource::kFileError;
            }
            detail->~StreamDetailI();
        }
        else
        {
            result = BSResource::kNotFound;
        }
    }
    else
    {
        result = BSResource::kNone;
    }
    return result;
}
}
}   // namespace f4m_141cb7c50
