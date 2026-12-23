// src/f4staging/f4blk_140c30000_5_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140c35120
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140c35120 {
// PipboyQuestData::Populate: listens for quest events and rebuilds the Pip-Boy quest list: one entry
// per quest instance with an objective the journal shows, and one entry for all miscellaneous quests.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the class and member names and layouts of the stand-in types below; untouched ranges are gaps named by their offset)

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    // The index of the first item equal to the value, or -1.
    uint32_t Find(const T& arValue) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        uint32_t i = 0;
        if (size)
        {
            const T* pItem = static_cast<const T*>(data);
            do
            {
                if (uiIndex != (uint32_t)-1)
                    break;
                if (*pItem == arValue)
                    uiIndex = i;
                ++i;
                ++pItem;
            } while (i < size);
        }
        return uiIndex;
    }

    void push_back(const T& arValue)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        }
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(data) + uiIndex;
            if (pItem)
            {
                pItem->First = arValue.First;
                pItem->Second = arValue.Second;
            }
        }
    }
};

class TESQuest
{
public:
    uint8_t unknown000[0xf7];
    unsigned char unknown0F7;    // f7
};

class BGSQuestObjective
{
public:
    uint8_t unknown000[0x08];
    TESQuest* pOwnerQuest;  // 08
};

class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;  // 00
    uint32_t uiInstanceID;          // 08
    uint32_t unknown00C;            // 0c
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

template <class TFirst, class TSecond>
inline bool operator==(const BSTTuple<TFirst, TSecond>& arLhs, const BSTTuple<TFirst, TSecond>& arRhs)
{
    return arLhs.First == arRhs.First && arLhs.Second == arRhs.Second;
}

class QuestMenuUtils
{
public:
    static bool IsValidForJournal(const BGSInstancedQuestObjective& arObjective);
};

template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    const T& operator*() const { return *pCurrent; }

    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class TItem, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<TItem> begin() { return BSTArrayIterator<TItem>(size == 0 ? 0 : static_cast<TItem*>(QBuffer())); }
    BSTArrayIterator<TItem> end() { return BSTArrayIterator<TItem>(size == 0 ? 0 : static_cast<TItem*>(QBuffer()) + size); }
};

class PlayerCharacter
{
public:
    uint8_t unknown000[0x7d8];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;    // 7d8
};
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};
// The player's smart pointer (pPlayer), kept as a placeholder global.
extern NiPointer<PlayerCharacter> DAT_145aa4388;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace PlayerCharacterQuestEvent
{
    struct Event;
    void FUN_140e97310(BSTEventSink<Event>* apSink);    // PlayerCharacterQuestEvent::RegisterSink
}

namespace TESQuestEvent
{
    struct Event;
    void FUN_1405d4190(BSTEventSink<Event>* apSink);    // TESQuestEvent::RegisterSink
}

class PipboyObject;

class PipboyArray
{
public:
    void Clear();
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool abForce) = 0;

    uint8_t unknown008[0x98 - 0x08];
};

class PipboyQuestData : public PipboyDataGroup, public BSTEventSink<PlayerCharacterQuestEvent::Event>, public BSTEventSink<TESQuestEvent::Event>
{
public:
    virtual void Populate(bool abForce);

private:
    PipboyObject* GenerateStandardQuest(const BGSInstancedQuestObjective* apObjective);
    PipboyObject* GenerateMiscQuest();

public:
    unsigned int uiSortIndex;      // a8
    uint8_t unknown0AC[0xb0 - 0xac];
    PipboyArray& rQuestArray;      // b0
    uint8_t unknown0B8[0xe8 - 0xb8];
};

// src: PC_PDB_2019 0x140c35120
void PipboyQuestData::Populate(bool)
{
    PlayerCharacterQuestEvent::FUN_140e97310(this);
    TESQuestEvent::FUN_1405d4190(this);
    rQuestArray.Clear();
    BSScrapArray<BSTTuple<TESQuest*, uint32_t> > questInfoArray;
    bool bHasMisc = false;  // Q14: whether any miscellaneous quest was seen, kept for the bytes (the PDB lists no such local); 472 B with it, 469 B generating the entry inside the loop
    for (BSTArrayIterator<BGSInstancedQuestObjective> it = DAT_145aa4388->listObjectives.begin(); it != DAT_145aa4388->listObjectives.end(); ++it)  // Q14: the walk over the player's objectives, kept for the bytes (the PDB lists no such local); 472 B with the iterator, 494 B as an indexed walk
    {
        BGSInstancedQuestObjective objInst = *it;
        TESQuest* pQuest = objInst.pObjective->pOwnerQuest;  // Q14: the objective's owner quest, kept for the bytes (the PDB lists no such local); 472 B with it, 476 B reading it through the objective at each use
        if (QuestMenuUtils::IsValidForJournal(objInst))
        {
            if (pQuest && pQuest->unknown0F7 == 6)
            {
                bHasMisc = true;
            }
            else
            {
                const BSTTuple<TESQuest*, uint32_t> kInstance = { pQuest, objInst.uiInstanceID };  // Q14: the quest and instance being checked for a repeat, kept for the bytes (the PDB lists no such local); 472 B with it, 509 B with a temporary at each use
                if (questInfoArray.Find(kInstance) == (uint32_t)-1)
                {
                    GenerateStandardQuest(&objInst);
                    questInfoArray.push_back(kInstance);
                }
            }
        }
    }
    if (bHasMisc)
        GenerateMiscQuest();
}
}   // namespace f4m_140c35120
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
