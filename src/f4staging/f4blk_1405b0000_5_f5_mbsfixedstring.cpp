// src/f4staging/f4blk_1405b0000_5_f5_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x1405b5dc0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1405b5dc0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405b5dc0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and template argument names and layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

class BGSHeadPart;
class BSFaceGenNiNode;
class BGSTextureSet;
class TESRace;
class BSFaceGenManager;

// src: PDB 1.10.155 (struct BSCRC32 namespace function and its parameters)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

template <int TypeValue>
struct BSIntToType
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its parameter)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};

struct BSTScatterTableDefaultKVStorageBase
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members Key and Value)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage : BSTScatterTableDefaultKVStorageBase
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;
    TStored Value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the members, FindEntry, GetOccupied and their parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    static EntryType* GetOccupied(EntryType* apCurr, const EntryType* apEnd)
    {
        while (apCurr < apEnd && apCurr->pNext == 0)
            ++apCurr;
        return apCurr;
    }

    const EntryType* FindEntry(const EntryType* apTable, unsigned int auiHash, const KeyType& arKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + (auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the base over the kernel, its ConstIterator and Iterator
// and their members and operators, GetAt, begin and end and their parameters, the member pTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}

        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot()) ++pCurr;
            }
        }

        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do { ++pCurr; } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() {}
        Iterator(EntryType* apTable, unsigned int auiSize) : ConstIterator(apTable, auiSize) {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}

        EntryType* operator->() const { return this->pCurr; }
        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        const EntryType* pEntry = this->FindEntry(pTable, this->Hash(arKey), arKey);
        if (pEntry)
        {
            arOut = pEntry->Value;
            return true;
        }
        return false;
    }

    ConstIterator begin() const { return ConstIterator(pTable, this->uiSize); }
    ConstIterator end() const { return ConstIterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }
    Iterator begin() { return Iterator(pTable, this->uiSize); }
    Iterator end() { return Iterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }

    EntryType* pTable;
};

template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage<TLookup, TStored>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt, GetKey, GetValue, begin and end and their parameters)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::ConstIterator ConstIterator;
    typedef typename TTraits::TableType::Iterator Iterator;

    bool GetAt(const typename TTraits::KeyType& arKey, typename TTraits::ValueType& arOut) const
    {
        return TTraits::TableType::GetAt(arKey, arOut);
    }
    void GetKey(const ConstIterator& arIter, typename TTraits::KeyType& arKey) const { arKey = arIter.pCurr->Key; }
    void GetValue(const ConstIterator& arIter, typename TTraits::ValueType& arValue) const { arValue = arIter.pCurr->Value; }

    ConstIterator begin() const { return TTraits::TableType::begin(); }
    ConstIterator end() const { return TTraits::TableType::end(); }
};

template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class BGSLocalizedString, the size 8)
class BGSLocalizedString
{
public:
    unsigned char unknown000[0x8];
};

namespace BGSCharacterMorph
{
    // src: PDB 1.10.155 (struct Preset: members Name, cMorph, pTextureSet, cFlags and uiID; the size, 0x20)
    struct Preset
    {
        BGSLocalizedString Name;
        BSFixedString cMorph;
        BGSTextureSet* pTextureSet;
        unsigned char cFlags;
        unsigned char unknown019[0x3];
        unsigned int uiID;
    };

    // src: PDB 1.10.155 (struct Slider: members pMorphNamesA and uiUniqueID; the size, 0x18)
    struct Slider
    {
        BSFixedString pMorphNamesA[2];
        unsigned int uiUniqueID;
        unsigned char unknown014[0x4];
    };
}

// src: PDB 1.10.155 (class TESRace: GetMorphPreset and GetMorphSlider and their parameters)
class TESRace
{
public:
    BGSCharacterMorph::Preset* GetMorphPreset(unsigned int auiID) const;
    BGSCharacterMorph::Slider* GetMorphSlider(unsigned int auiID) const;
};

// src: PDB 1.10.155 (class BSFaceGenManager: ApplyCharGenMorphToHeadPart and its parameters)
class BSFaceGenManager
{
public:
    void ApplyCharGenMorphToHeadPart(BSFaceGenNiNode* apHeadNode, BGSHeadPart* apHeadPart, const BSFixedString& arsMorphName, float afModifierValue);
};

// BSFaceGenManager's singleton pointer (src: PDB 1.10.155), the QInstancePtr static of
// BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>, which the shared map does not name
extern BSFaceGenManager* DAT_1458d0880;

// src: PDB 1.10.155 (class TESNPC: the virtual destructor, ApplyAllCustomizationMorphs and its parameters, the
// members at their offsets; the size, 0x308)
class TESNPC
{
public:
    virtual ~TESNPC();

    void ApplyAllCustomizationMorphs(BGSHeadPart* apHeadPart, BSFaceGenNiNode* apHeadNode) const;

    unsigned char unknown008[0x1b0];
    TESRace* pFormRace;
    unsigned char unknown1c0[0x138];
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pMorphSliderValues;
    unsigned char unknown300[0x8];
};

// For every morph slider value the NPC carries, apply the matching customization morph to the head part: a preset
// names its morph directly, with the value stored for the preset's own slider; otherwise the slider's morph for the
// value's sign (the other sign's when that one is unnamed) is applied with the value's magnitude.
void TESNPC::ApplyAllCustomizationMorphs(BGSHeadPart* apHeadPart, BSFaceGenNiNode* apHeadNode) const
{
    BGSHeadPart*& rHeadPart = apHeadPart; // Q14: reference to the head part parameter, kept for the bytes (644 B with it, 645 B without: the parameter is stored and reloaded elsewhere; the PDB lists no such local)
    TESRace* pRace = pFormRace;
    TESRace*& rRace = pRace; // Q14: reference to the race local, kept for the bytes (644 B either way, but without it the race local gets a stack-relative store instead of the frame-base-relative one in the first instructions; the PDB lists no such local)
    if (pRace == 0)
        return;

    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pSliderValues = pMorphSliderValues;
    if (pSliderValues == 0)
        return;

    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>::ConstIterator iter = pSliderValues->begin();
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>::ConstIterator iterEnd = pSliderValues->end();
    while (iter != iterEnd)
    {
        unsigned int uiID = iter.pCurr->Key;
        float fValue = iter.pCurr->Value;

        BGSCharacterMorph::Preset* pPreset = rRace->GetMorphPreset(uiID);
        if (pPreset)
        {
            unsigned int uiPresetID = pPreset->uiID;
            float fPresetValue = 0.0f;
            if (pMorphSliderValues)
                pMorphSliderValues->GetAt(uiPresetID, fPresetValue);
            DAT_1458d0880->ApplyCharGenMorphToHeadPart(apHeadNode, rHeadPart, pPreset->cMorph, fPresetValue);
        }
        else
        {
            const char* pcMorphName = 0;
            BGSCharacterMorph::Slider* pSlider = pFormRace ? pFormRace->GetMorphSlider(uiID) : 0;
            if (pSlider)
            {
                pcMorphName = (fValue >= 0.0f ? pSlider->pMorphNamesA[1] : pSlider->pMorphNamesA[0]).QString();
                if (pcMorphName == 0 || *pcMorphName == '\0')
                {
                    if (fValue < 0.0f)
                        pcMorphName = pSlider->pMorphNamesA[1].QString();
                    else
                        pcMorphName = pSlider->pMorphNamesA[0].QString();
                }
            }
            BSFixedString cMorphName(pcMorphName);
            if (cMorphName.QLength() != 0)
                DAT_1458d0880->ApplyCharGenMorphToHeadPart(apHeadNode, rHeadPart, cMorphName, fabsf(fValue));
        }
        ++iter;
    }
}
}   // namespace f4m_1405b5dc0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
