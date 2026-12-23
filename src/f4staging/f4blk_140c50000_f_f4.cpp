// src/f4staging/f4blk_140c50000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include "OBJ_REFR.h"
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x140c5f210
namespace f4m_140c5f210 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t uiSize, uint32_t uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class Actor;
class MagicItem;
class EffectItem;
class Hazard;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;

class ActiveEffect
{
public:
    ActiveEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~ActiveEffect();

    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
};

// The pdb names this member ClosestQuestTarget (layout unknown beyond its size).
struct ClosestQuestTarget
{
    ClosestQuestTarget() : uiUnknown00(0), uiUnknown08(0), uiUnknown10(0) {}

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
};

// BSTArray<T, BSTArrayHeapAllocator>: the pdb names its element type BSPointerHandle<Hazard,...>.
extern void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
extern void FUN_141b10d00(BSTArrayBase* apBase);

struct HazardHandleArray
{
    HazardHandleArray()
    {
        FUN_141b10fd0(&kAllocator);
        FUN_141b10d00(&kBase);
    }

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
    uint32_t uiUnknown14;   // meaning unknown
};

class GuideEffect : public ActiveEffect
{
public:
    GuideEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
        : ActiveEffect(apCaster, apSpell, apEffect) {}
    virtual ~GuideEffect();

    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    ClosestQuestTarget closestTarget;
    HazardHandleArray hazardsA;
};

// src: PC_PDB_2019 0x140c5f210
ActiveEffect* GuideEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    MemoryContextScope kContext(0x5c);
    return new GuideEffect(apCaster, apSpell, apEffect);
}
}   // namespace f4m_140c5f210

// @f4 0x140c5f3f0
namespace f4m_140c5f3f0 {
class Actor;
class EffectItem;
class HandleManager;
class MagicItem;
class MagicTarget;
class TESBoundObject;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >)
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

// src: RTTI (Hazard: its TESObjectREFR base is at 0; its own members are not used here)
class Hazard : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Hazard>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Hazard,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140c5f0e0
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

// src: RTTI (ActiveEffect; the count of its BSIntrusiveRefCounted base sits behind the virtual table pointer)
// src: modding-community layout (the members)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    // src: PC_PDB_2019 0x140c4f3d0
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;                // 08
    // src: modding-community layout (the hit effect controller sub-object, 10 to 30)
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t persistentSound;           // 30  sound handle
    BSPointerHandle<Actor> caster;      // 38
    void* sourceNode;                   // 40
    MagicItem* spell;                   // 48
    EffectItem* effect;                 // 50
    MagicTarget* target;                // 58
    TESBoundObject* source;             // 60
    void* hitEffects;                   // 68
    MagicItem* displacementSpell;       // 70
    float elapsedSeconds;               // 78
    float duration;                     // 7c
    float magnitude;                    // 80
    uint32_t flags;                     // 84
    uint32_t conditionStatus;           // 88
    uint16_t uniqueID;                  // 8c
    uint32_t castingSource;             // 90
};

// src: PC_PDB_2019 (ClosestQuestTarget; 0x18 bytes, as GuideEffect's next member starts 0x18 after it)
// src: reasoned layout (the target and where it was found; not used here)
class ClosestQuestTarget
{
public:
    void* pTarget;              // 00
    void* pLocation;            // 08
    float fDistance;            // 10
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (GuideEffect: its ActiveEffect base is at 0; the closest quest target at 98, the hazards at b0)
class GuideEffect : public ActiveEffect
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    ClosestQuestTarget closestTarget;               // 98
    BSTArray<BSPointerHandle<Hazard> > hazardsA;    // b0
};

// src: reasoned name (looks a hazard up by its handle; the pointer comes back holding one reference)
inline NiPointer<Hazard> LookupHazardByHandle(BSPointerHandle<Hazard> handle)
{
    NiPointer<Hazard> spref;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 0x140c5f3f0
void GuideEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    // Save the number of hazards.
    // Q14: the count is read behind a test of the array's address; reading hazardsA.GetSize() directly compiles
    // to different code (no test, a shorter function).
    const BSTArray<BSPointerHandle<Hazard> >* pHazards = &hazardsA;
    uint32_t uiCount = pHazards ? hazardsA.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    // Save each hazard as the form ID of the reference its handle refers to; the reference is dropped after each one.
    for (uint32_t i = 0; i < uiCount; ++i) {
        // Q14: the element is bound to a reference first; handing the indexed element straight to the lookup
        // compiles to different code (the handle is read before the pointer is cleared, not after).
        const BSPointerHandle<Hazard>& rHazard = (*pHazards)[i];
        BSScopedHandleRef<Hazard> spref(LookupHazardByHandle(rHazard));
        apSaveGameBuffer->SaveFormID(spref, 0);
    }
    // Then save what every active effect saves.
    ActiveEffect::SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140c5f3f0

// @f4 0x140c5f5b0
namespace f4m_140c5f5b0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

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
    NiPointer(const NiPointer& arPointer);
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, data at 0xc0)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xc0 - 0x30];
    OBJ_REFR data;                        // 0xc0
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> QPlayerMarkerTrackingRef() const;
};

extern PlayerCharacter* DAT_145aa4388;   // the player

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// The reference a handle refers to, or null.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    FUN_14000ac90(arHandle, spRefr);
    return spRefr;
}

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

class TESQuestTarget;

// src: reasoned from the code (the quest target nearest the player, and its reference)
struct ClosestQuestTarget
{
    void* pQuest;                          // 0x00
    TESQuestTarget* pTarget;               // 0x08
    BSPointerHandle<TESObjectREFR> hRef;   // 0x10
};

namespace
{
    bool FindNearestObjective(ClosestQuestTarget& arTarget) throw();
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning) throw();
}

extern const char* DAT_14372e108;   // the message when there is nothing to guide to
extern const char* DAT_14372e120;   // the message when no guide could be made

// The squared distance between two points.
inline float GetSquaredDistance(const NiPoint3A& arA, const NiPoint3A& arB)
{
    __declspec(align(16)) NiPoint3A kDelta;
    _mm_store_ps(&kDelta.x, _mm_sub_ps(_mm_load_ps(&arA.x), _mm_load_ps(&arB.x)));
    return kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z;
}

// src: PC_PDB_2019 (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    void Dispel(bool abForce) throw();

    char cData08[0x98 - 8];
};

// src: PC_PDB_2019 (GuideEffect, 200 bytes: the closest quest target at 0x98)
class GuideEffect : public ActiveEffect
{
protected:
    virtual void Start();

private:
    bool CreateGuide(TESObjectREFR* apTarget) throw();

    ClosestQuestTarget closestTarget;   // 0x98
};

// Guides the player to the nearer of the closest quest target and the map marker; dispels with a message when there is
// neither or the guide cannot be made.
// src: PC_PDB_2019 0x140c5f5b0
void GuideEffect::Start()
{
    NiPointer<TESObjectREFR> spplayerMarker = GetSmartPointer(DAT_145aa4388->QPlayerMarkerTrackingRef());
    if (!FindNearestObjective(closestTarget) && !spplayerMarker)
    {
        Dispel(false);
        SendHUDMessage::ShowHUDMessage(DAT_14372e108, 0, true, true);
        return;
    }
    bool bCreated = false;
    if (!closestTarget.pTarget)
        bCreated = CreateGuide(spplayerMarker);
    else
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(closestTarget.hRef, sptarget);
        if (sptarget)
        {
            if (!spplayerMarker || GetSquaredDistance(DAT_145aa4388->data.Location, spplayerMarker->data.Location) > GetSquaredDistance(DAT_145aa4388->data.Location, sptarget->data.Location))
                bCreated = CreateGuide(sptarget);
            else
                bCreated = CreateGuide(spplayerMarker);
        }
    }
    if (!bCreated)
    {
        Dispel(false);
        SendHUDMessage::ShowHUDMessage(DAT_14372e120, 0, true, true);
    }
}
}   // namespace f4m_140c5f5b0
