// src/f4staging/f4blk_141b10000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x141b1e630
namespace f4m_141b1e630 {
struct BSCriticalSection {
    struct {
        void *debugInfo;
        long lockCount;
        long recursionCount;
        void *owner;
        void *semaphore;
        size_t spinCount;
    } CriticalSection;
};

extern "C" {
__declspec(dllimport) void EnterCriticalSection(void *);
__declspec(dllimport) void LeaveCriticalSection(void *);
__declspec(dllimport) void *VirtualAlloc(void *, size_t, unsigned long, unsigned long);
}

struct HeapLock {
    BSCriticalSection *section;
    explicit HeapLock(BSCriticalSection &lock) : section(&lock) { EnterCriticalSection(section); }
    ~HeapLock() {
        if (section)
            LeaveCriticalSection(section);
    }
};

static const size_t sizeMask = 0x1fffffffffffffffULL;
static const size_t commitFlag = 0x2000000000000000ULL;
static const size_t freeFlag = 0x4000000000000000ULL;

class HeapBlock {
public:
    size_t uiMemSize;
    HeapBlock *pPrevious;
    HeapBlock *FreeOrUsed;
    HeapBlock *pNextFree;

    size_t size() const { return uiMemSize & sizeMask; }
    size_t data() const { return reinterpret_cast<size_t>(this + 1); }
    char *payload() { return reinterpret_cast<char *>(this + 1); }
    size_t end() const { return data() + size(); }
    bool isFree() const { return (uiMemSize & freeFlag) != 0; }
    void resize(size_t count) { uiMemSize = (uiMemSize & ~sizeMask) | count; }
};

static inline size_t AlignHeapAddress(size_t value, size_t alignment) {
    return (value + alignment - 1) & ~(alignment - 1);
}

class HeapBlockFreeHead : public HeapBlock {
    size_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead *pLeftChild;
    HeapBlockFreeHead *pRightChild;
    HeapBlockFreeHead **ppRoot;
};
class AbstractHeap {
protected:
    void *BaseAllocate(size_t auiSize, size_t auiAlignment, bool abSplitAndCommit);

public:
    virtual ~AbstractHeap();
    virtual size_t Size(const void *) const;
    virtual void GetMemoryStats(void *);
    virtual bool ContainsBlockImpl(const void *) const;
    virtual void *AllocateAlignImpl(size_t, unsigned);
    virtual void DeallocateAlignImpl(void *&);
    virtual void *TryAllocateImpl(size_t, unsigned);
    virtual const char *GetName() const;
    virtual void *Allocate(size_t, unsigned);
    virtual void Deallocate(void *, unsigned);
    virtual bool PointerInHeap(const void *) const;
    virtual size_t TotalSize(const void *) const;
    virtual void GetHeapStats(void *, bool);
    virtual bool ShouldTrySmallBlockPools(size_t, int);
    virtual unsigned GetPageSize() const;
    virtual void *ReservePages(size_t reserveSize, size_t commitSize);
    virtual void ReleasePages(void *address);
    virtual size_t CommitPages(void *, size_t, size_t);
    BSCriticalSection CriticalSectionO;
    const char *pName;
    size_t MinFreeBlockSize;
    unsigned iPageSize, iPageSizeFlag;
    size_t MemHeapSize;
    size_t iInitialSize;
    size_t iCurrentSize;
    size_t iWastedMemory;
    size_t iMemAllocated;
    size_t iMemAllocatedHigh;
    size_t iBlockMemAllocated;
    char *pMemHeap;
    int iNumBlocks;
    HeapBlock *pBlockHead;
    HeapBlock *pBlockTail;
    int iNumFreeBlocks;
    bool bAllowDecommits, bSupportsSwapping;
    HeapBlock *SmallFreeListsA[32];
    HeapBlockFreeHead *LargeFreeTreeA[32];

    void addresses(HeapBlock *entry, size_t boundary, char *&data, char *&end, char *&aligned) const {
        data = entry->payload();
        end = data + entry->size();
        aligned = reinterpret_cast<char *>(AlignHeapAddress(reinterpret_cast<size_t>(data), boundary));
        if (entry == pBlockHead && aligned != data)
            aligned = reinterpret_cast<char *>(
                AlignHeapAddress(reinterpret_cast<size_t>(data + MinFreeBlockSize), boundary));
    }
};
extern class HeapBlockFreeHead *FUN_141b1f9f0(class HeapBlockFreeHead *apTreeRoot,
                                              unsigned __int64 auiMinimumSize); // HeapBlockFreeHead::TreeSearch
extern class HeapBlockFreeHead *FUN_141b1fa60(class HeapBlockFreeHead *apNode); // HeapBlockFreeHead::GetSuccessor
extern void FUN_141b1f330(AbstractHeap *self, class HeapBlock *apBlock);   // AbstractHeap::RemoveBlockFromFreeList
extern void FUN_141b1f5f0(HeapBlock *self, unsigned __int64 aiSize);       // HeapBlock::Init
extern void FUN_141b1f270(AbstractHeap *self, class HeapBlock *apBlock);   // AbstractHeap::AddBlockToFreeList
extern void FUN_141b1efb0(AbstractHeap *self, class HeapBlock *apNewFree); // AbstractHeap::TryAndDefragment

// src: PC_PDB_2019 0x141b1e630
void *AbstractHeap::BaseAllocate(size_t auiSize, size_t auiAlignment, bool abSplitAndCommit) {
    void *result = 0;
    HeapLock guard(this->CriticalSectionO);
    auiAlignment = auiAlignment > 16 ? auiAlignment : 16;
    auiSize = AlignHeapAddress(auiSize > 16 ? auiSize : 16, auiAlignment);
    if (auiSize < this->MemHeapSize) {
        HeapBlock *entry = 0;
        size_t units = (auiSize + 15) >> 4;
        size_t bin = (units > 1 ? units : 1) - 1;
        if (bin < 32) {
            for (; bin < 32; ++bin) {
                for (HeapBlock *p = this->SmallFreeListsA[bin]; p && !entry; p = p->pNextFree) {
                    char *data, *end, *start;
                    this->addresses(p, auiAlignment, data, end, start);
                    if (start + auiSize <= end)
                        entry = p;
                }
                if (entry || abSplitAndCommit)
                    break;
            }
            if (!entry && !abSplitAndCommit)
                goto done; // An exhausted small-bin search goes straight to the shared unlock.
        }
        if (!entry) {
            unsigned long index = 0;
            _BitScanReverse64(&index, (auiSize + 1023) >> 10);
            size_t bucket = index;
            HeapBlockFreeHead **trees = this->LargeFreeTreeA + bucket;
            do {
                for (HeapBlockFreeHead *root = FUN_141b1f9f0(*trees, auiSize); root && !entry;
                     root = FUN_141b1fa60(root)) {
                    size_t best = size_t(-1);
                    for (HeapBlock *p = root; p && best; p = p->pNextFree) {
                        char *data, *blockEnd, *start;
                        this->addresses(p, auiAlignment, data, blockEnd, start);
                        char *end = start + auiSize;
                        if (end > blockEnd)
                            continue;
                        size_t waste = start - data;
                        if (!abSplitAndCommit && size_t(blockEnd - end) >= this->MinFreeBlockSize)
                            continue;
                        if (waste >= this->MinFreeBlockSize)
                            waste = (start - sizeof(HeapBlock)) - data;
                        if (p == root)
                            ++waste;
                        if (waste < best) {
                            best = waste;
                            entry = p;
                        }
                    }
                }
                if (entry)
                    break;
                ++bucket;
                ++trees;
            } while (bucket < 32);
        }
        if (!entry) {
            if (!abSplitAndCommit)
                goto done; // A failed tree search skips heap growth and joins the common return.
            HeapBlock *tail = this->pBlockTail;
            size_t required = auiSize;
            if (tail) {
                if (tail->isFree()) {
                    size_t data = tail->data();
                    size_t aligned = AlignHeapAddress(data, auiAlignment);
                    required += (aligned - data) - tail->size();
                } else {
                    size_t top = reinterpret_cast<size_t>(this->pMemHeap + this->iMemAllocated);
                    required += AlignHeapAddress(top + sizeof(HeapBlock), auiAlignment) - top;
                }
            } else {
                size_t top = reinterpret_cast<size_t>(this->pMemHeap + this->iMemAllocated);
                size_t data = top + sizeof(HeapBlock);
                size_t aligned = AlignHeapAddress(data, auiAlignment);
                if (aligned != data)
                    aligned = AlignHeapAddress(top + this->MinFreeBlockSize + sizeof(HeapBlock), auiAlignment);
                required += aligned - top;
            }
            const size_t &used = this->iMemAllocated;
            size_t newUsed = used + required;
            if (this->iPageSize && newUsed > this->iCurrentSize && newUsed <= this->MemHeapSize)
                this->iCurrentSize +=
                    this->CommitPages(this->pMemHeap, this->iCurrentSize, newUsed - this->iCurrentSize);
            if (newUsed > this->iCurrentSize)
                goto done; // Insufficient committed space leaves through the shared unlock.
            entry = this->pBlockTail;
            if (entry && entry->isFree()) {
                FUN_141b1f330(this, entry);
                entry->resize(reinterpret_cast<size_t>(this->pMemHeap) + newUsed - entry->data());
                entry->uiMemSize |= commitFlag;
            } else {
                entry = reinterpret_cast<HeapBlock *>(this->pMemHeap + used);
                this->GetName();
                if (!VirtualAlloc(entry, required, 0x1000, 4))
                    goto done; // Failure to commit the new block joins the common return before linking it.
                FUN_141b1f5f0(entry, reinterpret_cast<size_t>(this->pMemHeap) + newUsed - entry->data());
                ++this->iNumBlocks;
                if (this->pBlockTail)
                    entry->pPrevious = this->pBlockTail;
                else
                    this->pBlockHead = entry;
                this->pBlockTail = entry;
            }
            FUN_141b1f270(this, entry);
            if (!entry)
                goto done; // The empty result skips both accounting updates on the way to the shared unlock.
            this->iMemAllocated = newUsed;
            if (newUsed > this->iMemAllocatedHigh)
                this->iMemAllocatedHigh = newUsed;
        }

        char *data, *end, *start;
        this->addresses(entry, auiAlignment, data, end, start);
        char *finish = start + auiSize;
        bool uncommitted = (entry->uiMemSize & commitFlag) != 0;
        if (uncommitted) {
            char *limit = finish + 2 * sizeof(HeapBlock);
            limit = end < limit ? end : limit;
            size_t committed = (reinterpret_cast<size_t>(limit) + this->iPageSize - 1) & ~(this->iPageSize - 1);
            this->GetName();
            if (!VirtualAlloc(entry, committed - reinterpret_cast<size_t>(entry), 0x1000, 4)) {
                return 0;
            }
            entry->uiMemSize &= ~commitFlag;
            if (committed >= reinterpret_cast<size_t>(end))
                uncommitted = false;
        }
        FUN_141b1f330(this, entry);
        // Leave a separate tail only when it can hold a free block.
        HeapBlock *allocated = reinterpret_cast<HeapBlock *>(start) - 1;
        bool splitTail = finish + this->MinFreeBlockSize <= end;
        size_t actual = (splitTail ? finish : end) - start;
        HeapBlock *after = (this->pBlockTail == entry ? 0 : reinterpret_cast<HeapBlock *>(entry->end()));
        if (start >= data + this->MinFreeBlockSize) {
            entry->resize(start - data - sizeof(HeapBlock));
            FUN_141b1f270(this, entry);
            FUN_141b1f5f0(allocated, actual);
            allocated->pPrevious = entry;
            ++this->iNumBlocks;
            if (this->pBlockTail == entry)
                this->pBlockTail = allocated;
            else
                after->pPrevious = allocated;
            FUN_141b1efb0(this, entry);
        } else if (start > data) {
            HeapBlock *previous = entry->pPrevious;
            size_t newSize = previous->size() + (start - data);
            bool free = previous->isFree();
            if (free)
                FUN_141b1f330(this, previous);
            previous->resize(newSize);
            if (free)
                FUN_141b1f270(this, previous);
            FUN_141b1f5f0(allocated, actual);
            allocated->pPrevious = previous;
            if (this->pBlockTail == entry)
                this->pBlockTail = allocated;
            else
                after->pPrevious = allocated;
            if (free)
                FUN_141b1efb0(this, previous);
        } else {
            allocated->uiMemSize = actual;
        }
        if (splitTail) {
            HeapBlock *tail = reinterpret_cast<HeapBlock *>(allocated->end());
            FUN_141b1f5f0(tail, end - tail->payload());
            if (uncommitted)
                tail->uiMemSize |= commitFlag;
            else
                tail->uiMemSize &= ~commitFlag;
            tail->pPrevious = allocated;
            ++this->iNumBlocks;
            if (this->pBlockTail == allocated)
                this->pBlockTail = tail;
            else
                after->pPrevious = tail;
            FUN_141b1f270(this, tail);
            FUN_141b1efb0(this, tail);
        }
        result = allocated + 1;
        this->iBlockMemAllocated += AlignHeapAddress(allocated->size(), 16) + sizeof(HeapBlock);
    }
done:
    return result;
}
}   // namespace f4m_141b1e630
