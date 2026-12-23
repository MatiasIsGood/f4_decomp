// src/f4staging/f4blk_140eb0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <type_traits>
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <new>

// @f4 0x140eb6050
namespace f4m_140eb6050 {
// src: PC_PDB_2019 0x140eb6050 (function name)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration COMMAND_TYPE)
enum COMMAND_TYPE
{
    COMMAND_NONE = 0,
    COMMAND_CALL = 1,
    COMMAND_FOLLOW = 2,
    COMMAND_MOVE = 3,
    COMMAND_ATTACK = 4,
    COMMAND_INSPECT = 5,
    COMMAND_RETRIEVE = 6,
    COMMAND_STAY = 7,
    COMMAND_RELEASE = 8,
    COMMAND_HEAL = 9,
    COMMAND_ASSIGN = 10,
    COMMAND_RIDE = 11,
    COMMAND_ENTER = 12,
    COMMAND_COUNT = 13
};

// src: PDB 1.10.155 (enumeration DIALOGUE_TYPE)
enum DIALOGUE_TYPE
{
    DT_COMMANDDIALOGUE = 1,
    DT_FAVORS = 4
};

// src: PDB 1.10.155 (enumeration DIALOGUE_SUBTYPE)
enum DIALOGUE_SUBTYPE
{
    DST_COMMANDDIALOGUE_CALL = 4,
    DST_COMMANDDIALOGUE_FOLLOW = 5,
    DST_COMMANDDIALOGUE_MOVE = 6,
    DST_COMMANDDIALOGUE_ATTACK = 7,
    DST_COMMANDDIALOGUE_INSPECT = 8,
    DST_COMMANDDIALOGUE_RETRIEVE = 9,
    DST_COMMANDDIALOGUE_STAY = 10,
    DST_COMMANDDIALOGUE_RELEASE = 11,
    DST_COMMANDDIALOGUE_HEAL = 14,
    DST_COMMANDDIALOGUE_ASSIGN = 15,
    DST_COMMANDDIALOGUE_ENTER = 16,
    DST_FAVOR_AGREE = 19,
    DST_FAVOR_REFUSE = 20
};

// src: PDB 1.10.155 (enumeration OBJECT_ACTION)
enum OBJECT_ACTION
{
    OBJECT_ACTION_USE_DEFAULT = 1,
    OBJECT_ACTION_ACTIVATE = 2,
    OBJECT_ACTION_OPEN = 4,
    OBJECT_ACTION_OPEN_BY_DEFAULT = 8
};

// src: PDB 1.10.155 (enumeration COMMAND_REFUSAL_TYPE)
enum COMMAND_REFUSAL_TYPE
{
    COMMAND_REFUSAL_NONE = 0,
    COMMAND_REFUSAL_ANY = 1,
    COMMAND_REFUSAL_IMPOSSIBLE = 2,
    COMMAND_REFUSAL_MORAL = 3,
    COMMAND_REFUSAL_COUNT = 4
};

class Actor;
class HandleManager;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSScene;
class BGSLocation;
class DialogueResponse;
class TESPackage;
class TESTopicInfo;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default, pointer and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the class template, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance: the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class: the destructor slot, virtual slots 1 to 73 by their vtable offsets, CheckInGameFormFlags and its
// parameter, the members, the size, 0x20; a private stand-in because the shared TESForm header declares no CheckInGameFormFlags)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

    bool CheckInGameFormFlags(unsigned short ausFlags) const { return (sInGameFormFlags & ausFlags) != 0; }

    unsigned char unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown01b[0x5];
};

// src: PDB 1.10.155 (class template BSTOptional: the members AlignedBuffer and hasValue, QBuffer, QValue and QHasValue)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

    bool IsEqualValue(const T& arValue) const;
    void SetValue(const T& arValue);
    bool SetValueIfDifferent(const T& arValue);
    T& QValue() { return *static_cast<T*>(QBuffer()); }
    const T& QValue() const { return *static_cast<const T*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type AlignedBuffer;
    bool hasValue;

private:
    void* QBuffer() { return &AlignedBuffer; }
    const void* QBuffer() const { return &AlignedBuffer; }
    void Create(const T& arValue);
};

class PlayerCommandTypeEvent;
template <class T> struct BSTValueRequestEvent;

// src: PDB 1.10.155 (class BSTValueEventSource: base, OptionalValue and DataLock, SetValueIfDifferent, SetValue, QValue, QHasValue, ClearValue, ClearValueIfHasValue, BroadcastEvent and QDataLock)
template <class TEvent>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<TEvent> >
{
public:
    bool SetValueIfDifferent(const COMMAND_TYPE& arValue);
    void SetValue(const COMMAND_TYPE& arValue);
    const COMMAND_TYPE& QValue() const { return OptionalValue.QValue(); }
    bool QHasValue() const;
    void ClearValue();
    void ClearValueIfHasValue();
    void BroadcastEvent();
    BSSpinLock& QDataLock() const;

    BSTOptional<COMMAND_TYPE> OptionalValue;
    BSSpinLock DataLock;
};

class AIProcess;

// src: PDB 1.10.155 (class: the bases up to 0xb8 in the PDB's order, virtual slots 74 to 97 (the GetEditorLocation overload pair in
// descending slot order), CalculateWouldDoFavor, SetAction and SetActionRef with their parameters, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool abForce);

    COMMAND_REFUSAL_TYPE CalculateWouldDoFavor(Actor* apActor);
    void SetAction(OBJECT_ACTION type);
    void SetActionRef(TESObjectREFR* apRefIn);

    unsigned char unknown0b8[0x110 - 0xb8];
};

// src: PDB 1.10.155 (class AIProcess: ProcessGreet and its parameters, the size, 0xe8; a private stand-in because the shared
// AIProcess header declares no methods)
class AIProcess
{
public:
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
    // AIProcess::SetDoingCommand (src: PDB 1.10.155): the shared map names another function at this address
    void FUN_140e39090(bool bDoingCommand);
    // AIProcess::IsDoingCommand (src: PDB 1.10.155): the shared map names another function at this address
    bool FUN_140e39070() const;

    unsigned char unknown000[0xe8];
};

// src: PDB 1.10.155 (base, the member pCurrentProcess at its offset, InitiateFavorPackage and its parameters, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    void InitiateFavorPackage(TESObjectREFR* apRef, COMMAND_TYPE aeType);

    unsigned char unknown110[0x300 - 0x110];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x490 - 0x308];
};

// src: PDB 1.10.155 (namespace, SendCommandModeGiveCommand and SendActivate with their parameters)
namespace TESObjectREFR_Events
{
    void SendCommandModeGiveCommand(const NiPointer<TESObjectREFR>& ahActor, const NiPointer<TESObjectREFR>& ahTarget, int aiCommandValue);
    void SendActivate(const NiPointer<TESObjectREFR>& ahObjectActivated, const NiPointer<TESObjectREFR>& ahActionRef);
}

// src: PDB 1.10.155 (class, base, members hActorDoingPlayerCommand, PlayerCurrentCommandType and pCommandTarget, SayCommand, the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    void SayCommand();

    unsigned char unknown490[0xb1c - 0x490];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorDoingPlayerCommand;
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    unsigned char unknownb38[0xd28 - 0xb38];
    TESObjectREFR* pCommandTarget;
    unsigned char unknownd30[0xe10 - 0xd30];
};

// pPlayer (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

void PlayerCharacter::SayCommand()
{
    DIALOGUE_SUBTYPE eDialogueSubtype = DST_COMMANDDIALOGUE_MOVE;
    Actor* pActor = 0;
    {
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(DAT_145aa4388->hActorDoingPlayerCommand, spActor);
        pActor = spActor.getPtr();
    }
    switch (PlayerCurrentCommandType.QValue())
    {
    case COMMAND_CALL:
        eDialogueSubtype = DST_COMMANDDIALOGUE_CALL;
        break;
    case COMMAND_FOLLOW:
        eDialogueSubtype = DST_COMMANDDIALOGUE_FOLLOW;
        break;
    case COMMAND_ATTACK:
        eDialogueSubtype = DST_COMMANDDIALOGUE_ATTACK;
        break;
    case COMMAND_INSPECT:
        eDialogueSubtype = DST_COMMANDDIALOGUE_INSPECT;
        break;
    case COMMAND_RETRIEVE:
        eDialogueSubtype = DST_COMMANDDIALOGUE_RETRIEVE;
        break;
    case COMMAND_STAY:
        eDialogueSubtype = DST_COMMANDDIALOGUE_STAY;
        break;
    case COMMAND_RELEASE:
        eDialogueSubtype = DST_COMMANDDIALOGUE_RELEASE;
        break;
    case COMMAND_HEAL:
        eDialogueSubtype = DST_COMMANDDIALOGUE_HEAL;
        break;
    case COMMAND_ASSIGN:
        eDialogueSubtype = DST_COMMANDDIALOGUE_ASSIGN;
        break;
    case COMMAND_ENTER:
        eDialogueSubtype = DST_COMMANDDIALOGUE_ENTER;
        break;
    }
    DAT_145aa4388->StopCurrentDialogue(false);
    if (!pCurrentProcess->ProcessGreet(this, DT_COMMANDDIALOGUE, eDialogueSubtype, pActor, 0, false, false, false, false) && pActor)
    {
        NiPointer<TESObjectREFR> spactor = pActor;
        NiPointer<TESObjectREFR> target = pCommandTarget;
        COMMAND_TYPE eCommandType = PlayerCurrentCommandType.QValue();  // Q14: the current command type, read once for both event calls, kept for the bytes (the PDB lists no such local; reading it at each call makes the target DIFFER)
        TESObjectREFR_Events::SendCommandModeGiveCommand(spactor, target, eCommandType);
        if (target.getPtr())
        {
            if (target->CheckInGameFormFlags(0x10))
            {
                pActor->pCurrentProcess->ProcessGreet(pActor, DT_FAVORS, DST_FAVOR_REFUSE, DAT_145aa4388.getPtr(), 0, false, false, true, false);
                pActor->pCurrentProcess->FUN_140e39090(false);
            }
            else if (target->CalculateWouldDoFavor(pActor) == COMMAND_REFUSAL_NONE)
            {
                pActor->InitiateFavorPackage(target.getPtr(), eCommandType);
            }
        }
        if (target.getPtr() == pActor)
        {
            TESObjectREFR_Events::SendActivate(NiPointer<TESObjectREFR>(target), NiPointer<TESObjectREFR>(pActor));
            SetAction(OBJECT_ACTION_ACTIVATE);
            SetActionRef(pActor);
        }
        if (pActor->pCurrentProcess->FUN_140e39070())
        {
            pActor->pCurrentProcess->ProcessGreet(pActor, DT_FAVORS, DST_FAVOR_AGREE, DAT_145aa4388.getPtr(), 0, false, false, true, false);
        }
    }
}
}   // namespace f4m_140eb6050

// @f4 0x140eb63a0
namespace f4m_140eb63a0 {
// src: PC_PDB_2019 0x140eb63a0 (function name, parameter)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration COMMAND_TYPE)
enum COMMAND_TYPE
{
    COMMAND_NONE = 0,
    COMMAND_CALL = 1,
    COMMAND_FOLLOW = 2,
    COMMAND_MOVE = 3,
    COMMAND_ATTACK = 4,
    COMMAND_INSPECT = 5,
    COMMAND_RETRIEVE = 6,
    COMMAND_STAY = 7,
    COMMAND_RELEASE = 8,
    COMMAND_HEAL = 9,
    COMMAND_ASSIGN = 10,
    COMMAND_RIDE = 11,
    COMMAND_ENTER = 12,
    COMMAND_COUNT = 13
};

class HandleManager;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the class template, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance: the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class, the bases up to 0xb8 in the PDB's order; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    unsigned char unknown0b8[0x110 - 0xb8];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (class template BSTOptional: the members AlignedBuffer and hasValue, IsEqualValue, SetValue, Create, QBuffer, QValue,
// QHasValue and SetValueIfDifferent with their parameters)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}

    bool IsEqualValue(const T& arValue) const;
    void SetValue(const T& arValue);
    bool SetValueIfDifferent(const T& arValue);
    T& QValue() { return *static_cast<T*>(QBuffer()); }
    const T& QValue() const { return *static_cast<const T*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type AlignedBuffer;
    bool hasValue;

private:
    void* QBuffer() { return &AlignedBuffer; }
    const void* QBuffer() const { return &AlignedBuffer; }
    void Create(const T& arValue);
};

template <class T>
bool BSTOptional<T>::IsEqualValue(const T& arValue) const { return hasValue && QValue() == arValue; }

template <class T>
void BSTOptional<T>::SetValue(const T& arValue)
{
    if (hasValue)
        QValue() = arValue;
    else
        Create(arValue);
}

template <class T>
bool BSTOptional<T>::SetValueIfDifferent(const T& arValue)
{
    bool bResult = !IsEqualValue(arValue);
    if (bResult)
        SetValue(arValue);
    return bResult;
}

template <class T>
void BSTOptional<T>::Create(const T& arValue)
{
    new (QBuffer()) T(arValue);
    hasValue = true;
}

class PlayerCommandTypeEvent;
template <class T>
struct BSTValueRequestEvent;

// src: PDB 1.10.155 (class BSTValueEventSource: base, OptionalValue and DataLock, SetValueIfDifferent, BroadcastEvent and QDataLock)
template <class TEvent>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<TEvent> >
{
public:
    bool SetValueIfDifferent(const COMMAND_TYPE& arValue)
    {
        BSAutoLock<BSSpinLock> autoLock(DataLock);
        const bool bChanged = OptionalValue.SetValueIfDifferent(arValue);
        if (bChanged)
            BroadcastEvent();
        return bChanged;
    }
    void BroadcastEvent();
    BSSpinLock& QDataLock() const { return const_cast<BSSpinLock&>(DataLock); }

    BSTOptional<COMMAND_TYPE> OptionalValue;
    BSSpinLock DataLock;
};

// src: PDB 1.10.155 (class, base, members hActorDoingPlayerCommand and PlayerCurrentCommandType)
class PlayerCharacter : public Actor
{
public:
    COMMAND_TYPE EvaluateForCommandType(Actor* apActor, TESObjectREFR* apTarget) const;
    void EvaluateAndSetCommandTypeForTarget(TESObjectREFR* apTarget);

    unsigned char unknown490[0xb1c - 0x490];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorDoingPlayerCommand;
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    unsigned char unknownb38[0xe10 - 0xb38];
};

void PlayerCharacter::EvaluateAndSetCommandTypeForTarget(TESObjectREFR* apTarget)
{
    Actor* pActor = 0;
    {
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorDoingPlayerCommand, spActor);
        pActor = spActor.getPtr();
    }
    COMMAND_TYPE eCommandType = EvaluateForCommandType(pActor, apTarget);
    PlayerCurrentCommandType.SetValueIfDifferent(eCommandType);
}
}   // namespace f4m_140eb63a0
