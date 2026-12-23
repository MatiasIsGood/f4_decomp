// src/f4staging/f4blk_140840000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1408460d0
namespace f4m_1408460d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (CombatProblematicTargets: the targets at 0)
class CombatProblematicTargets
{
public:
    class Target
    {
    public:
        unsigned int hTarget;
        float fExpireTime;
    };

    void Update();

    BSTArray<Target> Targets;
};

extern float DAT_145ac7a08;   // the current combat time

// Drops the targets whose time ran out.
// src: PC_PDB_2019 0x1408460d0
void CombatProblematicTargets::Update()
{
    Targets.ConditionalRemove([](const Target& arTarget, bool& rbRemove) -> BSContainer::ForEachResult
    {
        if (!(arTarget.fExpireTime - DAT_145ac7a08 > 0.0f))
            rbRemove = true;
        return BSContainer::Continue;
    }, false);
}
}   // namespace f4m_1408460d0

// @f4 0x1408461d0
namespace f4m_1408461d0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BGSSaveGameBuffer; its members are not used here)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09c70
    void SaveVariableSizedValue(unsigned int auiValue);
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: its BGSSaveGameBuffer base is at 0; its own members are not used here)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes, as CombatProblematicTargets::Target is 8 bytes with the stamp at 04)
// src: reasoned layout (the time it was stamped at)
class AITimeStamp
{
public:
    // src: PC_PDB_2019 0x140e8f180
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTime;                // 00
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatProblematicTargets, 0x18 bytes: the targets array at 00)
class CombatProblematicTargets
{
public:
    // src: PC_PDB_2019 (CombatProblematicTargets::Target, 8 bytes)
    // src: reasoned names (the reference handle at 00, when it became problematic at 04)
    struct Target
    {
        BSPointerHandle<TESObjectREFR> hTarget;     // 00
        AITimeStamp Timestamp;                      // 04
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BSTArray<Target> Targets;                       // 00
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 0x1408461d0
void CombatProblematicTargets::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    // Save the number of problematic targets.
    // Q14: the count is read behind a test of the array's address; reading Targets.GetSize() directly compiles
    // to different code (no test, other saved registers).
    const BSTArray<Target>* pTargets = &Targets;
    uint32_t uiCount = pTargets ? Targets.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    // Save each target as the form ID of the reference its handle refers to, then the time it was stamped.
    for (uint32_t i = 0; i < uiCount; ++i) {
        // Q14: the element is bound to a reference first; handing Targets[i].hTarget straight to the lookup
        // compiles to different code (other saved registers and a longer loop body).
        const Target& rTarget = (*pTargets)[i];
        {
            // The reference is dropped before the time stamp is saved.
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(rTarget.hTarget));
            apSaveGameBuffer->SaveFormID(spref, 0);
        }
        rTarget.Timestamp.SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1408461d0

// @f4 0x140846dc0
namespace f4m_140846dc0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the looked-up pointer is kept in rcx
    // instead of rdx up to the release.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
// src: reasoned layout (the members up to 3f0 are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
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

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;                  // 00
    BSHandleRefObject* m_pObject;       // 08
};

extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer.m_pObject->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};



// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker and target handles at 68 and 6c, their cached pointers at 178 and 180)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    // src: reasoned name (the actor this controller fights against)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    BSPointerHandle<Actor> hTarget;     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
    Actor* pTarget;                     // 180
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6a90
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

// src: reasoned name (the distance beyond which a charging actor sprints)
extern float DAT_14371fd48;

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckMustSprint() const;
};

// src: PC_PDB_2019 0x140846dc0
bool CombatBehaviorContextChargingMovement::CheckMustSprint() const
{
    // The attacker sprints while it is at least the sprint distance away from its target.
    CombatHandlePtrProxy<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtrProxy<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    return CombatUtilities::CalculateDistanceSquared(spattacker.GetPointer(), sptarget.GetPointer()) >=
        DAT_14371fd48 * DAT_14371fd48;
}
}   // namespace f4m_140846dc0
