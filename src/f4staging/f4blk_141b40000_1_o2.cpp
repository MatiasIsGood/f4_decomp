// src/f4staging/f4blk_141b40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141b41010
namespace f4m_141b41010 {
struct Byte8_141b41010
{
    uint8_t bytes[8];
};

void FUN_141b41010(Byte8_141b41010* dest, uint64_t value)
{
    uint8_t* source = (uint8_t*)&value;
    dest->bytes[0] = source[0];
    dest->bytes[1] = source[1];
    dest->bytes[2] = source[2];
    dest->bytes[3] = source[3];
    dest->bytes[4] = source[4];
    dest->bytes[5] = source[5];
    dest->bytes[6] = source[6];
    dest->bytes[7] = source[7];
}
}   // namespace f4m_141b41010

// @f4 0x141b41050
namespace f4m_141b41050 {
typedef uint8_t SlotStorage68[0x68];
extern void FUN_141b415d0(SlotStorage68*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy256SlotsInReverse(SlotStorage68* slots) {
    SlotStorage68* end = slots + 256;
    for (int remaining = 255; remaining >= 0; --remaining) {
        FUN_141b415d0(--end);
    }
}
}   // namespace f4m_141b41050

// @f4 0x141b41090
namespace f4m_141b41090 {
extern "C" void FUN_141b415d0(void* a_item);
extern "C" void FUN_141b0f450(void* a_manager, void* a_state);
extern "C" void FUN_141b0f2e0(void* a_manager, void* a_object, int a_flags);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

// Clears the 256 inline sub-objects and, when requested, drops the object's
// handle bookkeeping.  src: FUN_141b41090 (name unresolved)
void* FUN_141b41090(void* a_object, int a_flags)
{
    char* item = (char*)a_object + 0x6800;
    for (int i = 255; i >= 0; --i) {
        item -= 0x68;
        FUN_141b415d0(item);
    }
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, a_object, 0);
    }
    return a_object;
}
}   // namespace f4m_141b41090

// @f4 0x141b41120
namespace f4m_141b41120 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void*, void*);
unsigned int FUN_141b0f230(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

unsigned int FUN_141b41120(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	if (auiArg0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned int r1 = FUN_141b0f230(DAT_1438cc980, auiArg0, auiArg2, (unsigned int)auiArg1, 1);
	return (unsigned int)r1;
	}
	return 0;
}
}   // namespace f4m_141b41120

// @f4 0x141b411a0
namespace f4m_141b411a0 {
extern bool DAT_145b67550;

void FUN_141b3f360();
void FUN_141b40120();

void FUN_141b411a0()
{
    if (!DAT_145b67550) {
        DAT_145b67550 = true;
        FUN_141b3f360();
        FUN_141b40120();
    }
}
}   // namespace f4m_141b411a0

// @f4 0x141b411d0
namespace f4m_141b411d0 {
extern uint8_t DAT_145b67550;

void FUN_141b3f3e0();
void FUN_141b401b0();

void FUN_141b411d0()
{
    if (DAT_145b67550 != 0) {
        DAT_145b67550 = 0;
        FUN_141b401b0();
        FUN_141b3f3e0();
    }
}
}   // namespace f4m_141b411d0

// @f4 0x141b41200
namespace f4m_141b41200 {
extern void* FUN_141b3d9e0(size_t size, uint32_t alignment);

struct IndexedBuffer_141b41200 {
    uint8_t* data;      
    uint8_t unk08;      
    uint8_t count;      
};

void FUN_141b41200(IndexedBuffer_141b41200* self, size_t stride, uint8_t count)
{
    uint8_t* data = (uint8_t*)FUN_141b3d9e0((size_t)count * stride, 8);
    self->unk08 = 0;
    self->count = count;
    self->data = data;

    uint8_t index = 0;
    uint8_t* slot = data;
    while (index != count)
    {
        ++index;
        *slot = index;
        slot += stride;
    }
}
}   // namespace f4m_141b41200

// @f4 0x141b41360
namespace f4m_141b41360 {
extern "C" void* FUN_141b3da40(void* ptr, uint64_t size);

struct Cls_141b41360 {
    uint8_t unk00[0x10];
    void* data;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_141b41360(Cls_141b41360* self, const uint64_t* item)
{
    uint64_t idx = self->size;
    uint64_t next = idx + 1;
    if (next > self->capacity) {
        void* p = FUN_141b3da40(self->data, next << 4);
        self->capacity = next;
        self->data = p;
    }
    uint64_t* dst = static_cast<uint64_t*>(self->data);
    dst[idx * 2] = item[0];
    dst[idx * 2 + 1] = item[1];
    ++self->size;
}
}   // namespace f4m_141b41360

// @f4 0x141b413f0
namespace f4m_141b413f0 {
extern "C" void* FUN_141b3da40(void* ptr, uint64_t size);

struct FUN_141b413f0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" void FUN_141b413f0(FUN_141b413f0_Struct* self, uint64_t count)
{
    if (count > self->unk20) {
        void* result = FUN_141b3da40(self->unk10, count << 4);
        self->unk20 = count;
        self->unk10 = result;
    }
}
}   // namespace f4m_141b413f0

// @f4 0x141b41430
namespace f4m_141b41430 {
void FUN_141b3dc10(void* memory) throw();

struct Page_141b41430
{
    char* memory;                      // 0x00
    uint8_t freeHead;                  // 0x08
    uint8_t freeCount;                 // 0x09

    void Release(char* block, uint64_t blockSize)
    {
        *block = freeHead;
        freeHead = (uint8_t)((uint64_t)(block - memory) / blockSize);
        ++freeCount;
    }
};

class Pool_141b41430
{
public:
    void FUN_141b41430(char* block);

    uint64_t blockSize;                // 0x00
    uint8_t blocksPerPage;             // 0x08
    char pad09[7];
    Page_141b41430* pages;             // 0x10
    uint64_t pageCount;                // 0x18
    char pad20[8];
    Page_141b41430* last;              // 0x28
    Page_141b41430* current;           // 0x30
    Page_141b41430* emptyPage;         // 0x38
};

void Pool_141b41430::FUN_141b41430(char* block)
{
    current->Release(block, blockSize);
    if (current->freeCount == blocksPerPage)
    {
        Page_141b41430* empty = emptyPage;
        if (empty)
        {
            Page_141b41430* back = &pages[pageCount - 1];
            if (back == current)
            {
                current = empty;
            }
            else if (back != empty)
            {
                Page_141b41430 tmp = *empty;
                *empty = *back;
                *back = tmp;
            }
            FUN_141b3dc10(back->memory);
            --pageCount;
            last = current;
        }
        emptyPage = current;
    }
}
}   // namespace f4m_141b41430

// @f4 0x141b414e0
namespace f4m_141b414e0 {
class NiFixedAllocator
{
public:
    struct Chunk
    {
        unsigned char* m_pucData;                   // 0x00
        unsigned char m_ucFirstAvailableBlock;      // 0x08
        unsigned char m_ucBlocksAvailable;          // 0x09

        bool HasBlock(void* p, size_t stChunkLength) const
        {
            unsigned char* pc = static_cast<unsigned char*>(p);
            return (m_pucData <= pc) && (pc < m_pucData + stChunkLength);
        }
    };

    Chunk* VicinityFind(void* p);

    size_t m_stBlockSize;                           // 0x00
    unsigned char m_ucNumBlocks;                    // 0x08
    Chunk* m_pkChunks;                              // 0x10
    size_t m_stNumChunks;                           // 0x18
    size_t m_stMaxNumChunks;                        // 0x20
    Chunk* m_pkAllocChunk;                          // 0x28
    Chunk* m_pkDeallocChunk;                        // 0x30
};

// src: PC_PDB_2019 0x141b414e0
NiFixedAllocator::Chunk* NiFixedAllocator::VicinityFind(void* p)
{
    Chunk* pkLower = m_pkDeallocChunk;
    Chunk* pkUpper = m_pkDeallocChunk + 1;
    Chunk* pkLowerBound = m_pkChunks;
    Chunk* pkUpperBound = m_pkChunks + m_stNumChunks;
    size_t stLength = m_ucNumBlocks * m_stBlockSize;

    if (pkUpper == pkUpperBound)
        pkUpper = 0;

    for (;;)
    {
        if (pkLower)
        {
            if (pkLower->HasBlock(p, stLength))
                return pkLower;
            if (pkLower == pkLowerBound)
            {
                pkLower = 0;
                if (0 == pkUpper)
                    break;
            }
            else
            {
                --pkLower;
            }
        }

        if (pkUpper)
        {
            if (pkUpper->HasBlock(p, stLength))
                return pkUpper;
            if (++pkUpper == pkUpperBound)
            {
                pkUpper = 0;
                if (0 == pkLower)
                    break;
            }
        }
    }

    return 0;
}
}   // namespace f4m_141b414e0

// @f4 0x141b41580
namespace f4m_141b41580 {
extern "C" void* DAT_142c17540;

struct Cls_141b41580 {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09[7];
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

extern "C" Cls_141b41580* FUN_141b41580(Cls_141b41580* self)
{
    self->unk00 = nullptr;
    self->unk08 = 0;
    self->unk10 = nullptr;
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = nullptr;
    reinterpret_cast<void(__stdcall*)(void*)>(DAT_142c17540)(&self->unk38 + 1);
    return self;
}
}   // namespace f4m_141b41580

// @f4 0x141b415d0
namespace f4m_141b415d0 {
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* apCriticalSection);
void FUN_141b3dc10(void* apMemory);
void FUN_141b3dbe0(void* apMemory);

struct NiFixedChunk
{
    void* pData;
    uint64_t uiSize;
};

class NiFixedAllocator
{
public:
    ~NiFixedAllocator();

    char pad0[0x10];
    NiFixedChunk* m_pChunks;
    size_t m_uiNumChunks;
    char pad20[0x20];
    char m_kCriticalSection[0x28];
};

// src: PC_PDB_2019 0x141b415d0
NiFixedAllocator::~NiFixedAllocator()
{
    for (size_t i = 0; i < m_uiNumChunks; ++i)
        FUN_141b3dc10(m_pChunks[i].pData);
    FUN_141b3dbe0(m_pChunks);
    DeleteCriticalSection(m_kCriticalSection);
}
}   // namespace f4m_141b415d0

// @f4 0x141b41690
namespace f4m_141b41690 {
struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount, RecursionCount;
    void *OwningThread, *LockSemaphore;
    size_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

extern void* FUN_141b3da40(void* pvMem, size_t stSizeInBytes);
extern void* FUN_141b3d9e0(size_t stSizeInBytes, size_t stAlignment);

class NiFixedAllocator {
    struct Chunk {
        unsigned char* data;
        unsigned char firstAvailable, blocksAvailable;
        void Init(size_t blockSize, unsigned char blocks) {
            data = static_cast<unsigned char*>(FUN_141b3d9e0(blockSize * blocks, 8));
            firstAvailable = 0;
            blocksAvailable = blocks;
            unsigned char i = 0;
            for (unsigned char* p = data; i != blocks; p += blockSize)
                *p = ++i;
        }
        void* Allocate(size_t blockSize) {
            if (!blocksAvailable)
                return 0;
            unsigned char* result = data + firstAvailable * blockSize;
            firstAvailable = *result;
            --blocksAvailable;
            return result;
        }
    };
    size_t m_stBlockSize;
    unsigned char m_ucNumBlocks;
    Chunk* m_pkChunks;
    size_t m_stNumChunks, m_stMaxNumChunks;
    Chunk *m_pkAllocChunk, *m_pkDeallocChunk, *m_pkEmptyChunk;
    CRITICAL_SECTION m_kCriticalSection;
    void Reserve(size_t count) {
        if (count > m_stMaxNumChunks) {
            m_pkChunks = static_cast<Chunk*>(FUN_141b3da40(m_pkChunks, count * sizeof(Chunk)));
            m_stMaxNumChunks = count;
        }
    }
public:
    void* Allocate();
};

// src: PC_PDB_2019 0x141b41690
void* NiFixedAllocator::Allocate() {
    EnterCriticalSection(&m_kCriticalSection);
    if (m_pkAllocChunk && !m_pkAllocChunk->blocksAvailable)
        m_pkAllocChunk = 0;
    if (m_pkEmptyChunk) {
        m_pkAllocChunk = m_pkEmptyChunk;
        m_pkEmptyChunk = 0;
    }
    if (!m_pkAllocChunk) {
        for (size_t i = 0; i < m_stNumChunks; ++i) {
            if (m_pkChunks[i].blocksAvailable) {
                m_pkAllocChunk = &m_pkChunks[i];
                break;
            }
        }
        if (!m_pkAllocChunk) {
            Reserve(m_stNumChunks + 1);
            Chunk newChunk;
            newChunk.Init(m_stBlockSize, m_ucNumBlocks);
            size_t index = m_stNumChunks;
            Reserve(index + 1);
            m_pkChunks[index] = newChunk;
            ++m_stNumChunks;
            m_pkAllocChunk = &m_pkChunks[m_stNumChunks - 1];
            m_pkDeallocChunk = m_pkChunks;
        }
    }
    void* result = m_pkAllocChunk->Allocate(m_stBlockSize);
    LeaveCriticalSection(&m_kCriticalSection);
    return result;
}
}   // namespace f4m_141b41690

// @f4 0x141b41840
namespace f4m_141b41840 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* FUN_141b414e0(void* self, void* arg);
extern "C" void FUN_141b41430(void* self, void* arg);

struct Cls_141b41840 {
    uint8_t unk00[0x30];
    void* field30;
    uint8_t unk38[0x8];
    uint8_t cs40[0x28];
};

extern "C" void FUN_141b41840(Cls_141b41840* self, void* arg)
{
    EnterCriticalSection(self->cs40);
    self->field30 = FUN_141b414e0(self, arg);
    FUN_141b41430(self, arg);
    LeaveCriticalSection(self->cs40);
}
}   // namespace f4m_141b41840

// @f4 0x141b418a0
namespace f4m_141b418a0 {
extern "C" void* DAT_142c17540;

struct Cls_141b418a0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x68 * 0x100];
};

extern "C" Cls_141b418a0* FUN_141b418a0(Cls_141b418a0* self)
{
    uint8_t* rbx;
    int edi = 0xff;
    rbx = reinterpret_cast<uint8_t*>(self) + 0x10;
    do {
        *reinterpret_cast<void**>(rbx - 0x10) = nullptr;
        *(rbx - 8) = 0;
        *reinterpret_cast<void**>(rbx) = nullptr;
        *reinterpret_cast<void**>(rbx + 8) = nullptr;
        *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
        *reinterpret_cast<void**>(rbx + 0x18) = nullptr;
        *reinterpret_cast<void**>(rbx + 0x20) = nullptr;
        *reinterpret_cast<void**>(rbx + 0x28) = nullptr;
        reinterpret_cast<void(__stdcall*)(void*)>(DAT_142c17540)(rbx + 0x30);
        --edi;
        rbx += 0x68;
    } while (edi >= 0);

    uint64_t r8 = 1;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x20;
    do {
        *reinterpret_cast<void**>(rcx - 8) = nullptr;
        uint64_t rax = 0x6400ULL / r8;
        *reinterpret_cast<void**>(rcx) = nullptr;
        *reinterpret_cast<void**>(rcx - 0x10) = nullptr;
        *reinterpret_cast<void**>(rcx + 8) = nullptr;
        *reinterpret_cast<uint64_t*>(rcx - 0x20) = r8;
        if (rax > 0xff) {
            rax = 0xff;
        } else if (rax == 0) {
            rax = r8 * 8;
        }
        ++r8;
        *(rcx - 0x18) = static_cast<uint8_t>(rax);
        rcx += 0x68;
    } while (r8 <= 0x100);

    return self;
}
}   // namespace f4m_141b418a0

// @f4 0x141b41980
namespace f4m_141b41980 {
void FUN_141b41690(unsigned __int64, unsigned __int64);

void FUN_141b41980(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141b41690((auiArg0 + 0xffffffffffffff98) + (auiArg1 * 0x68), auiArg1 * 0x68);
}
}   // namespace f4m_141b41980

// @f4 0x141b419a0
namespace f4m_141b419a0 {
// FUN_141b419a0: 90 bytes.
// Real name (PC_PDB_2019): NiSmallObjectAllocator::Deallocate
// Declaration: void NiSmallObjectAllocator::Deallocate(void* p, unsigned __int64 stNumBytes)
// Decorated: ?Deallocate@NiSmallObjectAllocator@@QEAAXPEAX_K@Z
// Original source file: Gamebryo/CoreLibs/NiSystem/NiSmallObjectAllocator.cpp
// Tag it: // src: PC_PDB_2019 0x141b419a0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141b419a0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x141b419a0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

class NiFixedAllocator
{
public:
    struct Chunk;

    void Deallocate(void* p)
    {
        m_pkDeallocChunk = VicinityFind(p);
        DoDeallocate(p);
    }

private:
    Chunk* VicinityFind(void* p);
    void DoDeallocate(void* p);

public:
    char m_kChunks[0x30];
    Chunk* m_pkDeallocChunk;      // 0x30
    char m_pad38[0x8];
    char m_kCriticalSection[0x28]; // 0x40
};

class NiSmallObjectAllocator
{
public:
    void Deallocate(void* p, unsigned __int64 stNumBytes);

    NiFixedAllocator m_kPool[256];
};

void NiSmallObjectAllocator::Deallocate(void* p, unsigned __int64 stNumBytes)
{
    NiFixedAllocator& kAlloc = m_kPool[stNumBytes - 1];
    EnterCriticalSection(&kAlloc.m_kCriticalSection);
    kAlloc.Deallocate(p);
    LeaveCriticalSection(&kAlloc.m_kCriticalSection);
}
}   // namespace f4m_141b419a0

// @f4 0x141b41a60
namespace f4m_141b41a60 {
// Does nothing (an empty override or callback).
void FUN_141b41a60()
{
}
}   // namespace f4m_141b41a60

// @f4 0x141b41a70
namespace f4m_141b41a70 {
// The destructor of BSStringPool::IterationCallback: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSStringPool {
// src: RTTI
class IterationCallback {
public:
    virtual ~IterationCallback();
};
}

BSStringPool::IterationCallback::~IterationCallback()
{
}
}   // namespace f4m_141b41a70

// @f4 0x141b41a90
namespace f4m_141b41a90 {
// Walks every string in the pool, bucket by bucket under each bucket's shared lock, handing each entry's text to the
// callback (wide strings to the first slot, narrow ones to the second).

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace BSStringPool
{
    class IterationCallback
    {
    public:
        virtual void VisitWide_(uint16_t ausBucket, void* apString) = 0;
        virtual void Visit_(uint16_t ausBucket, void* apString) = 0;
    };

    struct BucketLock_
    {
        long iState;
        uint32_t uiUnk04;
        uint64_t uiUnk08;
    };

    struct Entry
    {
        enum
        {
            FLAG_EXTERNAL_SHIFT = 14,
            FLAG_WIDE_SHIFT = 15
        };

        Entry* pNext;
        volatile uint32_t uiFlags;   // 0x08
        uint32_t uiUnk0C;
        Entry* pProxy;               // 0x10
        uint8_t ucData;              // 0x18
    };

    struct BucketTable_
    {
        Entry* pBuckets[0x10000];
        BucketLock_ Locks[0x80];
    };

    void Iterate(IterationCallback& aCallback);
}

BSStringPool::BucketTable_* FUN_141b42ef0();             // `anonymous namespace'::GetBucketTable
void* FUN_141b45330(BSStringPool::Entry* apEntry);       // BSStringPool::Entry::GetStringW (narrow)
void* FUN_141b45350(BSStringPool::Entry* apEntry);       // BSStringPool::Entry::GetStringW (wide)

// src: PC_PDB_2019 0x141b41a90
void BSStringPool::Iterate(BSStringPool::IterationCallback& aCallback)
{
    BucketTable_* pTable = FUN_141b42ef0();
    Entry** ppBucket = pTable->pBuckets;

    for (uint32_t i = 0; i < 0x10000; ++i, ++ppBucket)
    {
        uint16_t usBucket = static_cast<uint16_t>(i);
        uint32_t uiSpinCount = 0;
        BucketLock_* pLock = &pTable->Locks[usBucket & 0x7f];

        // Take the bucket's lock shared: bump the reader count while no writer holds the top bit.
        long iObserved = pLock->iState;
        long iExpected = iObserved & 0x7fffffffL;
        long iResult = _InterlockedCompareExchange(&pLock->iState, iExpected + 1, iExpected);
        if (iResult != iExpected)
        {
            for (;;)
            {
                if (iResult < 0)
                {
                    unsigned long uiMilliseconds;
                    if (uiSpinCount < 10000)
                    {
                        ++uiSpinCount;
                        uiMilliseconds = 0;
                    }
                    else
                    {
                        uiMilliseconds = 1;
                    }
                    Sleep(uiMilliseconds);
                    iResult = pLock->iState;
                }
                iExpected = iResult & 0x7fffffffL;
                iResult = _InterlockedCompareExchange(&pLock->iState, iExpected + 1, iExpected);
                if (iResult != iExpected)
                    continue;
                break;
            }
        }

        for (Entry* pEntry = *ppBucket; pEntry; pEntry = pEntry->pNext)
        {
            void* pString;
            if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_WIDE_SHIFT) & 1)
            {
                if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_EXTERNAL_SHIFT) & 1)
                    pString = FUN_141b45350(pEntry->pProxy);
                else
                    pString = &pEntry->ucData;
                aCallback.VisitWide_(usBucket, pString);
            }
            else
            {
                if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_EXTERNAL_SHIFT) & 1)
                    pString = FUN_141b45330(pEntry->pProxy);
                else
                    pString = &pEntry->ucData;
                aCallback.Visit_(usBucket, pString);
            }
        }

        _InterlockedDecrement(&pLock->iState);
    }
}
}   // namespace f4m_141b41a90

// @f4 0x141b41be0
namespace f4m_141b41be0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
uint64_t FUN_141b42ef0();
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_141b41be0(void)

{
  char *destination1;
  uint64_t *value2;
  uint64_t *value3;
  uint64_t *destination4;
  int64_t value5;
  
  destination4 = (uint64_t *)FUN_141b42ef0();
  destination1 = (char *)(destination4 + 0x10100);
  if (*destination1 != '\0') {
    value5 = 0x10000;
    do {
      value3 = (uint64_t *)*destination4;
      while (value3 != (uint64_t *)0x0) {
        value2 = (uint64_t *)*value3;
        if (DAT_1438cce00 != 2) {
          FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
        }
        FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value3),(uint64_t)(0));
        value3 = value2;
      }
      *destination4 = 0;
      destination4 = destination4 + 1;
      value5 = value5 + -1;
    } while (value5 != 0);
    *destination1 = '\0';
  }
  return;
}
}   // namespace f4m_141b41be0

// @f4 0x141b41ca0
namespace f4m_141b41ca0 {
struct RefCountedNode_141b41ca0 {
    uint64_t unk00;                  
    uint32_t refCount;               
    uint32_t unk0c;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
};

extern RefCountedNode_141b41ca0* DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint8_t DAT_142b57d10;

void FUN_141b43db0(RefCountedNode_141b41ca0** global, void* data, int zero);
void FUN_142936bcc(void* data);

RefCountedNode_141b41ca0** FUN_141b41ca0(RefCountedNode_141b41ca0** handle)
{
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4170 = 0;
        DAT_1458d4178 = flags | 1;
        FUN_141b43db0(&DAT_1458d4170, reinterpret_cast<uint8_t*>(&DAT_142c4bb83), 0);
        FUN_142936bcc(&DAT_142b57d10);
    }

    RefCountedNode_141b41ca0* singleton = DAT_1458d4170;
    if (singleton != 0) {
        uint32_t observed = singleton->refCount;
        uint32_t expected;
        do {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&singleton->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *handle = singleton;
    return handle;
}
}   // namespace f4m_141b41ca0

// @f4 0x141b41d40
namespace f4m_141b41d40 {
namespace BSStringPool {
struct Entry;
}

void FUN_141b43db0(BSStringPool::Entry*& result, const char* string, bool unk);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString(const char* string);

    BSStringPool::Entry* data;
};

// Looks the text up in the string pool (empty for a null pointer).  src: modding community (F4SE 0.6.23, Ref::ctor)
BSFixedString::BSFixedString(const char* string)
    : data(0)
{
    if (string) {
        FUN_141b43db0(data, string, false);
    }
}
}   // namespace f4m_141b41d40

// @f4 0x141b41d70
namespace f4m_141b41d70 {
struct Object_141b41d70 {
    uint64_t unk00;
    long refCountAndFlags;
};

struct RefPtr_141b41d70 {
    Object_141b41d70* object;
};

RefPtr_141b41d70* FUN_141b41d70(RefPtr_141b41d70* self, Object_141b41d70** source)
{
    Object_141b41d70* incoming = *source;

    if (incoming != 0) {
        long current = incoming->refCountAndFlags;
        long expected;
        long incremented;
        do {
            expected = current;
            if ((unsigned int)(expected & 0x3fff) >= 0x3fffu) {
                break;
            }

            incremented = expected + 1;
            current = _InterlockedCompareExchange(&incoming->refCountAndFlags, incremented, expected);
        } while (current != expected);
    }

    self->object = incoming;
    return self;
}
}   // namespace f4m_141b41d70

// @f4 0x141b41dc0
namespace f4m_141b41dc0 {
struct ChainedEntry_141b45330;
char* ChainedEntry_GetData_141b45330(ChainedEntry_141b45330* entry);

namespace BSStringPool {
class Entry {
public:
    uint8_t pad0[8];
    uint32_t flags;                     // 0x08
    uint32_t pad1;
    ChainedEntry_141b45330* chained;    // 0x10
    char data[1];                       // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }

    const char* GetData()
    {
        if (IsChained())
            return ChainedEntry_GetData_141b45330(chained);
        return data;
    }

    static void Release(Entry*& arEntry);
};
}

class BSFixedStringCS {
public:
    const char* c_str() const { return pData ? pData->GetData() : 0; }

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedStringCS& aRhs);

    BSStringPool::Entry* pData;
};

void FUN_141b43db0(BSFixedString* result, const char* str, bool abCS);

// src: PC_PDB_2019 0x141b41dc0
BSFixedString::BSFixedString(const BSFixedStringCS& aRhs)
{
    pData = 0;
    const char* str = aRhs.c_str();
    BSStringPool::Entry* old = pData;
    if (str)
        FUN_141b43db0(this, str, false);
    else
        pData = 0;
    BSStringPool::Entry::Release(old);
}
}   // namespace f4m_141b41dc0

// @f4 0x141b41e40
namespace f4m_141b41e40 {
void* FUN_141b41e40(void* rcx, void* rdx)
{
    void* temp = *static_cast<void**>(rdx);
    *static_cast<void**>(rcx) = temp;
    *static_cast<void**>(rdx) = nullptr;
    return rcx;
}
}   // namespace f4m_141b41e40

// @f4 0x141b41e60
namespace f4m_141b41e60 {
void FUN_141b42fd0();

void FUN_141b41e60(void)
{
    FUN_141b42fd0();
    return;
}
}   // namespace f4m_141b41e60

// @f4 0x141b41e70
namespace f4m_141b41e70 {
namespace BSStringPool {
struct Entry;
}

void FUN_141b43db0(BSStringPool::Entry*& result, const char* string, bool unk);
void FUN_141b42fd0(BSStringPool::Entry** entry);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    BSStringPool::Entry* data;
};

// Points the string at the pooled copy of the text (empty for a null pointer), then releases the old entry.  src: modding community (F4SE 0.6.23, Ref::Set)
BSFixedString& BSFixedString::operator=(const char* string)
{
    BSStringPool::Entry* old = data;
    if (string) {
        FUN_141b43db0(data, string, false);
    } else {
        data = 0;
    }
    FUN_141b42fd0(&old);
    return *this;
}
}   // namespace f4m_141b41e70

// @f4 0x141b41ed0
namespace f4m_141b41ed0 {
struct RefCountedNode_141b41ed0 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void FUN_141b42fd0(RefCountedNode_141b41ed0** slot);

RefCountedNode_141b41ed0** FUN_141b41ed0(RefCountedNode_141b41ed0** handle, RefCountedNode_141b41ed0** source)
{
    RefCountedNode_141b41ed0* incoming = *source;
    RefCountedNode_141b41ed0* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode_141b41ed0* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        FUN_141b42fd0(&oldValue);
    }

    return handle;
}
}   // namespace f4m_141b41ed0

// @f4 0x141b41f40
namespace f4m_141b41f40 {
struct ChainedEntry_141b45330;

char* ChainedEntry_GetData_141b45330(ChainedEntry_141b45330* a_entry);

struct PoolEntry
{
	bool IsShallow() const { return ((flags >> 14) & 1) != 0; }

	const char* GetData()
	{
		return IsShallow() ? ChainedEntry_GetData_141b45330(chained) : reinterpret_cast<const char*>(this + 1);
	}

	PoolEntry*              next;     // 00
	uint32_t                flags;    // 08
	uint32_t                length;   // 0C
	ChainedEntry_141b45330* chained;  // 10
};

void FUN_141b42fd0(PoolEntry** a_entry);  // release entry

class FixedString
{
public:
	void FUN_141b43db0(const char* a_string, bool a_caseSensitive);  // set from string
	FixedString& FUN_141b41f40(const FixedString& a_rhs);

	const char* c_str() const { return data ? data->GetData() : 0; }

	PoolEntry* data;  // 00
};

FixedString& FixedString::FUN_141b41f40(const FixedString& a_rhs)
{
	const char* string = a_rhs.c_str();
	PoolEntry* old = data;
	if (string)
		FUN_141b43db0(string, false);
	else
		data = 0;
	FUN_141b42fd0(&old);
	return *this;
}
}   // namespace f4m_141b41f40

// @f4 0x141b41fc0
namespace f4m_141b41fc0 {
extern "C" void* FUN_141b41fc0(void* dest, void* src)
{
    void* src_val = *static_cast<void**>(src);
    void* dest_val = *static_cast<void**>(dest);

    if (src_val != dest_val)
    {
        *static_cast<void**>(dest) = src_val;
        *static_cast<void**>(src) = dest_val;
    }

    return dest;
}
}   // namespace f4m_141b41fc0

// @f4 0x141b41fe0
namespace f4m_141b41fe0 {
uint64_t FUN_141b45330(uint64_t);

uint64_t FUN_141b41fe0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint32_t value81 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
        if (!((static_cast<uint8_t>((value81 >> 14)) & 1) == 0)) {
            const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
            return FUN_141b45330(value181);
        } else {
            return value1 + 0x18;
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_141b41fe0
