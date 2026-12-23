// src/f4staging/f4blk_140bd0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include <type_traits>

// @f4 0x140bd5190
namespace f4m_140bd5190 {
extern "C" bool FUN_140bd4740(void* self, uint8_t value);
extern "C" void FUN_140023740(void* self, void** out);
extern "C" void FUN_140bd4c30(void* self, void* ptr);

struct Cls_140bd5190 {
    void* unk00;
    void* unk08;
};

struct RefCounted_140bd5190 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_140bd5190(Cls_140bd5190* self, void* arg)
{
    uint8_t value = *static_cast<uint8_t*>(*reinterpret_cast<void**>(self));
    if (FUN_140bd4740(arg, value)) {
        void* result = nullptr;
        FUN_140023740(arg, &result);
        void* ptr = result;
        if (ptr != nullptr) {
            FUN_140bd4c30(self->unk08, ptr);
            RefCounted_140bd5190* rc = reinterpret_cast<RefCounted_140bd5190*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140bd5190

// @f4 0x140bd5230
namespace f4m_140bd5230 {
struct Object;
struct Arg1;
class Type2_0;
struct Local10;
struct Type4_0;

struct Object
{
	Type4_0* p0;
	unsigned __int64 u8;
};

struct Arg1
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual unsigned char V199();
};

struct Local10
{
	char pad00[0x8];
};

struct Type4_0
{
	unsigned char u0;
};

unsigned __int64 FUN_140411410(Type2_0*, void*);
unsigned char FUN_140bd48b0(unsigned __int64, unsigned int);
void FUN_140bd4c30(unsigned __int64, Type2_0*);

unsigned int FUN_140bd5230(Object* apThis, Arg1* apArg1)
{
	Local10 kLocal10;
	Type2_0* v0 = apArg1->p0;
	if (v0)
	{
	unsigned char r0 = v0->V199();
	if ((unsigned char)r0)
	{
	Type4_0* v1 = apThis->p0;
	unsigned __int64 r1 = FUN_140411410(apArg1->p0, &kLocal10);
	unsigned char r2 = FUN_140bd48b0(r1, v1->u0);
	if ((unsigned char)r2)
	{
	FUN_140bd4c30(apThis->u8, apArg1->p0);
	}
	}
	}
	return 1;
}
}   // namespace f4m_140bd5230

// @f4 0x140bd52a0
namespace f4m_140bd52a0 {
struct Entry_FUN_140bd52a0 {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
};

struct Visitor_FUN_140bd52a0 {
    uint8_t* result;
};

extern Entry_FUN_140bd52a0* DAT_145a68fa8;
extern uint32_t DAT_145a68fb8;

int FUN_140bd5330(Visitor_FUN_140bd52a0* visitor, Entry_FUN_140bd52a0* entry);

uint8_t FUN_140bd52a0()
{
    uint8_t result = 0;
    Visitor_FUN_140bd52a0 visitor;
    visitor.result = &result;
    Entry_FUN_140bd52a0* data = DAT_145a68fa8;
    uint32_t size = DAT_145a68fb8;
    Entry_FUN_140bd52a0* it = size == 0 ? 0 : data;
    Entry_FUN_140bd52a0* end = size == 0 ? 0 : data + size;
    if (it != end) {
        do {
            if (FUN_140bd5330(&visitor, it) != 1)
                break;
            ++it;
        } while (it != end);
        return result;
    }
    return 0;
}
}   // namespace f4m_140bd52a0

// @f4 0x140bd5630
namespace f4m_140bd5630 {
class ActorState
{
public:
    virtual ~ActorState();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual int GetSitSleepState() const;

    bool IsSwimming() const
    {
        return DoGetMoveModeBits(0x400);
    }

protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;
};

class Actor
{
public:
    unsigned char pad0[0x128];
    ActorState state;

    bool IsOnMount() const;
};

class BSInputEnableManager
{
public:
    bool UserEventEnabled(unsigned int auiMask) const;
    bool OtherEventEnabled(unsigned int auiMask) const;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

extern NiPointer<Actor> DAT_145aa4388;
extern BSInputEnableManager* DAT_1458d0780;

namespace VATSMenuPrivate
{
// src: PC_PDB_2019 0x140bd5630
bool CanShowMenu()
{
    return DAT_145aa4388 &&
        DAT_145aa4388->state.GetSitSleepState() == 0 &&
        !DAT_145aa4388->IsOnMount() &&
        !DAT_145aa4388->state.IsSwimming() &&
        DAT_1458d0780->UserEventEnabled(0x800) &&
        DAT_1458d0780->OtherEventEnabled(0x10);
}
}
}   // namespace f4m_140bd5630

// @f4 0x140bd56d0
namespace f4m_140bd56d0 {
// The object whose flag gates the check.
struct Node
{
    unsigned char m_pad000[0x1c];  // 0x00
    bool m_flag1c;                 // 0x1c
};

extern "C" bool FUN_140bd48b0(Node* node, bool arg);

// Writes whether the flag is set and the check passes, then reports whether the
// byte it wrote ended up clear.
int FUN_140bd56d0(bool** out, Node* node)
{
    *reinterpret_cast<char*>(*out) =
        (node->m_flag1c && FUN_140bd48b0(node, true)) ? 1 : 0;
    int result = *reinterpret_cast<char*>(*out) == 0;
    return result;
}
}   // namespace f4m_140bd56d0

// @f4 0x140bd57d0
namespace f4m_140bd57d0 {
// src: PC_PDB_2019 0x140bd57d0 (function name)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
class BSFaceGenNiNode;
class DialogueResponse;
class ExtraDataList;
class InputEvent;
class MagicCaster;
class MagicTarget;
class PlayerCamera;
class TargetEntry;
class TESActorBase;
class TESBoundObject;
class TESPackage;
class TESTopicInfo;
class TrapData;
class TrapEntry;
class OtherEventEnabledEvent;
class UserEventEnabledEvent;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct IdleInputEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum ITEM_REMOVE_REASON {};
enum RESET_3D_FLAGS {};
template <class TObject> struct BSTSmartPointerIntrusiveRefCount;
template <class TObject, template <class> class TRefCount> class BSTSmartPointer;

// src: PDB 1.10.155 (class, the nested class Stack, member; the size, 0x10)
class BGSInventoryItem
{
public:
    class Stack;

private:
    TESBoundObject* pObject;
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (class template, member, the conversion and operator->)
template <class TObject>
class NiPointer
{
public:
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }

protected:
    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template, member, GetBit)
template <class TFlagBits, class TFlagOwner>
class NiTFlags
{
public:
    bool GetBit(TFlagBits aMask) const { return (Flags & aMask) != 0; }

private:
    TFlagBits Flags;
};

// src: PDB 1.10.155 (base; the size, 0x10)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, APP_CULLED_MASK, member, GetAppCulled and GetBit; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    bool GetAppCulled() const { return GetBit(APP_CULLED_MASK); }

protected:
    static const unsigned __int64 APP_CULLED_MASK = 1;

    bool GetBit(unsigned __int64 uMask) const { return m_uFlags.GetBit(uMask); }

    unsigned char unknown028[0xe0];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    unsigned char unknown110[0x10];
};

// src: PDB 1.10.155 (base; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char unknown120[0x20];
};

extern NiPointer<NiNode> DAT_1458def90;  // ScreenSplatter::spRoot (src: PDB 1.10.155; no shared-map name)

// src: PDB 1.10.155 (class, GetCurrentRoot). Its static spRoot has no shared-map name: GetCurrentRoot reads it through its
// address (the human form's failed test is kept).
class ScreenSplatter
{
public:
    static NiNode* GetCurrentRoot() { return DAT_1458def90; }
};

// src: PDB 1.10.155 (class, the virtual functions up to GetBaseActorValue in the PDB's order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

// src: PDB 1.10.155 (class, the first eight bases, the destructor, GetBaseActorValue and the new virtual functions up to
// Is3rdPersonVisible in the PDB's order; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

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
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown060[0xb0];
};

// src: PDB 1.10.155 (class, the first base, the destructor, GetBaseActorValue; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (class, the first base, the destructor, Is3rdPersonVisible; the size, 0xE10)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
    virtual bool Is3rdPersonVisible() const;

    unsigned char unknown490[0x980];
};

extern NiPointer<PlayerCharacter> DAT_145aa4388;  // pPlayer (src: PDB 1.10.155; no shared-map name)

// src: PDB 1.10.155 (class template, the destructor, QInstance)
template <class TSingleton>
class BSTSingletonImplicit
{
public:
    static TSingleton& QInstance();

protected:
    ~BSTSingletonImplicit();
};

// src: PDB 1.10.155 (class, base, member, the destructor, QAP_RATE_MULT; the size, 0x478)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ~ActorValue();

    static const ActorValueInfo& QAP_RATE_MULT() { return *QInstance().pAP_RATE_MULT; }

private:
    unsigned char unknown000[0x2b0];
    ActorValueInfo* pAP_RATE_MULT;  // 2b0
    unsigned char unknown2b8[0x1c0];
};

// The function-local static the shared map does not name (src: PDB 1.10.155 for its name)
extern PlayerCamera* DAT_1458ceb28;  // QInstancePtr's pinstanceS, PlayerCamera's singleton

// src: PDB 1.10.155 (struct template: the singleton's static storage)
template <class TObject>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names are
// ours)
template <class TObject, class TOperations>
struct BSTSDMTraits
{
    typedef TObject ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base, the
// destructor, QInstance and QInstancePtr). QInstancePtr's function-local static pinstanceS has no shared-map name for the one
// instance this text uses: QInstancePtr returns it through its address (the human form's failed test is kept).
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    static ObjectType& QInstance() { return *QInstancePtr(); }

protected:
    ~BSTSingletonSDMBase();

private:
    // PlayerCamera's pinstanceS
    static ObjectType*& QInstancePtr() { return DAT_1458ceb28; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base, the destructor, QInstance)
template <class TObject, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TObject, TOperations<TObject> > >
{
    static TObject& QInstance() { return BSTSingletonSDMBase<BSTSDMTraits<TObject, TOperations<TObject> > >::QInstance(); }

protected:
    ~BSTSingletonSDM();
};

// src: PDB 1.10.155 (class, the destructor; the size, 0x38)
class TESCamera
{
public:
    virtual ~TESCamera();

    unsigned char unknown008[0x30];
};

// src: PDB 1.10.155 (class, PerformInputProcessing, member; the size, 0x10)
class BSInputEventReceiver
{
protected:
    virtual void PerformInputProcessing(const InputEvent*) = 0;

    unsigned int uiCurrInputTimeCount;
};

// src: PDB 1.10.155 (class, bases, members, the destructor, QWorldFOV; the size, 0x1B0)
class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSink<IdleInputEvent>, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>
{
public:
    virtual ~PlayerCamera();

    float QWorldFOV() const { return fWorldFOV; }

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;  // 64
    unsigned char unknown068[0x100];
    float fWorldFOV;  // 168
    unsigned char unknown16c[0x44];
};

namespace VATSMenuPrivate
{
    // src: PDB 1.10.155 (class, members, the constructor, Capture)
    class GameState
    {
    public:
        GameState();

        void Capture();

    private:
        float fWorldFOV;
        float fActionPointRestoreMult;
        bool bCullFirstPerson;
        bool bCullBloodSplatter;
    };
}

void VATSMenuPrivate::GameState::Capture()
{
    bCullFirstPerson = DAT_145aa4388->Is3rdPersonVisible();
    bCullBloodSplatter = ScreenSplatter::GetCurrentRoot() ? ScreenSplatter::GetCurrentRoot()->GetAppCulled() : false;
    fWorldFOV = PlayerCamera::QInstance().QWorldFOV();
    fActionPointRestoreMult = DAT_145aa4388->GetBaseActorValue(ActorValue::QAP_RATE_MULT());
}
}   // namespace f4m_140bd57d0

// @f4 0x140bd5b30
namespace f4m_140bd5b30 {
struct State_140bd5b30
{
    uint32_t flags;                 
    uint32_t unk04;                 
    union
    {
        int32_t* pointer;           
        int32_t values[2];          
    } data;
    uint32_t state;                 
};

bool FUN_141b119a0(State_140bd5b30* object, uint32_t first, uint32_t second, uint32_t third);
bool FUN_141b11a60(State_140bd5b30* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth, uint32_t sixth);

int FUN_140bd5b30(void* unused, State_140bd5b30* object)
{
    uint32_t state = object->state;
    bool accepted = true;
    if (state != 2)
    {
        uint32_t kind = object->flags & 0x7fffffff;
        if (kind < 2)
        {
            if (kind == 0)
                accepted = FUN_141b119a0(object, 2, 4, 8);
            else
                accepted = FUN_141b11a60(object, 2, state, 0, 0, 4, 8);
        }
    }
    if (accepted)
        object->state = 2;

    *((object->flags & 0x80000000) ? object->data.values : object->data.pointer) = -1;
    ((object->flags & 0x80000000) ? object->data.values : object->data.pointer)[1] = -1;
    return 1;
}
}   // namespace f4m_140bd5b30

// @f4 0x140bd5bf0
namespace f4m_140bd5bf0 {
// src: RTTI and matching handle specializations
class TESObjectREFR;
class NiAVObject;
class SpellItem;

extern const unsigned int DAT_1438cce04;
extern const unsigned int DAT_143782d30;
extern const float DAT_143782d60;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}

private:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned names for the reference count and its release operation
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class NiAVObject : public NiRefObject {};

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    operator T*() const { return pointer; }

    NiPointer& operator=(T* next)
    {
        T* previous = pointer;
        if (previous != next) {
            if (next)
                next->IncRefCount();
            pointer = next;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* pointer;
};

// src: reasoned partial declaration of the reference's 3D interface
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    NiAVObject* Get3D() const { return operations->Get3D(this); }

private:
    struct VirtualFunctions {
        std::aligned_storage<0x460, 8>::type precedingOperations;
        NiAVObject* (*Get3D)(const TESObjectREFR*);
    };

    const VirtualFunctions* operations;
};

namespace ActionPoints {
enum Action : unsigned int;
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM : unsigned int;
}

// src: reasoned partial body-part data layout
class BGSBodyPart {
public:
    BGSBodyPartDefs::LIMB_ENUM GetLimb() const
    {
        return static_cast<BGSBodyPartDefs::LIMB_ENUM>(limb);
    }

private:
    std::aligned_storage<0x110, 8>::type bodyPartDataPrefix;
    unsigned int damageData;
    unsigned char flags;
    unsigned char limb;
};

// src: PC_PDB_2019 0x140bd5bf0
struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

class VATSCommand : public BSIntrusiveRefCounted {
public:
    ActionPoints::Action eAction;
    ObjectRefHandle hTarget;
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    NiPointer<NiAVObject> spAimAtObj;
    __declspec(align(16)) std::aligned_storage<224, 8>::type hitData;
    SpellItem* pMeleeImpactEffect;
    float fActionPointCost;
    float fMinActionTime;
    float fActionExecuteDelay;
    float fFakeShotFrequency;
    float fDamageMult;
    unsigned int uiLoadedAmmoCount;
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

// src: PC_PDB_2019 0x140fdfef0
class VATS {
public:
    static void InitializeCommand(VATSCommand& command, ObjectRefHandle target, ActionPoints::Action action);
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 0x140bd5bf0
struct ActionInfo {
    NiPointer<TESObjectREFR> spTarget;
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spAimObj;
    ActionPoints::Action eAction;
    unsigned int uiNumRoundsToFire;
    unsigned int uiLoadedAmmoCount;
    float fActionPointCost;
    float fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;
};

// src: PC_PDB_2019 0x140bd5bf0
void SetVATSCommandValues(VATSCommand& arCommand, const ActionInfo& arAction)
{
    const ObjectRefHandle& target =
        arAction.spTarget ? ObjectRefHandle(static_cast<const ObjectRefHandle&>(arAction.spTarget->GetHandle()))
                          : ObjectRefHandle();
    VATS::InitializeCommand(arCommand, target, arAction.eAction);

    arCommand.bExecuteAction = true;
    arCommand.ucFireShots = static_cast<unsigned char>(arAction.uiNumRoundsToFire);
    arCommand.fFakeShotFrequency = arCommand.ucFireShots == DAT_143782d30 ? DAT_143782d60 : 0.0f;
    arCommand.fDamageMult = arAction.fDamageMult;
    arCommand.fActionPointCost = arAction.fActionPointCost;
    arCommand.uiLoadedAmmoCount = arAction.uiLoadedAmmoCount;
    arCommand.bAttackChanceHit = arAction.bAttackSuccess;

    if (arAction.bCritical) {
        arCommand.bCriticalAttack = true;
        arCommand.bNextShotCausesCritical = true;
        arCommand.bAttackChanceHit = true;
    }

    if (arAction.pPart) {
        arCommand.eLimb = arAction.pPart->GetLimb();
        arCommand.spAimAtObj = arAction.spAimObj.get();
    } else if (arAction.spTarget) {
        arCommand.spAimAtObj = arAction.spTarget->Get3D();
    }
}
}
}   // namespace f4m_140bd5bf0

// @f4 0x140bd5d20
namespace f4m_140bd5d20 {
void FUN_142110390(void*, const char*, int);

void FUN_140bd5d20(void* apArg1)
{
    FUN_142110390(apArg1, "SelectPart", 0);
    FUN_142110390(apArg1, "QueueAction", 2);
    FUN_142110390(apArg1, "StartPlayback", 3);
    FUN_142110390(apArg1, "CycleTarget", 5);
    FUN_142110390(apArg1, "ExecuteCritical", 6);
    FUN_142110390(apArg1, "CancelPlayback", 7);
    FUN_142110390(apArg1, "onCancel", 1);
    FUN_142110390(apArg1, "CycleBodyPart", 4);
}
}   // namespace f4m_140bd5d20

// @f4 0x140bd5de0
namespace f4m_140bd5de0 {
extern "C" void FUN_140bd8680(void* self, uint32_t a);
extern "C" void FUN_140bd9900(void* self);
extern "C" void FUN_140bd8890(void* self);
extern "C" void FUN_140bd9670(void* self);
extern "C" int FUN_140bdabc0(void* self, uint32_t a);
extern "C" void FUN_140bd78c0(void* self, uint32_t a);
extern "C" void FUN_140bd9740(void* self, bool a);
extern "C" void FUN_140bd9800(void* self);
extern "C" void FUN_140fe20e0(void* self, bool a, uint32_t b, uint32_t c);
extern "C" float DAT_1436db8d0;
extern "C" float DAT_1436db8e8;
extern "C" float DAT_1458df584;
extern "C" float DAT_1458df588;
extern "C" void* DAT_1458e2a30;

struct Cls_140bd5de0 {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Arg_140bd5de0 {
    uint8_t unk00[0x20];
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
    int32_t unk30;
};

struct Node_140bd5de0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[4];
    uint32_t unk10;
};

extern "C" void FUN_140bd5de0(Cls_140bd5de0* self, Arg_140bd5de0* arg)
{
    switch (arg->unk30) {
    case 0:
        if (arg->unk28 == 1) {
            Node_140bd5de0* node = static_cast<Node_140bd5de0*>(arg->unk20);
            if ((node->unk08 & 0x8fU) == 4U) {
                FUN_140bd8680(self->unk10, node->unk10);
            }
        }
        break;
    case 1:
        FUN_140bd9900(self->unk10);
        break;
    case 2:
        FUN_140bd8890(self->unk10);
        break;
    case 3:
        FUN_140bd9670(self->unk10);
        break;
    case 4: {
        void* p = self->unk10;
        int r = FUN_140bdabc0(p, 0);
        if (r != -1) {
            FUN_140bd8680(p, static_cast<uint32_t>(r));
            FUN_140bd78c0(p, 3);
            DAT_1458df584 = DAT_1436db8d0;
            DAT_1458df588 = DAT_1436db8e8;
        }
        break;
    }
    case 5:
        FUN_140bd9740(self->unk10, true);
        break;
    case 6:
        FUN_140bd9800(self->unk10);
        break;
    case 7: {
        void* p = self->unk10;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x1238) == 5U) {
            FUN_140fe20e0(DAT_1458e2a30, true, 0, 0);
        }
        break;
    }
    default:
        break;
    }
}
}   // namespace f4m_140bd5de0
