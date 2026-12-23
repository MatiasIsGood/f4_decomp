// src/f4staging/f4blk_140cc0000_4_f2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "TESForm.h"

// @f4 0x140cc4250
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140cc4250 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140cc4250 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

class TESObjectREFR;
class BGSSoundDescriptor;

// src: PDB 1.10.155 (class template BSPointerHandle: the handle base and the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (class BSISoundDescriptor: the descriptor interface and its nested resolution data)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: PDB 1.10.155 (class BSISoundCategory: the category interface)
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

// src: PDB 1.10.155 (class BSISoundOutputModel: the output model interface)
class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
};

// src: PDB 1.10.155 (class BGSSoundDescriptorForm: the TESForm and descriptor bases, the member; the size, 0x30)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
    BGSSoundDescriptor* pImpl;  // 28
};

// src: PDB 1.10.155 (class TESFullName: the form component base, the size, 0x10; the name string is one gap)
class TESFullName : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (class BGSSoundCategory: the bases and the members; the size, 0x78)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    BGSSoundCategory* pParentCategory;  // 38
    BGSSoundCategory* pSliderCategory;  // 40
    float fVolumeMult;  // 48
    float fSnapshotMult;  // 4C
    float fCurrCompressionMult;  // 50
    float fFullyCompressedMult;  // 54
    float fFrequencyMult;  // 58
    float fMinFrequencyMult;  // 5C
    unsigned int uiAppFlags;  // 60
    unsigned short usAttenuation[6];  // 64
    unsigned short usStateFlags;  // 70
    unsigned short usStaticMult;  // 72
    unsigned short usDefaultMenuValue;  // 74
};

// src: PDB 1.10.155 (class BGSSoundOutput: the bases, the nested types, the members and the mode enumeration; the size, 0x50)
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    struct DynamicAttenuationCharacteristics;
    struct SpeakerArrays;

    enum SPEAKER_OUTPUT_MODE
    {
        USES_HRTF = 0,
        USES_SPEAKER_BIAS = 1,
        COUNT = 2
    };

    DynamicAttenuationCharacteristics* pAttenuation;  // 28
    SpeakerArrays* pSpeakerOutputArrays;  // 30
    class BGSAudioEffectChain* pEffectChain;  // 38
    unsigned int uiFlags;  // 40
    SPEAKER_OUTPUT_MODE eMode;  // 44
    unsigned short uiStaticAttenuation;  // 48
};

// src: PC_PDB_2019 0x141ac8360 (SetOutputModel), 0x141ac8310 (SetSoundCategory),
// 0x141ac8150 (IsPlaying), 0x141ac81a0 (IsPaused), 0x141ac8450 (SetVolume),
// 0x141ac89f0 (FadeInPlay), 0x141ac8a60 (FadeOutAndRelease); src: PDB 1.10.155 (members; IsValid under its placeholder)
class BSSoundHandle
{
public:
    // BSSoundHandle::IsValid (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_141ac81f0() const;

    bool IsPlaying() const;
    bool IsPaused() const;
    void SetSoundCategory(const BSISoundCategory*, unsigned short);
    void SetOutputModel(const BSISoundOutputModel*);
    bool SetVolume(float);
    bool FadeInPlay(unsigned short);
    bool FadeOutAndRelease(unsigned short);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: its instance derives from HandleDetail::AsKeyStorage, which holds
// the key and the value with QKey and QValue; they are written in this struct)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.iBits, 0);
        return uiHash;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey().iBits == aKey.iBits)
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

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PC_PDB_2019 0x141aca5d0 (GetSoundHandle); src: PDB 1.10.155 (the size, 0x238; the members are one gap)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& FUN_141ac9a70();

    bool GetSoundHandle(BSSoundHandle&, const BSISoundDescriptor&, float, unsigned int, BSISoundDescriptor::ExtraResolutionData*);

    unsigned char unknown000[0x238];
};

namespace BGSAudio
{
    // BGSAudio::QRadioStaticSound (src: PDB 1.10.155): the shared map has no name at this address.
    const BGSSoundDescriptorForm* FUN_14082fab0();
    // BGSAudio::QPipboyRadioSoundCategory (src: PDB 1.10.155): the shared map has no name at this address.
    BGSSoundCategory* FUN_14082fb30();
    // BGSAudio::QWorldRadioSoundCategory (src: PDB 1.10.155): the shared map has no name at this address.
    BGSSoundCategory* FUN_14082fb50();
    // src: PC_PDB_2019 0x14082fa80
    unsigned short QRadioStaticAttackTimeMS();
}

// src: PC_PDB_2019 0x140cc4880
// `anonymous namespace'::SetSoundPositionFromReceiver (src: PDB 1.10.155): the shared map's name carries the game's anonymous-namespace hash, which this file cannot spell, so the call goes by its placeholder.
void FUN_140cc4880(BSSoundHandle&, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);

namespace
{
    struct RangeInfo;

    struct ReceiverData;

    // pPipboyReceiver (src: PDB 1.10.155), a global the shared map does not name
    extern ReceiverData* DAT_145a6be30;

    // src: PDB 1.10.155 (struct ReceiverData: the members; the size, 0x60)
    struct ReceiverData
    {
        void UpdateStaticHandle(float afStaticLevel);

        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;  // 30
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRcvrRef;  // 38
        const BGSSoundOutput* pOutputModel;  // 40
        float fTunedFreq;  // 48
        float fCurrFreq;  // 4C
        float fVolume;  // 50
        float fLastTotalStatic;  // 54
        float fFreqStatic;  // 58
        bool bEnabled;  // 5C
        bool NoStatic;  // 5D
    };
}

void ReceiverData::UpdateStaticHandle(float afStaticLevel)
{
    if (afStaticLevel > 0.0f)
    {
        if (!hStatic.FUN_141ac81f0())
        {
            const BGSSoundDescriptorForm* pDescriptor = BGSAudio::FUN_14082fab0();
            if (pDescriptor)
            {
                BGSSoundCategory* pCategory = this == DAT_145a6be30 ? BGSAudio::FUN_14082fb30() : BGSAudio::FUN_14082fb50();
                BSAudioManager::FUN_141ac9a70().GetSoundHandle(hStatic, static_cast<const BSISoundDescriptor&>(*pDescriptor), 0.0f, 0x10, 0);
                if (this != DAT_145a6be30)
                    FUN_140cc4880(hStatic, hRcvrRef);
                hStatic.SetSoundCategory(pCategory ? static_cast<const BSISoundCategory*>(pCategory) : 0, 0);
                hStatic.SetOutputModel(pOutputModel ? static_cast<const BSISoundOutputModel*>(pOutputModel) : 0);
            }
        }

        if (hStatic.FUN_141ac81f0() && !hStatic.IsPlaying() && !hStatic.IsPaused())
        {
            fLastTotalStatic = afStaticLevel;
            hStatic.SetVolume(afStaticLevel);
            hStatic.FadeInPlay(BGSAudio::QRadioStaticAttackTimeMS());
        }
        else if (afStaticLevel != fLastTotalStatic)
        {
            fLastTotalStatic = afStaticLevel;
            hStatic.SetVolume(afStaticLevel);
        }
    }
    else if (hStatic.FUN_141ac81f0())
    {
        hStatic.FadeOutAndRelease(BGSAudio::QRadioStaticAttackTimeMS());
    }
}
}   // namespace f4m_140cc4250
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
