// src/f4staging/f4blk_140f00000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <utility>

// @f4 0x140f0d000
namespace f4m_140f0d000 {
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
    Handle m_handle;
};

// src: modding-community layout (NiAVObject: the 64-bit object flags at 108)
class NiAVObject
{
public:
    virtual ~NiAVObject();                  // 00

    uint64_t unk008;                        // 008
    uint64_t unk010;                        // 010
    uint64_t unk018;                        // 018
    uint64_t unk020;                        // 020
    uint64_t unk028;                        // 028
    uint64_t unk030;                        // 030
    uint64_t unk038;                        // 038
    uint64_t unk040;                        // 040
    uint64_t unk048;                        // 048
    uint64_t unk050;                        // 050
    uint64_t unk058;                        // 058
    uint64_t unk060;                        // 060
    uint64_t unk068;                        // 068
    uint64_t unk070;                        // 070
    uint64_t unk078;                        // 078
    uint64_t unk080;                        // 080
    uint64_t unk088;                        // 088
    uint64_t unk090;                        // 090
    uint64_t unk098;                        // 098
    uint64_t unk0a0;                        // 0a0
    uint64_t unk0a8;                        // 0a8
    uint64_t unk0b0;                        // 0b0
    uint64_t unk0b8;                        // 0b8
    uint64_t unk0c0;                        // 0c0
    uint64_t unk0c8;                        // 0c8
    uint64_t unk0d0;                        // 0d0
    uint64_t unk0d8;                        // 0d8
    uint64_t unk0e0;                        // 0e0
    uint64_t unk0e8;                        // 0e8
    uint64_t unk0f0;                        // 0f0
    uint64_t unk0f8;                        // 0f8
    uint64_t unk100;                        // 100
    uint64_t uiFlags;                       // 108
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

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; the virtual functions of the reference and the actor that are used
// here sit in slots 8C and D0 of the shared table)
class TESForm
{
public:
    virtual ~TESForm();         // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D();
    virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B();
    virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5A();
    virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E();
    virtual void Unk6F(); virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73();
    virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77(); virtual void Unk78();
    virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B(); virtual void Unk7C(); virtual void Unk7D();
    virtual void Unk7E(); virtual void Unk7F(); virtual void Unk80(); virtual void Unk81(); virtual void Unk82();
    virtual void Unk83(); virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B();
    // src: reasoned name (the loaded 3D of the reference, or none)
    virtual NiAVObject* GetCurrent3D() const;  // 8C
    virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F(); virtual void Unk90(); virtual void Unk91();
    virtual void Unk92(); virtual void Unk93(); virtual void Unk94(); virtual void Unk95(); virtual void Unk96();
    virtual void Unk97(); virtual void Unk98(); virtual void Unk99(); virtual void Unk9A(); virtual void Unk9B();
    virtual void Unk9C(); virtual void Unk9D(); virtual void Unk9E(); virtual void Unk9F(); virtual void UnkA0();
    virtual void UnkA1(); virtual void UnkA2(); virtual void UnkA3(); virtual void UnkA4(); virtual void UnkA5();
    virtual void UnkA6(); virtual void UnkA7(); virtual void UnkA8(); virtual void UnkA9(); virtual void UnkAA();
    virtual void UnkAB(); virtual void UnkAC(); virtual void UnkAD(); virtual void UnkAE(); virtual void UnkAF();
    virtual void UnkB0(); virtual void UnkB1(); virtual void UnkB2(); virtual void UnkB3(); virtual void UnkB4();
    virtual void UnkB5(); virtual void UnkB6(); virtual void UnkB7(); virtual void UnkB8(); virtual void UnkB9();
    virtual void UnkBA(); virtual void UnkBB(); virtual void UnkBC(); virtual void UnkBD(); virtual void UnkBE();
    virtual void UnkBF(); virtual void UnkC0(); virtual void UnkC1(); virtual void UnkC2(); virtual void UnkC3();
    virtual void UnkC4(); virtual void UnkC5(); virtual void UnkC6(); virtual void UnkC7(); virtual void UnkC8();
    virtual void UnkC9(); virtual void UnkCA(); virtual void UnkCB(); virtual void UnkCC(); virtual void UnkCD();
    virtual void UnkCE(); virtual void UnkCF();
    // src: reasoned name (moves the actor to where the foot IK left it, over the given time)
    virtual void UpdateTransformFromFootIK(float afTime);  // D0

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    void* spExtraList;                      // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    // src: reasoned name (nonzero while the movement of the actor is driven from outside its animation)
    virtual int IsMovementControlled() const;  // 24

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool ShouldBeRagdolled() const;  // src: PC_PDB_2019 0x140d8a160
};

// src: PC_PDB_2019 (FootIKUtils)
namespace FootIKUtils
{
    // src: PC_PDB_2019 0x140fa1100
    bool ApplyFootIKErrorFeedback(Actor& arActor);
}

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    void UpdateActorTransformWithFootIKResults();

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

// src: PC_PDB_2019 0x140f0d000
// Applies the foot IK results to the transform of every high process actor.
void ProcessLists::UpdateActorTransformWithFootIKResults()
{
    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
        BSPointerHandle<Actor> hactor = *itCurrent;

        // Look the actor up by its handle; skip handles whose actor no longer exists.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps other stack slots and makes the code longer.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));
        if (spactor)
        {
            bool bRagdolled = spactor->ShouldBeRagdolled();

            // Feed the foot IK error back into the actor when its 3D is loaded and not flagged, its movement is
            // not controlled from outside and it is not a ragdoll.
            // Q14: the flag is tested as a byte of the shifted flags; masking the 64-bit flags with the bit
            // directly compiles to a longer test.
            if (spactor->GetCurrent3D() && ((uint8_t)(spactor->GetCurrent3D()->uiFlags >> 39) & 1) == 0
                && !spactor->IsMovementControlled() && !bRagdolled)
                FootIKUtils::ApplyFootIKErrorFeedback(*spactor);

            // Move the actor to its updated transform.
            spactor->UpdateTransformFromFootIK(0.0f);
        }
    }
}
}   // namespace f4m_140f0d000

// @f4 0x140f0d120
namespace f4m_140f0d120 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An actor.  src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

namespace ActorUtils {
bool FixupCollisionForLandedFlyingActor(Actor& arActor);
}


// A position in a BSTArray of actor handles.
class Unknown140f0d120Iterator {
public:
    explicit Unknown140f0d120Iterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* apItem) : pItem(apItem) {}
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*& Get() { return pItem; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator*() const { return *pItem; }
    Unknown140f0d120Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140f0d120Iterator& arOther) const { return pItem != arOther.pItem; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pItem;
};

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown140f0d120HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f0d120Iterator begin()
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pFirst = nullptr;
        if (size) {
            pFirst = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(data);
        }
        return Unknown140f0d120Iterator(pFirst);
    }
    Unknown140f0d120Iterator end()
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pLast;
        if (size == 0) {
            pLast = nullptr;
        } else {
            pLast = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(data) + size;
        }
        return Unknown140f0d120Iterator(pLast);
    }
};

// src: PC_PDB_2019 BSSemaphoreBase
class BSSemaphoreBase {
public:
    void* hSemaphore;
};

// src: PC_PDB_2019 BSSemaphore
class BSSemaphore : public BSSemaphoreBase {
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct PositionPlayerEvent;

// The singleton bases.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> >, Op<T> > {
};

// The lists of actors by process level.  src: PC_PDB_2019 ProcessLists (layout)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer> {
public:
    void FixupCollisionForLandedFlyingActors();

    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    Unknown140f0d120HandleArray HighActorHandleArray;
};

// Fixes the collision of every high-process actor that has landed from flight.
// src: PC_PDB_2019 0x140f0d120
void ProcessLists::FixupCollisionForLandedFlyingActors()
{
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor) {
            ActorUtils::FixupCollisionForLandedFlyingActor(*spactor);
        }
    }
}
}   // namespace f4m_140f0d120

// @f4 0x140f0d2d0
namespace f4m_140f0d2d0 {
class HandleManager;
class TESBoundObject;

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

    long m_uiRefCount;          // 08
};

class Actor;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes; only the members up to the base object are needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047f770
    bool IsAnOwner(const Actor* apActor, bool abUseCrimeFaction, bool abIgnoreFollowerRelations) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (pParentCell at b8, then the OBJ_REFR data: rotation at c0, position at d0, base object at e0)
    void* pParentCell;                      // b8
    float fRotationX, fRotationY, fRotationZ, fRotationW;   // c0
    float fPositionX, fPositionY, fPositionZ, fPositionW;   // d0
    TESBoundObject* pObjectReference;       // e0
};

// src: RTTI (Actor: TESObjectREFR at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d7ee00
    bool CalculateSellsBuysObject(TESBoundObject* apObject, bool abA, bool abB, bool abC, bool abD);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: reasoned name (the null handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the one used here)
class ProcessLists
{
public:
    BSPointerHandle<Actor> FindOwnerSellsObject(TESObjectREFR* pRef);

    void* pEventSinkVtbl;                               // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                            // 08  BSTSingletonSDM base
    void* MovementSyncSema;                             // 10
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int iNumberHighActors;                              // 20
    int iNumberFullyEnabledHighActors;                  // 24
    int iCrimeNumber;                                   // 28
    BSPointerHandle<Actor> hStatdetect;                 // 2c
    bool bRunDetection;                                 // 30
    bool bShowDetectionStats;                           // 31
    bool bProcessHigh;                                  // 32
    bool bProcessLow;                                   // 33
    bool bProcessMHigh;                                 // 34
    bool bProcessMLow;                                  // 35
    bool bProcessSche;                                  // 36
    bool bShowSubtitle;                                 // 37
    bool bUpdatingLowList;                              // 38
    float fSecondsPassedNoProcess;                      // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

// src: PC_PDB_2019 0x140f0d2d0
// Finds a high process actor that owns the reference and sells or buys its base object, or the null handle.
BSPointerHandle<Actor> ProcessLists::FindOwnerSellsObject(TESObjectREFR* pRef)
{
    BSPointerHandle<Actor> hResult = DAT_1438cce04;

    // Walk the handles of the high process actors.
    for (auto it = HighActorHandleArray.GetFirst(), itEnd = HighActorHandleArray.GetPastLast(); it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
        BSPointerHandle<Actor> hactor = *itCurrent;

        // Look the actor up by its handle; skip handles whose actor no longer exists.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps other stack slots and makes the code longer.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));
        if (spactor)
        {
            // The first actor that owns the reference and trades in its base object is the answer.
            if (pRef->IsAnOwner(spactor, true, false)
                && spactor->CalculateSellsBuysObject(pRef->pObjectReference, false, false, false, false))
            {
                hResult = hactor;
                break;
            }
        }
    }
    return hResult;
}
}   // namespace f4m_140f0d2d0

// @f4 0x140f0d960
namespace f4m_140f0d960 {
class TESObjectCELL;
class BSTempEffect;

template <class T> class NiPointer {
public:
    NiPointer(const NiPointer& other);
    ~NiPointer();

private:
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

typedef BSTArray<NiPointer<BSTempEffect> > TempEffectArray;

struct CellEffectPredicate {
    explicit CellEffectPredicate(const TESObjectCELL* const& targetCell) : cell(targetCell) {}
    const TESObjectCELL* const& cell;
};

extern "C" void FUN_140f158e0(TempEffectArray* effects, const CellEffectPredicate& predicate, bool deferShrink);
extern "C" bool FUN_141b10f40(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                              unsigned int currentCapacity, unsigned int requestedCapacity, unsigned int itemSize);

class BGSDecalManager {
public:
    void RemoveAllDecalsFromCell(const TESObjectCELL* cell);
};

extern "C" BGSDecalManager* DAT_1458d4660;

class ProcessLists {
public:
    void RemoveTempEffectsForCell(const TESObjectCELL* cell);

private:
    unsigned char actorLists[0xf8];
    TempEffectArray tempEffects;
    BSSpinLock tempEffectsLock;
    TempEffectArray secondaryTempEffects;
    BSSpinLock secondaryTempEffectsLock;
};

inline void ShrinkTempEffects(TempEffectArray& effects)
{
    if (effects.capacity >= effects.size * 2) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&effects);
        FUN_141b10f40(&effects, allocator, effects.capacity, effects.size, sizeof(NiPointer<BSTempEffect>));
    }
}

inline void TransferTempEffectsLock(BSAutoLock<BSSpinLock>& heldLock, BSAutoLock<BSSpinLock>&& nextLock)
{
    if (nextLock.pLock != heldLock.pLock)
        std::swap(heldLock.pLock, nextLock.pLock);
}

// src: PC_PDB_2019 0x140f0d960
void ProcessLists::RemoveTempEffectsForCell(const TESObjectCELL* cell)
{
    DAT_1458d4660->RemoveAllDecalsFromCell(cell);
    const TESObjectCELL* const targetCell = cell;
    BSAutoLock<BSSpinLock> lock(tempEffectsLock);
    FUN_140f158e0(&tempEffects, CellEffectPredicate(targetCell), true);
    ShrinkTempEffects(tempEffects);

    TransferTempEffectsLock(lock, BSAutoLock<BSSpinLock>(secondaryTempEffectsLock));

    FUN_140f158e0(&secondaryTempEffects, CellEffectPredicate(targetCell), true);
    ShrinkTempEffects(secondaryTempEffects);
}
}   // namespace f4m_140f0d960

// @f4 0x140f0dfa0
namespace f4m_140f0dfa0 {
class NiRefObject_140f0dfa0 {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    volatile long refCount;   // +0x08
};

struct NiPointer_140f0dfa0 {
    ~NiPointer_140f0dfa0()
    {
        NiRefObject_140f0dfa0* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    NiRefObject_140f0dfa0* ptr;
};

struct PointerArray_140f0dfa0 {
    void Free()
    {
        NiPointer_140f0dfa0* items = static_cast<NiPointer_140f0dfa0*>(allocator.data);
        if (items) {
            const uint32_t size = count.size;
            if (size) {
                size_t n = size;
                do {
                    items->~NiPointer_140f0dfa0();
                    ++items;
                } while (--n);
            }
            allocator.Deallocate();
            count.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase count;                // +0x10
};

class ProcessLists {
public:
    void KillInterfaceTempEffects();


    uint8_t unk000[0x138];
    PointerArray_140f0dfa0 interfaceTempEffects;   // +0x138
    BSSpinLock tempEffectsLock;        // +0x150
};

// src: PC_PDB_2019 0x140f0dfa0
// Releases every interface temporary effect and frees the list, under its lock.
void ProcessLists::KillInterfaceTempEffects()
{
    BSAutoLock<BSSpinLock> guard(tempEffectsLock);
    interfaceTempEffects.Free();
}
}   // namespace f4m_140f0dfa0
