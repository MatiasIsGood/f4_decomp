// src/f4staging/f4blk_140cc0000_4_o2_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include <string.h>

// @f4 0x140cc4c30
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140cc4c30 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the lambda target, its parameter, and the class, base, member, method, parameter
// and enumerator names, the closures' members and layouts; untouched ranges are gaps named by their offset)

class TESObjectREFR;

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

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: its instance derives from HandleDetail::AsKeyStorage, which holds
// the key and the value with QKey and QValue; they are written in this struct)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    TLookupKey QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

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

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    TLookup QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the functor, ConditionalRemoveAt and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the extract-value functor: its member, its constructor taking the value store and its call operator)
    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(ValueType* apValueStore) : pValueStore(apValueStore) {}

        bool operator()(const KeyType&, const ValueType& arValue) const
        {
            *pValueStore = arValue;
            return true;
        }

        ValueType* pValueStore;
    };

    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor)
    {
        bool bRemoved = false;
        if (apTable)
        {
            EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            EntryType* pPrevious = 0;
            if (pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey().iBits == arKey.iBits && arFunctor(pEntry->QKey(), pEntry->QValue()))
                    {
                        bRemoved = true;
                        EntryType* pNext = pEntry->pNext;
                        if (pNext == pTerminator)
                        {
                            if (pPrevious)
                                pPrevious->pNext = pTerminator;
                            pEntry->pNext = 0;
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                        break;
                    }
                    pPrevious = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }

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

class lambda_d6be22a3b775f4dd5537def9b5f44290;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, GetAtImpl, RemoveAtImpl and the member template ForEachImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        // Q14: begin() is the only caller that reaches this constructor, so the arm for the end position is never run;
        // its shape (the end pointer stored first, then copied) still decides which registers the inlined loop gets.
        ConstIterator(const BSTScatterTableBase* apParent, bool abBegin) : pCurr(0), pEnd(0)
        {
            if (apParent->pTable)
            {
                pEnd = apParent->pTable + apParent->uiSize;
                if (abBegin)
                {
                    pCurr = apParent->pTable;
                    while (IsEmptySlot())
                        ++pCurr;
                }
                else
                {
                    pCurr = pEnd;
                }
            }
        }
        // Q14: pEnd is a plain pointer so that the parent constructor can copy it into pCurr.
        ConstIterator(EntryType* apCurr, EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        EntryType* pEnd;
    };

    ConstIterator begin() const { return ConstIterator(this, true); }
    // Q14: the end position is built from the two-pointer constructor (the second pointer is never read) rather than
    // from the parent constructor above: the ternary keeps the null store after the non-null arm, where the game has it.
    ConstIterator end() const { return ConstIterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const
    {
        ConstIterator iter = begin();
        ConstIterator iterEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (iter != iterEnd)
        {
            if (eResult != BSContainer::Continue)
                break;
            eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
            ++iter;
        }
    }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

    bool RemoveAtImpl(const KeyType& aKey, ValueType& aValue)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchExtractValueFunctor functor(&aValue);
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

public:
    EntryType* pTable;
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt, RemoveAt and the member template ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }

    bool RemoveAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) { return this->RemoveAtImpl(aKey, aValue); }

    template <class TFunctor>
    void ForEach(const TFunctor& aFunctor) const
    {
        this->ForEachImpl(aFunctor);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PC_PDB_2019 0x141ac88c0 (Release); src: PDB 1.10.155 (class BSSoundHandle: the members and the default constructor; IsValid under its placeholder)
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    // BSSoundHandle::IsValid (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_141ac81f0() const;

    bool Release(bool abImmediate);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

class BGSSoundOutput;

namespace
{
    // src: PDB 1.10.155 (struct RangeInfo: the synced member; the size, 0x40; untouched ranges are gaps named by their offset)
    struct RangeInfo
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint32_t unk38;
        uint8_t unk3c;
        bool IsSynced;  // 3d
        uint8_t unk3e;
        uint8_t unk3f;
    };

    struct ReceiverData;
    struct TransmitterData;

    // src: PDB 1.10.155 (struct SceneChannel: the nested handles, the members; the size, 0x40)
    struct SceneChannel
    {
        // src: PDB 1.10.155 (struct Handles: the members; the size, 0x10)
        struct Handles
        {
            BSSoundHandle hVoice;  // 00
            BSSoundHandle hMusic;  // 08
        };

        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, Handles, BSTDefaultScatterTable> ReceiverMap;  // 00
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PrimaryReceiver;                                          // 30
        unsigned int uiSoundID;                                                                                                     // 34
        float fDesiredDuration;                                                                                                   // 38
        bool bSoundQueued;                                                                                                        // 3c
    };

    // src: PDB 1.10.155 (struct ReceiverData: the members; the size, 0x60)
    struct ReceiverData
    {
        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;                                                                                                      // 30
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRcvrRef;                                                  // 38
        const BGSSoundOutput* pOutputModel;                                                                                         // 40
        float fTunedFreq;                                                                                                           // 48
        float fCurrFreq;                                                                                                            // 4c
        float fVolume;                                                                                                              // 50
        float fLastTotalStatic;                                                                                                     // 54
        float fFreqStatic;                                                                                                          // 58
        bool bEnabled;                                                                                                              // 5c
        bool NoStatic;                                                                                                              // 5d
    };

    // src: PDB 1.10.155 (struct TransmitterData: the members; the size, 0x40)
    struct TransmitterData
    {
        BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> SceneMap;  // 00
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;            // 30
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRepeaterSource; // 34
        float fFreq;                                                                     // 38
        unsigned short usRegCount;                                                       // 3c
        bool bPlayerDetected;                                                            // 3e
    };
}

// src: PDB 1.10.155 (the closure's member in its order and kind, its constructor and its call operator with its parameters): the lambda inside
// StopHandlesForReceiver's lambda, which removes the receiver from one scene channel's receiver map and releases the removed channel's sounds
class lambda_d6be22a3b775f4dd5537def9b5f44290
{
public:
    lambda_d6be22a3b775f4dd5537def9b5f44290(ReceiverData& aarRcvrData) : arRcvrData(aarRcvrData) {}

    BSContainer::ForEachResult operator()(unsigned int, SceneChannel* apChannel) const
    {
        SceneChannel::Handles handles;
        if (apChannel->ReceiverMap.RemoveAt(arRcvrData.hRcvrRef, handles))
        {
            if (handles.hMusic.FUN_141ac81f0())
                handles.hMusic.Release(false);
            if (handles.hVoice.FUN_141ac81f0())
                handles.hVoice.Release(false);
        }
        return BSContainer::Continue;
    }

    ReceiverData& arRcvrData;
};

// src: PDB 1.10.155 (the closure's member in its order and kind, its call operator with its parameters): StopHandlesForReceiver's lambda,
// which removes the receiver from every scene channel of a transmitter and clears the receiver's synced state for that transmitter
class lambda_cfe156acb178deb52b9705221a9fccdd
{
public:
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& __formal, TransmitterData* apTransData) const;

    ReceiverData& arRcvrData;
};

// src: PC_PDB_2019 0x140cc4c30 (the lambda's call operator)
BSContainer::ForEachResult lambda_cfe156acb178deb52b9705221a9fccdd::operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& __formal, TransmitterData* apTransData) const
{
    apTransData->SceneMap.ForEach(lambda_d6be22a3b775f4dd5537def9b5f44290(arRcvrData));

    RangeInfo* pRangeInfo = 0;  // Q14: holds the range entry found in the receiver's range map, kept for the bytes (the PDB lists no such local)
    if (arRcvrData.RangeMap.GetAt(apTransData->hRef, pRangeInfo))
        pRangeInfo->IsSynced = false;
    return BSContainer::Continue;
}
}   // namespace f4m_140cc4c30
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
