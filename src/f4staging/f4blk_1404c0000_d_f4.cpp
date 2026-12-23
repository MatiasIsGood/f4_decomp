// src/f4staging/f4blk_1404c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1404cddf0
namespace f4m_1404cddf0 {
class HandleManager;
class TESObjectCELL;
class Actor;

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

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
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

// src: PC_PDB_2019 (NiBound: a centre and a radius)
class NiBound
{
public:
    NiPoint3 m_kCenter;         // 00
    float m_fRadius;            // 0c
};

// src: RTTI (NiAVObject; only the world bound at b0 is used here)
// src: modding-community layout (the world bound at b0, after the local and world transforms)
class NiAVObject
{
public:
    virtual ~NiAVObject();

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
    NiBound kWorldBound;                    // b0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (slots 01 to 112 of the primary virtual table other than Get3D are not used here;
// each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d(); virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90();
    virtual void Virtual91(); virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94();
    virtual void Virtual95(); virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98();
    virtual void Virtual99(); virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c();
    virtual void Virtual9d(); virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual void Virtuala1(); virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4();
    virtual void Virtuala5(); virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8();
    virtual void Virtuala9(); virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac();
    virtual void Virtualad(); virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0();
    virtual void Virtualb1(); virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4();
    virtual void Virtualb5(); virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8();
    virtual void Virtualb9(); virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc();
    virtual void Virtualbd(); virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0();
    virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4();
    virtual void Virtualc5(); virtual void Virtualc6(); virtual void Virtualc7(); virtual void Virtualc8();
    virtual void Virtualc9(); virtual void Virtualca(); virtual void Virtualcb(); virtual void Virtualcc();
    virtual void Virtualcd(); virtual void Virtualce(); virtual void Virtualcf(); virtual void Virtuald0();
    virtual void Virtuald1(); virtual void Virtuald2(); virtual void Virtuald3(); virtual void Virtuald4();
    virtual void Virtuald5(); virtual void Virtuald6(); virtual void Virtuald7(); virtual void Virtuald8();
    virtual void Virtuald9(); virtual void Virtualda(); virtual void Virtualdb(); virtual void Virtualdc();
    virtual void Virtualdd(); virtual void Virtualde(); virtual void Virtualdf(); virtual void Virtuale0();
    virtual void Virtuale1(); virtual void Virtuale2(); virtual void Virtuale3(); virtual void Virtuale4();
    virtual void Virtuale5(); virtual void Virtuale6(); virtual void Virtuale7(); virtual void Virtuale8();
    virtual void Virtuale9(); virtual void Virtualea(); virtual void Virtualeb(); virtual void Virtualec();
    virtual void Virtualed(); virtual void Virtualee(); virtual void Virtualef(); virtual void Virtualf0();
    virtual void Virtualf1(); virtual void Virtualf2(); virtual void Virtualf3(); virtual void Virtualf4();
    virtual void Virtualf5(); virtual void Virtualf6(); virtual void Virtualf7(); virtual void Virtualf8();
    virtual void Virtualf9(); virtual void Virtualfa(); virtual void Virtualfb(); virtual void Virtualfc();
    virtual void Virtualfd(); virtual void Virtualfe(); virtual void Virtualff(); virtual void Virtual100();
    virtual void Virtual101(); virtual void Virtual102(); virtual void Virtual103(); virtual void Virtual104();
    virtual void Virtual105(); virtual void Virtual106(); virtual void Virtual107(); virtual void Virtual108();
    virtual void Virtual109(); virtual void Virtual10a(); virtual void Virtual10b(); virtual void Virtual10c();
    virtual void Virtual10d(); virtual void Virtual10e(); virtual void Virtual10f(); virtual void Virtual110();
    virtual void Virtual111(); virtual void Virtual112();

    // src: reasoned name (the reference as an actor, or null when it is no actor)
    Actor* AsActor();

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
};

// src: PC_PDB_2019 (ACTOR_LOS_LOCATION)
enum ACTOR_LOS_LOCATION
{
};

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    // src: reasoned name (the priority a condition check asks with)
    DETECTION_PRIORITY_3 = 3
};

// src: PC_PDB_2019 (Actor, a TESObjectREFR; form type 41)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dab330 (slot 113)
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    // src: PC_PDB_2019 0x140daa520
    ACTOR_LOS_LOCATION RequestLOSLocation(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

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
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            static_cast<BSHandleRefObject*>(this->m_pObject)->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSBodyPartDefs::LIMB_ENUM)
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        // src: reasoned name (no limb)
        LIMB_NONE = -1
    };
}

// src: PC_PDB_2019 (VATSCommand: the handle of the targeted reference at 08, the targeted limb at 0c)
class VATSCommand
{
public:
    uint32_t uiRefCount;                      // 00  BSIntrusiveRefCounted
    uint32_t eAction;                         // 04  ActionPoints::Action
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    BGSBodyPartDefs::LIMB_ENUM eLimb;         // 0c
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<VATSCommand>)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    // src: PC_PDB_2019 0x1402bfcd0
    static void Release(T* apPtr);
};

// src: PC_PDB_2019 (BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;   // 00

private:
    BSTSmartPointer(const BSTSmartPointer&);
    BSTSmartPointer& operator=(const BSTSmartPointer&);
};

// src: PC_PDB_2019 (VATS)
class VATS
{
public:
    // src: PC_PDB_2019 0x140fe2340
    bool GetConditionFunctionAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand);
};

// src: PC_PDB_2019 (VATS::pinstanceS)
extern VATS* DAT_1458e2a30;

// src: PC_PDB_2019 (PlayerCharacter::pinstanceS, an Actor)
extern Actor* DAT_145aa4388;

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    // src: PC_PDB_2019 0x141262e90
    void PrintLine(const char* apFormat, ...);
};

// src: PC_PDB_2019 (ConsoleLog::pinstanceS)
extern ConsoleLog* DAT_1458e0ae0;

// src: reasoned name (the thread's switch for printing the results of condition functions to the console)
extern __declspec(thread) bool DAT_146a8c830;

// src: PC_PDB_2019 (ConditionCheckParams; 0x68 bytes, only the first member is declared, none is used here)
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;  // 00
};

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool GetVATSTargetHeightConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
        float& afReturnValue);
};

// Condition function: the height of the reference the current VATS action targets, relative to the player.
// src: PC_PDB_2019 0x1404cddf0
bool Script::GetVATSTargetHeightConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
    float& afReturnValue)
{
    afReturnValue = 0.0f;

    // Only while VATS has a command for condition functions.
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand;
    if (DAT_1458e2a30->GetConditionFunctionAction(spcommand)) {
        // Look the targeted reference up by its handle.
        // Q14: the looked-up pointer is held in a plain NiPointer and taken over by the owning holder only after the
        // limb is read; with the owning holder built straight from the lookup the pointer is loaded before the
        // command, and the code differs from the game's.
        NiPointer<TESObjectREFR> spref(LookupRefByHandle(spcommand.pPtr->hTarget));
        BGSBodyPartDefs::LIMB_ENUM eLimb = spcommand.pPtr->eLimb;
        BSScopedHandleRef<TESObjectREFR> sptarget(spref);
        if (sptarget) {
            // The height is measured against the player's position.
            NiAVObject* p3D = sptarget->Get3D();
            float fHeight;
            // The line-of-sight point is used only for an actor with a targeted limb.
            Actor* pActor = 0;
            if (eLimb != BGSBodyPartDefs::LIMB_NONE && sptarget->AsActor())
                pActor = sptarget->AsActor();
            if (pActor) {
                // A limb is targeted: take the height of the line-of-sight point the player has on the actor.
                ACTOR_LOS_LOCATION eLocation = DAT_145aa4388->RequestLOSLocation(pActor, DETECTION_PRIORITY_3);
                fHeight = pActor->CalculateLOSLocation(eLocation).z;
            } else if (p3D) {
                // Otherwise the centre of the bound of its 3D, or its position when it has no 3D.
                fHeight = p3D->kWorldBound.m_kCenter.z;
            } else {
                fHeight = sptarget->location.z;
            }
            afReturnValue = fHeight - DAT_145aa4388->location.z;
        }
    }
    // Print the result to the console when condition results are being shown on this thread.
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("VATS Target Height >> %0.2f", afReturnValue);
    return true;
}
}   // namespace f4m_1404cddf0
