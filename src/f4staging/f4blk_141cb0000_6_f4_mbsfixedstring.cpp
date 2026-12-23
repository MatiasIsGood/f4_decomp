// src/f4staging/f4blk_141cb0000_6_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"

// @f4 0x141cb6650
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141cb6650 {
// src: PC_PDB_2019 0x141cb6650
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;   // 0x00
        unsigned int unk04;    // 0x04
    };

    struct ID : FileID
    {
        unsigned int uiDir;    // 0x08
    };
}

namespace BSTextureStreamer
{
    // one streamed chunk of a texture
    struct ChunkDesc
    {
        ChunkDesc() : unk00(0), unk08(0), unk10(0) {}
        unsigned long long unk00;   // 0x00
        unsigned long long unk08;   // 0x08
        unsigned int unk10;         // 0x10
    };

    // the head of a native texture description: its ID and where the chunk array starts
    struct TextureDescHeader
    {
        TextureDescHeader(unsigned short aunk0E) : unk00(0), unk08(0), unk0C(0), unk0D(0), unk0E(aunk0E) {}
        unsigned long long unk00;   // 0x00
        unsigned int unk08;         // 0x08
        unsigned char unk0C;        // 0x0C
        unsigned char unk0D;        // 0x0D: the chunk count
        unsigned short unk0E;       // 0x0E
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        // Q14: __forceinline keeps the inlined construction (header zero, four chunk descriptions, the name) in ExistsIn
        __forceinline NativeDesc() : TextureDescHeader(0), unk10(0), chunks(), unkName() { unk0E = sizeof(ChunkDesc); }
        const NativeDesc& operator=(const NativeDesc& arRhs);

        unsigned long long unk10;    // 0x10
        ChunkDesc chunks[4];         // 0x18
        BSFixedString unkName;       // 0x78
    };

    class Pager;
}

namespace BSBTreeFile
{
    // the on-page format: EntryType values of one leaf page (T2 bytes), keyed by KeyType
    template <class T0, class T1, unsigned int T2>
    struct PGFSEDL
    {
        typedef T0 EntryType;
        typedef T1 KeyType;

        struct LeafNode
        {
            T0 unk00[(T2 - 4) / sizeof(T0)];          // 0x000: the entries, sizeof(T0) each
            unsigned char unkTail[(T2 - 4) % sizeof(T0)];   // up to the count
            unsigned int uiCount;                     // 0xFFC: bit 31 marks an interior node

            unsigned int QCount() const { return uiCount & 0x7FFFFFFF; }
        };
    };

    template <class T0, class T1, unsigned int T2>
    class BPTree
    {
    public:
        struct PageEntry
        {
            typename T1::LeafNode* pPage;   // 0x0
            unsigned long long uiPageID;    // 0x8
        };

        struct Cursor
        {
            // Q14: __forceinline keeps the loop and the zeroing inlined in ExistsIn; the two 32-byte clears stand for
            // one memset of uiPosA (a single 64-byte call is not expanded by the compiler)
            __forceinline Cursor()
            {
                PageEntry* e = PageA;
                for (int i = (int)T2 - 1; i >= 0; i--)
                {
                    e->pPage = 0;
                    e->uiPageID = 0;
                    e++;
                }
                memset(uiPosA, 0, 32);
                memset(uiPosA + 8, 0, 32);
                uiDepth = 0;
            }

            PageEntry PageA[T2];        // 0x000
            unsigned int uiPosA[T2];    // 0x100
            unsigned int uiDepth;       // 0x140
        };

        struct CursorWithEntry
        {
            // Q14: __forceinline keeps both members' construction inlined in ExistsIn
            __forceinline CursorWithEntry() : cursor(), entry() {}

            Cursor cursor;                          // 0x000
            typename T1::EntryType entry;           // 0x148
        };

        void* pPager;                          // 0x00
        typename T1::LeafNode* pRoot;          // 0x08
        unsigned long long uiRootPageID;       // 0x10
        unsigned int unk18;                    // 0x18
        unsigned int uiDepth;                  // 0x1C

        bool CursorGoto(Cursor& aCursor, const typename T1::KeyType& aKey) const;

        // the leaf page and the position the cursor rests on; false when it rests nowhere
        // Q14: an inline helper returning the position test gives the setb/test/je shape of the inlined check
        bool QCursorLeafPos(const Cursor& aCursor, const typename T1::LeafNode*& apLeaf, unsigned int& auiPos) const
        {
            if (aCursor.uiDepth != uiDepth)
                return false;
            apLeaf = aCursor.PageA[uiDepth - 1].pPage;
            auiPos = aCursor.uiPosA[uiDepth - 1];
            return auiPos < apLeaf->QCount();
        }

        bool CursorGetAt(Cursor& aCursor, typename T1::EntryType& aEntry) const
        {
            const typename T1::LeafNode* pLeaf;
            unsigned int uiPos;
            if (QCursorLeafPos(aCursor, pLeaf, uiPos))
            {
                aEntry = pLeaf->unk00[uiPos];
                return true;
            }
            return false;
        }
    };
}

namespace BSTextureIndex
{
    template <class T0, class T1>
    class Index
    {
    public:
        typedef BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<T1>, BSResource::ID, 4096> Format;
        typedef BSBTreeFile::BPTree<T0, Format, 16> Tree;

        // a cursor over the tree that holds the index locked for reading while it lives
        struct CursorWithEntry : Tree::CursorWithEntry
        {
            // Q14: __forceinline keeps the construction (and with it the base class's) inlined in ExistsIn
            __forceinline CursorWithEntry(Index* aOwner)
            {
                pLock = &aOwner->lock;
                pLock->LockForRead();
                pOwner = aOwner;
            }

            ~CursorWithEntry()
            {
                // Q14: the counted loop with the depth reset inside the guard gives the game's loop shape
                if (cursor.uiDepth)
                {
                    unsigned int i = cursor.uiDepth - 1;
                    do
                    {
                        cursor.PageA[i].uiPageID = 0;
                        cursor.uiPosA[i] = 0;
                    } while (i-- > 0);
                    cursor.uiDepth = 0;
                }
                if (pLock)
                    pLock->UnlockRead();
            }

            BSReadWriteLock* pLock;             // 0x1C8
            Index* pOwner;                      // 0x1D0
        };

        unsigned char unk0000[0xC38];           // 0x000: the file index table
        Tree tree;                              // 0xC38
        BSReadWriteLock lock;                   // 0xC58
    };
}

namespace BSTextureStreamer
{
    class Manager
    {
    public:
        unsigned char unk0000[0x80];            // 0x0000: BSThread, the event sinks and the singleton base
        unsigned char unk0080[0x98480 - 0x80];  // 0x0080: RequestQueue
        unsigned char unk98480[0x98D80 - 0x98480];   // 0x98480: EscalateQueue
        void* pThreadZStream;                   // 0x98D80
        void* pThreadShadowBuffer;              // 0x98D88
        void* pRootRequest;                     // 0x98D90
        void* pLowestRequest;                   // 0x98D98
        void* HasWork;                          // 0x98DA0
        void* AnyTextureComplete;               // 0x98DA8
        BSReadWriteLock StreamArrayLock;        // 0x98DB0
        void* Pg;                               // 0x98DB8
        BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;   // 0x98DC0
        unsigned char unk99A20[0x99A50 - 0x99A20];   // 0x99A20: LooseTexturesToRemove
        bool bRun;                              // 0x99A50
        volatile bool bThreadActive;            // 0x99A51

        bool ExistsIn(BSResource::ID const& arID);
    };

    // the reader locks the texture index, walks to the ID and copies the entry it rests on
    bool Manager::ExistsIn(BSResource::ID const& arID)
    {
        typedef BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> TextureIndex;
        TextureIndex::CursorWithEntry rdr(&Tr);
        bool result = Tr.tree.CursorGoto(rdr.cursor, arID) && Tr.tree.CursorGetAt(rdr.cursor, rdr.entry);
        return result;
    }
}
}   // namespace f4m_141cb6650
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
