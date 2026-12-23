// src/f4staging/f4blk_140c20000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include <windows.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <float.h>

// @f4 0x140c26440
namespace f4m_140c26440 {
// src: PC_PDB_2019 0x140c26440
// Game/Interface/PipboyMapData.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class TESObjectREFR;
class TESQuest;
class PipboyObject;
class QuestTargetArray;
class PipboyThrottleManager;
class PlayerCharacter;

// The reference handle of a placed object
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

// The default (empty) handle
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;
// The player
extern PlayerCharacter* DAT_145aa4388;

inline bool operator==(const RefrHandle& a_lhs, const RefrHandle& a_rhs)
{
    return a_lhs.iBits == a_rhs.iBits;
}

// The hash of a key is the CRC of its raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned int&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

// One slot of a scatter table: the key, the value and the next slot of its chain
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;

    // Q14: copies member by member, as a slot whose key has its own assignment does
    BSTScatterTableEntry& operator=(const BSTScatterTableEntry& arRhs)
    {
        kKey = arRhs.kKey;
        kValue = arRhs.kValue;
        pNext = arRhs.pNext;
        return *this;
    }
};

// A set keeps the key only
struct BSTSetKeyValuePolicy
{
};

template <class Key, class Storage>
struct BSTScatterTableEntry<Key, Key, Storage> : BSTSetKeyValuePolicy
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// The chain end marker
extern const unsigned int DAT_143784f0c;

template <class Traits>
struct BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((entry_type*)&DAT_143784f0c), pEntries(0) {}

    bool GetIsElement(const key_type& kKey) const
    {
        entry_type* pFound = 0;
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned int&)kKey, 0);
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound != 0;
    }

    // Advance apEntry while it is inside the buffer and its slot is empty; false once it cannot advance
    static bool SkipEmpty(entry_type*& apEntry, entry_type* apEnd)
    {
        if (apEntry < apEnd && !apEntry->pNext)
        {
            ++apEntry;
            return true;
        }
        return false;
    }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apEntry, entry_type* apEnd) : m_pEntry(apEntry), m_pEnd(apEnd) {}

        // Q14: member by member, which keeps the new position of a removed slot in registers
        const_iterator& operator=(const const_iterator& arRhs)
        {
            m_pEntry = arRhs.m_pEntry;
            m_pEnd = arRhs.m_pEnd;
            return *this;
        }

        const_iterator& operator++()
        {
            do
            {
                ++m_pEntry;
            } while (m_pEntry < m_pEnd && !m_pEntry->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arRhs) const { return m_pEntry != arRhs.m_pEntry; }

        void SkipFree()
        {
            while (SkipEmpty(m_pEntry, m_pEnd)) {}
        }

        entry_type* m_pEntry;
        entry_type* m_pEnd;
    };

    // The first occupied slot; past the buffer when every slot is empty
    const_iterator begin() const
    {
        entry_type* pEntry = 0;
        entry_type* pBufferEnd = 0;
        if (pEntries)
        {
            pBufferEnd = pEntries + uiCapacity;
            pEntry = pEntries;
            while (SkipEmpty(pEntry, pBufferEnd)) {}
        }
        return const_iterator(pEntry, pBufferEnd);
    }

    const_iterator end() const
    {
        entry_type* pBufferEnd = pEntries ? pEntries + uiCapacity : 0;
        return const_iterator(pBufferEnd, pBufferEnd);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

protected:
    ~BSTScatterTableBase();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    // Removes the slot the iterator points to and returns the position that follows it
    typename BSTScatterTableBase<Traits>::const_iterator Erase(const typename BSTScatterTableBase<Traits>::const_iterator& arPos)
    {
        entry_type* pEntry = arPos.m_pEntry;
        if (pEntry)
        {
            entry_type* pNextEntry = pEntry->pNext;
            if (pNextEntry)
            {
                if (pNextEntry == pSentinel)
                {
                    // The entry ends its chain: the entry before it becomes the chain end
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->kKey.iBits, 0);
                    entry_type* pPrev = &pEntries[uiHash & (uiCapacity - 1)];
                    if (pPrev != pEntry)
                    {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = pSentinel;
                    }
                    pNextEntry = pEntry;
                    ++pEntry;
                }
                else
                {
                    // The next entry takes this one's place
                    *pEntry = *pNextEntry;
                    if (pNextEntry < pEntry)
                        ++pEntry;
                }
                pNextEntry->pNext = 0;
                ++uiFree;
            }
            while (SkipEmpty(pEntry, arPos.m_pEnd)) {}
        }
        return typename BSTScatterTableBase<Traits>::const_iterator(pEntry, arPos.m_pEnd);
    }
};

struct BSTDefaultScatterTable;

// The table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultKVStorage, public BSTScatterTableDefaultHashPolicy<Key>,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// A set of keys; the table object sits at +8, after the two empty bases
template <class Key, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTScatterTableDefaultKVStorage, public HashPolicy<Key>,
               public BSTScatterTableKernel<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
                                                                BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >,
                                                                8> >
{
};

// A quest objective; every objective knows the quest it belongs to
class BGSQuestObjective
{
public:
    template <class Functor>
    void VisitTargets(Functor& arFunctor);

    void* unk00;
    TESQuest* pOwningQuest;   // 0x8
};

// A marker on the map
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MARKER_SCOPE_LOCAL,
        MARKER_SCOPE_WORLD
    };
};

// A value shown by the Pipboy; every value has an id
class PipboyValue
{
public:
    unsigned int GetId() const;

    void* unk00;
    void* unk08;
    void* unk10;
};

// An object shown by the Pipboy, with its own value
class PipboyObject : public PipboyValue
{
};

// The array of the markers of one kind
class PipboyArray : public PipboyValue
{
public:
    void RemoveElement(unsigned int auiIndex);

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;   // 0x18
};

// One objective instance that is running for the player
class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;   // 0x00
    unsigned int unk08;              // 0x08
    unsigned int unk0C;              // 0x0C
};

class TESQuest
{
public:
    bool GetActive() const;

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    unsigned int uiCurrentInstanceID;   // 0x50
};

class QuestTargetArray;

class PlayerCharacter
{
public:
    bool GetQuestTargetArray(TESQuest* const& arOwner, QuestTargetArray*& arTargets);

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6A0;
    void* unk6A8;
    void* unk6B0;
    void* unk6B8;
    void* unk6C0;
    void* unk6C8;
    void* unk6D0;
    void* unk6D8;
    void* unk6E0;
    void* unk6E8;
    void* unk6F0;
    void* unk6F8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7A0;
    void* unk7A8;
    void* unk7B0;
    void* unk7B8;
    void* unk7C0;
    void* unk7C8;
    void* unk7D0;
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> runningObjectives;   // 0x7d8
};

template <class T>
struct CriticalSectionPolicy
{
    static void Lock(T& arSection) { EnterCriticalSection(&arSection); }
    static void Unlock(T& arSection) { LeaveCriticalSection(&arSection); }
};

// A stored function object (0x20 bytes)
struct StdFunction
{
    void* pImpl;
    void* unk08;
    void* unk10;
    void* unk18;
};

class PipboyMapData
{
private:
    class UpdateQuestTargetFunctor
    {
    public:
        UpdateQuestTargetFunctor(BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap, PipboyArray& arQuestMarkers,
                                 const BGSInstancedQuestObjective& arObjective, BSTSet<RefrHandle>& arActiveMarkerHandles,
                                 MapMarker::MARKER_SCOPE aeScope, float afHeightReference, PipboyThrottleManager& arThrottleManager);
        ~UpdateQuestTargetFunctor();

        BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>& rQuestMarkerMap;   // 0x00
        PipboyArray& rQuestMarkers;                                                      // 0x08
        BSTSet<RefrHandle>& rActiveMarkerHandles;                                        // 0x10
        const BGSInstancedQuestObjective& rObjective;                                    // 0x18
        MapMarker::MARKER_SCOPE eScope;                                                  // 0x20
        float fHeightReference;                                                          // 0x24
        PipboyThrottleManager& rThrottleManager;                                         // 0x28
        float unk30;                                                                     // 0x30
        StdFunction unk38;                                                               // 0x38
        float unk58;                                                                     // 0x58
        StdFunction unk60;                                                               // 0x60
        float unk80;                                                                     // 0x80
        StdFunction unk88;                                                               // 0x88
        float unkA8;                                                                     // 0xA8
        StdFunction unkB0;                                                               // 0xB0
    };

    void UpdateQuestMarkers(PipboyArray& arQuestMarkers, BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
                            MapMarker::MARKER_SCOPE aeScope, float afHeightReference);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    CRITICAL_SECTION lock;                          // 0x60
    PipboyThrottleManager* pThrottleManager;        // 0x88
};

void PipboyMapData::UpdateQuestMarkers(PipboyArray& arQuestMarkers, BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
                                       MapMarker::MARKER_SCOPE aeScope, float afHeightReference)
{
    BSTSet<RefrHandle> activeMarkerHandles;
    PlayerCharacter* pPlayer = DAT_145aa4388;
    for (unsigned int i = 0; i < pPlayer->runningObjectives.size; ++i)
    {
        // Q14: the element is addressed through a pointer to the array's data
        const BGSInstancedQuestObjective* pObjectives = (const BGSInstancedQuestObjective*)pPlayer->runningObjectives.data;
        const BGSInstancedQuestObjective objective = pObjectives[i];
        TESQuest* pobjectiveOwner = objective.pObjective->pOwningQuest;
        if (pobjectiveOwner && pobjectiveOwner->GetActive() && objective.unk0C == 1 && objective.unk08 == pobjectiveOwner->uiCurrentInstanceID)
        {
            QuestTargetArray* pactiveTargets = 0;
            // Q14: read through the player pointer again here
            DAT_145aa4388->GetQuestTargetArray(pobjectiveOwner, pactiveTargets);
            if (pactiveTargets)
            {
                BSAutoLock<CRITICAL_SECTION, CriticalSectionPolicy> locker(lock);
                UpdateQuestTargetFunctor ftor(arQuestMarkerMap, arQuestMarkers, objective, activeMarkerHandles, aeScope, afHeightReference, *pThrottleManager);
                objective.pObjective->VisitTargets(ftor);
            }
        }
    }

    BSAutoLock<CRITICAL_SECTION, CriticalSectionPolicy> locker(lock);
    for (BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>::const_iterator it = arQuestMarkerMap.begin(); it != arQuestMarkerMap.end(); )
    {
        RefrHandle handle;
        handle.iBits = DAT_1438cce04.iBits;
        if (it.m_pEntry)
            handle = it.m_pEntry->kKey;
        if (activeMarkerHandles.GetIsElement(handle))
        {
            ++it;
        }
        else
        {
            PipboyObject* pObject = 0;
            if (it.m_pEntry)
                pObject = it.m_pEntry->kValue;
            bool found = false;
            unsigned int index = 0;
            for (; index < arQuestMarkers.Elements.size; ++index)
            {
                // Q14: the element is addressed through a pointer to the array's data
                PipboyValue** pElements = (PipboyValue**)arQuestMarkers.Elements.data;
                if (pElements[index]->GetId() == pObject->GetId())
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                index = -1;
            arQuestMarkers.RemoveElement(index);
            it = arQuestMarkerMap.Erase(it);
        }
    }
}
}   // namespace f4m_140c26440

// @f4 0x140c26830
namespace f4m_140c26830 {
extern char DAT_1438cc980;              // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence
extern const char DAT_142c4bb83[];      // ""

class MemoryManager
{
public:
    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)&DAT_1438cc980;
    }
    void Deallocate(void* apMemory, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apFence) throw();
};

class DynamicMemoryManagementPol
{
};

template <class T, int N, class Pol>
class BSStringT
{
public:
    BSStringT() throw() : pString(0), sLength(0), sMaxLength(0) {}
    BSStringT(const BSStringT& arString) throw() : pString(0), sLength(0), sMaxLength(0) { Set(arString.c_str(), 0); }
    ~BSStringT() throw()
    {
        T* pText = pString;
        if (pText)
            MemoryManager::GetSingleton().Deallocate(pText, false);
    }

    bool Set(const T* apText, unsigned __int64 auiLength) throw();
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;                 // 0x00
    unsigned short sLength;     // 0x08
    unsigned short sMaxLength;  // 0x0a
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : uiHandle(aRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) throw() : H(aRhs) {}
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BGSQuestObjective;
enum QUEST_OBJECTIVE_STATE
{
};

class BGSInstancedQuestObjective
{
public:
    void GetDisplayText(BSString& arText) const throw();

    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};

namespace MapMarker
{
    enum MARKER_SCOPE
    {
    };
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();

    unsigned int uiID;          // 0x08
    PipboyValue* pParent;       // 0x10
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue) throw();

    T Value;                    // 0x18
};

template <>
inline PipboyPrimitiveValue<bool>& PipboyPrimitiveValue<bool>::operator=(bool aValue) throw()
{
    if (Value != aValue)
    {
        Value = aValue;
        SetDirty();
    }
    return *this;
}

template <class K, class V>
struct BSTScatterTableEntry_140c26830
{
    K key;
    V value;
    BSTScatterTableEntry_140c26830* pNext;
};

template <class K, class V>
class BSTHashMap_140c26830
{
public:
    typedef BSTScatterTableEntry_140c26830<K, V> Entry;

    Entry* Find(const K& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey.pData, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == aKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const K& aKey, V& aValue) const
    {
        Entry* pFound = Find(aKey);
        if (pFound)
        {
            aValue = pFound->value;
            return true;
        }
        return false;
    }

    unsigned __int64 uiPad00;   // 0x00
    unsigned int uiPad08;       // 0x08
    unsigned int uiSize;        // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiLastFree;    // 0x14
    Entry* pSentinel;           // 0x18
    unsigned __int64 uiPad20;   // 0x20
    Entry* pEntries;            // 0x28
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& aName);

    BSTHashMap_140c26830<BSFixedString, PipboyValue*> MemberMap;    // 0x18
};

template <>
inline PipboyPrimitiveValue<bool>* PipboyObject::GetMember<PipboyPrimitiveValue<bool> >(const BSFixedString& aName)
{
    PipboyValue* pValue = 0;
    MemberMap.GetAt(aName, pValue);
    return static_cast<PipboyPrimitiveValue<bool>*>(pValue);
}


extern BSFixedString DAT_145a69718;     // "isShared" member key
extern BSFixedString DAT_145a696c8;     // "text" member key

class PipboyMapData
{
    static void UpdateQuestTargetMarker(PipboyObject& arMarker, const BGSInstancedQuestObjective& arObjective, ObjectRefHandle aObjectRefr, bool abSharedMarker, MapMarker::MARKER_SCOPE aeScope, float afHeightReference);
    static void UpdateMarkerPositionFromRef(PipboyObject& arMarker, ObjectRefHandle aObjectRefr, MapMarker::MARKER_SCOPE aeScope, float afHeightReference);
};

// src: PC_PDB_2019 0x140c26830
void PipboyMapData::UpdateQuestTargetMarker(PipboyObject& arMarker, const BGSInstancedQuestObjective& arObjective, ObjectRefHandle aObjectRefr, bool abSharedMarker, MapMarker::MARKER_SCOPE aeScope, float afHeightReference)
{
    *arMarker.GetMember<PipboyPrimitiveValue<bool> >(DAT_145a69718) = abSharedMarker;
    if (!abSharedMarker)
    {
        BSString markerText;
        arObjective.GetDisplayText(markerText);
        *arMarker.GetMember<PipboyPrimitiveValue<BSString> >(DAT_145a696c8) = markerText;
        UpdateMarkerPositionFromRef(arMarker, aObjectRefr, aeScope, afHeightReference);
    }
}
}   // namespace f4m_140c26830

// @f4 0x140c26e70
namespace f4m_140c26e70 {
// src: PC_PDB_2019 0x140c26e70 (function name and locals)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, virtual function and template argument names, the layouts
// of the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

class HandleManager;
class TeleportPath;
class PipboyThrottleManager;
class BSBinarySerializer;
struct PipboyValueChangedEvent;
// src: PDB 1.10.155 (the event types the sinks name, with their nested Event types)
struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent;
struct BGSActorCellEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }

namespace Json
{
    class Value;
}

// src: PDB 1.10.155 (operator== over two BSFixedString, its parameters), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class template NiPointer: member, constructors, destructor, conversion and operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The kit's BSUntypedPointerHandle_21_5.h and BSPointerHandle.h are flag-only under Q5 and declare no members, so private
// stand-ins carry the PDB's members this function needs; BSPointerHandle's copy constructor makes a handle argument or
// result travel through memory, as in the game.
// src: PDB 1.10.155 (class template BSUntypedPointerHandle: iBits, the default constructor, operator== and operator!=
// with another handle, their parameter names); the default constructor as the game's own copy has it
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& ahHandle) const { return iBits == ahHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& ahHandle) const { return iBits != ahHandle.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: the base, the default constructor, the constructor from the untyped
// handle and the copy constructor, their parameter names)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const THandle& ahThat) : THandle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : THandle(ahThat) {}
};

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer); src: PDB 1.10.155 (class template BSPointerHandleManagerInterface,
// GetSmartPointer's parameter names)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: base, the constructor from a handle and its parameter name)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};

// The kit's TESObjectREFR.h and Actor.h are flag-only under Q5 and include BSPointerHandle.h, so private layouts
// carry the PDB base sizes here.
// src: PDB 1.10.155 (classes TESObjectREFR, Actor and PlayerCharacter: bases and sizes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (class Actor: the primary base and the size)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (class PlayerCharacter: primary base, QPlayerMapMarker and QLastUsedPowerArmor (the handles by value),
// QPlayerMarkerPath and QLastUsedPowerArmorMarkerPath, hPlayerMapMarker at +0xbc4, pPlayerMarkerPath at +0xbc8,
// hLastUsedPowerArmor at +0xd90, pLastUsedPowerArmorMarkerPath at +0xd98; size 0xe10); the accessors as the game's own copies
// have them
class PlayerCharacter : public Actor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastUsedPowerArmor() { return hLastUsedPowerArmor; }
    TeleportPath* QLastUsedPowerArmorMarkerPath() { return pLastUsedPowerArmorMarkerPath; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMapMarker() { return hPlayerMapMarker; }
    TeleportPath* QPlayerMarkerPath() { return pPlayerMarkerPath; }

    uint8_t unknown490[0x734];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;  // bc4
    TeleportPath* pPlayerMarkerPath;                                                    // bc8
    uint8_t unknownBD0[0x4c0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;  // d90
    TeleportPath* pLastUsedPowerArmorMarkerPath;                                          // d98
    uint8_t unknownDA0[0x70];
};

// src: PC_PDB_2019 0x140af8790 (GetTrackingRef); src: PDB 1.10.155 (class MapMarker, MARKER_SCOPE, GetTrackingRef's
// parameter names)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
        const TeleportPath* apPathToRef,
        MARKER_SCOPE aeScope,
        bool abValidatePath);
};

// src: PDB 1.10.155 (class BSCriticalSection: CriticalSection, Lock and Unlock)
class BSCriticalSection
{
public:
    void Lock(const char* = 0) { EnterCriticalSection(&CriticalSection); }
    void Unlock() { LeaveCriticalSection(&CriticalSection); }

    _RTL_CRITICAL_SECTION CriticalSection;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: storage base, pNext, QKey and QValue)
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

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members and GetAt)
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
                    if (pEntry->QKey() == aKey)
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

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable and GetAtImpl)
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

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases and GetAt)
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

// src: PDB 1.10.155 (class PipboyValue: virtual slots 0..4 and members; size 0x18)
class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE {};

    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const = 0;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, virtual slot 5 OnValueChanged, Value and operator= with
// its parameter name)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual void OnValueChanged();

    PipboyPrimitiveValue<T>& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// src: PDB 1.10.155 (class PipboyObject: base, MemberMap, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
    uint8_t unknown048[0x50];
};

// src: PDB 1.10.155 (class PipboyDataGroup: base, virtual slots 0..3, PipboyDataMutex, members; size 0x98)
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent>
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool) = 0;
    virtual void DoClearData() = 0;
    virtual void DoClearSink() = 0;

    BSCriticalSection PipboyDataMutex;     // 60
    PipboyThrottleManager& rThrottleManager;  // 88
    PipboyValue& rRootValue;                  // 90
};

// src: PC_PDB_2019 0x140c26e70 (UpdateCustomMarker), 0x140c27380 (UpdatePowerArmorMarker), 0x140c27660 (UpdateMarkerPositionFromRef)
// src: PDB 1.10.155 (class PipboyMapData: bases and members, UpdateMarkerPositionFromRef's parameter names; size 0x238)
class PipboyMapData : public PipboyDataGroup,
                      private BSTEventSink<TravelMarkerStateChange::Event>,
                      private BSTEventSink<PlayerUpdateEvent>,
                      private BSTEventSink<BGSActorCellEvent>,
                      private BSTEventSink<TESQuestEvent::Event>,
                      private BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      private BSTEventSink<CustomMarkerUpdate::Event>,
                      private BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      private BSTEventSink<LocalMapCameraUpdate::Event>,
                      private BSTEventSink<TESLocationClearedEvent>,
                      private BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
private:
    void UpdateCustomMarker();
    void UpdatePowerArmorMarker();
    static void UpdateMarkerPositionFromRef(
        PipboyObject& rMarker,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aObjectRefr,
        MapMarker::MARKER_SCOPE aeScope,
        float afHeightReference);

public:
    uint8_t unknown0E8[0xf8];
    NiPoint3 PlayerLastLocalPosition;    // 1e0
    NiPoint3 PlayerLastWorldPosition;    // 1ec
    uint8_t unknown1F8[0x10];
    PipboyObject* pLocalCustomMarker;   // 208
    PipboyObject* pWorldCustomMarker;   // 210
    PipboyObject* pLocalPowerArmorMarker;  // 218
    PipboyObject* pWorldPowerArmorMarker;  // 220
    uint8_t unknown228[0x10];
};

// Globals with no shared-map names, read through their placeholders (src: PDB 1.10.155).
extern NiPointer<PlayerCharacter> DAT_145aa4388;                   // pPlayer
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;            // BSUntypedPointerHandle<21, 5>::hNull
extern const BSFixedString DAT_145a696f8;                               // PipboyMapData::MarkerVisibleKeySC

void PipboyMapData::UpdateCustomMarker()
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > markerRefrHandle =
        DAT_145aa4388 ? DAT_145aa4388->QPlayerMapMarker() : DAT_1438cce04;
    // The PDB lists spmarkerRefrHandle as a local whose smart-pointer lifetime spans the updates below.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spmarkerRefrHandle(markerRefrHandle);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > localMarker =
        (DAT_145aa4388->QPlayerMapMarker() == DAT_1438cce04)
            ? DAT_1438cce04
            : MapMarker::GetTrackingRef(
                  DAT_145aa4388->QPlayerMapMarker(),
                  DAT_145aa4388->QPlayerMarkerPath(),
                  MapMarker::MS_LOCAL,
                  false);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > worldMarker =
        (DAT_145aa4388->QPlayerMapMarker() == DAT_1438cce04)
            ? DAT_1438cce04
            : MapMarker::GetTrackingRef(
                  DAT_145aa4388->QPlayerMapMarker(),
                  DAT_145aa4388->QPlayerMarkerPath(),
                  MapMarker::MS_WORLD,
                  false);

    {
        BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
        *pLocalCustomMarker->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a696f8) = (localMarker != DAT_1438cce04);
        *pWorldCustomMarker->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a696f8) = (worldMarker != DAT_1438cce04);

        if (localMarker != DAT_1438cce04)
        {
            BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
            UpdateMarkerPositionFromRef(*pLocalCustomMarker, localMarker, MapMarker::MS_LOCAL, FLT_MAX);
        }

        if (worldMarker != DAT_1438cce04)
        {
            BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
            UpdateMarkerPositionFromRef(*pWorldCustomMarker, worldMarker, MapMarker::MS_WORLD, FLT_MAX);
        }
    }
}
}   // namespace f4m_140c26e70
