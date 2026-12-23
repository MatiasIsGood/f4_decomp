#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
extern __declspec(thread) bool DAT_146a8d539;
class hknpBSWorld;
class bhkWorld {
  public:
    char worldState[0x60];
    hknpBSWorld *world;
};

extern void FUN_141d6d890(hknpBSWorld const *self);
extern void FUN_141d6d8f0(hknpBSWorld const *self);
extern void FUN_141d6d8b0(hknpBSWorld const *self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    WorldLock(bhkWorld *owner) : mode(Write) {
        if (!DAT_146a8d539) {
            world = owner ? owner->world : 0;
            if (world)
                FUN_141d6d890(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock() {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class NiAVObject {
  public:
    char base[0x30];
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
};
class BGSProjectile {
  public:
    char formState[192];
    struct {
        unsigned char flagsAndType[8];
        float speed;
    } Data;
};
class TESObjectCELL;
class NiUpdateData {
  public:
    float fTime;
    void *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class Projectile;
struct RenderDispatch {
    void (*slots[140])();
    NiAVObject *(*Get3D)(Projectile *);
};
struct ImpactData {
    NiPoint3 kLocation, kNormal;
};
struct ImpactArray : BSTArrayHeapAllocator, BSTArrayBase {};
class Projectile : public TESObjectREFR {
  public:
    ImpactArray ImpactsA;
    NiAVObject *Get3D() {
        // The primary virtual table has the scene getter at slot 140.
        return (*reinterpret_cast<RenderDispatch **>(this))->Get3D(this);
    }
};
class GrenadeProjectile : public Projectile {
  public:
    bool ProcessBounce();
};
extern bool FUN_141d70f30(NiAVObject *, bool, bool);
extern void FUN_141ba3be0(NiAVObject *, NiUpdateData &);

extern const unsigned *DAT_145c0a2f0;

static __forceinline float InverseLength(const NiPoint3 &v) {
    union FloatBits { float value; unsigned bits; } length;
    length.value = v.Dot(v);
    if (!length.bits)
        return 0.0f;
    short exponent = static_cast<short>((length.bits >> 23) - 127);
    unsigned mantissa = length.bits & 0x7fffff;
    if (exponent & 1)
        mantissa |= 0x800000;
    unsigned index = mantissa >> 16;
    int half = exponent >> 1;
    unsigned rootExponent = static_cast<unsigned>((half + 127) << 23);
    length.bits = DAT_145c0a2f0[index] | rootExponent;
    return 1.0f / length.value;
}

// @f4-second-body 0x140df4090
void FUN_140df4090(NiPoint3 &v) {
    v *= InverseLength(v);
}

extern BGSProjectile *FUN_140fce280(const Projectile *);
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *);
extern void FUN_141d8cee0(NiAVObject *, const NiPoint3 &, bool);
// src: PC_PDB_2019 0x140fb9600
bool GrenadeProjectile::ProcessBounce() {
    if (ImpactsA.size) {
        NiAVObject *object = Get3D();
        ImpactData &impact = *static_cast<ImpactData *>(ImpactsA.data);
        FUN_141d70f30(object, true, false);
        object->m_kLocal.m_Translate = impact.kLocation + impact.kNormal * object->m_kWorldBound.m_fRadius;
        NiUpdateData UpdateData;
        FUN_141ba3be0(object, UpdateData);
        NiPoint3 reflectedVelocity = NiPoint3::ZERO;
        const NiPoint4::NiPoint4Struct &col = object->m_kWorld.m_Rotate.m_pEntry[1].v;
        const NiPoint3 axis(col.x, col.y, col.z);
        NiPoint3 accum = axis * -1.0f;
        FUN_140df4090(accum);
        FUN_140df4090(impact.kNormal);
        reflectedVelocity = (impact.kNormal * impact.kNormal.Dot(accum) - accum) * 2.0f + accum;
        reflectedVelocity *= FUN_140fce280(this)->Data.speed;
        WorldLock lock(FUN_1403b49a0(pParentCell));
        FUN_141d8cee0(object, reflectedVelocity, true);
    }
    return true;
}
