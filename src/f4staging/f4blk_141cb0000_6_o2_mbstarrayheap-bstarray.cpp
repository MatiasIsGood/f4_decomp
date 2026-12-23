// src/f4staging/f4blk_141cb0000_6_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include <intrin.h>

// @f4 0x141cb69b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141cb69b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141cb69b0 (function name, parameters and the local)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class NiTexture;
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    void* pData;  // 00
};
class NiAVObject;
class NiNode;
class NiDefaultAVObjectPalette;

namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader()
        {
            uiHeight = 0;
            uiWidth = 0;
            uiMipCount = 0;
            uiFormat = 0;
            uiFlags = 0;
            uiTilemode = 0;
        }

        unsigned short uiHeight;   // 00
        unsigned short uiWidth;    // 02
        unsigned char uiMipCount;  // 04
        unsigned char uiFormat;    // 05
        unsigned char uiFlags;     // 06
        unsigned char uiTilemode;  // 07
    };
}

namespace BSResource
{
    struct FileID
    {
        FileID()
        {
            uiFile = 0;
            uiExt = 0;
        }

        unsigned int uiFile;  // 00
        unsigned int uiExt;   // 04
    };

    struct ID : FileID
    {
        ID() { uiDir = 0; }

        unsigned int uiDir;  // 08
    };

    template <class T> class Entry;
    namespace Archive2
    {
        struct ClearRegistryEvent;
        class RegisteredEvent;
    }
    struct NameFoundEvent;

    enum ErrorCode
    {
        EC_NONE = 0
    };

    // src: PDB 1.10.155 (members, IncRef, DecRef and their parameters; the destructor in slot 0): the reference
    // count sits in the upper bits of the flags (steps of 0x1000), lowered with a compare-exchange loop
    class StreamBase
    {
    public:
        virtual ~StreamBase();

        unsigned int IncRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags + 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int uiTotalSize;  // 08
        unsigned int uiFlags;      // 0c
    };

    // src: PDB 1.10.155 (base)
    class Stream : public StreamBase
    {
    };
}

// src: PDB 1.10.155 (the enumeration, the enumerators the code uses and the surrounding values)
enum MEM_CONTEXT
{
    MC_FILE_MODELDB = 0x10,
    MC_FILE_TEXTUREDB = 0x11,
    MC_RESOURCE_TEXTURE = 0x2a
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does
// not name
extern __declspec(thread) MEM_CONTEXT DAT_1467347b4;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's
// memory context is set for the scope and the old one put back at its end
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_1467347b4;
        DAT_1467347b4 = memContext;
    }
    void Leave() { DAT_1467347b4 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;  // 00
};

// src: PDB 1.10.155 (the destructor in slot 0; the other slots by their offset, the two the game calls named)
class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
    virtual void* unknown008();
    virtual void* unknown010();
    virtual void* unknown018();
    virtual void* unknown020();
    virtual void* unknown028();
    virtual void* unknown030();
    virtual void* unknown038();
    virtual void* unknown040();
    virtual void* unknown048();
    virtual void* unknown050();
    virtual void* unknown058();
    virtual void ConvertBSTriShapeToBSDynamicTriShape(NiNode*, NiDefaultAVObjectPalette*) = 0;
    virtual void ApplyMaterials(NiAVObject*) = 0;
    virtual void SetTriShapeStreamDynamicFlags(unsigned int) = 0;
    virtual void* CreateParticleShape() = 0;
    virtual void* IncRefParticleShape() = 0;
    virtual void* DecRefParticleShape() = 0;
    virtual void* unknown090();
    virtual void* unknown098();
    virtual void* unknown0a0();
    virtual void* unknown0a8();
    virtual void* unknown0b0();
    virtual void* unknown0b8();
    virtual void* unknown0c0();
    virtual void* unknown0c8();
    virtual void* unknown0d0();
    virtual void* unknown0d8();
    virtual void CreateStreamingTexture(NiTexture*, const void*, void*) = 0;
    virtual bool ReadStreamingTextureData(NiTexture*, void*) = 0;
    virtual bool CreateStreamingTextureArraySlice(NiTexture*, const void*, void*, unsigned int) = 0;
    virtual bool ReadStreamingTextureDataToArraySlice(NiTexture*, void*, unsigned int) = 0;
    virtual void* unknown0f8();

    static IRendererResourceManager* pInstance;
};

// IRendererResourceManager::pInstance (src: PDB 1.10.155), a static member the shared map does not name
extern IRendererResourceManager* DAT_145c08f08;

// src: PDB 1.10.155 (the destructor and virtual slot 1; the size, 0x50)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    static bool bAllowAffinityS;

    unsigned char unknown008[0x48];
};

namespace BSTextureStreamer
{
    class Manager;
}

// src: PDB 1.10.155 (the class template, from its instance with the Manager argument (the parameter names are
// ours); the size, 0x1)
template <class T0, class T1>
struct BSTSDMTraits
{
    unsigned char unknown000[0x1];
};

template <class T0>
struct BSTSingletonSDMOpStaticBuffer
{
    BSTSingletonSDMOpStaticBuffer(const BSTSingletonSDMOpStaticBuffer<T0>&);
    BSTSingletonSDMOpStaticBuffer();
    ~BSTSingletonSDMOpStaticBuffer();
    const BSTSingletonSDMOpStaticBuffer<T0>& operator=(const BSTSingletonSDMOpStaticBuffer<T0>&);

    unsigned char unknown000[0x1];
};

template <class T0>
struct BSTSingletonSDMBase : public T0, private BSTSingletonSDMOpStaticBuffer<BSTextureStreamer::Manager>
{
    BSTSingletonSDMBase(const BSTSingletonSDMBase<T0>&);
    BSTSingletonSDMBase();
    ~BSTSingletonSDMBase();
    const BSTSingletonSDMBase<T0>& operator=(const BSTSingletonSDMBase<T0>&);

    unsigned char unknown000[0x1];
};

template <class T0, template <class> class T1>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
    BSTSingletonSDM();
    BSTSingletonSDM(const BSTSingletonSDM<T0, T1>&);
    ~BSTSingletonSDM();

    unsigned char unknown000[0x1];
};

// src: PDB 1.10.155 (the constructor, the destructor and the member; the size, 0x8)
class BSEventFlag
{
public:
    BSEventFlag(bool abManual, bool abInitialState, const char* apName);
    ~BSEventFlag();

    void* hEvent;  // 00
};

template <class T> class BSTEventSource;

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (the class template, the constructor, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end,
// operator[] and QSize)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() {}

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int QSize() const { return size; }
};

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0; src: PDB 1.10.155 (its members)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;  // 00
    unsigned int uiLock;          // 04
};

namespace BSBTreeFile
{
    class MemoryPager
    {
    protected:
        MemoryPager(unsigned int auiPageCount, unsigned int auiPageSize);
        ~MemoryPager();

    public:
        void DeallocatePage(void* apPage);

        unsigned int uiPageSize;  // 00
    };
}

namespace BSTextureStreamer
{
    class Pager : public BSBTreeFile::MemoryPager
    {
    public:
        Pager(unsigned int auiPageCount);
        ~Pager();
    };
}

// src: PDB 1.10.155 (the class template, from its instance with the TextureHeader and NativeDesc arguments
// (the parameter names are ours), the nested node types, QFlagsAddr, QActiveCount and SetActiveCount)
namespace BSBTreeFile
{
    template <class T0, unsigned int I0>
    struct PageBasics
    {
        struct InteriorNode
        {
            T0 KeyA[204];                    // 000
            unsigned __int64 uiPageIndexA[205];  // 990
        };

        template <class T1>
        struct LeafOf
        {
        };

        static unsigned int* QFlagsAddr(void* apPage) { return reinterpret_cast<unsigned int*>(static_cast<char*>(apPage) + 0xffc); }
        static unsigned int QActiveCount(const InteriorNode* apNode) { return *QFlagsAddr(const_cast<InteriorNode*>(apNode)) & 0x7fffffff; }
        static void SetActiveCount(InteriorNode* apNode, unsigned int auiCount) { *QFlagsAddr(apNode) = auiCount | 0x80000000; }
    };

    template <class T0, class T1, unsigned int I0>
    struct PGFSEDL : public PageBasics<T1, I0>
    {
        struct LeafNode
        {
            T0 EntryA[30];  // 000
        };

        static unsigned int QActiveCount(const LeafNode* apNode) { return *PageBasics<T1, I0>::QFlagsAddr(const_cast<LeafNode*>(apNode)) & 0x7fffffff; }
        static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) { *PageBasics<T1, I0>::QFlagsAddr(apNode) = auiCount | 0x80000000; }
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        TextureDescHeader()
        {
            ucDataFileIndex = 0;
            ucChunkCount = 0;
            usChunkOffset = 0;
        }

        BSResource::ID ID;                      // 00
        unsigned char ucDataFileIndex;      // 0c
        unsigned char ucChunkCount;         // 0d
        unsigned short usChunkOffset;    // 0e
    };

    struct ChunkDesc
    {
        ChunkDesc()
        {
            uiDataFileOffset = 0;
            uiSize = 0;
            uiUncompressedSize = 0;
            usMipFirst = 0;
            usMipLast = 0;
        }

        unsigned __int64 uiDataFileOffset;  // 00
        unsigned int uiSize;                // 08
        unsigned int uiUncompressedSize;    // 0c
        unsigned short usMipFirst;          // 10
        unsigned short usMipLast;           // 12
        unsigned int uiPadding;                 // 14
    };

    template <class T0>
    struct NativeDesc : public TextureDescHeader
    {
        const NativeDesc& operator=(const NativeDesc& arRhs) throw();

        T0 Info;                // 10
        ChunkDesc ChunkA[4];    // 18
        BSFixedString StreamName;  // 78
    };
}

namespace BSBTreeFile
{
    template <class T0, class T1, unsigned int I0>
    class BPTree : public T1
    {
    public:
        class PagePtr
        {
        public:
            void* pV;  // 00
        };

        struct Cursor
        {
            struct PageEntry
            {
                PageEntry() { pPage.pV = 0; uiPageIndex = 0; }

                PagePtr pPage;               // 00
                unsigned __int64 uiPageIndex;  // 08
            };

            Cursor()
            {
                // Q14: the positions are cleared in two halves for the bytes. One memset of the whole array
                // is emitted as a call under these flags; the game clears it inline with eight 8-byte stores.
                memset(uiPosA, 0, sizeof(uiPosA) / 2);
                memset(uiPosA + 8, 0, sizeof(uiPosA) / 2);
                uiDepth = 0;
            }

            PageEntry PageA[16];     // 000
            unsigned int uiPosA[16];  // 100
            unsigned int uiDepth;    // 140
        };

        struct NOOPFunctor
        {
        };

        BPTree(T0* apPager);
        ~BPTree();

        bool CursorGoto(Cursor& arCursor, const BSResource::ID& arKey) const throw();

        T0* pFPol;                  // 00
        PagePtr pRoot;              // 08
        unsigned __int64 uiRootPageIndex;  // 10
        unsigned int uiActive;      // 18
        unsigned int uiDepth;       // 1c
    };
}

// src: PDB 1.10.155 (the class template, from its instances with the Pager and TextureHeader arguments (the
// parameter names are ours), the constructor, the destructor, static members, members at their offsets, the
// size, 0xc60; the NameTable member is a gap here)
namespace BSTextureIndex
{
    template <class T0, class T1>
    class Index
    {
    public:
        class CursorWithEntry : public BSBTreeFile::BPTree<T0, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<T1>, BSResource::ID, 4096>, 16>::Cursor
        {
        public:
            CursorWithEntry() { E.usChunkOffset = 0x18; }

            BSTextureStreamer::NativeDesc<T1> E;  // 148
        };

        class Reader : public CursorWithEntry
        {
        public:
            Reader(Index& arIndex) : Lock(arIndex.RWLock), rIndex(arIndex) {}
            ~Reader() throw()
            {
                if (uiDepth != 0)
                {
                    unsigned int i = uiDepth - 1;
                    do
                    {
                        PageA[i].uiPageIndex = 0;
                        uiPosA[i] = 0;
                    } while (i-- != 0);
                    uiDepth = 0;
                }
            }

            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> Lock;  // 1c8
            Index& rIndex;                                                // 1d0
        };

        Index(T0* apPager);
        ~Index();

        static const unsigned int MaxDataFilesC;

        unsigned char unknown000[0xc38];
        BSBTreeFile::BPTree<T0, BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<T1>, BSResource::ID, 4096>, 16> Tr;  // c38
        BSReadWriteLock RWLock;  // c58
    };
}

namespace BSTextureStreamer
{
    // src: PDB 1.10.155 (the enumeration, the enumerators)
    enum TextureRequestType
    {
        TRT_MODIFY = 0,
        TRT_ARRAY_LOAD = 1,
        TRT_FULL_LOAD = 2,
        TRT_UPGRADE_LOAD = 3,
        TRT_TOTAL = 4
    };

    struct PreloadState
    {
        void* pInputBuffer;   // 00
        char* pInputPos;      // 08
        char* pShadowPos;     // 10
        void* pShadowBuffer;  // 18
    };

    class StreamDetailI
    {
    public:
        virtual ~StreamDetailI();
        virtual void SetAllocators(void* (*akAlloc)(void*, unsigned int, unsigned int), void (*akFree)(void*)) = 0;
        virtual void SetTotalOut(unsigned int auiTotalOut) = 0;
        virtual void SetAvailableIn(unsigned int auiAvailableIn) = 0;
        virtual void SetAvailableOut(unsigned int auiAvailableOut) = 0;
        virtual bool InputAvailable() const = 0;
        virtual void SetInputBuffer(void* apBuffer) = 0;
        virtual bool InitStream() = 0;
        virtual void Uninitialize() = 0;
        virtual bool Reset() = 0;
        virtual unsigned __int64 GetTotalOut() const = 0;
        virtual void SetOutputBuffer(void* apBuffer) = 0;
        virtual bool Inflate() = 0;

        bool isSoftware;  // 08
    };

    struct Stream
    {
        Stream(BSEventFlag* apEventFlag);

        StreamDetailI* pStreamDetail;               // 00
        const ChunkDesc* pChunkA;                   // 08
        const unsigned int* puiUncompressedSizesA;  // 10
        PreloadState* pPreload;                     // 18
        void* pRead;                                // 20
        BSEventFlag* pEventFlag;                    // 28
        void* pShadowBuffer;                        // 30
        unsigned int uiShadowBufferSize;            // 38
        unsigned int uiShadowAvail;                 // 3c
        unsigned int uiChunkCount;                  // 40
        unsigned int uiCurrentChunk;                // 44
        unsigned int uiCurrentMip;                  // 48
        unsigned int uiFirstAvailChunk;             // 4c
        unsigned int uiLastAvailChunk;              // 50
        unsigned char unknown054[0x4];
    };

    struct TextureRequest
    {
        NativeDesc<BSGraphics::TextureHeader> Desc;  // 00
        unsigned int uiUncompressedSizesA[4];        // 80
        unsigned __int64 uiParentAndBlack;           // 90
        TextureRequest* pLeft;                       // 98
        TextureRequest* pRight;                      // a0
        TextureRequest** ppRoot;                     // a8
        TextureRequest* pNext;                       // b0
        TextureRequest* pAuxBatchLink;               // b8
        unsigned __int64 Handle;                     // c0
        unsigned __int64 spTexture;                  // c8
        BSFixedString* pName;                        // d0
        unsigned int* puiUserTag;           // d8
        void* pInputBuffer;                          // e0
        unsigned int uiMinLODOrSlice;                // e8
        unsigned int uiPriority;                     // ec
        unsigned int uiReqID;                        // f0
        unsigned int uiTotalLoadSize;                // f4
        unsigned int uiIoTag;               // f8
        unsigned int uiIoTagValue;                   // fc
        unsigned short usFirstDesiredChunk;          // 100
        unsigned short usLastDesiredChunk;         // 102
        TextureRequestType eType;                    // 104
        bool bForceSRGB;                             // 108
        bool bAllowDegrade;                          // 109
        bool bEscalated;                             // 10a
        bool bQueueAllocated;                        // 10b
        bool bNeedTagSignal;                         // 10c
        bool bDegradeInProgress;                     // 10d
        unsigned char unknown10e[0x2];
    };

    enum BSEventNotifyControl
    {
    };

    class Manager : public BSThread,
                    public BSTEventSink<BSResource::NameFoundEvent>,
                    public BSTEventSink<BSResource::Archive2::RegisteredEvent>,
                    public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
                    public BSTSingletonSDM<BSTextureStreamer::Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        Manager();

        virtual ~Manager();
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*);
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent& arEvt, BSTEventSource<BSResource::Archive2::RegisteredEvent>*);
        virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvt, BSTEventSource<BSResource::NameFoundEvent>*);

        bool GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc);

        unsigned char unknown068[0x98d10];
        StreamDetailI* pThreadZStream;  // 98d80 (std::unique_ptr, the pointer member)
        void* pThreadShadowBuffer;      // 98d88
        TextureRequest* pRootRequest;   // 98d90
        TextureRequest* pLowestRequest; // 98d98
        BSEventFlag HasWork;            // 98da0
        BSEventFlag AnyTextureComplete; // 98da8
        BSReadWriteLock StreamArrayLock;      // 98db0
        unsigned char unknown98db8[0x8];      // 98db8 (the pager)
        BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;  // 98dc0
        unsigned char unknown99a20[0x30];
        bool bRun;                    // 99a50
        bool bThreadActive;           // 99a51
        unsigned char unknown99a52[0x2e];
    };
}

// src: PC_PDB_2019 0x141cb69b0
namespace BSTextureStreamer
{
    inline bool LoadEntry(BSTextureIndex::Index<Pager, BSGraphics::TextureHeader>::Reader& arReader, unsigned int auiLevel)
    {
        BSBTreeFile::PGFSEDL<NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode* pLeaf = reinterpret_cast<BSBTreeFile::PGFSEDL<NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::LeafNode*>(arReader.PageA[auiLevel].pPage.pV);
        unsigned int uiPos = arReader.uiPosA[auiLevel];
        bool bValid = uiPos < BSBTreeFile::PGFSEDL<NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::QActiveCount(pLeaf);
        if (bValid)
            arReader.E = pLeaf->EntryA[uiPos];
        return bValid;
    }
}

bool BSTextureStreamer::Manager::GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc)
{
    BSTextureIndex::Index<Pager, BSGraphics::TextureHeader>::Reader rdr(Tr);
    auto& rTree = Tr.Tr;
    bool bFound = rTree.CursorGoto(rdr, arID) && rdr.uiDepth == rTree.uiDepth && LoadEntry(rdr, rTree.uiDepth - 1);
    if (bFound)
        arDesc = rdr.E;
    return bFound;
}
}   // namespace f4m_141cb69b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
