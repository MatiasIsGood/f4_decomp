// src/f4staging/f4blk_141b70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x141b780c0
namespace f4m_141b780c0 {
namespace BSResource {
struct FileID {
    unsigned uiFile;
    unsigned uiExt;
};
struct ID : FileID {
    unsigned uiDir;
};
namespace Archive2 {
class Index {
public:
    class Pager;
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
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize> struct PageBasics {
    struct InteriorNode {
        enum { keyCapacity = (PageSize - sizeof(unsigned) - sizeof(uint64_t)) / (sizeof(Key) + sizeof(uint64_t)) };
        Key KeyA[keyCapacity];
        uint64_t uiPageIndexA[keyCapacity + 1];
    };

    static const unsigned* QFlagsAddr(const void* apPage)
    {
        return static_cast<const unsigned*>(apPage) + PageSize / sizeof(unsigned) - 1;
    }

    static unsigned QActiveCount(const InteriorNode* apNode)
    {
        return *QFlagsAddr(apNode);
    }

    static const InteriorNode* QInteriorNode(const void* apPage)
    {
        return *QFlagsAddr(apPage) & 0x80000000u ? 0 : static_cast<const InteriorNode*>(apPage);
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    struct LeafNode {
        Entry EntryA[(PageSize - sizeof(unsigned)) / sizeof(Entry)];
    };

    static unsigned QActiveCount(const LeafNode* apNode)
    {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static bool GetAt(LeafNode* apNode, unsigned auiPos, Entry& arEntry)
    {
        bool found = auiPos < QActiveCount(apNode);
        if (found)
            arEntry = apNode->EntryA[auiPos];
        return found;
    }
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
        operator typename Policy::LeafNode*() const { return pLN; }
        operator typename Policy::InteriorNode*() const { return pIN; }
    };
    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };
    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;

    bool GetPage(PagePtr& arResult, uint64_t auiPageIndex) const
    {
        arResult.pV = reinterpret_cast<void*>(auiPageIndex);
        return true;
    }

    bool CursorGetAt(const Cursor& arCursor, BSResource::Archive2::Index::Entry& arEntry) const
    {
        return arCursor.uiDepth == uiDepth && GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);
    }

    bool CursorNext(Cursor& arCursor, BSResource::Archive2::Index::Entry& arEntry) const;
};

typedef BSResource::Archive2::Index Index;
typedef PGFSEDL<Index::Entry, BSResource::ID, 4096> ArchivePage;

template<>
// src: PC_PDB_2019 0x141b780c0
bool BPTree<Index::Pager, ArchivePage, 16>::CursorNext(Cursor& arCursor, Index::Entry& arEntry) const
{
    bool found = GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);
    if (found) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
    } else if (uiDepth > 1) {
        unsigned level = arCursor.uiDepth - 2;
        bool atRootEnd = false;
        do {
            unsigned pos = arCursor.uiPosA[level] + 1;
            const PagePtr& page = arCursor.PageA[level].pPage;
            if (pos <= PageBasics<BSResource::ID, 4096>::QActiveCount(page)) {
                const InteriorNode* node = QInteriorNode(page.pV);
                do {
                    arCursor.uiPosA[level] = pos;
                    const uint64_t& child = node->uiPageIndexA[pos];
                    ++level;
                    PagePtr childPage;
                    GetPage(childPage, child);
                    arCursor.PageA[level].pPage = childPage;
                    arCursor.PageA[level].uiPageIndex = child;
                    node = QInteriorNode(childPage.pV);
                    pos = 0;
                } while (node);
                arCursor.uiPosA[level] = 0;
                found = CursorGetAt(arCursor, arEntry);
                ++arCursor.uiPosA[level];
            } else if (level) {
                --level;
            } else {
                atRootEnd = true;
            }
        } while (!found && !atRootEnd);
    }
    return found;
}
}
}   // namespace f4m_141b780c0

// @f4 0x141b78310
namespace f4m_141b78310 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };

    namespace Archive2
    {
        namespace Index
        {
            class Pager;
            class Entry;
        }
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
            const BSResource::Archive2::Index::Entry& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141b78310
template <>
bool BSBTreeFile::BPTree<
    BSResource::Archive2::Index::Pager,
    BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>,
    16>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSResource::Archive2::Index::Entry& arEntry,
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
}   // namespace f4m_141b78310

// @f4 0x141b78430
namespace f4m_141b78430 {
// The node the new object is built against.  src: reasoned name
struct Node {
    char pad00[0x10];
};

// The object the new instance is attached to.  src: reasoned name
struct Target {
    char pad00[0x08];
};

// A stored copy of the per-thread allocation context word.  src: reasoned name
struct ContextWord {
    int32_t value;
};

extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

// Per-thread allocation context word at .tls 0x146a8c000 + 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

extern "C" void FUN_141b0f450(void* memoryManager, int32_t* state);
extern "C" void* FUN_141b73f60(void* memory, Node* self);
extern "C" void FUN_141af8f30(Target* target, void* object);

// Allocates a 0x38-byte object for the node and attaches it to the target,
// bracketing the allocation with the per-thread allocation context word.
// src: reasoned name
void FUN_141b78430(Node* self, Target* target)
{
    ContextWord saved;
    saved.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 9;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* object = ((MemoryManager*)DAT_1438cc980)->Allocate(0x38, 0, false);
    if (object != NULL)
        object = FUN_141b73f60(object, self);

    FUN_141af8f30(target, object);

    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_141b78430

// @f4 0x141b784e0
namespace f4m_141b784e0 {
// An asynchronous resource stream: flags at 0xc (updated atomically), slot 1 opens, slot 2 closes.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class AsyncStream {
public:
    virtual ~AsyncStream();
    virtual uint32_t DoOpen();
    virtual void DoClose();

    uint32_t totalSize;
    volatile long flags;
};

// An asynchronous stream over a file inside an archive: the archive's stream at 0x18.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public AsyncStream {
public:
    uint32_t DoOpen();
    void DoClose();

    uint64_t unk10;
    AsyncStream* source;
};

// Closes the archive's stream: clears its state bits 1-3, then closes it.  src: modding community (CommonLibF4 + Address Library)
void AsyncReaderStream::DoClose()
{
    AsyncStream* stream = source;
    long old;
    do {
        old = stream->flags;
    } while (_InterlockedCompareExchange(&stream->flags, old & ~0xE, old) != old);
    stream->DoClose();
}
}   // namespace f4m_141b784e0

// @f4 0x141b78510
namespace f4m_141b78510 {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;
class AsyncStream;

// DoCreateAsync is unsupported for this stream or location.
ErrorCode FUN_141b78510(const Stream*, BSTSmartPointer<AsyncStream>&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78510

// @f4 0x141b78520
namespace f4m_141b78520 {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;
class ICacheDriveOp;

// DoCreateOp is unsupported for this stream or location.
ErrorCode FUN_141b78520(const Stream*, BSTSmartPointer<ICacheDriveOp>&, const char*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78520

// @f4 0x141b78530
namespace f4m_141b78530 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Info;
class StreamBase;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoGetInfo(StreamBase*, Info&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78530

// @f4 0x141b78540
namespace f4m_141b78540 {
namespace BSResource {
    class Stream;
}

// src: RTTI (slot 19 of BSResource::Stream's vtable, shared with 4 other vtables); the function's name is not known. It returns false.
bool FUN_141b78540(BSResource::Stream* object)
{
    return false;
}
}   // namespace f4m_141b78540

// @f4 0x141b78550
namespace f4m_141b78550 {
// Returns the constant.
uint64_t FUN_141b78550()
{
    return 0xffffffff00000000ULL;
}
}   // namespace f4m_141b78550

// @f4 0x141b78560
namespace f4m_141b78560 {
extern "C" void* FUN_141b41d40(void* self, uint32_t value);
extern "C" void FUN_141b41fc0(void* self, void* ptr);
extern "C" void FUN_141b41e60(void* self);

extern "C" bool FUN_141b78560(void* self, void* arg)
{
    void* local;
    void* result = FUN_141b41d40(&local, 0);
    FUN_141b41fc0(arg, result);
    FUN_141b41e60(&local);
    return false;
}
}   // namespace f4m_141b78560

// @f4 0x141b785a0
namespace f4m_141b785a0 {
// An asynchronous resource stream: flags at 0xc (updated atomically), slot 1 opens, slot 2 closes.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class AsyncStream {
public:
    virtual ~AsyncStream();
    virtual uint32_t DoOpen();
    virtual void DoClose();

    uint32_t totalSize;
    volatile long flags;
};

// An asynchronous stream over a file inside an archive: the archive's stream at 0x18.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public AsyncStream {
public:
    uint32_t DoOpen();
    void DoClose();

    uint64_t unk10;
    AsyncStream* source;
};

// Opens the archive's stream: sets its state bit 3, then opens it.  src: modding community (CommonLibF4 + Address Library)
uint32_t AsyncReaderStream::DoOpen()
{
    AsyncStream* stream = source;
    long old;
    do {
        old = stream->flags;
    } while (_InterlockedCompareExchange(&stream->flags, old | 8, old) != old);
    return stream->DoOpen();
}
}   // namespace f4m_141b785a0

// @f4 0x141b785d0
namespace f4m_141b785d0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAll(const Stream*, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b785d0

// @f4 0x141b785e0
namespace f4m_141b785e0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class AsyncStream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAt(const AsyncStream*, uint64_t, uint64_t, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b785e0

// @f4 0x141b785f0
namespace f4m_141b785f0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAt(const Stream*, uint64_t, uint64_t, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b785f0

// @f4 0x141b78600
namespace f4m_141b78600 {
namespace BSResource {
    class Stream;
}

// src: RTTI (slot 17 of BSResource::Stream's vtable, shared with 4 other vtables); the function's name is not known. It returns false.
bool FUN_141b78600(BSResource::Stream* object)
{
    return false;
}
}   // namespace f4m_141b78600

// @f4 0x141b78610
namespace f4m_141b78610 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoReadAt(const Stream*, void*, uint64_t, uint64_t, uint64_t&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78610

// @f4 0x141b78620
namespace f4m_141b78620 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoSetEndOfStream(Stream*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78620

// @f4 0x141b78630
namespace f4m_141b78630 {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0,
    kUnsupported = 8
};

// A buffer for packet-aligned reads.  src: modding community (CommonLibF4 BSResource::AsyncStream::PacketAlignedBuffer)
struct PacketAlignedBuffer {
    uint64_t resultOffset;
};

// An asynchronous resource stream: flags at 0xc (bit 0: unusable), slot 7 starts a packet-aligned read.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class AsyncStream {
public:
    virtual ~AsyncStream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const;
    virtual ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* buffer, uint64_t bytes, uint64_t offset);

    uint32_t totalSize;
    uint32_t flags;
};

// An asynchronous stream over a file inside an archive: its stream at 0x18, start offset at 0x20, pending buffer at 0x28.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public AsyncStream {
public:
    ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* buffer, uint64_t bytes, uint64_t offset);

    uint64_t unk10;
    AsyncStream* source;
    uint64_t startOffset;
    PacketAlignedBuffer* currentBuffer;
};

// Starts a packet-aligned read within the archived file and remembers the buffer until the wait.  src: modding community (CommonLibF4 + Address Library)
ErrorCode AsyncReaderStream::DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* buffer, uint64_t bytes, uint64_t offset)
{
    AsyncStream* stream = source;
    offset += startOffset;
    if (stream->flags & 1) {
        return kUnsupported;
    }
    ErrorCode result = stream->DoStartPacketAlignedBufferedRead(buffer, bytes, offset);
    if (result == kNone) {
        currentBuffer = buffer;
    }
    return result;
}
}   // namespace f4m_141b78630

// @f4 0x141b78680
namespace f4m_141b78680 {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0,
    kNotExist = 1,
    kInvalidPath = 2,
    kFileError = 3,
    kInvalidType = 4,
    kMemoryError = 5,
    kBusy = 6,
    kInvalidParam = 7,
    kUnsupported = 8
};

// An asynchronous resource stream: flags at 0xc (bit 0: closed), slot 6 starts a read.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class AsyncStream {
public:
    virtual ~AsyncStream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const;

    uint32_t totalSize;
    uint32_t flags;
};

// An asynchronous stream over a file inside an archive: the archive's stream at 0x18, the file's start offset at 0x20.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public AsyncStream {
public:
    ErrorCode DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const;

    uint64_t unk10;
    AsyncStream* source;
    uint64_t startOffset;
};

// Starts a read at an offset within the archived file, unless the archive's stream is unusable.  src: modding community (CommonLibF4 + Address Library)
ErrorCode AsyncReaderStream::DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const
{
    AsyncStream* stream = source;
    offset += startOffset;
    if (stream->flags & 1) {
        return kUnsupported;
    }
    return stream->DoStartRead(buffer, bytes, offset);
}
}   // namespace f4m_141b78680

// @f4 0x141b786a0
namespace f4m_141b786a0 {
class BSEventFlag;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// DoStartTaggedPrioritizedRead is unsupported for this stream or location.
ErrorCode FUN_141b786a0(const Stream*, void*, uint64_t, uint64_t, uint32_t, volatile uint32_t*, uint32_t&, BSEventFlag*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b786a0

// @f4 0x141b786b0
namespace f4m_141b786b0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
namespace Archive2 {
class AsyncReaderStream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoStartWrite(const AsyncReaderStream*, const void*, uint64_t, uint64_t)
{
    return ErrorCode::kUnsupported;
}
}
}
}   // namespace f4m_141b786b0

// @f4 0x141b786c0
namespace f4m_141b786c0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
namespace Archive2 {
class AsyncReaderStream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoTruncate(const AsyncReaderStream*, uint64_t)
{
    return ErrorCode::kUnsupported;
}
}
}
}   // namespace f4m_141b786c0

// @f4 0x141b786d0
namespace f4m_141b786d0 {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0
};

// A buffer for packet-aligned reads: where the result starts, first.  src: modding community (CommonLibF4 BSResource::AsyncStream::PacketAlignedBuffer)
struct PacketAlignedBuffer {
    uint64_t resultOffset;
};

// An asynchronous resource stream: slot 11 waits for the pending operation.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class AsyncStream {
public:
    virtual ~AsyncStream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const;
    virtual ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* buffer, uint64_t bytes, uint64_t offset) const;
    virtual ErrorCode DoStartWrite(const void* buffer, uint64_t bytes, uint64_t offset) const;
    virtual ErrorCode DoTruncate(uint64_t bytes) const;
    virtual ErrorCode DoPrefetchAt(uint64_t bytes, uint64_t offset, uint32_t priority) const;
    virtual ErrorCode DoWait(uint64_t& transferred, bool block);

    uint32_t totalSize;
    uint32_t flags;
};

// An asynchronous stream over a file inside an archive: its stream at 0x18, start offset at 0x20, pending buffer at 0x28.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public AsyncStream {
public:
    ErrorCode DoWait(uint64_t& transferred, bool block);

    uint64_t unk10;
    AsyncStream* source;
    uint64_t startOffset;
    PacketAlignedBuffer* currentBuffer;
};

// Waits for the archive's stream; a finished packet read gets its result offset made relative to the file.  src: modding community (CommonLibF4 + Address Library)
ErrorCode AsyncReaderStream::DoWait(uint64_t& transferred, bool block)
{
    ErrorCode result = source->DoWait(transferred, block);
    if (result == kNone && currentBuffer) {
        currentBuffer->resultOffset -= startOffset;
    }
    currentBuffer = 0;
    return result;
}
}   // namespace f4m_141b786d0

// @f4 0x141b78710
namespace f4m_141b78710 {
class BSEventFlag;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// DoWaitTags is unsupported for this stream or location.
ErrorCode FUN_141b78710(const Stream*, volatile uint32_t*, uint32_t, BSEventFlag*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b78710

// @f4 0x141b78720
namespace f4m_141b78720 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary500(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x500) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_141b78720

// @f4 0x141b78760
namespace f4m_141b78760 {
namespace BSResource {

enum ErrorCode { RC_OK = 0, RC_INVALID = 8 };

class Stream
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead) const;

    char pad8[4];
    uint32_t uiFlags;
};

struct StreamSmartPtr { Stream* p; };

namespace Archive2 {
class DataReader
{
public:
    class DataLoader
    {
    public:
        ErrorCode FillIOBuffer(StreamSmartPtr& arspStream);

        void* pBuffer;
        char pad8[0x18 - 8];
        uint64_t uiOffset;
        uint64_t uiBufferPos;
        uint64_t uiBufferSize;
    };
};

// src: PC_PDB_2019 0x141b78760
ErrorCode DataReader::DataLoader::FillIOBuffer(StreamSmartPtr& arspStream)
{
    uint64_t uiRead = 0;
    ErrorCode eResult;
    Stream* pStream = arspStream.p;
    if (pStream->uiFlags & 1)
        eResult = RC_INVALID;
    else
        eResult = pStream->DoRead(pBuffer, 0x100000, uiOffset, uiRead);
    uiOffset += uiRead;
    uiBufferSize = uiRead;
    uiBufferPos = 0;
    return eResult;
}
}}
}   // namespace f4m_141b78760

// @f4 0x141b787c0
namespace f4m_141b787c0 {
// A 0x28-byte slot.
struct Slot_141b787c0
{
    uint8_t unk00[0x28];
};

struct Target_141b787c0;

void FUN_141b75ac0(Target_141b787c0* target, Slot_141b787c0* slot);

struct Table_141b787c0
{
    bool FUN_141b787c0(uint32_t index, Target_141b787c0* target);

    Slot_141b787c0 slots[0x66];   // 0x000
    uint8_t        unkFF0[0xC];
    uint32_t       countAndFlag;  // 0xFFC, top bit is a flag
};

// Hands the slot to the target when the index is in range; returns whether it was.
bool Table_141b787c0::FUN_141b787c0(uint32_t index, Target_141b787c0* target)
{
    bool valid = index < (countAndFlag & 0x7FFFFFFF);
    if (valid)
    {
        FUN_141b75ac0(target, &slots[index]);
    }
    return valid;
}
}   // namespace f4m_141b787c0

// @f4 0x141b78970
namespace f4m_141b78970 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSResource {
enum ErrorCode { kNone = 0, kUnsupported = 8 };
class Info;
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info&);
    uint32_t totalSize;
    uint32_t flags;
};
class Stream : public StreamBase {
public:
    ErrorCode ReadAt(void* dest, uint64_t size, uint64_t position, uint64_t& bytesRead) const
    {
        return (flags & 1) ? kUnsupported : DoReadAt(dest, size, position, bytesRead);
    }

    virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t&) const = 0;
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
};

namespace Archive2 {
namespace DataReader {
class DataLoader {
public:
    // src: PC_PDB_2019 0x141b78760
    ErrorCode FillIOBuffer(const BSTSmartPointer<Stream>& arspStream)
    {
        uint64_t bytesRead = 0;
        ErrorCode result = arspStream->ReadAt(Buffer.pPtr, 0x100000, Position, bytesRead);
        Position += bytesRead;
        IOBufferPos = 0;
        IOBufferEnd = bytesRead;
        return result;
    }

    ErrorCode GetData(const BSTSmartPointer<Stream>& arspStream, void* apData, uint64_t aSize);

    MemoryManager::AutoScrapBuffer Buffer;
    BSTSmartPointer<Stream> spStream;
    uint64_t InitialPosition;
    uint64_t Position;
    uint64_t IOBufferPos;
    uint64_t IOBufferEnd;
};

}
}
}

// src: PC_PDB_2019 0x141b78970
BSResource::ErrorCode BSResource::Archive2::DataReader::DataLoader::GetData(const BSTSmartPointer<Stream>& arspStream, void* apData, uint64_t aSize)
{
    unsigned char* output = static_cast<unsigned char*>(apData);
    ErrorCode result = kNone;
    while (aSize && result == kNone) {
        if (IOBufferPos == IOBufferEnd) {
            result = FillIOBuffer(arspStream);
        } else {
            uint64_t count = IOBufferEnd - IOBufferPos;
            if (aSize < count)
                count = aSize;
            const unsigned char* src = static_cast<unsigned char*>(Buffer.pPtr) + IOBufferPos;
            memcpy_s(output, aSize, src, count);
            IOBufferPos += count;
            aSize -= count;
            output += count;
        }
    }
    return result;
}
}   // namespace f4m_141b78970

// @f4 0x141b78a70
namespace f4m_141b78a70 {
extern "C" void FUN_141b759c0(void* self, void* entry);

struct FUN_141b78a70_Struct {
    uint8_t unk00[0x830];
    uint8_t entries[0x1400];
    uint32_t count;
};

extern "C" bool FUN_141b78a70(FUN_141b78a70_Struct* self, void* value, uint32_t index)
{
    bool valid = index < self->count;
    if (valid) {
        FUN_141b759c0(value, self->entries + static_cast<uint64_t>(index) * 8);
    }
    return valid;
}
}   // namespace f4m_141b78a70

// @f4 0x141b78ab0
namespace f4m_141b78ab0 {
extern "C" void FUN_140125260(void* self, void* param);

extern "C" bool FUN_141b78ab0(uint8_t* self, void* param, uint32_t index)
{
    bool result = index < *reinterpret_cast<uint32_t*>(self + 0x1C30);
    if (result) {
        uint8_t* base = self + 0x30;
        FUN_140125260(param, base + static_cast<uint64_t>(index) * 8);
    }
    return result;
}
}   // namespace f4m_141b78ab0

// @f4 0x141b78af0
namespace f4m_141b78af0 {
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

    namespace Archive2
    {
        // src: PC_PDB_2019 (BSTSmallIndexScatterTable<...BSResource::ID*, Index::NameIDAccess...> over the data file IDs,
        // 32 bytes: a slot per ID hash, each holding the file's index in its high half and the next slot of the chain in
        // its low half, 0xffff ending either; field names assumed)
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

        // src: PC_PDB_2019 (BSResource::Archive2::Index, 7264 bytes: NameTable at 0x10, DataFileNameIDA at 0x1030,
        // DataFileCount at 0x1c30)
        class Index
        {
        public:
            unsigned int GetDataFileIndex(const ID& aID);

            char cData00[0x10];
            DataFileScatterTable NameTable;   // 0x10
            char cData30[0x1030 - 0x30];
            ID DataFileNameIDA[256];          // 0x1030
            unsigned int DataFileCount;       // 0x1c30
        };

        // The index of the data file with this ID, or the data file count when there is none.
        // src: PC_PDB_2019 0x141b78af0
        unsigned int Index::GetDataFileIndex(const ID& aID)
        {
            unsigned int uiSlot = NameTable.QFirstSlot(aID.uiFile);
            unsigned int uiIndex = DataFileCount;
            if ((uiSlot & 0xffff0000) != 0xffff0000)
            {
                const unsigned int uiFirst = uiSlot >> 16;
                if (DataFileNameIDA[uiFirst] == aID)
                    uiIndex = uiFirst;
                else
                {
                    const unsigned int uiNotFound = DataFileCount;
                    const DataFileScatterTable& rTable = NameTable;
                    while (uiIndex == uiNotFound && (uiSlot & 0xffff) != 0xffff)
                    {
                        uiSlot = rTable.QNextSlot(uiSlot);
                        const unsigned int uiFile = uiSlot >> 16;
                        if (DataFileNameIDA[uiFile] == aID)
                            uiIndex = uiFile;
                    }
                }
            }
            return uiIndex;
        }
    }
}
}   // namespace f4m_141b78af0

// @f4 0x141b78ce0
namespace f4m_141b78ce0 {
extern unsigned char DAT_145c06000[];
extern void* DAT_145c05fe8;
void* FUN_141b74900(void*);

void FUN_141b78ce0()
{
    if (DAT_145c05fe8 == 0)
    {
        DAT_145c05fe8 = FUN_141b74900(DAT_145c06000);
    }
}
}   // namespace f4m_141b78ce0

// @f4 0x141b78d10
namespace f4m_141b78d10 {
extern unsigned char DAT_145c07e60[];
extern void* DAT_145c05ff0;
void* FUN_141b74db0(void*);

void FUN_141b78d10()
{
    if (DAT_145c05ff0 == 0)
    {
        DAT_145c05ff0 = FUN_141b74db0(DAT_145c07e60);
    }
}
}   // namespace f4m_141b78d10

// @f4 0x141b78d40
namespace f4m_141b78d40 {
extern unsigned char DAT_145c06000[];
extern void* DAT_145c05fe8;
void* FUN_141b74900(void*);

void FUN_141b78d40()
{
    if (DAT_145c05fe8 == 0)
    {
        DAT_145c05fe8 = FUN_141b74900(DAT_145c06000);
    }
}
}   // namespace f4m_141b78d40

// @f4 0x141b78d70
namespace f4m_141b78d70 {
extern unsigned char DAT_145c07e60[];
extern void* DAT_145c05ff0;
void* FUN_141b74db0(void*);

void FUN_141b78d70()
{
    if (DAT_145c05ff0 == 0)
    {
        DAT_145c05ff0 = FUN_141b74db0(DAT_145c07e60);
    }
}
}   // namespace f4m_141b78d70

// @f4 0x141b78da0
namespace f4m_141b78da0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141b78da0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141b78da0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_141b78da0

// @f4 0x141b78e10
namespace f4m_141b78e10 {
class IndexedHashEntries;

struct IndexHashTable {
    void* unknown00;
    int32_t* buckets;
    uint32_t size;
    uint32_t mask;
    uint32_t capacity;
};

extern int32_t DAT_143845978[];

int32_t* FUN_141b16ab0(uint32_t capacity);
bool FUN_141b772f0(IndexHashTable* table, uint32_t index, const IndexedHashEntries* entries);
void FUN_141b7b740(IndexHashTable* table, const IndexedHashEntries* entries);

// src: reasoned name from initializing empty buckets and retrying insertion after a grow.
bool InsertHashIndexWithGrowth(IndexHashTable* table, uint32_t index, const IndexedHashEntries* entries)
{
    if (table->buckets == DAT_143845978) {
        int32_t* buckets = FUN_141b16ab0(2);
        table->capacity = 2;
        table->buckets = buckets;
    } else {
        const bool inserted = FUN_141b772f0(table, index, entries);
        if (inserted) {
            return inserted;
        }
        FUN_141b7b740(table, entries);
    }

    return FUN_141b772f0(table, index, entries);
}
}   // namespace f4m_141b78e10

// @f4 0x141b78ff0
namespace f4m_141b78ff0 {
extern "C" __declspec(dllimport) errno_t __cdecl memcpy_s(void*, size_t, const void*, size_t);
namespace BSResource {
struct FileID { unsigned int uiFile, uiExt;
    FileID() {}
    FileID(const FileID& other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
    FileID& operator=(const FileID& other) { unsigned __int64 value = ((unsigned __int64)other.uiExt << 32) | other.uiFile; uiFile = (unsigned int)value; uiExt = (unsigned int)(value >> 32); return *this; }
};
struct ID : FileID { unsigned int uiDir;
    ID(const ID& other) : FileID(other), uiDir(other.uiDir) {}
    ID& operator=(const ID& other) { uiDir = other.uiDir; FileID::operator=(other); return *this; }
};
}
namespace BSBTreeFile {
template<class Key, unsigned int Size> struct PageBasics {
    struct InteriorNode { Key KeyA[204]; unsigned __int64 uiPageIndexA[205]; unsigned int uiReserved; unsigned int uiCount; };
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos);
};
}
typedef BSBTreeFile::PageBasics<BSResource::ID,4096>::InteriorNode Node;
void FUN_141b7ba90(Node*, unsigned int, unsigned int);
void FUN_141b79580(Node* __restrict, unsigned int, Node* __restrict, unsigned int, unsigned int);
// src: PC_PDB_2019 0x141b78ff0
template<> void BSBTreeFile::PageBasics<BSResource::ID,4096>::InsertSplit(Node* __restrict apDest, Node* __restrict apSrc, BSResource::ID& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos)
{
    unsigned __int64 firstChild = auiPageIndex;
    if (auiPos < 102) {
        BSResource::ID savedKey(arKeySplit);
        firstChild = apSrc->uiPageIndexA[102];
        arKeySplit = apSrc->KeyA[101];
        memcpy_s(apDest, 1224, &apSrc->KeyA[102], 1224);
        memcpy_s(&apDest->uiPageIndexA[1], 816, &apSrc->uiPageIndexA[103], 816);
        FUN_141b7ba90(apSrc, auiPos, 101);
        new (&apSrc->KeyA[auiPos]) BSResource::ID(savedKey);
        apSrc->uiPageIndexA[auiPos + 1] = auiPageIndex;
    } else {
        unsigned int destIndex = 0;
        auiPos -= 102;
        if (!auiPos) goto copyRemaining;
        {
            BSResource::ID savedKey(arKeySplit);
            firstChild = apSrc->uiPageIndexA[103];
            arKeySplit = apSrc->KeyA[102];
            unsigned int index = auiPos - 1;
            FUN_141b79580(apDest, 0, apSrc, 103, index);
            new (&apDest->KeyA[index]) BSResource::ID(savedKey);
            apDest->uiPageIndexA[index + 1] = auiPageIndex;
            destIndex = auiPos;
        }
        if (auiPos >= 102) goto finish;
copyRemaining:
        FUN_141b79580(apDest, destIndex, apSrc, destIndex + 102, 102 - destIndex);
    }
finish:
    apDest->uiCount = 102;
    apDest->uiPageIndexA[0] = firstChild;
    apSrc->uiCount = 102;
}
}   // namespace f4m_141b78ff0
