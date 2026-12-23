// src/f4staging/f4blk_140600000_4_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <new>

// @f4 0x140604280
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140604280 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSIntToType and BSCRC32::CRC)
template <int N>
struct BSIntToType {};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiInit);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<4>)
    {
        unsigned int uiHash;
        GenerateCRC(uiHash, reinterpret_cast<const unsigned int&>(arData), auiSeed);
        return uiHash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (24 bytes)
    struct Slider
    {
        BSFixedString pMorphNamesA[2];
        const unsigned int uiUniqueID;

        explicit Slider(unsigned int auiID) : uiUniqueID(auiID) {}

        unsigned int QUniqueID() const
        {
            return uiUniqueID;
        }

        static void* operator new(size_t auiSize) throw()
        {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }
    };
}

// src: PC_PDB_2019 (BSTScatterTable / BSTHashMap)
template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    inline unsigned int operator()(const TKey& arKey) const
    {
        return BSCRC32::CRC(arKey);
    }
};

struct BSTScatterTableDefaultKVStorage {};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const TKey& arKey, const TValue& arValue)
        : Key(arKey), Value(arValue), pNext(apNext)
    {}

    TKey Key;
    TValue Value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    size_t uiReserved;
    TEntry* pEntries;
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, unsigned int NMinCap>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> EntryType;
    typedef THashPolicy HashPolicy;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
struct BSTScatterTableKernel
{
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& arKey, const ValueType& arValue)
    {
        new (apEntry) EntryType(apNext, arKey, arValue);
    }

    EntryType* GetNewEntry(EntryType* apEntries)
    {
        EntryType* pFreeEntry = nullptr;
        if (this->uiFreeCount)
        {
            do
            {
                this->uiFreeOffset = (this->uiFreeOffset - 1) & (this->uiSize - 1);
                EntryType* pCandidate = &apEntries[this->uiFreeOffset];
                if (!pCandidate->pNext)
                    pFreeEntry = pCandidate;
            } while (!pFreeEntry);
            --this->uiFreeCount;
        }
        return pFreeEntry;
    }

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apEntries, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue,
        TPreviousValueFunctor& arPreviousValue);

    unsigned int uiReserved;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiFreeOffset;
    EntryType* pSentinel;
};

template <class TTraits>
template <class TPreviousValueFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apEntries, unsigned int auiHash, const KeyType& arKey,
    const ValueType& arValue, TPreviousValueFunctor& arPreviousValue)
{
    if (!apEntries || !this->uiSize)
        return false;

    EntryType* pBucket = &apEntries[auiHash & (this->uiSize - 1)];
    if (!pBucket->pNext)
    {
        ConstructEntry(pBucket, this->pSentinel, arKey, arValue);
        --this->uiFreeCount;
        return true;
    }

    EntryType* pEntry = pBucket;
    do
    {
        if (pEntry->Key == arKey)
        {
            arPreviousValue(pEntry->Value);
            pEntry->Value = arValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    EntryType* pFreeEntry = GetNewEntry(apEntries);
    if (!pFreeEntry)
        return false;

    const unsigned int uiHomeHash = typename TTraits::HashPolicy()(pBucket->Key);
    EntryType* pHome = &apEntries[uiHomeHash & (this->uiSize - 1)];
    if (pBucket == pHome)
    {
        ConstructEntry(pFreeEntry, pBucket->pNext, arKey, arValue);
        pBucket->pNext = pFreeEntry;
    }
    else
    {
        EntryType* pPrevious = pHome;
        while (pPrevious && pPrevious->pNext != pBucket && pPrevious->pNext != this->pSentinel)
            pPrevious = pPrevious->pNext;
        if (memcpy_s(pFreeEntry, sizeof(EntryType), pBucket, sizeof(EntryType)) != 0)
            return false;
        pPrevious->pNext = pFreeEntry;
        ConstructEntry(pBucket, this->pSentinel, arKey, arValue);
    }
    return true;
}

template <class TTraits>
struct BSTScatterTableBase : public BSTScatterTableKernel<TTraits>
{
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    typename TTraits::AllocatorType Allocator;

    __forceinline bool SetAtImpl(const KeyType& arKey, const ValueType& arValue)
    {
        NoOpPreviousValueFunctor previousValue;
        return SetAtImpl(arKey, arValue, previousValue);
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& arKey, const ValueType& arValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = typename TTraits::HashPolicy()(arKey);
        while (!this->SetAt(this->Allocator.pEntries, uiHash, arKey, arValue, arPreviousValue))
            this->Rehash();
        return true;
    }

private:
    void Rehash();
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<
        BSTScatterTableTraits<
            TKey,
            TValue,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<TKey>,
            BSTScatterTableHeapAllocator<
                BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage>
            >,
            8
        >
    >
{
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    void* pPad00;
    TTable<TKey, TValue> Table;

    __forceinline bool SetAt(const TKey& arKey, const TValue& arValue)
    {
        return Table.SetAtImpl(arKey, arValue);
    }
};

// src: PC_PDB_2019 (TESRace, 1752 bytes; MorphSliders at +0x648)
class TESRace : public TESForm
{
public:
    BGSCharacterMorph::Slider& CreateMorphSlider(unsigned int auiSpecifyID);

    uint64_t unk020; uint64_t unk028;                                            // TESFullName (+0x020)
    uint64_t unk030; uint64_t unk038; uint64_t unk040;                           // TESDescription (+0x030)
    uint64_t unk048; uint64_t unk050;                                            // TESSpellList (+0x048)
    uint64_t unk058; uint64_t unk060;                                            // BGSSkinForm (+0x058)
    uint64_t unk068; uint64_t unk070;                                            // BGSBipedObjectForm (+0x068)
    uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090;          // BGSKeywordForm (+0x078)
    uint64_t unk098; uint64_t unk0a0;                                            // BGSAttackDataForm (+0x098)
    uint64_t unk0a8; uint64_t unk0b0;                                            // BGSPropertySheet (+0x0a8)
    uint64_t unk0b8;                                                             // BGSPreloadable (+0x0b8)
    uint64_t pSkeletonModel[12];                                                 // +0x0c0 (96 B)
    uint64_t pSkeletonChargenModel[12];                                          // +0x120 (96 B)
    uint64_t Data[32];                                                           // +0x180 (256 B)
    float fClampFaceGeoValue;                                                    // +0x280
    float fClampFaceGeoValue2;                                                   // +0x284
    uint64_t pBodyTextureModels[12];                                             // +0x288 (96 B)
    uint64_t pBehaviorGraph[12];                                                 // +0x2e8 (96 B)
    BSFixedString pRootBehaviorGraphName[2];                                     // +0x348 (16 B)
    BSFixedString pBehaviorGraphProjectName[2];                                  // +0x358 (16 B)
    void* pDefaultVoiceType[2];                                                  // +0x368 (16 B)
    void* pBodyPartData;                                                         // +0x378
    uint64_t SoundTagComponent;                                                  // +0x380
    uint64_t AttachParents[3];                                                   // +0x388 (24 B)
    BSFixedString cFormEditorID;                                                 // +0x3a0
    void* pBloodImpactMaterial;                                                  // +0x3a8
    void* pDismemberBlood;                                                       // +0x3b0
    void* pMeatCapTextureSet;                                                    // +0x3b8
    void* pMeatCollarTextureSet;                                                 // +0x3c0
    void* pCorpseOpenSound;                                                      // +0x3c8
    void* pCorpseCloseSound;                                                     // +0x3d0
    BSFixedString cBipedObjectNameA[32];                                         // +0x3d8 (256 B)
    void* pBipedObjectConditionA[32];                                            // +0x4d8 (256 B)
    uint64_t EquipSlotArray[3];                                                  // +0x5d8 (24 B)
    unsigned int uiValidEquipTypes;                                              // +0x5f0
    unsigned int unk5f4;                                                         // +0x5f4
    void* pUnarmedWeapon;                                                        // +0x5f8
    TESRace* pMorphRace;                                                         // +0x600
    TESRace* pArmorParentRace;                                                   // +0x608
    void* pDialogueQuest;                                                        // +0x610
    uint64_t SpeedOverrideA[3];                                                  // +0x618 (24 B)
    uint64_t pPhonemeTargetsA[3];                                                // +0x630 (24 B)
    BSTHashMap<unsigned int, BGSCharacterMorph::Slider*, BSTDefaultScatterTable> MorphSliders; // +0x648 (48 B)
    void* pBaseMoveTypesA[4];                                                    // +0x678 (32 B)
    void* pFaceRelatedData[2];                                                   // +0x698 (16 B)
    void* pBodyMorphData[2];                                                     // +0x6a8 (16 B)
    uint64_t HairColorLookupTexture[2];                                          // +0x6b8 (16 B)
    uint64_t HairColorLookupTextureExt[2];                                       // +0x6c8 (16 B)
};

// src: PC_PDB_2019 0x140604280
BGSCharacterMorph::Slider& TESRace::CreateMorphSlider(unsigned int auiSpecifyID)
{
    // Q14: copy auiSpecifyID at entry so its home slot is available for NoOpPreviousValueFunctor
    unsigned int uiID = auiSpecifyID;
    BGSCharacterMorph::Slider* pslider = new BGSCharacterMorph::Slider(uiID);
    MorphSliders.SetAt(pslider->QUniqueID(), pslider);
    return *pslider;
}
}   // namespace f4m_140604280
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
