// src/f4staging/f4blk_141c80000_3_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include <intrin.h>

// @f4 0x141c83d00
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141c83d00 {
// src: PC_PDB_2019 0x141c83d00
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

namespace BSResource
{
    enum ErrorCode { kNone = 0 };

    struct FileID
    {
        FileID() : uiFile(0), uiExt(0) {}
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        ID() : uiDir(0) {}
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt)
            : FileID(auiFile, auiExt), uiDir(auiDir) {}

        unsigned int uiDir;
    };

    class StreamBase
    {
    public:
        virtual void* DeleteThis(unsigned int auiFlags);

        void IncRef()
        {
            long observed = uiFlags;
            long previous;
            do {
                previous = observed;
                observed = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), previous + 0x1000, previous);
            } while (observed != previous);
        }

        unsigned int DecRef()
        {
            unsigned int uiExpected = uiFlags;
            unsigned int uiOld;
            unsigned int uiNew;
            do {
                uiOld = uiExpected;
                uiNew = uiOld - 0x1000;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiOld);
            } while (uiExpected != uiOld);
            return uiNew & 0xFFFFF000;
        }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
        virtual void UnknownVirtual40();
        virtual void UnknownVirtual48();
        virtual void UnknownVirtual50();
        virtual void UnknownVirtual58();
        virtual void UnknownVirtual60();
        virtual void UnknownVirtual68();
        virtual void UnknownVirtual70();
        virtual void DoGetName(BSFixedString& arName) const;

        ErrorCode ReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const
        {
            if (uiFlags & 1)
                return static_cast<ErrorCode>(8);
            return DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
        }
    };
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            apPtr->DeleteThis(1);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSStaticTriShapeDB
{
    struct PSGRegisteredEvent
    {
        PSGRegisteredEvent(const BSTSmartPointer<BSResource::Stream>& aStream, const char* apName)
            : spStream(aStream), pName(apName) {}

        BSTSmartPointer<BSResource::Stream> spStream;
        const char* pName;
    };
}

namespace BSBTreeFile
{
    template <class E, class K, int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef E EntryType;
        typedef K KeyType;
    };

    template <class Pager, class Traits, int DEPTH>
    class BPTree
    {
    public:
        struct Cursor
        {
            struct Level
            {
                uint64_t uiPage;
                void* pNode;
            };

            Cursor()
            {
                for (int i = 0; i < DEPTH; ++i) {
                    kPath[i].uiPage = 0;
                    kPath[i].pNode = nullptr;
                }
                uiDepth = 0;
                memset(uiIndex, 0, sizeof(uiIndex));
            }

            Level kPath[DEPTH];
            unsigned int uiIndex[DEPTH];
            unsigned int uiDepth;
        };

        // Q14: In-header BPTree template definitions in BSBTreeFile.h show the compiler that cursor and entry references do not escape to globals.
        __declspec(noalias) bool CursorGoto(Cursor& arCursor, const typename Traits::KeyType& arKey) const;
        __declspec(noalias) bool CursorInsertAt(Cursor& arCursor, const typename Traits::EntryType& arEntry,
                                                typename Traits::EntryType& arReplaced, bool abFound);

        Pager* pPager;
        uint64_t uiRoot;
        uint64_t uiPageCount;
        uint64_t uiHeight;
    };
}

namespace BSStaticTriShapeDB
{
    class Manager;
}

extern unsigned int DAT_145c0c3fc;
extern BSStaticTriShapeDB::Manager* DAT_145c0c418;

namespace BSStaticTriShapeDB
{
    class Index
    {
    public:
        class Pager;

        struct Entry
        {
            Entry() : NameID(), pStream() {}
            Entry(const BSResource::ID& aID, unsigned int auiBaseOffset, const BSTSmartPointer<BSResource::Stream>& aStream,
                  uint64_t auiVertexDesc, unsigned int auiVertexCount, unsigned int auiIndexCount)
                : NameID(aID), BaseOffset(auiBaseOffset), pStream(aStream),
                  VertexDesc(auiVertexDesc), VertexCount(auiVertexCount), IndexCount(auiIndexCount) {}

            BSResource::ID NameID;
            unsigned int BaseOffset;
            BSTSmartPointer<BSResource::Stream> pStream;
            uint64_t VertexDesc;
            unsigned int VertexCount;
            unsigned int IndexCount;
        };

        typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, BSResource::ID, 4096>, 3> Tree;

        struct CursorWithEntry : Tree::Cursor
        {
            Entry E;
        };

        Tree kTree;
        BSReadWriteLock kLock;
    };

    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        virtual ~Manager();

        Index kIndex;
        BSTEventSource<PSGRegisteredEvent> kRegisteredEvents;
    };

    class Writer : public Index::CursorWithEntry
    {
    public:
        Writer() : pIndex(&DAT_145c0c418->kIndex)
        {
            pIndex->kLock.LockForWrite();
        }
        ~Writer()
        {
            if (uiDepth != 0) {
                unsigned int i = uiDepth - 1;
                do {
                    kPath[i].pNode = nullptr;
                    uiIndex[i] = 0;
                } while (i-- != 0);
                uiDepth = 0;
            }
            pIndex->kLock.UnlockWrite();
        }

        Index* pIndex;
    };

    struct PsgEntry
    {
        unsigned int uiNameHash;
        unsigned int uiVertexDescLow;
        unsigned int uiVertexDescHigh;
        unsigned int uiVertexCount;
        unsigned int uiIndexCount;
    };
}

// src: PC_PDB_2019 0x141c83d00
struct lambda_d4be7055fa439260259132f8bd5d18e8
{
    uint64_t& pos;
    uint64_t& read;
    const BSTSmartPointer<BSResource::Stream>& aStream;
    const BSResource::ID& aID;

    void operator()(unsigned int aEntryCount, unsigned int aBaseOffset,
                    const BSTSmartPointer<BSResource::Stream>& aSource) const;
};

void lambda_d4be7055fa439260259132f8bd5d18e8::operator()(unsigned int aEntryCount, unsigned int aBaseOffset,
                                                         const BSTSmartPointer<BSResource::Stream>& aSource) const
{
    using namespace BSStaticTriShapeDB;

    Writer wrtr;

    unsigned int uiBatch = aEntryCount > 0x4000 ? 0x4000 : aEntryCount;
    MemoryManager::AutoScrapBuffer b(static_cast<uint64_t>(uiBatch) * sizeof(PsgEntry), 8);
    unsigned int uiRemaining = aEntryCount;
    unsigned int uiCount = uiRemaining < uiBatch ? uiRemaining : uiBatch;

    while (uiRemaining != 0) {
        if (aStream->ReadAt(b.pPtr, static_cast<uint64_t>(uiCount) * sizeof(PsgEntry), pos, read) == BSResource::kNone) {
            const PsgEntry* precord = static_cast<const PsgEntry*>(b.pPtr);
            for (unsigned int i = 0; i < uiCount; ++i, ++precord) {
                uint64_t uiVertexDesc = (static_cast<uint64_t>(precord->uiVertexDescHigh) << 32) | precord->uiVertexDescLow;
                Index::Entry entry(BSResource::ID(aID.uiFile, precord->uiNameHash, DAT_145c0c3fc), aBaseOffset, aSource,
                                   uiVertexDesc, precord->uiVertexCount, precord->uiIndexCount);
                Index::Tree* ptree = &wrtr.pIndex->kTree;
                ptree->CursorInsertAt(wrtr, entry, wrtr.E, ptree->CursorGoto(wrtr, entry.NameID));
            }
        }
        pos += read;
        uiRemaining -= uiCount;
        uiCount = uiRemaining < uiBatch ? uiRemaining : uiBatch;
    }

    Manager* pmanager = DAT_145c0c418;
    BSFixedString name;
    aSource->DoGetName(name);
    pmanager->kRegisteredEvents.Notify(PSGRegisteredEvent(aSource, name.QString()));
}
}   // namespace f4m_141c83d00
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
