// src/f4staging/f4blk_140e00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "AIProcess.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140e04000
namespace f4m_140e04000 {
// src: reasoned layout from this function: the object at +0x48 (slot 21 answers a keyed query into a flag)
class KeyedFlagTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v21(const void* key, bool* result);
};

// src: reasoned layout from this function: the owner (the queried object at +0x48)
struct KeyedFlagOwner {
    uint8_t unk00[0x48];
    KeyedFlagTarget target;   // 48
};

extern uint8_t DAT_1458d5098;   // the key

// src: the function's name is not known. Asks the +0x48 object's slot 21 about DAT_1458d5098, starting from false.
bool FUN_140e04000(KeyedFlagOwner* owner)
{
    bool result = false;
    owner->target.v21(&DAT_1458d5098, &result);
    return result;
}
}   // namespace f4m_140e04000

// @f4 0x140e04040
namespace f4m_140e04040 {
// src: reasoned layout from this function: the object at +0x48 (slot 21 answers a keyed query into a flag)
class KeyedFlagTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v21(const void* key, bool* result);
};

// src: reasoned layout from this function: the owner (the queried object at +0x48)
struct KeyedFlagOwner {
    uint8_t unk00[0x48];
    KeyedFlagTarget target;   // 48
};

extern uint8_t DAT_1458d50a0;   // the key

// src: the function's name is not known. Asks the +0x48 object's slot 21 about DAT_1458d50a0, starting from false.
bool FUN_140e04040(KeyedFlagOwner* owner)
{
    bool result = false;
    owner->target.v21(&DAT_1458d50a0, &result);
    return result;
}
}   // namespace f4m_140e04040

// @f4 0x140e04080
namespace f4m_140e04080 {
// src: reasoned layout from this function: the object at +0x48 (slot 17 answers a query into a flag)
class FlagQueryTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(uint32_t query, bool* result);
};

// src: reasoned layout from this function: the owner (the queried object at +0x48)
struct FlagQueryOwner {
    uint8_t unk00[0x48];
    FlagQueryTarget target;   // 48
};

// src: the function's name is not known. Asks the +0x48 object's slot 17 for query 0x14, starting from true.
bool FUN_140e04080(FlagQueryOwner* owner)
{
    bool result = true;
    owner->target.v17(0x14, &result);
    return result;
}
}   // namespace f4m_140e04080

// @f4 0x140e04140
namespace f4m_140e04140 {
struct ResponseTableHolder;

struct ResponseKey
{
    uint8_t a;
    uint8_t b;
    uint8_t c;
};

float GetCombatResponseValue(ResponseTableHolder* table, const ResponseKey* key);

struct Owner_140e04140
{
    char pad[0x300];
    ResponseTableHolder* table;     // 0x300

    bool FUN_140e04140();
};

bool Owner_140e04140::FUN_140e04140()
{
    if (table)
    {
        ResponseKey key;
        key.a = 5;
        key.b = 0;
        key.c = 0;
        if (GetCombatResponseValue(table, &key) > 0.0f)
            return true;
    }
    return false;
}
}   // namespace f4m_140e04140

// @f4 0x140e044d0
namespace f4m_140e044d0 {
// src: PC_PDB_2019 0x140e044d0
// Actor::GetCurrentFireLocation
// Works out where the actor's equipped weapon would fire from: the aim angles and the
// full stance feed the per-limb fire offset, which is rotated by the actor's rotation
// and finally added to the actor's world position.

// Private stand-ins until include/ has these types (Q5).
class NiPoint2
{
public:
    float x; // 0x00
    float y; // 0x04
};

class NiPoint3
{
public:
    NiPoint3()
    {
    }

    NiPoint3(const NiPoint3& arRhs) : x(arRhs.x), y(arRhs.y), z(arRhs.z)
    {
    }

    NiPoint3& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }

    // Points are added four lanes at a time; the fourth lane is padding.
    NiPoint3 operator+(const NiPoint3& arRhs) const
    {
        __m128 sum = _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arRhs.x));

        NiPoint3 result;
        result.x = sum.m128_f32[0];
        result.y = sum.m128_f32[1];
        result.z = sum.m128_f32[2];
        return result;
    }

    float x; // 0x00
    float y; // 0x04
    float z; // 0x08
};

// Returned by value through a hidden slot.
class ActorStance
{
public:
    ActorStance(const ActorStance&);

    uint8_t m_bStance;       // 0x00
    uint8_t m_bCombatStance; // 0x01
    uint8_t m_bWeaponDrawn;  // 0x02
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex; // 0x00
};

// The shared zero point and zero aim angles the game keeps for defaults.
extern NiPoint2 DAT_145c08fd8;
extern NiPoint3 DAT_145c08da0;

class Actor
{
public:
    bool GetCurrentFireLocation(BGSEquipIndex aEquipIndex, NiPoint3& arFireLocation) const;

    bool GetCurrentAimAngles(float& arX, float& arY) const;
    ActorStance GetFullStance() const;
    bool GetFireLocationOffset(BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                               const NiPoint2& arAimAngles, NiPoint3& arOffset) const;
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;

    uint8_t aucUnk00[0xd0]; // 0x00
    NiPoint3 m_position;    // 0xd0
};

namespace ActorUtils
{
    void ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arVector);
}

bool Actor::GetCurrentFireLocation(BGSEquipIndex aEquipIndex, NiPoint3& arFireLocation) const
{
    NiPoint2 aimAngles = DAT_145c08fd8;
    GetCurrentAimAngles(aimAngles.x, aimAngles.y);

    NiPoint3 fireLocationOffset = DAT_145c08da0;
    if (GetFireLocationOffset(aEquipIndex, GetFullStance(), aimAngles, fireLocationOffset))
    {
        __declspec(align(16)) NiPoint3 actorRotation;
        ActorUtils::ApplyActorRotation(GetActorRotation(actorRotation), fireLocationOffset);

        // The rotation scratch is finished with, so it carries the rotated offset from here on.
        actorRotation = fireLocationOffset;
        arFireLocation = m_position + actorRotation;
        return true;
    }
    return false;
}
}   // namespace f4m_140e044d0

// @f4 0x140e04a80
namespace f4m_140e04a80 {
class BGSEquipSlot;

// src: PC_PDB_2019 0x140e04a80
class BGSEquipIndex
{
public:
    explicit BGSEquipIndex(unsigned int index = UINT32_MAX) : uiIndex(index) {}

    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140e04a80
class ActorStance
{
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PC_PDB_2019 0x14069af10
enum ACTOR_STANCE : unsigned int;
enum ACTOR_STANCE_MODIFIER : unsigned int;
// Q14: The stance lookup has no exception path.
__declspec(nothrow) unsigned int GetStanceKey(ACTOR_STANCE stance, ACTOR_STANCE_MODIFIER modifier);

// src: PC_PDB_2019 0x1402f7b50, with the reference count inferred from instance destruction
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

// src: PC_PDB_2019 0x1402f7b50, with fields inferred from the instance layout
class BGSObjectInstance
{
public:
    // Q14: Construct the empty instance without an exception path.
    __declspec(nothrow) BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    // Q14: Releasing the instance has no exception path.
    __declspec(nothrow) ~BGSObjectInstance()
    {
        TBO_InstanceData* instanceData = instance;
        if (instanceData && _InterlockedDecrement(&instanceData->refCount) == 0) {
            delete instanceData;
        }
    }

    TESForm* form;
    TBO_InstanceData* instance;
};

// src: PC_PDB_2019 0x140e6edf0, with the offset inferred from its first coordinate
template <class T>
class AnimationStanceFireLocationData
{
public:
    T offset;
};

class EquippedWeaponData : public NiRefObject
{
public:
    // Q14: The fire-location lookup has no exception path.
    __declspec(nothrow) const AnimationStanceFireLocationData<NiPoint3>* GetFireLocationData(unsigned int stanceKey) const;
};

// src: PC_PDB_2019 0x140713bf0, with slot and weapon data inferred from initialization and use
class EquippedWeapon
{
public:
    EquippedWeapon() : object(nullptr, nullptr), equipSlot(nullptr), data(nullptr)
    {
    }

    // Q14: Release both references without an exception path.
    __declspec(nothrow) ~EquippedWeapon()
    {
        if (data) {
            data->DecRefCount();
        }
    }

    BGSObjectInstance object;
    BGSEquipSlot* equipSlot;
    BGSEquipIndex equipIndex;
    EquippedWeaponData* data;
};

// Q14: The equipped-weapon lookup has no exception path.
__declspec(nothrow) bool FUN_140713bf0(const AIProcess* process, BGSEquipIndex equipIndex, EquippedWeapon& equippedWeapon);

// src: PC_PDB_2019 0x140e04a80
float FUN_140e04a80(const Actor* actor, BGSEquipIndex aEquipIndex, const ActorStance& arStance)
{
    float horizontalOffset = 0.0f;
    EquippedWeapon equippedWeapon;
    AIProcess* process = actor->pCurrentProcess;
    if (process && FUN_140713bf0(process, aEquipIndex, equippedWeapon)) {
        unsigned int stanceKey = GetStanceKey(static_cast<ACTOR_STANCE>(arStance.ucStance),
                                               static_cast<ACTOR_STANCE_MODIFIER>(arStance.ucStanceModifier));
        const auto* fireLocation = equippedWeapon.data->GetFireLocationData(stanceKey);
        if (fireLocation) {
            horizontalOffset = arStance.bMirrored ? -fireLocation->offset.x : fireLocation->offset.x;
        }
    } else {
        horizontalOffset = 0.0f;
    }
    return horizontalOffset;
}
}   // namespace f4m_140e04a80

// @f4 0x140e04b60
namespace f4m_140e04b60 {
// addr: 0x140e04b60
// src: Fallout 4 PC_PDB_2019 0x140e04b60 (Actor::GetFireLocationVerticalOffset(aEquipIndex, arStance))

struct TESForm_140e04b60;

struct TBO_InstanceData_140e04b60 {
    virtual void DeleteThis(unsigned int flags) throw();
    volatile long refCount;
};

struct BGSObjectInstance_140e04b60 {
    ~BGSObjectInstance_140e04b60() throw() {
        TBO_InstanceData_140e04b60* p = instanceData;
        if (p) {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0) {
                p->DeleteThis(1);
            }
        }
    }
    TESForm_140e04b60* object;
    TBO_InstanceData_140e04b60* instanceData;
};

struct FireLocationData_140e04b60 {
    char pad00[8];
    float z;
};

struct EquippedWeaponData_140e04b60 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long refCount;
};

struct EquippedWeapon_140e04b60 {
    ~EquippedWeapon_140e04b60() throw() {
        EquippedWeaponData_140e04b60* p = data;
        if (p) {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0) {
                p->DeleteThis();
            }
        }
    }
    BGSObjectInstance_140e04b60 instance;
    void* equipData;
    unsigned int index;
    EquippedWeaponData_140e04b60* data;
};

struct BGSEquipIndex_140e04b60 {
    unsigned int uiIndex;
};

struct ActorStance_140e04b60 {
    unsigned char ucStance;
    unsigned char ucStanceModifier;
};

struct AIProcess_140e04b60;

struct Actor_140e04b60 {
    char pad00[0x300];
    AIProcess_140e04b60* pCurrentProcess;
};

// BGSObjectInstance::BGSObjectInstance
BGSObjectInstance_140e04b60* FUN_1402f7b50(BGSObjectInstance_140e04b60* self, TESForm_140e04b60* apObject, TBO_InstanceData_140e04b60* apInstanceData) throw();
// AIProcess::GetEquippedWeapon
bool FUN_140713bf0(const AIProcess_140e04b60* self, BGSEquipIndex_140e04b60 aEquipIndex, EquippedWeapon_140e04b60& arWeapon) throw();
// GetStanceKey
unsigned int FUN_14069af10(unsigned int aeStance, unsigned int aeModifier) throw();
// EquippedWeaponData::GetFireLocationData
const FireLocationData_140e04b60* FUN_140e6edf0(const EquippedWeaponData_140e04b60* self, unsigned int auiStanceKey) throw();

float FUN_140e04b60(const Actor_140e04b60* self, BGSEquipIndex_140e04b60 aEquipIndex, const ActorStance_140e04b60& arStance) {
    float result = 0.0f;
    EquippedWeapon_140e04b60 equippedWeapon;
    FUN_1402f7b50(&equippedWeapon.instance, 0, 0);
    equippedWeapon.equipData = 0;
    equippedWeapon.index = 0xffffffff;
    equippedWeapon.data = 0;
    AIProcess_140e04b60* process = self->pCurrentProcess;
    if (process && FUN_140713bf0(process, aEquipIndex, equippedWeapon)) {
        unsigned int key = FUN_14069af10(arStance.ucStance, arStance.ucStanceModifier);
        const FireLocationData_140e04b60* d = FUN_140e6edf0(equippedWeapon.data, key);
        result = d ? d->z : 0.0f;
    }
    return result;
}
}   // namespace f4m_140e04b60

// @f4 0x140e04c40
namespace f4m_140e04c40 {
struct Actor;
struct ActorStance;

// Actor::GetStanceLocation  // src: PDB 1.10.155
extern "C" NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO  // src: PDB 1.10.155

// Actor::GetStanceLocationOffset  // src: PDB 1.10.155
extern "C" bool FUN_140e04ce0(Actor* thisPtr, int aeStanceLocation, const ActorStance* arStance,
                              NiPoint3* arStanceLocationOffset);
// ActorUtils::ApplyActorRotation  // src: PDB 1.10.155
extern "C" void FUN_140ca67a0(const NiPoint3* arRotation, NiPoint3* arPoint);

bool FUN_140e04c40(Actor* thisPtr, int aeStanceLocation, const ActorStance* arStance,
                   const NiPoint3* arActorLocation, const NiPoint3* arActorRotation,
                   NiPoint3* arStanceLocation)
{
    NiPoint3 stanceLocationOffset = DAT_145c08da0;

    if (FUN_140e04ce0(thisPtr, aeStanceLocation, arStance, &stanceLocationOffset)) {
        FUN_140ca67a0(arActorRotation, &stanceLocationOffset);

        stanceLocationOffset.x += arActorLocation->x;
        stanceLocationOffset.y += arActorLocation->y;
        stanceLocationOffset.z += arActorLocation->z;
        arStanceLocation->x = stanceLocationOffset.x;
        arStanceLocation->y = stanceLocationOffset.y;
        arStanceLocation->z = stanceLocationOffset.z;
        return true;
    }
    return false;
}
}   // namespace f4m_140e04c40

// @f4 0x140e04dd0
namespace f4m_140e04dd0 {
// One 12-byte value set; this code reads the float at +8.
struct ValueSet {
    uint32_t unk00;
    uint32_t unk04;
    float value;
};

struct ValueTable;
uint32_t FUN_14069af10(uint8_t first, uint8_t second);
ValueSet* FUN_140e728f0(ValueTable* table, uint32_t key);

struct ValueOwner;

// Returns the value table of owner.
inline ValueTable* GetTable(ValueOwner* owner) {
    return *reinterpret_cast<ValueTable**>(reinterpret_cast<char*>(owner) + 0x300);
}

// Looks up the entry for the two-byte key and returns its value at index, or 0.
float FUN_140e04dd0(ValueOwner* owner, uint32_t index, const uint8_t* key) {
    if (GetTable(owner)) {
        uint32_t id = FUN_14069af10(key[0], key[1]);
        ValueSet* sets = FUN_140e728f0(GetTable(owner), id);
        if (sets) {
            return sets[index].value;
        }
    }
    return 0.0f;
}
}   // namespace f4m_140e04dd0

// @f4 0x140e04e40
namespace f4m_140e04e40 {
// src: PC_PDB_2019 0x140e04e40
// Actor::GetStanceLookingLocation

inline NiPoint3 operator+(const NiPoint3& arA, const NiPoint3& arB)
{
    NiPoint3 kResult;
    kResult.x = arA.x + arB.x;
    kResult.y = arA.y + arB.y;
    kResult.z = arA.z + arB.z;
    return kResult;
}

class ActorStance;

enum ACTOR_STANCE_LOCATION
{
    ACTOR_STANCE_LOCATION_NONE = 0,
    ACTOR_STANCE_LOCATION_ONE = 1,
    ACTOR_STANCE_LOCATION_LOOKING = 2
};

// The stance helper subobject: the looking height is virtual slot 16.
class ActorState
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual float GetStanceLookingHeight() const;
};

class Actor
{
public:
    bool GetStanceLocation(ACTOR_STANCE_LOCATION aeLocation, const ActorStance& arStance,
                           const NiPoint3& arActorLocation, const NiPoint3& arActorRotation,
                           NiPoint3& arLookingLocation) const;
    void GetStanceLookingLocation(const ActorStance& arStance, const NiPoint3& arActorLocation,
                                  const NiPoint3& arActorRotation, NiPoint3& arLookingLocation) const;

    unsigned char m_pad[0x128];  // +0x000
    ActorState m_state;          // +0x128
};

namespace ActorUtils
{
    void FUN_140ca67a0(const NiPoint3& arRotation, NiPoint3& arPoint);
}

void Actor::GetStanceLookingLocation(const ActorStance& arStance, const NiPoint3& arActorLocation,
                                     const NiPoint3& arActorRotation, NiPoint3& arLookingLocation) const
{
    if (GetStanceLocation(ACTOR_STANCE_LOCATION_LOOKING, arStance, arActorLocation, arActorRotation,
                          arLookingLocation))
        return;

    const float fLookingHeight = m_state.GetStanceLookingHeight();
    NiPoint3 kOffset;
    kOffset.x = 0.0f;
    kOffset.y = 0.0f;
    kOffset.z = fLookingHeight;
    ActorUtils::FUN_140ca67a0(arActorRotation, kOffset);

    arLookingLocation = kOffset + arActorLocation;
}
}   // namespace f4m_140e04e40

// @f4 0x140e04f00
namespace f4m_140e04f00 {
extern "C" void FUN_140e22eb0(void* self);
extern "C" void FUN_140e49400(void* self);

struct Cls_140e04f00 {
    uint8_t unk00[0x128];
    uint8_t unk128[0x0c];
    uint32_t flags134;
    uint8_t unk138[0x1c8];
    void* ptr300;
};

extern "C" void FUN_140e04f00(Cls_140e04f00* self)
{
    uint32_t oldVal = (self->flags134 >> 0xe) & 0xf;
    FUN_140e22eb0(&self->unk128);
    void* p = self->ptr300;
    if (p != nullptr) {
        uint32_t newVal = (self->flags134 >> 0xe) & 0xf;
        if (oldVal != newVal) {
            FUN_140e49400(p);
        }
    }
}
}   // namespace f4m_140e04f00

// @f4 0x140e04f60
namespace f4m_140e04f60 {
extern "C" void* FUN_14006b2a0(void* self);
extern "C" void FUN_140e04fb0(void* self, void* entry, void* arg);

extern "C" void FUN_140e04f60(void* self, int32_t index, void* arg)
{
    void* table = FUN_14006b2a0(self);
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(table) + 0x20 + static_cast<int64_t>(index) * 8);
    FUN_140e04fb0(self, entry, arg);
}
}   // namespace f4m_140e04f60
