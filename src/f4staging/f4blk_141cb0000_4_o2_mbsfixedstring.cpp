// src/f4staging/f4blk_141cb0000_4_o2_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141cb4150
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141cb4150 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class NiTexture : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(unsigned int size) const;
    void Deallocate(void* ptr) const;
};

namespace BSTextureStreamer {
    struct TextureModifyBatchNoLimit;
}

template <class T, class TAlloc, unsigned int N>
class BSTObjectArena : public TAlloc {
    friend struct BSTextureStreamer::TextureModifyBatchNoLimit;

public:
    struct Page {
        T items[N];
        Page* pNext;
    };

    void RemoveHeadPage(Page* pPage, Page*& rpNextPage, bool bDeallocate) {
        Page* pNext = rpNextPage;
        if (pPage == pAllocPage) {
            pCurAlloc = NULL;
            pFront = NULL;
            ppTailNext = &pHead;
            pAllocPage = NULL;
        } else {
            pFront = pNext->items;
        }
        if (bDeallocate) {
            TAlloc::Deallocate(pPage);
            pHead = pNext;
        } else {
            rpNextPage = pFreePages;
            pFreePages = pHead;
            pHead = pNext;
        }
    }

    __forceinline void Clear(bool bDeallocate) {
        if (uiSize != 0) {
            do {
                pFront->~T();
                Page* pPage = pHead;
                ++pFront;
                if (pFront >= pPage->items + N) {
                    RemoveHeadPage(pPage, pPage->pNext, bDeallocate);
                }
            } while (--uiSize != 0);
        }
        while (pHead != NULL) {
            Page* pNext = pHead->pNext;
            if (pHead == pAllocPage) {
                pCurAlloc = NULL;
                pFront = NULL;
                ppTailNext = &pHead;
                pAllocPage = NULL;
            } else {
                pFront = (T*)pNext;
            }
            pHead->pNext = pFreePages;
            pFreePages = pHead;
            pHead = pNext;
        }
        ppTailNext = &pHead;
        pAllocPage = NULL;
        pCurAlloc = NULL;
        pFront = NULL;
        if (bDeallocate) {
            while (pFreePages) {
                Page* pNext = pFreePages->pNext;
                TAlloc::Deallocate(pFreePages);
                pFreePages = pNext;
            }
        }
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTailNext;
    Page* pAllocPage;
    Page* pFreePages;
    T* pCurAlloc;
    T* pFront;
    unsigned int uiSize;
};

namespace BSTextureDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    template <class T, class TArgs>
    class Entry : public EntryBase {
    };

    template <class T>
    class EntryQueue {
    public:
        void Push(T* pEntry);
        uint64_t queueWords[3];
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TTraits>
    class EntryDB {
    public:
        typedef Entry<NiPointer<NiTexture>, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

        enum { kQueueCount = 64 };

        void Release(EntryType* pEntry) {
            if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
                unsigned int uiIndex = uiActiveQueue + 63;
                uiIndex &= 0x3F;
                ReleaseQueues[uiIndex].Push(pEntry);
            }
        }

        EntryQueue<EntryType>& GetReleaseQueue(const unsigned int& ruiIndex) {
            return ReleaseQueues[ruiIndex];
        }

        uint8_t baseStorage[0x22700];
        EntryQueue<EntryType> ReleaseQueues[64];
        volatile unsigned int uiActiveQueue;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        ~RHandleType();
        TEntry* pEntry;
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
    template <class TEntry, class TDB>
    inline RHandleType<TEntry, TDB>::~RHandleType() {
        if (pEntry) {
            DAT_1458d0800->Release(pEntry);
        }
    }
}

namespace BSGraphics {
    struct TextureHeader {
        uint8_t headerStorage[0x78];
    };
}

namespace BSTextureStreamer {
    enum TextureRequestType {
        TRT_LOAD = 0
    };

    template <class T>
    struct NativeDesc {
        T Header;
        BSFixedString Name;
    };

    struct TextureRequest {
        TextureRequest(bool bEscalated) throw();   // Q14: no-throw keeps the placement-new tail call
        __forceinline ~TextureRequest() throw() {}   // Q14: no-throw keeps the inlined arena destruction free of an exception frame

        NativeDesc<BSGraphics::TextureHeader> Desc;
        unsigned int uiUncompressedSizesA[4];
        unsigned __int64 uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        BSResource::RHandleType<
            BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BSTextureDB::DBTraits>
        > Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
        volatile unsigned int* puiUserTag;
        void* pInputBuffer;
        unsigned int uiMinLODOrSlice;
        unsigned int uiPriority;
        unsigned int uiReqID;
        unsigned int uiTotalLoadSize;
        volatile unsigned int uiIoTag;
        unsigned int uiIoTagValue;
        unsigned short usFirstDesiredChunk;
        unsigned short usLastDesiredChunk;
        TextureRequestType eType;
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bEscalated;
        bool bQueueAllocated;
        bool bNeedTagSignal;
        bool bDegradeInProgress;
    };

    struct TextureModifyBatch {
        virtual ~TextureModifyBatch();
        uint64_t batchMembers[2];
    };

    struct TextureModifyBatchNoLimit : public TextureModifyBatch {
    private:
        virtual TextureRequest* AllocRequest();

    public:
        BSTObjectArena<TextureRequest, BSTObjectArenaHeapAlloc, 512> TextureRequestArena;
        TextureRequest* pAvailRequests;
        TextureRequest* pPendingDegradeRequests;
        bool bCleanupPassPending;
    };
}

// src: PC_PDB_2019 0x141cb4150
BSTextureStreamer::TextureRequest* BSTextureStreamer::TextureModifyBatchNoLimit::AllocRequest() {
    TextureRequest* pResult = NULL;
    if (bCleanupPassPending) {
        TextureRequest* pRequest = pPendingDegradeRequests;
        while (pRequest && !pRequest->bDegradeInProgress) {
            pPendingDegradeRequests = pRequest->pAuxBatchLink;
            pRequest->pAuxBatchLink = NULL;
            pRequest = pPendingDegradeRequests;
        }
        if (!pPendingDegradeRequests) {
            TextureRequestArena.Clear(false);
            pAvailRequests = NULL;
        }
        bCleanupPassPending = false;
    }

    if (pPendingDegradeRequests && !pPendingDegradeRequests->bDegradeInProgress) {
        pResult = pPendingDegradeRequests;
        pPendingDegradeRequests = pResult->pAuxBatchLink;
    } else if (pAvailRequests) {
        pResult = pAvailRequests;
        pAvailRequests = pResult->pAuxBatchLink;
    } else {
        void* pMem = TextureRequestArena.Reserve();
        if (pMem) {
            pResult = new (pMem) TextureRequest(false);
        }
    }
    return pResult;
}
}   // namespace f4m_141cb4150
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
