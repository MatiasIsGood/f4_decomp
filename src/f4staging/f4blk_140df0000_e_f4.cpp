// src/f4staging/f4blk_140df0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140dfe180
namespace f4m_140dfe180 {
class HandleManager;
class TESObjectCELL;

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

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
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
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

class CombatGroup;

// src: modding-community layout (MiddleHighProcessData: two words of flags at 28 and 2c; bit 3 of the first holds
// the cached answer whether the owner is in a combatant faction, bit 27 of the second says the answer is cached)
class MiddleHighProcessData
{
public:
    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint32_t uiFlags28;                     // 28
    uint32_t uiFlags2c;                     // 2c
};

// src: modding-community layout (AIProcess: the middle-high process data at 58)
class AIProcess
{
public:
    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    MiddleHighProcessData* middleHigh;      // 58

    // src: reasoned name (the middle-high process data)
    MiddleHighProcessData* GetMiddleHigh() const { return middleHigh; }
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    void* pEditorLocation;                  // 2f8  BGSLocation*
    AIProcess* pCurrentProcess;             // 300

    // src: modding-community layout (virtual slots 01 to f0 of TESObjectREFR and Actor, none of them used here)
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
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B(); virtual void Unk8C();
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
    virtual void UnkCE(); virtual void UnkCF(); virtual void UnkD0(); virtual void UnkD1(); virtual void UnkD2();
    virtual void UnkD3(); virtual void UnkD4(); virtual void UnkD5(); virtual void UnkD6(); virtual void UnkD7();
    virtual void UnkD8(); virtual void UnkD9(); virtual void UnkDA(); virtual void UnkDB(); virtual void UnkDC();
    virtual void UnkDD(); virtual void UnkDE(); virtual void UnkDF(); virtual void UnkE0(); virtual void UnkE1();
    virtual void UnkE2(); virtual void UnkE3(); virtual void UnkE4(); virtual void UnkE5(); virtual void UnkE6();
    virtual void UnkE7(); virtual void UnkE8(); virtual void UnkE9(); virtual void UnkEA(); virtual void UnkEB();
    virtual void UnkEC(); virtual void UnkED(); virtual void UnkEE(); virtual void UnkEF(); virtual void UnkF0();
    // src: PC_PDB_2019 0x140dfe2c0
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;     // f1
    // src: reasoned name (virtual slot f2: the combat group the actor belongs to)
    virtual CombatGroup* GetCombatGroup() const;                        // f2

    // src: PC_PDB_2019 0x140dfe140 (Actor::IsInCombatantFaction)
    // Uses the cached answer when the process has one, else works it out.
    // Q14: the middle-high data is read through a getter of the process; read as the member itself, the compiler
    // folds the null case of the conditional into the following test.
    // Q14: the cache bit is negated as a byte before the test; tested as a plain shift and mask, the compiler
    // tests the bit in memory directly.
    bool IsOwnerInCombatantFaction() const
    {
        MiddleHighProcessData* pMiddleHigh = pCurrentProcess ? pCurrentProcess->GetMiddleHigh() : 0;
        if (pMiddleHigh && !((uint8_t)~(uint8_t)(pMiddleHigh->uiFlags2c >> 27) & 1))
            return (uint8_t)(pMiddleHigh->uiFlags28 >> 3) & 1;
        return CalculateCachedOwnerIsInCombatantFaction();
    }

    bool AreCombatTargetsInCombatantFaction() const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks an actor up by its handle)
// Q14: the handle is taken by value; taken by const reference, the lookup reads the array element in place
// instead of a copy on the stack.
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (owns a looked-up reference and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : m_spObject(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (m_spObject.m_pObject)
            m_spObject.m_pObject->DecRefCount();
    }

    operator T*() const { return m_spObject.m_pObject; }
    T* operator->() const { return m_spObject.m_pObject; }

    NiPointer<T> m_spObject;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatTarget, the element of CombatGroup::TargetArray)
// src: reasoned layout (0xd0 bytes by the stride of the array, the target's actor handle first)
class CombatTarget
{
public:
    BSPointerHandle<Actor> hTarget;         // 00
    uint32_t unk04;                         // 04
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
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
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members after TargetArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
};

// src: PC_PDB_2019 0x140dfe180
bool Actor::AreCombatTargetsInCombatantFaction() const
{
    // Every target of the actor's combat group must be in a combatant faction.
    // Q14: the result is declared before the group is fetched; declared after it, the release on the failing path
    // reads the virtual table into another register.
    bool bResult = false;
    CombatGroup* pGroup = GetCombatGroup();
    if (pGroup && pGroup->TargetArray.GetSize()) {
        bResult = true;
        for (uint32_t i = 0; i < pGroup->TargetArray.GetSize(); ++i) {
            // A target that is gone is skipped; one outside a combatant faction ends the search.
            BSScopedHandleRef<Actor> sptarget(LookupActorByHandle(pGroup->TargetArray[i].hTarget));
            if (sptarget && !sptarget->IsOwnerInCombatantFaction()) {
                bResult = false;
                break;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140dfe180

// @f4 0x140dfe2c0
namespace f4m_140dfe2c0 {
class TESForm {
public:
    virtual ~TESForm();
private:
    unsigned char formData[0x18];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor;
class HandleManager;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T> class NiPointer;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    NiPointer<T> get() const;
private:
    Handle handle;
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
private:
    T* ptr;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const {
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned int capacity : 31;
    unsigned int localStorage : 1;
public:
    void Deallocate();
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator : protected BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        T* heap;
        T storage[N];
    };
    BSTSmallArrayHeapAllocator() {
        capacity = 0;
        localStorage = true;
    }
    const T* GetData() const { return localStorage ? storage : heap; }
};

template <class T, unsigned int N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<T, N>, private BSTArrayBase {
public:
    BSTSmallArray() { FUN_141b10d00(this); }
    ~BSTSmallArray() {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    class const_iterator {
    public:
        explicit const_iterator(const T* current) : current(current) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++() { ++current; return *this; }
        bool operator!=(const const_iterator& other) const { return current != other.current; }
    private:
        const T* current;
    };
    const_iterator begin() const {
        const T* entry;
        if (!size)
            entry = 0;
        else
            entry = this->GetData();
        return const_iterator(entry);
    }
    const_iterator end() const {
        const T* entry;
        if (!size)
            entry = 0;
        else
            entry = this->GetData() + size;
        return const_iterator(entry);
    }
};

class TESFaction {
    unsigned char beforeFactionFlags[0x58];
    uint32_t factionFlags;
public:
    bool IsCombatant() const { return (factionFlags >> 1) & 1; }
};

class CachedValues {
    unsigned char beforeCachedFlags[0x28];
    uint32_t cachedFlags;
    uint32_t validFlags;
public:
    void SetOwnerIsInCombatantFaction(bool combatant) {
        if (combatant)
            cachedFlags |= 8;
        else
            cachedFlags &= ~8u;
        validFlags |= 0x08000000u;
    }
};

class AIProcess {
    unsigned char beforeCachedValues[0x58];
public:
    CachedValues* cachedValues;
    CachedValues* GetCachedValues() const { return cachedValues; }
};

class Actor : public TESObjectREFR {
public:
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;
    BSPointerHandle<Actor> GetCommandingActor() const;
protected:
    void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& factions) const;
private:
    unsigned char beforeActorFlags[0x2a0];
    uint32_t actorFlags;
    unsigned char beforeProcess[0x2c];
    AIProcess* currentProcess;
    unsigned char beforeCommandFlags[0x136];
    uint8_t commandFlags;
    CachedValues* GetCachedValues() const {
        const AIProcess* process = currentProcess;
        return process ? process->GetCachedValues() : 0;
    }
    bool IsPlayerTeammate() const { return (actorFlags >> 26 & 1) != 0; }
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140dfe2c0
bool Actor::CalculateCachedOwnerIsInCombatantFaction() const {
    bool combatant = false;
    const Actor* owner = this;
    if (IsPlayerTeammate()) {
        owner = DAT_145aa4388;
    } else if (commandFlags & 1) {
        owner = GetCommandingActor().get().get();
    }
    if (owner) {
        BSTSmallArray<TESFaction*, 128> factions;
        owner->IntegrateFactionArrays(factions);
        BSTSmallArray<TESFaction*, 128>::const_iterator faction = factions.begin();
        const BSTSmallArray<TESFaction*, 128>::const_iterator end = factions.end();
        if (faction != end) {
            do {
                combatant = (*faction)->IsCombatant();
                if (combatant)
                    break;
            } while (++faction != end);
        }
        CachedValues* cache = GetCachedValues();
        if (cache)
            cache->SetOwnerIsInCombatantFaction(combatant);
    }
    return combatant;
}
}   // namespace f4m_140dfe2c0

// @f4 0x140dfe540
namespace f4m_140dfe540 {
// src: PC_PDB_2019 0x140dfe540

enum ACTOR_COMBAT_STATE : int32_t {
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCH = 2,
};

class ActorValueInfo;

class ActorValue {
public:
    char pad00[0x250];
    ActorValueInfo* combatState;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akAV) const;
    virtual void pad02();
    virtual void pad03();
    virtual void pad04();
    virtual void pad05();
    virtual void pad06();
    virtual void pad07();
    virtual void pad08();
    virtual void SetActorValue(const ActorValueInfo& akAV, float afValue);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    mutable uint32_t uiRefCount;

    void DecRef() const {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3FF) == 0) {
            const_cast<BSHandleRefObject*>(this)->DeleteThis();
        }
    }
};

class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRef();
        }
    }
};

extern "C" bool FUN_14000ac90(const void* apHandle, void* apOutPtr);

template <uint32_t Bits, uint32_t Pad>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public HandleT {
public:
    NiPointer<T> GetSmartPointer() const {
        NiPointer<T> spRet;
        FUN_14000ac90(this, &spRet);
        return spRet;
    }
};

class TESObjectREFR {
public:
    char pad00[0x20];
    BSHandleRefObject handleRefObj;
    char pad30[0x28];

    void DecRef() const {
        handleRefObj.DecRef();
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

namespace TESObjectREFR_Events {
void SendCombat(const NiPointer<TESObjectREFR>& arRef, const NiPointer<TESObjectREFR>& arTarget, ACTOR_COMBAT_STATE aeState);
}

class Actor : public TESObjectREFR {
public:
    ActorValueOwner avOwner;
    char pad60[0x320];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> combatTargetHandle;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetCombatTargetHandle() const {
        return combatTargetHandle;
    }

    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
};

void Actor::NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState) {
    if (aeState > ACTOR_COMBAT_STATE_NONE) {
        float targetVal = (aeState == ACTOR_COMBAT_STATE_COMBAT) ? 2.0f : 1.0f;
        const ActorValueInfo& av = *BSTSingletonImplicit<ActorValue>::QInstance().combatState;
        float curVal = avOwner.GetActorValue(av);
        float newVal = (curVal > targetVal) ? curVal : targetVal;
        const ActorValueInfo& av2 = *BSTSingletonImplicit<ActorValue>::QInstance().combatState;
        avOwner.SetActorValue(av2, newVal);
    }

    NiPointer<TESObjectREFR> spTarget = GetCombatTargetHandle().GetSmartPointer();
    NiPointer<TESObjectREFR> spSelf = GetHandle().GetSmartPointer();
    TESObjectREFR_Events::SendCombat(spSelf, spTarget, aeState);
}
}   // namespace f4m_140dfe540
