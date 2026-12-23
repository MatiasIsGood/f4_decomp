// src/f4staging/f4blk_1418d0000_4_f4_mhkvolatile-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418d4e70
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418d4e70 {
// src: PC_PDB_2019 0x1418d4e70
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern const hkVector4f DAT_143828650;
extern const float DAT_142c4b1f0, DAT_142c4b1ac;
class hkClass {
public:
    bool equals(const hkClass*) const;
};
extern const hkClass DAT_145b09a40,DAT_145b09ac0;
class hkVtableClassRegistry;
class hkBuiltinTypeRegistry;
extern hkBuiltinTypeRegistry* DAT_145b02b90;
class hkBuiltinTypeRegistry : public hkReferencedObject {
    virtual void getClassNameRegistry();
    virtual void getTypeInfoRegistry();
public:
    virtual hkVtableClassRegistry* getVtableClassRegistry();
};
class hkVtableClassRegistry : public hkReferencedObject {
    virtual void registerVtable();
    virtual void registerList();
public:
    virtual const hkClass* getClassFromVirtualInstance(const void*) const;
};
struct hkDiagonalizedMassProperties {
    float m_volume,m_mass;
    hkUint8 m_padding[8];
    hkVector4f m_centerOfMass,m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};
struct hkCompressedMassProperties {
    hkPackedVector3 m_centerOfMass,m_inertia;
    hkPackedUnitVector<4> m_majorAxisSpace;
    float m_mass,m_volume;
    void pack(const hkDiagonalizedMassProperties&);
};
class hknpShapeMassProperties : public hkReferencedObject {
public:
    hkCompressedMassProperties m_compressedMassProperties;
};
class hkRefCountedProperties {
    struct Entry {
        hkRefPtr<hkReferencedObject> m_object;
        hkUint16 m_key,m_flags;
    };
    hkArray<Entry> m_entries;
protected:
    enum ReferenceCountHandling { INCREMENT=0 };
    void addPropertyInternal(hkUint16,hkReferencedObject*,ReferenceCountHandling);
public:
    hkRefCountedProperties();
    hkReferencedObject* accessProperty(hkUint16) const;
    __forceinline void addProperty(hkUint16 key,hkReferencedObject* obj) {
        addPropertyInternal(key,obj,INCREMENT);
    }
    __forceinline void* operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
    __forceinline void operator delete(void* p,hk_size_t n) { if(p) hkMemoryRouter::getInstance().heap().blockFree(p,int(n)); }
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits,m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct MassConfig {
        int m_quality;
        float m_inertiaFactor,m_massOrNegativeDensity;
    };
    struct Methods {
        void* slots[27];
        void (*buildMassProperties)(const hknpShape*,const MassConfig&,hkDiagonalizedMassProperties&);
    };
    __forceinline void setMassProperties(const MassConfig& config) {
        hkDiagonalizedMassProperties diagonal;
        (*reinterpret_cast<const Methods* const*>(this))->buildMassProperties(this,config,diagonal);
        const hkUint16 key=0xf100;
        hkReferencedObject* old;
        hknpShapeMassProperties* props;
        if (!m_properties) {
            old=0;
            props=new hknpShapeMassProperties;
        } else {
            old=m_properties->accessProperty(key);
            props=old ? static_cast<hknpShapeMassProperties*>(old) : new hknpShapeMassProperties;
        }
        props->m_compressedMassProperties.pack(diagonal);
        if (!m_properties) m_properties=new hkRefCountedProperties;
        m_properties->addProperty(key,props);
        if (!old) props->removeReference();
    }
};
class hknpCapsuleShape : public hknpShape {
    char convexStorage[32];
    hkVector4f m_a,m_b;
public:
    static hknpCapsuleShape* createCapsuleShape(const hkVector4f&,const hkVector4f&,float);
};
struct hkbShapeSetup {
    float m_capsuleHeight,m_capsuleRadius;
    hkStringPtr m_fileName;
    char m_type;
};
struct hkbRigidBodySetup {
    unsigned m_collisionFilterInfo;
    char m_type;
    hkbShapeSetup m_shapeSetup;
};
struct hkbCharacterControllerSetup {
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};
class hkbContext;
struct hkbCharacterControllerInstanceSetup {
    const hkbContext* m_context;
    const hkQsTransformf& m_initialTransform;
    const hkVector4f& m_worldUp;
};
class hknpWorld;
struct hknpCharacterProxyCinfo : hkReferencedObject {
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkVector4f m_velocity;
    float m_dynamicFriction,m_staticFriction,m_keepContactTolerance;
    hkVector4f m_up;
    const hknpShape* m_shape;
    hkUint64 m_userData;
    hknpWorld* m_world;
    unsigned m_collisionFilterInfo;
    float m_keepDistance,m_contactAngleSensitivity;
    unsigned m_userPlanes;
    float m_maxCharacterSpeedForSolver,m_characterStrength,m_characterMass,m_maxSlope,m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport,m_presenceInWorld;
    hknpCharacterProxyCinfo(const hknpCharacterProxyCinfo&);
};
struct hknpCharacterRigidBodyCinfo : hkReferencedObject {
    unsigned m_collisionFilterInfo;
    const hknpShape* m_shape;
    hknpWorld* m_world;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    float m_mass,m_dynamicFriction,m_staticFriction,m_weldingTolerance;
    unsigned m_reservedBodyId;
    unsigned char m_additionMode,m_additionFlags;
    hkVector4f m_up;
    float m_maxSlope,m_maxForce,m_maxSpeedForSimplexSolver,m_supportDistance,m_hardSupportDistance;
};
class hkbCharacterController : public hkReferencedObject {};
class hkbnpPhysicsInterface;
struct hknpCharacterSurfaceInfo {
    hkBool m_isSurfaceDynamic;
    hkUint8 m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal,m_surfaceVelocity;
};
class hkbnpCharacterController : public hkbCharacterController {
    const hkbnpPhysicsInterface& m_physicsInterface;
    hknpCharacterSurfaceInfo m_groundInfo;
protected:
    hkbnpCharacterController(const hkbnpPhysicsInterface&);
};
class hknpCharacterProxy;
class hknpCharacterRigidBody;
class hkbnpCharacterProxyController : public hkbnpCharacterController {
    hknpCharacterProxy* m_characterProxy;
public:
    hkbnpCharacterProxyController(const hkbnpPhysicsInterface&,hknpCharacterProxyCinfo&);
};
class hkbnpCharacterRigidBodyController : public hkbnpCharacterController {
    hknpCharacterRigidBody* m_characterRigidBody;
public:
    hkbnpCharacterRigidBodyController(const hkbnpPhysicsInterface&,hknpCharacterRigidBodyCinfo&);
};
class hkbnpPhysicsInterface : public hkReferencedObject {
    void* spatialQuery;
    hkRefPtr<hknpWorld> m_world;
    char remainder[128];
public:
    virtual hkbCharacterController* createCharacterController(const hkbCharacterControllerSetup&,const hkbCharacterControllerInstanceSetup&) const;
};
static_assert(sizeof(hkbnpPhysicsInterface)==160 && sizeof(hkbCharacterControllerSetup)==40,"interface");
static_assert(sizeof(hknpCharacterProxyCinfo)==176 && sizeof(hknpCharacterRigidBodyCinfo)==160,"cinfo");
static_assert(sizeof(hkbnpCharacterProxyController)==96 && sizeof(hkbnpCharacterRigidBodyController)==96,"controllers");
static_assert(sizeof(hknpShapeMassProperties)==48 && sizeof(hkRefCountedProperties)==16,"mass");

template<class Controller,class Info>
static __forceinline hkbCharacterController* buildController(const hkbnpPhysicsInterface& owner, Info& info, hknpWorld* world,
    const hkbCharacterControllerSetup& setup,const hkbCharacterControllerInstanceSetup& instanceSetup)
{
    info.m_orientation.m_vec=DAT_143828650;
    info.m_position=instanceSetup.m_initialTransform.m_translation;
    info.m_up=instanceSetup.m_worldUp;
    info.m_collisionFilterInfo=setup.m_rigidBodySetup.m_collisionFilterInfo;
    info.m_world=world;
    hkRefPtr<const hknpShape> shape=info.m_shape;
    const hkbShapeSetup& desc=setup.m_rigidBodySetup.m_shapeSetup;
    if (!shape && desc.m_type==0) {
        hkSimdFloat32 height,radius;
        height.setFromFloat(desc.m_capsuleHeight);
        radius.setFromFloat(desc.m_capsuleRadius);
        hkVector4f vertexA=instanceSetup.m_worldUp;
        vertexA.mul(height-radius);
        hkVector4f vertexB=instanceSetup.m_worldUp;
        vertexB.mul(radius);
        hknpCapsuleShape* capsule=hknpCapsuleShape::createCapsuleShape(vertexA,vertexB,desc.m_capsuleRadius);
        hknpShape::MassConfig config;
        config.m_massOrNegativeDensity=DAT_142c4b1f0;
        config.m_inertiaFactor=DAT_142c4b1ac;
        config.m_quality=0;
        capsule->setMassProperties(config);
        shape.setAndDontIncrementRefCount(capsule);
    }
    info.m_shape=shape.val();
    return new Controller(owner,info);
}

hkbCharacterController* hkbnpPhysicsInterface::createCharacterController(
    const hkbCharacterControllerSetup& setup,const hkbCharacterControllerInstanceSetup& instanceSetup) const
{
    if (!m_world) return 0;
    const hkReferencedObject* original=setup.m_controllerCinfo.val();
    const hkClass* type=DAT_145b02b90->getVtableClassRegistry()->getClassFromVirtualInstance(original);
    if (DAT_145b09a40.equals(type)) {
        hknpCharacterProxyCinfo characterProxyInfo(*static_cast<const hknpCharacterProxyCinfo*>(original));
        return buildController<hkbnpCharacterProxyController>(*this,characterProxyInfo,m_world.val(),setup,instanceSetup);
    }
    if (DAT_145b09ac0.equals(type)) {
        hknpCharacterRigidBodyCinfo characterRigidBodyInfo(*static_cast<const hknpCharacterRigidBodyCinfo*>(original));
        return buildController<hkbnpCharacterRigidBodyController>(*this,characterRigidBodyInfo,m_world.val(),setup,instanceSetup);
    }
    return 0;
}
}   // namespace f4m_1418d4e70
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
