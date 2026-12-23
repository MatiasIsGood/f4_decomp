// src/f4staging/f4blk_1406a0000_4_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "MemoryManager.h"

// @f4 0x1406a4140
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1406a4140 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, uint64_t auiData, unsigned int auiSeed);
}

// Q14: TESForm::GetFile, AddCompileIndex, and GetFormByNumericID are not yet declared in TESForm.h.
class TESFile;
extern "C"
{
    TESFile* FUN_140153690(TESForm* apForm, int aiIndex);   // TESForm::GetFile
    void FUN_1401549f0(unsigned int& auiFormID, TESFile* apFile);   // TESForm::AddCompileIndex
    TESForm* FUN_140152c90(unsigned int auiFormID);   // TESForm::GetFormByNumericID
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { next = 0; }

    TKey first;
    TValue second;
    BSTScatterTableEntry* next;
};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const TKey& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiHash;
    }
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiUnknown00;
    TEntry* pEntries;
};

template <class TKey, class TValue, class TStorage, class THash, class TAllocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef TKey Key;
    typedef TValue Value;
    typedef THash Hasher;
    typedef TAllocator Allocator;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> Entry;
};

template <class TTraits>
class BSTScatterTableKernel
{
public:
    typedef typename TTraits::Key Key;
    typedef typename TTraits::Value Value;
    typedef typename TTraits::Entry Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) const {}
    };

    unsigned int size() const { return uiSize - uiFree; }

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& arKey, const Value& arValue)
    {
        if (apEntry)
        {
            new (&apEntry->first) Key(arKey);
            new (&apEntry->second) Value(arValue);
            apEntry->next = apNext;
        }
    }

    Entry* GetNewEntry(Entry* apTable)
    {
        Entry* pFound = 0;
        if (uiFree)
        {
            unsigned int uiMask = uiSize - 1;
            do
            {
                uiLastFree = (uiLastFree - 1) & uiMask;
                if (!apTable[uiLastFree].next)
                    pFound = apTable + uiLastFree;
            } while (!pFound);
            --uiFree;
        }
        return pFound;
    }

    template <class TFunctor>
    bool SetAt(Entry* apTable, unsigned int auiHash, const Key& arKey, const Value& arValue, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        Entry* pEntry = apTable + (auiHash & (uiSize - 1));
        if (!pEntry->next)
        {
            ConstructEntry(pEntry, pSentinel, arKey, arValue);
            --uiFree;
            return true;
        }
        Entry* pCur = pEntry;
        do
        {
            if (pCur->first.pData == arKey.pData)
            {
                arFunctor(pCur->second);
                pCur->second = arValue;
                return true;
            }
            pCur = pCur->next;
        } while (pCur != pSentinel);

        Entry* pNew = GetNewEntry(apTable);
        if (!pNew)
            return false;

        Entry* pHome = apTable + (TTraits::Hasher::Hash(pEntry->first) & (uiSize - 1));
        if (pEntry == pHome)
        {
            ConstructEntry(pNew, pEntry->next, arKey, arValue);
            pEntry->next = pNew;
        }
        else
        {
            while (pHome->next != pEntry)
                pHome = pHome->next;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->next = pNew;
            ConstructEntry(pEntry, pSentinel, arKey, arValue);
        }
        return true;
    }

    bool RelocateEntry(Entry* apTable, unsigned int auiHash, const Entry& arEntry)
    {
        if (!apTable)
            return false;
        Entry* pEntry = apTable + (auiHash & (uiSize - 1));
        if (!pEntry->next)
        {
            memcpy_s(pEntry, sizeof(Entry), &arEntry, sizeof(Entry));
            pEntry->next = pSentinel;
            --uiFree;
            return true;
        }
        Entry* pNew = GetNewEntry(apTable);
        Entry* pHome = apTable + (TTraits::Hasher::Hash(pEntry->first) & (uiSize - 1));
        if (pEntry == pHome)
        {
            memcpy_s(pNew, sizeof(Entry), &arEntry, sizeof(Entry));
            pNew->next = pEntry->next;
            pEntry->next = pNew;
        }
        else
        {
            while (pHome->next != pEntry)
                pHome = pHome->next;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->next = pNew;
            memcpy_s(pEntry, sizeof(Entry), &arEntry, sizeof(Entry));
            pEntry->next = pSentinel;
        }
        return true;
    }

    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::Allocator
{
public:
    typedef BSTScatterTableKernel<TTraits> Kernel;
    typedef typename Kernel::Entry Entry;

    struct Iterator
    {
        Iterator() : pEntry(0), pEnd(0) {}
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator=(const Iterator& arIt)
        {
            if (this != &arIt)
            {
                pEntry = arIt.pEntry;
                pEnd = arIt.pEnd;
            }
            return *this;
        }
        Iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->next);
            return *this;
        }
        Iterator operator++(int)
        {
            Iterator kOld(*this);
            ++(*this);
            return kOld;
        }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        Entry* pTable = this->pEntries;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiSize;
            // Q14: repeated table check keeps the skip loop top-tested
            while (pTable && pEntry < pEnd && !pEntry->next)
                ++pEntry;
        }
        return Iterator(pEntry, pEnd);
    }
    Entry* end() const { return this->pEntries ? this->pEntries + this->uiSize : 0; }

    Iterator RemoveAtImpl(const Iterator& arIt)
    {
        Entry* pEntry = arIt.pEntry;
        Entry* pNext = pEntry;
        if (pEntry)
        {
            Entry* pVictim = pEntry->next;
            if (pVictim)
            {
                if (pVictim == this->pSentinel)
                {
                    Entry* pHome = this->pEntries + (TTraits::Hasher::Hash(pEntry->first) & (this->uiSize - 1));
                    if (pHome != pEntry)
                    {
                        while (pHome->next != pEntry)
                            pHome = pHome->next;
                        pHome->next = this->pSentinel;
                    }
                    pVictim = pEntry;
                    ++pNext;
                }
                else
                {
                    *pEntry = *pVictim;
                    if (pVictim < pEntry)
                        ++pNext;
                }
                pVictim->~Entry();
                ++this->uiFree;
            }
            // Q14: repeated entry check keeps the skip loop top-tested
            while (pEntry && pNext < arIt.pEnd && !pNext->next)
                ++pNext;
        }
        return Iterator(pNext, arIt.pEnd);
    }

    void SetAtImpl(const typename Kernel::Key& arKey, const typename Kernel::Value& arValue)
    {
        unsigned int uiHash = TTraits::Hasher::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            Rehash();
    }

private:
    void Rehash()
    {
        unsigned int uiOldSize = this->uiSize;
        Entry* pOldTable = this->pEntries;
        unsigned int uiNewSize = uiOldSize ? (uiOldSize * 2) : 8;
        Entry* pNewTable = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry) * uiNewSize, 0, false));
        this->uiSize = uiNewSize;
        this->uiFree = uiNewSize;
        this->pEntries = pNewTable;
        this->uiLastFree = uiNewSize;
        if (pNewTable)
        {
            for (unsigned int i = 0; i < uiNewSize; ++i)
                pNewTable[i].next = 0;
        }
        if (pOldTable)
        {
            for (unsigned int i = 0; i < uiOldSize; ++i)
            {
                if (pOldTable[i].next)
                    this->RelocateEntry(this->pEntries, TTraits::Hasher::Hash(pOldTable[i].first), pOldTable[i]);
            }
            MemoryManager::Instance().Deallocate(pOldTable, false);
        }
    }
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<TKey>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    typedef typename TTable<TKey, TValue>::Table Table;
    unsigned int size() const { return kTable.size(); }

    uint64_t uiUnknown00;
    Table kTable;
};

class SpellItem : public TESForm
{
};

class BGSKeyword : public TESForm
{
};

class BGSEquipSlot : public TESForm
{
};

struct AttackData
{
    uint64_t uiUnknown00;
    SpellItem* pAttackSpell;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    BGSKeyword* pAttackType;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
};

class BGSAttackData : public NiRefObject
{
public:
    BSFixedString Event;
    AttackData Data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

class TESRace;

class BGSAttackDataMap : public NiRefObject
{
public:
    bool HasAttackData(const BSFixedString& arEvent) const;
    void InitItem(TESForm* apOwner);

    BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable> AttackDataMap;
    TESRace* pDefaultDataRace;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
};

class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;
};

class BGSSkinForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;
};

class BGSKeywordForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

class BGSAttackDataForm : public BaseFormComponent
{
public:
    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm
{
};

// src: PC_PDB_2019 0x1406a4140
void BGSAttackDataMap::InitItem(TESForm* apOwner)
{
    if (pDefaultDataRace)
    {
        unsigned int uidefaultDataRaceID = (unsigned int)(uintptr_t)pDefaultDataRace;
        if (uidefaultDataRaceID && apOwner)
        {
            FUN_1401549f0(uidefaultDataRaceID, FUN_140153690(apOwner, -1));
            pDefaultDataRace = dynamic_cast<TESRace*>(FUN_140152c90(uidefaultDataRaceID));
        }
    }

    BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData> >::Table::Iterator it = AttackDataMap.kTable.begin();
    while (it.pEntry != AttackDataMap.kTable.end())
    {
        NiPointer<BGSAttackData> spdata;
        if (it.pEntry)
            spdata = it.pEntry->second;
        it++;

        if (spdata->Data.pAttackSpell)
        {
            SpellItem* pform = spdata->Data.pAttackSpell;
            unsigned int uiattackSpellID = (unsigned int)(uintptr_t)pform;
            if (uiattackSpellID && apOwner)
            {
                FUN_1401549f0(uiattackSpellID, FUN_140153690(apOwner, -1));
                pform = dynamic_cast<SpellItem*>(FUN_140152c90(uiattackSpellID));
            }
            spdata->Data.pAttackSpell = pform;
        }
        if (spdata->Data.pAttackType)
        {
            BGSKeyword* pform = spdata->Data.pAttackType;
            unsigned int uiattackTypeID = (unsigned int)(uintptr_t)pform;
            if (uiattackTypeID && apOwner)
            {
                FUN_1401549f0(uiattackTypeID, FUN_140153690(apOwner, -1));
                pform = dynamic_cast<BGSKeyword*>(FUN_140152c90(uiattackTypeID));
            }
            spdata->Data.pAttackType = pform;
        }
        if (spdata->pWeaponEquipSlot)
        {
            BGSEquipSlot* pform = spdata->pWeaponEquipSlot;
            unsigned int uiweaponEquipSlotID = (unsigned int)(uintptr_t)pform;
            if (uiweaponEquipSlotID && apOwner)
            {
                FUN_1401549f0(uiweaponEquipSlotID, FUN_140153690(apOwner, -1));
                pform = dynamic_cast<BGSEquipSlot*>(FUN_140152c90(uiweaponEquipSlotID));
            }
            spdata->pWeaponEquipSlot = pform;
        }
        if (spdata->pRequiredEquipSlot)
        {
            BGSEquipSlot* pform = spdata->pRequiredEquipSlot;
            unsigned int uirequiredEquipSlotID = (unsigned int)(uintptr_t)pform;
            if (uirequiredEquipSlotID && apOwner)
            {
                FUN_1401549f0(uirequiredEquipSlotID, FUN_140153690(apOwner, -1));
                pform = dynamic_cast<BGSEquipSlot*>(FUN_140152c90(uirequiredEquipSlotID));
            }
            spdata->pRequiredEquipSlot = pform;
        }
    }

    if (pDefaultDataRace)
    {
        NiPointer<BGSAttackDataMap> spdefaultAttackData(pDefaultDataRace->spAttackDataMap);
        BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData> >::Table::Iterator it2 = AttackDataMap.kTable.begin();
        while (it2.pEntry != AttackDataMap.kTable.end())
        {
            NiPointer<BGSAttackData> spdata;
            if (it2.pEntry)
                spdata = it2.pEntry->second;
            if (!spdefaultAttackData->HasAttackData(spdata->Event))
                it2 = AttackDataMap.kTable.RemoveAtImpl(it2);
            else
                it2++;
        }

        if (spdefaultAttackData->AttackDataMap.size() != AttackDataMap.size())
        {
            BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData> >::Table::Iterator it3 = spdefaultAttackData->AttackDataMap.kTable.begin();
            while (it3.pEntry != spdefaultAttackData->AttackDataMap.kTable.end())
            {
                NiPointer<BGSAttackData> spdata;
                if (it3.pEntry)
                    spdata = it3.pEntry->second;
                it3++;
                if (!HasAttackData(spdata->Event))
                    AttackDataMap.kTable.SetAtImpl(spdata->Event, spdata);
            }
        }
    }
}
}   // namespace f4m_1406a4140
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
