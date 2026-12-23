// src/f4staging/f4blk_141b70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141b772f0
namespace f4m_141b772f0 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

namespace BSResource
{
    struct ID
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
    };

    namespace Archive2
    {
        class Index
        {
        public:
            struct NameIDAccess
            {
                // src: reasoned name
                static uint32_t GetHash(ID* const& ids, unsigned int index) { return ids[index].unk00; }
            };
        };
    }
}

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x141b772f0
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID*, BSResource::Archive2::Index::NameIDAccess> > IDScatterTable;

template bool IDScatterTable::BaseInsert(unsigned int, BSResource::ID* const&);
}   // namespace f4m_141b772f0

// @f4 0x141b77460
namespace f4m_141b77460 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500_141b77460(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141b77460

// @f4 0x141b774d0
namespace f4m_141b774d0 {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSEventFlag;

struct z_stream_s {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
};

namespace BSResource {

enum ErrorCode {
    kNone = 0,
    kUnsupported = 8
};

class Stream {
public:
    virtual ~Stream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual ErrorCode DoStartRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint32_t aPriority, uint32_t& arTag, uint32_t& arTagVal, BSEventFlag* apEventFlag);

    ErrorCode StartRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint32_t aPriority, uint32_t& arTag, uint32_t& arTagVal, BSEventFlag* apEventFlag) {
        if ((flags & 1) != 0) {
            return kUnsupported;
        }
        return DoStartRead(apBuffer, aBytes, aOffset, aPriority, arTag, arTagVal, apEventFlag);
    }

    uint32_t totalSize;
    uint32_t flags;
};

namespace Archive2 {

class ReaderStream {
public:
    struct StandardContext {
        ErrorCode BeginMultiplexed(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspSource, uint64_t aStartOffset, uint32_t& arPos);

        z_stream_s ZStream;
        void* pInputBufferA[2];
        char* pOutputBuffer;
        char* pCurrentOut;
        BSEventFlag* pEventFlag;
        uint32_t Tags[2];
        uint32_t TagVals[2];
        const uint32_t InputSize;
        const uint32_t OutputSize;
        uint32_t OutputAvail;
        uint32_t RemainIn;
        uint32_t RemainFetch;
        uint32_t WhichFetch;
        uint32_t WhichWait;
        uint32_t OffsetInDecompressed;
    };
};

}
}

// src: PC_PDB_2019 0x141b774d0
BSResource::ErrorCode BSResource::Archive2::ReaderStream::StandardContext::BeginMultiplexed(
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspSource,
    uint64_t aStartOffset,
    uint32_t& arPos) {
    uint32_t toRead = RemainFetch < InputSize ? RemainFetch : InputSize;
    BSResource::Stream* stream = arspSource.pPtr;
    ErrorCode err = stream->StartRead(
        pInputBufferA[WhichFetch],
        toRead,
        aStartOffset + arPos,
        0,
        Tags[WhichFetch],
        TagVals[WhichFetch],
        pEventFlag);
    RemainFetch -= toRead;
    arPos += toRead;
    return err;
}
}   // namespace f4m_141b774d0

// @f4 0x141b77580
namespace f4m_141b77580 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b77580

// @f4 0x141b775b0
namespace f4m_141b775b0 {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b775b0

// @f4 0x141b775e0
namespace f4m_141b775e0 {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b775e0

// @f4 0x141b77610
namespace f4m_141b77610 {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b77610

// @f4 0x141b77640
namespace f4m_141b77640 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSResource_SDirectory2_CursorPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b77640

// @f4 0x141b77670
namespace f4m_141b77670 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_141b77670 {
    uint8_t pad00[0x0e];
    uint16_t flag;
    uint8_t pad10[0x08];
    uint64_t str18;
    uint64_t str20;

    ~Item_141b77670() {
        if (flag == 0) {
            FUN_141b41e60(&str18);
        }
        FUN_141b41e60(&str20);
    }
};

struct Page_141b77670 {
    Item_141b77670 items[32];
    Page_141b77670* next;
};

struct ChunkQueue_141b77670 {
    uint64_t unk00;
    Page_141b77670* head;
    Page_141b77670** tailNext;
    Page_141b77670* tail;
    Page_141b77670* freeList;
    Item_141b77670* headPtr;
    Item_141b77670* curItem;
    uint32_t count;

    void PopFrontPage(Page_141b77670* cur, Page_141b77670* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys conditional queued strings and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_141b77670::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_141b77670();
        Page_141b77670* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_141b77670* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_141b77670

// @f4 0x141b777d0
namespace f4m_141b777d0 {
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

void FUN_141b777d0(Object* object, bool flag)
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
}   // namespace f4m_141b777d0

// @f4 0x141b77850
namespace f4m_141b77850 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_141b7b5e0(uint64_t, uint32_t);

void FUN_141b77850(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0xe);
    if (!(value2 != 0)) {
        const uint64_t callResult1 = FUN_141b41e60(value1 + 0x18);
        const uint64_t callResult2 = FUN_141b41e60(value1 + 0x20);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0x28);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value7 < (value5 + 0x500))) {
            FUN_141b7b5e0(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
            *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
            return;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    const uint64_t callResult1 = FUN_141b41e60(value1 + 0x20);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0x28);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value6 < (value4 + 0x500))) {
        const uint64_t callResult2 = FUN_141b7b5e0(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
    return;
}
}   // namespace f4m_141b77850

// @f4 0x141b778f0
namespace f4m_141b778f0 {
class DispatchInterface141b778f0_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint8_t, uint64_t) = 0;
};

uint64_t FUN_141b778f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    if (!(arg2 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b778f0_29*>(arg1)->Invoke(arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint8_t>(arg4), arg5);
        return callResult1;
    }
    return static_cast<uint64_t>(2);
}
}   // namespace f4m_141b778f0

// @f4 0x141b77930
namespace f4m_141b77930 {
bool FUN_141b78310(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void FUN_141b77d90(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void FUN_141b77930(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!FUN_141b78310(object, source, value, context, count, flags))
        FUN_141b77d90(object, source, value, context, count, flags);
}
}   // namespace f4m_141b77930

// @f4 0x141b779c0
namespace f4m_141b779c0 {
namespace BSResource { namespace Archive2 { namespace Index {
class Entry
{
public:
    const Entry& operator=(const Entry& other);
    char data[40];
};
} } }
typedef BSResource::Archive2::Index::Entry Entry_141b779c0;

struct Page_141b779c0
{
    Entry_141b779c0 entries[102];           // 0x000
    char pad[0xffc - 102 * 40];
    uint32_t pageInfo;                      // 0xffc

    uint32_t Count() const { return pageInfo & 0x7fffffff; }
    bool GetAt(uint32_t index, Entry_141b779c0& out) const
    {
        bool result = index < Count();
        if (result)
        {
            const Entry_141b779c0& src = entries[index];
            out = src;
        }
        return result;
    }
};

struct PageEntry_141b779c0
{
    Page_141b779c0* pPage;
    uint64_t uiPageIndex;
};

struct Cursor_141b779c0
{
    PageEntry_141b779c0 PageA[16];          // 0x000
    uint32_t uiPosA[16];                    // 0x100
    uint32_t uiDepth;                       // 0x140
};

struct Tree_141b779c0
{
    char pad[0x1c];
    uint32_t uiDepth;                       // 0x1c

    bool FUN_141b779c0(const Cursor_141b779c0& arCursor, Entry_141b779c0& arEntry) const;
};

bool Tree_141b779c0::FUN_141b779c0(const Cursor_141b779c0& arCursor, Entry_141b779c0& arEntry) const
{
    if (arCursor.uiDepth == uiDepth)
    {
        uint32_t last = uiDepth - 1;
        Page_141b779c0* page = arCursor.PageA[last].pPage;
        uint32_t index = arCursor.uiPosA[last];
        if (page->GetAt(index, arEntry))
            return true;
    }
    return false;
}
}   // namespace f4m_141b779c0

// @f4 0x141b77a20
namespace f4m_141b77a20 {
namespace BSResource {
class Stream;
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};
namespace Archive2 {
class RegisteredEvent;
struct ClearRegistryEvent;
}
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pointer;
};

enum BSEventNotifyControl : int;
template <class Event> class BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    typedef Entry EntryType;
    struct LeafNode {
        Entry entries[(PageSize - sizeof(uint32_t)) / sizeof(Entry)];
        uint8_t unused[(PageSize - sizeof(uint32_t)) % sizeof(Entry)];
        uint32_t countAndLeafFlag;
    };

    static bool GetAt(const LeafNode* leaf, uint32_t index, Entry& entry) {
        const bool inRange = index < (leaf->countAndLeafFlag & 0x7fffffffu);
        if (inRange) {
            entry = leaf->entries[index];
            return true;
        }
        return inRange;
    }
};

template <class Pager, class Format, unsigned MaxDepth> class BPTree {
public:
    struct PageHandle {
        void* page;
        uintptr_t id;
    };
    struct Cursor {
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;
    };

private:
    Pager* pager;
    PageHandle root;
    uint32_t entryCount;
    uint32_t depth;

public:
    bool CursorGetAt(const Cursor& cursor, typename Format::EntryType& entry) const {
        if (cursor.depth != depth)
            return false;
        const uint32_t level = depth - 1;
        const typename Format::LeafNode* leaf = static_cast<const typename Format::LeafNode*>(cursor.path[level].page);
        return Format::GetAt(leaf, cursor.indices[level], entry);
    }
};
}

namespace BSResource {
namespace Archive2 {
class Index : public BSTEventSink<RegisteredEvent>, public BSTEventSink<ClearRegistryEvent> {
    class Pager;
    class Entry {
        ID id;
        uint8_t dataFileIndex;
        uint8_t dataFlags;
        uint16_t archiveType;
        union {
            struct {
                uint64_t location;
                const char* name;
            } loose;
            struct {
                uint64_t offset;
                uint32_t compressedSize;
                uint32_t uncompressedSize;
            } packed;
        } data;
        BSFixedString name;
    public:
        const Entry& operator=(const Entry& other);
    };
    typedef BSBTreeFile::PGFSEDL<Entry, ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;

    struct DataFileLookup {
        uint8_t allocatorStorage;
        uint32_t* buckets;
        uint32_t capacity;
        uint32_t mask;
        uint32_t freeCount;
        uint32_t lastFree;
    } dataFileLookup;
    BSTSmartPointer<Stream> dataFiles[256];
    uint64_t dataFileSizes[256];
    ID dataFileIDs[256];
    uint32_t dataFileCount;
    Tree tree;

public:
    class CursorWithEntry {
        friend class Index;
        Tree::Cursor cursor;
        Entry entry;
    };
    bool CursorGetAt(CursorWithEntry& cursor) const;
};

// src: PC_PDB_2019 0x141b77a20
bool Index::CursorGetAt(CursorWithEntry& cursor) const {
    return tree.CursorGetAt(cursor.cursor, cursor.entry);
}
}
}
}   // namespace f4m_141b77a20

// @f4 0x141b77a90
namespace f4m_141b77a90 {
struct ResourceId
{
    uint32_t name;
    uint32_t extension;
    uint32_t directory;
};

struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x990;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0xffc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t FUN_141b7a6a0(ResourceNode* node, const ResourceId& id);
bool FUN_141b7b8d0(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[16];
    uint32_t indices[16];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool FUN_141b77a90(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::FUN_141b77a90(ResourcePath& path, const ResourceId& id)
{
    bool found = false;
    uint32_t depth = 0;
    if (path.levels[0].node != root.node)
    {
        path.levels[0].node = root.node;
        path.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = path.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = FUN_141b7a6a0(branch, id);
            ++depth;
            path.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (path.levels[depth].cached != child)
            {
                path.levels[depth].node = child;
                path.levels[depth].cached = child;
            }
        }
        else
        {
            found = FUN_141b7b8d0(node, id, &path.indices[level]);
            ++depth;
        }
    } while (depth < height);

    path.depth = depth;
    return found;
}
}   // namespace f4m_141b77a90

// @f4 0x141b77b90
namespace f4m_141b77b90 {
extern "C" bool FUN_141b77a90(void* self);
extern "C" void FUN_141b77be0(void* self, void* a, void* b, void* c, bool flag);

extern "C" void FUN_141b77b90(void* self, void* a, void* b)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* rbx = p + 0x1C38;
    bool flag = FUN_141b77a90(rbx);
    FUN_141b77be0(rbx, a, b, reinterpret_cast<uint8_t*>(a) + 0x148, flag);
}
}   // namespace f4m_141b77b90

// @f4 0x141b77be0
namespace f4m_141b77be0 {
template<int Value> struct BSIntToType {};

namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& page, unsigned __int64& index);
    unsigned int uiPageSize;
};
}

namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};
struct ID : FileID {
    unsigned int uiDir;
};
namespace Archive2 {
namespace Index {
struct EntryHeader {
    ID NameID;
    unsigned char DataFileIndex;
    unsigned char ChunkCount;
    unsigned short ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    BSFixedString StringName;
    const Entry& operator=(const Entry&);
};
class Pager : public BSBTreeFile::MemoryPager {};
}
}
}

namespace BSBTreeFile {
template<class Entry, class Key, int PageSize>
struct PGFSEDL {
    typedef Entry EntryType;
    typedef Key KeyType;
    struct LeafNode {
        Entry EntryA[PageSize / sizeof(Entry)];
    };
    static bool TryReplaceAt(LeafNode* apNode, const Entry& arEntry,
                             unsigned int auiPos, Entry& arPrevious) {
        arPrevious = apNode->EntryA[auiPos];
        apNode->EntryA[auiPos] = arEntry;
        return true;
    }
    static bool TryInsertAt(LeafNode*, const Entry&, unsigned int);
    static void InsertSplit(LeafNode* __restrict, LeafNode* __restrict,
                            const Entry&, unsigned int, Key&);
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
    typedef typename Policy::LeafNode LeafNode;
    typedef typename Policy::EntryType Entry;
    typedef typename Policy::KeyType Key;
    class PagePtr {
    public:
        LeafNode* pLN;
        PagePtr() : pLN(0) {}
        PagePtr(const PagePtr& rhs) : pLN(rhs.pLN) {}
        operator LeafNode*() const { return pLN; }
    };
public:
    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned int uiPosA[MaxDepth];
        unsigned int uiDepth;
    };
    bool CursorInsertAt(Cursor&, const Entry&, Entry&, bool);
private:
    bool CursorBalancedInsert(Cursor&, LeafNode*, const Entry&, unsigned int,
                              unsigned int, BSIntToType<1>);
    bool NewPage(PagePtr& arResult, unsigned __int64& aruiPageIndex) const {
        void* presult = 0;
        bool success = pFPol->AllocatePage(presult, aruiPageIndex);
        arResult.pLN = static_cast<LeafNode*>(presult);
        return success;
    }
    void NewRoot(const Key&, unsigned __int64);
    Pager* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

typedef BSResource::Archive2::Index::Entry ArchiveEntry;
typedef PGFSEDL<ArchiveEntry, BSResource::ID, 4096> ArchivePolicy;
typedef BPTree<BSResource::Archive2::Index::Pager, ArchivePolicy, 16> ArchiveTree;

// src: PC_PDB_2019 0x141b77be0
template<> bool ArchiveTree::CursorInsertAt(Cursor& arCursor, const ArchiveEntry& arEntry,
                                            ArchiveEntry& arPrevious, bool abKeyFound)
{
    bool inserted = false;
    if (arCursor.uiDepth == uiDepth) {
        const unsigned int level = arCursor.uiDepth - 1;
        const unsigned int index = arCursor.uiPosA[level];
        PagePtr leaf = arCursor.PageA[level].pPage;
        if (abKeyFound) {
            inserted = TryReplaceAt(leaf, arEntry, index, arPrevious);
        } else {
            inserted = TryInsertAt(leaf, arEntry, index);
            if (!inserted) {
                if (level != 0) {
                    inserted = CursorBalancedInsert(arCursor, leaf, arEntry, index, level - 1, BSIntToType<1>());
                } else {
                    Key keysplit;
                    keysplit.uiFile = 0;
                    keysplit.uiExt = 0;
                    keysplit.uiDir = 0;
                    unsigned __int64 uinewPage = 0;
                    PagePtr page;
                    if (NewPage(page, uinewPage)) {
                        InsertSplit(page, leaf, arEntry, index, keysplit);
                        NewRoot(keysplit, uinewPage);
                        inserted = true;
                    }
                }
            }
            if (inserted)
                ++uiActive;
        }
    }
    return inserted;
}
}
}   // namespace f4m_141b77be0

// @f4 0x141b77d60
namespace f4m_141b77d60 {
struct Arg1;

struct Member148_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x148];
	Member148_Arg1 k148;
};

void FUN_141b77be0(unsigned __int64, Arg1*, unsigned __int64, void*, unsigned char);

void FUN_141b77d60(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	FUN_141b77be0(auiArg0 + 0x1c38, apArg1, auiArg2, &apArg1->k148, (unsigned char)((unsigned char)auiArg3));
}
}   // namespace f4m_141b77d60

// @f4 0x141b77d90
namespace f4m_141b77d90 {
namespace BSBTreeFile
{
    // src: PC_PDB_2019 0x141b59dd0
    class MemoryPager
    {
    public:
        bool AllocatePage(void*& page, unsigned __int64& pageIndex);
    };
}

namespace BSResource
{
    // src: reasoned from the three components of an archive resource key.
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;

        ID() : uiFile(0), uiExt(0), uiDir(0) {}
        ID(const ID& rhs) { *this = rhs; }
    };

    namespace Archive2
    {
        namespace Index
        {
            // src: reasoned from the inherited page allocator.
            class Pager : public BSBTreeFile::MemoryPager
            {
            };

            class Entry;

        }
    }
}

namespace BSBTreeFile
{
    // src: reasoned from the order of keys and child pages in an interior node.
    template <class Key, unsigned int PageSize>
    struct PageBasics
    {
        enum { KeyCapacity = (PageSize - 2 * sizeof(unsigned int) - sizeof(unsigned __int64)) /
                             (sizeof(Key) + sizeof(unsigned __int64)) };

        struct InteriorNode
        {
            Key KeyA[KeyCapacity];
            unsigned __int64 ChildPageA[KeyCapacity + 1];
            unsigned int uiPageFlags;
            unsigned int uiCount;
        };

        // src: PC_PDB_2019 0x141b7ba90
        static void ShiftRight(InteriorNode* node, unsigned int pos, unsigned int end)
        {
            unsigned int moveCount = end - pos;
            if (moveCount)
            {
                unsigned int keyBytes = moveCount * sizeof(Key);
                unsigned int childBytes = moveCount * sizeof(unsigned __int64);
                memmove_s(node->KeyA + pos + 1, keyBytes, node->KeyA + pos, keyBytes);
                memmove_s(node->ChildPageA + pos + 2, childBytes, node->ChildPageA + pos + 1,
                          childBytes);
            }
        }

        // src: helper slot wrapper preserving key pointer placement semantics.
        struct KeySlot
        {
            Key* ptr;
        };

        // src: helper child index wrapper preserving root page assignment order.
        struct ChildHandle
        {
            unsigned __int64 v;
        };

        // src: reasoned from the capacity check before insertion.
        static bool TryInsert(InteriorNode* node, const Key& key, unsigned __int64 childPage,
                              unsigned int pos)
        {
            unsigned int count = node->uiCount;
            bool hasRoom = count < KeyCapacity;
            if (hasRoom)
            {
                ShiftRight(node, pos, count);
                KeySlot destination = { node->KeyA + pos };
                if (destination.ptr)
                    new (destination.ptr) Key(key);
                node->ChildPageA[pos + 1] = childPage;
                node->uiCount = count + 1;
            }
            return hasRoom;
        }

        static void InsertSplit(InteriorNode* __restrict newNode, InteriorNode* __restrict node,
                                Key& splitKey, unsigned __int64 childPage, unsigned int pos);
        static bool TryOverflowRight(InteriorNode* __restrict right, InteriorNode* __restrict node,
                                     const Key& key, unsigned __int64 childPage, unsigned int pos,
                                     InteriorNode* __restrict parent, unsigned int parentPos);
        static bool TryOverflowLeft(InteriorNode* __restrict left, InteriorNode* __restrict node,
                                    const Key& key, unsigned __int64 childPage, unsigned int pos,
                                    InteriorNode* __restrict parent, unsigned int parentPos);
    };

    // src: PC_PDB_2019 0x141b78e80
    template <class Entry, class Key, unsigned int PageSize>
    struct PGFSEDL : PageBasics<Key, PageSize>
    {
        typedef Key KeyType;

        enum { PageBytes = PageSize };
        struct LeafNode;

        static void InsertSplit(LeafNode* __restrict newLeaf, LeafNode* __restrict leaf,
                                const Entry& entry, unsigned int pos, Key& splitKey);
    };

    // src: PC_PDB_2019 0x141b77d90
    template <class Pager, class LeafPolicy, unsigned int MaxDepth>
    class BPTree : public LeafPolicy
    {
        typedef PageBasics<typename LeafPolicy::KeyType, LeafPolicy::PageBytes> InteriorPolicy;
        typedef typename InteriorPolicy::InteriorNode InteriorNode;
        typedef typename LeafPolicy::LeafNode LeafNode;
        typedef typename LeafPolicy::KeyType Key;

    public:
        struct PagePtr
        {
            void* pPage;

            InteriorNode* GetInterior() const { return static_cast<InteriorNode*>(pPage); }
        };

        struct Cursor
        {
            struct PageEntry
            {
                PagePtr pPage;
                unsigned __int64 uiPageIndex;
            };

            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };

    private:
        Pager* pFPol;
        PagePtr pRoot;
        unsigned __int64 uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;

        // src: PC_PDB_2019 0x141b79650
        void NewRoot(const Key& key, unsigned __int64 splitPage)
        {
            unsigned __int64 oldRootPage = 0;
            void* newChild = 0;
            if (pFPol->AllocatePage(newChild, oldRootPage))
            {
                memcpy_s(newChild, sizeof(InteriorNode), pRoot.pPage, sizeof(InteriorNode));
                PagePtr root = pRoot;
                typename InteriorPolicy::ChildHandle leftChild = { oldRootPage };
                new (root.GetInterior()->KeyA) Key(key);
                root.GetInterior()->ChildPageA[0] = leftChild.v;
                root.GetInterior()->ChildPageA[1] = splitPage;
                root.GetInterior()->uiCount = 1;
                ++uiDepth;
            }
        }

        bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf,
                                      const BSResource::Archive2::Index::Entry& arEntry,
                                      unsigned int auiLeafPos, unsigned int auiParentIndex);
    };

    typedef PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096> ArchiveLeafPolicy;

    // src: PC_PDB_2019 0x141b77d90
    template <>
    bool BPTree<BSResource::Archive2::Index::Pager, ArchiveLeafPolicy, 16>::CursorInsertSplitNonRoot(
        Cursor& arCursor, LeafNode* apLeaf, const BSResource::Archive2::Index::Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex)
    {
        unsigned __int64 uinewPage = 0;
        void* newLeaf = 0;
        bool success = pFPol->AllocatePage(newLeaf, uinewPage);
        if (success)
        {
            Key keysplit;
            unsigned int splitPending = 1;
            unsigned int levelsRemaining = auiParentIndex + 1;
            unsigned __int64 splitPage = uinewPage;
            ArchiveLeafPolicy::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);
            do
            {
                InteriorNode* parent = arCursor.PageA[auiParentIndex].pPage.GetInterior();
                unsigned int parentPos = arCursor.uiPosA[auiParentIndex];
                if (InteriorPolicy::TryInsert(parent, keysplit, splitPage, parentPos))
                    splitPending = false;
                else
                {
                    if (auiParentIndex)
                    {
                        unsigned int grandparentIndex = auiParentIndex - 1;
                        InteriorNode* grandparent = arCursor.PageA[grandparentIndex].pPage.GetInterior();
                        unsigned int grandparentPos = arCursor.uiPosA[grandparentIndex];
                        if (grandparentPos + 1 <= grandparent->uiCount &&
                            InteriorPolicy::TryOverflowRight(
                                reinterpret_cast<InteriorNode*>(grandparent->ChildPageA[grandparentPos + 1]),
                                parent, keysplit, splitPage, parentPos, grandparent, grandparentPos))
                            splitPending = false;
                        if (splitPending && grandparentPos &&
                            InteriorPolicy::TryOverflowLeft(
                                reinterpret_cast<InteriorNode*>(grandparent->ChildPageA[grandparentPos - 1]),
                                parent, keysplit, splitPage, parentPos, grandparent, grandparentPos))
                            splitPending = false;
                    }

                    if (splitPending)
                    {
                        void* newInterior = 0;
                        if (pFPol->AllocatePage(newInterior, uinewPage))
                        {
                            InteriorPolicy::InsertSplit(static_cast<InteriorNode*>(newInterior), parent, keysplit,
                                                        splitPage, parentPos);
                            splitPage = uinewPage;
                            levelsRemaining = auiParentIndex--;
                        }
                    }
                }

                if (!levelsRemaining)
                {
                    if (splitPending)
                        NewRoot(keysplit, splitPage);
                    return true;
                }
            } while (splitPending);
            return true;
        }
        return false;
    }
}
}   // namespace f4m_141b77d90
