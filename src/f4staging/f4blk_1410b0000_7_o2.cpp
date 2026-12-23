// src/f4staging/f4blk_1410b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1410b72a0
namespace f4m_1410b72a0 {
void FUN_1410b72c0(unsigned __int64, unsigned __int64);

void FUN_1410b72a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_1410b72c0(auiArg0, auiArg1 + 0xd0);
}
}   // namespace f4m_1410b72a0

// @f4 0x1410b72c0
namespace f4m_1410b72c0 {
struct FORM;
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
struct BGSBehaviorRootData;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class NiNode;
class DialogueResponse;
class ActorCause;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSEquipIndex;
class TESBoundObject;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TESModel;
class BipedAnim;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
class NiAVObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BGSObjectInstanceT;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                                                // +00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;                   // +08
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;        // +20
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;      // +38
    unsigned char cNotifying;                                                        // +50
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void MoveHavok(bool forceRec);
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {};

class CombatUtilities
{
public:
    static bool IsActorMovingAway(Actor* apActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b72c0
bool CombatUtilities::IsActorMovingAway(Actor* apActor, const NiPoint3& arLocation)
{
    using namespace DirectX;
    bool movingAway = false;
    if (apActor)
    {
        NiPoint3A velocity;
        apActor->GetLinearVelocity(velocity);
        float speedSquared = velocity.x * velocity.x;
        speedSquared += velocity.y * velocity.y;
        if (speedSquared > 0.0001f * 0.0001f)
        {
            NiPoint3A locationVec;
            locationVec.x = arLocation.x - apActor->data.Location.x;
            locationVec.y = arLocation.y - apActor->data.Location.y;
            locationVec.z = 0.0f;
            velocity.z = 0.0f;
            const float dot = XMVectorGetX(XMVector3Dot(locationVec, velocity));
            if (!(dot >= 0.0f))
                movingAway = true;
        }
    }
    return movingAway;
}
}   // namespace f4m_1410b72c0

// @f4 0x1410b73a0
namespace f4m_1410b73a0 {
void FUN_1410b73c0(unsigned __int64, unsigned __int64);

void FUN_1410b73a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_1410b73c0(auiArg0, auiArg1 + 0xd0);
}
}   // namespace f4m_1410b73a0

// @f4 0x1410b73c0
namespace f4m_1410b73c0 {
// src: modding community (NiPoint3A: 16-byte aligned point, SSE operations)
struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float Dot(const NiPoint3A& arPt) const
    {
        __m128 kProduct = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x));
        __m128 kShuffled = _mm_shuffle_ps(kProduct, kProduct, 0x99);
        kProduct = _mm_add_ss(kProduct, kShuffled);
        kShuffled = _mm_shuffle_ps(kShuffled, kShuffled, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(kProduct, kShuffled));
    }

    float x, y, z, w;
};

// The squared horizontal speed below which an actor counts as standing still.
extern const float DAT_142d65ba0;

// src: PC_PDB_2019 (Actor; only the parts used here)
class Actor
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void GetLinearVelocity(NiPoint3A& arVelocity);   // slot 172, reasoned name

    char unk08[0xd0 - 0x08];
    NiPoint3 kLocation;   // d0 (TESObjectREFR data.location)
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static bool IsActorMovingToward(Actor* apActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b73c0
bool CombatUtilities::IsActorMovingToward(Actor* apActor, const NiPoint3& arLocation)
{
    bool bResult = false;
    if (apActor) {
        NiPoint3A velocity;
        apActor->GetLinearVelocity(velocity);
        if (velocity.y * velocity.y + velocity.x * velocity.x > DAT_142d65ba0) {
            NiPoint3A locationVec(arLocation.x - apActor->kLocation.x, arLocation.y - apActor->kLocation.y, 0.0f);
            velocity.z = 0.0f;
            if (velocity.Dot(locationVec) > 0.0f)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1410b73c0

// @f4 0x1410b74a0
namespace f4m_1410b74a0 {
struct Obj134 {
    char pad0000[0x134];
    uint32_t flags134;
};

bool FUN_140d89f00(Obj134* self);
bool FUN_140d89ba0(Obj134* self);
extern Obj134* DAT_1459d6fd0;

bool FUN_1410b74a0(Obj134* self)
{
    uint8_t b = (uint8_t)(self->flags134 >> 9);
    if (!(b & 1) || (self != DAT_1459d6fd0 && !FUN_140d89f00(self))) {
        if (!(self->flags134 & 0xc0)) { if (FUN_140d89ba0(self)) return false; }
    }
    return true;
}
}   // namespace f4m_1410b74a0

// @f4 0x1410b7500
namespace f4m_1410b7500 {
struct FORM;
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
struct BGSBehaviorRootData;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class NiNode;
class DialogueResponse;
class ActorCause;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSEquipIndex;
class TESBoundObject;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TESModel;
class BipedAnim;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
class NiAVObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BGSObjectInstanceT;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                                                // +00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;                   // +08
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;        // +20
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;      // +38
    unsigned char cNotifying;                                                        // +50
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void UnknownVirtual558();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

extern const DirectX::XMVECTORI32 DAT_142c4a520; // DirectX::g_XMInfinity

class CombatUtilities
{
public:
    static float CalculateRelativeVelocity(TESObjectREFR* apRef, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b7500
float CombatUtilities::CalculateRelativeVelocity(TESObjectREFR* apRef, const NiPoint3& arLocation)
{
    using namespace DirectX;
    float relativeVelocity = 0.0f;
    if (apRef)
    {
        NiPoint3A velocity;
        apRef->GetLinearVelocity(velocity);
        float speedSquared = velocity.x * velocity.x;
        speedSquared += velocity.y * velocity.y;
        if (speedSquared > 0.0001f * 0.0001f)
        {
            NiPoint3A locationVec;
            locationVec.x = arLocation.x - apRef->data.Location.x;
            locationVec.y = arLocation.y - apRef->data.Location.y;
            velocity.z = 0.0f;
            locationVec.z = 0.0f;
            const XMVECTOR dot = XMVector3Dot(velocity, locationVec);
            const XMVECTOR length = XMVector3Length(locationVec);
            const XMVECTOR divisor = XMVectorAndInt(length, XMVectorNotEqual(DAT_142c4a520, length));
            relativeVelocity = XMVectorGetX(dot) / XMVectorGetX(divisor);
        }
    }
    return relativeVelocity;
}
}   // namespace f4m_1410b7500

// @f4 0x1410b7830
namespace f4m_1410b7830 {
extern "C" float FUN_142936c80(float x);
extern "C" float FUN_142936c7a(float x);

struct Vec3_1410b7830 {
    float x;
    float y;
    float z;
};

extern "C" Vec3_1410b7830* FUN_1410b7830(float angle, Vec3_1410b7830* out)
{
    float s = FUN_142936c80(angle);
    out->x = s;
    float c = FUN_142936c7a(angle);
    out->z = 0.0f;
    out->y = c;
    return out;
}
}   // namespace f4m_1410b7830

// @f4 0x1410b7880
namespace f4m_1410b7880 {
// Stand-in (Q5 flagged until include/ has the class).
class Obj1410b7880 {
public:
    uint32_t f0;        // +0x00
    float f4;           // +0x04
    float f8;           // +0x08
};

extern void FUN_141c94530(Obj1410b7880*, float, int);

Obj1410b7880* FUN_1410b7880(float a, float b, Obj1410b7880* obj)
{
    obj->f4 = 1.0f;
    obj->f8 = 0.0f;
    obj->f0 = 0;
    FUN_141c94530(obj, -b, 0);
    FUN_141c94530(obj, -a, 2);
    return obj;
}
}   // namespace f4m_1410b7880

// @f4 0x1410b78e0
namespace f4m_1410b78e0 {
extern unsigned char DAT_142c49190[];

struct Point
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

void FUN_141c94530(Point*, float, unsigned int);
void FUN_140ca67a0(const Point*, Point*);

Point* FUN_1410b78e0(float a0, float a1, const Point* actorRotation, Point* headingVector)
{
    headingVector->x = 0.0f;
    headingVector->y = 1.0f;
    headingVector->z = 0.0f;
    FUN_141c94530(headingVector, -a1, 0);
    FUN_141c94530(headingVector, -a0, 2);
    FUN_140ca67a0(actorRotation, headingVector);
    return headingVector;
}
}   // namespace f4m_1410b78e0

// @f4 0x1410b7960
namespace f4m_1410b7960 {
// Zone object reached from a reference; only its flags byte at +0x32 is read here.
struct Zone
{
    bool HasFlagBit2() const { return (static_cast<uint32_t>(*(reinterpret_cast<const int8_t*>(this) + 0x32)) >> 2) & 1; }
};

extern Zone* DAT_1459d6470;  // shared default zone used in place of a missing one

static inline Zone* OrDefault(Zone* zone)
{
    return zone == 0 ? DAT_1459d6470 : zone;
}

struct Reference
{
    Zone* FUN_14047f500();
    Zone* FUN_14047f420();
    bool FUN_1410b7960(Zone* zone);
};

// True when either zone of this reference is the given zone (missing ones count as the default) or has flag bit 2 set.
bool Reference::FUN_1410b7960(Zone* zone)
{
    bool result = false;
    Zone* current = OrDefault(FUN_14047f500());
    if (current == OrDefault(zone) || current->HasFlagBit2())
        result = true;
    else
    {
        Zone* other = OrDefault(FUN_14047f420());
        if (other == OrDefault(zone) || other->HasFlagBit2())
            result = true;
    }
    return result;
}
}   // namespace f4m_1410b7960

// @f4 0x1410b7eb0
namespace f4m_1410b7eb0 {
struct FUN_1410b7eb0_Pair
{
    float first;
    float second;
};

void FUN_1410b7a30(void* a, void* b, FUN_1410b7eb0_Pair* result, void* c);

// Reasoned: the second value of the computed pair.
float FUN_1410b7eb0(void* a, void* b, void* c)
{
    FUN_1410b7eb0_Pair result = { 0.0f, 0.0f };
    FUN_1410b7a30(a, b, &result, c);
    return result.second;
}
}   // namespace f4m_1410b7eb0
