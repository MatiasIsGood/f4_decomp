// src/f4staging/f4blk_140580000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x14058f050
namespace f4m_14058f050 {
// addr: 0x14058f050
// src: public symbol name, PC_PDB_2019 0x14058f050

class BGSScene_14058f050;

class NiRefObject_14058f050 {
public:
    virtual ~NiRefObject_14058f050();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject_14058f050 : public NiRefObject_14058f050 {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESForm_14058f050 {
public:
    virtual ~TESForm_14058f050();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    uint8_t unk08[0x18];
};

class TESObjectREFR_14058f050 : public TESForm_14058f050, public BSHandleRefObject_14058f050 {
public:
    virtual BGSScene_14058f050* GetCurrentScene() const;
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void SetCurrentScene(BGSScene_14058f050* apScene);
};

// Receives a strong reference to the object a handle names; the caller releases it.
template <class T>
class NiPointer_14058f050 {
public:
    NiPointer_14058f050() : m_pObject(0) {}
    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle_14058f050 {
public:
    BSUntypedPointerHandle_14058f050() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle_14058f050<21, 5> >
class BSPointerHandle_14058f050 : public Handle {
};

class TESQuest_14058f050 {
public:
    BSPointerHandle_14058f050<TESObjectREFR_14058f050> FUN_1405dcf60(uint32_t auiAliasID) const;  // GetAliasedRef
};

template <class T>
struct SimpleArray_14058f050 {
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPadding;
    uint32_t uiSize;
};

namespace RadioManager {
void StopSceneSounds(uint32_t auiSceneID);
}

class BGSScene_14058f050;
const SimpleArray_14058f050<uint32_t>* FUN_14058cb40(BGSScene_14058f050* apScene);  // BGSScene::GetActors
bool FUN_14000ac90(const BSPointerHandle_14058f050<TESObjectREFR_14058f050>& arHandle, NiPointer_14058f050<TESObjectREFR_14058f050>& arSmartPointerOut);  // GetSmartPointer

// Returns the referenced object with one strong reference held for the caller, or null.
inline TESObjectREFR_14058f050* AcquireReference(const BSPointerHandle_14058f050<TESObjectREFR_14058f050>& arHandle)
{
    NiPointer_14058f050<TESObjectREFR_14058f050> spObject;
    FUN_14000ac90(arHandle, spObject);
    return spObject.get();
}

class BGSScene_14058f050 {
public:
    virtual ~BGSScene_14058f050();
    void FUN_14058f050();  // EndAllSceneDialogue

    const SimpleArray_14058f050<uint32_t>& GetActors()
    {
        return pTemplateScene ? *FUN_14058cb40(pTemplateScene) : ActorsA;
    }

    uint8_t unk08[0x0c];
    uint32_t uiFormID;
    uint8_t unk18[0x10];
    uint32_t m_uFlags;
    uint8_t unk2C[0x1c];
    SimpleArray_14058f050<uint32_t> ActorsA;
    uint8_t unk60[0x48];
    TESQuest_14058f050* pParentQuest;
    BGSScene_14058f050* pTemplateScene;
};

void BGSScene_14058f050::FUN_14058f050()
{
    if (m_uFlags & 1) {
        const SimpleArray_14058f050<uint32_t>& actors = GetActors();
        for (uint32_t i = 0; i < actors.uiSize; ++i) {
            const uint32_t* p = actors.pData;
            TESObjectREFR_14058f050* pActor = AcquireReference(pParentQuest->FUN_1405dcf60(p[i]));
            if (pActor) {
                if (pActor->GetCurrentScene() == this)
                    pActor->SetCurrentScene(0);
                pActor->DecRefCount();
            }
        }
        RadioManager::StopSceneSounds(uiFormID);
    }
}
}   // namespace f4m_14058f050

// @f4 0x14058f140
namespace f4m_14058f140 {
// addr: 0x14058f140
// src: reasoned; PC_PDB_2019 0x14058f140

struct BGSSoundDescriptorForm_14058f140;

struct ObjectRefHandle_14058f140 {
    uint32_t iBits;
    bool operator==(const ObjectRefHandle_14058f140& rhs) const { return iBits == rhs.iBits; }
};

struct TESObjectREFR_14058f140 {
    // TESObjectREFR::GetHandle
    ObjectRefHandle_14058f140 FUN_140411410();
};

struct TESQuest_14058f140 {
    // TESQuest::GetAliasedRef
    ObjectRefHandle_14058f140 FUN_1405dcf60(uint32_t aiAliasID) const;
};

struct BGSSceneAction_14058f140 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual uint32_t GetType();

    uint32_t uiAliasID;                         // 0x08
    uint8_t pad0c[8];
    uint8_t ucFlags;                            // 0x14
    uint8_t pad15[0x2b];
    BGSSoundDescriptorForm_14058f140* pSound;   // 0x40
    uint8_t pad48[4];
    uint32_t uiSoundID;                         // 0x4c
};

struct ActionIter_14058f140 {
    BGSSceneAction_14058f140** p;
    ActionIter_14058f140(BGSSceneAction_14058f140** a) : p(a) {}
    BGSSceneAction_14058f140* operator*() const { return *p; }
    ActionIter_14058f140& operator++() { ++p; return *this; }
    bool operator!=(const ActionIter_14058f140& o) const { return p != o.p; }
};

struct ActionArray_14058f140 {
    BGSSceneAction_14058f140** pData;           // 0x00
    uint32_t uiCapacity;                        // 0x08
    uint8_t pad0c[4];
    uint32_t uiSize;                            // 0x10

    ActionIter_14058f140 begin() { BGSSceneAction_14058f140** p = 0; if (uiSize) p = pData; return ActionIter_14058f140(p); }
    ActionIter_14058f140 end() { BGSSceneAction_14058f140** p = 0; if (uiSize) p = pData + uiSize; return ActionIter_14058f140(p); }
};

struct BGSScene_14058f140 {
    uint8_t pad00[0x90];
    ActionArray_14058f140 Actions;              // 0x90
    TESQuest_14058f140* pParentQuest;           // 0xa8

    void FUN_14058f140(TESObjectREFR_14058f140* apRef, BGSSoundDescriptorForm_14058f140* apSound, uint32_t aiID);
};

struct SetSoundFunctor_14058f140 {
    BGSScene_14058f140* pScene;
    TESObjectREFR_14058f140* pRef;
    BGSSoundDescriptorForm_14058f140* pSound;
    uint32_t uiID;
    void operator()(BGSSceneAction_14058f140* pAction) const
    {
        if (pAction && pAction->GetType() == 6 && (pAction->ucFlags & 1) && !(pAction->ucFlags & 2)) {
            uint32_t uiAlias = pAction->uiAliasID;
            TESQuest_14058f140* pQuest = pScene->pParentQuest;
            if (pQuest->FUN_1405dcf60(uiAlias) == pRef->FUN_140411410()) {
                pAction->pSound = pSound;
                pAction->uiSoundID = uiID;
            }
        }
    }
};

void BGSScene_14058f140::FUN_14058f140(TESObjectREFR_14058f140* apRef, BGSSoundDescriptorForm_14058f140* apSound, uint32_t aiID)
{
    SetSoundFunctor_14058f140 kFunctor = { this, apRef, apSound, aiID };
    ActionIter_14058f140 it = Actions.begin();
    ActionIter_14058f140 itEnd = Actions.end();
    for (; it != itEnd; ++it) {
        kFunctor(*it);
    }
}
}   // namespace f4m_14058f140

// @f4 0x14058f240
namespace f4m_14058f240 {
// src: PC_PDB_2019 0x14058f240

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual bool IsDisabled() const;

    uint32_t uiActorID;
    uint16_t usIndex;
    uint16_t usStartPhase;
    uint16_t usEndPhase;
    uint16_t usPad12;
    uint32_t uiFlags;
};

class BGSSceneActionStartScene : public BGSSceneAction
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

class BGSScene
{
public:
    bool GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene* apAction);

    uint8_t aucFormData[0x90];
    BSTArray<BGSSceneAction*> ActionsA;
};

bool BGSScene::GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene* apAction)
{
    bool bOnlyAction = true;
    for (BGSSceneAction* action : ActionsA)
    {
        if (action && action != apAction && !action->IsDisabled() && !(action->uiFlags & 2))
        {
            if (apAction->usStartPhase == action->usStartPhase)
                bOnlyAction = false;
        }
    }
    return bOnlyAction;
}
}   // namespace f4m_14058f240

// @f4 0x14058f530
namespace f4m_14058f530 {
// The largest float, kept as a named constant.
extern const float DAT_142c48d68;

// An array of 32-bit handles, laid out as the engine's dynamic array.
struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    // The address of an element, or null when the array is empty.
    uint32_t* Iterator(uint32_t index, uint32_t available) const
    {
        uint32_t* iterator = 0;
        if (available) {
            iterator = static_cast<uint32_t*>(data) + index;
        }
        return iterator;
    }
};

struct EntrySet;
HandleArray* FUN_14058cb40(EntrySet* parent);

struct EntrySet {
    float FUN_14058f530();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HandleArray handles;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    EntrySet* parent;
};

// Keeps the smallest value seen while visiting handles.
struct MinimumVisitor {
    MinimumVisitor(EntrySet* entrySet, float& result, float initialMinimum)
    {
        minimum = &result;
        result = initialMinimum;
        owner = entrySet;
    }

    uint32_t FUN_140591bd0(uint32_t handle);

    EntrySet* owner;
    float* minimum;
};

// Walks the handles of the set (its parent's, when it has a parent) and returns the smallest value the visitor
// finds, or the largest float when there are none. The walk stops early when the visitor asks for it.
float EntrySet::FUN_14058f530()
{
    const float initialMinimum = DAT_142c48d68;
    float minimum;
    MinimumVisitor visitor(this, minimum, initialMinimum);
    HandleArray* array = parent ? FUN_14058cb40(parent) : &handles;
    const uint32_t count = array->size;
    uint32_t* handle = array->Iterator(0, count);
    uint32_t* last = array->Iterator(count, count);
    if (handle != last) {
        do {
            if (visitor.FUN_140591bd0(*handle) != 1) {
                break;
            }
            ++handle;
        } while (handle != last);
        return minimum;
    }
    return initialMinimum;
}
}   // namespace f4m_14058f530

// @f4 0x14058f5e0
namespace f4m_14058f5e0 {
// addr: 0x14058f5e0
// src: public symbol name, PC_PDB_2019 0x14058f5e0
// BGSScene::GetReferencesSceneID looks a reference up in the scene's actor list and returns the
// alias it is registered under, or an invalid id when the reference does not belong to it.

struct BSHandleRefObject_14058f5e0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14058f5e0
{
    char pad00[0x20];
    BSHandleRefObject_14058f5e0 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_14058f5e0* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct ObjectRefHandle_14058f5e0
{
    uint32_t value;
};

struct NiPointer_14058f5e0;
bool FUN_14000ac90(const ObjectRefHandle_14058f5e0& handle, NiPointer_14058f5e0& out) throw();   // GetSmartPointer

struct NiPointer_14058f5e0
{
    TESObjectREFR_14058f5e0* m_pObject;
    NiPointer_14058f5e0(const ObjectRefHandle_14058f5e0& arHandle) throw() : m_pObject(0) { FUN_14000ac90(arHandle, *this); }
    ~NiPointer_14058f5e0() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR_14058f5e0*() const throw() { return m_pObject; }
};

struct TESQuest_14058f5e0
{
    ObjectRefHandle_14058f5e0 FUN_1405dcf60(uint32_t uiAliasID) const throw();   // GetAliasedRef
};

struct ActorArray_14058f5e0
{
    uint32_t* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t& operator[](uint32_t index) const throw() { return data[index]; }
};

struct BGSScene_14058f5e0;
ActorArray_14058f5e0* FUN_14058cb40(BGSScene_14058f5e0* apScene) throw();

struct BGSScene_14058f5e0
{
    char pad_0000[0x48];
    ActorArray_14058f5e0 Actors;            // 0x48
    char pad_0060[0x48];
    TESQuest_14058f5e0* pParentQuest;       // 0xa8
    BGSScene_14058f5e0* pTemplateScene;     // 0xb0

    uint32_t FUN_14058f5e0(const TESObjectREFR_14058f5e0* apRef);
};

uint32_t BGSScene_14058f5e0::FUN_14058f5e0(const TESObjectREFR_14058f5e0* apRef)
{
    ActorArray_14058f5e0* pActors = pTemplateScene ? FUN_14058cb40(pTemplateScene) : &Actors;

    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = 0; i < pActors->size; i++)
    {
        const uint32_t* pIDs = pActors->data;
        NiPointer_14058f5e0 spref(pParentQuest->FUN_1405dcf60(pIDs[i]));
        if (spref == apRef)
        {
            result = (*pActors)[i];
            break;
        }
    }
    return result;
}
}   // namespace f4m_14058f5e0

// @f4 0x14058f6f0
namespace f4m_14058f6f0 {
class BGSScene;

class BGSScenePhase {
public:
    bool CheckStartConditions(BGSScene* apScene) const;
};

class BGSSceneAction {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual uint32_t GetType();

    bool GetInPhaseRange(uint32_t auiPhase);

    bool HasFlag25() const { return ((uiActionFlags >> 25) & 1) != 0; }
    bool IsActive() const { return (ucStateFlags & 1) != 0; }
    bool IsComplete() const { return (ucStateFlags & 2) != 0; }

    uint64_t unk08;
    uint32_t uiActionFlags;
    uint8_t ucStateFlags;
    uint8_t pad15[3];
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
    void DisplaySpeechChallenge(BGSScene* apScene);

    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    void* pSpeechChallengeData;
};

template <class T>
struct SimpleBSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    struct iterator {
        T* p;
        iterator(T* ptr) : p(ptr) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        iterator& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
    };

    iterator begin() {
        T* p = 0;
        if (base.size)
            p = static_cast<T*>(alloc.data);
        return iterator(p);
    }

    iterator end() {
        T* p = 0;
        if (base.size)
            p = static_cast<T*>(alloc.data) + base.size;
        return iterator(p);
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(alloc.data)[index];
    }

    uint32_t size() const { return base.size; }
};

class BGSScene {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t m_uFlags;
    uint32_t pad2C;
    SimpleBSTArray<BGSScenePhase*> PhasesA;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
    SimpleBSTArray<BGSSceneAction*> ActionsA;
    uint64_t pParentQuest;
    uint64_t pTemplateScene;
    uint32_t uiFlags;
    uint32_t padBC;
    uint64_t RepeatConditions;
    uint32_t iSpeakerID;
    uint32_t iCurrentActivePhase;

    bool HasFlag10() const { return ((uiFlags >> 10) & 1) != 0; }
    bool DisplayPlayerSpeechChallenge();
};

// src: PC_PDB_2019 0x14058f6f0
bool BGSScene::DisplayPlayerSpeechChallenge()
{
        bool bDisplayed = false;
    uint32_t uiPhase = iCurrentActivePhase;
    for (BGSSceneAction* pAction : ActionsA)
    {
        if (pAction && pAction->GetType() == 3)
        {
            bool bFound = false;
            while (!bFound && uiPhase < PhasesA.size())
            {
                BGSScenePhase* pPhase = PhasesA[uiPhase];
                if (pPhase)
                {
                    if (pPhase->CheckStartConditions(this))
                        bFound = true;
                    else
                        ++uiPhase;
                }
            }

            BGSSceneActionPlayerDialogue* pDialogue = static_cast<BGSSceneActionPlayerDialogue*>(pAction);
            if ((pDialogue->IsActive() && !pDialogue->IsComplete()
                    && (!pDialogue->HasFlag25() || pDialogue->pSpeechChallengeData == 0))
                || (HasFlag10() && pDialogue->GetInPhaseRange(uiPhase)
                    && !pDialogue->IsActive() && !pDialogue->IsComplete()))
            {
                pDialogue->DisplaySpeechChallenge(this);
                bDisplayed = true;
                break;
            }
        }
    }

    return bDisplayed;
}
}   // namespace f4m_14058f6f0

// @f4 0x14058f810
namespace f4m_14058f810 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" uint8_t DAT_1459da8b0;
extern "C" float DAT_1459da8b4;

struct Cls_14058f810 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_14058f810(Cls_14058f810* self)
{
    uint32_t edi = self->size + 1;
    uint8_t sil = DAT_1459da8b0;
    if (edi > self->capacity) {
        FUN_140d0a110(self, edi);
    }
    self->data[self->size] = sil;
    self->size = edi;
    edi += 4;
    float xmm6 = DAT_1459da8b4;
    if (edi > self->capacity) {
        FUN_140d0a110(self, edi);
    }
    *reinterpret_cast<float*>(self->data + self->size) = xmm6;
    self->size = edi;
}
}   // namespace f4m_14058f810

// @f4 0x14058f8a0
namespace f4m_14058f8a0 {
extern unsigned char DAT_1459da8b0[];
extern unsigned char DAT_1459da8b4[];
void FUN_140d06e20(void*, void*, int, int);

void FUN_14058f8a0(void* apArg1)
{
    FUN_140d06e20(apArg1, DAT_1459da8b0, 1, 1);
    FUN_140d06e20(apArg1, DAT_1459da8b4, 4, 4);
}
}   // namespace f4m_14058f8a0

// @f4 0x14058f8f0
namespace f4m_14058f8f0 {
extern uint8_t DAT_1459da8b0;
extern float DAT_1459da8b4;

void FUN_14058f8f0()
{
    DAT_1459da8b0 = 0;
    DAT_1459da8b4 = 0.0f;
}
}   // namespace f4m_14058f8f0

// @f4 0x14058f910
namespace f4m_14058f910 {
// src: RTTI for class names, with reasoned names for the partial action layout.
class BGSScene;
class BGSScenePhase;
class TESFile;
class TESQuest;
class TESConditionItem;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESTopic;

enum SCENE_ACTION_TYPE
{
    kPlayerDialogue = 3
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile*);
    virtual void InitItem(BGSScene*);
    virtual void Copy(BGSSceneAction*);
    virtual void StartAction(BGSScene*);
    virtual void EndAction(BGSScene*);
    virtual void UpdateAction(BGSScene*);
    virtual void ResetActionData(BGSScene*);
    virtual SCENE_ACTION_TYPE GetType() const;
    virtual void LoadGame(BGSScene*, BGSLoadFormBuffer*);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void InitLoadGame(BGSScene*, BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual float GetActionPercentDone(const BGSScene*);
    virtual bool QFaceHeadTrackTarget(const BGSScene*) const;
    virtual bool IsActionComplete() const;
    virtual void SetInputActionScene();

    bool GetInPhaseRange(unsigned int phase);

    enum Status
    {
        kRunning = 1,
        kComplete = 2
    };

    uint32_t actorID;
    uint32_t actionID;
    uint32_t actionFlags;
    uint8_t status;
    uint32_t startPhase;
    uint32_t endPhase;

    enum FlagShift
    {
        kUsesResponseSceneShift = 25
    };
};

// src: RTTI and reasoned names for dialogue state.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class Iterator
    {
    public:
        explicit Iterator(T* item) : item(item) {}
        T& operator*() const { return *item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }
        bool operator==(T* other) const { return item == other; }
        bool operator!=(T* other) const { return item != other; }

    private:
        T* item;
    };

    Iterator begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(data);
        return Iterator(first);
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};

class BGSSceneActionConversationBase : public BGSSceneAction
{
    BSTArray<uint32_t> headTrackActors;
    BSTArray<TESTopic*> dialogueTopics;
    BSTArray<uint32_t> dialogueActors;
};

class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopic* positiveResponse;
    TESTopic* negativeResponse;
    TESTopic* neutralResponse;
    TESTopic* questionResponse;
    TESTopic* failureResponse;
    TESTopic* successResponse;
    BGSScene* responseScene;
};

class IKeywordFormBase
{
protected:
    virtual ~IKeywordFormBase();
};

class TESCondition
{
    TESConditionItem* head;
};

// src: PC_PDB_2019 0x14058f910
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    void SetInputActionsScene();

private:
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
};

// src: PC_PDB_2019 0x14058f910
void BGSScene::SetInputActionsScene()
{
    BGSSceneAction* pendingAction = nullptr;
    uintptr_t activeAction = 0;
    auto current = ActionsA.begin();
    const auto end = ActionsA.end();
    if (current == end)
        return;

    do
    {
        BGSSceneAction* action = *current;
        if (action->GetType() == kPlayerDialogue)
        {
            const uint8_t status = action->status;
            if ((status & BGSSceneAction::kRunning) && !(status & BGSSceneAction::kComplete))
            {
                BGSSceneActionPlayerDialogue* dialogue = static_cast<BGSSceneActionPlayerDialogue*>(action);
                // Q14: Test the flag in the shifted byte.
                const uint8_t responseFlags = static_cast<uint8_t>(dialogue->actionFlags >> BGSSceneAction::kUsesResponseSceneShift);
                if (!(responseFlags & 1) || !dialogue->responseScene)
                {
                    activeAction = reinterpret_cast<uintptr_t>(action);
                    break;
                }
            }

            if (action->GetInPhaseRange(iCurrentActivePhase + 1) && !(action->status & BGSSceneAction::kRunning))
                pendingAction = action;
        }
        else if (action->status & BGSSceneAction::kRunning)
        {
            action->SetInputActionScene();
        }
    } while (++current != end);

    // Q14: The integer test preserves the null check on the selected action.
    if (activeAction > 0)
        reinterpret_cast<BGSSceneAction*>(activeAction)->SetInputActionScene();
    else if (pendingAction)
        pendingAction->SetInputActionScene();
}
}   // namespace f4m_14058f910

// @f4 0x14058fa10
namespace f4m_14058fa10 {
class BGSScene;
class BGSScenePhase;
class TESFile;
class TESQuest;

// src: reasoned scene action layout and virtual dispatch names
class BGSSceneAction
{
public:
    enum ActionType
    {
        kDialogue = 0,
        kPlayerDialogue = 3,
        kNPCResponseDialogue = 5
    };

    enum StateFlag
    {
        kRunning = 1,
        kComplete = 2
    };

    virtual ~BGSSceneAction();
    virtual void Unidentified1();
    virtual void Unidentified2();
    virtual void Unidentified3();
    virtual void Unidentified4();
    virtual void Unidentified5();
    virtual void Unidentified6();
    virtual void Unidentified7();
    virtual ActionType GetType() const;
    virtual void Unidentified9();
    virtual void Unidentified10();
    virtual void Unidentified11();
    virtual void Unidentified12();
    virtual void Unidentified13();
    virtual void Unidentified14();
    virtual void Unidentified15();
    virtual void Unidentified16();
    virtual void Unidentified17();
    virtual void StartAction(BGSScene* scene);

    uint32_t actorID;
    uint32_t startPhase;
    uint32_t endPhase;
    uint8_t stateFlags;
};

// src: PC_PDB_2019 scene base layout
class IKeywordFormBase
{
protected:
    virtual ~IKeywordFormBase();
};

// src: reasoned typed iteration over the shared array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class Iterator
    {
    public:
        explicit Iterator(T* position = nullptr) : position(position) {}

        T& operator*() const { return *position; }
        Iterator& operator++()
        {
            ++position;
            return *this;
        }
        bool operator!=(const T* other) const { return position != other; }

    private:
        T* position;
    };

    Iterator begin()
    {
        Iterator first;
        if (this->size != 0)
            first = Iterator(static_cast<T*>(this->data));
        return first;
    }

    const T* end()
    {
        return this->size ? static_cast<T*>(this->data) + this->size : nullptr;
    }
};

// src: PC_PDB_2019 scene member layout
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    void RestartAllCurrentPhaseActions();

private:
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<uint32_t> ActorsA;
    BSTArray<uint32_t> ActorFlagsA;
    BSTArray<uint32_t> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
};

// src: PC_PDB_2019 0x14058fa10
void BGSScene::RestartAllCurrentPhaseActions()
{
    // Q14: Compare the iterator to the end pointer.
    auto current = ActionsA.begin();
    const auto last = ActionsA.end();
    for (; current != last; ++current)
    {
        BGSSceneAction* action = *current;
        if (!action)
            continue;
        const uint8_t stateFlags = action->stateFlags;
        if (!(stateFlags & BGSSceneAction::kRunning))
            continue;
        if (stateFlags & BGSSceneAction::kComplete)
            continue;
        if (action->GetType() == BGSSceneAction::kDialogue)
            continue;
        if (action->GetType() == BGSSceneAction::kPlayerDialogue)
            continue;
        if (action->GetType() == BGSSceneAction::kNPCResponseDialogue)
            continue;
        action->StartAction(this);
    }
}
}   // namespace f4m_14058fa10

// @f4 0x14058fac0
namespace f4m_14058fac0 {
struct Node_14058fac0;

struct Visitor_14058fac0
{
    Node_14058fac0* owner;      // 0x00
    uint32_t value;             // 0x08
    bool valid;                 // 0x0c
};

int FUN_140590500(Visitor_14058fac0* visitor, void* item);

struct ItemList_14058fac0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Node_14058fac0
{
    char pad00[0x28];
    uint32_t flags;             // 0x28
    char pad2c[0x64];
    ItemList_14058fac0 items;   // 0x90
    char pada8[0x24];
    uint32_t value;             // 0xcc

    void FUN_14058fac0();
};

void Node_14058fac0::FUN_14058fac0()
{
    Visitor_14058fac0 visitor;
    visitor.owner = this;
    visitor.value = value;
    visitor.valid = true;
    void** it = items.begin();
    void** last = items.end();
    for (; it != last; ++it)
    {
        if (FUN_140590500(&visitor, *it) != 1)
            break;
    }
    if (visitor.valid)
        flags |= 2;
    else
        flags &= 0xfffffffd;
    flags &= 0xfffffbff;
}
}   // namespace f4m_14058fac0

// @f4 0x14058fca0
namespace f4m_14058fca0 {
class BGSScene;
class BGSScenePhase;
class BGSSceneAction;
class TESQuest;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }

    template <class Visitor> void ForEach(Visitor& visitor)
    {
        for (T* first = begin(), *last = end(); first != last; ++first) {
            if (visitor(*first) != BSContainer::kContinue)
                break;
        }
    }
};

class TESObjectREFR {
public:
    BGSScene* GetCurrentScene() { return vtable->getCurrentScene(this); }
    void SetCurrentScene(BGSScene* scene) { vtable->setCurrentScene(this, scene); }

private:
    struct VTable {
        void* precedingMethods[0x2e0 / sizeof(void*)];
        BGSScene* (*getCurrentScene)(TESObjectREFR*);
        void (*setCurrentScene)(TESObjectREFR*, BGSScene*);
    };
    const VTable* vtable;
};

struct ParentedRecord_14058cb40;
char* ParentedRecord_GetRootBlock_14058cb40(ParentedRecord_14058cb40* scene);
extern "C" bool FUN_1402c21f0(BGSScene* scene);
extern "C" TESObjectREFR* DAT_145aa4388;

class BGSScene {
public:
    struct AddorRemoveSceneOnActorsFunctor {
        BGSScene* scene;
        bool add;
        BSContainer::ForEachResult operator()(unsigned int actorId);
    };

protected:
    void AddorRemoveSceneOnActors(bool add);

private:
    BSTArray<unsigned int>& GetActors()
    {
        if (pTemplateScene)
            return *reinterpret_cast<BSTArray<unsigned int>*>(
                ParentedRecord_GetRootBlock_14058cb40(reinterpret_cast<ParentedRecord_14058cb40*>(pTemplateScene)));
        return ActorsA;
    }

    bool UsesPlayerDialogue() const
    {
        if (pTemplateScene)
            return FUN_1402c21f0(pTemplateScene);
        return (uiFlags & (1u << 5)) != 0;
    }

    char formAndKeywordData[0x28];
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x14058fca0
void BGSScene::AddorRemoveSceneOnActors(bool add)
{
    AddorRemoveSceneOnActorsFunctor visitor = {this, add};
    GetActors().ForEach(visitor);

    if (UsesPlayerDialogue() || DAT_145aa4388->GetCurrentScene() == this) {
        if (add) {
            if ((m_uFlags & 1) && DAT_145aa4388->GetCurrentScene() != this)
                DAT_145aa4388->SetCurrentScene(this);
        } else if (DAT_145aa4388->GetCurrentScene() == this) {
            DAT_145aa4388->SetCurrentScene(0);
        }
    }
}
}   // namespace f4m_14058fca0

// @f4 0x14058fdb0
namespace f4m_14058fdb0 {
extern void FUN_1402c5cc0(void *object);
// src: reasoned — processes objects selecting virtual operation three.
uint32_t ProcessOperationThreeObject(void *context, void *object) {
  (void)context;
  typedef uint32_t (*GetOperation)(void *);
  GetOperation *methods = *static_cast<GetOperation **>(object);
  if (methods[8](object) == 3)
    FUN_1402c5cc0(object);
  return 1;
}
}   // namespace f4m_14058fdb0

// @f4 0x14058ffa0
namespace f4m_14058ffa0 {
class DispatchInterface14058ffa0_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14058ffa0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14058ffa0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14058ffa0_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

struct ObservedLayout2 {
    uint64_t field0;
    uint8_t unknown8[12];
    uint8_t field14;
};

uint32_t FUN_14058ffa0(uint64_t arg1, const ObservedLayout2* typed2)
{
    if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
        const uint8_t value211 = typed2->field14;
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value211)) & 1) == 0)) {
            if (!((static_cast<uint8_t>(static_cast<uint32_t>(value211)) & 2) != 0)) {
                const uint64_t value331 = typed2->field0;
                const uint64_t callResult391 = reinterpret_cast<DispatchInterface14058ffa0_27*>(reinterpret_cast<uintptr_t>(typed2))->Invoke();
                if (!(static_cast<uint32_t>(callResult391) == 0)) {
                    const uint64_t value461 = typed2->field0;
                    const uint64_t callResult521 = reinterpret_cast<DispatchInterface14058ffa0_34*>(reinterpret_cast<uintptr_t>(typed2))->Invoke();
                    if (!(static_cast<uint32_t>(callResult521) == 3)) {
                        const uint64_t value601 = typed2->field0;
                        const uint64_t callResult661 = reinterpret_cast<DispatchInterface14058ffa0_42*>(reinterpret_cast<uintptr_t>(typed2))->Invoke();
                        if (!(static_cast<uint32_t>(callResult661) == 5)) {
                            const uint64_t value741 = typed2->field0;
                            const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg1);
                            reinterpret_cast<DispatchInterface14058ffa0_53*>(reinterpret_cast<uintptr_t>(typed2))->Invoke(value771);
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_14058ffa0
