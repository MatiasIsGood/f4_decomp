// src/f4staging/f4blk_140ef0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <type_traits>

// @f4 0x140eff6c0
namespace f4m_140eff6c0 {
extern __m128 DAT_142c4a520;

struct Object
{
    uint8_t unknown000[0xd0];
    float positionX;
    float positionY;
    float positionZ;
    uint8_t unknown0dc[0x644];
    float targetX;
    float targetY;
    float targetZ;
};

float FUN_140eff6c0(Object* object)
{
    __m128 values;
    float dx = object->targetX - object->positionX;
    float dy = object->targetY - object->positionY;
    values.m128_f32[0] = dx;
    float dz = object->targetZ - object->positionZ;
    values.m128_f32[1] = dy;
    values.m128_f32[2] = dz;

    __m128 squared = _mm_mul_ps(values, values);
    __m128 paired = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, paired);
    paired = _mm_shuffle_ps(paired, paired, 0x55);
    squared = _mm_add_ss(squared, paired);

    __m128 mask = DAT_142c4a520;
    squared = _mm_shuffle_ps(squared, squared, 0);
    squared = _mm_sqrt_ps(squared);
    mask = _mm_cmpneq_ps(mask, squared);
    mask = _mm_and_ps(mask, squared);
    return _mm_cvtss_f32(mask);
}
}   // namespace f4m_140eff6c0

// @f4 0x140eff8c0
namespace f4m_140eff8c0 {
extern "C" void FUN_140396340(void* self);

struct RefCounted_140eff8c0 {
    void* vtable;
    volatile long refCount;
};

struct Obj_140eff8c0 {
    uint8_t unk00[0xA20];
    RefCounted_140eff8c0* ptr;
};

extern "C" void FUN_140eff8c0(Obj_140eff8c0* self)
{
    RefCounted_140eff8c0* p = self->ptr;
    if (p != nullptr) {
        FUN_140396340(p);
        p = self->ptr;
        if (p != nullptr) {
            self->ptr = nullptr;
            if (_InterlockedDecrement(&p->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(RefCounted_140eff8c0*)>(vt[1])(p);
            }
        }
    }
}
}   // namespace f4m_140eff8c0

// @f4 0x140eff910
namespace f4m_140eff910 {
class PC_140eff910 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void* GetSlot(uint8_t which);
};

struct Opt_140eff910 { int v; };

void FUN_140dfcd80(PC_140eff910* self, void* p, Opt_140eff910 o);

void FUN_140eff910(PC_140eff910* self, void* unused, Opt_140eff910 value)
{
    FUN_140dfcd80(self, self->GetSlot(0), value);
    FUN_140dfcd80(self, self->GetSlot(1), value);
}
}   // namespace f4m_140eff910

// @f4 0x140eff970
namespace f4m_140eff970 {
struct BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
struct BSTSmartPointer
{
    T* ptr;
};

struct BGSEquipIndex
{
    uint32_t index;
};

struct PlayerCharacterVTable;

struct PlayerCharacter
{
    PlayerCharacterVTable* vtable;
    virtual void DetachArrow(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const& __formal, BGSEquipIndex aEquipIndex);
};

struct PlayerCharacterVTable
{
    uint8_t pad00[0x508];
    void* (*unk508)(PlayerCharacter* self, bool flag);
};

void FUN_140dfcf70(PlayerCharacter* self, void* anim, BGSEquipIndex aEquipIndex);

// src: PC_PDB_2019 0x140eff970
void PlayerCharacter::DetachArrow(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const& __formal, BGSEquipIndex aEquipIndex)
{
    PlayerCharacterVTable* vtable = *(PlayerCharacterVTable**)this;
    void* anim = vtable->unk508(this, false);
    FUN_140dfcf70(this, anim, aEquipIndex);
    vtable = *(PlayerCharacterVTable**)this;
    anim = vtable->unk508(this, true);
    FUN_140dfcf70(this, anim, aEquipIndex);
}
}   // namespace f4m_140eff970

// @f4 0x140eff9d0
namespace f4m_140eff9d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0xc98];
    unsigned char mc98; // +0xc98
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object4
{
    Object6* m0; // +0x0
    uint8_t pad8[0x10];
    Object5* m18; // +0x18
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0(int);
    int m8; // +0x8
};


void FUN_141b111f0(Object2*);

void FUN_140eff9d0(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->mc98;
    Object4* value12 = (Object4*)sub->m0;
    if (sub->m0 != 0)
    {
        Object4* value10 = (Object4*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = &sub->m0->m8;
            int value3 = sub->m10;
            Object4* cur = (Object4*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m18 != 0)
                {
                    Object5* value6 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object6* value8 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value8->vf0(1);
                    }
                }
                cur = (Object4*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value12 = value10;
    }
}
}   // namespace f4m_140eff9d0

// @f4 0x140effa60
namespace f4m_140effa60 {
extern "C" {
    extern void FUN_140f01400(void* rcx);
}

struct FUN_140effa60_Target
{
    uint8_t unk00[0x30];
    uint32_t type;
};

extern "C" void FUN_140effa60(void* rcx, void* rdx)
{
    FUN_140effa60_Target* rax = *(FUN_140effa60_Target**)((uint8_t*)rdx + 0x10);
    if (rax->type < 2)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0xC98);
        FUN_140f01400(next_rcx);
    }
}
}   // namespace f4m_140effa60

// @f4 0x140effa80
namespace f4m_140effa80 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAtC98Stride28(const uint64_t* const* fields, uint32_t index) {
    return fields[403] + static_cast<size_t>(index) * 5;
}
}   // namespace f4m_140effa80

// @f4 0x140effaa0
namespace f4m_140effaa0 {
void* FUN_140effaa0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140effaa0

// @f4 0x140effab0
namespace f4m_140effab0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140effab0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140effab0

// @f4 0x140effae0
namespace f4m_140effae0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140effae0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140effae0

// @f4 0x140effca0
namespace f4m_140effca0 {
struct Object {
    uint32_t id;
};

struct Object2 {
    void* handle;
    struct Inner* inner;
    void* owner;
};

struct Inner {
    float value;
};

class Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Functor {
    Functor(void* v, void* a) : vt(v), allocator(a) {}
    void* vt;
    void* allocator;
};

extern unsigned char DAT_142c4a948[];
extern unsigned char FUN_140effb60(void* a, void* b, float c);

unsigned int FUN_140effca0(Object2* a, Object* b)
{
    uint32_t tmp = b->id;
    if (FUN_140effb60(&tmp, a->handle, a->inner->value)) {
        Arr* arr = (Arr*)((uint8_t*)a->owner + 0xc80);
        uint32_t index = arr->AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&Functor((void*)DAT_142c4a948, arr), arr->capacity, 4);
        if (index != (uint32_t)-1) {
            uint32_t* slot = (uint32_t*)arr->data + index;
            if (slot) {
                *slot = b->id;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140effca0

// @f4 0x140effd30
namespace f4m_140effd30 {
struct VATSData {
    char unknown00[0x40];
    int32_t eMode;
};

struct VATS {
    VATSData* pData;
};

struct PlayerCharacter;
typedef float (*GetEyeLevelFn)(PlayerCharacter*);

struct PlayerCharacter {
    void** vtable;
    char unknown08[0xd0 - 8];
    NiPoint3 location;  // +0xd0

    float GetEyeLevel() { return ((GetEyeLevelFn)vtable[0x6e8 / 8])(this); }
};

struct NiCamera;

struct WorldRoot {
    char unknown00[0x140];
    NiCamera* spCamera;
};

extern "C" VATS DAT_1458e2a30;
extern "C" WorldRoot* DAT_145aa4358;
extern "C" PlayerCharacter* DAT_145aa4388;

extern "C" void FUN_140db71e0(PlayerCharacter* pActor, NiPoint3& arAimVector);
extern "C" void FUN_141bacca0(NiCamera* pCamera, float fX, float fY, NiPoint3& arOrigin, NiPoint3& arDirection);

// GetLineOfFireData
void FUN_140effd30(float afDistance, NiPoint3& arLocation, NiPoint3& arVector)
{
    if (DAT_1458e2a30.pData->eMode != 0) {
        FUN_140db71e0(DAT_145aa4388, arVector);
        arLocation = DAT_145aa4388->location;
        arLocation.z = DAT_145aa4388->GetEyeLevel() + arLocation.z;
    } else {
        FUN_141bacca0(DAT_145aa4358->spCamera, 0.0f, 0.0f, arLocation, arVector);
        PlayerCharacter* pPlayer = DAT_145aa4388;
        arLocation.z = pPlayer->GetEyeLevel() + pPlayer->location.z;
    }
    arVector.x = afDistance * arVector.x;
    arVector.y = afDistance * arVector.y;
    arVector.z = afDistance * arVector.z;
}
}   // namespace f4m_140effd30

// @f4 0x140effe20
namespace f4m_140effe20 {
class BGSProjectile;
class TESAmmo;
class TESFile;
class Actor;
class BGSEquipIndex;
template <class T> class BGSObjectInstanceT;

// src: PC_PDB_2019 0x140effe20
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        NiPoint3 sum = {x + rhs.x, y + rhs.y, z + rhs.z};
        return sum;
    }
};

// src: reasoned from form layout and the actor form ID
enum ENUM_FORM_ID : uint8_t {
    kActorReference = 0x41
};

class TESForm {
public:
    void** virtualFunctions;
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

// src: PC_PDB_2019 0x14040f520
class TESObjectREFR : public TESForm {
};

// src: reasoned from intrusive reference release
class TBO_InstanceData {
public:
    __declspec(nothrow) virtual ~TBO_InstanceData() throw();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14034c870
class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : public TBO_InstanceData {
        std::aligned_storage<0x58, 8>::type weaponAttributes;
        TESAmmo* ammo;
    };

    std::aligned_storage<0x178, 8>::type weaponFormComponents;
    InstanceData weaponData;

    __declspec(nothrow) BGSProjectile* GetProjectile(const TESAmmo* ammo, const InstanceData* instanceData) const throw();

    __declspec(nothrow) BGSProjectile* GetProjectile(const InstanceData* instanceData) const
    {
        return GetProjectile(instanceData ? instanceData->ammo : weaponData.ammo, instanceData);
    }
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstance(TESForm* form, TBO_InstanceData* instanceData) throw();
    __declspec(nothrow) BGSObjectInstance(const BGSObjectInstance& other) throw();

    __declspec(nothrow) ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            delete data;
        }
    }

    TESForm* object;
    TBO_InstanceData* instanceData;

protected:
    BGSObjectInstance() {}
};

// src: PC_PDB_2019 0x140dffd00
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstanceT(T* form, TBO_InstanceData* instanceData)
        throw() : BGSObjectInstance(form, instanceData)
    {
    }

    BGSObjectInstanceT(const Actor* actor, BGSEquipIndex equipIndex);

    T* GetObject() const { return static_cast<T*>(object); }
};

// src: PC_PDB_2019 0x140dffd00
class BGSEquipIndex {
public:
    unsigned int index;
};

class Actor : public TESObjectREFR {
public:
    __declspec(nothrow) bool GetHostileToActor(Actor* actor) throw();

    // src: PC_PDB_2019 0x14040f520
    __declspec(nothrow) bool IsDead(bool checkDying) const throw()
    {
        typedef bool (*IsDeadFunction)(const Actor*, bool);
        const unsigned int isDeadSlot = 192;
        return reinterpret_cast<IsDeadFunction>(virtualFunctions[isDeadSlot])(this, checkDying);
    }
};

// src: PC_PDB_2019 0x1410b0dc0 and 0x1410b16a0
class CombatUtilities {
public:
    static __declspec(nothrow) bool CalculateProjectileLOS(Actor* actor, BGSProjectile* projectile, float maxDistance,
                                       const NiPoint3& start, const NiPoint3& end, NiPoint3* hitLocation,
                                       TESObjectREFR** hitRef, float* hitFraction) throw();
    static __declspec(nothrow) bool CalculateMovementLOS(Actor& actor, const NiPoint3& start, const NiPoint3& end,
                                     NiPoint3* hitLocation, TESObjectREFR** hitRef, float* hitFraction) throw();
};

// src: PC_PDB_2019 0x140dffd00
__declspec(nothrow) void FUN_140dffd00(const Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon,
                                    BGSEquipIndex equipIndex);

template <>
__declspec(nothrow) inline BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT(
    const Actor* actor, BGSEquipIndex equipIndex)
{
    FUN_140dffd00(actor, this, equipIndex);
}

extern BGSEquipIndex DAT_1458e2998;
extern Actor* DAT_145aa4388;

namespace {

// src: PC_PDB_2019 0x140effe20
float CalculatePickHitFraction(const NiPoint3& arLocation, const NiPoint3& arVector, bool abProjectileLOS) throw()
{
    typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
    WeaponInstance weapon =
        abProjectileLOS ? WeaponInstance(DAT_145aa4388, DAT_1458e2998)
                        : WeaponInstance(nullptr, nullptr);
    BGSProjectile* projectile =
        weapon.GetObject() ? weapon.GetObject()->GetProjectile(
                                 static_cast<const TESObjectWEAP::InstanceData*>(weapon.instanceData))
                           : nullptr;

    TESObjectREFR* phitRef = nullptr;
    float result = 1.0f;
    float fhitFraction = result;
    bool clearLOS;
    if (abProjectileLOS) {
        clearLOS = CombatUtilities::CalculateProjectileLOS(DAT_145aa4388, projectile, FLT_MAX,
                                                           arLocation, arLocation + arVector,
                                                           nullptr, &phitRef, &fhitFraction);
    } else {
        clearLOS = CombatUtilities::CalculateMovementLOS(*DAT_145aa4388, arLocation,
                                                         arLocation + arVector, nullptr, &phitRef,
                                                         &fhitFraction);
    }

    Actor* hitActor = nullptr;
    if (phitRef && phitRef->formType == kActorReference) {
        hitActor = static_cast<Actor*>(phitRef);
    }
    if (clearLOS || !hitActor || (!hitActor->IsDead(false) && !hitActor->GetHostileToActor(DAT_145aa4388))) {
        result = fhitFraction;
    }
    return result;
}

}
}   // namespace f4m_140effe20
