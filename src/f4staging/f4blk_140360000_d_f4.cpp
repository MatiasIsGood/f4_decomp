// src/f4staging/f4blk_140360000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSTSingletonImplicit.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14036d950
namespace f4m_14036d950 {
enum IO_TASK_PRIORITY {};
namespace BSResource {
namespace Archive2 {
struct ClearRegistryEvent;
}
struct FileID {
    unsigned uiFile, uiExt;
    FileID() : uiFile(0), uiExt(0) {}
    FileID(unsigned, unsigned);
    FileID &operator=(const FileID &rhs) {
        const uint64_t key = rhs.Key();
        uiFile = unsigned(key);
        uiExt = unsigned(key >> 32);
        return *this;
    }
    uint64_t Key() const { return uiFile | (uint64_t(uiExt) << 32); }
};
struct ID : public FileID {
    unsigned uiDir;
    ID() : uiDir(0) {}
    ID(unsigned dir, unsigned file, unsigned ext) : FileID(file, ext), uiDir(dir) {}
    ID &operator=(const ID &rhs) {
        uiDir = rhs.uiDir;
        FileID::operator=(rhs);
        return *this;
    }
};
bool EnableSignalOnPrefetch(bool);
}
class QueuedFile {
  public:
    virtual ~QueuedFile();
    unsigned char schedulingData[0x28];
    volatile long iRefCount;
    void QueueMe();
};
namespace BSMaterialDB {
class QueuedHandles : public QueuedFile {
  public:
    unsigned char requestData[0xd0 - 0x38];
    void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
    QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
    void AddRequest(const BSResource::ID &, bool);
};
}
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefPolicy> class BSTSmartPointer {
  public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr && !_InterlockedDecrement(&pPtr->iRefCount))
            delete pPtr;
    }
    BSTSmartPointer &operator=(T *rhs) {
        if (rhs != pPtr) {
            T *old = pPtr;
            if (rhs)
                _InterlockedIncrement(&rhs->iRefCount);
            pPtr = rhs;
            if (old && !_InterlockedDecrement(&old->iRefCount))
                delete old;
        }
        return *this;
    }
    T *operator->() const { return pPtr; }
    T *pPtr;
};
template <class T> class BSAutoQueuedResourceCollection {
  public:
    BSAutoQueuedResourceCollection(QueuedFile *parent, IO_TASK_PRIORITY priority)
        : pParent(parent), ePriority(priority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spCollection.pPtr)
            spCollection.pPtr->QueueMe();
    }
    const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> &operator->() {
        if (!spCollection.pPtr)
            spCollection = new T(ePriority, pParent);
        return spCollection;
    }
    BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spCollection;
    QueuedFile *pParent;
    IO_TASK_PRIORITY ePriority;
};
namespace BSTextureDB {
struct TextureIDs {
    BSResource::FileID id;
};
} // namespace BSTextureDB

extern unsigned DAT_145efe564, DAT_145efe574, DAT_145e4fcbc, DAT_145c0c3fc, DAT_14671ed74;
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
  public:
    uint64_t HighBits, LowBits;
    CDXInfoKey() : HighBits(0), LowBits(0) {}
    CDXInfoKey(const CDXInfoKey &cell, int type)
        : HighBits((cell.HighBits & ~uint64_t(127)) | type), LowBits(0) {}
    bool operator==(const CDXInfoKey &other) const {
        return (HighBits == other.HighBits) & (LowBits == other.LowBits);
    }
    bool operator>(const CDXInfoKey &other) const {
        return (HighBits > other.HighBits) | ((HighBits == other.HighBits) & (LowBits > other.LowBits));
    }
    bool operator<(const CDXInfoKey &other) const {
        return (HighBits < other.HighBits) | ((HighBits == other.HighBits) & (LowBits < other.LowBits));
    }
    static unsigned TypeToExt(unsigned type) {
        unsigned ext = 0;
        switch (type) {
        case 3:
        case 4:
            ext = BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance().id.uiExt;
            break;
        case 1:
            ext = DAT_145efe564;
            break;
        case 2:
            ext = DAT_145efe574;
            break;
        case 5:
            ext = DAT_145e4fcbc;
            break;
        case 0:
            ext = DAT_145c0c3fc;
            break;
        case 7:
            ext = DAT_14671ed74;
            break;
        }
        return ext;
    }
    void GetResourceID(BSResource::ID &id) {
        unsigned ext = TypeToExt(unsigned(HighBits & 127));
        const uint64_t file = LowBits;
        id = BSResource::ID(unsigned(file >> 32), unsigned(file), ext);
    }
};
} // namespace BGSCombinedCellGeometryDB
namespace BSBTreeFile {
template <class KEY, unsigned PAGE_SIZE> struct PageBasics {
    enum { LEAF = 0x80000000, MAX_KEYS = (PAGE_SIZE - 4) / (sizeof(KEY) + 8) };
    struct InteriorNode {
        KEY Keys[MAX_KEYS];
        uint64_t Children[MAX_KEYS + 1];
        unsigned char reserved[PAGE_SIZE - 4 - MAX_KEYS * (sizeof(KEY) + 8) - 8];
        unsigned uiCount;
    };
};

template <class T, class KEY, unsigned PAGE_SIZE> struct PGFSEDL : PageBasics<KEY, PAGE_SIZE> {
    enum { MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(T) };

    struct LeafNode {
        T Entries[MAX_ENTRIES];
        unsigned char reserved[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(T)];
        unsigned uiCount;
    };
};
template <class PAGER, class IMPL, unsigned MAX_DEPTH> class BPTree : public IMPL {
  public:
    typedef typename IMPL::InteriorNode InteriorNode;
    typedef typename IMPL::LeafNode LeafNode;
    struct PagePtr {
        void *pPage;
        uint64_t uiIndex;
    };
    struct Cursor {
        PagePtr Pages[MAX_DEPTH];
        unsigned Positions[MAX_DEPTH];
        unsigned uiDepth;
    };

    static InteriorNode *AsInterior(void *apPage) {
        InteriorNode *pNode = static_cast<InteriorNode *>(apPage);
        return (pNode->uiCount & IMPL::LEAF) ? 0 : pNode;
    }
    bool CursorNext(Cursor &arCursor, BGSCombinedCellGeometryDB::CDXInfoKey &arEntry) const;

    PAGER *pFPol;
    void *pRoot;
    uint64_t uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

} // namespace BSBTreeFile
namespace BGSCombinedCellGeometryDB {
class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
            public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer> {
  public:
    class Pager {};
    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;
    BSReadWriteLock RWLock;
    Pager Pg;
    Tree Tr;

  private:
    void QueueMaterials(Tree::Cursor &, const CDXInfoKey &, IO_TASK_PRIORITY, QueuedFile *);
};

typedef CDX::Tree Tree;
typedef Tree::InteriorNode InteriorNode;
typedef Tree::LeafNode LeafNode;

// @f4-second-body 0x1403704a0
bool FUN_1403704a0(const LeafNode *leaf, const CDXInfoKey &key, unsigned &position) {
    unsigned count = leaf->uiCount & 0x7fffffff;
    unsigned lo = 0, hi = count;
    while (lo < hi) {
        unsigned mid = (lo + hi) >> 1;
        if (!(key > leaf->Entries[mid]))
            hi = mid;
        else
            lo = mid + 1;
    }
    position = hi;
    return hi < count && leaf->Entries[hi] == key;
}
// CursorGoto reads the tree through its first argument and updates the cursor in place.
// @f4-second-body 0x1403694a0
bool FUN_1403694a0(const Tree *tree, Tree::Cursor &arCursor, const CDXInfoKey &arKey) {
    unsigned depth = 0;
    bool found = false;
    if (arCursor.Pages[0].pPage != tree->pRoot) {
        arCursor.Pages[0].pPage = tree->pRoot;
        arCursor.Pages[0].uiIndex = tree->uiRootPageIndex;
    }

    do {
        unsigned level = depth;
        void *page = arCursor.Pages[level].pPage;
        InteriorNode *node = Tree::AsInterior(page);
        if (node) {
            unsigned begin = 0, end = node->uiCount;
            while (begin < end) {
                unsigned mid = (end + begin) >> 1;
                const CDXInfoKey &entry = node->Keys[mid];
                if (arKey == entry) {
                    end = mid;
                    break;
                }
                if (arKey < entry)
                    end = mid;
                else
                    begin = mid + 1;
            }
            arCursor.Positions[level] = end;
            ++depth;
            if (arCursor.Pages[depth].uiIndex != node->Children[end]) {
                arCursor.Pages[depth].pPage = reinterpret_cast<void *>(node->Children[end]);
                arCursor.Pages[depth].uiIndex = node->Children[end];
            }
        } else {
            found = FUN_1403704a0(static_cast<LeafNode *>(page), arKey, arCursor.Positions[level]);
            ++depth;
        }
    } while (depth < tree->uiDepth);
    arCursor.uiDepth = depth;
    return found;
}
// src: PC_PDB_2019 0x14036d950
void CDX::QueueMaterials(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, IO_TASK_PRIORITY aePriority,
                         QueuedFile *apParent) {
    CDXInfoKey workingKey;
    BSResource::ID workingID;
    BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles> task(apParent, aePriority);
    const bool previous = BSResource::EnableSignalOnPrefetch(false);
    enum MaterialType { FirstMaterial = 1, LastMaterial = 2 };
    for (MaterialType type = FirstMaterial; unsigned(type) <= LastMaterial; type = MaterialType(type + 1)) {
        const CDXInfoKey startKey(aCellKey, type);
        FUN_1403694a0(&Tr, aCursor, startKey);
        while (Tr.CursorNext(aCursor, workingKey) && workingKey.HighBits == startKey.HighBits) {
            workingKey.GetResourceID(workingID);
            task->AddRequest(workingID, false);
        }
    }
    BSResource::EnableSignalOnPrefetch(previous);
}
}
}   // namespace f4m_14036d950

// @f4 0x14036df80
namespace f4m_14036df80 {
// src: PC_PDB_2019 0x14036df80

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    unsigned int uiWriterThread;   // 00
    unsigned int uiLockValue;      // 04
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

namespace BSResource {

enum ErrorCode {
    RC_NONE = 0
};

class Stream {
public:
    virtual ~Stream() throw();
    virtual ErrorCode DoOpen() throw();
    virtual void vf02() throw();
    virtual void vf03() throw();
    virtual void vf04() throw();
    virtual void vf05() throw();
    virtual void vf06() throw();
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned __int64& auiRead) throw();

    void IncRef()
    {
        unsigned int uiOld;
        do {
            uiOld = uiFlags;
        } while ((unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld | 8, uiOld) != uiOld);
    }
    void DecRef()
    {
        unsigned int uiOld = uiFlags;
        unsigned int uiPrev;
        unsigned int uiNew;
        do {
            uiPrev = uiOld;
            uiNew = uiOld - 0x1000;
            uiOld = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiOld);
        } while (uiOld != uiPrev);
        if ((uiNew & 0xfffff000) == 0)
            delete this;
    }
    ErrorCode Open()
    {
        IncRef();
        return DoOpen();
    }
    ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned __int64& auiRead)
    {
        if (uiFlags & 1)
            return (ErrorCode)1;
        return DoRead(apBuffer, auiBytes, auiOffset, auiRead);
    }

    unsigned int uiSize;      // 08
    unsigned int uiFlags;     // 0c
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }
    T* operator->() const { return pObject; }

    T* pObject;
};

class Location {
public:
    virtual void vf00() throw();
    virtual void vf01() throw();
    virtual void vf02() throw();
    virtual ErrorCode DoCreateStream(const char* apName, BSTSmartPointer<Stream>& arStream, Location*& arLocation, bool abWritable, void* apExtra) throw();
};

void GetLocationRoot(Location*& arRoot, bool abCreate) throw();

}

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey {
public:
    union {
        unsigned __int64 uiKey;   // 00
        struct {
            unsigned int uiCellID;    // 00
            unsigned short usX;       // 04
            unsigned char ucY;        // 06
            unsigned char ucFile;     // 07
        };
    };
    unsigned __int64 uiData;      // 08
};

}

namespace BSBTreeFile {

template <class K, class V, unsigned int PAGE>
struct PGFSEDL {
};

template <class PAGER, class FMT, unsigned int DEPTH>
class BPTree {
public:
    struct PageRef {
        PageRef() : uiPage(0), pData(0) {}
        unsigned __int64 uiPage;   // 00
        void* pData;               // 08
    };

    struct Cursor {
        Cursor() : uiDepth(0) { memset(uiIndex, 0, sizeof(uiIndex)); }
        void Clear()
        {
            if (uiDepth) {
                unsigned int i = uiDepth - 1;
                do {
                    kPath[i].pData = 0;
                    uiIndex[i] = 0;
                } while (i-- != 0);
            }
        }

        PageRef kPath[DEPTH];          // 00
        unsigned int uiIndex[DEPTH];   // 30
        unsigned int uiDepth;          // 3c
    };

    __declspec(noalias) bool CursorGoto(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey) const throw();
    __declspec(noalias) bool CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, BGSCombinedCellGeometryDB::CDXInfoKey& arValue, bool abFound) throw();
};

}

namespace BGSCombinedCellGeometryDB {

class CDX {
public:
    class Pager {
    public:
        unsigned int unk00;
    };

    struct Header {
        unsigned int uiMagic;   // 00
        unsigned int uiCount;   // 04
    };

    void Register(const char* apNameText, unsigned __int64 aTESFileIndex);

    void* pSinkVtbl;                 // 00
    unsigned int unk08;              // 08
    BSReadWriteLock RWLock;          // 0c
    Pager Pg;                        // 14 (padded)
    BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tr;   // 18
};

void CDX::Register(const char* apNameText, unsigned __int64 aTESFileIndex)
{
    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

    BSResource::BSTSmartPointer<BSResource::Stream> spstream;
    BSResource::Location* plocation = 0;
    BSResource::GetLocationRoot(plocation, false);
    if (apNameText && plocation->DoCreateStream(apNameText, spstream, plocation, false, 0) == BSResource::RC_NONE
        && spstream->Open() == BSResource::RC_NONE) {
        Header hdr;
        hdr.uiMagic = 0;
        hdr.uiCount = 0;
        Tree::Cursor cursor = Tree::Cursor();
        unsigned __int64 read = 0;
        if (spstream->Read(&hdr, sizeof(hdr), 0, read) == BSResource::RC_NONE && hdr.uiMagic == 'xdcb') {
            unsigned int uiMax = hdr.uiCount > 0x10000 ? 0x10000 : hdr.uiCount;
            MemoryManager::AutoScrapBuffer scratch(uiMax * sizeof(CDXInfoKey), 8);
            CDXInfoKey* buff = static_cast<CDXInfoKey*>(scratch.pPtr);
            BSAutoWriteLock kLock(&RWLock);
            unsigned __int64 uiOffset = read;
            unsigned __int64 uiFileBits = aTESFileIndex << 56;
            unsigned int uiLeft = hdr.uiCount;
            unsigned int uiCount = uiLeft < uiMax ? uiLeft : uiMax;
            while (uiLeft) {
                if (spstream->Read(buff, uiCount * sizeof(CDXInfoKey), uiOffset, read) == BSResource::RC_NONE) {
                    for (unsigned int i = 0; i < uiCount; ++i) {
                        if (buff[i].uiKey & 0xff00000000000000ull) {
                            buff[i].ucFile = 0;
                            buff[i].uiKey |= uiFileBits;
                        }
                    }
                    CDXInfoKey kValue;
                    for (unsigned int i = 0; i < uiCount; ++i) {
                        bool bFound = Tr.CursorGoto(cursor, buff[i]);
                        Tr.CursorInsertAt(cursor, buff[i], kValue, bFound);
                    }
                    uiOffset += read;
                } else {
                    uiLeft = uiCount;
                }
                uiLeft -= uiCount;
                uiCount = uiLeft < uiMax ? uiLeft : uiMax;
            }
            cursor.Clear();
        }
    }
}

}
}   // namespace f4m_14036df80
