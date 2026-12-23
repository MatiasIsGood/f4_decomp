// src/f4staging/f4blk_140dd0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140dd6240
namespace f4m_140dd6240 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};

class Actor;
extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class AIProcess;

// src: PC_PDB_2019 (Actor: its process at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cData030[0x2d0];
    AIProcess* pCurrentProcess;   // 0x300
};

extern Actor* DAT_1459d6fd0;   // the player

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

// An actor looked up from its handle, kept alive while held.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};


// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void AddActorToDeadBodyArray(BSPointerHandle<Actor> ahActor);
};

// The handle of an actor; one that is already being destroyed (no handle references left) gets the invalid handle.
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && (static_cast<BSHandleRefObject*>(apActor)->GetRefCount() & 0x3ff) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    char cData04[0x14];
};

// src: PC_PDB_2019 (CombatGroup: MemberArray at 0x20)
class CombatGroup
{
public:
    char cData00[0x20];
    BSTArray<CombatMember> MemberArray;   // 0x20
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The lambda of Actor::KillImpl run on each combat group: every other living member with a process learns of the
// dead actor.
struct DeadBodyNotifier
{
    Actor* pDeadActor;
};

class CombatManager;

// src: PC_PDB_2019 (CombatManager: its combat groups at 0x10, their count at 0x1a)
class CombatManager
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachCombatant(const F& arFunctor) const;

    char cData00[0x10];
    CombatGroup** ppGroups;      // 0x10
    char cData18[0x02];
    unsigned short usCount;      // 0x1a
};

// Runs the functor on each member of each combat group (here the lambda of Actor::KillImpl, inlined).
// src: PC_PDB_2019 0x140dd6240
template <>
BSContainer::ForEachResult CombatManager::ForEachCombatant<DeadBodyNotifier>(const DeadBodyNotifier& arFunctor) const
{
    for (unsigned int i = 0; i < usCount; ++i)
    {
        CombatGroup* pGroup = ppGroups[i];
        if (pGroup)
        {
            for (unsigned int j = 0; j < pGroup->MemberArray.size; ++j)
            {
                ActorPtr spMember(pGroup->MemberArray[j].hActor);
                if (spMember && spMember != DAT_1459d6fd0 && spMember->pCurrentProcess)
                    spMember->pCurrentProcess->AddActorToDeadBodyArray(GetActorHandle(arFunctor.pDeadActor));
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140dd6240

// @f4 0x140dd6d70
namespace f4m_140dd6d70 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class EquippedWeaponData {
public:
    void StopLoopingFireSounds();
    void ReleaseSounds(bool abReleaseAll);
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedWeaponData* pData;  // +0x20
};

struct Unknown140dd6d70Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        arItem.pData->ReleaseSounds(true);
        return BSContainer::kContinue;
    }
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140dd6d70
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140dd6d70Lambda>(unsigned char aeFormType, const Unknown140dd6d70Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(FUN_140e7ace0());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = FUN_140e7ad00();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.pObject->ucFormType == aeFormType) {
                if (arFunctor(rItem) != BSContainer::kContinue)
                    break;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140dd6d70

// @f4 0x140dd6e50
namespace f4m_140dd6e50 {
struct Flagged_140dd6e50 {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target_140dd6e50 {
    uint8_t unk00[0x30];
    void* link;                // +0x30
};

struct Entry_140dd6e50 {
    Flagged_140dd6e50* owner;  // +0x00
    uint8_t unk08[0x18];
    Target_140dd6e50* target;  // +0x20
};

struct EntryArray_140dd6e50 {
    Entry_140dd6e50* begin()
    {
        Entry_140dd6e50* first = 0;
        if (size) {
            first = data;
        }
        return first;
    }
    Entry_140dd6e50* end()
    {
        Entry_140dd6e50* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return last;
    }

    Entry_140dd6e50* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_140dd6e50* FUN_140e7ad00();
    uint32_t FUN_140dd6e50(uint8_t aeFormType);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Clears the link of every equipped item of that form type, under the process lock; always continues.
uint32_t AIProcess::FUN_140dd6e50(uint8_t aeFormType)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_140dd6e50* entries = FUN_140e7ad00();
    if (entries) {
        for (Entry_140dd6e50* it = entries->begin(), *last = entries->end(); it != last; ++it) {
            if (it->owner->kind == aeFormType) {
                it->target->link = 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dd6e50
