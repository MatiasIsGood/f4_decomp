// src/f4staging/f4blk_140eb0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x140eb1280
namespace f4m_140eb1280 {
struct RefCounted_140eb1280 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_140eb1280 {
    uint8_t unk00[0xc28];
    RefCounted_140eb1280* ptr0c28;
    RefCounted_140eb1280* ptr0c30;
};

extern "C" void FUN_140eb1280(Cls_140eb1280* self, RefCounted_140eb1280* value, bool flag)
{
    RefCounted_140eb1280* old;
    if (flag) {
        old = self->ptr0c28;
        if (old == value) {
            return;
        }
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->ptr0c28 = value;
    } else {
        old = self->ptr0c30;
        if (old == value) {
            return;
        }
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->ptr0c30 = value;
    }
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(RefCounted_140eb1280*)>(vtbl[1])(old);
        }
    }
}
}   // namespace f4m_140eb1280

// @f4 0x140eb12e0
namespace f4m_140eb12e0 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class NiLight : public NiRefObject
{
};

class BSLight : public NiRefObject
{
};

class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);
    void AddLight(BSLight* apLight);
    BSLight* AddLight(NiLight* apLight, bool abStatic);
};

extern ShadowSceneNode* DAT_146721b70;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        T* operator->() const { return pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

struct Block64
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
    uint64_t q6;
    uint64_t q7;
};

struct Block256
{
    Block64 b0;
    Block64 b1;
    Block64 b2;
    Block64 b3;
};

struct ActorBaseLayout
{
    Block256 b000;
    Block256 b100;
    Block256 b200;
    Block256 b300;
    Block64 b400;
    Block64 b440;
    uint64_t q480;
    uint64_t q488;
};

class Actor
{
public:
    ActorBaseLayout kActorData;
};

extern "C" void FUN_140e144b0(Actor* apActor, ShadowSceneNode* apSceneNode);

struct PlayerPreLightsFields
{
    Block256 b490;
    Block256 b590;
    Block256 b690;
    uint64_t q790;
    uint64_t q798;
    uint64_t q7A0;
    uint64_t q7A8;
};

struct PlayerPostLightsFields
{
    Block256 b7C8;
    Block256 b8C8;
    Block256 b9C8;
    Block256 bAC8;
    Block64 bBC8;
    uint64_t qC08;
    uint64_t qC10;
    uint64_t qC18;
    uint64_t qC20;
};

class PlayerCharacter : public Actor
{
public:
    void ReAddLights();

    PlayerPreLightsFields kPreLights;
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> PlayerLights;
    PlayerPostLightsFields kPostLights;
    NiPointer<BSLight> sp1stPersonLight;
    NiPointer<BSLight> sp3rdPersonLight;
    NiPointer<BSLight> spPipboyLight;
    NiPointer<NiLight> spNiPipboyLight;
};

// src: PC_PDB_2019 0x140eb12e0
void PlayerCharacter::ReAddLights()
{
    ShadowSceneNode* pShadowSceneNode = DAT_146721b70;
    if (!pShadowSceneNode)
        return;

    if (spPipboyLight && spNiPipboyLight && !pShadowSceneNode->GetLight(spNiPipboyLight))
        pShadowSceneNode->AddLight(spPipboyLight);

    if (sp1stPersonLight)
        pShadowSceneNode->AddLight(sp1stPersonLight);

    if (sp3rdPersonLight)
        pShadowSceneNode->AddLight(sp3rdPersonLight);

    for (BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::iterator it = PlayerLights.begin(), itEnd = PlayerLights.end(); it != itEnd; ++it)
    {
        if (!pShadowSceneNode->GetLight(it->first))
            pShadowSceneNode->AddLight(it->first, false);
    }

    FUN_140e144b0(this, pShadowSceneNode);
}
}   // namespace f4m_140eb12e0

// @f4 0x140eb1560
namespace f4m_140eb1560 {
enum DEFAULT_OBJECT {
    kActionLeftAttack = 0x21,
    kActionRightAttack = 0x25,
    kActionRightRelease = 0x27,
    kActionLeftPowerAttack = 0x3a,
    kActionRightPowerAttack = 0x3b,
    kActionDualPowerAttack = 0x3c,
    kActionReload = 0x6c,
    kActionFireSingle = 0x71,
    kActionFireCharge = 0x72,
    kActionFireAuto = 0x74
};
enum PLAYER_ACTION {};
enum ATTACK_STATE_ENUM {};
class BGSEquipIndex {
public:
    unsigned uiIndex;
    BGSEquipIndex(unsigned index) : uiIndex(index) {}
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};
class TESObjectWEAP {
public:
    char baseData[0x198];
    struct Data {
        char instanceData[0x137];
        signed char eType;
    } WeaponData;
    bool IsMelee() const { return unsigned(WeaponData.eType + 1) <= 7; }
    bool IsGun() const { return WeaponData.eType >= 7 && WeaponData.eType <= 9; }
};
template<class T> class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    void Release() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
};
class AIProcess;
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
    struct VTable {
        void* precedingMethods[254];
        bool (*IsInCombat)(const Actor*);
    };
    const VTable* methods;
    char actorData[0x300 - 8];
    AIProcess* pCurrentProcess;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex index) const;
};
class TESActionData {
public:
    char actionData[0x10];
    TESObjectREFR* spTargetRef;
    char animationData[0x18];
    BSFixedString TargetAnimEvent;
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xce4 - 0x308];
    DEFAULT_OBJECT aeAnimationObjectAction;
    void AddPlayerAction(PLAYER_ACTION action, TESObjectREFR* object);
    void OnPlayerAction(DEFAULT_OBJECT aeAction, TESActionData* apActionData);
};
class CombatDialogueManager {
public:
    bool StartDialogue(Actor*, TESObjectREFR*, int, int, bool, float) const;
};
class VATS {
public:
    void ProcessAttack(bool, TESObjectREFR*);
};
class AIProcess {
public:
    void SetupFireSounds(const Actor&, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex) const;
};
namespace WeaponAttack { struct Event { TESObjectWEAP* weapon; }; }
template<class T> class BSTEventSource {
public:
    void Notify(const T&);
};
extern BSTEventSource<WeaponAttack::Event>& FUN_140ec3a00();
extern unsigned FUN_141b42170(const BSFixedString*);
extern const float DAT_142c4b1f0;
extern const BGSEquipIndex DAT_1458e2998;
extern CombatDialogueManager* DAT_145a5c978;
extern VATS* DAT_1458e2a30;

// src: PC_PDB_2019 0x140eb1560
void PlayerCharacter::OnPlayerAction(DEFAULT_OBJECT aeAction, TESActionData* apActionData) {
    bool secondary = aeAction == kActionLeftAttack || aeAction == kActionLeftPowerAttack;
    BGSEquipIndex index(static_cast<unsigned char>(secondary));
    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(index);
    int type = weapon.object ? weapon.object->WeaponData.eType : 0;
    switch (aeAction) {
    case kActionLeftPowerAttack:
    case kActionRightPowerAttack:
    case kActionDualPowerAttack:
        if (GetAttackState(DAT_1458e2998) == 6)
            DAT_145a5c978->StartDialogue(this, 0, 3, 27, false, DAT_142c4b1f0);
    case kActionLeftAttack:
    case kActionRightAttack:
        if (GetAttackState(DAT_1458e2998) >= 1 && GetAttackState(DAT_1458e2998) <= 2 &&
            ((weapon.object && weapon.object->IsMelee()) || (type == 0 && aeAction == kActionRightAttack))) {
            TESObjectREFR* target = apActionData->spTargetRef;
            VATS* vats = DAT_1458e2a30;
            vats->ProcessAttack(FUN_141b42170(&apActionData->TargetAnimEvent) != 0, target);
        }
        break;
    case kActionRightRelease:
        if (weapon.object && weapon.object->IsGun()) {
            if (!methods->IsInCombat(this))
                AddPlayerAction(static_cast<PLAYER_ACTION>(3), 0);
            TESObjectREFR* target = apActionData->spTargetRef;
            VATS* vats = DAT_1458e2a30;
            vats->ProcessAttack(FUN_141b42170(&apActionData->TargetAnimEvent) != 0, target);
            WeaponAttack::Event event = {weapon.object};
            FUN_140ec3a00().Notify(event);
        }
        break;
    case kActionFireSingle:
    case kActionFireCharge:
    case kActionFireAuto:
        if (weapon.object) {
            DAT_1458e2a30->ProcessAttack(false, 0);
            WeaponAttack::Event event = {weapon.object};
            FUN_140ec3a00().Notify(event);
        }
        break;
    case kActionReload:
        if (weapon.object)
            pCurrentProcess->SetupFireSounds(*this, weapon, DAT_1458e2998);
        break;
    }
    aeAnimationObjectAction = aeAction;
    weapon.Release();
}
}   // namespace f4m_140eb1560

// @f4 0x140eb1840
namespace f4m_140eb1840 {
class BSReadWriteLock {
public:
    void FUN_141b109b0();
    void UnlockWrite();
    uint64_t data;
};

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        lock->FUN_141b109b0();
    }
    void Release() {
        if (lock) {
            lock->UnlockWrite();
        }
    }
    BSReadWriteLock* lock;
};

class ExtraDataList {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    BSReadWriteLock lock;
};

class BSExtraData;
BSExtraData* GetFollowerExtraData(const ExtraDataList* list);

struct TESObjectREFR {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    ExtraDataList* extraList;
};

extern TESObjectREFR* DAT_145aa4388;

struct FollowerList;
struct CountContext {
    void* owner;
    uint32_t* count;
};
void FUN_140eca550(FollowerList* list, CountContext& context, bool flag);

struct FollowerCounter {
    uint32_t FUN_140eb1840();
};

// Counts the player's followers matching this counter.
uint32_t FollowerCounter::FUN_140eb1840() {
    uint32_t count = 0;
    AutoWriteLock locker(&DAT_145aa4388->extraList->lock);
    ExtraDataList* list = DAT_145aa4388->extraList;
    BSExtraData* extra = GetFollowerExtraData(list);
    if (extra) {
        CountContext context;
        context.owner = this;
        context.count = &count;
        FUN_140eca550(reinterpret_cast<FollowerList*>(reinterpret_cast<uint8_t*>(extra) + 0x18), context, true);
    }
    uint32_t result = count;
    locker.Release();
    return result;
}
}   // namespace f4m_140eb1840

// @f4 0x140eb19a0
namespace f4m_140eb19a0 {
extern "C" void FUN_140eb19a0(void* rcx, uint8_t r8)
{
    uint8_t* target = (uint8_t*)((uint8_t*)rcx + 0xdfe);

    if ((r8 & 1) != 0)
    {
        *target &= 0xbf;
    }

    if ((r8 & 2) != 0)
    {
        *target &= 0x7f;
    }
}
}   // namespace f4m_140eb19a0

// @f4 0x140eb19c0
namespace f4m_140eb19c0 {
struct Tag {};

struct Object_140eb19c0
{
    uint8_t unk000[0xdfe];  
    uint8_t flags;          
};

int FUN_140e11740(Object_140eb19c0* object);
void* FUN_14007ba90(uint32_t kind);
void FUN_140ae1e90(void* ptr, uint32_t mode, uint8_t flagA, uint8_t flagB);
void FUN_1412b5640(uint32_t value);

void FUN_140eb19c0(Object_140eb19c0* object, Tag)
{
    uint8_t flags;
    if (!FUN_140e11740(object))
    {
        flags = object->flags;
        if ((flags & 0x40) != 0)
            return;
        flags |= 0x40;
    }
    else
    {
        flags = object->flags;
        if ((flags & 0x80) != 0)
            return;
        flags |= 0x80;
    }
    object->flags = flags;
    void* result = FUN_14007ba90(5);
    FUN_140ae1e90(result, 0, 1, 1);
    FUN_1412b5640(0x12c);
}
}   // namespace f4m_140eb19c0

// @f4 0x140eb1c10
namespace f4m_140eb1c10 {
class TESObjectDOOR
{
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

struct RandomDoorSpaceNode
{
    RandomDoorSpaceNode* next;
    uint32_t key;
    uint8_t value;
};

class NiTMapBase
{
public:
    virtual void slot0();
    virtual uint32_t getBucket(uint32_t key) const;
    virtual bool compare(uint32_t key, uint32_t nodeKey) const;
    uint64_t unk08;
    RandomDoorSpaceNode** buckets;
};

class PlayerCharacter
{
    uint8_t pad00[0x890];
public:
    NiTMapBase RandomDoorSpaceMap;
    unsigned char GetLastSpaceForDoor(TESObjectDOOR* apDoor);
};

// src: PC_PDB_2019 0x140eb1c10
unsigned char PlayerCharacter::GetLastSpaceForDoor(TESObjectDOOR* apDoor)
{
    unsigned char result = 0xff;

    if (apDoor != nullptr)
    {
        uint32_t key = apDoor->formID;
        NiTMapBase* map = &this->RandomDoorSpaceMap;
        uint32_t bucket = map->getBucket(key);
        RandomDoorSpaceNode* node = map->buckets[bucket];

        while (node != nullptr)
        {
            if (map->compare(key, node->key))
            {
                result = node->value;
                break;
            }
            node = node->next;
        }
    }
    return result;
}
}   // namespace f4m_140eb1c10

// @f4 0x140eb1cb0
namespace f4m_140eb1cb0 {
extern "C" {
    extern void FUN_140ef4f40(void* rcx, uint32_t rdx);
}

struct FUN_140eb1cb0_Param
{
    uint8_t unk00[0x14];
    uint32_t val;
};

extern "C" void FUN_140eb1cb0(void* rcx, FUN_140eb1cb0_Param* rdx)
{
    if (rdx != nullptr)
    {
        uint32_t val = rdx->val;
        void* adjusted_rcx = (uint8_t*)rcx + 0x890;
        FUN_140ef4f40(adjusted_rcx, val);
    }
}
}   // namespace f4m_140eb1cb0

// @f4 0x140eb1d50
namespace f4m_140eb1d50 {
extern float DAT_143719450;
extern float DAT_145ac7a08;

struct Owner {
    uint8_t pad0[0xa18];
    uint32_t value;
};

void FUN_140eb1d50(Owner* obj)
{
    float sum = DAT_145ac7a08 + DAT_143719450;
    obj->value = *(uint32_t*)&sum;
}
}   // namespace f4m_140eb1d50

// @f4 0x140eb1d80
namespace f4m_140eb1d80 {
extern "C" {
    extern float DAT_145ac7a08;
}

struct Target_140eb1d80 {
    uint8_t unk00[0xa1c];
    float value;
};

extern "C" bool FUN_140eb1d80(Target_140eb1d80* self)
{
    float val = self->value;
    float sub = DAT_145ac7a08;
    val -= sub;
    if (val > 0.0f)
    {
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace f4m_140eb1d80

// @f4 0x140eb1da0
namespace f4m_140eb1da0 {
extern float DAT_14371b708; // the delay
extern float DAT_145ac7a08; // the running game time, in seconds

// Reasoned: schedules the next update (0xa1c) one delay from now.
struct FUN_140eb1da0_Object
{
    void FUN_140eb1da0();

    uint8_t unk000[0xa1c];
    float   nextTime; // 0xa1c
};

void FUN_140eb1da0_Object::FUN_140eb1da0()
{
    nextTime = DAT_145ac7a08 + DAT_14371b708;
}
}   // namespace f4m_140eb1da0

// @f4 0x140eb1dc0
namespace f4m_140eb1dc0 {
extern "C" void* FUN_140dadbf0(void* self);
extern "C" void FUN_140f28c40(void* self);
extern "C" void FUN_140d72540(void* self);
extern "C" void FUN_1403f7650();
extern "C" void FUN_140f28ce0(void* self);
extern "C" void* DAT_1459da218;

struct Cls_140eb1dc0 {
    uint8_t unk00[0xdfe];
    uint8_t flags_dfe;
};

extern "C" void FUN_140eb1dc0(Cls_140eb1dc0* self, uint8_t enable)
{
    if (enable) {
        void* p = FUN_140dadbf0(self);
        FUN_140f28c40(*reinterpret_cast<void**>(p));
        FUN_140d72540(self);
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(DAT_1459da218) + 0x88) = 0;
    } else {
        FUN_1403f7650();
        void* p = FUN_140dadbf0(self);
        FUN_140f28ce0(*reinterpret_cast<void**>(p));
    }
    self->flags_dfe &= 0xfd;
    self->flags_dfe |= static_cast<uint8_t>((enable & 1) * 2);
}
}   // namespace f4m_140eb1dc0

// @f4 0x140eb1f00
namespace f4m_140eb1f00 {
class NiAVObject;

struct RefCount_140eb1f00
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);

    char pad[0x20];
    RefCount_140eb1f00 handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* p) throw() : m_pObject(p)
    {
        if (p)
            _InterlockedIncrement(&p->handle.count);
    }
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            RefCount_140eb1f00* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

class bhkNPCollisionObject
{
public:
    NiAVObject* GetSceneObject() const { return m_pkSceneObject; }
    char pad[0x10];
    NiAVObject* m_pkSceneObject;      // 0x10
};

class bhkCharacterController
{
public:
    bhkNPCollisionObject* GetSupportBody() const;
    bhkNPCollisionObject* GetBumpedBody() const;
};

class Actor
{
public:
    bhkCharacterController* GetCharController() const;
};

class PlayerCharacter : public Actor
{
public:
    TESObjectREFR* GetBumpedRef();
};

// src: PC_PDB_2019 0x140eb1f00
TESObjectREFR* PlayerCharacter::GetBumpedRef()
{
    TESObjectREFR* result = 0;
    bhkCharacterController* controller = GetCharController();
    if (controller)
    {
        if (controller->GetSupportBody() != controller->GetBumpedBody())
        {
            bhkNPCollisionObject* body = controller->GetBumpedBody();
            NiAVObject* node = body ? body->GetSceneObject() : 0;
            if (node)
            {
                TESObjectREFR* found = TESObjectREFR::FindReferenceFor3D(node);
                if (found)
                {
                    NiPointer<TESObjectREFR> ref(found);
                    result = found;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140eb1f00

// @f4 0x140eb1fa0
namespace f4m_140eb1fa0 {
class Actor;
class NiAVObject;
class PlayerCharacter;
class TESObjectREFR;
class bhkCharacterController;
class Actor {
public:
    bhkCharacterController * GetCharController() const;
};
class PlayerCharacter {
public:
    Actor * GetBumpedActor();
};
class TESObjectREFR {
public:
    static TESObjectREFR * FindReferenceFor3D(NiAVObject *);
};
class bhkCharacterController {
public:
    bhkCharacterController * GetBumpedCharacterController() const;
};

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

// src: PC_PDB_2019 0x140eb1fa0
Actor * PlayerCharacter::GetBumpedActor()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    uint8_t *v4;
    struct { uint8_t *v; } w_v5;

    w_v5.v = (uint8_t *)0x0;
    v3 = ((uint8_t *)(((Actor *)((uint8_t *)self))->GetCharController()));
    if (v3 != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(((bhkCharacterController *)(v3))->GetBumpedCharacterController()));
        if (v3 != (uint8_t *)0x0) {
            v4 = ((uint8_t *)(TESObjectREFR::FindReferenceFor3D((NiAVObject *)(*(uint8_t **)(v3 + 0x10)))));
            if (v4 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v4 + 0x28));
                if (v4[0x1a] == (uint8_t)0x41) {
                    w_v5.v = v4;
                }
                DecRefCount(v4 + 0x20);
            }
        }
    }
    return (Actor *)((uint8_t *)w_v5.v);
}
}   // namespace f4m_140eb1fa0
