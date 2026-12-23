// src/f4staging/f4blk_141ce0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x141ce92a0
namespace f4m_141ce92a0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock


struct BSAutoLock_141ce92a0
{
    explicit BSAutoLock_141ce92a0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141ce92a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class PtrArray_141ce92a0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10

    void Add(void* value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t newIndex = base.AddUninitialized(functor, capacity, sizeof(void*));
        if (newIndex != 0xffffffff)
        {
            void** slot = (void**)data + newIndex;
            if (slot)
                *slot = value;
        }
    }
};

struct Owner_141ce92a0
{
    char pad00[0xf0];
    PtrArray_141ce92a0 list;    // 0xf0
    BSSpinLock lock;            // 0x108

    void FUN_141ce92a0(void* value);
};

void Owner_141ce92a0::FUN_141ce92a0(void* value)
{
    BSAutoLock_141ce92a0 guard(&lock);
    list.Add(value);
}
}   // namespace f4m_141ce92a0

// @f4 0x141ce9ef0
namespace f4m_141ce9ef0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();

namespace BSBTreeFile {
template <class E, class K, int N> struct PGFSEDL {
    typedef E EntryType;
    typedef K KeyType;
};
template <class Pager, class Page, int N> class BPTree {
public:
    typedef typename Page::EntryType EntryType;
    typedef typename Page::KeyType KeyType;
    struct Cursor {
        char data[0x90];
    };
    bool CursorGoto(Cursor &arCursor, const KeyType &arKey) const throw();
    bool CursorGetAt(const Cursor &arCursor, EntryType &arEntry) const throw();
    bool CursorInsertAt(Cursor &arCursor, const EntryType &arEntry, EntryType &arPrevious, bool abKeyFound) throw();
    char data[0x20];
};
}

namespace BSTextureArray {
struct Info {
    unsigned uiData[4];
};
class PagerType {
public:
    void *pImpl;
};
class Texture {
public:
    virtual ~Texture();
    virtual void DeleteThis() throw();
    volatile long uiRefCount;
};
class MasterTexture : public Texture {
public:
    static void *operator new(size_t aSize) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
    }
    MasterTexture(const Info &arInfo, unsigned auiRequiredSlices) throw();
    char pad10[0x188 - 0x10];
    MasterTexture *pNext;
    char pad190[0x1a8 - 0x190];
};
}

template <class T> class NiPointer {
public:
    NiPointer(T *apObject) : m_pObject(apObject) {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->uiRefCount);
    }
    NiPointer(const NiPointer &arRhs) : m_pObject(arRhs.m_pObject) {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->uiRefCount);
        m_pObject = arRhs.m_pObject;
    }
    ~NiPointer() {
        if (m_pObject) {
            unsigned uiNewRefCount = _InterlockedDecrement(&m_pObject->uiRefCount);
            if (uiNewRefCount == 0)
                m_pObject->DeleteThis();
        }
    }
    T *m_pObject;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Push(const T &arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        new (&static_cast<T *>(this->data)[uiIndex]) T(arItem);
    }
};

namespace BSTextureArray {
class MasterTextureDB {
public:
    struct Entry {
        Info Key;
        MasterTexture *pMaster;
    };
    typedef BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<Entry, Info, 2048>, 7> TreeType;
    MasterTexture *Create(const Info &arInfo, unsigned auiRequiredSlices);

    char singleton[8];
    TreeType::Cursor Cursor;
    Entry LocalEntry;
    PagerType Pg;
    TreeType Tr;
    BSTArray<NiPointer<MasterTexture>, BSTArrayHeapAllocator> PermanentMasterA;
    char PendingMappingsA[0x18];
    BSSpinLock Lock;
    unsigned uiTotalTextures;
};
}

namespace BSTextureArray {
// src: PC_PDB_2019 0x141ce9ef0
MasterTexture *MasterTextureDB::Create(const Info &arInfo, unsigned auiRequiredSlices) {
    BSAutoLock<BSSpinLock> lock(Lock);
    MasterTexture *pMaster = new MasterTexture(arInfo, auiRequiredSlices);
    bool bFound = Tr.CursorGoto(Cursor, arInfo) && Tr.CursorGetAt(Cursor, LocalEntry);
    if (bFound)
        pMaster->pNext = LocalEntry.pMaster;
    LocalEntry.pMaster = pMaster;
    LocalEntry.Key = arInfo;
    Entry scratch;
    Tr.CursorInsertAt(Cursor, LocalEntry, scratch, bFound);
    ++uiTotalTextures;
    PermanentMasterA.Push(pMaster);
    return pMaster;
}
}
}   // namespace f4m_141ce9ef0
