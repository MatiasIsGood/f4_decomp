// src/f4staging/f4blk_140040000_a_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>

// @f4 0x14004a8d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14004a8d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword
{
public:
    enum KeywordType
    {
        KT_ATTACH_POINT = 2
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

// BSScrapArray<T>: a BSTArray on the scrap-heap allocator.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }


    // Q14: stand-in for the array's inline remove at an index
    void RemoveFast(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Q14: stand-ins for the engine's inline array search (first index of a value, or all bits set)
template <class T, class V>
struct ArrayEqualFunctor
{
    bool operator()(const T& arItem, const V& arValue) const { return arItem == arValue; }
};

template <class T, class F, class V>
unsigned int Find(const BSScrapArray<T>& arArray, const V& arValue, unsigned int auiStartIndex, const F& arFunctor)
{
    const unsigned int uiCount = arArray.size;
    unsigned int uiResult = 0xFFFFFFFF;
    for (unsigned int i = auiStartIndex; i < uiCount && uiResult == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiResult = i;
    }
    return uiResult;
}

template <class T, class V>
unsigned int Find(const BSScrapArray<T>& arArray, const V& arValue, unsigned int auiStartIndex = 0)
{
    return Find(arArray, arValue, auiStartIndex, ArrayEqualFunctor<T, V>());
}

struct INSTANCE_FILTER
{
    unsigned int GetKeywordChance(BGSKeyword* apKeyword) const;

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

class BSDataBufferHeapAllocator
{
public:
    static void* Allocate(uint32_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

// One block header of a data buffer: the block's length and its id (255 ends the list).
struct BSDataBufferBlockHeader
{
    uint32_t uiLength : 24;
    uint32_t uiID : 8;
};

template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
    static void* operator new(size_t auiSize) { return Allocator::Allocate(static_cast<uint32_t>(auiSize)); }

    explicit BSTDataBuffer(uint32_t auiSize) : pBuffer(0), uiSize(0)
    {
        if (auiSize)
        {
            uiSize = auiSize;
            pBuffer = static_cast<char*>(Allocator::Allocate(uiSize + N * static_cast<uint32_t>(sizeof(BSDataBufferBlockHeader))));
            BSDataBufferBlockHeader* pHeader = GetHeaders();
            for (unsigned int i = 0; i < N; ++i)
            {
                if (pHeader)
                {
                    pHeader[i].uiLength = 0;
                    pHeader[i].uiID = 255;
                }
            }
        }
    }

    BSDataBufferBlockHeader* GetHeaders() const
    {
        return pBuffer ? reinterpret_cast<BSDataBufferBlockHeader*>(pBuffer + uiSize) : 0;
    }


    // Q14: stand-in for the buffer's inline block lookup (data pointer and element count by reference)
    template <class T>
    void GetBlock(unsigned char aucID, T*& arpData, uint32_t& auiCount) const
    {
        BSDataBufferBlockHeader* pHeader = GetHeaders();
        if (pHeader)
        {
            uint32_t uiOffset = 0;
            for (unsigned int i = 0; i < N; ++i, ++pHeader)
            {
                if (pHeader->uiID == aucID)
                {
                    arpData = reinterpret_cast<T*>(pBuffer + uiOffset);
                    auiCount = pHeader->uiLength / sizeof(T);
                    return;
                }
                if (pHeader->uiID == 255)
                    break;
                uiOffset += pHeader->uiLength;
            }
        }
        arpData = 0;
        auiCount = 0;
    }


    // Q14: public inline entry to the private block allocator the function calls
    template <class T>
    T* AllocateBlock(unsigned char aucID, uint32_t auiCount)
    {
        return reinterpret_cast<T*>(_AllocateBlock(aucID, static_cast<uint32_t>(auiCount * sizeof(T))));
    }

private:
    char* _AllocateBlock(unsigned char aucID, uint32_t auiSize);

public:
    char* pBuffer;
    uint32_t uiSize;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }


    // Q14: stand-in for the arena's inline add, written from the page handling the function shows
    Page* GetNewPage()
    {
        Page* pPage = pAvail;
        if (pPage)
            pAvail = pPage->pNext;
        else
            pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
        if (pPage)
        {
            pPage->pNext = 0;
            *ppTail = pPage;
            ppTail = &pPage->pNext;
            pCurr = pPage;
            return pPage;
        }
        pCurr = 0;
        return 0;
    }

    void* AllocateItem()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->kItems + N))
        {
            GetNewPage();
            pCurrAddPos = reinterpret_cast<char*>(pCurr->kItems);
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        ++Size;
        char* pItem = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pItem;
    }


    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template <unsigned int N>
struct BGSTypedKeywordValueArray
{
    unsigned short* pArray;
    unsigned int uiSize;
};

// The attach-parent component ('APPA') of a form.
class BGSAttachParentArray : public BaseFormComponent
{
public:
    BGSTypedKeywordValueArray<2> kKeywords;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;

        struct Instance
        {
            Mod* pMod;
            unsigned char ucIndex;
            bool bOptional : 1;
            bool bChildrenExclusive : 1;
        };
    }

    // One entry of an instance's object-index block.
    struct ObjectIndexData
    {
        unsigned int uiFormID;
        unsigned char ucIndex;
        unsigned char ucRank;
        unsigned char ucDisabled;
    };

    struct Property
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        static BSTDataBuffer<1, BSDataBufferHeapAllocator>* MakeInstance(
            const BSScrapArray<const Container*>& arContA,
            BSTObjectArena<Attachment::Instance, BSTObjectArenaScrapAlloc, 32>* apModsA,
            TESForm* apParentForm,
            const INSTANCE_FILTER& arFilter);
    };

    namespace Attachment
    {
        class Mod : public TESForm
        {
        public:
            // Q14: stand-in for the form-flag test the function inlines
            bool GetFormFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }

            static unsigned char CalculateModRank(TESForm* apParentForm, Mod& arMod, const INSTANCE_FILTER& arFilter, bool abEpic);

            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            Container kContainer;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            unsigned short usAttachPoint;
        };
    }
}

typedef BSTObjectArena<BGSMod::Attachment::Instance, BSTObjectArenaScrapAlloc, 32> ModInstanceArena;

extern BGSKeyword* DAT_1458d41d0;
extern BGSAttachParentArray* FUN_140154b60(TESForm* apForm, unsigned int auiComponentType);
extern unsigned int FUN_14004c8a0(BSScrapArray<const BGSKeyword*>& arArray, const BGSKeyword* const& arItem);
extern void FUN_14004baa0(const BGSMod::Attachment::Instance& arInstance, const INSTANCE_FILTER& arFilter,
                          BSScrapArray<BGSMod::Attachment::Instance>& arAttachmentA,
                          BSScrapArray<const BGSKeyword*>& arParentA,
                          BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentA,
                          BGSKeyword* apParentKeyword, int aiIndex);
extern void FUN_14004d200(BGSTypedKeywordValueArray<2>* apKeywords, const void* apFunctor);

// The functor passed to the keyword walk: it holds the array the parents are removed from.
struct RemoveParentFunctor
{
    RemoveParentFunctor(BSScrapArray<const BGSKeyword*>& arParentA) : rParentA(arParentA) {}

    BSScrapArray<const BGSKeyword*>& rParentA;
};

// src: PC_PDB_2019 0x14004a8d0
BSTDataBuffer<1, BSDataBufferHeapAllocator>* BGSMod::Container::MakeInstance(
    const BSScrapArray<const Container*>& arContA,
    ModInstanceArena* apModsA,
    TESForm* apParentForm,
    const INSTANCE_FILTER& arFilter)
{
    ModInstanceArena tmpUseModsA;
    ModInstanceArena* pModsA = apModsA;
    if (!pModsA)
    {
        BSScrapArray<Attachment::Instance> attachmentA;
        if (arContA.size)
        {
            BSScrapArray<const BGSKeyword*> parentA;
            if (apParentForm)
            {
                BGSAttachParentArray* pParents = FUN_140154b60(apParentForm, 'APPA');
                if (pParents)
                {
                    for (unsigned int i = 0; i < pParents->kKeywords.uiSize; ++i)
                    {
                        const BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pParents->kKeywords.pArray[i]);
                        if (pKeyword)
                            FUN_14004c8a0(parentA, pKeyword);
                    }
                }
            }
            BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> > usedparentA;
            for (unsigned int i = 0; i < arContA.size; ++i)
            {
                Attachment::Instance* pInstances;
                uint32_t uiCount;
                arContA[i]->GetBlock(0, pInstances, uiCount);
                for (uint32_t j = 0; j < uiCount; ++j)
                    FUN_14004baa0(pInstances[j], arFilter, attachmentA, parentA, usedparentA, 0, -1);
            }
            for (unsigned int i = 0; i < attachmentA.size;)
            {
                const Attachment::Instance& inst = attachmentA[i];
                const BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, inst.pMod->usAttachPoint);
                if (pKeyword)
                {
                    if (Find(parentA, pKeyword) == 0xFFFFFFFF)
                    {
                        TESForm* pModForm = inst.pMod;
                        BGSAttachParentArray* pParents = FUN_140154b60(pModForm, 'APPA');
                        RemoveParentFunctor kRemoveParent(parentA);
                        FUN_14004d200(&pParents->kKeywords, &kRemoveParent);
                        attachmentA.RemoveFast(i);
                        i = 0;
                        continue;
                    }
                }
                ++i;
            }
        }
        for (unsigned int i = 0; i < attachmentA.size; ++i)
        {
            // Q14: the buffer is read at the top of each pass, before the arena add
            const Attachment::Instance* pAttachments = static_cast<const Attachment::Instance*>(attachmentA.QBuffer());
            new (tmpUseModsA.AllocateItem()) Attachment::Instance(pAttachments[i]);
        }
        pModsA = &tmpUseModsA;
    }

    uint32_t uiContainerCount = 0;
    for (unsigned int i = 0; i < arContA.size; ++i)
    {
        Property* pProperties;
        uint32_t uiCount;
        arContA[i]->GetBlock(1, pProperties, uiCount);
        uiContainerCount += uiCount;
    }
    // Q14: the mods' count continues from the containers' total in a variable of its own
    uint32_t uiPropertyCount = uiContainerCount;
    for (ModInstanceArena::Iterator it = pModsA->begin(); it != pModsA->end(); ++it)
    {
        Property* pProperties;
        uint32_t uiCount;
        it->pMod->kContainer.GetBlock(1, pProperties, uiCount);
        uiPropertyCount += uiCount;
    }

    BSTDataBuffer<1, BSDataBufferHeapAllocator>* pInstance =
        new BSTDataBuffer<1, BSDataBufferHeapAllocator>(pModsA->Size * static_cast<uint32_t>(sizeof(ObjectIndexData)));
    ObjectIndexData* pIndexData = pInstance->AllocateBlock<ObjectIndexData>(0, pModsA->Size);
    bool bEpic = false;
    if (DAT_1458d41d0)
        bEpic = arFilter.GetKeywordChance(DAT_1458d41d0) != 0;
    int iExclusiveIndex = -1;
    for (ModInstanceArena::Iterator it = pModsA->begin(); it != pModsA->end(); ++pIndexData, ++it)
    {
        Attachment::Instance inst = *it;
        pIndexData->uiFormID = inst.pMod->GetFormID();
        // Q14: the index as one conditional expression
        pIndexData->ucIndex = static_cast<unsigned char>(iExclusiveIndex >= 0 ? iExclusiveIndex : inst.ucIndex);
        pIndexData->ucRank = Attachment::Mod::CalculateModRank(apParentForm, *inst.pMod, arFilter, bEpic);
        pIndexData->ucDisabled = 0;
        if (inst.bChildrenExclusive)
        {
            if (inst.pMod->GetFormFlag(7))
            {
                if (iExclusiveIndex == -1)
                    iExclusiveIndex = inst.ucIndex;
            }
            else
            {
                iExclusiveIndex = -1;
            }
        }
        else
        {
            iExclusiveIndex = -1;
        }
    }
    return pInstance;
}
}   // namespace f4m_14004a8d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
