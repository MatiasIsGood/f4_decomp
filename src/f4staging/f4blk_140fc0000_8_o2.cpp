// src/f4staging/f4blk_140fc0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "NiTransform.h"
#include "BSHandleRefObject.h"
#include "NiMatrix3.h"
#include <math.h>

// @f4 0x140fc80e0
namespace f4m_140fc80e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc80e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc80e0

// @f4 0x140fc8130
namespace f4m_140fc8130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc8130(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fc8130

// @f4 0x140fc81b0
namespace f4m_140fc81b0 {
struct Object;
struct Owner;
Owner* FUN_140fd98f0(Object* object);
void FUN_140fde780(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140fc81b0(Object* object)
{
    FUN_140fde780(FUN_140fd98f0(object), object);
}
}   // namespace f4m_140fc81b0

// @f4 0x140fc81e0
namespace f4m_140fc81e0 {
struct Object;
struct Owner;
Owner* FUN_140fd98f0(Object* object);
void FUN_140fdf230(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140fc81e0(Object* object)
{
    FUN_140fdf230(FUN_140fd98f0(object), object);
}
}   // namespace f4m_140fc81e0

// @f4 0x140fc8210
namespace f4m_140fc8210 {
// Minimal stand-ins for engine types not yet modelled in the shared headers.
// src: Havok Content Tools 2012.1.0
struct hkVector4f {
    __m128 v;
};

struct hknpBodyId {
    unsigned int m_id;
};

struct hknpCollisionResult {
    hkVector4f m_position;                       // 0x00
    hkVector4f m_normal;                         // 0x10
    float m_fraction;                            // 0x20
    unsigned char m_pad0[4];                     // 0x24
    struct BodyInfo {
        hknpBodyId m_bodyId;                     // 0x00
        unsigned short m_triggerBodyIndex;       // 0x04
        unsigned short m_pad0;                   // 0x06
        unsigned int m_shapeKey;                 // 0x08
        unsigned int m_collisionFilter;          // 0x0c
        unsigned int m_pad1[2];                  // 0x10
    };
    BodyInfo m_queryBodyInfo;                    // 0x28
    BodyInfo m_hitBodyInfo;                      // 0x40
    int m_queryType;                             // 0x58
    unsigned int m_hitResult;                    // 0x5c
};

struct hknpRayCastQueryResult {
    hknpCollisionResult m_result;
};

struct hknpShapeCastQueryResult {
    hknpCollisionResult m_result;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();                    // 0x1414b2500
    void releaseReadAccess();                    // 0x1414b2640
    unsigned char m_pad[8];
};

struct hknpBodyTagEntry {
    unsigned char m_pad[0x10];
    bool m_isTrigger;
    unsigned char m_pad2[80 - 0x11];
};

struct hknpDispatchTable {
    unsigned char m_pad[0x28];
    hknpBodyTagEntry* m_bodyTags;                // 0x28
};

struct hknpWorld {
    unsigned char m_pad0[0x5c8];
    hknpDispatchTable* m_dispatchTable;          // 0x5c8
    unsigned char m_pad1[0x690 - 0x5d0];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class bhkWorld {
public:
    unsigned char m_pad0[0x60];
    hknpWorld* m_pWorld;                         // 0x60
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();                   // 0x1403b49a0
};

class TESObjectREFR {
public:
    unsigned char m_pad0[0xb8];
    TESObjectCELL* pParentCell;                  // 0xb8
};

namespace bhkUtilFunctions {
bool IsRaycastResultBackfaceHit(hknpRayCastQueryResult const& aResult, bhkWorld const& aWorld);    // 0x141d8d220
bool IsShapecastResultBackfaceHit(hknpShapeCastQueryResult const& aResult, bhkWorld const& aWorld); // 0x141d8d5e0
}

extern __m128 DAT_145ad6f50;                     // __m128 vHk2BSScaleSC

struct NiPoint3A {
    __m128 v;
};

namespace Projectile {
struct ImpactCreation {
    NiPoint3A ContactPoint;                      // 0x00
    NiPoint3A ContactNormal;                     // 0x10
    TESObjectREFR* pCollidee;                    // 0x20
    unsigned int CollisionFilter;                // 0x28
    hknpBodyId CollisionBodyId;                  // 0x2c
    unsigned int iCollisionShapeKey;             // 0x30
    volatile bool bSpellCast;                    // 0x34
    bool bBackface;                              // 0x35
    unsigned char bTrigger;                      // 0x36

    ImpactCreation(TESObjectREFR* apCollidee, hknpCollisionResult const& arResult, bool abSpellCast);
};
} // namespace Projectile

// src: PC_PDB_2019 0x140fc8210
Projectile::ImpactCreation::ImpactCreation(TESObjectREFR* apCollidee, hknpCollisionResult const& arResult, bool abSpellCast)
{
    int bTriggerHit = 0;
    bhkWorld* pWorld;

    pCollidee = apCollidee;
    CollisionFilter = 0;
    bSpellCast = abSpellCast;
    ContactPoint.v = _mm_mul_ps(arResult.m_position.v, DAT_145ad6f50);
    ContactNormal.v = arResult.m_normal.v;

    if (apCollidee != nullptr && apCollidee->pParentCell != nullptr) {
        pWorld = apCollidee->pParentCell->GetHavokWorld();
        if (pWorld != nullptr) {
            hknpWorld* pInternalWorld = pWorld->m_pWorld;
            if (pInternalWorld != nullptr) {
                hknpThreadSafetyCheck& check = pInternalWorld->m_threadSafetyCheck;
                check.acquireReadAccess();
                hknpDispatchTable* pTable = pInternalWorld->m_dispatchTable;
                check.releaseReadAccess();
                unsigned short bodyIndex = arResult.m_hitBodyInfo.m_triggerBodyIndex;
                if (pTable->m_bodyTags[bodyIndex].m_isTrigger)
                    bTriggerHit = 1;
            }
        }
    } else {
        pWorld = nullptr;
    }

    bTrigger = bTriggerHit;

    if (pWorld != nullptr) {
        if (arResult.m_queryType == 1)
            bBackface = bhkUtilFunctions::IsRaycastResultBackfaceHit(
                reinterpret_cast<hknpRayCastQueryResult const&>(arResult), *pWorld);
        else if (arResult.m_queryType == 2)
            bBackface = bhkUtilFunctions::IsShapecastResultBackfaceHit(
                reinterpret_cast<hknpShapeCastQueryResult const&>(arResult), *pWorld);
    }

    CollisionFilter = arResult.m_hitBodyInfo.m_collisionFilter;
    iCollisionShapeKey = arResult.m_hitBodyInfo.m_shapeKey;
    CollisionBodyId = arResult.m_hitBodyInfo.m_bodyId;
}
}   // namespace f4m_140fc8210

// @f4 0x140fc8320
namespace f4m_140fc8320 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140fc8320_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140fc8320_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141dbcde0(uint64_t);

struct ObservedLayout1 {
    uint8_t unknown0[40];
    uint64_t field28;
    uint8_t unknown30[16];
    uint64_t field40;
};

void FUN_140fc8320(const ObservedLayout1* typed1)
{
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0x18));
    if (!(value171 == 0xffffffffffffffffULL)) {
        FUN_141dbcde0((reinterpret_cast<uintptr_t>(typed1) + 0x18));
    }
    const uint64_t value281 = typed1->field40;
    if (!(value281 == 0)) {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue371 != 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<DispatchInterface140fc8320_2e*>(value281)->Invoke();
        }
    }
    const uint64_t value491 = typed1->field28;
    if (!(value491 == 0)) {
        const uint32_t atomicValue581 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value491)->value));
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value491);
            reinterpret_cast<DispatchInterface140fc8320_43*>(value491)->Invoke();
        }
    }
}
}   // namespace f4m_140fc8320

// @f4 0x140fc8680
namespace f4m_140fc8680 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ImpactData;

struct ImpactData
{
    void LoadGame(void* apLoadGameBuffer);
    uint8_t pad0[0xc];
    unsigned char mc; // +0xc
    uint8_t padd[0x13];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x3];
    unsigned char m3c; // +0x3c
    uint8_t pad3d[0xb];
    unsigned char m48; // +0x48
    uint8_t pad49[0x3];
    unsigned char m4c; // +0x4c
    uint8_t pad4d[0x3];
    unsigned char m50; // +0x50
    uint8_t pad51[0x3];
    unsigned char m54; // +0x54
    uint8_t pad55[0x1];
    unsigned char m56; // +0x56
    uint8_t pad57[0x1];
    unsigned char m58; // +0x58
    unsigned char m59; // +0x59
    unsigned char m5a; // +0x5a
    unsigned char m5b; // +0x5b
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436eafa0[];
void* FUN_140009f10(void*, void*);
void* FUN_140152c90(int);
void* FUN_140d06bc0(void*, void*);
void* FUN_140d06e20(void*, void*, int, int);
void* FUN_142936c62(void*, int, void*, void*, int);

// src: PC_PDB_2019 0x140fc8680
void ImpactData::LoadGame(void* apLoadGameBuffer)
{
    FUN_140d06e20(apLoadGameBuffer, this, 4 + 8, 4);
    FUN_140d06e20(apLoadGameBuffer, &this->mc, 4 + 8, 4);
    void* result4;
    {
        int tmp;
        tmp = 0;
        FUN_140d06bc0(apLoadGameBuffer, &tmp);
        result4 = FUN_140152c90(tmp);
    }
    void* result5 = FUN_142936c62(result4, 0, DAT_1436cb140, DAT_1436eafa0, 0);
    this->m30 = result5;
    FUN_140d06e20(apLoadGameBuffer, &this->m38, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &this->m58, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &this->m54, 2, 2);
    FUN_140d06e20(apLoadGameBuffer, &this->m56, 2, 2);
    FUN_140009f10(apLoadGameBuffer, &this->m20);
    FUN_140d06e20(apLoadGameBuffer, &this->m3c, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &this->m48, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &this->m59, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &this->m4c, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &this->m5a, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &this->m5b, 1, 1);
    FUN_140d06e20(apLoadGameBuffer, &this->m50, 4, 4);
}
}   // namespace f4m_140fc8680

// @f4 0x140fc8b50
namespace f4m_140fc8b50 {
extern uint32_t DAT_1438cce04;

struct TESObjectREFR;

// Handle naming a reference; created through the handle table.
struct ReferenceHandle
{
    uint32_t value;

    ReferenceHandle() {}
    explicit ReferenceHandle(TESObjectREFR* reference);
};

void FUN_140d21bd0(ReferenceHandle* handle, TESObjectREFR* reference);

// Three-component float vector (NiPoint3 layout).
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

// One tracked point: an id and a position.
struct TrackedPoint
{
    uint32_t id;
    Point3 position;  // 0x04

    void Set(uint32_t newId, float x, float y, float z)
    {
        id = newId;
        position.x = x;
        position.y = y;
        position.z = z;
    }

    TrackedPoint& operator=(const TrackedPoint& other)
    {
        Set(other.id, other.position.x, other.position.y, other.position.z);
        return *this;
    }
};

// The reference's tracked points.
struct TrackedPoints
{
    uint8_t pad00[0x30];
    TrackedPoint points[3];  // 0x30
};

// Placed reference; slot 140 returns its tracked points, and the handle count sits at 0x28.
struct TESObjectREFR
{
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual TrackedPoints* GetTrackedPoints();  // slot 140

    uint8_t pad08[0x20];
    uint32_t handleRefCount;  // 0x28
};

// Creates a handle for the reference; a reference no handle points at gets the invalid handle.
inline ReferenceHandle::ReferenceHandle(TESObjectREFR* reference)
{
    if (reference && (reference->handleRefCount & 0x3ff) == 0)
        value = DAT_1438cce04;
    else
        FUN_140d21bd0(this, reference);
}

class TrackedPointsCache
{
public:
    TrackedPoint points[3];
    ReferenceHandle reference;  // 0x30
    uint32_t pad34;

    TrackedPointsCache* FUN_140fc8b50(TESObjectREFR* source);
};

// Constructor: records a handle to the source and copies its tracked points.
TrackedPointsCache* TrackedPointsCache::FUN_140fc8b50(TESObjectREFR* source)
{
    reference.value = 0;
    pad34 = 0;
    reference = ReferenceHandle(source);
    TrackedPoints* tracked = source->GetTrackedPoints();
    if (tracked)
    {
        for (int i = 0; i < 3; ++i)
            points[i] = tracked->points[i];
    }
    return this;
}
}   // namespace f4m_140fc8b50

// @f4 0x140fc8c20
namespace f4m_140fc8c20 {
extern void FUN_14018a1b0(float *sine, float *cosine, float radians);
extern const __m128 DAT_142c5aeb0, DAT_142c86a60;
extern const __m128 DAT_142c48f50;
struct RotationMatrix {
    __m128 x, y, z, w;
    static RotationMatrix aroundX(float angle) {
        RotationMatrix matrix;
        float sinAngle, cosAngle;
        FUN_14018a1b0(&sinAngle, &cosAngle, angle);
        __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
        __m128 yAxis = _mm_shuffle_ps(c, s, 0xc3);
        matrix.x = DAT_142c5aeb0;
        matrix.y = yAxis;
        matrix.z = _mm_mul_ps(_mm_shuffle_ps(yAxis, yAxis, 0xd8), DAT_142c86a60);
        matrix.w = DAT_142c48f50;
        return matrix;
    }
};

struct PackedRow {
    __m128 lanes;
    PackedRow() {}
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

struct PackedBasis {
    PackedRow x, y, z;
    void set(const RotationMatrix &basis) {
        _mm_store_ps(x.lanes.m128_f32, basis.x);
        _mm_store_ps(y.lanes.m128_f32, basis.y);
        _mm_store_ps(z.lanes.m128_f32, basis.z);
    }
    NiMatrix3 operator*(const NiMatrix3 &base) const {
        NiMatrix3 result;
        PackedRow basex = _mm_load_ps(base.m_pEntry[0].m_pt);
        PackedRow basey = _mm_load_ps(base.m_pEntry[1].m_pt);
        PackedRow basez = _mm_load_ps(base.m_pEntry[2].m_pt);
        PackedRow xx = basex * x.splat<0>();
        _mm_store_ps(result.m_pEntry[0].m_pt, (basey * x.splat<1>() + xx + basez * x.splat<2>()).lanes);
        PackedRow yx = basex * y.splat<0>();
        _mm_store_ps(result.m_pEntry[1].m_pt, (basey * y.splat<1>() + yx + basez * y.splat<2>()).lanes);
        PackedRow zx = basex * z.splat<0>();
        _mm_store_ps(result.m_pEntry[2].m_pt, (zx + basey * z.splat<1>() + basez * z.splat<2>()).lanes);
        return result;
    }
};

static inline void StoreRow(NiPoint4 &dest, const NiPoint4 &row) {
    dest.v.x = row.v.x;
    dest.v.y = row.v.y;
    dest.v.z = row.v.z;
    dest.v.w = row.v.w;
}

static inline void StoreRotation(NiMatrix3 &rotation, const NiMatrix3 &basis) {
    for (int i = 0; i < 3; ++i)
        StoreRow(rotation.m_pEntry[i], basis.m_pEntry[i]);
}

struct ProjectileNode {
    char sceneState[0x30];
    NiTransform m_kLocal;
};
class Projectile;
// The scene node getter is virtual slot 140.
struct ProjectileMethods {
    void *referenceMethods[140];
    ProjectileNode *(*Get3D)(Projectile *);
};
class Projectile {
  public:
    ProjectileMethods *methods;
    char formData[0x18];
    BSHandleRefObject references;
    char projectileState[0x1e8];
    float fPower;
    class WobbleControl;
};
extern float DAT_145b5b6d0;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> ProjectileHandle;
template <class T> class NiPointer {
  public:
    T *m_pObject;
};
// The resolver writes one pointer. Update releases the acquired reference at the common exit.
extern bool FUN_140c69b80(ProjectileHandle &, NiPointer<Projectile> &);
class Projectile::WobbleControl {
  public:
    bool Update();
    NiMatrix3 OriginalRotation;
    ProjectileHandle hProjectile;
    float fElapsedTime;
    bool CalcWobble(float afPower, float &arfWobbleOut) const;
};

// src: PC_PDB_2019 0x140fc8c20
bool Projectile::WobbleControl::Update() {
    NiPointer<Projectile> spprojectile = {0};
    FUN_140c69b80(hProjectile, spprojectile);
    bool rotated = false;
    if (spprojectile.m_pObject) {
        Projectile *target = spprojectile.m_pObject;
        fElapsedTime += DAT_145b5b6d0;
        ProjectileMethods *methods = target->methods;
        float fwobbleX = 0;
        ProjectileNode *node = methods->Get3D(target);
        if (node) {
            if (CalcWobble(target->fPower, fwobbleX)) {
                rotated = true;
                PackedBasis rot;
                rot.set(RotationMatrix::aroundX(-fwobbleX));
                StoreRotation(node->m_kLocal.m_Rotate, rot * OriginalRotation);
            } else {
                rotated = false;
            }
        } else {
            rotated = false;
        }
        target->references.DecRefCount();
    }
    return rotated;
}
}   // namespace f4m_140fc8c20

// @f4 0x140fc8ed0
namespace f4m_140fc8ed0 {
extern const float DAT_1436e2478;
extern const float DAT_1436e2460;
extern const float DAT_1436e2490;
extern const float DAT_1436e24a8;
extern const float DAT_1437b2e58;   // 2*pi

class Projectile;
struct NiMatrix3 { float entry[3][4]; };
class Projectile {
public:
    class WobbleControl {
    public:
        bool CalcWobble(float afPower, float& arfWobbleOut) const;
        NiMatrix3 OriginalRotation;   // 00
        uint32_t hProjectile;         // 30
        float fElapsedTime;           // 34
        uint64_t unk38;
    };
};

// src: PC_PDB_2019 0x140fc8ed0
bool Projectile::WobbleControl::CalcWobble(float afPower, float& arfWobbleOut) const {
    float fT;
    if (afPower > 0.0f)
        fT = fElapsedTime / (DAT_1436e2478 * afPower);
    else
        fT = 1.0f;
    float fAmp = (1.0f - fT) / (DAT_1436e2460 + fT) * (DAT_1436e2490 * afPower) * DAT_1436e2460;
    bool bWobble = fAmp > 0.0f;
    arfWobbleOut = bWobble ? sinf(fElapsedTime / DAT_1436e24a8 * DAT_1437b2e58) * fAmp : 0.0f;
    return bWobble;
}
}   // namespace f4m_140fc8ed0
