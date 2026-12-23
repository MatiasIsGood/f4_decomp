// src/f4staging/f4blk_1410b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <float.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1410b8170
namespace f4m_1410b8170 {
// src: modding community
enum ENUM_FORM_ID : int {
    kEnchantment = 0x18,
    kSpell = 0x19,
    kScroll = 0x1A,
    kWeapon = 0x2B,
    kAmmo = 0x2C,
    kShout = 0x7B
};

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    ENUM_FORM_ID GetFormType() const
    {
        return static_cast<ENUM_FORM_ID>(formType);
    }
};

// src: modding community
class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

// src: modding community
class TESBoundObject : public TESForm {
    int16_t boundMinX, boundMinY, boundMinZ;
    int16_t boundMaxX, boundMaxY, boundMaxZ;
    uint32_t : 32;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: modding community
class BGSKeywordForm {
protected:
    virtual ~BGSKeywordForm();

    const void* keywordInterface;
    const void* keywords;
    uint32_t keywordCount;
};

// src: modding community
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
    struct EffectList {
        BSTArrayHeapAllocator storage;
        BSTArrayBase entries;
    };

    EffectList effects;

public:
    int32_t hostileCount;
};

class TESWordOfPower;
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};

// src: modding community
class BGSMenuDisplayObject {
protected:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject;
};

// src: modding community
class BGSEquipType {
protected:
    virtual ~BGSEquipType();

    const void* equipSlot;
};

// src: modding community
class TESDescription {
protected:
    virtual ~TESDescription();

    uint32_t fileOffset;
    uint32_t descriptionLength;
    void* descriptionText;
};

// src: RTTI
class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription {
public:
    enum VariationID : int {};

    struct Variation {
        TESWordOfPower* word;
        SpellItem* spell;
        float recoveryTime;
    };

    VariationID GetHighestVariation() const;

    Variation variations[3];
};

// src: modding community
class BGSModelMaterialSwap {
protected:
    virtual ~BGSModelMaterialSwap();

    const char* modelName;
    const void* textures;
    const void* materials;
    const void* addons;
    const void* materialSwap;
    uint64_t : 64;
    uint64_t : 64;
};

// src: modding community
class TESIcon {
protected:
    virtual ~TESIcon();

    const char* textureName;
};

// src: modding community
class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();

    EnchantmentItem* formEnchanting;
    uint16_t amount;
};

// src: RTTI
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon,
                      public TESEnchantableForm {
public:
    enum WeaponType : uint8_t { kStaff = 8 };

    struct InstanceData {
        const void* attackSound;
        const void* attackSound2D;
        const void* attackLoopSound;
        const void* attackFailSound;
        const void* idleSound;
        const void* equipSound;
        const void* unequipSound;
        const void* blockBashImpactData;
        const void* impactDataSet;
        const void* npcAmmoList;
        const void* ammo;
        const void* equipSlot;
        const void* effect;
        const void* aimModel;
        const void* zoomData;
        const void* rangedData;
        const void* damageTypes;
        const void* keywords;
        const void* materialSwaps;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint32_t : 32;
        uint16_t : 16;
        uint8_t : 8;
        WeaponType weaponType;
    };

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    InstanceData weaponData;
};

class TBO_InstanceData;

// src: PC_PDB_2019 0x1410b8170
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
};

// src: PC_PDB_2019 0x1410b8170
bool CombatUtilities::IsOffensiveItem(const BGSObjectInstance& arItem)
{
    const TESForm* item = arItem.pObject;
    bool isOffensive = false;
    switch (item->GetFormType()) {
    case kEnchantment:
    case kSpell:
    case kScroll:
        isOffensive = static_cast<const MagicItem*>(item)->hostileCount > 0;
        break;
    case kWeapon: {
        const TESObjectWEAP* weapon = static_cast<const TESObjectWEAP*>(item);
        isOffensive = true;
        if (weapon->weaponData.weaponType == TESObjectWEAP::kStaff) {
            const EnchantmentItem* enchantment = weapon->formEnchanting;
            if (!enchantment || enchantment->hostileCount <= 0) {
                isOffensive = false;
            }
        }
        break;
    }
    case kAmmo:
        isOffensive = true;
        break;
    case kShout: {
        const TESShout* shout = static_cast<const TESShout*>(item);
        const SpellItem* spell = shout->variations[shout->GetHighestVariation()].spell;
        if (!spell) {
            isOffensive = false;
        } else {
            isOffensive = spell->hostileCount > 0;
        }
        break;
    }
    }
    return isOffensive;
}
}   // namespace f4m_1410b8170

// @f4 0x1410b8260
namespace f4m_1410b8260 {
uint8_t FUN_1410b8260(uint64_t arg1)
{
    uint8_t result;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value31 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value31 != 0x2b)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value91 == 0)) {
            const uint32_t value181 = *reinterpret_cast<const uint32_t*>(value91 + 0x110);
            result = (static_cast<uint8_t>((value181 >> 0x17)) & 1);
        } else {
            const uint32_t value301 = *reinterpret_cast<const uint32_t*>(value1 + 0x2a8);
            result = (static_cast<uint8_t>((value301 >> 0x17)) & 1);
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1410b8260

// @f4 0x1410b82a0
namespace f4m_1410b82a0 {
// addr: 0x1410b82a0
// src: reasoned name -- wrapper passing a zeroed byte and a pointer to arg1 to FUN_1410b98c0

void FUN_1410b98c0(void*, void*, void*, void*);

struct Flag_1410b82a0 { char c; };

void FUN_1410b82a0(void* a, void* b)
{
    Flag_1410b82a0 flag = {};
    void* ctx = &a;
    FUN_1410b98c0(a, b, &flag, &ctx);
}
}   // namespace f4m_1410b82a0

// @f4 0x1410b82e0
namespace f4m_1410b82e0 {
struct Value
{
    void*  m_pSelf;    // 0x00
    void** m_ppArg2;   // 0x08
};

struct Flag
{
    unsigned char m_uValue;  // 0x00
};

extern "C" float FUN_1410b9b60(void* self, void* arg2, Flag* flag, Value* value);

float FUN_1410b82e0(void* self, void* arg2)
{
    Flag flag = Flag();
    Value value;
    value.m_pSelf = self;
    value.m_ppArg2 = &arg2;
    return FUN_1410b9b60(self, arg2, &flag, &value);
}
}   // namespace f4m_1410b82e0

// @f4 0x1410b8320
namespace f4m_1410b8320 {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" float FUN_1410b9df0(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
float FUN_1410b8320(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    return FUN_1410b9df0(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace f4m_1410b8320

// @f4 0x1410b8360
namespace f4m_1410b8360 {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" float FUN_1410ba080(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
float FUN_1410b8360(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    return FUN_1410ba080(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace f4m_1410b8360

// @f4 0x1410b83a0
namespace f4m_1410b83a0 {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" void FUN_1410ba390(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
void FUN_1410b83a0(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    FUN_1410ba390(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace f4m_1410b83a0

// @f4 0x1410b83e0
namespace f4m_1410b83e0 {
float FUN_1410ba720(void* apAttacker, void* apTarget, char* arItemFunctor, void*** arRangeFunctor);  // CalculateActorRange<...>  // src: PDB 1.10.155

// CombatUtilities::CalculateItemAttackRange  // src: PDB 1.10.155
float FUN_1410b83e0(void* apAttacker, void* apTarget)
{
    char itemFunctor[1] = {};
    void** rangeFunctor;
    rangeFunctor = &apAttacker;
    return FUN_1410ba720(apAttacker, apTarget, itemFunctor, &rangeFunctor);
}
}   // namespace f4m_1410b83e0

// @f4 0x1410b8420
namespace f4m_1410b8420 {
class TESWorldSpace;

class BGSWorldLocation
{
public:
    float GetDistanceSquared(const BGSWorldLocation& akOther) const;

    float fX;
    float fY;
    float fZ;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR : public TESForm
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR
{
};

struct AttackRangeLambda1
{
    bool bFlag;
};

struct AttackRangeLambda2
{
    explicit AttackRangeLambda2(Actor*& arpAttacker) : rpAttacker(arpAttacker) {}

    Actor*& rpAttacker;
};

float FUN_1410b98c0(Actor* apActor, TESObjectREFR* apTarget, const AttackRangeLambda1& akFirst, const AttackRangeLambda2& akSecond);

struct CheckDistanceProxy
{
    float fDistSq;
    float fRadius;

    CheckDistanceProxy operator+(float afExtra) const
    {
        CheckDistanceProxy res = { fDistSq, fRadius + afExtra };
        return res;
    }

    bool IsWithin() const
    {
        return fDistSq < (fRadius * fRadius);
    }
};

class CombatUtilities
{
public:
    static bool IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget, float afAdditionalRange);
};

// src: PC_PDB_2019 0x1410b8420
bool CombatUtilities::IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget, float afAdditionalRange)
{
    bool bResult = false;
    if (apAttacker && apTarget)
    {
        Actor* pAttacker;
        AttackRangeLambda1 firstLambda = {};
        AttackRangeLambda2 secondLambda(pAttacker);
        pAttacker = apAttacker;

        float fRange = FUN_1410b98c0(apAttacker, apTarget, firstLambda, secondLambda);
        if (fRange > 0.0f)
        {
            BGSWorldLocation kAttackerLocation = apAttacker->GetWorldLocation();
            BGSWorldLocation kTargetLocation = apTarget->GetWorldLocation();
            CheckDistanceProxy proxy = { kAttackerLocation.GetDistanceSquared(kTargetLocation), fRange };
            bResult = (proxy + afAdditionalRange).IsWithin();
        }
    }
    return bResult;
}
}   // namespace f4m_1410b8420

// @f4 0x1410b84e0
namespace f4m_1410b84e0 {
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

class Actor;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Closure of the lambda CalculateDesiredAttackRange passes to the equipped item array's ForEach
// (<lambda_e3ac6f6d84d26a216dd9b9a412f0bc76>): the attacker and the range, by reference.
struct FindMinimumItemRange
{
    Actor*& rpAttacker;
    float& rfRange;
};

class EquippedItemArray
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although objects with destructors
    // are alive across these calls, which under /EHsc means they could not throw.
    BSContainer::ForEachResult ForEach(const FindMinimumItemRange& akFunctor) const throw();
};

class AIProcess
{
public:
    BSSpinLock* FUN_140e7ace0() const;                // AIProcess::GetEquippedItemArray (not in the map): the array's lock
    EquippedItemArray* FUN_140e7ad00() const throw(); // AIProcess::GetEquippedItemArray (not in the map). Q14: throw() as above
};

class CombatInventory
{
public:
    // fOptimalMaxRange (+0x1b8).
    float QOptimalMaxRange() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x1b8); }
};

class CombatController
{
public:
    // The inventory (+0x50).
    CombatInventory* QInventory() const { return *reinterpret_cast<CombatInventory* const*>(reinterpret_cast<const char*>(this) + 0x50); }
};

class Actor : public TESObjectREFR
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    CombatController* QCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x328); }
};

extern float DAT_14371cc40;       // the longest desired attack range
extern const float DAT_142c48d68; // the largest float (FLT_MAX)

class CombatUtilities
{
public:
    static float CalculateDesiredAttackRange(Actor* apAttacker, TESObjectREFR* apTarget);
    // Q14: declared throw() for the bytes, as EquippedItemArray::ForEach above.
    static float GetWeaponReach(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x1410b84e0
float CombatUtilities::CalculateDesiredAttackRange(Actor* apAttacker, TESObjectREFR* apTarget)
{
    float frange = 0.0f;
    frange = DAT_142c48d68;
    if (apAttacker->QCombatController())
        return apAttacker->QCombatController()->QInventory()->QOptimalMaxRange();
    {
        AIProcess* pProcess = apAttacker->QCurrentProcess();
        FindMinimumItemRange kFunctor = { apAttacker, frange };
        BSAutoLock<BSSpinLock> kLock(pProcess->FUN_140e7ace0());
        if (EquippedItemArray* pArray = pProcess->FUN_140e7ad00())
            pArray->ForEach(kFunctor);
    }
    frange = frange >= DAT_142c48d68 ? GetWeaponReach(apAttacker, BGSObjectInstanceT<TESObjectWEAP>(0, 0)) : frange;
    if (frange >= DAT_14371cc40)
        frange = DAT_14371cc40;
    frange += GetAttackerTargetExtents(apAttacker, apTarget);
    return frange;
}
}   // namespace f4m_1410b84e0

// @f4 0x1410b87a0
namespace f4m_1410b87a0 {
// Returns whether the directions from this point to a_first and to a_second are at least 90 degrees apart
// (their dot product is not positive).

struct NiPoint3;

struct __declspec(align(16)) AlignedPoint
{
	AlignedPoint(const NiPoint3& a_point);

	float x;  // 00
	float y;  // 04
	float z;  // 08
};

struct NiPoint3;

struct NiPoint3
{
	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}

	NiPoint3 operator-(const NiPoint3& a_rhs) const { return NiPoint3(x - a_rhs.x, y - a_rhs.y, z - a_rhs.z); }
	bool FUN_1410b87a0(const NiPoint3& a_first, const NiPoint3& a_second) const;

	float x;  // 00
	float y;  // 04
	float z;  // 08
};

inline AlignedPoint::AlignedPoint(const NiPoint3& a_point) : x(a_point.x), y(a_point.y), z(a_point.z) {}

inline float Dot3(const AlignedPoint& a_lhs, const AlignedPoint& a_rhs)
{
	__m128 product = _mm_mul_ps(_mm_load_ps(&a_lhs.x), _mm_load_ps(&a_rhs.x));
	__m128 shuffled = _mm_shuffle_ps(product, product, 0x99);
	product = _mm_add_ss(product, shuffled);
	shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
	product = _mm_add_ss(product, shuffled);
	return _mm_cvtss_f32(product);
}

bool NiPoint3::FUN_1410b87a0(const NiPoint3& a_first, const NiPoint3& a_second) const
{
	AlignedPoint first(a_first - *this);
	AlignedPoint second(a_second - *this);
	return !(Dot3(first, second) > 0.0f);
}
}   // namespace f4m_1410b87a0

// @f4 0x1410b8920
namespace f4m_1410b8920 {
float FUN_142936d50(float x, float y);   // fmodf

extern float DAT_145ad87f0;     // bucket width
extern float DAT_145ad87e8;     // period
extern float DAT_142c4b1a0;     // half
extern float DAT_142c48d60;     // one

int FUN_1410b8920(float angle)
{
    float a = FUN_142936d50(angle + DAT_142c4b1a0 * DAT_145ad87f0, DAT_145ad87e8);
    if (!(a >= 0.0f))
        a += DAT_145ad87e8;
    float scaled = a / DAT_145ad87f0;
    float whole = (float)(int)scaled;
    if (!(scaled - whole >= 0.0f))
        whole -= DAT_142c48d60;
    return (int)whole;
}
}   // namespace f4m_1410b8920

// @f4 0x1410b8aa0
namespace f4m_1410b8aa0 {
struct Point_1410b8aa0
{
    float x, y, z;
};

struct Space_1410b8aa0;

void  FUN_140ca6870(Space_1410b8aa0* space, Point_1410b8aa0* point); // converts the point in place
void* FUN_1410b8990(const Point_1410b8aa0* point, void* first, void* second);

// Converts a copy of the point into the given space and passes it on.
void* FUN_1410b8aa0(const Point_1410b8aa0* point, Space_1410b8aa0* space, void* first, void* second)
{
    Point_1410b8aa0 local;
    local.x = point->x;
    local.y = point->y;
    local.z = point->z;
    FUN_140ca6870(space, &local);
    return FUN_1410b8990(&local, first, second);
}
}   // namespace f4m_1410b8aa0

// @f4 0x1410b8c70
namespace f4m_1410b8c70 {
struct Condition_1410b8c70
{
    uint8_t unk00[2];
    uint8_t kind;  // 0x02
    uint8_t flags; // 0x03, bit 0: expected result, bit 7: disabled
};

struct Subject_1410b8c70
{
    uint8_t unk00[2];
    uint8_t kind; // 0x02
};

typedef bool (*Check_1410b8c70)(Condition_1410b8c70* condition, Subject_1410b8c70* subject);

// Check functions, by condition kind and then subject kind.
extern Check_1410b8c70** DAT_145a5cf50;

struct Holder_1410b8c70
{
    uint32_t FUN_1410b8c70(Condition_1410b8c70* condition);

    Subject_1410b8c70* subject; // 0x00
};

// Returns 0 when the condition is enabled and its check gives the expected result, otherwise 1.
uint32_t Holder_1410b8c70::FUN_1410b8c70(Condition_1410b8c70* condition)
{
    if (!(condition->flags & 0x80))
    {
        bool result = DAT_145a5cf50[condition->kind][subject->kind](condition, subject);
        if (result == static_cast<bool>(condition->flags & 1))
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1410b8c70

// @f4 0x1410b8ce0
namespace f4m_1410b8ce0 {
struct Node_1410b8ce0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410b8ce0* a_node, Node_1410b8ce0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410b8ce0
{
    Node_1410b8ce0* node;
};

uint32_t FUN_1410b8ce0(NodeRef_1410b8ce0* a_this, Node_1410b8ce0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410b8ce0

// @f4 0x1410b8d50
namespace f4m_1410b8d50 {
struct Node_1410b8d50 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1410b8d50)(Node_1410b8d50*, Node_1410b8d50*);
extern PredFn_1410b8d50** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_1410b8d50(Node_1410b8d50** a, Node_1410b8d50* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1410b8d50* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1410b8d50

// @f4 0x1410b8dc0
namespace f4m_1410b8dc0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1410b8dc0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1410b8dc0

// @f4 0x1410b8df0
namespace f4m_1410b8df0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1410b8df0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1410b8df0
