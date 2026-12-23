// src/f4staging/f4blk_140c60000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140c65ca0
namespace f4m_140c65ca0 {
// Applies a hit impulse to the rigid body struck at a Havok contact point, pushing it away
// from a centre point with a strength derived from the attacker's settings.

extern const __m128 DAT_142d2ffe0;
extern const __m128 DAT_142d2fff0;
extern const __m128 DAT_142d30010;
extern float DAT_143786ff8;
extern float DAT_14372d328;
extern float DAT_14372d538;
extern float DAT_14372d5e0;
extern float DAT_145a6a510;
extern const float DAT_142c4b190;
extern const float DAT_142c48d60;
extern const float DAT_142c4b1a0;

struct ImpulsePoint
{
    float x, y, z;

    float Unitize()
    {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > DAT_142c4b190) {
            const float inverse = DAT_142c48d60 / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            length = 0.0f;
        }
        return length;
    }
};

union ImpulseVector
{
    __m128 quad;
    struct { float x, y, z, w; };
};

struct ContactPoint
{
    __m128 position;      // 0x00
    __m128 normal;        // 0x10
    float distance;       // 0x20
    uint32_t shapeKey;    // 0x24
    void* bodyA;          // 0x28
    void* bodyB;          // 0x30
    void* collidable;     // 0x38
    uint64_t bodyKey;     // 0x40
};

struct ImpulseBody
{
    void* vtable;         // 0x00
    void* world;          // 0x08
    void* owner;          // 0x10
};

int32_t FUN_14006d230(void* settings);
float FUN_140665e10(int32_t skill, int32_t magnitude, float distance, int32_t mode, int32_t flags);
ImpulseBody* FUN_141d7f2f0(void* space, const uint64_t* key);
float FUN_141d803e0(ImpulseBody* body);
void FUN_141d710f0(void* owner, bool activate, bool force, uint32_t flags);
void FUN_141d7fe00(ImpulseBody* body, const ImpulseVector* impulse);

static inline float GetComponent(const __m128& vector, const __m128& mask)
{
    const __m128 masked = _mm_and_ps(mask, vector);
    const __m128 pair = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair));
}

void FUN_140c65ca0(void* self, ContactPoint* contact, void* space, const ImpulsePoint* center,
                   void* settings, float skill)
{
    const __m128 position = contact->position;
    ImpulsePoint direction;
    direction.x = GetComponent(position, DAT_142d2ffe0) * DAT_143786ff8 - center->x;
    direction.y = GetComponent(position, DAT_142d2fff0) * DAT_143786ff8 - center->y;
    direction.z = GetComponent(position, DAT_142d30010) * DAT_143786ff8 - center->z;
    const float distance = direction.Unitize();

    const float magnitudeScale = DAT_14372d328;
    const int32_t magnitude = static_cast<int32_t>(FUN_14006d230(settings) * magnitudeScale);
    float strength = FUN_140665e10(static_cast<int32_t>(skill), magnitude, distance, 0, 0);
    if (strength > 0.0f) {
        if (strength > DAT_14372d538)
            strength = DAT_14372d538;
        strength *= DAT_14372d5e0;
        direction.z += DAT_142c4b1a0;
        direction.x *= strength;
        direction.y *= strength;
        direction.z *= strength;
        direction.x *= DAT_145a6a510;
        direction.y *= DAT_145a6a510;
        direction.z *= DAT_145a6a510;
        ImpulseVector impulse;
        impulse.x = direction.x;
        impulse.y = direction.y;
        impulse.z = direction.z;
        impulse.w = 0.0f;
        if (space) {
            ImpulseBody* body = FUN_141d7f2f0(space, &contact->bodyKey);
            const float scale = FUN_141d803e0(body);
            const bool activate = true;
            impulse.quad = _mm_mul_ps(impulse.quad, _mm_load1_ps(&scale));
            FUN_141d710f0(body->owner, activate, activate, 0);
            FUN_141d7fe00(body, &impulse);
        }
    }
}
}   // namespace f4m_140c65ca0

// @f4 0x140c65f00
namespace f4m_140c65f00 {
class ActorValueInfo;
class ActorValue {
public:
    char actorValues[0xd8];
    ActorValueInfo *pHEALTH;
};
template <class T> class BSTSingletonImplicit {
public:
    static T &QInstance();
};
class EffectSetting : public TESForm {
public:
    struct EffectSettingData {
        unsigned iFlags;
        char effectParameters[0x68 - sizeof(unsigned)];
        ActorValueInfo *pPrimaryAV;
        bool HasFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    };
    char formComponents[0x70 - sizeof(TESForm)];
    EffectSettingData data;
};
class MagicItem : public TESForm {
public:
    char spellComponents[0xb0 - sizeof(TESForm)];
    int iHostileCount;
};
class ActiveEffect {
public:
    char effectState[0x48];
    MagicItem *pSpell;
    char effectData[0x7c - 0x50];
    float fDuration;
    EffectSetting *QEffectSetting() const;
    float GetMagnitude() const;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T *pPtr;
    T *operator->() const { return pPtr; }
};
template <class T> class BSTArrayIterator {
public:
    T *current;
    BSTArrayIterator(T *ptr) : current(ptr) {}
    BSTArrayIterator(const BSTArrayIterator &rhs) : current(rhs.current) {}
    T &operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator &rhs) const { return current != rhs.current; }
    BSTArrayIterator &operator++() { ++current; return *this; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() const { return empty() ? 0 : static_cast<T *>(this->data); }
    BSTArrayIterator<T> end() const { return empty() ? 0 : static_cast<T *>(this->data) + size; }
};
class ActiveEffectList {
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;
    unsigned char ucIterating;
};
class MagicTarget {
public:
    struct VTable {
        void (*baseMethods[7])();
        ActiveEffectList *(*GetActiveEffectList)(MagicTarget *);
    };
    VTable *vtable;
};
class Actor;
class NiAVObject;
class TESObjectREFR : public TESForm {
public:
    struct VTable {
        void (*baseMethods[125])();
        MagicTarget *(*GetMagicTarget)(TESObjectREFR *);
        void (*referenceMethods[14])();
        NiAVObject *(*Get3D)(TESObjectREFR *);
    };
    const VTable *Methods() const { return *reinterpret_cast<const VTable *const *>(this); }
    float GetHealth() const;
    Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
    float DifficultyLevelAdjustHealthModifier(float afValue);
};
inline Actor *TESObjectREFR::AsActor() {
    return cFormType == 65 ? static_cast<Actor *>(this) : 0;
}
extern Actor *DAT_1459d6fd0;
inline float ClampDuration(float value, float lo, float hi) {
    if (lo > value) return lo;
    if (hi < value) return hi;
    return value;
}
class MagicCaster {
public:
    struct VTable {
        void (*baseMethods[13])();
        Actor *(*GetCasterAsActor)(const MagicCaster *);
    };
    VTable *vtable;
    bool CheckWillKill(TESObjectREFR *apTarget, MagicItem *apSpell);
};

// src: PC_PDB_2019 0x140c65f00
bool MagicCaster::CheckWillKill(TESObjectREFR *apTarget, MagicItem *apSpell) {
    if (apTarget && apSpell && apTarget->AsActor() && apTarget->Methods()->Get3D(apTarget) &&
        apSpell->iHostileCount > 0) {
        Actor *actor = apTarget->AsActor();
        MagicTarget *target = apTarget->Methods()->GetMagicTarget(apTarget);
        float health = apTarget->GetHealth();
        float totalDamage = 0.0f;
        if (target) {
            ActiveEffectList *list = target->vtable->GetActiveEffectList(target);
            if (list) {
                ++list->ucIterating;
                for (auto it = list->DataA.begin(), end = list->DataA.end(); it != end; ++it) {
                    const BSTSmartPointer<ActiveEffect> &effect = *it;
                    if (!effect.pPtr || effect->pSpell != apSpell) continue;
                    ActorValueInfo *primary = effect->QEffectSetting()->data.pPrimaryAV;
                    if (BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH != primary ||
                        !effect->QEffectSetting()->data.HasFlag(2) || effect->QEffectSetting()->data.HasFlag(1)) continue;
                    float magnitude = effect->GetMagnitude();
                    float duration = effect->fDuration;
                    if (duration > 0) {
                        magnitude *= ClampDuration(duration, 0.0f, 4.0f);
                    }
                    totalDamage += magnitude;
                }
                --list->ucIterating;
            }
        }
        if (actor) {
            bool adjust = actor == DAT_1459d6fd0;
            if (!adjust) {
                Actor *caster = vtable->GetCasterAsActor(this);
                adjust = caster && caster == DAT_1459d6fd0;
            }
            if (adjust) totalDamage = actor->DifficultyLevelAdjustHealthModifier(totalDamage);
        }
        if (totalDamage >= health) return true;
    }
    return false;
}
}   // namespace f4m_140c65f00
