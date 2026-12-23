// src/f4staging/f4blk_141ce0000_8_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ce81c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141ce81c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141ce81c0 (function name)
// src: PDB 1.10.155 (namespace, class, struct, member, method and template argument names, the layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

namespace BSTextureArray
{
    class MasterTextureDB;
    class MasterTexture;
    class PagerType;
}

// src: PDB 1.10.155 (the singleton instance pointer of MasterTextureDB)
extern BSTextureArray::MasterTextureDB* DAT_14609a148;

template <class T>
class NiPointer;

namespace BSTextureArray
{
    struct Info
    {
        unsigned int uiWidth;    // 00
        unsigned int uiHeight;   // 04
        unsigned int uiFormat;   // 08
        unsigned int uiUserKey;  // 0c
    };

    class MasterTexture
    {
    public:
        unsigned char unknown000[0x188];
        MasterTexture* pNext;     // 188
        unsigned char unknown190[0x18];
    };
}

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() {}
};

template <class T0, class T1>
struct BSTSDMTraits
{
    unsigned char unknown000[0x1];
};

template <class T0>
struct BSTSingletonSDMOpStaticBuffer
{
    BSTSingletonSDMOpStaticBuffer(const BSTSingletonSDMOpStaticBuffer<T0>&);
    BSTSingletonSDMOpStaticBuffer() {}
    ~BSTSingletonSDMOpStaticBuffer();
    const BSTSingletonSDMOpStaticBuffer<T0>& operator=(const BSTSingletonSDMOpStaticBuffer<T0>&);

    unsigned char unknown000[0x1];
};

template <class T0>
struct BSTSingletonSDMBase : public T0, private BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>
{
    BSTSingletonSDMBase(const BSTSingletonSDMBase<T0>&);
    BSTSingletonSDMBase() { DAT_14609a148 = reinterpret_cast<BSTextureArray::MasterTextureDB*>(this); }
    ~BSTSingletonSDMBase();
    const BSTSingletonSDMBase<T0>& operator=(const BSTSingletonSDMBase<T0>&);

    unsigned char unknown000[0x1];
};

template <class T0, template <class> class T1>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
    BSTSingletonSDM() {}
    BSTSingletonSDM(const BSTSingletonSDM<T0, T1>&);
    ~BSTSingletonSDM();

    unsigned char unknown000[0x1];
};

namespace BSBTreeFile
{
    class MemoryPager
    {
    protected:
        MemoryPager(unsigned int auiPageCount, unsigned int auiPageSize);
        ~MemoryPager();

    public:
        bool AcquireRoot(void*& apPage, unsigned __int64& auiPageIndex, unsigned int& auiCount);

        unsigned int uiPageSize;  // 00
    };

    template <class TKey, int PageSizeC>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[84];                      // 000
            unsigned __int64 uiPageIndexA[85];  // 540
        };

        static unsigned int* QFlagsAddr(void* apPage) { return reinterpret_cast<unsigned int*>(static_cast<char*>(apPage) + PageSizeC - 4); }
        static const unsigned int* QFlagsAddr(const void* apPage) { return reinterpret_cast<const unsigned int*>(static_cast<const char*>(apPage) + PageSizeC - 4); }

        static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(apNode); }
        static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount; }
    };

    template <class TEntry, class TKey, int PageSizeC>
    struct PGFSEDL : public PageBasics<TKey, PageSizeC>
    {
        struct LeafNode
        {
            TEntry EntryA[84];  // 000
        };

        static unsigned int QActiveCount(const LeafNode* apNode) { return *PageBasics<TKey, PageSizeC>::QFlagsAddr(apNode) & 0x7fffffff; }
        static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) { *PageBasics<TKey, PageSizeC>::QFlagsAddr(apNode) = auiCount | 0x80000000; }

        typedef TEntry EntryType;
        typedef TKey KeyType;
    };

    template <class TPager, class TPolicy, int DepthC>
    class BPTree : public TPolicy
    {
    public:
        class PagePtr
        {
        public:
            PagePtr() : pV(0) {}
            PagePtr(void* apPage) : pV(apPage) {}
            PagePtr(const PagePtr& arOther) : pV(arOther.pV) {}
            ~PagePtr() {}

            operator void*() const { return pV; }
            operator const void*() const { return pV; }
            operator bool() const { return pV != 0; }
            bool operator!() const { return pV == 0; }
            bool operator==(const void* apOther) const { return pV == apOther; }
            bool operator!=(const void* apOther) const { return pV != apOther; }
            bool operator==(const PagePtr& arOther) const { return pV == arOther.pV; }
            bool operator!=(const PagePtr& arOther) const { return pV != arOther.pV; }
            PagePtr& operator=(void* apPage) { pV = apPage; return *this; }
            PagePtr& operator=(const PagePtr& arOther) { pV = arOther.pV; return *this; }

            void* pV;  // 00
        };

        struct Cursor
        {
            struct PageEntry
            {
                PageEntry() : pPage(0), uiPageIndex(0) {}
                PageEntry(const PageEntry& arOther) : pPage(arOther.pPage), uiPageIndex(arOther.uiPageIndex) {}
                ~PageEntry() {}

                PagePtr pPage;               // 00
                unsigned __int64 uiPageIndex;  // 08
            };

            Cursor() : uiDepth(0)
            {
                memset(uiPosA, 0, sizeof(uiPosA));
            }
            ~Cursor() {}

            PageEntry PageA[DepthC];    // 000
            unsigned int uiPosA[DepthC];  // 070
            unsigned int uiDepth;         // 08c
        };

        BPTree(TPager* apPager) : pFPol(apPager), pRoot(nullptr), uiRootPageIndex(0), uiActive(0), uiDepth(0)
        {
            void* pPage = nullptr;
            unsigned int uiCount = 0;
            bool bAcquired = pFPol->AcquireRoot(pPage, uiRootPageIndex, uiCount);
            pRoot = pPage;
            if (uiCount != 0)
                *TPolicy::QFlagsAddr(pPage) = 0x80000000;
            uiDepth += bAcquired;
        }
        ~BPTree();

        bool CursorGoto(Cursor& arCursor, const typename TPolicy::KeyType& arKey) const;
        bool CursorGetAt(const Cursor& arCursor, typename TPolicy::EntryType& arEntry) const;
        bool CursorRemoveAt(Cursor& arCursor, typename TPolicy::EntryType& arEntry);

        TPager* pFPol;                // 00
        PagePtr pRoot;                // 08
        unsigned __int64 uiRootPageIndex;  // 10
        unsigned int uiActive;        // 18
        unsigned int uiDepth;         // 1c
    };
}

namespace BSTextureArray
{
    class PagerType : public BSBTreeFile::MemoryPager
    {
    public:
        PagerType() : MemoryPager(0, 2048) {}
        ~PagerType();
    };

    class MasterTextureDB : public BSTSingletonSDM<MasterTextureDB, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        struct Entry
        {
            Entry() { pValue = nullptr; memset(&Key, 0, sizeof(Key)); }

            const Entry& operator=(const Entry& arOther)
            {
                Key = arOther.Key;
                pValue = arOther.pValue;
                return *this;
            }

            Info Key;               // 00
            MasterTexture* pValue;  // 10
        };

        MasterTextureDB();
        ~MasterTextureDB();

        BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<Entry, Info, 2048>, 7>::Cursor Cursor;                                  // 008
        Entry LocalEntry;                                                                                                            // 098
        PagerType Pg;                                                                                                                // 0b0
        BSBTreeFile::BPTree<PagerType, BSBTreeFile::PGFSEDL<Entry, Info, 2048>, 7> Tr;                                              // 0b8
        BSTArray<NiPointer<MasterTexture>, BSTArrayHeapAllocator> PermanentMasterA;                                                  // 0d8
        BSTArray<MasterTexture*, BSTArrayHeapAllocator> PendingMappingsA;                                                          // 0f0
        BSSpinLock Lock;                                                                                                             // 108
        unsigned int uiTotalTextures;                                                                                                // 110
    };
}

BSTextureArray::MasterTextureDB::MasterTextureDB() : Tr(&Pg)
{
    Lock.owningThread = 0;
    Lock.lockCount = 0;
    Lock;
    uiTotalTextures = 0;
}
}   // namespace f4m_141ce81c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
