// src/f4staging/f4blk_140630000_0_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include <math.h>

// @f4 0x140630c70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_140630c70 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class NiAVObject;
class hknpShape;
class hknpThreadSafetyCheck
{
};
extern void FUN_1414b2500(hknpThreadSafetyCheck*);
extern void FUN_1414b2640(hknpThreadSafetyCheck*);
struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant>
{
};
struct CollisionFilterInfo
{
    unsigned bits;
    unsigned group() const { return bits >> 16; }
    unsigned layer() const { return bits & 0x7f; }
    bool isCharacter() const
    {
        unsigned id = layer();
        return id == 8 || id == 32 || id == 33;
    }
    bool hasGroup17() const { return (bits & 0x1f00) == 0x1100; }
};
class hknpBody
{
  public:
    hkVector4f m_transform[4];
    unsigned m_flags;
    CollisionFilterInfo m_collisionFilterInfo;
    const hknpShape* m_shape;
    char m_aabb[16];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    char bodyData[0x90 - 0x6c];
};
class hknpMotion
{
  public:
    hkVector4f m_centerOfMassAndMassFactor, m_orientation;
    hkHalf m_inverseInertia[4];
    char velocityData[0x80 - 0x28];
    hkSimdFloat32 getInverseMass() const
    {
        hkVector4f inertia;
        inertia.load<4>(m_inverseInertia);
        return inertia.getComponent<3>();
    }
    hkSimdFloat32 getMass() const
    {
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return mass;
    }
};
class hknpWorld
{
  public:
    char worldSettings[0x20];
    hknpBody* bodies;
    char bodyManager[0xe0 - 0x28];
    hknpMotion* motions;
    char motionManager[0x690 - 0xe8];
    hknpThreadSafetyCheck threadSafety;
    struct ReadAccess
    {
        hknpThreadSafetyCheck* check;
        ReadAccess(hknpThreadSafetyCheck* object) : check(object) { FUN_1414b2500(check); }
        ~ReadAccess() { FUN_1414b2640(check); }
    };
    hknpThreadSafetyCheck* access() { return &threadSafety; }
    const hknpBody& getBody(hknpBodyId id)
    {
        ReadAccess lock(access());
        const hknpBody& result = bodies[int(id.value())];
        return result;
    }
    const hknpMotion& getMotion(hknpMotionId id)
    {
        ReadAccess lock(access());
        const hknpMotion& result = motions[int(id.value())];
        return result;
    }
};
struct hknpEventHandlerInput
{
    hknpWorld* m_world;
};
struct hknpEvent
{
    unsigned header[2];
};
struct hknpStreamContactJacobian
{
    unsigned short flags;
    unsigned char m_numContactPoints;
};
struct ManifoldHeader
{
    char solverData[16];
    unsigned shapeKey[2];
    char materialData[4];
    unsigned char m_numContactPoints;
    char properties[19];
};
namespace hknpStreamContactSolverTypes
{
struct JacModMfoldData
{
    unsigned shapeKey[2];
};
struct JacModHdr;
}
extern hknpStreamContactSolverTypes::JacModHdr* FUN_1416b2a20(const hknpStreamContactJacobian*);
// The stream returns the two shape keys in the first fields of its manifold data.
extern hknpStreamContactSolverTypes::JacModMfoldData* FUN_1416b2aa0(
    const hknpStreamContactSolverTypes::JacModHdr*);
class hknpContactSolverEvent : public hknpEvent
{
  public:
    hknpBodyId m_bodyIds[2];
    union {
        const ManifoldHeader* manifolds;
        const hknpStreamContactJacobian* stream;
    } m_contactJacobian;
    unsigned char m_manifoldIndex, m_contactSolverType;
    char solverStatus[0x30 - 0x1a];
};
struct hknpContactImpulseEvent : hknpContactSolverEvent
{
    float m_contactImpulses[4];
    unsigned getShapeKey(int body) const
    {
        if (m_contactSolverType == 1)
            return m_contactJacobian.manifolds[m_manifoldIndex].shapeKey[body];
        return FUN_1416b2aa0(FUN_1416b2a20(m_contactJacobian.stream))->shapeKey[body];
    }
};
class bhkNPCollisionObject
{
  public:
    static bhkNPCollisionObject* Getbhk(const hknpBody&);
    char collisionData[16];
    NiAVObject* target;
    NiAVObject* GetTarget() const { return target; }
};
extern TESObjectREFR* FUN_140408580(NiAVObject*);
class GrenadeProjectile : public TESObjectREFR
{
};
// The primary table supplies the two type tests at slots 182 and 199.
struct ReferenceQueries
{
    void* formMethods[182];
    void* (*AsProjectile)(TESObjectREFR*);
    void* projectileMethods[16];
    bool (*IsGrenade)(TESObjectREFR*);
};
static inline const ReferenceQueries* queries(TESObjectREFR* ref)
{
    return *reinterpret_cast<const ReferenceQueries* const*>(ref);
}
template <class T> class NiPointer
{
  public:
    T* m_pObject;
    explicit NiPointer(T* object) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

struct BGSCollisionSoundEvent
{
    unsigned materialA, materialB;
    NiPoint3 position;
    float velocity;
};
struct ImpactEvents
{
    char manager[16];
    struct Sink
    {
        virtual ~Sink();
        virtual void Notify(const BGSCollisionSoundEvent&, void*);
    } sink;
};
extern ImpactEvents* DAT_1459da120;
extern const float DAT_143717f94;
extern const hkVector4f DAT_1459db5f0;
extern void FUN_1416dbd90(const hknpContactSolverEvent*, hknpWorld*, hkcdManifold4*);
extern unsigned FUN_141d8c310(const hknpShape*, unsigned);

extern void FUN_140fb92b0(GrenadeProjectile*, const hknpContactImpulseEvent&, const NiPoint3A&,
                          const NiPoint3A&);
class FOCollisionListener
{
  public:
    void OnContactImpulseEvent(const hknpEventHandlerInput&, const hknpEvent&);

  protected:
    void StoreObjectDamageHelper(float, bhkNPCollisionObject*, bhkNPCollisionObject*, TESObjectREFR*,
                                 TESObjectREFR*);
};
// src: PC_PDB_2019 0x140630c70
void FOCollisionListener::OnContactImpulseEvent(const hknpEventHandlerInput& input, const hknpEvent& event)
{
    const hknpContactImpulseEvent& evt = static_cast<const hknpContactImpulseEvent&>(event);
    hkcdManifold4 manifold;
    FUN_1416dbd90(&evt, input.m_world, &manifold);
    hkVector4f sum;
    sum.setZero();
    float total = 0;
    for (int i = 0; i < (evt.m_contactSolverType == 1
                             ? int(evt.m_contactJacobian.manifolds[evt.m_manifoldIndex].m_numContactPoints)
                             : int(evt.m_contactJacobian.stream->m_numContactPoints));
         ++i)
    {
        float impulse = evt.m_contactImpulses[i];
        if (impulse > 0)
        {
            sum.m_quad =
                _mm_add_ps(sum.m_quad, _mm_mul_ps(_mm_set1_ps(impulse), manifold.m_positions[i].m_quad));
            total += impulse;
        }
    }
    __declspec(align(16)) NiPoint3A location;
    _mm_store_ps(&location.x,
                 _mm_mul_ps(_mm_mul_ps(_mm_set1_ps(1.0f / total), sum.m_quad), DAT_1459db5f0.m_quad));
    const hknpBody& a = input.m_world->getBody(evt.m_bodyIds[0]);
    const hknpBody& b = input.m_world->getBody(evt.m_bodyIds[1]);
    const hknpMotion& ma = input.m_world->getMotion(a.m_motionId);
    const hknpMotion& mb = input.m_world->getMotion(b.m_motionId);
    float maxVelocity = 0;
    if (!(a.m_flags & 5))
        maxVelocity = total / ma.getMass().getReal();
    if (!(b.m_flags & 5))
    {
        const float speedA = maxVelocity;
        const float speedB = total / mb.getMass().getReal();
        maxVelocity = _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&speedA), _mm_load_ss(&speedB)));
    }
    float velocity = DAT_143717f94 * maxVelocity;
    if (velocity >= 30)
    {
        CollisionFilterInfo fa = a.m_collisionFilterInfo, fb = b.m_collisionFilterInfo;
        if (fa.group() == fb.group())
        {
            if (fa.isCharacter())
                return;
        }
        else if (fa.isCharacter())
        {
            if (fa.hasGroup17())
                return;
        }
        else if (fb.isCharacter() && fb.hasGroup17())
            return;
        if (a.m_shape && b.m_shape)
        {
            unsigned keyA = evt.getShapeKey(0);
            unsigned keyB = evt.getShapeKey(1);
            unsigned materialA = FUN_141d8c310(a.m_shape, keyA);
            unsigned materialB = FUN_141d8c310(b.m_shape, keyB);
            BGSCollisionSoundEvent impact;
            impact.materialA = materialA;
            impact.materialB = materialB;
            impact.position.x = location.x;
            impact.position.y = location.y;
            impact.position.z = location.z;
            impact.velocity = velocity;
            DAT_1459da120->sink.Notify(impact, 0);
        }
    }
    bhkNPCollisionObject* bodyA = bhkNPCollisionObject::Getbhk(a);
    NiAVObject* nodeA = bodyA ? bodyA->GetTarget() : 0;
    bhkNPCollisionObject* bodyB = bhkNPCollisionObject::Getbhk(b);
    NiAVObject* nodeB = bodyB ? bodyB->GetTarget() : 0;
    NiPointer<TESObjectREFR> refA(0);
    NiPointer<TESObjectREFR> refB(0);
    if (nodeA)
    {
        TESObjectREFR* obj = FUN_140408580(nodeA);
        if (obj)
        {
            obj->IncRefCount();
            refA.m_pObject = obj;
        }
    }
    if (nodeB)
    {
        TESObjectREFR* obj = FUN_140408580(nodeB);
        if (obj)
        {
            obj->IncRefCount();
            refB.m_pObject = obj;
        }
    }
    velocity = fabsf(velocity);
    if (velocity >= 500)
    {
        StoreObjectDamageHelper(velocity, bodyA, bodyB, refA.m_pObject, refB.m_pObject);
        StoreObjectDamageHelper(velocity, bodyB, bodyA, refB.m_pObject, refA.m_pObject);
    }
    __declspec(align(16)) NiPoint3A contactNormal;
    _mm_store_ps(&contactNormal.x, manifold.m_normal.m_quad);
    if (refA.m_pObject && queries(refA.m_pObject)->AsProjectile(refA.m_pObject) &&
        queries(refA.m_pObject)->IsGrenade(refA.m_pObject))
        FUN_140fb92b0(static_cast<GrenadeProjectile*>(refA.m_pObject), evt, location, contactNormal);
    if (refB.m_pObject && queries(refB.m_pObject)->AsProjectile(refB.m_pObject) &&
        queries(refB.m_pObject)->IsGrenade(refB.m_pObject))
        FUN_140fb92b0(static_cast<GrenadeProjectile*>(refB.m_pObject), evt, location, contactNormal);
}
}   // namespace f4m_140630c70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
