// src/f4staging/f4blk_141b10000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141b17060
namespace f4m_141b17060 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class IMemoryTracker;

class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
};

namespace CompactingStore {
    class MoveCallback;

    struct StoreBlock {
        union {
            void* data;
            StoreBlock* next;
        };
        uint32_t state;
    };

    class HandleType {
    public:
        StoreBlock* pStoreBlock;
    };

    struct FreeBlock;

    struct BlockHeader {
        size_t size;
        union {
            StoreBlock* owner;
            FreeBlock* previous;
        };
    };

    struct FreeBlock : BlockHeader {
        FreeBlock* next;
    };

    static_assert(sizeof(BlockHeader) == 16, "block header");
    static_assert(sizeof(FreeBlock) == 24, "free block");

    // One-member wait object used by the inline spin-lock acquire: Sleep(0) for the first 10000 tries, then Sleep(1).
    // The acquire loop written with it matches the retained BSNonReentrantSpinLock::Lock (0x140004c90).
    struct SpinWait {
        SpinWait() : count(0) {}
        void Wait() {
            if (count < 10000) {
                ++count;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        uint32_t count;
    };

    template<class LockType>
    struct StoreLockPolicy {
        static void Lock(LockType& lock) {
            SpinWait wait;
            while (_InterlockedCompareExchange(reinterpret_cast<long*>(&lock.uiLock), 1, 0))
                wait.Wait();
            _mm_mfence();
        }
        static void Unlock(LockType& lock) {
            _mm_mfence();
            _InterlockedExchange(reinterpret_cast<long*>(&lock.uiLock), 0);
        }
    };

    class Store : public IMemoryStoreBase {
    public:
        virtual ~Store();
        bool AllocateAlign(IMemoryTracker* apTrack, bool abTrack, HandleType& arResult, size_t auiSize,
                           size_t auiAlignment, MoveCallback* apCallback, bool abMustSucceed, bool abAllowExtend);
        StoreBlock* NewStoreBlock();
        void RemoveFreeBlock(BlockHeader* block, size_t size);
        FreeBlock* AddPages(size_t size);

        // The retained copy at 0x141b18670 uses a fixed upper bound on the score.
        FreeBlock* GetBestScoredBlockFromList(FreeBlock* list, uint32_t size, uint32_t alignment,
                                             uint32_t padding, uint32_t mask, size_t& start, size_t& blockEnd,
                                             size_t& end, size_t& prefix, size_t& originalSize) {
            FreeBlock* best = nullptr;
            if (list) {
                size_t bestSize = 0;
                size_t bestPrefix = 0;
                size_t bestStart = 0;
                size_t bestBlockEnd = 0;
                size_t bestEnd = 0;
                const size_t maxScore = UINT32_MAX;
                FreeBlock* current = list;
                do {
                    size_t address = reinterpret_cast<size_t>(current);
                    size_t blockSize = current->size;
                    size_t limit = address + blockSize;
                    const uint32_t header = sizeof(BlockHeader);
                    uint32_t aligned = ((static_cast<uint32_t>(address) + header + padding) & mask) - header;
                    size_t gap = aligned - address;
                    if (gap && gap <= sizeof(FreeBlock)) {
                        aligned += alignment;
                        gap += alignment;
                    }
                    uint32_t finish = aligned + size;
                    if (finish <= limit && limit - finish + gap < maxScore) {
                        best = current;
                        bestSize = blockSize;
                        bestPrefix = gap;
                        bestStart = aligned;
                        bestBlockEnd = limit;
                        bestEnd = finish;
                    }
                    current = current->next;
                } while (current != list);
                originalSize = bestSize;
                prefix = bestPrefix;
                start = bestStart;
                blockEnd = bestBlockEnd;
                end = bestEnd;
            }
            return best;
        }

    private:
        enum { NumBins = 66, Allocated = 1, HasCallback = 2 };
        static uint32_t BinIndex(size_t size) { return static_cast<uint32_t>((size + 7) >> 3) - 1; }
        BlockHeader* MergeBlockList(FreeBlock*& list, BlockHeader* last);
        void InsertFreeBlock(BlockHeader* block, size_t size);
        size_t MergeFrom(FreeBlock* block);
        void TryDecommit();

        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[NumBins];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
        uint32_t CurrentThread;
        size_t uiAllocated;
        uint32_t uiNumAllocatedBlocks;
        size_t uiFree;
        uint32_t uiNumFreeBlocks;
        uint32_t uiCompacted;
        uint32_t uiBatchDeallocateTlsSlot;
    };

    static_assert(sizeof(Store) == 672, "store layout");
    static_assert(sizeof(HandleType) == 8, "allocation handle");

    // src: PC_PDB_2019 0x141b17060
    bool Store::AllocateAlign(IMemoryTracker* apTrack, bool abTrack, HandleType& arResult, size_t auiSize,
                              size_t auiAlignment, MoveCallback* apCallback, bool abMustSucceed, bool abAllowExtend)
    {
        bool success = false;
        if (auiSize) {
            BSAutoLock<BSNonReentrantSpinLock, StoreLockPolicy> guard(Lock);
            CurrentThread = GetCurrentThreadId();
            StoreBlock* owner = NewStoreBlock();
            if (owner) {
                // Q14: Keep alignment arithmetic and the rounded request in 32 bits.
                uint32_t padding = static_cast<uint32_t>(auiAlignment) - 1;
                uint32_t mask = 0u - static_cast<uint32_t>(auiAlignment);
                uint32_t required = static_cast<uint32_t>(auiSize + sizeof(BlockHeader) +
                                                           (apCallback ? sizeof(apCallback) : 0) + 7) & ~7u;
                uint32_t reserve = required + static_cast<uint32_t>(auiAlignment) + static_cast<uint32_t>(sizeof(BlockHeader));
                size_t size = required;
                FreeBlock* found = nullptr;
                size_t start = 0;
                size_t blockEnd = 0;
                size_t end = 0;
                size_t prefix = 0;
                size_t originalSize = 0;

                if (uiFree >= size) {
                    uint32_t bin = BinIndex(size);
                    uint32_t limit = bin < NumBins ? bin : NumBins;
                    BlockHeader* last = pLastBlock;
                    for (uint32_t i = 1; i < limit; ++i)
                        last = MergeBlockList(pSmallFreeA[i], last);

                    for (; bin < NumBins && !found; ++bin) {
                        found = GetBestScoredBlockFromList(pSmallFreeA[bin], required, static_cast<uint32_t>(auiAlignment),
                                                           padding, mask, start, blockEnd, end, prefix, originalSize);
                    }
                    if (!found && pCurrentFree) {
                        found = GetBestScoredBlockFromList(pCurrentFree, required, static_cast<uint32_t>(auiAlignment),
                                                           padding, mask, start, blockEnd, end, prefix, originalSize);
                    }
                }
                if (found) {
                    RemoveFreeBlock(found, originalSize);
                } else if (abMustSucceed && abAllowExtend) {
                    found = AddPages(reserve);
                    if (found) {
                        size_t address = reinterpret_cast<size_t>(found);
                        blockEnd = address + found->size;
                        size_t aligned = ((address + sizeof(BlockHeader) + padding) & mask) - sizeof(BlockHeader);
                        size_t gap = aligned - address;
                        start = aligned;
                        prefix = gap;
                        if (gap && gap <= sizeof(FreeBlock)) {
                            start += auiAlignment;
                            prefix += static_cast<uint32_t>(auiAlignment);
                        }
                        end = start + size;
                    }
                }

                if (found) {
                    size_t suffix = blockEnd - end;
                    if (prefix) {
                        found->size = prefix;
                        InsertFreeBlock(found, prefix);
                    }

                    // Q14: The suffix insertion is inline. The prefix uses InsertFreeBlock.
                    // The list head is stored in each arm, as in the retained InsertFreeBlock (0x141b18410).
                    FreeBlock* remainder = nullptr;
                    if (suffix >= sizeof(FreeBlock)) {
                        remainder = reinterpret_cast<FreeBlock*>(end);
                        remainder->size = static_cast<uint32_t>(suffix);
                        uint32_t index = BinIndex(suffix);
                        FreeBlock*& list = index < NumBins ? pSmallFreeA[index] : pCurrentFree;
                        if (list) {
                            remainder->next = list;
                            remainder->previous = list->previous;
                            list->previous->next = remainder;
                            list->previous = remainder;
                            list = remainder;
                        } else {
                            remainder->previous = remainder;
                            remainder->next = remainder;
                            list = remainder;
                        }
                        ++uiNumFreeBlocks;
                        if (remainder > pLastBlock)
                            pLastBlock = remainder;
                    } else {
                        size = static_cast<uint32_t>(blockEnd - start);
                    }

                    uiFree -= size;
                    uiAllocated += size;
                    ++uiNumAllocatedBlocks;
                    BlockHeader* block = reinterpret_cast<BlockHeader*>(start);
                    if (apCallback) {
                        *reinterpret_cast<MoveCallback**>(start + size - sizeof(apCallback)) = apCallback;
                        size |= HasCallback;
                    }
                    block->owner = owner;
                    block->size = size | Allocated;
                    if (block > pLastBlock)
                        pLastBlock = block;
                    owner->data = block + 1;
                    // The upper nine bits hold the alignment mask.
                    owner->state = padding << 23;
                    arResult.pStoreBlock = owner;
                    if (remainder) {
                        MergeFrom(remainder);
                        TryDecommit();
                    }
                    success = true;
                } else {
                    owner->state = UINT32_MAX;
                    owner->next = pFreeStoreBlockList;
                    pFreeStoreBlockList = owner;
                }
            }
            CurrentThread = 0;
        } else {
            arResult.pStoreBlock = nullptr;
            success = true;
        }
        return success;
    }
}
}   // namespace f4m_141b17060
