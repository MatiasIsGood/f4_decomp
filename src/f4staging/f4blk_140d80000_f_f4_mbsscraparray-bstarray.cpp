// src/f4staging/f4blk_140d80000_f_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140d8fd20
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d8fd20 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class AIProcess;
class Actor;
class CombatController;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDest) const;

    // Calls the functor on each item until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& aFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (aFunctor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BGSEquipSlot;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char pad00[0x1a];
    uint8_t ucFormType;     // 0x1a
};

// src: PC_PDB_2019 (TBO_InstanceData: virtual destructor, then the intrusive count)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;
};

// src: RTTI (EquippedItemData)
class EquippedItemData : public NiRefObject
{
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);     // 0x1402f7b50

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (EquippedItem, 0x28 bytes)
class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* pEquipSlot;
    uint32_t uiStackID;
    NiPointer<EquippedItemData> spData;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSSpinLock* FUN_140e7ace0();                                                    // src: PC_PDB_2019 (AIProcess::GetEquippedItemArray, the lock overload)
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00();           // src: PC_PDB_2019 (AIProcess::GetEquippedItemArray)
};

// src: PC_PDB_2019 (CombatController)
class CombatController
{
public:
    void Disarmed(Actor* apAttacker);
};

// src: PC_PDB_2019 (Actor; only what disarming touches)
class Actor
{
public:
    virtual ~Actor();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0a();
    virtual void Virtual0b();
    virtual void Virtual0c();
    virtual void Virtual0d();
    virtual void Virtual0e();
    virtual void Virtual0f();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1a();
    virtual void Virtual1b();
    virtual void Virtual1c();
    virtual void Virtual1d();
    virtual void Virtual1e();
    virtual void Virtual1f();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual2a();
    virtual void Virtual2b();
    virtual void Virtual2c();
    virtual void Virtual2d();
    virtual void Virtual2e();
    virtual void Virtual2f();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    virtual void Virtual38();
    virtual void Virtual39();
    virtual void Virtual3a();
    virtual void Virtual3b();
    virtual void Virtual3c();
    virtual void Virtual3d();
    virtual void Virtual3e();
    virtual void Virtual3f();
    virtual void Virtual40();
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void Virtual45();
    virtual void Virtual46();
    virtual void Virtual47();
    virtual void Virtual48();
    virtual void Virtual49();
    virtual void Virtual4a();
    virtual void Virtual4b();
    virtual void Virtual4c();
    virtual void Virtual4d();
    virtual void Virtual4e();
    virtual void Virtual4f();
    virtual void Virtual50();
    virtual void Virtual51();
    virtual void Virtual52();
    virtual void Virtual53();
    virtual void Virtual54();
    virtual void Virtual55();
    virtual void Virtual56();
    virtual void Virtual57();
    virtual void Virtual58();
    virtual void Virtual59();
    virtual void Virtual5a();
    virtual void Virtual5b();
    virtual void Virtual5c();
    virtual void Virtual5d();
    virtual void Virtual5e();
    virtual void Virtual5f();
    virtual void Virtual60();
    virtual void Virtual61();
    virtual void Virtual62();
    virtual void Virtual63();
    virtual void Virtual64();
    virtual void Virtual65();
    virtual void Virtual66();
    virtual void Virtual67();
    virtual void Virtual68();
    virtual void Virtual69();
    virtual void Virtual6a();
    virtual void Virtual6b();
    virtual void Virtual6c();
    virtual void Virtual6d();
    virtual void Virtual6e();
    virtual void Virtual6f();
    virtual void Virtual70();
    virtual void Virtual71();
    virtual void Virtual72();
    virtual void Virtual73();
    virtual void Virtual74();
    virtual void Virtual75();
    virtual void Virtual76();
    virtual void Virtual77();
    virtual void Virtual78();
    virtual void Virtual79();
    virtual void Virtual7a();
    virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e();
    virtual void Virtual7f();
    virtual void Virtual80();
    virtual void Virtual81();
    virtual void Virtual82();
    virtual void Virtual83();
    virtual void Virtual84();
    virtual void Virtual85();
    virtual void Virtual86();
    virtual void Virtual87();
    virtual void Virtual88();
    virtual void Virtual89();
    virtual void Virtual8a();
    virtual void Virtual8b();
    virtual void Virtual8c();
    virtual void Virtual8d();
    virtual void Virtual8e();
    virtual void Virtual8f();
    virtual void Virtual90();
    virtual void Virtual91();
    virtual void Virtual92();
    virtual void Virtual93();
    virtual void Virtual94();
    virtual void Virtual95();
    virtual void Virtual96();
    virtual void Virtual97();
    virtual void Virtual98();
    virtual void Virtual99();
    virtual void Virtual9a();
    virtual void Virtual9b();
    virtual void Virtual9c();
    virtual void Virtual9d();
    virtual void Virtual9e();
    virtual void Virtual9f();
    virtual void Virtuala0();
    virtual void Virtuala1();
    virtual void Virtuala2();
    virtual void Virtuala3();
    virtual void Virtuala4();
    virtual void Virtuala5();
    virtual void Virtuala6();
    virtual void Virtuala7();
    virtual void Virtuala8();
    virtual void Virtuala9();
    virtual void Virtualaa();
    virtual void Virtualab();
    virtual void Virtualac();
    virtual void Virtualad();
    virtual void Virtualae();
    virtual void Virtualaf();
    virtual void Virtualb0();
    virtual void Virtualb1();
    virtual void Virtualb2();
    virtual void Virtualb3();
    virtual void Virtualb4();
    virtual void Virtualb5();
    virtual void Virtualb6();
    virtual void Virtualb7();
    virtual void Virtualb8();
    virtual void Virtualb9();
    virtual void Virtualba();
    virtual void Virtualbb();
    virtual void Virtualbc();
    virtual void Virtualbd();
    virtual void Virtualbe();
    virtual void Virtualbf();
    virtual bool IsDead(bool abNotEssential) const;                 // 0x600  src: reasoned name

    bool CanBeDisarmed() const;
    bool Disarm(Actor* apAttacker);

    char pad008[0x300 - 8];
    AIProcess* pCurrentProcess;                                     // 0x300
    char pad308[0x328 - 0x308];
    CombatController* pCombatController;                            // 0x328
};

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount, const BGSEquipSlot* apSlot,
                       unsigned int auiStackID, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
};
extern ActorEquipManager* DAT_1459d75c8;
extern Actor* DAT_1459d6fd0;            // the player
extern const char* DAT_14372fd10;       // the "you have been disarmed" message

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// src: PC_PDB_2019 (DisarmedEvent::Event)
namespace DisarmedEvent
{
struct Event
{
    Actor* pAttacker;
    Actor* pDisarmed;
};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

namespace DisarmedEvent
{
namespace
{
BSTEventSource<Event>& QEventSource();
}
}

// The test Disarm runs on each equipped item.  src: PC_PDB_2019 (<lambda_31ff2ca609117dfbcd029adba8696161>, 0x140dc74e0)
struct lambda_31ff2ca609117dfbcd029adba8696161
{
    // The game keeps the body out of line at 0x140dc74e0; the symbol map has no name for it.
    BSContainer::ForEachResult operator()(EquippedItem& arItem) const { return FUN_140dc74e0(arItem); }
    BSContainer::ForEachResult FUN_140dc74e0(EquippedItem& arItem) const;

    Actor* const pthis;
    bool& bresult;
};

// src: PC_PDB_2019 0x140d8fd20
bool Actor::Disarm(Actor* apAttacker)
{
    bool bresult = false;
    if (!IsDead(false) && CanBeDisarmed())
    {
        BSScrapArray<EquippedItem> equippedItemArray;
        {
            AIProcess* pProcess = pCurrentProcess;
            BSAutoLock<BSSpinLock> lock(pProcess->FUN_140e7ace0());
            const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pItems = pProcess->FUN_140e7ad00();
            if (pItems)
                pItems->CopyTo(equippedItemArray);
        }
        const lambda_31ff2ca609117dfbcd029adba8696161 finder = { this, bresult };
        equippedItemArray.ForEach(finder);
        if (bresult)
        {
            if (pCombatController)
                pCombatController->Disarmed(apAttacker);
            for (BSScrapArray<EquippedItem>::iterator it = equippedItemArray.begin(), itEnd = equippedItemArray.end(); it != itEnd; ++it)
            {
                TESForm* pObject = (*it).item.pObject;
                if (pObject->ucFormType == 0x22 || pObject->ucFormType == 0x1d)
                {
                    BGSObjectInstance instance(pObject, 0);
                    DAT_1459d75c8->UnequipObject(this, instance, 1, (*it).pEquipSlot, 0xffffffff, false, false, true, false, 0);
                }
            }
            if (this == DAT_1459d6fd0)
                SendHUDMessage::ShowHUDMessage(DAT_14372fd10, 0, true, true);
            if (apAttacker)
            {
                DisarmedEvent::Event event = { apAttacker, this };
                DisarmedEvent::QEventSource().Notify(event);
            }
        }
    }
    return bresult;
}
}   // namespace f4m_140d8fd20
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
