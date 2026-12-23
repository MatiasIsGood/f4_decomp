// src/f4staging/f4blk_140590000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1405915f0
namespace f4m_1405915f0 {
class HandleManager;
class BGSScene;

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
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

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

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
// src: reasoned names (the virtual functions this function calls, by slot)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05();
    virtual bool IsPlayerAction();                  // 06
    virtual void Virtual07();
    virtual int GetActionType() const;              // 08
    virtual void Virtual09(); virtual void Virtual0a();
    virtual void Virtual0b(); virtual void Virtual0c(); virtual void Virtual0d(); virtual void Virtual0e();
    virtual void ResetActionData(BGSScene* apScene);    // 0f
    virtual void Virtual10(); virtual void Virtual11(); virtual void Virtual12();
    virtual void EndAction(BGSScene* apScene);          // 13

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (BGSSceneActionDialogue)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    float GetMaxDialogueFOV() const;    // src: PC_PDB_2019 0x1405956d0
    float GetFOVChangeRate() const;     // src: PC_PDB_2019 0x140595620
};

// src: reasoned name (the player's reference)
extern TESObjectREFR* DAT_1459d6fd0;

// src: PC_PDB_2019 (CalculateDialogueActionPlayerFOVFunctor; 0x10 bytes)
class CalculateDialogueActionPlayerFOVFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

    BGSScene* pParentScene;     // 00
    float fFOV;                 // 08
    float fChangeRate;          // 0c
};

// src: PC_PDB_2019 0x1405915f0
BSContainer::ForEachResult CalculateDialogueActionPlayerFOVFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction && apAction->bActive) {
        // Q14: the parent quest is read into a local first; read inside the call expression the scene pointer is
        // loaded into the argument register itself rather than a scratch register.
        TESQuest* pQuest = pParentScene->pParentQuest;
        // Look up the reference that fills the action's alias.
        // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
        // GetSmartPointer is zeroed before the alias getter runs and grows the function.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pQuest->GetAliasedRef(apAction->iActorID)));
        // A dialogue action spoken by the player sets the field of view and the rate it changes at; stop the walk.
        if (spref && apAction->GetActionType() == 0 && spref == DAT_1459d6fd0) {
            BGSSceneActionDialogue* pDialogue = static_cast<BGSSceneActionDialogue*>(apAction);
            fFOV = pDialogue->GetMaxDialogueFOV();
            fChangeRate = pDialogue->GetFOVChangeRate();
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1405915f0

// @f4 0x1405916f0
namespace f4m_1405916f0 {
class HandleManager;
class BGSScene;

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
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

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

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
// src: reasoned names (the virtual functions this function calls, by slot)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05();
    virtual bool IsPlayerAction();                  // 06
    virtual void Virtual07(); virtual void Virtual08(); virtual void Virtual09(); virtual void Virtual0a();
    virtual void Virtual0b(); virtual void Virtual0c(); virtual void Virtual0d(); virtual void Virtual0e();
    virtual void ResetActionData(BGSScene* apScene);    // 0f
    virtual void Virtual10(); virtual void Virtual11(); virtual void Virtual12();
    virtual void EndAction(BGSScene* apScene);          // 13

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (CompleteReferenceCurrentActionFunctor; 0x10 bytes)
class CompleteReferenceCurrentActionFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

    BGSScene* pParentScene;     // 00
    TESObjectREFR* pRef;        // 08
};

// src: PC_PDB_2019 0x1405916f0
BSContainer::ForEachResult CompleteReferenceCurrentActionFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction && apAction->bActive) {
        // Q14: the parent quest is read into a local first; read inside the call expression the scene pointer is
        // loaded into the argument register itself rather than a scratch register.
        TESQuest* pQuest = pParentScene->pParentQuest;
        // Look up the reference that fills the action's alias.
        // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
        // GetSmartPointer is zeroed before the alias getter runs and saves the registers differently.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pQuest->GetAliasedRef(apAction->iActorID)));
        // The action belongs to the reference this functor completes actions for: end it and stop the walk.
        if (spref && spref == pRef) {
            apAction->EndAction(pParentScene);
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1405916f0

// @f4 0x140591900
namespace f4m_140591900 {
class HandleManager;
class BGSScene;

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
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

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
    virtual ~TESForm();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: reasoned names (placeholders for the virtual slots before FE)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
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
    virtual void UnkF1(); virtual void UnkF2(); virtual void UnkF3(); virtual void UnkF4(); virtual void UnkF5();
    virtual void UnkF6(); virtual void UnkF7(); virtual void UnkF8(); virtual void UnkF9(); virtual void UnkFA();
    virtual void UnkFB(); virtual void UnkFC(); virtual void UnkFD();
    // src: reasoned name (virtual slot FE of TESObjectREFR and Actor; Actor's own function answers for actors)
    virtual bool IsInCombat() const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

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

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};
// src: PC_PDB_2019 (BSTArray<unsigned int,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: RTTI (Actor: TESObjectREFR at 0; its own virtual function answers slot FE)
class Actor : public TESObjectREFR
{
};

class BGSScenePhase;
class BGSSceneAction;

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 (BGSScene: TESForm at 0, IKeywordFormBase at 20; members up to the template scene)
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    // src: PC_PDB_2019 0x14058cb40
    const BSTArray<unsigned int>& GetActors() const;

    // src: reasoned name (the actor alias list, taken from the template scene when the scene has one)
    const BSTArray<unsigned int>& GetSceneActorList() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

    uint32_t m_uFlags;                                  // 28
    BSTArray<BGSScenePhase*> PhasesA;                   // 30
    BSTArray<unsigned int> ActorsA;                     // 48
    BSTArray<unsigned int> ActorFlagsA;                 // 60
    BSTArray<unsigned int> ActorProgressionFlagsA;      // 78
    BSTArray<BGSSceneAction*> ActionsA;                 // 90
    TESQuest* pParentQuest;                             // a8
    BGSScene* pTemplateScene;                           // b0
};

// src: PC_PDB_2019 0x140591900
bool GetSceneActorsInCombat(BGSScene* apScene)
{
    bool bInCombat = false;
    // Only an active scene (flag 1) of a quest has actors to ask.
    if (apScene && (apScene->m_uFlags & 1)) {
        TESQuest* pQuest = apScene->pParentQuest;
        if (pQuest) {
            const BSTArray<unsigned int>& actors = apScene->GetSceneActorList();
            // Walk the scene's actor aliases until one of them is in combat.
            for (uint32_t i = 0; i < actors.size && !bInCombat; ++i) {
                // Q14: the alias ID is read as *(&actors[0] + i); written as actors[i], the array data and the
                // index are loaded into each other's scratch registers.
                BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pQuest->GetAliasedRef(*(&actors[0] + i))));
                if (spref) {
                    // Only an actor can be in combat.
                    Actor* pActor = spref->formType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
                    if (pActor)
                        bInCombat = pActor->IsInCombat();
                }
            }
        }
    }
    return bInCombat;
}
}   // namespace f4m_140591900

// @f4 0x140591a40
namespace f4m_140591a40 {
class HandleManager;
class BGSScene;
class TESObjectCELL;
class BGSLocation;
class TESPackage;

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
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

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
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* FUN_140e2a710();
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
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0, PACKAGE_DATA PackData at 20)
// src: modding-community layout (the package flags at 20, the package type at 24)
class TESPackage : public TESForm
{
public:
    uint32_t uiPackFlags;           // 20
    uint8_t cPackageType;           // 24
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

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

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};
// src: PC_PDB_2019 (BSTArray<unsigned int,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

class BGSScenePhase;
class BGSSceneAction;

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 (BGSScene: TESForm at 0, IKeywordFormBase at 20; members up to the template scene)
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    // src: PC_PDB_2019 0x14058cb40
    const BSTArray<unsigned int>& GetActors() const;

    // src: reasoned name (the actor alias list, taken from the template scene when the scene has one)
    const BSTArray<unsigned int>& GetSceneActorList() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

    uint32_t m_uFlags;                                  // 28
    BSTArray<BGSScenePhase*> PhasesA;                   // 30
    BSTArray<unsigned int> ActorsA;                     // 48
    BSTArray<unsigned int> ActorFlagsA;                 // 60
    BSTArray<unsigned int> ActorProgressionFlagsA;      // 78
    BSTArray<BGSSceneAction*> ActionsA;                 // 90
    TESQuest* pParentQuest;                             // a8
    BGSScene* pTemplateScene;                           // b0
};

// src: PC_PDB_2019 0x140591a40
bool GetSceneActorsInObserveCombat(BGSScene* apScene)
{
    bool bObserving = false;
    // Only an active scene (flag 1) of a quest has actors to ask.
    if (apScene && (apScene->m_uFlags & 1)) {
        TESQuest* pQuest = apScene->pParentQuest;
        if (pQuest) {
            const BSTArray<unsigned int>& actors = apScene->GetSceneActorList();
            // Walk the scene's actor aliases until one of them runs an observe-combat package.
            for (uint32_t i = 0; i < actors.size && !bObserving; ++i) {
                // Q14: the alias ID is read as *(&actors[0] + i); written as actors[i], the array data and the
                // index are loaded into each other's scratch registers.
                BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pQuest->GetAliasedRef(*(&actors[0] + i))));
                if (spref) {
                    // Only an actor runs packages.
                    Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
                    if (pActor && pActor->pCurrentProcess) {
                        // Package type 0x18 is the observe-combat package.
                        TESPackage* pPackage = pActor->pCurrentProcess->FUN_140e2a710();
                        if (pPackage && pPackage->cPackageType == 0x18)
                            bObserving = true;
                    }
                }
            }
        }
    }
    return bObserving;
}
}   // namespace f4m_140591a40
