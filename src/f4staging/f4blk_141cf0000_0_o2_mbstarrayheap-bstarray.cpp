// src/f4staging/f4blk_141cf0000_0_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141cf04d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141cf04d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// a lock with many readers and one writer
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // +0x00
    volatile uint32_t uiLock;   // +0x04
};

// holds a write lock for a scope
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    void Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(QBuffer()) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace BSBTreeFile
{
    // a B+ tree over pages (layout only)
    template <class Pager, class PageType, uint32_t Order>
    class BPTree
    {
    public:
        // a position in the tree (layout only)
        struct Cursor
        {
            uint64_t uiPage00, uiPage08, uiPage10, uiPage18, uiPage20, uiPage28, uiPage30;
            uint64_t uiPage38, uiPage40, uiPage48, uiPage58, uiPage60, uiPage68, uiPage70;
            uint32_t uiPos70, uiPos74, uiPos78, uiPos7c, uiPos80, uiPos84, uiPos88;
            uint32_t uiDepth;
        };

        Pager* pFPol;               // +0x00
        void* pRoot;                // +0x08
        uint64_t uiRootPageIndex;   // +0x10
        uint32_t uiActive;          // +0x18
        uint32_t uiDepth;           // +0x1c
    };

    template <class Entry, class Key, uint32_t PageSize>
    struct PGFSEDL;
}

namespace BSResource
{
    struct ID;
}

namespace BSTextureArray
{
    struct Info
    {
        uint32_t uiWidth;       // +0x00
        uint32_t uiHeight;      // +0x04
        uint32_t uiFormat;      // +0x08
        uint32_t uiUserKey;     // +0x0c
    };

    // pages the tree in and out (layout only)
    class PagerType
    {
    public:
        void* pFile;
    };

    // a texture of the array (layout only)
    class Texture
    {
    public:
        virtual ~Texture();

        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
        uint64_t uiUnk20;
        uint64_t uiUnk28;
        uint64_t uiUnk30;
        uint64_t uiUnk38;
        uint64_t uiUnk40;
        uint64_t uiUnk48;
        uint64_t uiUnk50;
        uint64_t uiUnk58;
    };

    class MasterTexture;

    class MasterTextureDB
    {
    public:
        void AddToPendingMappings(MasterTexture* apTexture);
    };

    class MasterTexture : public Texture
    {
    public:
        struct IDToVirtualEntry;

        // where one virtual texture lives (layout only)
        struct VirtualToPhysicalEntry
        {
            uint64_t uiUnk00;
            uint64_t uiUnk08;
            uint64_t uiUnk10;
            uint32_t uiPriority;    // +0x18 (high bit: queued)
            uint32_t uiUnk1C;
        };

        struct PhysicalEntry;

        virtual void UpdateVirtualPriority(uint32_t auiPriority, const uint32_t* apIndexArray, uint32_t auiCount);

        typedef BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048>, 7> IDToVirtualTreeType;

        IDToVirtualTreeType::Cursor Cursor;                                         // +0x60
        Info CreationInfo;                                                          // +0xf0
        PagerType Pg;                                                               // +0x100
        IDToVirtualTreeType IDToVirtualTree;                                        // +0x108
        BSTArray<VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA; // +0x128
        BSTArray<uint32_t, BSTArrayHeapAllocator> VirtualPriorizedA;                // +0x140
        BSTArray<uint32_t, BSTArrayHeapAllocator> VirtualAvailableA;                // +0x158
        PhysicalEntry* PhysicalEntryA;                                              // +0x170
        PhysicalEntry* pFree;                                                       // +0x178
        PhysicalEntry* pLRU;                                                        // +0x180
        MasterTexture* pNext;                                                       // +0x188
        BSReadWriteLock Lock;                                                       // +0x190
        uint32_t uiTotalEntry;                                                      // +0x198
        uint32_t uiUsedSlices;                                                      // +0x19c
        bool bMappingPending;                                                       // +0x1a0
    };
}

// the texture database singleton (MasterTextureDB::pinstanceS)
extern BSTextureArray::MasterTextureDB* DAT_14609a148;

// src: PC_PDB_2019 0x141cf04d0
void BSTextureArray::MasterTexture::UpdateVirtualPriority(uint32_t auiPriority, const uint32_t* apIndexArray, uint32_t auiCount) throw()
{
    if (auiCount)
    {
        bool bWasPending;
        {
            BSAutoWriteLock kLock(&Lock);
            for (uint32_t i = 0; i < auiCount; ++i)
            {
                uint32_t uiIndex = apIndexArray[i];
                VirtualToPhysicalEntry& rEntry = VirtualToPhysicalA[uiIndex];
                if ((rEntry.uiPriority & 0x7fffffff) > auiPriority)
                {
                    if (!(rEntry.uiPriority & 0x80000000))
                        VirtualPriorizedA.Add(uiIndex);
                    rEntry.uiPriority = auiPriority | 0x80000000;
                }
            }
            bWasPending = bMappingPending;
            bMappingPending = true;
        }
        if (!bWasPending)
            DAT_14609a148->AddToPendingMappings(this);
    }
}
}   // namespace f4m_141cf04d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
