// src/f4staging/f4blk_141c80000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141c86c80
namespace f4m_141c86c80 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Heap allocation through the engine's memory manager.
inline void* MemoryAllocate(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

// src: PC_PDB_2019 (class name)
class BSCriticalSection {
public:
    BSCriticalSection() { InitializeCriticalSection(&criticalSection); }

    CRITICAL_SECTION criticalSection;
};

namespace BSResource {
    // src: RTTI. The reference count lives in the upper bits of flags, in steps of 0x1000.
    class StreamBase {
    public:
        explicit StreamBase(unsigned int size) : totalSize(size), flags(0) {}
        virtual ~StreamBase();

        void IncRef()
        {
            unsigned int current = flags;
            unsigned int expected;
            do {
                expected = current;
                current = _InterlockedCompareExchange(reinterpret_cast<long*>(&flags), expected + 0x1000, expected);
            } while (current != expected);
        }

        unsigned int totalSize;
        unsigned int flags;
    };

    // src: RTTI
    class Stream : public StreamBase {
    public:
        explicit Stream(unsigned int size) : StreamBase(size) {}
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr) {
            other.pPtr->IncRef();
        }
    }

    T* pPtr;
};

namespace BSBTreeFile {
    // src: PC_PDB_2019 (struct name; 24 bytes)
    struct PageInfo {
        uint8_t storage[24];
    };

    // src: PC_PDB_2019 (class name)
    class PageInfoTable {
    public:
        PageInfoTable(PageInfo** apTable, unsigned int aTableSize, PageInfo* apInfos, unsigned int aInfoCount);
        static unsigned int QRequiredTableSize(unsigned int aInfoCount);

        uint8_t storage[0x30];
    };

    // Fixed set of 64 KiB pages and their lookup table.  src: PC_PDB_2019 (class name)
    template <unsigned int Ways>
    class PageCache {
    public:
        PageCache(char* apPages, unsigned int aPageCount, PageInfo** apTable, unsigned int aTableSize, PageInfo* apInfos) :
            Table(apTable, aTableSize, apInfos, aPageCount), pPages(apPages), PageCount(aPageCount)
        {
        }

        PageInfoTable Table;
        char* pPages;
        unsigned int PageCount;
    };
}

namespace BSStaticTriShapeDB {
    // src: PC_PDB_2019
    struct CsgPageEntry {
        unsigned int CompressedSize;
        unsigned int FileOffset;
    };

    // src: PC_PDB_2019
    class CsgStream : public BSResource::Stream {
    public:
        enum {
            kPageSize = 0x10000,
            kMaxCachedPages = 256,
        };

        CsgStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aSource,
                  CsgPageEntry*&& apEntries, unsigned int aEntryCount);
        virtual ~CsgStream();

        static unsigned int CachedPages(unsigned int aEntryCount)
        {
            return aEntryCount < kMaxCachedPages ? aEntryCount : kMaxCachedPages;
        }

        static unsigned int StreamSize(const CsgPageEntry* apEntries, unsigned int aEntryCount)
        {
            const CsgPageEntry& last = apEntries[aEntryCount - 1];
            return last.FileOffset - apEntries[0].FileOffset + last.CompressedSize;
        }

        BSCriticalSection CacheProt;
        const unsigned int EntryCount;
        const unsigned int TableSize;
        char* pMemoryRoot;
        BSBTreeFile::PageCache<16> PageCache;
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> Source;
        CsgPageEntry* pEntries;
        uint64_t CurrentOffset;
    };
}

// src: PC_PDB_2019 0x141c86c80
BSStaticTriShapeDB::CsgStream::CsgStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aSource,
                                         CsgPageEntry*&& apEntries, unsigned int aEntryCount) :
    BSResource::Stream(StreamSize(apEntries, aEntryCount)),
    EntryCount(aEntryCount),
    TableSize(BSBTreeFile::PageInfoTable::QRequiredTableSize(CachedPages(aEntryCount))),
    // One block: the cached pages, then the page table, then one PageInfo per page.
    pMemoryRoot(static_cast<char*>(MemoryAllocate((CachedPages(aEntryCount) << 16) +
                                                  CachedPages(aEntryCount) * sizeof(BSBTreeFile::PageInfo) +
                                                  TableSize * sizeof(BSBTreeFile::PageInfo*)))),
    PageCache(pMemoryRoot, CachedPages(aEntryCount),
              reinterpret_cast<BSBTreeFile::PageInfo**>(pMemoryRoot + (CachedPages(aEntryCount) << 16)), TableSize,
              reinterpret_cast<BSBTreeFile::PageInfo*>(pMemoryRoot + (CachedPages(aEntryCount) << 16) +
                                                       TableSize * sizeof(BSBTreeFile::PageInfo*))),
    Source(aSource),
    pEntries(apEntries),
    CurrentOffset(0)
{
    apEntries = nullptr;
}
}   // namespace f4m_141c86c80
