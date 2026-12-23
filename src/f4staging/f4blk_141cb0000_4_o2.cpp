// src/f4staging/f4blk_141cb0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141cb4060
namespace f4m_141cb4060 {
struct Stream_141cb4060 { void* vtable; };
struct SmartPtr_141cb4060 { Stream_141cb4060* pPtr; };
struct FileID_141cb4060
{
	unsigned int unk00;
	unsigned int unk04;
};
struct ID_141cb4060 : FileID_141cb4060
{
	unsigned int uiDir;
};
struct ArrayBase_141cb4060
{
	void* pData;
	unsigned int unk08;
	unsigned int unk0C;
};
struct StreamArray_141cb4060 : ArrayBase_141cb4060
{
};
struct Index_141cb4060
{
	unsigned char NameTable[32];
	StreamArray_141cb4060 DataFileA;
	unsigned int uiNumDataFiles;
	unsigned char pad34[4];
	ID_141cb4060 DataFileNameIDA[256];
};

void FUN_141cb3e50(StreamArray_141cb4060* a_array, const SmartPtr_141cb4060* a_stream);
SmartPtr_141cb4060* FUN_140125260(SmartPtr_141cb4060* a_this, const SmartPtr_141cb4060* a_other);

// src: PC_PDB_2019 0x141cb4060
void FUN_141cb4060(Index_141cb4060* a_this, const SmartPtr_141cb4060* arspStream,
	const ID_141cb4060* aNameID, unsigned int aDataFileIndex)
{
	if (aDataFileIndex == a_this->uiNumDataFiles)
	{
		FUN_141cb3e50(&a_this->DataFileA, arspStream);
		ID_141cb4060& dst = a_this->DataFileNameIDA[aDataFileIndex];
		dst.uiDir = aNameID->uiDir;
		unsigned long long packed = ((unsigned long long)aNameID->unk04 << 32) | aNameID->unk00;
		*(unsigned int*)&dst.unk00 = (unsigned int)packed;
		*(unsigned int*)&dst.unk04 = (unsigned int)(packed >> 32);
	}
	else
	{
		SmartPtr_141cb4060* dataFiles = (SmartPtr_141cb4060*)a_this->DataFileA.pData;
		FUN_140125260(dataFiles + aDataFileIndex, arspStream);
	}
}
}   // namespace f4m_141cb4060

// @f4 0x141cb40f0
namespace f4m_141cb40f0 {
struct BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141cb40f0

// @f4 0x141cb4380
namespace f4m_141cb4380 {
class BSTextureStreamer
{
public:
    // src: PC_PDB_2019 (BSTextureStreamer::LocalHeap, 24 bytes: a 32 MB block carved into 64-byte-aligned blocks)
    class LocalHeap
    {
    public:
        // A block header; free blocks are also nodes of the size tree and of a ring of blocks of the same size.
        // src: reasoned layout (the size keeps two flag bits on top: allocated and first of its size)
        struct FreeBlock
        {
            unsigned __int64 uiSize;   // 0x00
            FreeBlock* pPrevious;      // 0x08 the block before this one in memory
            FreeBlock* pLeft;          // 0x10
            FreeBlock* pRight;         // 0x18
            FreeBlock* pParent;        // 0x20
            FreeBlock* pNext;          // 0x28 ring of free blocks of the same size
            FreeBlock* pPrev;          // 0x30
        };

        void* Allocate(unsigned int auiSize);

    private:
        void RemoveFreeBlock(FreeBlock* apBlock);   // private in the map

    public:
        char* pMemoryBase;              // 0x00
        FreeBlock* pFreeList;           // 0x08 the root of the size tree
        unsigned int uiFreeBlocks;      // 0x10
        unsigned int uiAllocatedBlocks; // 0x14
    };
};

typedef BSTextureStreamer::LocalHeap::FreeBlock FreeBlock;

// BSTIntrusiveRBTree<FreeBlock,unsigned __int64,FreeBlockAccess>::Insert (no bound name in the symbol map): inserts the
// block, and returns in arpExisting the block of the same size already in the tree (or the block itself)
void FUN_141cb7640(FreeBlock*& arpRoot, FreeBlock* apBlock, FreeBlock*& arpExisting);

// src: reasoned name (the best-fit search of the size tree: the smallest free block that is large enough)
// Q14: an inline helper (probably the tree's own lookup, name unknown); written in the body, the walk takes other registers
inline FreeBlock* FindBestFit(FreeBlock* apRoot, unsigned __int64 auiSize)
{
    const unsigned __int64 uiSizeMask = 0x3fffffffffffffffULL;
    // Q14: best, bestSize, then the walk pointer (another declaration order swaps rcx and rdx in the walk)
    FreeBlock* pBest = 0;
    unsigned __int64 uiBestSize = (unsigned __int64)-1;
    FreeBlock* pNode = apRoot;
    while (pNode)
    {
        if (uiBestSize == auiSize)
            break;
        unsigned __int64 uiNodeSize = pNode->uiSize & uiSizeMask;
        if (uiNodeSize >= auiSize && uiNodeSize < uiBestSize)
        {
            pBest = pNode;
            uiBestSize = uiNodeSize;
        }
        if (auiSize < uiNodeSize)
            pNode = pNode->pLeft;
        else if (auiSize > uiNodeSize)
            pNode = pNode->pRight;
    }
    return pBest;
}

// src: PC_PDB_2019 0x141cb4380
void* BSTextureStreamer::LocalHeap::Allocate(unsigned int auiSize)
{
    void* pResult = 0;
    auiSize += 0x3f;
    auiSize &= ~0x3fu;
    if (uiFreeBlocks != 0)
    {
        FreeBlock* pBlock = FindBestFit(pFreeList, auiSize);
        if (pBlock)
        {
            const unsigned __int64 uiSizeMask = 0x3fffffffffffffffULL;
            unsigned __int64 uiBlockSize = pBlock->uiSize & uiSizeMask;
            unsigned __int64 uiRemaining = uiBlockSize - auiSize;
            char* pMemory = reinterpret_cast<char*>(pBlock) + 0x10;
            RemoveFreeBlock(pBlock);

            if (uiRemaining >= 0x40)
            {
                FreeBlock* pRemainder = reinterpret_cast<FreeBlock*>(pMemory + auiSize);
                FreeBlock* pFollowing = 0;
                pRemainder->uiSize = uiRemaining - 0x10;
                pRemainder->pPrevious = pBlock;
                pBlock->uiSize = auiSize | 0x8000000000000000ULL;

                char* pRemainderEnd = reinterpret_cast<char*>(pRemainder) + (pRemainder->uiSize & uiSizeMask) + 0x10;
                char* pHeapEnd = pMemoryBase + 0x2000000;
                pFollowing = (pRemainderEnd < pHeapEnd) ? reinterpret_cast<FreeBlock*>(pRemainderEnd) : 0;
                if (pFollowing)
                    pFollowing->pPrevious = pRemainder;

                FreeBlock* pExisting = 0;
                FUN_141cb7640(pFreeList, pRemainder, pExisting);
                FreeBlock* pInsertionPoint = pExisting;
                if (pInsertionPoint == pRemainder)
                {
                    pRemainder->pPrev = pRemainder;
                    pRemainder->pNext = pRemainder;
                    pRemainder->uiSize |= 0x4000000000000000ULL;
                }
                else
                {
                    pRemainder->pPrev = pInsertionPoint;
                    pRemainder->pNext = pInsertionPoint->pNext;
                    pInsertionPoint->pNext->pPrev = pRemainder;
                    pInsertionPoint->pNext = pRemainder;
                }
                ++uiFreeBlocks;
            }
            else
            {
                pBlock->uiSize = uiBlockSize | 0x8000000000000000ULL;
            }

            ++uiAllocatedBlocks;
            pResult = pMemory;
        }
    }
    return pResult;
}
}   // namespace f4m_141cb4380

// @f4 0x141cb4900
namespace f4m_141cb4900 {
// Position in a chunked buffer, paired with the buffer that owns it.
struct ChunkCursor
{
    ChunkCursor(char* position, void* owner) : position(position), owner(owner) {}

    char* position;
    void* owner;
};

// Reader over a chunked buffer; each pool block ends with a link to the next block.
struct ChunkReader
{
    void* owner;        // 0x00
    uint64_t pad08;
    char* pool;         // 0x10
    uint64_t pad18;
    char* start;        // 0x20
    char* current;      // 0x28

    char* StartPosition() const
    {
        char* position = start;
        if (pool)
        {
            char** link = (char**)(pool + 0x22000);
            if (position >= (char*)link && *link)
                position = *link;
        }
        return position;
    }

    ChunkCursor FUN_141cb4900() const;
};

// Returns the cursor for the current position; at the start it follows the block link when the start is past the end.
ChunkCursor ChunkReader::FUN_141cb4900() const
{
    return current == start ? ChunkCursor(StartPosition(), 0) : ChunkCursor(owner ? current : 0, owner);
}
}   // namespace f4m_141cb4900

// @f4 0x141cb49b0
namespace f4m_141cb49b0 {
namespace BSTextureStreamer
{
    struct ChunkInfo
    {
        uint32_t uiSrcSize;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
    };

    struct NativeDesc
    {
        uint64_t unk00;
        uint8_t storage[6];
        uint16_t usChunkOffset;
        uint8_t unk10[0x70];

        const ChunkInfo* GetChunks() const
        {
            return reinterpret_cast<const ChunkInfo*>(storage + usChunkOffset);
        }
    };

    struct TextureRequest
    {
        NativeDesc Desc;
        uint32_t uiUncompressedSizesA[4];
        uint64_t uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        uint64_t Handle;
        void* spTexture;
        const char* Name;
        volatile uint32_t* puiUserTag;
        void* pInputBuffer;
        uint32_t uiMinLODOrSlice;
        uint32_t uiPriority;
        uint32_t uiReqID;
        uint32_t uiTotalLoadSize;
        volatile uint32_t uiIoTag;
        uint32_t uiIoTagValue;
        uint16_t usFirstDesiredChunk;
        uint16_t usLastDesiredChunk;
        uint32_t eType;
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;
        bool bQueueAllocated;
        bool bNeedTagSignal;
        bool bDegradeInProgress;
    };

    class Manager
    {
    public:
        static unsigned int CalculateTotalSrcSize(TextureRequest* apReq);
    };

    // src: PC_PDB_2019 0x141cb49b0
    unsigned int Manager::CalculateTotalSrcSize(TextureRequest* apReq)
    {
        unsigned int uiTotal = 0;
        for (unsigned int i = apReq->usFirstDesiredChunk, uiLast = apReq->usLastDesiredChunk; i <= uiLast; ++i)
        {
            uiTotal += apReq->Desc.GetChunks()[i].uiSrcSize;
        }
        apReq->uiTotalLoadSize = uiTotal;
        return uiTotal;
    }
}
}   // namespace f4m_141cb49b0

// @f4 0x141cb4a90
namespace f4m_141cb4a90 {
struct EntryNode_141cb4a90 {
    uint64_t fields[4];
};

struct RHandle_141cb4a90 {
    EntryNode_141cb4a90* pEntry;
};

extern "C" int32_t FUN_141b6e370(EntryNode_141cb4a90* apEntry);
extern "C" void FUN_1400f06c0(void* apQueue, EntryNode_141cb4a90* apEntry);
extern "C" void FUN_140125320(RHandle_141cb4a90* apHandle, EntryNode_141cb4a90* apVal);

struct QueueSlot_141cb4a90 {
    EntryNode_141cb4a90* pHead;
    EntryNode_141cb4a90** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141cb4a90* apEntry) {
        FUN_1400f06c0(this, apEntry);
    }
};

struct BucketQueue_141cb4a90 {
    QueueSlot_141cb4a90 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141cb4a90* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDB_141cb4a90 {
    uint64_t aHeader[17632];
    BucketQueue_141cb4a90 CancelQueue;

    void Cancel(RHandle_141cb4a90& arHandle);
};

// src: PC_PDB_2019 0x141cb4a90
void EntryDB_141cb4a90::Cancel(RHandle_141cb4a90& arHandle) {
    EntryNode_141cb4a90* pEntry = arHandle.pEntry;
    if (pEntry) {
        if (FUN_141b6e370(pEntry) == 1) {
            CancelQueue.Push(pEntry);
        }
        FUN_140125320(&arHandle, 0);
    }
}
}   // namespace f4m_141cb4a90

// @f4 0x141cb4b00
namespace f4m_141cb4b00 {
// Does nothing (an empty override or callback).
void FUN_141cb4b00()
{
}
}   // namespace f4m_141cb4b00

// @f4 0x141cb4b10
namespace f4m_141cb4b10 {
// src: PC_PDB_2019 0x141cb4b10

namespace BSTextureStreamer {

struct TextureRequest {
    uint8_t m_pad00[0xb8];
    TextureRequest* m_next; // +0xb8
    uint8_t m_padC0[0x4d];
    uint8_t m_flag;         // +0x10d
    uint8_t m_pad10e[2];

    ~TextureRequest();
};

struct Chunk {
    TextureRequest m_items[0x200]; // 0x22000 bytes
    Chunk* m_next;                 // +0x22000
};

struct RequestQueue {
    Chunk* m_head;           // +0x00
    Chunk** m_tailNext;      // +0x08
    Chunk* m_tail;           // +0x10
    Chunk* m_freeList;       // +0x18
    TextureRequest* m_end;   // +0x20
    TextureRequest* m_begin; // +0x28
    uint32_t m_count;        // +0x30
    uint32_t m_pad34;

    struct Iterator {
        TextureRequest* m_cur;
        Chunk* m_chunk;

        Iterator(TextureRequest* cur, Chunk* chunk) : m_cur(cur), m_chunk(chunk) {}
        Iterator(const Iterator& rhs) : m_cur(rhs.m_cur), m_chunk(rhs.m_chunk) {}

        void Next() {
            ++m_cur;
            if (m_cur >= &m_chunk->m_items[0x200]) {
                m_chunk = m_chunk->m_next;
                if (m_chunk) {
                    m_cur = &m_chunk->m_items[0];
                }
            }
        }
    };

    TextureRequest* End() const {
        TextureRequest* cur = m_end;
        if (m_tail && cur >= &m_tail->m_items[0x200] && m_tail->m_next) {
            cur = &m_tail->m_next->m_items[0];
        }
        return cur;
    }

    Iterator Begin() const {
        return (m_begin == m_end)
            ? Iterator(End(), 0)
            : Iterator(m_head ? m_begin : 0, m_head);
    }

    void PopFront() {
        m_begin->~TextureRequest();
        Chunk* head = m_head;
        m_begin += 1;
        if (m_begin >= &head->m_items[0x200]) {
            Chunk* next = head->m_next;
            if (head == m_tail) {
                m_end = 0;
                m_begin = 0;
                m_tailNext = &m_head;
                m_tail = 0;
            } else {
                m_begin = &next->m_items[0];
            }
            head->m_next = m_freeList;
            Chunk* oldHead = m_head;
            m_head = next;
            m_freeList = oldHead;
        }
        --m_count;
    }
};

class TextureModifyBatchNoLimit {
public:
    uint8_t m_pad08[0x10];
    RequestQueue m_queue;    // +0x18
    TextureRequest* m_list0; // +0x50
    TextureRequest* m_list1; // +0x58
    bool m_dirty;            // +0x60

private:
    virtual void Cleanup();
};

void TextureModifyBatchNoLimit::Cleanup() {
    while (m_queue.m_count != 0) {
        if (m_queue.m_begin->m_flag != 0) {
            break;
        }
        m_queue.PopFront();
    }

    if (m_queue.m_count != 0) {
        m_list1 = 0;
        m_list0 = 0;
        RequestQueue::Iterator it = m_queue.Begin();
        TextureRequest* end = m_queue.End();
        while (it.m_cur != end) {
            TextureRequest* req = it.m_cur;
            req->m_next = 0;
            TextureRequest** slot = (req->m_flag != 0) ? &m_list1 : &m_list0;
            *slot = req;
            it.Next();
        }
        m_dirty = true;
    }
}

}
}   // namespace f4m_141cb4b10

// @f4 0x141cb4c90
namespace f4m_141cb4c90 {
namespace BSResource
{
class Stream
{
public:
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() throw()
    {
        T* s = pPtr;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    void Clear(bool abFreeMemory);

    BSTArrayBase base;                    // 0x10
};

// src: PC_PDB_2019 0x141cb4c90
template <>
void BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> T;
    T* items = static_cast<T*>(this->data);
    if (items)
    {
        uint32_t size = base.size;
        if (size != 0)
        {
            uint64_t count = size;
            T* it = items;
            do
            {
                it->~T();
                ++it;
            } while (--count != 0);
        }
        if (abFreeMemory)
            this->Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_141cb4c90

// @f4 0x141cb4d30
namespace f4m_141cb4d30 {
struct QueueElem_141cb4d30;
extern void FUN_141cb3630(QueueElem_141cb4d30* elem);
struct QueueElem_141cb4d30 {
    uint64_t payload[34];
    ~QueueElem_141cb4d30() {
        FUN_141cb3630(this);
    }
};

struct QueuePage_141cb4d30 {
    QueueElem_141cb4d30 items[512];
    QueuePage_141cb4d30* next;
};

struct PagedQueue_141cb4d30 {
    QueuePage_141cb4d30* headPage;
    QueuePage_141cb4d30** tailNextPtr;
    QueuePage_141cb4d30* tailPage;
    QueuePage_141cb4d30* freePages;
    QueueElem_141cb4d30* writePtr;
    QueueElem_141cb4d30* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_141cb4d30* queue, QueuePage_141cb4d30* page);

inline void PagedQueue_141cb4d30::ReleaseHeadPage(bool freeMem) {
    QueuePage_141cb4d30* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear object-destructed paged queue entries and optionally release page pool)
void ClearPagedQueue_141cb4d30(PagedQueue_141cb4d30* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141cb4d30();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_141cb4d30* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_141cb4d30

// @f4 0x141cb4e90
namespace f4m_141cb4e90 {
extern unsigned char DAT_143845978[];

void FUN_141b16b20(unsigned char* pointer);
void FUN_141b16980(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void FUN_141cb4e90(Object* object, bool flag)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == DAT_143845978)
        return;

    if (flag)
    {
        FUN_141b16b20(pointer);
        object->unknown008 = DAT_143845978;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    FUN_141b16980(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace f4m_141cb4e90

// @f4 0x141cb4f00
namespace f4m_141cb4f00 {
// FUN_141cb4f00: clears the object's 0x200-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141cb4f00 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141cb4f00 {
    void FUN_141cb4f00();

    uint64_t       table[0x40];  // 0
    Bucket_141cb4f00 buckets[4];    // 200
};

void Object_141cb4f00::FUN_141cb4f00()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141cb4f00

// @f4 0x141cb4f40
namespace f4m_141cb4f40 {
// FUN_141cb4f40: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141cb4f40 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141cb4f40 {
    void FUN_141cb4f40();

    uint64_t       table[0x1000];  // 0
    Bucket_141cb4f40 buckets[4];    // 8000
};

void Object_141cb4f40::FUN_141cb4f40()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141cb4f40

// @f4 0x141cb4f80
namespace f4m_141cb4f80 {
extern "C" void FUN_141cb3630(void* self);
extern "C" void FUN_141cb9660(void* self, uint8_t flag);

struct Cls_141cb4f80 {
    uint64_t unk00;
    uint8_t unk08[0x20];
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void FUN_141cb4f80(Cls_141cb4f80* self, uint8_t flag)
{
    FUN_141cb3630(reinterpret_cast<void*>(self->unk28));
    uint64_t base = self->unk00;
    self->unk28 += 0x110;
    if (self->unk28 >= base + 0x22000) {
        FUN_141cb9660(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_141cb4f80
