// src/f4staging/f4blk_141b10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141b13030
namespace f4m_141b13030 {
extern const float DAT_142dcb030;

uint32_t FUN_141b13390(void* source);

// A float range.
struct Range_141b13030
{
    float FUN_141b13030(void* source) const;

    float min; // 0x00
    float max; // 0x04
};

// Interpolates across the range by the source's value scaled by DAT_142dcb030.
float Range_141b13030::FUN_141b13030(void* source) const
{
    float t = (float)FUN_141b13390(source) * DAT_142dcb030;
    return (max - min) * t + min;
}
}   // namespace f4m_141b13030

// @f4 0x141b13140
namespace f4m_141b13140 {
struct RandomSampler;
struct RandomState;

struct FloatRange {
    float minimum;
    float maximum;
};

uint32_t FUN_141b13390(RandomState* state);

float FUN_141b13140(RandomSampler*, RandomState* state, const FloatRange* range)
{
    const uint32_t draw = FUN_141b13390(state);
    const float fraction = static_cast<float>(draw) * (1.0f / 4294967296.0f);
    return (range->maximum - range->minimum) * fraction + range->minimum;
}
}   // namespace f4m_141b13140

// @f4 0x141b13180
namespace f4m_141b13180 {
// The object the frame range is queried from.  src: reasoned name
struct Timeline;

// Total length of the animation in seconds.  src: reasoned name
extern "C" float DAT_142d458cc;

extern "C" int FUN_141b13390(Timeline* self);

// Fraction of the animation remaining at the given moment.
float FUN_141b13180(Timeline* self, uint32_t index, float offset)
{
    int32_t total = FUN_141b13390(self);
    uint32_t remaining = (uint32_t)total - index;
    return (float)remaining / ((DAT_142d458cc - (float)index) + offset);
}
}   // namespace f4m_141b13180

// @f4 0x141b13390
namespace f4m_141b13390 {
// Returns the next value of the engine's 32-bit Mersenne Twister (the standard mt19937 parameters): refills the
// history when it is used up, then tempers the next history word.

struct RandomMT
{
	enum
	{
		kN = 624,
		kM = 397
	};

	void FUN_141b135b0();  // refills the lower half of the history
	uint32_t FUN_141b13390();

	void RefillUpper()
	{
		for (int32_t i = kN; i < 2 * kN; ++i) {
			uint32_t mixed = (history[i - kN] & 0x80000000) | (history[i - kN + 1] & 0x7FFFFFFF);
			history[i] = (mixed >> 1) ^ (mixed & 1 ? 0x9908B0DF : 0) ^ history[i - kN + kM];
		}
	}

	uint32_t index;               // 0000
	uint32_t history[2 * kN];     // 0004
	uint32_t temperMask;          // 1384
};

uint32_t RandomMT::FUN_141b13390()
{
	if (index == kN)
		RefillUpper();
	else if (2 * kN <= index)
		FUN_141b135b0();

	uint32_t result = history[index++];
	result ^= (result >> 11) & temperMask;
	result ^= (result << 7) & 0x9D2C5680;
	result ^= (result << 15) & 0xEFC60000;
	result ^= result >> 18;
	return result;
}
}   // namespace f4m_141b13390

// @f4 0x141b13460
namespace f4m_141b13460 {
struct Context
{
    void* unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
};

uint32_t FUN_141b13390(void* object);

uint32_t FUN_141b13460(Context* context)
{
    uint32_t result = 0;
    uint64_t position = 0;
    do
    {
        result <<= context->unknown008;
        uint32_t value;
        do
        {
            value = FUN_141b13390(context->unknown000);
        } while (value > context->unknown010);
        position += context->unknown008;
        result |= value;
    } while (position < 0x20);
    return result;
}
}   // namespace f4m_141b13460

// @f4 0x141b134c0
namespace f4m_141b134c0 {
// src: PC_PDB_2019 0x141b134c0
//
// The uniform-range adapter around a Mersenne twister engine: draw the next
// engine value and retry until it fits the mask.

struct RngFromUrng
{
    std::mt19937* m_ref;     // 0x00
    unsigned __int64 m_bits; // 0x08
    unsigned int m_bmask;    // 0x10
};

unsigned int FUN_141b134c0(RngFromUrng* self)
{
    for (;;)
    {
        unsigned int value = (*self->m_ref)() - (std::mt19937::min)();
        if (value <= self->m_bmask)
            return value;
    }
}
}   // namespace f4m_141b134c0

// @f4 0x141b136e0
namespace f4m_141b136e0 {
// Always returns -1.
int32_t FUN_141b136e0()
{
    return -1;
}
}   // namespace f4m_141b136e0

// @f4 0x141b136f0
namespace f4m_141b136f0 {
int FUN_141b136f0()
{
    return 0;
}
}   // namespace f4m_141b136f0

// @f4 0x141b13700
namespace f4m_141b13700 {
struct DataBlock
{
    uint32_t count;
    uint32_t seed;
    uint32_t values[0x26f];
};

void FUN_141b13700(DataBlock* block, uint32_t seed, uint32_t multiplier)
{
    block->seed = seed;
    uint32_t offset = 1;
    uint32_t* current = block->values;
    for (uint64_t remaining = 0x26f; remaining != 0; --remaining)
    {
        seed ^= seed >> 0x1e;
        seed = seed * multiplier + offset++;
        *current = seed;
        ++current;
    }
    block->count = 0x270;
}
}   // namespace f4m_141b13700

// @f4 0x141b13750
namespace f4m_141b13750 {
struct FUN_141b13750_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t state[0x270];
};

extern "C" void FUN_141b13750(FUN_141b13750_Struct* self, uint32_t seed)
{
    self->unk04 = seed;
    uint32_t value = seed;
    uint32_t i = 1;
    uint32_t* p = self->state;
    uint64_t n = 0x26F;
    do {
        uint32_t high = value >> 30;
        value ^= high;
        value = value * 0x6C078965U + i;
        ++i;
        *p = value;
        ++p;
    } while (--n);
    self->unk00 = 0x270;
}
}   // namespace f4m_141b13750

// @f4 0x141b13790
namespace f4m_141b13790 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b13790(void*, uint32_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_141b13790

// @f4 0x141b137e0
namespace f4m_141b137e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b137e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b137e0

// @f4 0x141b13830
namespace f4m_141b13830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141b13830(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141b13830

// @f4 0x141b13890
namespace f4m_141b13890 {
// Does nothing (an empty override or callback).
void FUN_141b13890()
{
}
}   // namespace f4m_141b13890

// @f4 0x141b138a0
namespace f4m_141b138a0 {
// The scrap heap that backs the allocation.  src: reasoned name
struct ScrapHeap {
    char pad00[0x08];
};

extern "C" void* FUN_141b13f70(ScrapHeap* heap, uint64_t count, uint64_t itemSize);

// A holder of the thread scrap heap.  src: reasoned name
struct ScrapHeapRef {
    ScrapHeap* heap;   // +0x00
};

// Allocates an array from the holder's scrap heap.
void* FUN_141b138a0(ScrapHeapRef* self, uint32_t count)
{
    return FUN_141b13f70(self->heap, count, 8);
}
}   // namespace f4m_141b138a0

// @f4 0x141b138c0
namespace f4m_141b138c0 {
void FUN_141b14580(void*);

void FUN_141b138c0(void* apArg1)
{
    FUN_141b14580(*(void**)apArg1);
}
}   // namespace f4m_141b138c0

// @f4 0x141b13a80
namespace f4m_141b13a80 {
extern uint64_t DAT_145b5b6b0;

uint64_t FUN_141b1a1a0();

struct TimingScope_141b13a80
{
    uint64_t startTime;      
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t elapsed;        
    uint64_t unk20;          
    uint64_t startStamp;     
    uint64_t startOffset;    
    uint32_t depth;          
};

void FUN_141b13a80(TimingScope_141b13a80* scope)
{
    if (scope->depth != 0)
    {
        scope->depth--;
        if (scope->depth == 0)
        {
            uint64_t now = FUN_141b1a1a0();
            uint32_t ticks = (uint32_t)(((now - scope->startTime) * 1000) / DAT_145b5b6b0);
            scope->elapsed = (uint32_t)ticks - scope->startStamp;
            scope->unk20 = ticks - scope->startOffset;
        }
    }
}
}   // namespace f4m_141b13a80

// @f4 0x141b13ad0
namespace f4m_141b13ad0 {
extern uint64_t DAT_145b5b6b0;
uint64_t FUN_141b1a1a0();

// One-shot timer snapshot: the first call samples the clock and records the
// elapsed-millisecond deltas; later calls only advance the call counter.
struct TimerSnapshot {
    uint64_t startTime;     // +0x00  clock reading taken at creation
    uint64_t reserved0;     // +0x08  reserved
    uint64_t reserved1;     // +0x10  reserved
    uint64_t previousA;     // +0x18  earlier sample compared against currentA
    uint64_t previousB;     // +0x20  earlier sample compared against currentB
    uint64_t currentA;      // +0x28  newest elapsed-millisecond sample A
    uint64_t currentB;      // +0x30  newest elapsed-millisecond sample B
    uint32_t callCount;     // +0x38  number of calls made so far
};

void FUN_141b13ad0(TimerSnapshot* self)
{
    uint32_t count = self->callCount;
    self->callCount = count + 1;
    if (count == 0) {
        uint64_t now = FUN_141b1a1a0();
        uint64_t elapsed = (now - self->startTime) * 1000 / DAT_145b5b6b0;
        uint32_t ms = (uint32_t)elapsed;
        self->currentA = (uint64_t)ms - self->previousA;
        self->currentB = (uint64_t)ms - self->previousB;
    }
}
}   // namespace f4m_141b13ad0

// @f4 0x141b13b50
namespace f4m_141b13b50 {
bool FUN_141b13b50(char character)
{
    switch (character)
    {
    case '\t':
    case '\n':
    case '\r':
    case ' ':
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_141b13b50

// @f4 0x141b13b80
namespace f4m_141b13b80 {
// True when the text is null, empty or only spaces, tabs and line breaks.
bool FUN_141b13b80(const char* text)
{
    bool blank = true;
    while (blank)
    {
        if (!text || !*text)
        {
            break;
        }
        char c = *text;
        blank = c == ' ' || c == '\t' || c == '\n' || c == '\r';
        ++text;
    }
    return blank;
}
}   // namespace f4m_141b13b80

// @f4 0x141b13bc0
namespace f4m_141b13bc0 {
// Checks that a string is a plain number: digits, at most one decimal point,
// and an optional leading minus sign.
// src: reasoned name
bool IsValidNumberString(const char* text)
{
    bool valid = true;
    bool seenDot = false;
    bool allowSign = true;

    while (valid) {
        if (text == NULL || *text == '\0')
            break;

        char c = *text;
        if (c == '.') {
            valid = !seenDot;
            seenDot = true;
        } else {
            valid = (c >= '0' && c <= '9') || (allowSign && c == '-');
        }

        ++text;
        allowSign = false;
    }

    return valid;
}
}   // namespace f4m_141b13bc0

// @f4 0x141b13c20
namespace f4m_141b13c20 {
// Removes trailing whitespace from a null-terminated string in place.
char* FUN_141b13c20(char* text)
{
    size_t length = strlen(text);
    while (length >= 1)
    {
        char c = text[length - 1];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r')
            break;
        --length;
    }
    text[length] = 0;
    return text;
}
}   // namespace f4m_141b13c20

// @f4 0x141b13c80
namespace f4m_141b13c80 {
inline bool IsSpace(char c)
{
    switch (c)
    {
    case ' ':
    case '\t':
    case '\n':
    case '\r':
        return true;
    }
    return false;
}

namespace BSStringUtilities
{
    char* Strip(char* apString);
}

// src: PC_PDB_2019 0x141b13c80
char* BSStringUtilities::Strip(char* apString)
{
    size_t len = strlen(apString);
    while (len >= 1 && IsSpace(apString[len - 1]))
        --len;
    apString[len] = 0;
    while (IsSpace(*apString))
        ++apString;
    return apString;
}
}   // namespace f4m_141b13c80

// @f4 0x141b13cf0
namespace f4m_141b13cf0 {
// src: reasoned name; finds inclusive bounds after trimming ASCII whitespace.
bool FindTrimmedStringBounds(const char* text, size_t* first, size_t* last)
{
    bool found = false;
    if (text) {
        size_t length = strlen(text);
        size_t end = 0;
        size_t begin = length;
        for (size_t index = 0; index < length; ++index) {
            switch (text[index]) {
            case '\t':
            case '\n':
            case '\r':
            case ' ':
                break;
            default:
                begin = begin < index ? begin : index;
                end = end > index ? end : index;
                break;
            }
        }
        if (begin <= end && begin < length) {
            *first = begin;
            *last = end;
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_141b13cf0

// @f4 0x141b13d90
namespace f4m_141b13d90 {
void FUN_141b13f70(void* a, void* b, uint64_t value);

// Forwards with the value widened.
void FUN_141b13d90(void* a, void* b, uint32_t value)
{
    FUN_141b13f70(a, b, value);
}
}   // namespace f4m_141b13d90

// @f4 0x141b13da0
namespace f4m_141b13da0 {
void FUN_141b14580(void* heap, void* memory);

// src: modding community (ScrapHeap::Deallocate is FUN_141b14580); frees *pointer from the heap and clears it.
void FUN_141b13da0(void* heap, void** pointer)
{
    FUN_141b14580(heap, *pointer);
    *pointer = 0;
}
}   // namespace f4m_141b13da0

// @f4 0x141b13dd0
namespace f4m_141b13dd0 {
struct TargetStruct
{
    uint8_t unk00[0x48];
    uint64_t min;
    uint64_t max;
};

extern "C" bool FUN_141b13dd0(TargetStruct* self, uint64_t value)
{
    if (value >= self->min && value <= self->max)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141b13dd0

// @f4 0x141b13df0
namespace f4m_141b13df0 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, uint32_t type, uint32_t protect);

// The memory-store interface ScrapHeap derives from (constructor at 0x141b1dfc0).
class IMemoryStore_FUN_141b1dfc0
{
public:
    IMemoryStore_FUN_141b1dfc0() throw();
    virtual void Unknown00();
};

struct ScrapBlock
{
    uint64_t size;          // 0x00
    ScrapBlock* next;       // 0x08
};

// src: RTTI
class ScrapHeap : public IMemoryStore_FUN_141b1dfc0
{
public:
    ScrapHeap(size_t maxSize, size_t minCommit);

    virtual void Unknown00();

    void FUN_141b14870(ScrapBlock* block) throw();

    void* smallBlocks[6];       // 0x08
    void* freeList;             // 0x38
    ScrapBlock* lastBlock;      // 0x40
    char* baseAddress;          // 0x48
    char* endAddress;           // 0x50
    char* commitEnd;            // 0x58
    size_t reserveSize;         // 0x60
    size_t minCommit;           // 0x68
    size_t totalAllocated;      // 0x70
    uint64_t freeBlocks;        // 0x78
    uint64_t activeBlocks;      // 0x80
    uint32_t keepPages;         // 0x88
};

ScrapHeap::ScrapHeap(size_t maxSize, size_t minCommitSize)
    : freeList(0), lastBlock(0), baseAddress(0), endAddress(0), commitEnd(0),
      totalAllocated(0), freeBlocks(0), activeBlocks(0), keepPages(0)
{
    reserveSize = (maxSize + 0xffff) & 0xffffffffffff0000ULL;
    size_t commit = ((minCommitSize > 0x10000 ? minCommitSize : 0x10000) + 0xffff) & 0xffffffffffff0000ULL;
    minCommit = reserveSize < commit ? reserveSize : commit;
    memset(smallBlocks, 0, sizeof(smallBlocks));
    baseAddress = (char*)VirtualAlloc(0, reserveSize, 0x2000, 4);
    if (VirtualAlloc(baseAddress, minCommit, 0x1000, 4))
    {
        lastBlock = (ScrapBlock*)baseAddress;
        commitEnd = baseAddress + minCommit;
        endAddress = baseAddress + maxSize;
        lastBlock->size = minCommit - 0x10;
        lastBlock->next = 0;
        FUN_141b14870(lastBlock);
    }
}
}   // namespace f4m_141b13df0

// @f4 0x141b13f30
namespace f4m_141b13f30 {
extern "C" void* DAT_142e0ae28;
extern "C" void* DAT_142c17408;
extern "C" void FUN_141b1dfe0(void* self);

extern "C" void FUN_141b13f30(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e0ae28;
    void* block = *reinterpret_cast<void**>(p + 0x48);
    reinterpret_cast<void(__stdcall*)(void*, uint32_t, uint32_t)>(DAT_142c17408)(block, 0, 0x8000);
    FUN_141b1dfe0(self);
}
}   // namespace f4m_141b13f30

// @f4 0x141b13f70
namespace f4m_141b13f70 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);

class IMemoryHeap;

// MemoryManager::ProcessMemoryProblem; not yet declared in MemoryManager.h.
unsigned int FUN_141b0eb00(MemoryManager* apManager, IMemoryHeap* apHeap, int aState, bool* apRetry, unsigned __int64 aSize);

// src: PC_PDB_2019 (base of ScrapHeap)
class IMemoryStore {
public:
    virtual ~IMemoryStore();
};

// src: PC_PDB_2019 (ScrapHeap layout, 144 bytes)
class ScrapHeap : public IMemoryStore {
public:
    struct Block {
        static const unsigned __int64 kAllocated = 0x8000000000000000ui64;
        static const unsigned __int64 kInTree = 0x4000000000000000ui64;
        static const unsigned __int64 kSizeMask = 0x3FFFFFFFFFFFFFFFui64;

        unsigned __int64 uiSizeAndFlags;
        Block* pPrevBlock;
    };

    struct FreeBlock : Block {
        FreeBlock* pPrevFree;
        FreeBlock* pNextFree;
    };

    struct FreeTreeNode : FreeBlock {
        FreeTreeNode** ppRoot;
        FreeTreeNode* pLeft;
        FreeTreeNode* pRight;
        uintptr_t uiParentAndColor;
    };

    void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);

private:
    void InsertFreeBlock(FreeBlock* apBlock);
    void RemoveFreeBlock(FreeBlock* apBlock);

    inline Block* GetNextBlock(Block* apBlock) const
    {
        return apBlock == pLastBlock ? 0 : reinterpret_cast<Block*>(reinterpret_cast<char*>(apBlock + 1) + (apBlock->uiSizeAndFlags & Block::kSizeMask));
    }

    FreeBlock* pSmallBlockA[6];
    FreeTreeNode* pFreeList;
    Block* pLastBlock;
    void* pBaseAddress;
    char* pEndAddress;
    char* pCommitEnd;
    unsigned __int64 ReserveSize;
    unsigned __int64 MinCommit;
    unsigned __int64 TotalAllocated;
    unsigned int KeepPagesRequest;
    unsigned int TotalFreeBlocks;
    unsigned int FreeSmallBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int PMPBarrier;
};

namespace {
    struct FreeTreeNodeAccess;

    // src: PC_PDB_2019 0x141b14b50
    inline bool GetCanService(ScrapHeap::FreeBlock* apBlock, unsigned __int64 aSize, unsigned __int64 aAlignment, char*& arpData)
    {
        char* pStart = reinterpret_cast<char*>(static_cast<ScrapHeap::Block*>(apBlock) + 1);
        char* pData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart) + aAlignment - 1) & ~(aAlignment - 1));
        unsigned __int64 uiPadding = pData - pStart;
        if (uiPadding)
            pData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart + sizeof(ScrapHeap::FreeBlock)) + aAlignment - 1) & ~(aAlignment - 1));
        if (pData + aSize <= reinterpret_cast<char*>(static_cast<ScrapHeap::Block*>(apBlock) + 1) + (apBlock->uiSizeAndFlags & ScrapHeap::Block::kSizeMask)) {
            arpData = pData;
            return true;
        }
        return false;
    }
}

// src: PC_PDB_2019 (BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess>)
template <class T, class Key, class Access>
class BSTIntrusiveRBTree {
public:
    struct LeftRight;
    template <class Direction>
    static T* Iterate(T* apNode);
};

typedef BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess> FreeTree;

// src: PC_PDB_2019 0x141b14be0
template <>
template <>
inline ScrapHeap::FreeTreeNode* FreeTree::Iterate<FreeTree::LeftRight>(ScrapHeap::FreeTreeNode* apNode)
{
    ScrapHeap::FreeTreeNode* pNext = 0;
    if (apNode) {
        if (apNode->pRight) {
            pNext = apNode->pRight;
            while (pNext->pLeft)
                pNext = pNext->pLeft;
        } else {
            ScrapHeap::FreeTreeNode* pParent = reinterpret_cast<ScrapHeap::FreeTreeNode*>(apNode->uiParentAndColor & ~uintptr_t(1));
            while (pParent && !pNext) {
                if (pParent->pLeft == apNode) {
                    pNext = pParent;
                } else {
                    apNode = pParent;
                    pParent = reinterpret_cast<ScrapHeap::FreeTreeNode*>(apNode->uiParentAndColor & ~uintptr_t(1));
                }
            }
        }
    }
    return pNext;
}

// src: PC_PDB_2019 0x141b13f70
void* ScrapHeap::Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment)
{
    FreeBlock* pBlock = 0;
    char* pData = 0;
    unsigned int uiProblemState = 0;
    bool bRetry = false;
    unsigned __int64 uiAlign = ((aAlignment > 8 ? aAlignment : 8) + 7) & ~7ui64;
    unsigned __int64 uiSize = ((aSize > 16 ? aSize : 16) + 7) & ~7ui64;

    do {
        if (FreeSmallBlocks) {
            unsigned int uiIndex = static_cast<unsigned int>((uiSize + 7) / 8) - 1;
            for (; uiIndex < 6 && !pBlock; ++uiIndex) {
                FreeBlock* pHead = pSmallBlockA[uiIndex];
                if (pHead) {
                    FreeBlock* pCurrent = pHead;
                    do {
                        if (!(reinterpret_cast<uintptr_t>(static_cast<Block*>(pCurrent) + 1) & (uiAlign - 1))) {
                            pBlock = pCurrent;
                            pData = reinterpret_cast<char*>(static_cast<Block*>(pCurrent) + 1);
                        } else {
                            pCurrent = pCurrent->pNextFree;
                        }
                    } while (!pBlock && pCurrent != pHead);
                }
            }
        }

        if (!pBlock) {
            if (!(pLastBlock->uiSizeAndFlags & Block::kAllocated) &&
                GetCanService(static_cast<FreeBlock*>(pLastBlock), uiSize, uiAlign, pData))
                pBlock = static_cast<FreeBlock*>(pLastBlock);

            if (!pBlock && pFreeList) {
                FreeTreeNode* pNode = pFreeList;
                FreeTreeNode* pBest = 0;
                unsigned __int64 uiBestSize = ~0ui64;
                while (pNode && uiBestSize != uiSize) {
                    unsigned __int64 uiNodeSize = pNode->uiSizeAndFlags & Block::kSizeMask;
                    if (uiSize <= uiNodeSize && uiNodeSize < uiBestSize) {
                        pBest = pNode;
                        uiBestSize = uiNodeSize;
                    }
                    if (uiSize < uiNodeSize)
                        pNode = pNode->pLeft;
                    else if (uiSize > uiNodeSize)
                        pNode = pNode->pRight;
                }
                pNode = pBest;
                while (pNode && !pBlock) {
                    unsigned __int64 uiBestCost = 0xFFFFFFFF;
                    FreeBlock* pCurrent = pNode;
                    do {
                        char* pCandidate;
                        if (GetCanService(pCurrent, uiSize, uiAlign, pCandidate)) {
                            unsigned __int64 uiCost = pCandidate - reinterpret_cast<char*>(static_cast<Block*>(pCurrent) + 1) +
                                                      ((pCurrent->uiSizeAndFlags & Block::kInTree) != 0);
                            if (uiCost < uiBestCost) {
                                pBlock = pCurrent;
                                pData = pCandidate;
                                uiBestCost = uiCost;
                            }
                        }
                        pCurrent = pCurrent->pNextFree;
                    } while (pCurrent != pNode);
                    pNode = FreeTree::Iterate<FreeTree::LeftRight>(pNode);
                }
            }
        }

        if (!pBlock) {
            if (pLastBlock->uiSizeAndFlags & Block::kAllocated) {
                Block* pLast = pLastBlock;
                char* pEnd = reinterpret_cast<char*>(pLast + 1) + (pLast->uiSizeAndFlags & Block::kSizeMask);
                char* pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pEnd + sizeof(Block)) + uiAlign - 1) & ~(uiAlign - 1));
                if (static_cast<unsigned __int64>(pNewData - pEnd) > 0 && static_cast<unsigned __int64>(pNewData - pEnd) < sizeof(FreeBlock) + sizeof(Block))
                    pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pEnd + sizeof(FreeBlock) + sizeof(Block)) + uiAlign - 1) & ~(uiAlign - 1));
                char* pNewEnd = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pNewData + uiSize) + 0xFFFF) & ~0xFFFFui64);
                if (pNewEnd <= pEndAddress && VirtualAlloc(pCommitEnd, pNewEnd - pCommitEnd, 0x1000, 4)) {
                    pBlock = reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(pLastBlock + 1) + (pLastBlock->uiSizeAndFlags & Block::kSizeMask));
                    pBlock->uiSizeAndFlags = pNewEnd - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
                    pBlock->pPrevBlock = pLastBlock;
                    pLastBlock = pBlock;
                    pCommitEnd = pNewEnd;
                    pData = pNewData;
                }
            } else {
                char* pStart = reinterpret_cast<char*>(pLastBlock + 1);
                char* pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart) + uiAlign - 1) & ~(uiAlign - 1));
                if (pNewData != pStart)
                    pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart + sizeof(FreeBlock)) + aAlignment - 1) & ~(aAlignment - 1));
                char* pNewEnd = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pNewData + uiSize) + 0xFFFF) & ~0xFFFFui64);
                if (pNewEnd <= pEndAddress && VirtualAlloc(pCommitEnd, pNewEnd - pCommitEnd, 0x1000, 4)) {
                    pBlock = static_cast<FreeBlock*>(pLastBlock);
                    RemoveFreeBlock(pBlock);
                    pBlock->uiSizeAndFlags = pNewEnd - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
                    pCommitEnd = pNewEnd;
                    pData = pNewData;
                }
            }
        } else {
            RemoveFreeBlock(pBlock);
        }

        if (!pBlock) {
            if (++PMPBarrier == 1) {
                bool bscratch = false;
                uiProblemState = FUN_141b0eb00(&MemoryManager::Instance(), 0, uiProblemState, &bscratch, aSize);
                --PMPBarrier;
                bRetry = true;
            }
        } else {
            bRetry = false;
        }
    } while (bRetry);

    if (pBlock) {
        unsigned __int64 uiBlockSize = pBlock->uiSizeAndFlags & Block::kSizeMask;
        Block* pAllocated = reinterpret_cast<Block*>(pData) - 1;
        if (pAllocated != pBlock) {
            uiBlockSize = reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1) + (pBlock->uiSizeAndFlags & Block::kSizeMask) - pData;
            pAllocated->pPrevBlock = pBlock;
            pAllocated->uiSizeAndFlags = uiBlockSize;
            pBlock->uiSizeAndFlags = reinterpret_cast<char*>(pAllocated) - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
            InsertFreeBlock(pBlock);
            if (pBlock == pLastBlock)
                pLastBlock = pAllocated;
            else
                GetNextBlock(pAllocated)->pPrevBlock = pAllocated;
        }

        if (uiBlockSize - uiSize > sizeof(FreeBlock)) {
            FreeBlock* pRemainder = reinterpret_cast<FreeBlock*>(pData + uiSize);
            pRemainder->uiSizeAndFlags = uiBlockSize - uiSize - sizeof(Block);
            pRemainder->pPrevBlock = pAllocated;
            InsertFreeBlock(pRemainder);
            if (pAllocated == pLastBlock)
                pLastBlock = pRemainder;
            else
                GetNextBlock(pRemainder)->pPrevBlock = pRemainder;
            uiBlockSize = uiSize;
        }

        pAllocated->uiSizeAndFlags = uiBlockSize | Block::kAllocated;
        TotalAllocated += uiBlockSize;
        ++TotalAllocatedBlocks;
    } else {
        pData = 0;
    }
    return pData;
}
}   // namespace f4m_141b13f70
