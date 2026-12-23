// src/f4staging/f4blk_141c80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <utility>
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x141c8a040
namespace f4m_141c8a040 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}

namespace BSStaticTriShapeDB
{
    namespace Index
    {
        struct Entry;
        class Pager;
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[204];
            void* ChildA[205];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BSStaticTriShapeDB::Index::Entry& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141c8a040
template <>
bool BSBTreeFile::BPTree<
    BSStaticTriShapeDB::Index::Pager,
    BSBTreeFile::PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>,
    3>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSStaticTriShapeDB::Index::Entry& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace f4m_141c8a040

// @f4 0x141c8a0f0
namespace f4m_141c8a0f0 {
// Record reached through the owner's list head; only the fields this routine touches are named.
struct DeferredEntry {
    uint8_t pad_0000[0x320];
    DeferredEntry* next;
    uint8_t pad_0328[0xa0];
    int32_t state;
};

// Owner object: a counter at +0x4 and the head of an intrusive list at +0x10.
struct DeferredOwner {
    uint8_t pad_0000[4];
    int32_t counter;
    uint8_t pad_0008[8];
    DeferredEntry* head;
};

void FUN_141b137e0(DeferredOwner* owner, DeferredEntry* entry, bool flag);

void FUN_141c8a0f0(DeferredOwner* owner, DeferredEntry* entry, bool flag) {
    if (flag) {
        FUN_141b137e0(owner, entry, flag);
        owner->counter -= 20;
    } else {
        DeferredEntry* previous = owner->head;
        entry->state = 0;
        entry->next = previous;
        owner->head = entry;
    }
}
}   // namespace f4m_141c8a0f0

// @f4 0x141c8a200
namespace f4m_141c8a200 {
void FUN_141c89220(void*, bool);

void FUN_141c8a200(void* apArg1)
{
    FUN_141c89220((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_141c8a200

// @f4 0x141c8a210
namespace f4m_141c8a210 {
// Does nothing (an empty override or callback).
void FUN_141c8a210()
{
}
}   // namespace f4m_141c8a210

// @f4 0x141c8a220
namespace f4m_141c8a220 {
// Does nothing (an empty override or callback).
void FUN_141c8a220()
{
}
}   // namespace f4m_141c8a220

// @f4 0x141c8a230
namespace f4m_141c8a230 {
void FUN_141c85ce0(void* apThis, void* apOut);

void FUN_141c8a230(char* apThis)
{
	char acBuffer[8];
	FUN_141c85ce0(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_141c8a230

// @f4 0x141c8a250
namespace f4m_141c8a250 {
struct UnkTarget_141c8a250
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_141c8a250
{
    UnkTarget_141c8a250* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_141c8a250
{
    unsigned int capacity;  // 0x00
    UnkSlot_141c8a250* heapSlots;     // 0x08

    UnkSlot_141c8a250* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_141c8a250*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_141c8a250
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_141c8a250 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int FUN_141c8a250(UnkSlotList_141c8a250* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_141c8a250* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_141c8a250

// @f4 0x141c8a2f0
namespace f4m_141c8a2f0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void target();
};
struct Obj {
    char m_pad[0x88];
    Base* m_obj;
};

void FUN_141c8a2f0(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_141c8a2f0

// @f4 0x141c8a300
namespace f4m_141c8a300 {
extern "C" void FUN_141c8b7a0(char*, int, unsigned char);
void FUN_141c8a300(char* self, int a) { FUN_141c8b7a0(self + 0x100, a, 1); }
}   // namespace f4m_141c8a300

// @f4 0x141c8a310
namespace f4m_141c8a310 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_141c8c640(void*);

void FUN_141c8a310(Object* apArg1)
{
    FUN_141c8c640(&apArg1->m200);
}
}   // namespace f4m_141c8a310

// @f4 0x141c8a320
namespace f4m_141c8a320 {
void FUN_141c85dc0(void* apThis, int* apValue);

void FUN_141c8a320(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	FUN_141c85dc0(apThis, &iValue);
}
}   // namespace f4m_141c8a320

// @f4 0x141c8a340
namespace f4m_141c8a340 {
int FUN_141c8a340()
{
    return 0;
}
}   // namespace f4m_141c8a340

// @f4 0x141c8a350
namespace f4m_141c8a350 {
namespace BSResource {
enum ErrorCode {
    kNone = 0,
    kInvalid = 8
};

class Stream {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual ErrorCode DoPrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const = 0;

    ErrorCode PrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const {
        if ((uiFlags & 1) != 0) {
            return kInvalid;
        }
        return DoPrefetchAt(aBytes, aOffset, aPriority);
    }

    uint32_t uiRefCount;
    uint32_t uiFlags;
};
}

template <class T>
struct BSTSmartPointer {
    T* pObject;
    T* operator->() const { return pObject; }
};

namespace BSStaticTriShapeDB {
struct CsgPageEntry {
    uint32_t uiSize;
    uint32_t uiOffset;
};

class CsgStream : public BSResource::Stream {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    const unsigned int EntryCount;
    const unsigned int TableSize;
    char* pMemoryRoot;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    BSTSmartPointer<BSResource::Stream> Source;
    CsgPageEntry* pEntries;
    unsigned __int64 CurrentOffset;

private:
    virtual BSResource::ErrorCode DoPrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const;
};

// src: PC_PDB_2019 0x141c8a350
BSResource::ErrorCode CsgStream::DoPrefetchAt(unsigned __int64 aBytes, unsigned __int64 aOffset, unsigned int aPriority) const {
    BSResource::ErrorCode eResult = BSResource::kInvalid;
    uint64_t uiStartPage = aOffset >> 16;
    {
    uint64_t uiEndPage = (aBytes + aOffset) >> 16;
    if (uiStartPage < uiEndPage && uiEndPage < EntryCount) {
        const uint32_t& uiStartOffset = pEntries[uiStartPage].uiOffset;
        const CsgPageEntry& rEnd = pEntries[uiEndPage];
        uint64_t bytes = rEnd.uiOffset - uiStartOffset + rEnd.uiSize;
        eResult = (BSResource::ErrorCode)(Source->PrefetchAt(bytes, uiStartOffset, aPriority));
      }
    }
    return eResult;
}
}
}   // namespace f4m_141c8a350

// @f4 0x141c8a3c0
namespace f4m_141c8a3c0 {
uint64_t FUN_141c8a400(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_141c8a3c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    const uint64_t callResult1 = FUN_141c8a400(arg1, arg2, arg3, value1, arg4);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x98) + value3);
    return callResult1;
}
}   // namespace f4m_141c8a3c0

// @f4 0x141c8a400
namespace f4m_141c8a400 {
struct _RTL_CRITICAL_SECTION_DEBUG;
struct CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

// src: zlib 1.2.7 public interface
typedef unsigned char Bytef;
struct internal_state;
struct z_stream {
    Bytef* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    Bytef* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (*zalloc)(void*, unsigned int, unsigned int);
    void (*zfree)(void*, void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" int inflateInit_(z_stream*, const char*, int);
extern "C" int inflate(z_stream*, int);
extern "C" int inflateReset(z_stream*);
extern "C" int inflateEnd(z_stream*);

typedef void* (*AllocFn)(void*, unsigned int, unsigned int);
typedef void (*FreeFn)(void*, void*);
static __forceinline void InitFieldsA(z_stream* d, AllocFn a, FreeFn f) {
    d->zalloc = a; d->zfree = f; d->opaque = nullptr;
}
static __forceinline void InitFieldsB(z_stream* d, AllocFn a, FreeFn f) {
    d->zalloc = a; d->opaque = nullptr; d->zfree = f;
}
static __forceinline void InitFieldsC(z_stream* d, AllocFn a, FreeFn f) {
    d->opaque = nullptr; d->zfree = f; d->zalloc = a;
}
static __forceinline void SetInputA(z_stream* d, Bytef* data, unsigned int sz) {
    d->next_in = data; d->avail_in = sz;
}
static __forceinline void SetInputB(z_stream* d, Bytef* data, unsigned int sz) {
    d->avail_in = sz; d->next_in = data;
}
static __forceinline void SetInputC(z_stream* d, unsigned int sz, Bytef* data) {
    d->avail_in = sz; d->next_in = data;
}
static __forceinline void SetInputD(z_stream* d, unsigned int sz, Bytef* data) {
    d->next_in = data; d->avail_in = sz;
}

enum { Z_SYNC_FLUSH = 2 };

static inline void SwapScratch(MemoryManager::AutoScrapBuffer& scratch, MemoryManager::AutoScrapBuffer&& temporary)
{
    std::swap(temporary.pPtr, scratch.pPtr);
}

// src: PC_PDB_2019 and modding community
namespace BSResource {
enum ErrorCode { kSuccess = 0, kUnsupported = 8 };

class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual void DoGetInfo();
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t&) const;
    virtual ErrorCode DoWrite(const void*, uint64_t, uint64_t&);
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;

    unsigned int totalSize;
    unsigned int flags;
};

inline ErrorCode DoReadAt(const Stream* stream, void* buffer, uint64_t size, uint64_t offset, uint64_t& read)
{
    if (stream->flags & 1)
        return kUnsupported;
    return stream->DoReadAt(buffer, size, offset, read);
}
}

// src: PC_PDB_2019 and the native critical-section interface
struct BSCriticalSection {
    void Lock() { EnterCriticalSection(&section); }
    void Unlock() { LeaveCriticalSection(&section); }

    CRITICAL_SECTION section;
};

// src: PC_PDB_2019 for the page cache types and methods
namespace BSBTreeFile {
struct PageInfo {
    uint64_t key;          // src: Reasoned from page lookup by key
    PageInfo* previous;    // src: Reasoned from the LRU operations
    PageInfo* next;
};

class PageInfoTable {
public:
    bool AcquireInfo(PageInfo*&, uint64_t, uint64_t&, uint64_t&, uint64_t);
    void ReleaseInfo(PageInfo*&);

    PageInfo** pageTable;  // src: Reasoned from the page-table constructor
    unsigned int capacity;
    unsigned int entryCount;
    PageInfo* leastRecent;
    PageInfo* entries;
    PageInfo* mostRecent;
    PageInfo* freeEntries;
};

template <unsigned int PageShift>
struct PageCache {
    PageInfoTable table;
    char* pages;           // src: Reasoned from the page address calculation
    uint64_t pageCount;

    char* AcquirePage(uint64_t key, uint64_t& cached, uint64_t& dirty, uint64_t pageCount, PageInfo*& info)
    {
        info = nullptr;
        if (table.AcquireInfo(info, key, cached, dirty, pageCount))
            return pages + ((info - table.entries) << PageShift);
        return nullptr;
    }

    void ReleasePage(char* page)
    {
        PageInfo* info = table.entries + (static_cast<uint64_t>(page - pages) >> PageShift);
        table.ReleaseInfo(info);
    }
};
}

// src: PC_PDB_2019 0x141c8a400
namespace BSStaticTriShapeDB {
struct CsgPageEntry {
    unsigned int compressedSize;  // src: Reasoned from the compressed source read
    unsigned int compressedOffset;
};

class CsgStream : public BSResource::Stream {
    virtual BSResource::ErrorCode DoReadAt(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint64_t& arRead) const throw();
    static void* __cdecl zscrapAllocate(void*, unsigned int, unsigned int);
    static void __cdecl zscrapDeallocate(void*, void*);

    mutable BSCriticalSection CacheProt;
    const unsigned int EntryCount;
    const unsigned int TableSize;
    char* pMemoryRoot;
    mutable BSBTreeFile::PageCache<16> PageCache;
    BSResource::Stream* Source;
    CsgPageEntry* pEntries;
    uint64_t CurrentOffset;
};
}

// src: PC_PDB_2019 0x141c8a400
BSResource::ErrorCode BSStaticTriShapeDB::CsgStream::DoReadAt(
    void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint64_t& arRead) const throw()
{
    char* buf = static_cast<char*>(apBuffer);
    MemoryManager::AutoScrapBuffer scratch;
    uint64_t remaining = aBytes;
    z_stream* decoder = nullptr;
    z_stream*& decRef = decoder;
    uint64_t read = 0;
    uint64_t cached = 0;
    uint64_t dirty = 0;
    BSResource::ErrorCode result = BSResource::kSuccess;
    uint64_t pageIndex = aOffset >> 16;
    aOffset = static_cast<uint16_t>(aOffset);

    for (; pageIndex < EntryCount; ++pageIndex) {
        if (!remaining || result != BSResource::kSuccess)
            break;

        const uint64_t pageSize = 1u << 16;
        const uint64_t available = pageSize - aOffset;
        const uint64_t bytesToCopy = remaining < available ? remaining : available;
        BSAutoLock<BSCriticalSection> lock(CacheProt);
        BSBTreeFile::PageInfo* info;
        char* page = PageCache.AcquirePage(pageIndex + 1, cached, dirty, 1, info);

        if (!dirty) {
            uint64_t compressedRead = 0;
            if (!decoder) {
                SwapScratch(scratch, MemoryManager::AutoScrapBuffer(2 * pageSize + sizeof(z_stream), 8));
                decoder = reinterpret_cast<z_stream*>(static_cast<char*>(scratch.pPtr) + 2 * pageSize);
                memset(decoder, 0, sizeof(*decoder));
                InitFieldsA(decoder, zscrapAllocate, zscrapDeallocate);
                inflateInit_(decoder, "1.2.7", sizeof(*decoder));
            }

            result = BSResource::DoReadAt(Source, scratch.pPtr, pEntries[pageIndex].compressedSize,
                                         pEntries[pageIndex].compressedOffset, compressedRead);
            if (result == BSResource::kSuccess) {
                const CsgPageEntry* entries = pEntries;
                decoder->avail_out = static_cast<unsigned int>(pageSize);
                decoder->next_out = reinterpret_cast<Bytef*>(page);
                const unsigned int compressedSize = entries[pageIndex].compressedSize;
                Bytef* compressedData = static_cast<Bytef*>(scratch.pPtr);
                SetInputA(decoder, compressedData, compressedSize);
                inflate(decoder, Z_SYNC_FLUSH);
            }
            inflateReset(decoder);
        }

        memcpy_s(buf, bytesToCopy, page + aOffset, bytesToCopy);
        remaining -= bytesToCopy;
        read += bytesToCopy;
        aOffset = 0;
        buf += bytesToCopy;
        PageCache.ReleasePage(page);
    }

    if (decoder)
        inflateEnd(decoder);
    arRead = read;
    return result;
}
}   // namespace f4m_141c8a400

// @f4 0x141c8a730
namespace f4m_141c8a730 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1438ccfd8;

void FUN_141b6d1c0(void* manager, void* field, uint8_t flag);

void FUN_141c8a730(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    FUN_141b6d1c0(DAT_1438ccfd8, field, object->unknown00f);
}
}   // namespace f4m_141c8a730

// @f4 0x141c8a750
namespace f4m_141c8a750 {
struct StandInStream {
    uint8_t pad0[8];
    uint32_t size;
    uint8_t pad1[0x98 - 0xc];
    int64_t position;
};

// src: reasoned
int32_t FUN_141c8a750(StandInStream* self, int64_t offset, int32_t origin, int64_t* outPosition) {
    int64_t pos = self->position;
    int64_t size = self->size;
    switch (origin) {
    case 0: pos = offset; break;
    case 1: pos += offset; break;
    case 2: pos = size + offset; break;
    }
    if (pos < 0) pos = 0;
    else if (pos >= size) pos = size;
    self->position = pos;
    *outPosition = pos;
    return 0;
}
}   // namespace f4m_141c8a750

// @f4 0x141c8a7b0
namespace f4m_141c8a7b0 {
// src: REASONED clears the output field and returns the constant result.
uint32_t ClearQwordOutputAt0AndReturn8_141c8a7b0(const void*, const void*, const void*, uint64_t* output) {
    output[0] = 0;
    return 0x8;
}
}   // namespace f4m_141c8a7b0

// @f4 0x141c8a8a0
namespace f4m_141c8a8a0 {
void* FUN_141c85be0(void* part, void** object);

// src: reasoned; FUN_141c85be0 on the +0x240600 part with the address of a copy of the object pointer. Name unknown.
void* FUN_141c8a8a0(char* object)
{
    void* self = object;
    return FUN_141c85be0(object + 0x240600, &self);
}
}   // namespace f4m_141c8a8a0

// @f4 0x141c8a8c0
namespace f4m_141c8a8c0 {
extern "C" void FUN_141c85be0(void* target, void** pptr);

struct _141c8a8c0_Inner {
    uint8_t arr[0x240600];
    uint64_t target;
};

struct _141c8a8c0_Obj {
    uint8_t pad00[0x100];
    _141c8a8c0_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_141c8a8c0(_141c8a8c0_Obj* self, bool all) {
    if (all) {
        _141c8a8c0_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x200; ++i) {
            FUN_141c85be0(&p->target, &ptr);
        }
    } else {
        _141c8a8c0_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_141c85be0(&p->target, &ptr);
    }
}
}   // namespace f4m_141c8a8c0

// @f4 0x141c8a940
namespace f4m_141c8a940 {
// Hands the object's +0x100 block, by pointer to a local, to the container the block holds at +0x240600.
// src: reasoned name unknown; kept as the placeholder.

struct Block141c8a940 {
    uint8_t unk00[0x240600];
    uint8_t container[8];
};

struct Owner141c8a940 {
    uint8_t unk00[0x100];
    Block141c8a940 block;
};

void FUN_141c85be0(void* container, Block141c8a940** item);

void FUN_141c8a940(Owner141c8a940* owner)
{
    Block141c8a940* item = &owner->block;
    FUN_141c85be0(item->container, &item);
}
}   // namespace f4m_141c8a940

// @f4 0x141c8a970
namespace f4m_141c8a970 {
void FUN_141c85ce0(void* apThis, void* apOut);

void FUN_141c8a970(char* apThis)
{
	char acBuffer[8];
	FUN_141c85ce0(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_141c8a970

// @f4 0x141c8a990
namespace f4m_141c8a990 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSStaticTriShapeDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141c8a990
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141c8a990

// @f4 0x141c8a9e0
namespace f4m_141c8a9e0 {
bool FUN_141c85fc0(void* object, void* a, void* b);

struct Owner_141c8a9e0 {
    char unk00[0x10];
    void* object;  // 10
};

// src: reasoned; forwards to FUN_141c85fc0 on the +0x10 object with the address of the third argument; false without one. Name unknown.
bool FUN_141c8a9e0(Owner_141c8a9e0* owner, void* a, void* b)
{
    void* copy = b;
    if (owner->object) {
        return FUN_141c85fc0(owner->object, a, &copy);
    }
    return false;
}
}   // namespace f4m_141c8a9e0

// @f4 0x141c8aa10
namespace f4m_141c8aa10 {
struct StreamRecord
{
    uint32_t key[3];
    uint32_t flags;
    void* reference;
    void* source;
    uint32_t start;
    uint32_t length;
};

struct StreamRecordPage
{
    StreamRecord records[102];
    uint32_t pageLink;
    uint32_t pageIndex;
    uint32_t pageFlags;
    uint32_t countAndFlags;
};

StreamRecord* FUN_141c87e60(StreamRecord* destination, const StreamRecord* source);

bool FUN_141c8aa10(const StreamRecordPage* page, uint32_t index, StreamRecord* record)
{
    const uint32_t count = page->countAndFlags & 0x7fffffff;
    const bool found = index < count;
    if (found)
        FUN_141c87e60(record, &page->records[index]);
    return found;
}
}   // namespace f4m_141c8aa10

// @f4 0x141c8aa50
namespace f4m_141c8aa50 {
bool FUN_141c85fc0(void* object, void* a, void* b);

struct Owner_141c8aa50 {
    char unk00[0x8];
    void* object;  // 08
};

// src: reasoned; forwards to FUN_141c85fc0 on the +0x08 object with the address of the third argument; false without one. Name unknown.
bool FUN_141c8aa50(Owner_141c8aa50* owner, void* a, void* b)
{
    void* copy = b;
    if (owner->object) {
        return FUN_141c85fc0(owner->object, a, &copy);
    }
    return false;
}
}   // namespace f4m_141c8aa50

// @f4 0x141c8aa80
namespace f4m_141c8aa80 {
extern char DAT_141c8b150[];

struct Item_141c8aa80;
struct Key_141c8aa80;

struct Table_141c8aa80
{
    char data[8];
};

struct Owner_141c8aa80
{
    char pad0[0x80];
    Table_141c8aa80 table;      // 0x80
};

struct GuardRef_141c8aa80
{
    void** handle;
};

void FUN_141b71700(void** handle) throw();
void FUN_141b715e0(void* handle) throw();

Item_141c8aa80* FUN_141c845a0(Table_141c8aa80* table, Key_141c8aa80* key, const char* name) throw();
Item_141c8aa80* FUN_141c88700(Table_141c8aa80* table, Key_141c8aa80* key) throw();
Item_141c8aa80* FUN_141c84930(Table_141c8aa80* table, Key_141c8aa80* key, GuardRef_141c8aa80* ref) throw();
bool FUN_141b72000(void* handle, Key_141c8aa80* key) throw();

bool FUN_141c8aa80(Owner_141c8aa80* self, Key_141c8aa80* key, Item_141c8aa80** out, bool create)
{
    Item_141c8aa80* item;
    if (create)
    {
        item = FUN_141c845a0(&self->table, key, DAT_141c8b150);
    }
    else
    {
        item = FUN_141c88700(&self->table, key);
        if (!item)
        {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key))
            {
                GuardRef_141c8aa80 ref;
                ref.handle = &handle;
                item = FUN_141c84930(&self->table, key, &ref);
            }
            FUN_141b715e0(handle);
        }
    }
    *out = item;
    return item != 0;
}
}   // namespace f4m_141c8aa80

// @f4 0x141c8abd0
namespace f4m_141c8abd0 {
extern unsigned char DAT_145c0c420[];
extern void* DAT_1438ccfd8;
void* FUN_141c86630(void*);

void FUN_141c8abd0()
{
    if (DAT_1438ccfd8 == 0)
    {
        DAT_1438ccfd8 = FUN_141c86630(DAT_145c0c420);
    }
}
}   // namespace f4m_141c8abd0

// @f4 0x141c8ac00
namespace f4m_141c8ac00 {
extern unsigned char DAT_145e4fc20[];
extern void* DAT_145c0c418;
void* FUN_141c870b0(void*);

void FUN_141c8ac00()
{
    if (DAT_145c0c418 == 0)
    {
        DAT_145c0c418 = FUN_141c870b0(DAT_145e4fc20);
    }
}
}   // namespace f4m_141c8ac00

// @f4 0x141c8ac30
namespace f4m_141c8ac30 {
extern unsigned char DAT_145c0c420[];
extern void* DAT_1438ccfd8;
void* FUN_141c86630(void*);

void FUN_141c8ac30()
{
    if (DAT_1438ccfd8 == 0)
    {
        DAT_1438ccfd8 = FUN_141c86630(DAT_145c0c420);
    }
}
}   // namespace f4m_141c8ac30

// @f4 0x141c8ac60
namespace f4m_141c8ac60 {
extern unsigned char DAT_145e4fc20[];
extern void* DAT_145c0c418;
void* FUN_141c870b0(void*);

void FUN_141c8ac60()
{
    if (DAT_145c0c418 == 0)
    {
        DAT_145c0c418 = FUN_141c870b0(DAT_145e4fc20);
    }
}
}   // namespace f4m_141c8ac60

// @f4 0x141c8ae00
namespace f4m_141c8ae00 {
extern "C" {
extern void* DAT_1438ccfd8;
}

// FUN_141c8ae00: release the global singleton.
void FUN_141c8ae00()
{
    void* obj = DAT_1438ccfd8;
    if (obj) {
        void** vt = *(void***)obj;
        ((void(__fastcall*)(void*, uint32_t))vt[0])(obj, 0);
        DAT_1438ccfd8 = nullptr;
    }
}
}   // namespace f4m_141c8ae00

// @f4 0x141c8ae30
namespace f4m_141c8ae30 {
// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSStaticTriShapeDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSStaticTriShapeDB_DBTraits();
};

extern BSResource_EntryDBBSStaticTriShapeDB_DBTraits* g_1438ccfd8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>>>>
struct BSResource_EntryDBBSStaticTriShapeDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSStaticTriShapeDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1438ccfd8) {
        g_1438ccfd8->~BSResource_EntryDBBSStaticTriShapeDB_DBTraits();
        g_1438ccfd8 = nullptr;
    }
}
}   // namespace f4m_141c8ae30

// @f4 0x141c8aeb0
namespace f4m_141c8aeb0 {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent*));
}
}   // namespace f4m_141c8aeb0

// @f4 0x141c8af60
namespace f4m_141c8af60 {
void FUN_141c8af60(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)



{

  if (argument5 != 0) {

    memcpy_s((void*)(argument1 + (uint64_t)argument2 * 0x28), (size_t)((uint64_t)argument5 * 0x28), (const void*)(argument3 + (argument4 & 0xffffffff) * 0x28), (size_t)((uint64_t)argument5 * 0x28));

    memcpy_s((void*)(argument1 + ((uint64_t)argument2 + 0x65) * 8), (size_t)((uint64_t)argument5 * 8), (const void*)(argument3 + ((argument4 & 0xffffffff) + 0x65) * 8), (size_t)((uint64_t)argument5 * 8));

  }

  return;

}
}   // namespace f4m_141c8af60
