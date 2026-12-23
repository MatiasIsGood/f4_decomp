// src/f4staging/f4blk_140d10000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x140d19e10
namespace f4m_140d19e10 {
// Source: disassembly of 0x140d19e10 + PDB function facts (BGSImpactManager::ProcessEvent, params arEvt, __formal,
// local historyItem; BGSImpactManager::CollisionSoundPlayedRecently, params arSearchItem, auiCurrentTime)
// and PDB class layouts of BGSImpactManager, BGSCollisionSoundEvent, BGSImpactManager::CollisionSoundHistoryItem,
// BSTList, BSTListNode, BSTListConstIterator, BSTListIterator, BSTSingletonSDM bases; shared headers Setting.h, NiPoint3.h

// src: PC_PDB_2019 return type of the BSTEventSink<T>::ProcessEvent overrides (decorated W4BSEventNotifyControl)
enum BSEventNotifyControl { kContinue, kStop };   // src: reasoned (0 = keep notifying)

template <class T0> class BSTEventSource;

// src: PC_PDB_2019 BSTEventSink<T> (flag-only copy of BSTEventSink.h, with the ProcessEvent slot the overrides name)
template <class T0> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T0& arEvt, BSTEventSource<T0>* apSource) = 0;   // src: PC_PDB_2019 (overrides' declaration; apSource reasoned)
};

// src: PC_PDB_2019 BGSCollisionSoundEvent
struct BGSCollisionSoundEvent {
    const unsigned int Material1;   // 0x0
    const unsigned int Material2;   // 0x4
    const NiPoint3 Location;        // 0x8
    const float fVelocity;          // 0x14
};
struct BGSFootstepEvent;
struct BGSCombatImpactEvent;

class BGSMaterialType {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);   // shared symbol map (parameter name: src: reasoned)
};

namespace {
    // shared symbol map (anonymous-namespace function of this unit; parameter names: src: reasoned)
    bool PlayCollisionSound(const BGSMaterialType& arMaterial, BGSMaterialType& arOther, const BGSCollisionSoundEvent& arEvt);
}

// src: PC_PDB_2019 BSTListNode<T>
template <class T> class BSTListNode {
public:
    BSTListNode* pNext;   // 0x0
    BSTListNode* pPrev;   // 0x8
    T Data;               // 0x10
};

// src: PC_PDB_2019 BSTListConstIterator<T>
template <class T> class BSTListConstIterator {
public:
    BSTListConstIterator(BSTListNode<T>* apNode) : pCurrent(apNode) {}   // src: reasoned
    ~BSTListConstIterator() {}   // src: reasoned; Q14: a declared destructor gives the zero store of the temporaries flag the game has
    bool operator!=(const BSTListConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }   // src: reasoned
    bool operator==(const BSTListConstIterator& arOther) const { return pCurrent == arOther.pCurrent; }   // src: reasoned
    const T& operator*() const { return pCurrent->Data; }   // src: reasoned
    const T* operator->() const { return &pCurrent->Data; }   // src: reasoned
    BSTListConstIterator& operator++() { pCurrent = pCurrent->pNext; return *this; }   // src: reasoned
    BSTListNode<T>* pCurrent;   // 0x0
};

// src: PC_PDB_2019 BSTListIterator<T> (base BSTListConstIterator<T>)
template <class T> class BSTListIterator : public BSTListConstIterator<T> {
public:
    BSTListIterator(BSTListNode<T>* apNode) : BSTListConstIterator<T>(apNode) {}   // src: reasoned
};

template <class T> class BSTListHeapAllocator {};   // src: PC_PDB_2019 (empty)

// src: PC_PDB_2019 BSTList<T, Allocator> (pList 0x0: the list's end node)
template <class T, template <class> class A> class BSTList : public A<T> {
public:
    typedef BSTListIterator<T> iterator;   // src: reasoned
    iterator begin() { return iterator(pList ? pList->pNext : 0); }   // src: shared symbol map name BSTList<T>::begin (body from the disassembly)
    iterator end() { return iterator(pList); }   // src: shared symbol map name BSTList<T>::end (body from the disassembly)
    bool AddBack(const T& arItem);   // shared symbol map
    iterator Find(const T& arItem)   // src: reasoned (search loop read from the disassembly of 0x140d1b400); Q14: separate member, the inlined copy needs it
    {
        iterator it = begin();
        iterator found = end();
        for (; it != end(); ++it) {
            if (found != end()) break;
            if (*it == arItem) found = it;
        }
        return found;
    }
    BSTListNode<T>* pList;   // 0x0
};

// src: PC_PDB_2019 BSTSingletonSDM<T, S> : BSTSingletonSDMBase<BSTSDMTraits<T, S<T> > > (two empty bases at 0 and 1)
template <class T, class S> struct BSTSDMTraits {};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class Tr, class S> struct BSTSingletonSDMBase : public Tr, public S {};
template <class T, template <class> class S> struct BSTSingletonSDM
    : public BSTSingletonSDMBase<BSTSDMTraits<T, S<T> >, S<T> > {};

// src: PC_PDB_2019 BGSImpactManager (bases at 0x0/0x8/0x10/0x18; CollisionSoundHistory 0x20)
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>,
                         public BSTEventSink<BGSCombatImpactEvent>,
                         public BSTEventSink<BGSCollisionSoundEvent>,
                         public BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer> {
public:
    // src: PC_PDB_2019 BGSImpactManager::CollisionSoundHistoryItem
    struct CollisionSoundHistoryItem {
        CollisionSoundHistoryItem(unsigned int auiMType1, unsigned int auiMType2, unsigned __int64 auiTime)   // src: reasoned
            : MType1(auiMType1), MType2(auiMType2), uiLastCollisionTime(auiTime) {}
        bool operator==(const CollisionSoundHistoryItem& arOther) const   // src: reasoned (either material order)
        {
            return (MType1 == arOther.MType1 && MType2 == arOther.MType2) ||
                   (MType1 == arOther.MType2 && MType2 == arOther.MType1);
        }
        unsigned int MType1;                    // 0x0
        unsigned int MType2;                    // 0x4
        unsigned __int64 uiLastCollisionTime;   // 0x8
    };

    virtual BSEventNotifyControl ProcessEvent(const BGSFootstepEvent& arEvt, BSTEventSource<BGSFootstepEvent>* __formal);
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent& arEvt, BSTEventSource<BGSCombatImpactEvent>* __formal);
    virtual BSEventNotifyControl ProcessEvent(const BGSCollisionSoundEvent& arEvt, BSTEventSource<BGSCollisionSoundEvent>* __formal);

private:
    bool CollisionSoundPlayedRecently(const CollisionSoundHistoryItem& arSearchItem, unsigned __int64 auiCurrentTime);

public:
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator> CollisionSoundHistory;   // 0x20
};

extern SettingT<INISettingCollection> iCollisionSoundTimeDelta;   // shared symbol map
extern unsigned __int64 DAT_145b5b6d8;   // the current time the history items are stamped with; no map name

// src: PC_PDB_2019 0x140d19e10
BSEventNotifyControl BGSImpactManager::ProcessEvent(const BGSCollisionSoundEvent& arEvt, BSTEventSource<BGSCollisionSoundEvent>* __formal)
{
    BGSMaterialType* pMaterial1 = BGSMaterialType::GetMaterialFromID(arEvt.Material1);   // src: reasoned
    BGSMaterialType* pMaterial2 = BGSMaterialType::GetMaterialFromID(arEvt.Material2);   // src: reasoned
    if (pMaterial1 && pMaterial2) {
        unsigned __int64 uiTime = DAT_145b5b6d8;   // src: reasoned; Q14: read once before the item, as the game loads it first
        CollisionSoundHistoryItem historyItem(arEvt.Material1, arEvt.Material2, uiTime);
        if (!CollisionSoundPlayedRecently(historyItem, uiTime)) {
            bool bPlayed = PlayCollisionSound(*pMaterial1, *pMaterial2, arEvt);   // src: reasoned
            if (PlayCollisionSound(*pMaterial2, *pMaterial1, arEvt) || bPlayed) {
                CollisionSoundHistory.AddBack(historyItem);
            }
        }
    }
    return kContinue;
}

// @f4-second-body 0x140d1b400
bool BGSImpactManager::CollisionSoundPlayedRecently(const CollisionSoundHistoryItem& arSearchItem, unsigned __int64 auiCurrentTime)   // src: PC_PDB_2019 0x140d1b400
{
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator>::iterator found = CollisionSoundHistory.Find(arSearchItem);
    return found != CollisionSoundHistory.end() && auiCurrentTime - found->uiLastCollisionTime <= iCollisionSoundTimeDelta.uValue.u;
}
}   // namespace f4m_140d19e10
