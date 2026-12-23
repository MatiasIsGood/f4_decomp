// src/f4staging/f4blk_140260000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Actor.h"
#include <math.h>
#include <intrin.h>

// @f4 0x140268430
namespace f4m_140268430 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

class TESObjectCELL;

class NiPoint3 {
public:
    NiPoint3() {}
    __forceinline NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    float x, y, z;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140268430Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern bool DAT_1458e11de;
extern bool DAT_1436de368;
extern bool DAT_1458e11dd;
extern unsigned char DAT_1458e12c0[];
extern const char DAT_142c4bb83[];
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);
void* FUN_140259cd0(void*, const char*);
void* FUN_14025a620(void*);

namespace NVFlex {
void TestScreenShot(const char* nifName, const BSFixedString& matName, const char* collideeName, bool takeShot);

// A queued debris impact.
class ImpactEntry {
public:
    ImpactEntry() {}
    __forceinline ImpactEntry(const ImpactEntry& o)
        : cell(o.cell), force(o.force), decalSize(o.decalSize), nifName(o.nifName), matName(o.matName),
          collideeName(o.collideeName), hitLoc(o.hitLoc), n(o.n) {}

    TESObjectCELL* cell;
    float force;
    float decalSize;
    const char* nifName;
    BSFixedString matName;
    const char* collideeName;
    NiPoint3 hitLoc;
    NiPoint3 n;
};

struct ImpactArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
}

extern NVFlex::ImpactArray DAT_1458e1250;

namespace NVFlex {
// src: PC_PDB_2019 0x140268430
void SpawnDebrisFromImpact(TESObjectCELL* cell, const char* collideeName, float force, float decalSize, const char* nifName, const BSFixedString& matName, const NiPoint3& hitLoc, const NiPoint3& n)
{
    unsigned char t[32];
    FUN_140259cd0(t, "NVFlex::SpawnDebrisFromImpact");
    if (!collideeName)
        collideeName = DAT_142c4bb83;
    if (!nifName)
        nifName = DAT_142c4bb83;
    if (DAT_1458e11de)
        TestScreenShot(nifName, matName, collideeName, DAT_1458e11de);
    if (DAT_1436de368 && !DAT_1458e11dd) {
        if (!DAT_1458e11de)
            TestScreenShot(nifName, matName, collideeName, false);
        ImpactEntry e;
        e.cell = cell;
        e.force = force;
        e.decalSize = decalSize;
        e.nifName = nifName;
        e.matName = matName;
        e.collideeName = collideeName;
        e.hitLoc.x = hitLoc.x;
        e.hitLoc.y = hitLoc.y;
        e.hitLoc.z = hitLoc.z;
        e.n.x = n.x;
        e.n.y = n.y;
        e.n.z = n.z;
        EnterCriticalSection(DAT_1458e12c0);
        uint32_t capacity = DAT_1458e1250.allocator.capacity;
        Unknown140268430Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &DAT_1458e1250.allocator;
        uint32_t index = DAT_1458e1250.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(ImpactEntry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (static_cast<ImpactEntry*>(DAT_1458e1250.allocator.data) + index) ImpactEntry(e);
        LeaveCriticalSection(DAT_1458e12c0);
    }
    FUN_14025a620(t);
}
}
}   // namespace f4m_140268430

// @f4 0x140268680
namespace f4m_140268680 {
// Spawns flex debris from a creature hit by a weapon whose projectile the creature's template accepts.
// src: PC_PDB_2019 0x140268680

struct CriticalSectionStandIn;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSectionStandIn* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSectionStandIn* section);

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
};

struct BSIntrusiveRefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

struct BGSEquipIndex {
    uint32_t uiIndex;
};
struct TESObjectWEAP;
struct TESAmmo;

struct BGSProjectile {
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint8_t baseData[0xb0];
    float speed;
};

struct BGSObjectInstance {
    TESObjectWEAP* object;
    BSIntrusiveRefCountedObject* instanceData;

    ~BGSObjectInstance()
    {
        BSIntrusiveRefCountedObject* pData = instanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            pData->DeleteThis(1);
    }
};

struct ProjectileLaunchData {
    NiPoint3 origin;
    NiPoint3 contactNormal;
    BGSProjectile* pProjectileBase;
    Actor* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstance fromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex equipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    void* pWorldSpace;
    TESObjectCELL* pParentCell;
    void* pSpell;
    void* pTargetRef;
    void* pIgnoreRef;
    float fPower;
    float fScale;
    uint32_t uiCastingSource;
    uint32_t uiAreaOfEffect;
    void* pEnchantItem;
    void* pPoison;

    ProjectileLaunchData();
};


struct CreatureTemplate {
    uint64_t templateKey;
    void* debrisSource;
    uint8_t templateData[0x0c];
    uint32_t projectileFormID;
};

struct DebrisSpawn {
    TESObjectCELL* cell;
    void* debrisSource;
    NiPoint3 position;
    NiPoint3 velocity;
};

struct DebrisSpawnArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern bool DAT_1436de368;
extern bool DAT_1458e11dd;
extern DebrisSpawnArray DAT_1458e1280;
extern CriticalSectionStandIn DAT_1458e12c0;

void FUN_1401241c0(ProjectileLaunchData* launchData);
CreatureTemplate* FUN_14025edb0(const char* className);
BGSProjectile* FUN_14034c870(TESObjectWEAP* weapon, TESAmmo* ammo, BSIntrusiveRefCountedObject* instanceData);
const char* FUN_140d753c0(Actor* actor);
TESAmmo* FUN_140db4ea0(Actor* actor, BGSEquipIndex equipIndex);
bool FUN_140fcada0(ProjectileLaunchData& launchData);
void FUN_1402f7c20(BGSObjectInstance* target, const BGSObjectInstance& source);

inline ProjectileLaunchData::ProjectileLaunchData()
{
    FUN_1401241c0(this);
}

void FUN_140268680(const BGSObjectInstance& weapon, Actor& actor, BGSEquipIndex equipIndex)
{
    if (!DAT_1436de368 || DAT_1458e11dd)
        return;
    CreatureTemplate* pTemplate = FUN_14025edb0(FUN_140d753c0(&actor));
    if (!pTemplate)
        return;
    TESAmmo* pAmmo = FUN_140db4ea0(&actor, equipIndex);
    BGSProjectile* pProjectile = FUN_14034c870(weapon.object, pAmmo, weapon.instanceData);
    if (pTemplate->projectileFormID && pProjectile->formID != pTemplate->projectileFormID)
        return;

    ProjectileLaunchData launchData;
    launchData.pProjectileBase = pProjectile;
    launchData.pShooter = &actor;
    launchData.pShooterCombatController = actor.pCombatController;
    FUN_1402f7c20(&launchData.fromWeapon, weapon);
    launchData.pFromAmmo = pAmmo;
    launchData.equipIndex = equipIndex;
    launchData.pParentCell = actor.pParentCell;
    launchData.pIgnoreRef = 0;
    if (FUN_140fcada0(launchData)) {
        const float fPitch = -launchData.fXAngle;
        const float fSpeed = pProjectile->speed;
        const float fHorizontal = cosf(fPitch) * fSpeed;
        const NiPoint3 kVelocity(sinf(launchData.fZAngle) * fHorizontal, cosf(launchData.fZAngle) * fHorizontal, sinf(fPitch) * fSpeed);
        DebrisSpawn e = { launchData.pParentCell, pTemplate->debrisSource, launchData.origin, kVelocity };
        EnterCriticalSection(&DAT_1458e12c0);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_1458e1280.allocator);
        const uint32_t uiIndex = DAT_1458e1280.base.AddUninitialized(functor, DAT_1458e1280.allocator.capacity, sizeof(DebrisSpawn));
        if (uiIndex != 0xffffffff) {
            DebrisSpawn* pSlot = static_cast<DebrisSpawn*>(DAT_1458e1280.allocator.data) + uiIndex;
            if (pSlot)
                new (pSlot) DebrisSpawn(e);
        }
        LeaveCriticalSection(&DAT_1458e12c0);
    }
}
}   // namespace f4m_140268680

// @f4 0x140268950
namespace f4m_140268950 {
class TESObjectCELL;

class NiPoint3 {
public:
    NiPoint3() {}
    __forceinline NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    float x, y, z;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140268950Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern bool DAT_1436de368;
extern bool DAT_1458e11dd;
extern unsigned char DAT_1458e12c0[];
extern const char DAT_142c67b98[]; // "Non Weapon"
extern const char DAT_142c67b88[]; // "Power Armor"
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

class TESForm {
public:
    virtual ~TESForm();
    char formFields[0xc];
    unsigned formID;
};

class TESFullName {
public:
    const char* GetFullName() const throw() {
        struct Methods {
            void* baseMethods[8];
            const char* (*getFullName)(const TESFullName*);
        };
        const char* name = (*reinterpret_cast<Methods* const*>(this))->getFullName(this);
        return name;
    }
    void* vtable;
};

class TESObjectWEAP {
public:
    char weaponFields[0x68];
    TESFullName fullName;
};

class BGSExplosion : public TESForm {
public:
    char explosionFields[0x11c - sizeof(TESForm)];
    float force;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() throw() {
        TBO_InstanceData* p = instanceData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};

namespace NVFlex {
// A queued explosion.
class SpawnExplosionEvent {
public:
    SpawnExplosionEvent() {}
    __forceinline SpawnExplosionEvent(const SpawnExplosionEvent& o)
        : cell(o.cell), name(o.name), position(o.position), radius(o.radius), force(o.force), bias(o.bias),
          lifetime(o.lifetime) {}

    TESObjectCELL* cell;
    const char* name;
    NiPoint3 position;
    float radius;
    float force;
    float bias;
    float lifetime;
};

struct ExplosionArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
}

extern NVFlex::ExplosionArray DAT_1458e1268;

namespace NVFlex {
// src: PC_PDB_2019 0x140268950
void SpawnExplosion(TESObjectCELL* cell, BGSExplosion* expBase, BGSObjectInstanceT<TESObjectWEAP> weapInst, const NiPoint3& position, float radius, float bias, float lifetime)
{
    if (!DAT_1436de368 || DAT_1458e11dd)
        return;
    float force = expBase->force;
    if (!(force > 0.0f))
        return;
    {
        {
            const char* name;
            if (weapInst.object)
                name = weapInst.object->fullName.GetFullName();
            else if (expBase->formID == 0x49193 || expBase->formID == 0x84284)
                name = DAT_142c67b88;
            else
                name = DAT_142c67b98;
            SpawnExplosionEvent e;
            e.cell = cell;
            e.name = name;
            e.position = position;
            e.radius = radius;
            e.force = force;
            e.bias = bias;
            e.lifetime = lifetime;
            EnterCriticalSection(DAT_1458e12c0);
            uint32_t capacity = DAT_1458e1268.allocator.capacity;
            Unknown140268950Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &DAT_1458e1268.allocator;
            uint32_t index = DAT_1458e1268.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(SpawnExplosionEvent));
            if (index != 0xffffffff)
                new (static_cast<SpawnExplosionEvent*>(DAT_1458e1268.allocator.data) + index) SpawnExplosionEvent(e);
            LeaveCriticalSection(DAT_1458e12c0);
        }
    }
}
}
}   // namespace f4m_140268950
