// src/f4staging/f4blk_140cc0000_8_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140cc85d0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140cc85d0 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140cc85d0 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

class TESObjectREFR;
class BGSSoundOutput;
class BSActorPathingMessageQueue;
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template BSPointerHandle: the handle base and the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTSmartPointer: the stored pointer)
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 0x141ac8450 (SetVolume); src: PDB 1.10.155 (members; IsValid under its placeholder)
class BSSoundHandle
{
public:
    // BSSoundHandle::IsValid (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_141ac81f0() const;

    bool SetVolume(float);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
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

namespace
{
    // src: PDB 1.10.155 (struct RangeInfo: the members; the size, 0x40)
    struct RangeInfo
    {
        NiPoint3 LastTransLoc;  // 00
        NiPoint3 LastRcvrLoc;  // 0C
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;  // 18
        unsigned int LastTransParent;  // 20
        unsigned int LastRcvrParent;  // 24
        float LastRange;  // 28
        float fSignalLevel;  // 2C
        float fNextCheckCountdown;  // 30
        float BestRange;  // 34
        float BestSignalLevel;  // 38
        bool BestInOuterRadius;  // 3C
        bool IsSynced;  // 3D
        bool bInOuterRadius;  // 3E
        bool CurrentInteriorCanReceive;  // 3F
    };

    // src: PDB 1.10.155 (struct ReceiverData: the members; the size, 0x60)
    struct ReceiverData
    {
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

    // src: PC_PDB_2019 0x140cc3700 (UpdateMusicState); src: PDB 1.10.155 (struct SceneChannel: the nested Handles, the members; the size, 0x40)
    struct SceneChannel
    {
        // src: PDB 1.10.155 (struct SceneChannel::Handles: the members; the size, 0x10)
        struct Handles
        {
            BSSoundHandle hVoice;  // 00
            BSSoundHandle hMusic;  // 08
        };

        // SceneChannel::UpdateMusicState (src: PDB 1.10.155): the shared map's name carries the game's anonymous-namespace hash, which this file cannot spell, so the call goes by its placeholder.
        void FUN_140cc3700(BSSoundHandle&);

        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, Handles, BSTDefaultScatterTable> ReceiverMap;  // 00
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PrimaryReceiver;  // 30
        unsigned int uiSoundID;  // 34
        float fDesiredDuration;  // 38
        bool bSoundQueued;  // 3C
    };

    extern BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, ReceiverData*, BSTDefaultScatterTable> DAT_143789600;
}

// The lambda of RadioManager::Update, written out as the closure the compiler generates (its captures and its call operator).
struct lambda_b2753e73f6e329d8bb95ec5f82725d9a
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahTransRef;
    bool& bfoundValidMusic;
    SceneChannel*& apChannel;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, SceneChannel::Handles, bool&) const;
};

BSContainer::ForEachResult lambda_b2753e73f6e329d8bb95ec5f82725d9a::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiver, SceneChannel::Handles arhHandles, bool& arbRemoveRec) const
{
    bool bMusicValid = arhHandles.hMusic.FUN_141ac81f0();
    bool bVoiceValid = arhHandles.hVoice.FUN_141ac81f0();
    if (bMusicValid || bVoiceValid)
    {
        ReceiverData* pReceiver = 0;
        if (DAT_143789600.GetAt(ahReceiver, pReceiver))
        {
            RangeInfo* pRangeInfo = 0;
            if (pReceiver->RangeMap.GetAt(ahTransRef, pRangeInfo))
            {
                float fVolume = pReceiver->fVolume * pRangeInfo->BestSignalLevel;
                if (bVoiceValid)
                    arhHandles.hVoice.SetVolume(fVolume);
                if (bMusicValid)
                {
                    arhHandles.hMusic.SetVolume(fVolume);
                    if (!bfoundValidMusic)
                    {
                        bfoundValidMusic = true;
                        apChannel->FUN_140cc3700(arhHandles.hMusic);
                    }
                }
            }
        }
    }
    else
    {
        arbRemoveRec = true;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140cc85d0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
